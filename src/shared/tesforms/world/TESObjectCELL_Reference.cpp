// Functions of shared/tesforms/world/TESObjectCELL_Reference in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "NiPoint3.h"
#include <windows.h>
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <memory>
#include "NiRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>
#include <atomic>
#include "BSSimpleList.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnedObject.h"
#include "shared/OwnedRef.h"
#include "shared/Position.h"
#include "shared/ReferenceHandle.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/TableEntry.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "shared/NoOpFunctor.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/HandleManager.h"
#include "shared/RefCounted.h"
#include "fields/TESObjectCELL.h"
#include "types/NiNode.h"
#include "types/BGSLightingTemplate.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSAnimationGraphChannel.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSAnimationGraphVariableCache.h"
#include "enums/BSContainer.h"

// @f4 0x1403df4a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectCELL_Reference_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCELL_Reference_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectCELL_Reference_lambda_3917b636_operator_call

// @f4 0x1403df4f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCELL_Reference_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESObjectCELL_Reference_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectCELL_Reference_lambda_4b841932_operator_call

// @f4 0x1403df540  shared/tesforms/world/TESObjectCELL_Reference.cpp:2766
namespace ns_TESObjectCELL_HasUndeletedReferences {
struct TESObjectCELL {
    uint8_t unk00[0x70];
    void** ReferencesA_pBuffer;
    uint8_t unk78[0x8];
    uint32_t ReferencesA_iSize;
};

extern "C" uint8_t TESObjectCELL_HasUndeletedReferences(const TESObjectCELL* self)
{
    uint32_t n = self->ReferencesA_iSize;
    uint8_t result = 0;
    uint32_t i = 0;
    uint32_t one = 1;
    do {
        if (i >= n) {
            break;
        }
        void* item = self->ReferencesA_pBuffer[i];
        if (item != nullptr) {
            uint32_t flags = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(item) + 0x10);
            uint8_t bit = static_cast<uint8_t>(flags >> 5);
            if ((static_cast<uint8_t>(one) & bit) == 0) {
                result = static_cast<uint8_t>(one);
            }
        }
        ++i;
    } while (result == 0);
    return result;
}
}   // namespace ns_TESObjectCELL_HasUndeletedReferences

// @f4 0x1403df5a0  shared/tesforms/world/TESObjectCELL_Reference.cpp:632
namespace ns_TESObjectCELL_CollectRefCounts {
class TESObjectREFR;

struct NiRefObject
{
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObject
{
    char pad00[0x1a];
    uint8_t formType;               // 0x1a
};

class TESObjectREFR
{
public:
    char pad00[0x10];
    uint32_t flags;                 // 0x10
    char pad14[0x20 - 0x14];
    NiRefObject handleRef;   // 0x20
    char pad30[0xe0 - 0x30];
    TESObject* pBaseObject;         // 0xe0

    bool IsDeleted() const { return (flags >> 5) & 1; }
    void IncRef() { _InterlockedIncrement(&handleRef.refCount); }
    void DecRef() { handleRef.DecRef(); }
};

void TESObjectCELL_CellRefLockEnter(void* cell) throw();
void TESObjectCELL_CellRefLockLeave(void* cell) throw();

class TESObjectCELL
{
public:
    char pad00[0x70];
    TESObjectREFR** items;              // 0x70
    char pad78[0x80 - 0x78];
    int count;                          // 0x80

    void CollectRefCounts(bool abCountDeleted, unsigned int& aiOutAll, unsigned int* const apOutCounts);
};

// src: PC_PDB_2019 0x1403df5a0
void TESObjectCELL::CollectRefCounts(bool abCountDeleted, unsigned int& aiOutAll, unsigned int* const apOutCounts)
{
    TESObjectCELL_CellRefLockEnter(this);
    aiOutAll = 0;
    memset(apOutCounts, 0, 0x27c);
    for (int i = count - 1; i >= 0; --i)
    {
        TESObjectREFR* ref = items[i];
        if (ref)
        {
            ref->IncRef();
            if (!ref->IsDeleted() || abCountDeleted)
            {
                ++aiOutAll;
                ++apOutCounts[ref->pBaseObject->formType];
            }
            ref->DecRef();
        }
    }
    TESObjectCELL_CellRefLockLeave(this);
}
}   // namespace ns_TESObjectCELL_CollectRefCounts

// @f4 0x1403e0000  shared/tesforms/world/TESObjectCELL_Reference.cpp:838
namespace ns_TESObjectCELL_AddReference_BSPointerHandle {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

// src: reasoned
struct Reference
{
    uint8_t           unk000[0x20];
    BSHandleRefObject handleRef; // 0x20
    uint8_t           unk030[0xB0];
    void*             parentCell; // 0xE0
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, Reference** reference); // looks a handle up

// src: reasoned
struct TESObjectCELL
{
    void TESObjectCELL_AddReference_BSPointerHandle(const uint32_t* handle, bool flag);
    void TESObjectCELL_AddReference_TESObjectCELL_Reference(Reference* reference, bool flag);
};

// Processes the handle's reference when it is in a cell.
void TESObjectCELL::TESObjectCELL_AddReference_BSPointerHandle(const uint32_t* ahRef, bool abOnTop)
{
    Reference* spref = NULL;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, &spref);
    Reference* reference = spref;
    if (reference)
    {
        if (reference->parentCell)
            TESObjectCELL_AddReference_TESObjectCELL_Reference(reference, abOnTop);
        BSHandleRefObject* counted = &reference->handleRef;
        if (((_InterlockedExchangeAdd(&counted->refCount, -1) - 1) & 0x3FF) == 0)
        {
            counted->DeleteThis();
        }
    }
}
}   // namespace ns_TESObjectCELL_AddReference_BSPointerHandle

// @f4 0x1403e1150  shared/tesforms/world/TESObjectCELL_Reference.cpp:1908
namespace ns_TESObjectCELL_PerformQueuedChildAttaches {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;
extern __declspec(thread) unsigned int etMemContextS;
extern char TESObjectCELL_PerformCellNodeAttachHelper[];
void QueuedCellAttachManager_PerformAttaches(unsigned __int64, void*);

void TESObjectCELL_PerformQueuedChildAttaches()
{
	unsigned __int64 v0 = BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;
	unsigned int v1 = etMemContextS;
	etMemContextS = 0x67;
	QueuedCellAttachManager_PerformAttaches(v0, TESObjectCELL_PerformCellNodeAttachHelper);
	etMemContextS = v1;
}
}   // namespace ns_TESObjectCELL_PerformQueuedChildAttaches

// @f4 0x1403e11b0  shared/tesforms/world/TESObjectCELL_Reference.cpp:1918
namespace ns_TESObjectCELL_DispatchQueuedChildAttachesToJobs {
struct DispatchQueue;
struct DispatchRequest;
struct DispatchHandler;

extern __declspec(thread) int32_t etMemContextS;
extern DispatchQueue* BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;
extern DispatchHandler TESObjectCELL_PerformCellNodeAttachHelper;

void QueuedCellAttachManager_DispatchToJobs(DispatchQueue* queue, const DispatchHandler* handler, const DispatchRequest* request);

void TESObjectCELL_DispatchQueuedChildAttachesToJobs(const DispatchRequest* arJobList)
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x67;
    QueuedCellAttachManager_DispatchToJobs(BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager, &TESObjectCELL_PerformCellNodeAttachHelper, arJobList);
    *context = previous;
}
}   // namespace ns_TESObjectCELL_DispatchQueuedChildAttachesToJobs

// @f4 0x1403e1210  shared/tesforms/world/TESObjectCELL_Reference.cpp:1945
namespace ns_TESObjectCELL_QueueAnimatedRefOperation {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() throw() : count(0) {}
  void wait() throw() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  volatile long value;
  void Lock() throw() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() throw() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct BSNonReentrantAutoLock {
  BSNonReentrantSpinLock *pLock;
  BSNonReentrantAutoLock(BSNonReentrantSpinLock &lock) throw() : pLock(&lock) { pLock->Lock(); }
  ~BSNonReentrantAutoLock() throw() { pLock->Unlock(); }
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned handle;
};

template <class T, class Handle> class BSPointerHandle {
public:
  Handle handle;
  BSPointerHandle(const BSPointerHandle &r) throw() : handle(r.handle) {}
  bool operator==(const BSPointerHandle &r) const throw() { return handle.handle == r.handle.handle; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectCELL {
public:
  char formData[0x14];
  unsigned formID;
  static void QueueAnimatedRefOperation(TESObjectREFR *apRef, bool abAdd);
};

class TESObjectREFR {
public:
  char refData[0xb8];
  TESObjectCELL *parentCell;
  RefHandle TESObjectREFR_GetHandle() throw();
};

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple(const A &aFirst, B aSecond) throw() : first(aFirst), second(aSecond) {}
  bool operator==(const BSTTuple &r) const throw() { return first == r.first && second == r.second; }
};

template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {
  typedef K key_type;
  typedef V mapped_type;
  typedef BSTScatterTableEntry<K, V, S> entry_type;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue) throw();
extern void *BSTScatterTableKernel_GetNewEntry_BSTTuple_BSPointerHandle(void *self, void *apTable) throw();
extern void BSTScatterTableBase_Rehash_BSTTuple_BSPointerHandle(void *self) throw();

template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::key_type Key;
  typedef typename Traits::mapped_type Value;
  typedef typename Traits::entry_type Entry;
  struct NoOpPreviousValueFunctor {};

  static unsigned Hash(const Key &key) throw() {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, *reinterpret_cast<const unsigned __int64 *>(&key), 0);
    return hash;
  }
  template <class F> bool SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev);

  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev) {
  if (!apTable)
    return false;
  Entry *entry = &apTable[auiHashValue & (capacity - 1)];
  if (!entry->next) {
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
    --freeCount;
    return true;
  }
  Entry *probe = entry;
  do {
    if (probe->key == aKey) {
      probe->value = aValue;
      return true;
    }
    probe = probe->next;
  } while (probe != sentinel);
  Entry *freeEntry = static_cast<Entry *>(BSTScatterTableKernel_GetNewEntry_BSTTuple_BSPointerHandle(this, apTable));
  if (!freeEntry)
    return false;
  Entry *home = &apTable[Hash(entry->key) & (capacity - 1)];
  if (home == entry) {
    freeEntry->key = aKey;
    freeEntry->value = aValue;
    freeEntry->next = entry->next;
    entry->next = freeEntry;
  } else {
    while (home->next != entry)
      home = home->next;
    memcpy(freeEntry, entry, sizeof(Entry));
    home->next = freeEntry;
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
  }
  return true;
}

template <class Traits> class BSTHashMap : public BSTScatterTableKernel<Traits> {
public:
  typedef BSTScatterTableKernel<Traits> Kernel;
  typedef typename Kernel::Key Key;
  typedef typename Kernel::Value Value;
  typedef typename Kernel::Entry Entry;

  __forceinline Entry *Find(const Key &key) const throw() {
    unsigned hash = Kernel::Hash(key);
    Entry *found = 0;
    if (this->entries) {
      Entry *entry = this->entries + (hash & (this->capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != this->sentinel);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const Key &key, Value &value) const throw() {
    Entry *entry = Find(key);
    bool valid = entry != 0;
    if (valid)
      value = entry->value;
    return valid;
  }
  __forceinline void SetAt(const Key &key, Value value) throw() {
    typename Kernel::NoOpPreviousValueFunctor prev;
    unsigned hash = Kernel::Hash(key);
    while (!Kernel::SetAt(this->entries, hash, key, value, prev))
      BSTScatterTableBase_Rehash_BSTTuple_BSPointerHandle(this);
  }
};

typedef BSTTuple<RefHandle, unsigned> MovingRefKey;
typedef BSTScatterTableTraits<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<MovingRefKey>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage> >, 8>
    MovingRefTraits;

extern BSNonReentrantSpinLock LoadedRefArrayLock;
extern BSTHashMap<MovingRefTraits> LoadedRefArrayRefOpMap_at_8;

// src: PC_PDB_2019 0x1403e1210 (the animated-ref bits of the shared queue; sibling 0x1403e14d0 queues moving refs)
void TESObjectCELL::QueueAnimatedRefOperation(TESObjectREFR *apRef, bool abAdd) {
  if (!apRef || !apRef->parentCell)
    return;
  BSNonReentrantAutoLock lock(LoadedRefArrayLock);
  MovingRefKey op(apRef->TESObjectREFR_GetHandle(), apRef->parentCell->formID);
  unsigned refdata = 0;
  LoadedRefArrayRefOpMap_at_8.GetAt(op, refdata);
  if (abAdd)
    refdata = (refdata & ~2u) | 1;
  else
    refdata = (refdata & ~1u) | 2;
  LoadedRefArrayRefOpMap_at_8.SetAt(op, refdata);
}
}   // namespace ns_TESObjectCELL_QueueAnimatedRefOperation

// @f4 0x1403e1400  shared/tesforms/world/TESObjectCELL_Reference.cpp:1993
namespace ns_TESObjectCELL_PerformQueuedLoadedRefArrayOperations {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct AliasUpdateKey
{
    uint32_t referenceHandle;
    uint32_t questFormId;
};

struct Quest;

struct AliasUpdate
{
    AliasUpdateKey key;
    uint32_t flags;
    Quest* pendingQuest;
};

struct AliasManager {};

extern long LoadedRefArrayLock; // lock for the pending alias updates
extern AliasUpdate* LoadedRefArrayRefOpMap_pTable;
extern uint32_t LoadedRefArrayRefOpMap_uiSize; // pending update count
extern uint32_t LoadedRefArrayRefOpMap_uiFree;
extern uint32_t LoadedRefArrayRefOpMap_uiLastFree;

void TESObjectCELL_Reference_lambda_929c5b2e_operator_call(AliasManager* manager, const AliasUpdateKey* key, uint32_t flags);

void TESObjectCELL_PerformQueuedLoadedRefArrayOperations()
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&LoadedRefArrayLock, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    AliasUpdate* update = LoadedRefArrayRefOpMap_pTable;
    if (update)
    {
        uint32_t remaining = LoadedRefArrayRefOpMap_uiSize;
        while (remaining)
        {
            --remaining;
            if (update->pendingQuest)
            {
                AliasManager manager;
                AliasUpdateKey key = { update->key.referenceHandle, update->key.questFormId };
                TESObjectCELL_Reference_lambda_929c5b2e_operator_call(&manager, &key, update->flags);
                update->pendingQuest = 0;
            }
            ++update;
        }
    }
    else
    {
        LoadedRefArrayRefOpMap_uiSize = 0;
    }
    LoadedRefArrayRefOpMap_uiFree = LoadedRefArrayRefOpMap_uiSize;
    LoadedRefArrayRefOpMap_uiLastFree = LoadedRefArrayRefOpMap_uiSize;

    _mm_mfence();
    _InterlockedExchange(&LoadedRefArrayLock, 0);
}
}   // namespace ns_TESObjectCELL_PerformQueuedLoadedRefArrayOperations

// @f4 0x1403e14d0  shared/tesforms/world/TESObjectCELL_Reference.cpp:1970
namespace ns_TESObjectCELL_QueueMovingRefOperation {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() throw() : count(0) {}
  void wait() throw() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  volatile long value;
  void Lock() throw() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() throw() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct BSNonReentrantAutoLock {
  BSNonReentrantSpinLock *pLock;
  BSNonReentrantAutoLock(BSNonReentrantSpinLock &lock) throw() : pLock(&lock) { pLock->Lock(); }
  ~BSNonReentrantAutoLock() throw() { pLock->Unlock(); }
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned handle;
};

template <class T, class Handle> class BSPointerHandle {
public:
  Handle handle;
  BSPointerHandle(const BSPointerHandle &r) throw() : handle(r.handle) {}
  bool operator==(const BSPointerHandle &r) const throw() { return handle.handle == r.handle.handle; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectCELL {
public:
  char formData[0x14];
  unsigned formID;
  static void QueueMovingRefOperation(TESObjectREFR *apRef, bool abAdd);
};

class TESObjectREFR {
public:
  char refData[0xb8];
  TESObjectCELL *parentCell;
  RefHandle TESObjectREFR_GetHandle() throw();
};

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple(const A &aFirst, B aSecond) throw() : first(aFirst), second(aSecond) {}
  bool operator==(const BSTTuple &r) const throw() { return first == r.first && second == r.second; }
};

template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {
  typedef K key_type;
  typedef V mapped_type;
  typedef BSTScatterTableEntry<K, V, S> entry_type;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue) throw();
extern void *BSTScatterTableKernel_GetNewEntry_BSTTuple_BSPointerHandle(void *self, void *apTable) throw();
extern void BSTScatterTableBase_Rehash_BSTTuple_BSPointerHandle(void *self) throw();

template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::key_type Key;
  typedef typename Traits::mapped_type Value;
  typedef typename Traits::entry_type Entry;
  struct NoOpPreviousValueFunctor {};

  static unsigned Hash(const Key &key) throw() {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, *reinterpret_cast<const unsigned __int64 *>(&key), 0);
    return hash;
  }
  template <class F> bool SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev);

  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev) {
  if (!apTable)
    return false;
  Entry *entry = &apTable[auiHashValue & (capacity - 1)];
  if (!entry->next) {
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
    --freeCount;
    return true;
  }
  Entry *probe = entry;
  do {
    if (probe->key == aKey) {
      probe->value = aValue;
      return true;
    }
    probe = probe->next;
  } while (probe != sentinel);
  Entry *freeEntry = static_cast<Entry *>(BSTScatterTableKernel_GetNewEntry_BSTTuple_BSPointerHandle(this, apTable));
  if (!freeEntry)
    return false;
  Entry *home = &apTable[Hash(entry->key) & (capacity - 1)];
  if (home == entry) {
    freeEntry->key = aKey;
    freeEntry->value = aValue;
    freeEntry->next = entry->next;
    entry->next = freeEntry;
  } else {
    while (home->next != entry)
      home = home->next;
    memcpy(freeEntry, entry, sizeof(Entry));
    home->next = freeEntry;
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
  }
  return true;
}

template <class Traits> class BSTHashMap : public BSTScatterTableKernel<Traits> {
public:
  typedef BSTScatterTableKernel<Traits> Kernel;
  typedef typename Kernel::Key Key;
  typedef typename Kernel::Value Value;
  typedef typename Kernel::Entry Entry;

  __forceinline Entry *Find(const Key &key) const throw() {
    unsigned hash = Kernel::Hash(key);
    Entry *found = 0;
    if (this->entries) {
      Entry *entry = this->entries + (hash & (this->capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != this->sentinel);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const Key &key, Value &value) const throw() {
    Entry *entry = Find(key);
    bool valid = entry != 0;
    if (valid)
      value = entry->value;
    return valid;
  }
  __forceinline void SetAt(const Key &key, Value value) throw() {
    typename Kernel::NoOpPreviousValueFunctor prev;
    unsigned hash = Kernel::Hash(key);
    while (!Kernel::SetAt(this->entries, hash, key, value, prev))
      BSTScatterTableBase_Rehash_BSTTuple_BSPointerHandle(this);
  }
};

typedef BSTTuple<RefHandle, unsigned> MovingRefKey;
typedef BSTScatterTableTraits<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<MovingRefKey>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage> >, 8>
    MovingRefTraits;

extern BSNonReentrantSpinLock LoadedRefArrayLock;
extern BSTHashMap<MovingRefTraits> LoadedRefArrayRefOpMap_at_8;

// src: PC_PDB_2019 0x1403e14d0
void TESObjectCELL::QueueMovingRefOperation(TESObjectREFR *apRef, bool abAdd) {
  if (!apRef || !apRef->parentCell)
    return;
  BSNonReentrantAutoLock lock(LoadedRefArrayLock);
  MovingRefKey op(apRef->TESObjectREFR_GetHandle(), apRef->parentCell->formID);
  unsigned refdata = 0;
  LoadedRefArrayRefOpMap_at_8.GetAt(op, refdata);
  if (abAdd)
    refdata = (refdata & ~8u) | 4;
  else
    refdata = (refdata & ~4u) | 8;
  LoadedRefArrayRefOpMap_at_8.SetAt(op, refdata);
}
}   // namespace ns_TESObjectCELL_QueueMovingRefOperation

// @f4 0x1403e16c0  shared/tesforms/world/TESObjectCELL_Reference.cpp:2064
namespace ns_TESObjectCELL_AddAnimatedRef {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSlot {
    uint32_t old;
    explicit ContextSlot(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
};

struct TESObjectREFR {
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v76();
    virtual void v77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual void* v140();
};

struct NiObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void* v4();
};

struct TESObjectCELL {
    uint64_t pad[0x1a];
    uint8_t* pLoadedData;
    void AddAnimatedRef(TESObjectREFR* apRef);
};

struct Key {
    uint32_t value;
    uint32_t extra;
};

Key* TESObjectREFR_GetHandle(TESObjectREFR* obj, void* out);
void AddUnique_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator(void* table, const Key* key);

void TESObjectCELL::AddAnimatedRef(TESObjectREFR* apRef)
{
    ContextSlot context(0x67);
    if (pLoadedData && apRef) {
        NiObject* first = (NiObject*)apRef->v140();
        if (first) {
            Key animatedRef;
            uint32_t handle = TESObjectREFR_GetHandle(apRef, &animatedRef)->value;
            animatedRef.extra = 0;
            animatedRef.value = handle;
            NiObject* other = (NiObject*)apRef->v140();
            void* obj = other->v4();
            if (obj) {
                AddUnique_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator(pLoadedData + 0xf0, &animatedRef);
            }
        }
    }
    context.Restore();
}
}   // namespace ns_TESObjectCELL_AddAnimatedRef

// @f4 0x1403e18e0  shared/tesforms/world/TESObjectCELL_Reference.cpp:2136
namespace ns_TESObjectCELL_KillRefVelocities {
class TESObjectCELL;
struct TESObjectREFR;
struct Object2;

class LOADED_REF_DATA;
struct TESObjectREFR
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void* vf140();
    uint8_t pad8[0xe8];
    LOADED_REF_DATA* pLoadedData; // +0xf0
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
};

extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
Object2* TESObjectCELL_GetbhkWorld(void*);
void* BSVisit_TraverseScenegraphNPCollision_lambda_35d78784(void*, void*);
void* hknpBSWorld_markForWrite(void*);
void* hknpBSWorld_unmarkForWrite(void*);
void* hknpBSWorld_unmarkForRead(void*);

void TESObjectCELL_KillRefVelocities(TESObjectCELL* apThis, TESObjectREFR& arRef)
{
    StackObj20 writeMark;
    StackObj30 tmp2;
    void* value10;
    Object2* result;
    Object2* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    value10 = apThis;
    if (arRef.pLoadedData != 0)
    {
        result = TESObjectCELL_GetbhkWorld(apThis);
        void* value4;
        if (result != 0)
        {
            result2 = TESObjectCELL_GetbhkWorld(apThis);
            value4 = result2->m60;
        }
        else
        {
            value4 = 0;
        }
        writeMark.m0 = value4;
        writeMark.m8 = 1;
        if (bhkAutoWorldMark_UseEmptyMarks == 0)
        {
            if (value4 == 0)
            {
                goto L_83;
            }
            result3 = hknpBSWorld_markForWrite(value4);
        }
        else
        {
            writeMark.m0 = 0;
            writeMark.m8 = 2;
        }
        L_83: ;
        tmp2.m8 = value4;
        tmp2.m0 = &writeMark;
        result4 = arRef.vf140();
        result5 = BSVisit_TraverseScenegraphNPCollision_lambda_35d78784(result4, &tmp2);
        if (writeMark.m0 != 0)
        {
            if (writeMark.m8 == 0)
            {
                result6 = hknpBSWorld_unmarkForRead(writeMark.m0);
                return;
            }
            result7 = hknpBSWorld_unmarkForWrite(writeMark.m0);
        }
        value10 = value4;
    }
}
}   // namespace ns_TESObjectCELL_KillRefVelocities

// @f4 0x1403e1e80  shared/tesforms/world/TESObjectCELL_Reference.cpp:2262
namespace ns_TESObjectCELL_AddSkyActorRef {
struct ObjectReference;

struct ObjectHandle
{
    uint32_t value;
};

struct HandleArray
{
    ObjectHandle* entries;
    uint32_t capacity;
    uint32_t reserved0c;
    uint32_t count;
};

struct LOADED_CELL_DATA
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t EmittanceSourceRefMap_pTerminator;
    uint64_t reserved20;
    uint64_t EmittanceSourceRefMap_pTable;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t EmittanceLightRefMap_pTerminator;
    uint64_t reserved50;
    uint64_t EmittanceLightRefMap_pTable;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t MultiboundRefMap_pTerminator;
    uint64_t reserved80;
    uint64_t MultiboundRefMap_pTable;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t RefMultiboundMap_pTerminator;
    uint64_t reservedb0;
    uint64_t RefMultiboundMap_pTable;
    uint64_t PreCombinedA_pBuffer;
    uint64_t reservedc8;
    uint64_t reservedd0;
    uint64_t AttachedTransitionCellA_pBuffer;
    uint64_t reservede0;
    uint64_t reservede8;
    uint64_t AnimatedRefA_pBuffer;
    uint64_t reservedf8;
    uint64_t reserved100;
    uint64_t FlickeringLightA_pBuffer;
    uint64_t reserved110;
    uint64_t reserved118;
    uint64_t MovingRefs_pBuffer;
    uint64_t reserved128;
    uint64_t reserved130;
    uint64_t DecalRefsA_pBuffer;
    uint64_t reserved140;
    uint64_t reserved148;
    HandleArray SkyActorsA;
};

struct TESObjectCELL
{
    uint64_t reserved00;
    uint64_t SourceFiles;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t strFullName;
    uint64_t GrassCreateLock;
    uint64_t GrassTaskLock;
    uint64_t reserved40;
    uint64_t spExtraList;
    uint64_t pCellData;
    uint64_t pCellLand;
    uint64_t reserved60;
    uint64_t pNavMeshes;
    uint64_t ReferencesA_pBuffer;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t spAutoWater;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t WaterSet_pTerminator;
    uint64_t reservedb0;
    uint64_t WaterSet_pTable;
    uint32_t kSpinLock_OwningThread;
    uint32_t kSpinLock_uiLockCount;
    uint64_t pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    void AddSkyActorRef(ObjectReference* reference);
};

extern __declspec(thread) int32_t etMemContextS;

void TESObjectCELL_CellRefLockEnter(TESObjectCELL* tracker);
void TESObjectCELL_CellRefLockLeave(TESObjectCELL* tracker);
ObjectHandle* TESObjectREFR_GetHandle(ObjectReference* reference, ObjectHandle* handle);

uint32_t AddUnique_BSPointerHandle_TESObjectREFR(HandleArray* handles, const ObjectHandle* handle);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void TESObjectCELL::AddSkyActorRef(ObjectReference* apActor)
{
    AllocationContext scope;
    scope.Enter(0x67);
    if (pLoadedData && apActor)
    {
        TESObjectCELL_CellRefLockEnter(this);
        ObjectHandle handle;
        ObjectHandle* newHandle = TESObjectREFR_GetHandle(apActor, &handle);
        AddUnique_BSPointerHandle_TESObjectREFR(&pLoadedData->SkyActorsA, newHandle);
        TESObjectCELL_CellRefLockLeave(this);
    }
    scope.Leave();
}
}   // namespace ns_TESObjectCELL_AddSkyActorRef

// @f4 0x1403e1f20  shared/tesforms/world/TESObjectCELL_Reference.cpp:2276
namespace ns_TESObjectCELL_RemoveSkyActorRef {
struct ObjectReference;
struct ReferenceSet;

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct LOADED_CELL_DATA
{
    uint8_t reserved000[0x150];
    ReferenceSet* trackedReferences;
};

const uint32_t* TESObjectREFR_GetHandle(ObjectReference* reference, uint32_t* handle);
void RemoveFirstEqual_TESObjectCELL_Reference(ReferenceSet** set, const uint32_t* handle);

struct TESObjectCELL
{
    uint8_t reserved000[0xd0];
    LOADED_CELL_DATA* pLoadedData;

    void TESObjectCELL_CellRefLockEnter();
    void TESObjectCELL_CellRefLockLeave();
    void TESObjectCELL_RemoveSkyActorRef(ObjectReference* reference);
};

// Adds the reference's handle to the tracked set of the process data, under the owner's lock.
void TESObjectCELL::TESObjectCELL_RemoveSkyActorRef(ObjectReference* apActor)
{
    AllocationContextScope scope;
    scope.Enter(0x67);
    if (pLoadedData && apActor)
    {
        TESObjectCELL_CellRefLockEnter();
        uint32_t handle;
        RemoveFirstEqual_TESObjectCELL_Reference(&pLoadedData->trackedReferences, TESObjectREFR_GetHandle(apActor, &handle));
        TESObjectCELL_CellRefLockLeave();
    }
    scope.Leave();
}
}   // namespace ns_TESObjectCELL_RemoveSkyActorRef

// @f4 0x1403e2220  shared/tesforms/world/TESObjectCELL_Reference.cpp:2335
extern "C" {
    extern void RemoveFirstEqual_TESObjectCELL_Reference(void* rcx);
}

extern "C" void TESObjectCELL_RemoveFlightAvoidArea(void* rcx)
{
    void* unk_d0 = *(void* *)&((fields::TESObjectCELL *)rcx)->pLoadedData;

    if (unk_d0 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk_d0 + 0x168;
        RemoveFirstEqual_TESObjectCELL_Reference(adjusted_ptr);
    }
}

// @f4 0x1403e2400  shared/tesforms/world/TESObjectCELL_Reference.cpp:2718
namespace ns_TESObjectCELL_AddDecalRef {
// src: PC_PDB_2019 0x1403e2400

extern "C" __declspec(thread) unsigned int etMemContextS;

struct NiRefObject {
    volatile long m_refCount;
    virtual void ReleaseRef();
    virtual void DecRef();
};

class TESObjectREFR {
public:
    void** m_vtable;
};
struct PrefHolder {
    TESObjectREFR* p;
    operator TESObjectREFR*() const { return p; }
    TESObjectREFR* operator->() const { return p; }
};

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(BSPointerHandle const&);
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    ~NiPointer() throw() {}
};

static inline void releaseRefr(TESObjectREFR* p) throw() {
    NiRefObject* rc = (NiRefObject*)((char*)p + 0x20);
    long old = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((old - 1) & 0x3ff) == 0)
        rc->DecRef();
}

template <class T, class M = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& aOut) throw();
};

class TESObjectCELL {
public:
    char pad0[0xd0];
    struct LOADED_CELL_DATA* m_pLoadedData;
    bool AddDecalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) throw();
};


struct LOADED_CELL_DATA {
    char pad0[0x138];
    BSTArray<uint32_t, BSTArrayHeapAllocator> ReferencesA;
};

struct AutoAllocContext {
    unsigned int prev;
    explicit AutoAllocContext(unsigned int value) : prev(etMemContextS) {
        etMemContextS = value;
    }
    ~AutoAllocContext() { etMemContextS = prev; }
};

bool TESObjectCELL::AddDecalRef(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    AutoAllocContext context(0x67);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    PrefHolder pref = { spref.m_pObject };

    bool result;
    if (m_pLoadedData && pref.p &&
        ((void* (__thiscall *)(TESObjectREFR*))pref.p->m_vtable[140])(pref.p)) {
        result = true;
        BSTArray<uint32_t, BSTArrayHeapAllocator>* refs = &m_pLoadedData->ReferencesA;
        BSTArrayBase* pbase = (BSTArrayBase*)((char*)refs + 0x10);
        uint32_t cap = refs->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(refs);
        uint32_t index = pbase->AddUninitialized(functor, cap, 4);
        if (index != (uint32_t)-1) {
            uint32_t* p = (uint32_t*)refs->data + index;
            if (p) *p = ahRef.m_handle;
        }
    } else result = false;
    if (pref.p) releaseRefr(pref.p);
    return result;
}
}   // namespace ns_TESObjectCELL_AddDecalRef

// @f4 0x1403e2520  shared/tesforms/world/TESObjectCELL_Reference.cpp:2732
namespace ns_TESObjectCELL_RemoveDecalRef {
extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextScope
{
    int32_t previousContext;

    void Enter(int32_t aiContext)
    {
        previousContext = etMemContextS;
        etMemContextS = aiContext;
    }

    void Leave()
    {
        etMemContextS = previousContext;
    }
};

template <int Bits, int Gen>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};


template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther)
    {
        this->m_handle = arOther.m_handle;
    }

    bool operator==(const BSPointerHandle& arOther) const
    {
        return this->m_handle == arOther.m_handle;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QData() { return static_cast<T*>(this->data); }
    const T* QData() const { return static_cast<const T*>(this->data); }

    uint32_t Find(const T& arItem) const
    {
        uint32_t uiCount = this->size;
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < uiCount && uiFound == 0xFFFFFFFF; ++i)
        {
            if (QData()[i] == arItem)
            {
                uiFound = i;
            }
        }
        return uiFound;
    }

    void RemoveFast(uint32_t auiIndex)
    {
        uint32_t uiTrailing = this->size - auiIndex - 1;
        uint32_t uiMoveCount = uiTrailing < 1 ? uiTrailing : 1;
        this->MoveItems(QData(), auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        --this->size;
    }
};

struct LOADED_CELL_DATA
{
    uint64_t cellDataHeader[0x138 / 8];
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> DecalRefsA;
};

class TESObjectCELL
{
public:
    uint64_t cellHeader[0xd0 / 8];
    LOADED_CELL_DATA* pLoadedData;

    void RemoveDecalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};

// src: PC_PDB_2019 0x1403e2520
void TESObjectCELL::RemoveDecalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    MemoryContextScope contextScope;
    contextScope.Enter(0x67);
    if (pLoadedData)
    {
        uint32_t uiIndex = pLoadedData->DecalRefsA.Find(ahRef);
        if (uiIndex != 0xFFFFFFFF)
        {
            pLoadedData->DecalRefsA.RemoveFast(uiIndex);
        }
    }
    contextScope.Leave();
}
}   // namespace ns_TESObjectCELL_RemoveDecalRef

// @f4 0x1403e2600  shared/tesforms/world/TESObjectCELL_Reference.cpp:2745
namespace ns_TESObjectCELL_UpdateAllDecals {
uint64_t TESObjectCELL_ForEachDecalRef(uint64_t, uint64_t);
uint64_t TESObjectCELL_IDecalRefFunctor_dtor(uint64_t);

extern unsigned char UpdateAllDecalsRefFunctor_vftable[];

uint64_t TESObjectCELL_UpdateAllDecals(uint64_t self)
{
    uint64_t func;
    func = reinterpret_cast<uintptr_t>(UpdateAllDecalsRefFunctor_vftable);
    TESObjectCELL_ForEachDecalRef(self, reinterpret_cast<uintptr_t>(&func));
    const uint64_t callResult2 = TESObjectCELL_IDecalRefFunctor_dtor(reinterpret_cast<uintptr_t>(&func));
    return callResult2;
}
}   // namespace ns_TESObjectCELL_UpdateAllDecals

// @f4 0x1403e2630  shared/tesforms/world/TESObjectCELL_Reference.cpp:2752
namespace ns_TESObjectCELL_ApplyAllDecals {
struct TESObjectCELL;

struct DecalReferenceFunctor
{
    const void** vtable;
};

extern const void* ApplyAllDecalsRefFunctor_vftable[];
extern bool bhkWorld_bPickCountOverride;

void bhkWorld_SetPickCountOverride(bool enabled);
void TESObjectCELL_ForEachDecalRef(TESObjectCELL* cell, DecalReferenceFunctor* visitor);
void TESObjectCELL_IDecalRefFunctor_dtor(DecalReferenceFunctor* visitor);

void TESObjectCELL_ApplyAllDecals(TESObjectCELL* cell)
{
    const bool previous = bhkWorld_bPickCountOverride;
    bhkWorld_SetPickCountOverride(true);

    DecalReferenceFunctor func = { ApplyAllDecalsRefFunctor_vftable };
    TESObjectCELL_ForEachDecalRef(cell, &func);

    bhkWorld_SetPickCountOverride(previous);
    TESObjectCELL_IDecalRefFunctor_dtor(&func);
}
}   // namespace ns_TESObjectCELL_ApplyAllDecals

// @f4 0x1403e2690  shared/tesforms/world/TESObjectCELL_Reference.cpp:2390
namespace ns_TESObjectCELL_GetWaterRefList {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x1a8.  src: reasoned name
struct LOADED_CELL_DATA {
    char unknown000[0x1a8];
    Member member;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct TESObjectCELL {
    char unknown000[0xd0];
    LOADED_CELL_DATA* part;

    Member* TESObjectCELL_GetWaterRefList() const;
};

// The part's member, or the default when there is no part.
Member* TESObjectCELL::TESObjectCELL_GetWaterRefList() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_TESObjectCELL_GetWaterRefList

// @f4 0x1403e26b0  shared/tesforms/world/TESObjectCELL_Reference.cpp:2402
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectCELL_AddMultiBoundRef {
#define NIPOINT3_SPECIAL_MEMBERS

class TESObjectCELL;
class TESObjectREFR;
class ExtraDataList;
class BSMultiBoundNode;

struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  __forceinline void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  __forceinline NiPoint4 &operator=(const NiPoint4 &v) {
    Set(v.x, v.y, v.z, v.w);
    return *this;
  }
};
class __declspec(align(16)) NiMatrix3 {
public:
  NiPoint4 entry[3];
  __forceinline NiMatrix3 &operator=(const NiMatrix3 &m) {
    for (int i = 0; i < 3; i++)
      entry[i] = m.entry[i];
    return *this;
  }
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  __forceinline void DecRefCount() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[8];
  unsigned flags, formID;
  unsigned short gameFlags;
  unsigned char formType;
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
  bool IsDeleted() const { return TestFlag(5); }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *value) throw() : ptr(value) {
    if (value)
      value->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) throw() : ptr(rhs.ptr) { Acquire(ptr); }
  void Acquire(T *value) throw() {
    if (value)
      value->IncRefCount();
    ptr = value;
  }
  NiPointer &operator=(const NiPointer &p) {
    Set(p.ptr);
    return *this;
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
  __forceinline ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned bits;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  bool operator==(const BSPointerHandle &h) const {
    return this->bits == h.bits;
  }
  BSPointerHandle() throw() {}
  BSPointerHandle(unsigned value) throw() { this->bits = value; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { this->bits = rhs.bits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern Handle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR *) throw();
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0xc0 - 0x30];
  NiPoint3 angle;
  float anglePad;
  NiPoint3 position;
  float positionPad;
  TESForm *objectReference;
  char inventoryData[0x100 - 0xe8];
  ExtraDataList *extraList;
  static __forceinline Handle MakeHandle(TESObjectREFR *ref) throw() {
    if (ref && !(ref->refCount & 0x3ff))
      return Handle(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
  }
};

class BSMultiBoundShape {
public:
  struct Methods {
    void *dtor;
    void (*DeleteThis)(BSMultiBoundShape *);
    void *objectQueries[38];
    int (*GetType)(BSMultiBoundShape *);
    void *shapeQueries[7];
    void (*SetPosition)(BSMultiBoundShape *, const NiPoint3 &);
  } *methods;
  long refCount;
  char shapeBounds[0x40 - 12];
  NiMatrix3 rotation;
};
class BSMultiBound {
public:
  char boundData[0x18];
  BSMultiBoundShape *shape;
  __forceinline void SetShape(BSMultiBoundShape *value) throw() {
    BSMultiBoundShape *old = shape;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      shape = value;
      if (old) {
        long count = _InterlockedDecrement(&old->refCount);
        if (count == 0)
          old->methods->DeleteThis(old);
      }
    }
  }
};
class BSMultiBoundNode {
public:
  struct Methods {
    void *dtor;
    void (*DeleteThis)(BSMultiBoundNode *);
    void *nodeMethods[49];
    void (*UpdateNode)(BSMultiBoundNode *);
  } *methods;
  long refCount;
  char sceneData[0x140 - 12];
  BSMultiBound *multiBound;
  char cullingData[8];
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  __forceinline void DecRefCount() throw() {
    long count = _InterlockedDecrement(&refCount);
    if (count == 0)
      methods->DeleteThis(this);
  }
};
class BSMultiBoundRoom : public BSMultiBoundNode {};
class BGSPrimitive {
public:
  struct Methods {
    void *queries[4];
    BSMultiBoundShape *(*GetShape)(BGSPrimitive *, const NiPoint3 &);
  } *methods;
};
class ExtraDataList {
public:
  Handle GetMasterRoom() throw();
};
class LOADED_CELL_DATA;
class TESObjectCELL {
  char cellState[0xd0];
  LOADED_CELL_DATA* pLoadedData;

public:
  BSMultiBoundNode *AddMultiBoundRef(Handle ahRef, bool abIsOverlapped) throw();
};
extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext() throw() : previous(etMemContextS) {
    etMemContextS = 103;
  }
  ~ScopedMemoryContext() throw() { etMemContextS = previous; }
};
extern TESForm *pBoundMarker, *pRoomMarker;
extern BSMultiBoundRoom *TESObjectREFR_GetMultiBoundRoom(Handle) throw();
extern BSMultiBound *TESObjectREFR_GetMultiBound(Handle) throw();
extern BSMultiBoundNode *BSMultiBoundNode_ctor(void *) throw();
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T Object;
  // Clear a stale handle when resolving a mutable reference.
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.bits;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.bits = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }

  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.bits;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(entry.object);
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
extern class BSMultiBoundRoom *ExtraDataList_GetRoom(ExtraDataList *self) throw();
extern void BSMultiBoundRoom_AddJoinedMultiBound(BSMultiBoundRoom *self,
                          class BSMultiBound *apJoinedShape) throw();
extern class BGSLightingTemplate *
ExtraDataList_GetRoomLightingTemplate(ExtraDataList const *self) throw();
extern void
ExtraDataList_SetRoomLightingTemplate(ExtraDataList *self,
              class BGSLightingTemplate *apLightingTemplate) throw();
extern void *NiAVObject_operator_new(unsigned __int64 blocksize) throw();
extern void BSMultiBoundNode_SetMultiBound(BSMultiBoundNode *self,
                          class BSMultiBound *apMultiBound) throw();
extern class BGSPrimitive *ExtraDataList_GetPrimitive(ExtraDataList const *self) throw();
extern class NiMatrix3 &TESObjectREFR_GetOrientation(TESObjectREFR const *self,
                                      class NiMatrix3 &arRot) throw();
extern void *TESObjectCELL_GetMultiboundRefMap(TESObjectCELL *self) throw();
extern void BSCRC32_GenerateCRC_2(unsigned int &aiCRC, unsigned int auiData,
                          unsigned int aInitialValue) throw();
extern void *TESObjectCELL_GetRefMultiboundMap(TESObjectCELL *self) throw();
extern void BSCRC32_GenerateCRC_uint64(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue) throw();

static __forceinline unsigned KeyHash(const Handle &key) throw() {
  unsigned hash;
  BSCRC32_GenerateCRC_2(hash, key.bits, 0);
  return hash;
}
static __forceinline unsigned KeyHash(BSMultiBoundNode *const &key) throw() {
  unsigned hash;
  BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<size_t>(key), 0);
  return hash;
}
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  BSTScatterTableEntry(const K &k, const V &v, BSTScatterTableEntry *n)
      : key(k), value(v), next(n) {}
  void Init(const K &k, const V &value, BSTScatterTableEntry *n) {
    new (this) BSTScatterTableEntry(k, value, n);
  }
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Value V;
  struct NoOpPreviousValueFunctor {};
  unsigned traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(const typename Traits::Key &key) { return KeyHash(key); }
  Entry *GetNewEntry(Entry *);
  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const typename Traits::Key &key,
             const V &value, Previous &previous) {
    if (!table)
      return false;
    Entry *target = &table[hash & (capacity - 1)];
    if (!target->next) {
      target->Init(key, value, sentinel);
      --freeCount;
      return true;
    }
    for (Entry *entry = target; entry != sentinel; entry = entry->next) {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
    }
    Entry *fresh = GetNewEntry(table);
    if (!fresh)
      return false;
    Entry *home = &table[Hash(target->key) & (capacity - 1)];
    if (home == target) {
      fresh->Init(key, value, target->next);
      target->next = fresh;
    } else {
      while (home->next != target)
        home = home->next;
      memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
      home->next = fresh;
      target->Init(key, value, sentinel);
    }
    return true;
  }
};
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
  typedef BSTScatterTableKernel<Traits> Kernel;
  void Rehash();

public:
  __forceinline void set(const typename Traits::Key &key,
                         const typename Traits::Value &value) {
    unsigned hash = Kernel::Hash(key);
    typename Kernel::NoOpPreviousValueFunctor previous;
    while (!this->SetAt(this->entries, hash, key, value, previous))
      Rehash();
  }
};

template <class K, class V> struct MultiBoundMap {
  typedef BSTScatterTableDefaultKVStorage Storage;
  typedef BSTScatterTableEntry<K, V, Storage> Entry;
  typedef BSTScatterTableTraits<K, V, Storage,
                                BSTScatterTableDefaultHashPolicy<K>,
                                BSTScatterTableHeapAllocator<Entry>, 8>
      Traits;
  void *allocator;
  BSTScatterTableBase<Traits> table;
};
typedef MultiBoundMap<Handle, NiPointer<BSMultiBoundNode>> ForwardMap;
typedef MultiBoundMap<BSMultiBoundNode *, Handle> ReverseMap;

// src: PC_PDB_2019 0x1403e26b0
BSMultiBoundNode *TESObjectCELL::AddMultiBoundRef(Handle ahRef,
                                                  bool abIsOverlapped) throw() {
  ScopedMemoryContext context;
  NiPointer<TESObjectREFR> spref(0);
  RefManager::GetSmartPointer(ahRef, spref);
  if (!pLoadedData || !spref.ptr ||
      (spref.ptr->objectReference != pBoundMarker &&
       spref.ptr->objectReference != pRoomMarker))
    return 0;
  BSMultiBoundNode *pmbnode = ExtraDataList_GetRoom(spref.ptr->extraList);
  BSMultiBound *bound;
  if (!pmbnode) {
    if (spref.ptr->objectReference == pRoomMarker) {
      pmbnode = TESObjectREFR_GetMultiBoundRoom(TESObjectREFR::MakeHandle(spref.ptr));
      if (!pmbnode) {
        if (spref.ptr->extraList->GetMasterRoom().bits && !abIsOverlapped) {
          bound = TESObjectREFR_GetMultiBound(ahRef);
          Handle hmasterRef = spref.ptr->extraList->GetMasterRoom();
          BSMultiBoundRoom *master = TESObjectREFR_GetMultiBoundRoom(hmasterRef);
          if (master) {
            BSMultiBoundRoom_AddJoinedMultiBound(master, bound);
            NiPointer<TESObjectREFR> spmasterRef(0);
            RefManager::GetSmartPointer(hmasterRef, spmasterRef);
            if (ExtraDataList_GetRoomLightingTemplate(spref.ptr->extraList) &&
                !ExtraDataList_GetRoomLightingTemplate(spmasterRef.ptr->extraList)) {
              ExtraDataList *dest = spmasterRef.ptr->extraList;
              ExtraDataList_SetRoomLightingTemplate(dest, ExtraDataList_GetRoomLightingTemplate(spref.ptr->extraList));
            }
          }
        }
        return 0;
      }
      bound = pmbnode->multiBound;
    } else {
      void *mem = NiAVObject_operator_new(sizeof(BSMultiBoundNode));
      pmbnode = mem ? BSMultiBoundNode_ctor(mem) : 0;
      bound = TESObjectREFR_GetMultiBound(ahRef);
      BSMultiBoundNode_SetMultiBound(pmbnode, bound);
    }
  } else
    bound = pmbnode->multiBound;
  BSMultiBoundShape *shape = bound->shape;
  if (!shape) {
    BGSPrimitive *primitive = ExtraDataList_GetPrimitive(spref.ptr->extraList);
    if (primitive) {
      NiPoint3 akangle;
      akangle.x = spref.ptr->angle.x;
      akangle.y = spref.ptr->angle.y;
      akangle.z = spref.ptr->angle.z;
      shape = primitive->methods->GetShape(primitive, akangle);
      bound->SetShape(shape);
    }
  }
  if (shape) {
    shape->methods->SetPosition(shape, spref.ptr->position);
    if (shape->methods->GetType(shape) == 2) {
      NiMatrix3 rot;
      shape->rotation = TESObjectREFR_GetOrientation(spref.ptr, rot);
    }
    BSMultiBoundNode_SetMultiBound(pmbnode, bound);
    static_cast<ForwardMap *>(TESObjectCELL_GetMultiboundRefMap(this))->table.set(ahRef, pmbnode);
    static_cast<ReverseMap *>(TESObjectCELL_GetRefMultiboundMap(this))->table.set(pmbnode, ahRef);
  }
  pmbnode->methods->UpdateNode(pmbnode);
  return pmbnode;
}
}   // namespace ns_TESObjectCELL_AddMultiBoundRef
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1403e3270  shared/tesforms/world/TESObjectCELL_Reference.cpp:734
struct TargetStruct
{
    uint8_t unk00[0x70];
    void* vtable;
    uint8_t unk78[8];
    uint32_t unk80;
};

extern "C" void* TESObjectCELL_GetFirstRefr_TESObjectCELL_Reference(TargetStruct* self)
{
    if (self->unk80 > 0)
    {
        void** vtable_ptr = (void**)self->vtable;
        return vtable_ptr[0];
    }

    return nullptr;
}

// @f4 0x1403e3290  shared/tesforms/world/TESObjectCELL_Reference.cpp:751
extern unsigned char TESForm_RTTI_Type_Descriptor[], TESObject_RTTI_Type_Descriptor[];
extern "C" void* TESForm_GetFormByEditorID_char(const void*);
extern "C" void* TESObjectCELL_GetFirstRefr_TESObject(void*, void*, bool);
void* TESObjectCELL_GetFirstRefr_char(void* self, const char* id, bool skipDeleted) {

    void* form = TESForm_GetFormByEditorID_char(id);
    void* obj = __RTDynamicCast(form, 0, TESForm_RTTI_Type_Descriptor, TESObject_RTTI_Type_Descriptor, 0);
    if (!obj) return 0;
    return TESObjectCELL_GetFirstRefr_TESObject(self, obj, skipDeleted);
}

// @f4 0x1403e3400  shared/tesforms/world/TESObjectCELL_Reference.cpp:807
namespace ns_TESObjectCELL_GetFirstRefrType {
class TESFileArray;
struct TESBoundObject
{
    const void* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Retain()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        const long countMask = 0x3ff;
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & countMask) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    TESBoundObject form;
    NiRefObject handle;
    uint64_t referenceStorage30;
    uint64_t referenceStorage38;
    uint64_t referenceStorage40;
    uint64_t referenceStorage48;
    uint64_t referenceStorage50;
    uint64_t referenceStorage58;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t referenceStorage70;
    uint64_t referenceStorage78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t referenceStorage88;
    uint64_t referenceStorage90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t referenceStorageA0;
    uint64_t referenceStorageA8;
    uint64_t referenceStorageB0;
    uint64_t pParentCell;
    uint64_t referenceStorageC0;
    uint64_t referenceStorageC8;
    uint64_t referenceStorageD0;
    uint64_t referenceStorageD8;
    TESBoundObject* data_pObjectReference;

    bool IsDeleted() const
    {
        return (static_cast<uint8_t>(form.iFormFlags >> 5) & uint8_t(1)) != 0;
    }
};

struct ObjectReferencePtr
{
    TESObjectREFR* reference;

    void Retain(TESObjectREFR* object)
    {
        if (object)
            object->handle.Retain();
        reference = object;
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct TESObjectCELL
{
    uint64_t collectionStorage00;
    uint64_t SourceFiles;
    uint64_t collectionStorage10;
    uint64_t collectionStorage18;
    uint64_t collectionStorage20;
    uint64_t strFullName;
    uint64_t GrassCreateLock;
    uint64_t GrassTaskLock;
    uint64_t collectionStorage40;
    uint64_t spExtraList;
    uint64_t pCellData;
    uint64_t pCellLand;
    uint64_t collectionStorage60;
    uint64_t pNavMeshes;
    ObjectReferencePtr* ReferencesA_pBuffer;
    uint32_t ReferencesA_iAllocSize;
    uint32_t allocationState;
    int32_t ReferencesA_iSize;
    TESObjectREFR* GetFirstRefrType(uint8_t type, bool skipDeleted);
};

void TESObjectCELL_CellRefLockEnter(TESObjectCELL* collection);
void TESObjectCELL_CellRefLockLeave(TESObjectCELL* collection);

TESObjectREFR* TESObjectCELL::GetFirstRefrType(uint8_t aType, bool abSkipDeleted)
{
    TESObjectCELL_CellRefLockEnter(this);
    ObjectReferencePtr result = {nullptr};
    for (ptrdiff_t index = ReferencesA_iSize - 1; index >= 0 && !result.reference; --index)
    {
        ObjectReferencePtr entry = ReferencesA_pBuffer[index];
        TESObjectREFR* reference = entry.reference;
        if (reference)
        {
            reference->handle.Retain();
            const TESBoundObject* baseForm = reference->data_pObjectReference;
            if (baseForm && (!abSkipDeleted || !reference->IsDeleted()) && baseForm->cFormType == aType)
                result.Retain(reference);
            entry.Release();
        }
    }
    TESObjectCELL_CellRefLockLeave(this);
    TESObjectREFR* reference = result.reference;
    result.Release();
    return reference;
}
}   // namespace ns_TESObjectCELL_GetFirstRefrType

// @f4 0x1403e3500  shared/tesforms/world/TESObjectCELL_Reference.cpp:2692
namespace ns_TESObjectCELL_RemoveDuplicateReferences {
struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject refBlock;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Object** array;
    uint64_t unk78;
    uint32_t count;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    void* typeInfo;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    void* unk100;
};

struct TypeInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
};

extern void* pDoorMarker;
extern void* pTravelMarker;
extern void* pSplineEndpointMarker;

void TESObjectCELL_CellRefLockEnter(Object* obj);
void TESObjectCELL_CellRefLockLeave(Object* obj);
void ExtraDataList_GetPrimitive(void* ptr);

int TESObjectCELL_RemoveDuplicateReferences(Object* obj)
{
    TESObjectCELL_CellRefLockEnter(obj);

    int index = (int)obj->count - 1;
    for (; index >= 0; --index) {
        Object* item = obj->array[index];
        if (item) {
            _InterlockedIncrement(&item->refBlock.m_uiRefCount);

            void* typeInfo = item->typeInfo;
            if (typeInfo != pDoorMarker &&
                typeInfo != pTravelMarker &&
                typeInfo != pSplineEndpointMarker &&
                ((TypeInfo*)typeInfo)->unk1a != 0x35) {
                ExtraDataList_GetPrimitive(item->unk100);
            }

            NiRefObject* refBlock = &item->refBlock;
            long remaining = _InterlockedDecrement(&refBlock->m_uiRefCount);
            if ((remaining & 0x3ff) == 0) {
                refBlock->DeleteThis();
            }
        }
    }

    TESObjectCELL_CellRefLockLeave(obj);
    return 0;
}
}   // namespace ns_TESObjectCELL_RemoveDuplicateReferences

// @f4 0x1403e3a40  shared/tesforms/world/TESObjectCELL_Reference.cpp:1850
namespace ns_TESObjectCELL_PerformCellNodeAttachHelper {
class NiNode;
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct TESObjectREFR;

class TESObjectCELL;
struct TESObjectREFR
{
    uint8_t pad0[0xb8];
    TESObjectCELL* pParentCell; // +0xb8
};

void* TESObjectCELL_PerformCellNodeAttach(void*, TESObjectREFR*, void*, int);

void* TESObjectCELL_PerformCellNodeAttachHelper(TESObjectREFR& aRef, NiNode* apParent, bool aMultiboundTest)
{
    if (aRef.pParentCell != 0)
    {
        return TESObjectCELL_PerformCellNodeAttach(aRef.pParentCell, &aRef, apParent, aMultiboundTest);
    }
    return aRef.pParentCell;
}
}   // namespace ns_TESObjectCELL_PerformCellNodeAttachHelper

// @f4 0x1403e3ad0  shared/tesforms/world/TESObjectCELL_Reference.cpp:2038
namespace ns_TESObjectCELL_RemoveMovingRef {
struct LOADED_CELL_DATA
{
    uint8_t unk00[0x120];
    BSTArrayHeapAllocator pendingHeap;   // +0x120
    BSTArrayBase pending;                // +0x130

    uint32_t FindPending(const ReferenceHandle& handle) const
    {
        const uint32_t count = pending.size;
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < count; ++index)
        {
            if (found != UINT32_MAX)
                break;
            if (static_cast<const ReferenceHandle*>(pendingHeap.data)[index].value == handle.value)
                found = index;
        }
        return found;
    }

    void RemovePendingAt(uint32_t index)
    {
        uint32_t following = pending.size - index - 1;
        uint32_t moveCount = following < 1 ? following : 1;
        pending.MoveItems(pendingHeap.data, index, pending.size - moveCount, moveCount, sizeof(ReferenceHandle));
        --pending.size;
    }
};

struct TESObjectCELL
{
    uint8_t unk00[0xd0];
    LOADED_CELL_DATA* pLoadedData;
    void RemoveMovingRef(const ReferenceHandle& handle);
};

extern __declspec(thread) int32_t etMemContextS;

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void TESObjectCELL::RemoveMovingRef(const ReferenceHandle& ahRef)
{
    AllocationContext scope;
    scope.Enter(0x67);
    uint32_t index = pLoadedData->FindPending(ahRef);
    if (index != UINT32_MAX)
        pLoadedData->RemovePendingAt(index);
    scope.Leave();
}
}   // namespace ns_TESObjectCELL_RemoveMovingRef

// @f4 0x1403e3c00  shared/tesforms/world/TESObjectCELL_Reference.cpp:621
namespace ns_TESObjectCELL_KillQueuedAttachSystem {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    void BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(void* p);
    void BSTArray_Clear_QueuedNodeAttaches(void* p, bool freeMem);
    void BSTArrayBase_dtor(void* p);
    void BSTArrayHeapAllocator_dtor(void* p);
}

struct ScopedContextGuard {
    uint32_t prev;
    ScopedContextGuard(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~ScopedContextGuard() {
        etMemContextS = prev;
    }
};

struct ArrayAllocDtor {
    BSTArrayHeapAllocator alloc;
    ~ArrayAllocDtor() {
        BSTArrayHeapAllocator_dtor(&alloc);
    }
};

struct ArrayBaseDtor {
    BSTArrayBase base;
    ~ArrayBaseDtor() {
        BSTArrayBase_dtor(&base);
    }
};

struct QueuedArray {
    ArrayAllocDtor alloc;
    ArrayBaseDtor base;
    ~QueuedArray() {
        BSTArray_Clear_QueuedNodeAttaches(this, true);
    }
};

struct QueuedScatterTable {
    uint8_t data[0x30];
    ~QueuedScatterTable() {
        BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(this);
    }
};

struct QueuedCellAttaches {
    uint8_t pad00[0x08];
    QueuedArray attaches;
    uint8_t pad20[0x08];
    QueuedScatterTable table;
};

extern "C" QueuedCellAttaches* BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;

class TESObjectCELL {
private:
    static void KillQueuedAttachSystem();
};

// src: PC_PDB_2019 0x1403e3c00
void TESObjectCELL::KillQueuedAttachSystem() {
    ScopedContextGuard guard(0x67);
    if (BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager) {
        BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager->~QueuedCellAttaches();
        BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager = 0;
    }
}
}   // namespace ns_TESObjectCELL_KillQueuedAttachSystem

// @f4 0x1403e3d30  shared/tesforms/world/TESObjectCELL_Reference.cpp:352
namespace ns_QueuedNodeAttaches_QueueAttach {
// Handle to a reference (ObjectRefHandle).
struct RefHandle
{
    RefHandle() : value(0) {}

    uint32_t value;
};

class Actor;

// One tracked actor: its handle and a flag.
struct QueuedAttachData
{
    QueuedAttachData(Actor* actor, bool flag);

    RefHandle handle;  // 0x00
    bool flag;         // 0x04
};

// The actor's process data; 0x28 holds its middle-high part.
struct ActorProcess
{
    uint8_t pad00[0x28];
    void* middleHigh;  // 0x28
};

// An actor: slot 140 returns its process data.
class Actor
{
public:
    virtual void Function000();
    virtual void Function001();
    virtual void Function002();
    virtual void Function003();
    virtual void Function004();
    virtual void Function005();
    virtual void Function006();
    virtual void Function007();
    virtual void Function008();
    virtual void Function009();
    virtual void Function010();
    virtual void Function011();
    virtual void Function012();
    virtual void Function013();
    virtual void Function014();
    virtual void Function015();
    virtual void Function016();
    virtual void Function017();
    virtual void Function018();
    virtual void Function019();
    virtual void Function020();
    virtual void Function021();
    virtual void Function022();
    virtual void Function023();
    virtual void Function024();
    virtual void Function025();
    virtual void Function026();
    virtual void Function027();
    virtual void Function028();
    virtual void Function029();
    virtual void Function030();
    virtual void Function031();
    virtual void Function032();
    virtual void Function033();
    virtual void Function034();
    virtual void Function035();
    virtual void Function036();
    virtual void Function037();
    virtual void Function038();
    virtual void Function039();
    virtual void Function040();
    virtual void Function041();
    virtual void Function042();
    virtual void Function043();
    virtual void Function044();
    virtual void Function045();
    virtual void Function046();
    virtual void Function047();
    virtual void Function048();
    virtual void Function049();
    virtual void Function050();
    virtual void Function051();
    virtual void Function052();
    virtual void Function053();
    virtual void Function054();
    virtual void Function055();
    virtual void Function056();
    virtual void Function057();
    virtual void Function058();
    virtual void Function059();
    virtual void Function060();
    virtual void Function061();
    virtual void Function062();
    virtual void Function063();
    virtual void Function064();
    virtual void Function065();
    virtual void Function066();
    virtual void Function067();
    virtual void Function068();
    virtual void Function069();
    virtual void Function070();
    virtual void Function071();
    virtual void Function072();
    virtual void Function073();
    virtual void Function074();
    virtual void Function075();
    virtual void Function076();
    virtual void Function077();
    virtual void Function078();
    virtual void Function079();
    virtual void Function080();
    virtual void Function081();
    virtual void Function082();
    virtual void Function083();
    virtual void Function084();
    virtual void Function085();
    virtual void Function086();
    virtual void Function087();
    virtual void Function088();
    virtual void Function089();
    virtual void Function090();
    virtual void Function091();
    virtual void Function092();
    virtual void Function093();
    virtual void Function094();
    virtual void Function095();
    virtual void Function096();
    virtual void Function097();
    virtual void Function098();
    virtual void Function099();
    virtual void Function100();
    virtual void Function101();
    virtual void Function102();
    virtual void Function103();
    virtual void Function104();
    virtual void Function105();
    virtual void Function106();
    virtual void Function107();
    virtual void Function108();
    virtual void Function109();
    virtual void Function110();
    virtual void Function111();
    virtual void Function112();
    virtual void Function113();
    virtual void Function114();
    virtual void Function115();
    virtual void Function116();
    virtual void Function117();
    virtual void Function118();
    virtual void Function119();
    virtual void Function120();
    virtual void Function121();
    virtual void Function122();
    virtual void Function123();
    virtual void Function124();
    virtual void Function125();
    virtual void Function126();
    virtual void Function127();
    virtual void Function128();
    virtual void Function129();
    virtual void Function130();
    virtual void Function131();
    virtual void Function132();
    virtual void Function133();
    virtual void Function134();
    virtual void Function135();
    virtual void Function136();
    virtual void Function137();
    virtual void Function138();
    virtual void Function139();
    virtual ActorProcess* GetProcess();

    RefHandle TESObjectREFR_GetHandle();
};

inline QueuedAttachData::QueuedAttachData(Actor* actor, bool flag) : handle(actor->TESObjectREFR_GetHandle()), flag(flag)
{
}

// Array of tracked actors.
struct TrackedActorArray
{
    void* data;
    uint32_t capacity;
    uint32_t size;
};

int Find_QueuedAttachData(TrackedActorArray* array, const RefHandle& handle, bool (*matches)(const QueuedAttachData&, const RefHandle&));
QueuedAttachData* BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Reserve(TrackedActorArray* array);
void LockChildAccess(void* middleHigh);
bool QueuedNodeAttaches_FindAttachData_address(const QueuedAttachData& entry, const RefHandle& handle);

// Keeps a list of tracked actors at 0x10.
struct QueuedNodeAttaches
{
    uint8_t pad00[0x10];
    TrackedActorArray actors;  // 0x10

    void QueuedNodeAttaches_QueueAttach(Actor* actor, bool flag);
};

// Starts tracking an actor unless it is already in the list.
void QueuedNodeAttaches::QueuedNodeAttaches_QueueAttach(Actor* aChildRef, bool aRunMultiboundTest)
{
    if (Find_QueuedAttachData(&actors, aChildRef->TESObjectREFR_GetHandle(), QueuedNodeAttaches_FindAttachData_address) == -1)
    {
        QueuedAttachData entry(aChildRef, aRunMultiboundTest);
        ActorProcess* process = aChildRef->GetProcess();
        if (process->middleHigh)
        {
            LockChildAccess(process->middleHigh);
        }
        QueuedAttachData* slot = BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Reserve(&actors);
        if (slot)
        {
            slot->handle = entry.handle;
            slot->flag = entry.flag;
        }
    }
}
}   // namespace ns_QueuedNodeAttaches_QueueAttach

// @f4 0x1403e3dd0  shared/tesforms/world/TESObjectCELL_Reference.cpp:363
namespace ns_QueuedNodeAttaches_UnqueueAttach {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle; the copy keeps the handle out of registers as in the game)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // the invalid reference handle


// Objects stored in pages of PAGE_SIZE, each page ending with the link to the next.
// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, PAGE_SIZE>)
template <class T, class Allocator, int PAGE_SIZE>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char* Begin() { return kItems; }
        char* End() { return kItems + sizeof(T) * PAGE_SIZE; }

        char kItems[sizeof(T) * PAGE_SIZE];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
        iterator(const iterator& arRhs) : pPos(arRhs.pPos), pPage(arRhs.pPage) {}

        bool operator!=(const iterator& arRhs) const { return pPos != arRhs.pPos; }
        T& operator*() const { return *reinterpret_cast<T*>(pPos); }
        iterator& operator++()
        {
            pPos += sizeof(T);
            if (pPos >= pPage->End())
            {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->Begin();
            }
            return *this;
        }

        char* pPos;
        Page* pPage;
    };

    // The add position, moved to the next page when the current one is full.
    char* QAddPos() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->End() && pCurr->pNext)
            pPos = pCurr->pNext->Begin();
        return pPos;
    }

    iterator begin() const { return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead); }
    iterator end() const { return iterator(QAddPos(), 0); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

namespace
{
    // A node attach waiting for its reference: the reference's handle and the attach data.
    struct QueuedAttach
    {
        BSPointerHandle<TESObjectREFR> hRef;    // 00
        unsigned int uiData;                    // 04
    };

    // src: PC_PDB_2019 (QueuedNodeAttaches, in TESObjectCELL_Reference.cpp)
    class QueuedNodeAttaches
    {
    public:
        void UnqueueAttach(TESObjectREFR& aChildRef);

        void* pVtable;                                                          // 00
        BSTObjectArena<QueuedAttach, BSTObjectArenaScrapAlloc, 128> kQueue;     // 08
    };

    // Drops the queued attach of a reference: its handle becomes the invalid handle.
    // src: PC_PDB_2019 0x1403e3dd0
    void QueuedNodeAttaches::UnqueueAttach(TESObjectREFR& aChildRef)
    {
        const BSPointerHandle<TESObjectREFR> handle = aChildRef.GetHandle();
        BSTObjectArena<QueuedAttach, BSTObjectArenaScrapAlloc, 128>::iterator it = kQueue.begin();
        const BSTObjectArena<QueuedAttach, BSTObjectArenaScrapAlloc, 128>::iterator itEnd = kQueue.end();
        for (; it != itEnd; ++it)
        {
            if ((*it).hRef.kHandle.uiBits == handle.kHandle.uiBits)
            {
                (*it).hRef = BSUntypedPointerHandle_21_5_hNull;
                return;
            }
        }
    }
}
}   // namespace ns_QueuedNodeAttaches_UnqueueAttach

// @f4 0x1403e3eb0  shared/tesforms/world/TESObjectCELL_Reference.cpp:379
// Same code as 0x1400be580 (matched). Original name unknown.
bool QueuedNodeAttaches_FindAttachData(const unsigned int* left, const unsigned int* right)
{
    return *left == *right;
}

// @f4 0x1403e3ec0  shared/tesforms/world/TESObjectCELL_Reference.cpp:418
namespace ns_QueuedCellAttachManager_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

class Singleton;
extern Singleton* BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;
extern char BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint[];

struct Registrar
{
    explicit Registrar(Singleton* self) throw() { BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager = self; }

    char pad00[8];
};

class Singleton : public Registrar
{
public:
    Singleton() throw();

    LocalBSTArray<void*> array;    // 0x08
    char pad20[0xc];
    uint32_t value2c[2];                // 0x2c
    uint32_t value34;                   // 0x34
    void* table;                        // 0x38
    char pad40[8];
    uint64_t value48;                   // 0x48
    uint32_t value50;                   // 0x50
};

Singleton::Singleton() throw() : Registrar(this)
{
    value2c[0] = value2c[1] = 0;
    value34 = 0;
    table = BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint;
    value48 = 0;
    value50 = 0;
}
}   // namespace ns_QueuedCellAttachManager_ctor

// @f4 0x1403e3f20  shared/tesforms/world/TESObjectCELL_Reference.cpp:426
namespace ns_QueuedCellAttachManager_Clear {
struct ClearableTable;

struct QueuedCellAttachManager {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    uint32_t lock;
    void Clear();
};
void QueuedCellAttachManager_ClearImpl(ClearableTable*);

void QueuedCellAttachManager::Clear()
{
    uint32_t* spinLock = &lock;
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange(spinLock, 1, 0) != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();
    QueuedCellAttachManager_ClearImpl(reinterpret_cast<ClearableTable*>(this));
    if (spinLock != 0)
    {
        _mm_mfence();
        _InterlockedExchange(spinLock, 0);
    }
}
}   // namespace ns_QueuedCellAttachManager_Clear

// @f4 0x1403e4140  shared/tesforms/world/TESObjectCELL_Reference.cpp:457
struct State {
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
    long lock;
};

void QueuedCellAttachManager_UnqueueAttachImpl(State* object, void* arg2, void* arg3);

void QueuedCellAttachManager_UnqueueAttach_NiPointer(State* object, void* aChildRef, void* arspTargetParent)
{
    long* lock = &object->lock;
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    QueuedCellAttachManager_UnqueueAttachImpl(object, aChildRef, arspTargetParent);

    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}

// @f4 0x1403e4660  shared/tesforms/world/TESObjectCELL_Reference.cpp:538
namespace ns_QueuedCellAttachManager_ClearImpl {
struct ClearEntry {
    uint32_t key;
    uint32_t unk04;
    void* value;
};

struct QueuedCellAttachManager {
    uint8_t unk00[0x08];
    uint8_t unk08[0x24];
    uint32_t count;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38[0x10];
    ClearEntry* buckets;
    void ClearImpl();
};

void BSTArray_Clear_QueuedNodeAttaches(void* obj, bool flag);
void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(uint32_t* key, uint32_t* value);

void QueuedCellAttachManager::ClearImpl()
{
    BSTArray_Clear_QueuedNodeAttaches(&unk08, true);

    ClearEntry* entry = buckets;
    uint32_t remaining;
    if (entry != 0) {
        remaining = count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->value != 0) {
                    uint32_t key = entry->key;
                    BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(&key, &entry->unk04);
                    entry->value = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
    } else {
        remaining = 0;
        count = 0;
    }
    unk30 = count;
    unk34 = count;
}
}   // namespace ns_QueuedCellAttachManager_ClearImpl

// @f4 0x1403e46f0  shared/tesforms/world/TESObjectCELL_Reference.cpp:548
namespace ns_QueuedCellAttachManager_QueueAttachImpl {
class NiNode : public NiRefObject {
public:
  void Release() {
    if (!_InterlockedDecrement(&m_uiRefCount))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    T *object = other.ptr;
    if (object)
      object->IncRefCount();
    ptr = object;
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
extern RefHandle *TESObjectREFR_GetHandle(TESObjectREFR *, RefHandle *) throw();
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned) throw();
extern void BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(void *) throw();
extern void LockChildAccess(NiNode &) throw();

namespace {
class QueuedAttachData;
struct AttachArena {
  struct Page;
  Page *firstPage;
  Page **nextPage;
  Page *currentPage;
  QueuedAttachData *nextItem;
  QueuedAttachData *end;
  QueuedAttachData *freeList;
  unsigned count;
  AttachArena()
      : firstPage(0), nextPage(&firstPage), currentPage(0), nextItem(0), end(0),
        freeList(0), count(0) {}
  ~AttachArena() { BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(this); }
};
class QueuedNodeAttaches {
  NiPointer<NiNode> parent;
  QueuedAttachData *firstAttach;
  AttachArena attaches;

public:
  explicit QueuedNodeAttaches(const NiPointer<NiNode> &node)
      : parent(node), firstAttach(0) {}
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *storage) {
    MemoryManager::Instance().Deallocate(storage, false);
  }
  void QueueAttach(TESObjectREFR &, bool) throw();
};
typedef std::unique_ptr<QueuedNodeAttaches> Attachment;
struct AttachArray : BSTArrayHeapAllocator, BSTArrayBase {
  Attachment &operator[](unsigned i) const {
    return static_cast<Attachment *>(data)[i];
  }
  const Attachment *items() const {
    return static_cast<const Attachment *>(data);
  }
  template <class Predicate>
  unsigned find(const NiPointer<NiNode> &node, Predicate &predicate) const {
    unsigned uilistIndex = ~0u;
    const unsigned count = size;
    for (unsigned i = 0; i < count && uilistIndex == ~0u; ++i) {
      if (predicate(items()[i], node))
        uilistIndex = i;
    }
    return uilistIndex;
  }
  void append(Attachment &&value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    unsigned index = AddUninitialized(allocator, capacity, sizeof(Attachment));
    new (static_cast<Attachment *>(data) + index) Attachment(std::move(value));
  }
};
class CellIndex {
  unsigned allocatorState[8];
  void *entries;
  struct NoOpPreviousValueFunctor {};
  bool BSTScatterTableKernel_SetAt_BGSLocation(void *, unsigned, const RefHandle &, const unsigned &,
                     NoOpPreviousValueFunctor &) throw();
  void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint() throw();

public:
  static unsigned Hash(const RefHandle &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key.iBits, 0);
    return hash;
  }
  void set(const RefHandle &key, const unsigned &value) {
    unsigned crc = Hash(key);
    NoOpPreviousValueFunctor previous;
    while (!BSTScatterTableKernel_SetAt_BGSLocation(entries, crc, key, value, previous))
      BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint();
  }
};
class QueuedCellAttachManager {
  void *queueState;
  AttachArray lists;
  void *pendingState;
  CellIndex byChild;
  static bool FindAttachList(const Attachment &,
                             const NiPointer<NiNode> &) throw();
  void QueueAttachImpl(const NiPointer<NiNode> &apParentNode,
                       TESObjectREFR &aChildRef,
                       bool aRunMultiboundTest) throw();
};
// src: PC_PDB_2019 0x1403e46f0
void QueuedCellAttachManager::QueueAttachImpl(
    const NiPointer<NiNode> &apParentNode, TESObjectREFR &aChildRef,
    bool aRunMultiboundTest) throw() {
  unsigned uilistIndex = lists.find(apParentNode, FindAttachList);
  if (uilistIndex == ~0u) {
    Attachment list(new QueuedNodeAttaches(apParentNode));
    uilistIndex = lists.size;
    lists.append(std::move(list));
    if (apParentNode.ptr)
      LockChildAccess(*apParentNode.ptr);
  }
  lists[uilistIndex]->QueueAttach(aChildRef, aRunMultiboundTest);
  RefHandle handle;
  byChild.set(*TESObjectREFR_GetHandle(&aChildRef, &handle), uilistIndex);
}
} // namespace
}   // namespace ns_QueuedCellAttachManager_QueueAttachImpl

// @f4 0x1403e4940  shared/tesforms/world/TESObjectCELL_Reference.cpp:568
namespace ns_QueuedCellAttachManager_UnqueueAttachImpl {

// src: PC_PDB_2019 (class NiNode)
class NiNode : public NiRefObject
{
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (class TESObjectREFR)
class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTHashMap<ObjectRefHandle, unsigned int>: the capacity at 0x0c, the free count at 0x10,
// the end-of-chain entry at 0x18, the entries at 0x28)
class RefIndexMap
{
public:
    struct Entry
    {
        ObjectRefHandle kKey;
        unsigned int uiValue;
        Entry* pNext;
    };

    // The entry of the key, or null.
    __forceinline Entry* Find(const ObjectRefHandle& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey.iBits, 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey.iBits == arKey.iBits)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    // Copies the key's value to aruiValue; whether the key is in the map.
    __forceinline bool GetAt(const ObjectRefHandle& arKey, unsigned int& aruiValue) const
    {
        Entry* pEntry = Find(arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aruiValue = pEntry->uiValue;
        return bFound;
    }

    // Removes the key's entry; the next entry of its chain moves into its place.
    __forceinline void Remove(const ObjectRefHandle& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey.iBits, 0);
        if (!pEntries)
            return;
        Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return;
        Entry* pPrevious = 0;
        do
        {
            if (pEntry->kKey.iBits == arKey.iBits)
            {
                Entry* pNext = pEntry->pNext;
                if (pNext == pSentinel)
                {
                    if (pPrevious)
                        pPrevious->pNext = pSentinel;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    unsigned int uiFree;       // 0x10
    char cData14[0x04];
    Entry* pSentinel;          // 0x18
    char cData20[0x08];
    Entry* pEntries;           // 0x28
};

namespace
{
    // src: PC_PDB_2019 (class QueuedNodeAttaches: the node the queued references attach to)
    class QueuedNodeAttaches
    {
    public:
        void UnqueueAttach(TESObjectREFR& arRef);

        NiPointer<NiNode> spNode;   // 0x00
    };

    // src: PC_PDB_2019 (class QueuedCellAttachManager)
    class QueuedCellAttachManager
    {
    private:
        void UnqueueAttachImpl(TESObjectREFR& aChildRef, NiPointer<NiNode>& arspTargetParent);

        void* pUnknown00;
        std::unique_ptr<QueuedNodeAttaches>* pAttachLists;  // 0x08: BSTArray<std::unique_ptr<QueuedNodeAttaches>>
        unsigned int uiAttachCapacity;       // 0x10
        char cData14[0x04];
        unsigned int uiAttachCount;          // 0x18
        char cData1C[0x04];
        RefIndexMap kRefIndexMap;            // 0x20: each reference's index in the attach lists
    };
}

// Takes a reference out of its queued attach list and hands back the node it was to attach to.
// src: PC_PDB_2019 0x1403e4940
void QueuedCellAttachManager::UnqueueAttachImpl(TESObjectREFR& aChildRef, NiPointer<NiNode>& arspTargetParent)
{
    arspTargetParent = 0;
    const ObjectRefHandle refHandle = aChildRef.GetHandle();
    unsigned int uiIndex;
    if (kRefIndexMap.GetAt(refHandle, uiIndex) && uiIndex <= uiAttachCount)
    {
        const std::unique_ptr<QueuedNodeAttaches>& rpAttaches = pAttachLists[uiIndex];
        arspTargetParent = rpAttaches->spNode;
        rpAttaches->UnqueueAttach(aChildRef);
        kRefIndexMap.Remove(refHandle);
    }
}
}   // namespace ns_QueuedCellAttachManager_UnqueueAttachImpl

// @f4 0x1403e4af0  shared/tesforms/world/TESObjectCELL_Reference.cpp:592

extern "C" bool QueuedCellAttachManager_FindAttachList(void** self, void** other)
{
    RefCounted* obj = *reinterpret_cast<RefCounted**>(*self);
    RefCounted* acquired = nullptr;
    if (obj != nullptr) {
        acquired = obj;
        _InterlockedIncrement(&acquired->refCount);
    }
    bool equal = (*other == acquired);
    if (acquired != nullptr) {
        if (_InterlockedDecrement(&acquired->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(acquired);
            reinterpret_cast<void(*)(RefCounted*)>(vtbl[1])(acquired);
        }
    }
    return equal;
}

// @f4 0x1403e4b40  shared/tesforms/world/TESObjectCELL_Reference.cpp:601
namespace ns_QueuedCellAttachManager_RunCellAttachJob {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class NiRefObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Member_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor
{
    char pad[0x10];
    ~Member_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor() throw();
};

struct Ptr
{
    NiRefObject* object;

    ~Ptr() throw()
    {
        NiRefObject* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
};

struct Node
{
    Ptr object;           // 0x00
    char pad08[8];
    Member_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor member;    // 0x10

    static void operator delete(void* p) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
};

void QueuedNodeAttaches_PerformAttaches(Node* node) throw();

void QueuedCellAttachManager_RunCellAttachJob(Node* apQueuedNodeAttaches)
{
    QueuedNodeAttaches_PerformAttaches(apQueuedNodeAttaches);
    delete apQueuedNodeAttaches;
}
}   // namespace ns_QueuedCellAttachManager_RunCellAttachJob

// @f4 0x1403e4bb0  shared/tesforms/world/TESObjectCELL_Reference.cpp:1996
namespace ns_TESObjectCELL_Reference_lambda_929c5b2e_operator_call {
struct RefCounted {
    void** vtable;
    long refCount;
};

struct TESObjectREFR {
    void** vtable;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted ref;
};

struct Secondary {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t kind;
};

struct Block {
    uint32_t value;
    uint32_t code;
};
struct RefrRef { TESObjectREFR* p0; };

extern "C" void* tes_2;

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Block* block, RefrRef* result);
extern "C" Secondary* TESForm_GetFormByNumericID(uint32_t code);
extern "C" bool TES_IsCellLoaded(void* global, Secondary* cell, int zero);
extern "C" void TESObjectCELL_AddAnimatedRef(Secondary* cell, TESObjectREFR* refr);
extern "C" void TESObjectCELL_RemoveAnimatedRef(Secondary* cell, uint32_t* value, TESObjectREFR* refr, int zero);
extern "C" void TESObjectCELL_AddMovingRef(Secondary* cell, uint32_t* value);
extern "C" void TESObjectCELL_RemoveMovingRef(Secondary* cell, uint32_t* value);

int TESObjectCELL_Reference_lambda_929c5b2e_operator_call(void* unused, Block* block, uint32_t aOpFlags)
{
    RefrRef spref;
    spref.p0 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(block, &spref);
    Secondary* cell = TESForm_GetFormByNumericID(block->code);
        Secondary* valid = cell;
    if (cell == 0 || cell->kind != 0x3f)
        valid = 0;

    RefrRef target = spref;
    if (target.p0 != 0)
    {
        if (TES_IsCellLoaded(tes_2, valid, 0))
        {
            if (((void* (*)(TESObjectREFR*))target.p0->vtable[140])(target.p0) != 0)
            {
                if (aOpFlags & 1)
                    TESObjectCELL_AddAnimatedRef(valid, target.p0);
                if (aOpFlags & 2)
                {
                    uint32_t value = block->value;
                    TESObjectCELL_RemoveAnimatedRef(valid, &value, target.p0, 0);
                }
                if (aOpFlags & 4)
                {
                    uint32_t value = block->value;
                    TESObjectCELL_AddMovingRef(valid, &value);
                }
                if (aOpFlags & 8)
                {
                    uint32_t value = block->value;
                    TESObjectCELL_RemoveMovingRef(valid, &value);
                }
            }
        }

        RefCounted* ref = &target.p0->ref;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ((void (*)(RefCounted*))ref->vtable[1])(ref);
    }

    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_Reference_lambda_929c5b2e_operator_call

// @f4 0x1403e4cc0  shared/tesforms/world/TESObjectCELL_Reference.cpp:2013
namespace ns_TESObjectCELL_Reference_lambda_929c5b2e_helper_func_cdecl {
uint64_t TESObjectCELL_Reference_lambda_929c5b2e_operator_call(uint32_t, uint64_t, uint32_t);

uint64_t TESObjectCELL_Reference_lambda_929c5b2e_helper_func_cdecl(uint64_t aRefData, uint64_t aOpFlags)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(aRefData);
    localState1.value1 = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(aRefData + 0x4);
    localState1.value2 = value3;
    const uint64_t callResult1 = TESObjectCELL_Reference_lambda_929c5b2e_operator_call(0, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(aOpFlags));
    return callResult1;
}
}   // namespace ns_TESObjectCELL_Reference_lambda_929c5b2e_helper_func_cdecl

// @f4 0x1403e4d00  shared/tesforms/world/TESObjectCELL_Reference.cpp:2054
namespace ns_IsValidAnimRef {
class TESObjectREFR;

class TESObjectREFR
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void V50();
	virtual void V51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void V76();
	virtual void V77();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void V112();
	virtual void V113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual void V139();
	virtual unsigned __int64 V140();
};

unsigned char IsValidAnimRef(unsigned __int64 apData, TESObjectREFR* apRef)
{
	if (apData)
	{
	if (apRef)
	{
	unsigned __int64 r0 = apRef->V140();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_IsValidAnimRef

// @f4 0x1403e4e90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectCELL_Reference_lambda_da515d7c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCELL_Reference_lambda_da515d7c_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectCELL_Reference_lambda_da515d7c_operator_call

// @f4 0x1403e4f10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectCELL_Reference_lambda_1ae13d19_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCELL_Reference_lambda_1ae13d19_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectCELL_Reference_lambda_1ae13d19_operator_call

// @f4 0x1403e4f90  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectCELL_Reference_lambda_4a3854ac_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1403e5020  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCELL_Reference_lambda_21f68619_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESObjectCELL_Reference_lambda_21f68619_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectCELL_Reference_lambda_21f68619_operator_call

// @f4 0x1403e5070  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCELL_Reference_lambda_21f68619_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectCELL_Reference_lambda_21f68619_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectCELL_Reference_lambda_21f68619_helper_func_cdecl

// @f4 0x1403e5110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCELL_Reference_lambda_8b1690be_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectCELL_Reference_lambda_8b1690be_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectCELL_Reference_lambda_8b1690be_operator_call

// @f4 0x1403e5130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCELL_Reference_lambda_8b1690be_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESObjectCELL_Reference_lambda_8b1690be_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectCELL_Reference_lambda_8b1690be_helper_func_cdecl

// @f4 0x1403e51c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectCELL_Reference_lambda_ba57f66f_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(DispatchSink* sink, Record* record);

bool TESObjectCELL_Reference_lambda_ba57f66f_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_ModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectCELL_Reference_lambda_ba57f66f_operator_call

// @f4 0x1403e5210  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectCELL_Reference_lambda_ba57f66f_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1403e5360  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add_TESObjectREFR {
// A reference-counted object the array keeps pointers to.
struct TESObjectREFR {
    void* dispatch;
    uint64_t unk08[4];
    long m_uiRefCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct LocalObjectPointer {
    TESObjectREFR* object;

    explicit LocalObjectPointer(TESObjectREFR* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->m_uiRefCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add_TESObjectREFR(ObjectPointerArray* array, TESObjectREFR* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(LocalObjectPointer));
    if (index != uint32_t(-1))
        new (static_cast<LocalObjectPointer*>(array->data) + index) LocalObjectPointer(aP0);
    return index;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add_TESObjectREFR

// @f4 0x1403e53d0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator {
// One entry: a key and its value.
struct AnimatedRefObject
{
    uint32_t rHandle;
    uint32_t NumSkipFrames;
};

// BSTArray<KeyedEntry> laid out as allocator then count.
struct KeyedEntryArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10

    // Index of the entry with the same key, or -1.
    uint32_t Find(const AnimatedRefObject& entry) const
    {
        uint32_t index = (uint32_t)-1;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<AnimatedRefObject*>(allocator.data)[i].rHandle == entry.rHandle)
                index = i;
        }
        return index;
    }

    // Appends a copy of the entry; returns its index, or -1 when the array cannot grow.
    uint32_t Append(const AnimatedRefObject& entry)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(AnimatedRefObject));
        if (index != (uint32_t)-1)
        {
            AnimatedRefObject* slot = static_cast<AnimatedRefObject*>(allocator.data) + index;
            if (slot)
            {
                slot->rHandle = entry.rHandle;
                slot->NumSkipFrames = entry.NumSkipFrames;
            }
        }
        return index;
    }

    uint32_t AddUnique_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator(const AnimatedRefObject& entry);
};

// Returns the index of the entry with the same key, appending a copy when there is none (-1 on failure).
uint32_t KeyedEntryArray::AddUnique_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator(const AnimatedRefObject& arValue)
{
    uint32_t index = Find(arValue);
    if (index == (uint32_t)-1)
    {
        index = Append(arValue);
    }
    return index;
}
}   // namespace ns_AddUnique_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator

// @f4 0x1403e5470  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSMultiBoundNode_TESObjectCELL_Reference: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSMultiBoundNode_TESObjectCELL_Reference(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1403e5490  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSMultiBoundNode_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSMultiBoundNode_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSMultiBoundNode_BSIntToType

// @f4 0x1403e54b0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESObjectCELL_Reference: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESObjectCELL_Reference(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1403e54d0  bscore/BSCRC32.h:96
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint_BSIntToType(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *source, scale);
    return value;
}

// @f4 0x1403e5510  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_NiNode {
struct ScatterTableEntry
{
    uint32_t key;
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_NiNode

// @f4 0x1403e55e0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_TESForm {
struct ScatterTableEntry
{
    uint32_t key;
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_TESForm

// @f4 0x1403e5710  bscore/bstarrayalg.h:197
namespace ns_Find_LOADED_CELL_DATA_AnimatedRefObject_ArrayEqualFunctor {
struct Entry
{
    uint32_t id;                // 0x00
    uint32_t value;             // 0x04
};

struct EntryArray
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10
};

// Returns the index (from start on) of the entry with the given id, or -1.
int Find_LOADED_CELL_DATA(EntryArray* arArray, const uint32_t* arValue, uint32_t aiStartIndex)
{
    int index = -1;
    uint32_t count = arArray->size;
    for (uint32_t i = aiStartIndex; i < count; ++i)
    {
        if (index != -1)
            break;
        if (arArray->data[i].id == *arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_LOADED_CELL_DATA_AnimatedRefObject_ArrayEqualFunctor

// @f4 0x1403e5760  bscore/bstarrayalg.h:220
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x1403e57b0  bscore/bstarrayalg.h:197
namespace ns_Find_unique_ptr {
namespace {
class QueuedNodeAttaches;
}

class NiNode;


template <class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>&, const Value&, unsigned, Predicate&);

typedef std::unique_ptr<QueuedNodeAttaches> Attachment;
typedef NiPointer<NiNode> NodePointer;
typedef bool AttachmentPredicate(const Attachment&, const NodePointer&);

// src: PC_PDB_2019 0x1403e57b0
template <>
unsigned Find<Attachment, AttachmentPredicate, BSTArrayHeapAllocator, NodePointer>(
    const BSTArray<Attachment, BSTArrayHeapAllocator>& arArray, const NodePointer& arValue,
    unsigned aiStartIndex, AttachmentPredicate& arFunctor)
{
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(static_cast<const Attachment*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace ns_Find_unique_ptr

// @f4 0x1403e5820  bscore/bstarrayalg.h:226
namespace ns_Find_QueuedAttachData {
struct QueueRecord
{
    void* payload;
};

struct QueuePage
{
    QueueRecord records[128];
    QueuePage* next;
};

struct QueueIterator
{
    QueueRecord* record;
    QueuePage* page;

    QueueIterator(QueueRecord* position, QueuePage* owner)
        : record(owner ? position : 0), page(owner) {}

    explicit QueueIterator(QueueRecord* finish) : record(finish), page(0) {}

    void Advance()
    {
        ++record;
        if (record >= page->records + 128)
        {
            page = page->next;
            if (page)
            {
                record = page->records;
            }
        }
    }

    bool operator!=(const QueueIterator& other) const
    {
        return record != other.record;
    }
};

struct PagedQueue
{
    QueuePage* firstPage;
    QueuePage** appendLink;
    QueuePage* lastPage;
    QueuePage* freePages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;

    QueueIterator End() const
    {
        QueueRecord* finish = writeCursor;
        if (lastPage && finish >= lastPage->records + 128 && lastPage->next)
        {
            finish = lastPage->next->records;
        }
        return QueueIterator(finish);
    }

    QueueIterator Begin() const
    {
        return readCursor == writeCursor
            ? End()
            : QueueIterator(readCursor, firstPage);
    }
};

typedef bool (*QueuePredicate)(const QueueRecord* record, void* context);

int32_t Find_QueuedAttachData(const PagedQueue* arObjectArena, void* arValue, QueuePredicate arFunctor)
{
    int32_t index = 0;
    QueueIterator current = arObjectArena->Begin();
    const QueueIterator end = arObjectArena->End();
    for (; current != end; ++index, current.Advance())
    {
        if (arFunctor(current.record, arValue))
        {
            return index;
        }
    }
    return -1;
}
}   // namespace ns_Find_QueuedAttachData

// @f4 0x1403e5920  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_FindUserControlledClipGenerator {
// src: reasoned partial layouts for the graph state accessed by the visitor
struct ProjectDBData {
    std::aligned_storage<0x190, 8>::type graphData;
    bool bHasUserControlledClipGenerators;
};

class BShkbAnimationGraph {
public:
    std::aligned_storage<0x370, 8>::type graphData;
    ProjectDBData* runtimeState;
};

extern const char* const* BShkbAnimationGraph_GetGraphTypeImpl(BShkbAnimationGraph* graph) throw(); // Q14: The graph getter performs no throwing work.
extern const char* BShkbAnimationGraph_GraphTypeName;

// src: PC_PDB_2019 (manager layout and graph functor)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T, unsigned int InlineCount>
class BSTSmallArray;

template <>
class BSTSmallArray<BShkbAnimationGraph*, 1> {
public:
    uint32_t capacityAndFlags;
    union {
        BShkbAnimationGraph* inlineGraph;
        BShkbAnimationGraph** heapGraphs;
    };
    uint32_t size;

    BShkbAnimationGraph*& operator[](uint32_t index)
    {
        const uint32_t inlineStorageFlag = 0x80000000;
        return (capacityAndFlags & inlineStorageFlag ? &inlineGraph : heapGraphs)[index];
    }
};


struct BSAnimationGraphEventQueueEntry {
    const char* eventName;
    const char* eventPayload;
};

namespace BSContainer {
    // src: reasoned iteration results
    enum ForEachResult {
        kStop,
        kContinue
    };
}

namespace {
    // src: PC_PDB_2019 (functor name)
    struct FindUserControlledClipGenerator {
        bool found;

        BSContainer::ForEachResult operator()(BShkbAnimationGraph& graph)
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            ProjectDBData* state = graph.runtimeState;
            const bool hasUserControlledClip = state && state->bHasUserControlledClipGenerators;
            if (hasUserControlledClip) {
                found = hasUserControlledClip;
                result = BSContainer::kStop;
            }
            return result;
        }
    };
}

namespace AnimationSystemUtils {
    template <class Functor>
    struct VisithkbGraphFunctor {
        Functor& rFunctor;

        BSContainer::ForEachResult operator()(BShkbAnimationGraph* const& graph) const
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            if (graph && *BShkbAnimationGraph_GetGraphTypeImpl(graph) == BShkbAnimationGraph_GraphTypeName) {
                result = rFunctor(*graph);
            }
            return result;
        }
    };
}

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);

private:
    BSTArray<BSAnimationGraphChannel*> spBoundChannelA;
    BSTArray<BSAnimationGraphChannel*> spBumpedChannelA;
    BSTSmallArray<BShkbAnimationGraph*, 1> spGraphA;
    BSTArray<BSAnimationGraphManager*> spSubManagersA;
    BSTArray<BSAnimationGraphEventQueueEntry> EventQueueA;
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 (scope for the thread's allocation context)
class AutoMemContext {
    uint32_t previousContext;

public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    void Restore() const
    {
        etMemContextS = previousContext;
    }
};

// src: PC_PDB_2019 0x1403e5920
template <>
void BSAnimationGraphManager::ForEachAnimationGraph(
    AnimationSystemUtils::VisithkbGraphFunctor<FindUserControlledClipGenerator>& arFunctor)
{
    // src: reasoned allocation context for animation graph traversal
    const uint32_t animationGraphContext = 0x73;
    // Q14: Save the context in the constructor and restore it after the lock scope.
    const AutoMemContext context(animationGraphContext);
    {
        BSAutoLock<BSSpinLock> lock(slUpdateLock);

        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (uint32_t index = 0; index < spGraphA.size; ++index) {
            if (result != BSContainer::kContinue) {
                break;
            }

            result = arFunctor(spGraphA[index]);
        }
    }
    context.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_FindUserControlledClipGenerator

// @f4 0x1403e5a50  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference {
// One bucket-chain entry: key (handle bits + tag), value, and the next entry.
// src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int handleBits; // Key.First.iBits
    unsigned int keyTag;     // Key.Second
    unsigned int value;      // Value
    unsigned int reserved;   // aligns next to its natural boundary
    ScatterEntry* next;      // pNext
};

// Per-table kernel state. src: PDB 1.10.155
struct ScatterKernel
{
    unsigned int reserved0;
    unsigned int uiSize; // number of buckets, a power of two
    unsigned int reserved1;
    unsigned int reserved2;
    ScatterEntry* terminator; // pTerminator
};

// Finds a key in a scatter-table bucket chain and returns its value.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference(ScatterKernel* table, const ScatterEntry* apTable,
                   unsigned int auiHashValue, const ScatterEntry* aKey,
                   unsigned int* aValue)
{
    const ScatterEntry* found = nullptr;
    if (apTable != nullptr)
    {
        const ScatterEntry* entry =
            &apTable[auiHashValue & (table->uiSize - 1)];
        if (entry != nullptr && entry->next != nullptr)
        {
            while (entry->handleBits != aKey->handleBits ||
                   entry->keyTag != aKey->keyTag)
            {
                entry = entry->next;
                if (entry == nullptr || entry == table->terminator)
                    goto finish;
            }
            found = entry;
        }
    }
finish:
    bool result = found != nullptr;
    if (result)
        *aValue = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference

// @f4 0x1403e5b50  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_0655501c {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_0655501c(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_0655501c(subMap, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_0655501c

// @f4 0x1403e5ca0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BSTTuple_BSPointerHandle {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BSTTuple_BSPointerHandle(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTTuple_BSPointerHandle
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e5d60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_929c5b2e {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct MapKey {
    __forceinline MapKey(const MapKey& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

struct MapEntry {
    MapKey key;
    uint32_t value;
    uint32_t Flags;
    MapEntry* next;
};

struct MapVisitor;
void TESObjectCELL_Reference_lambda_929c5b2e_operator_call(MapVisitor* visitor, MapKey* key, uint32_t value);

struct KeyMap {
    void BSTScatterTableBase_KillTable_lambda_929c5b2e(MapVisitor* visitor, bool release);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t freeIndex;
    uint8_t unk10[0x10];
    MapEntry* entries;
};

// Reports and clears every used entry, optionally freeing the table.
void KeyMap::BSTScatterTableBase_KillTable_lambda_929c5b2e(MapVisitor* aFunctor, bool abFreeMemory) {
    MapEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                MapKey key = entry->key;
                TESObjectCELL_Reference_lambda_929c5b2e_operator_call(aFunctor, &key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (abFreeMemory) {
            MapEntry* block = entries;
            GetMemoryManager()->Deallocate(block, false);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    freeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_929c5b2e

// @f4 0x1403e5e30  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_LOADED_CELL_DATA_AnimatedRefObject_ArrayEqualFunctor {
// An animated reference stored in a loaded cell; its handle bits identify the object.  // src: PDB 1.10.155
struct AnimatedRefObject
{
    uint32_t handleBits;
    uint32_t reserved;
};

// Array of animated references held by a loaded cell.  // src: PDB 1.10.155
struct AnimatedRefArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// RemoveFirstEqual<LOADED_CELL_DATA::AnimatedRefObject, ArrayEqualFunctor<...>, BSTArrayHeapAllocator, ...>  // src: PDB 1.10.155
bool RemoveFirstEqual(AnimatedRefArray* arArray, const AnimatedRefObject* arValue, const void* arFunctor)
{
    uint32_t iSize = arArray->size;
    uint32_t iFound = 0xFFFFFFFFu;
    uint32_t i = 0;
    if (iSize != 0) {
        do {
            if (iFound != 0xFFFFFFFFu)
                break;
            if (((const AnimatedRefObject*)arArray->data)[i].handleBits == arValue->handleBits)
                iFound = i;
            ++i;
        } while (i < iSize);
        if (iFound != 0xFFFFFFFFu) {
            if (iSize == 1) {
                if (arArray->data != nullptr)
                    arArray->size = 0;
            } else {
                arArray->MoveItems(arArray->data, iFound, iFound + 1, iSize - iFound - 1, 8);
                --arArray->size;
            }
        }
    }
    return iFound != 0xFFFFFFFFu;
}
}   // namespace ns_RemoveFirstEqual_LOADED_CELL_DATA_AnimatedRefObject_ArrayEqualFunctor

// @f4 0x1403e5ed0  bscore/bstarrayalg.h:417
struct KeyEntry {
    uint32_t unk00;
    uint32_t unk04;
};

struct KeyList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool RemoveFirstEqual_LOADED_CELL_DATA(KeyList* list, uint32_t* value)
{
    uint32_t count = list->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (static_cast<KeyEntry*>(list->allocator.data)[i].unk00 == *value)
            index = i;
    }

    if (index != ~0u) {
        if (list->base.size == 1) {
            if (list->allocator.data != 0)
                list->base.size = 0;
        } else {
            list->base.MoveItems(list->allocator.data, index, index + 1,
                                 list->base.size - index - 1, sizeof(KeyEntry));
            --list->base.size;
        }
    }

    return index != ~0u;
}

// @f4 0x1403e5f70  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_TESObjectCELL_Reference {
// RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_TESObjectCELL_Reference: removes the given value from an array of 32-bit values and says whether it was there: the first
// equal element is found, and the elements after it move down one place (an array of one element is just emptied).
// The array uses include/ BSTArray.h; the owning struct is a private stand-in in own words.

struct ValueArray
{
    bool RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_TESObjectCELL_Reference(const uint32_t& value);

    uint32_t Find(const uint32_t& value) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<uint32_t*>(allocator.data)[i] == value)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(uint32_t));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool ValueArray::RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_TESObjectCELL_Reference(const uint32_t& arValue)
{
    uint32_t index = Find(arValue);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_TESObjectCELL_Reference

// @f4 0x1403e6010  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_TESObjectCELL_Reference {
// RemoveFirstEqual_TESObjectCELL_Reference: removes the given value from an array of 32-bit values and says whether it was there: the first
// equal element is found, and the elements after it move down one place (an array of one element is just emptied).
// The array uses include/ BSTArray.h; the owning struct is a private stand-in in own words.

struct ValueArray
{
    bool RemoveFirstEqual_TESObjectCELL_Reference(const uint32_t& value);

    uint32_t Find(const uint32_t& value) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<uint32_t*>(allocator.data)[i] == value)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(uint32_t));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool ValueArray::RemoveFirstEqual_TESObjectCELL_Reference(const uint32_t& arValue)
{
    uint32_t index = Find(arValue);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_TESObjectCELL_Reference

// @f4 0x1403e60b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct BSMultiBoundNode;

struct PtrHandle { unsigned int uiBits; PtrHandle& operator=(const PtrHandle& arOther) { uiBits = arOther.uiBits; return *this; } };
struct HandleEntry {
    BSMultiBoundNode* key;
    PtrHandle value;
    HandleEntry* next;
};


class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_BSMultiBoundNode_BSPointerHandle(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference(HandleEntry* apTable, unsigned int auiHashValue, BSMultiBoundNode* const& aKey, const PtrHandle& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403e60b0
bool HandleKernel::BSTScatterTableKernel_SetAt_TESObjectCELL_Reference(HandleEntry* apTable, unsigned int auiHashValue, BSMultiBoundNode* const& aKey, const PtrHandle& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->key = aKey;
            pEntry->value = aValue;
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_BSMultiBoundNode_BSPointerHandle(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        pFree->key = aKey;
                        pFree->value = aValue;
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        pEntry->key = aKey;
                        pEntry->value = aValue;
                        pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference

// @f4 0x1403e6220  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x1403e6220
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectREFR_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x1403e6350  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct HandleKey {
    unsigned int uiHandle;
    unsigned int uiIndex;
    bool operator==(const HandleKey& arOther) const { return uiHandle == arOther.uiHandle && uiIndex == arOther.uiIndex; }
    HandleKey& operator=(const HandleKey& arOther) { uiHandle = arOther.uiHandle; uiIndex = arOther.uiIndex; return *this; }
};
struct HandleEntry {
    HandleKey key;
    unsigned int value;
    HandleEntry* next;
};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_BSTTuple_BSPointerHandle(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference(HandleEntry* apTable, unsigned int auiHashValue, const HandleKey& aKey, const unsigned int& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403e6350
bool HandleKernel::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference(HandleEntry* apTable, unsigned int auiHashValue, const HandleKey& aKey, const unsigned int& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->key = aKey;
            pEntry->value = aValue;
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_BSTTuple_BSPointerHandle(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        pFree->key = aKey;
                        pFree->value = aValue;
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        pEntry->key = aKey;
                        pEntry->value = aValue;
                        pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference

// @f4 0x1403e64e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2 {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPointerHandle_NiNode(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPointerHandle_NiNode(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2

// @f4 0x1403e6650  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3 {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPointerHandle_TESForm(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPointerHandle_TESForm(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3

// @f4 0x1403e67c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_4 {

struct NiPtr {
    NiRefObj* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        NiRefObj* old = ptr;
        NiRefObj* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        NiRefObj* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    uint32_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiPointer_BSMultiBoundNode(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x1403e67c0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const NiPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiPointer_BSMultiBoundNode(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_4

// @f4 0x1403e6990  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference {
void BSTScatterTableBase_Rehash_BSMultiBoundNode_BSPointerHandle(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSMultiBoundNode_BSPointerHandle(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference

// @f4 0x1403e6a20  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_BSTSetKeyValuePolicy_BSTScatterTableKernel {
struct Entry
{
    const void* key;
    Entry* next;
};

struct PointerTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct KeyPolicy;
struct InsertPolicy;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectREFR_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(PointerTable* table, Entry* entries, uint32_t hash,
                   const void* const* key, const KeyPolicy* keyPolicy,
                   const InsertPolicy* insertPolicy);
void BSTScatterTableBase_Rehash_TESObjectREFR_BSTSetKeyValuePolicy(PointerTable* table);

void BSTScatterTableBase_SetAtImpl_TESObjectREFR_BSTSetKeyValuePolicy_BSTScatterTableKernel(PointerTable* table, const void* const* aKey,
                   const KeyPolicy* aValue, const InsertPolicy* arPreviousValue)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_uint64(&computedHash, *aKey, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt_TESObjectREFR_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_TESObjectREFR_BSTSetKeyValuePolicy(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x1403e6ab0  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_BSTTuple_BSPointerHandle(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSTTuple_BSPointerHandle(table);
    }
}

// @f4 0x1403e6b40  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSPointerHandle_NiNode(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_2(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSPointerHandle_NiNode(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_2

// @f4 0x1403e6bd0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_3 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSPointerHandle_TESForm(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_3(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSPointerHandle_TESForm(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_3

// @f4 0x1403e6c60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_4 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_NiPointer_BSMultiBoundNode(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_4(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_4(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_NiPointer_BSMultiBoundNode(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_4

// @f4 0x1403e6cf0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_35d78784 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int TESObjectCELL_Reference_lambda_35d78784_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_35d78784(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = TESObjectCELL_Reference_lambda_35d78784_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_35d78784(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_35d78784

// @f4 0x1403e6e50  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_QueuedNodeAttaches {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_QueuedNodeAttaches(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_QueuedNodeAttaches

// @f4 0x1403e71d0  shared/tesforms/world/TESObjectCELL_Reference.cpp:160
namespace ns_BSChildLockExtra_AutoLock_ctor {
// The type info for the lookup.  src: data in the executable
extern "C" char NodeChildLockTag[];

// The typed-object lookup.  src: traced callee
extern "C" void* NiObjectNET_GetExtraData(void* a2, void* p);

// The reference lock init.  src: traced callee
extern "C" void BSSpinLock_Lock(void* p, uint32_t v);

// The owner.  src: reasoned name
struct NiNode {
    uint8_t m_pad000[0x108];
    uint64_t m_uFlags;   // +0x108
};

// Looks the object up when the high flag is set.  src: reasoned name
void** BSChildLockExtra_AutoLock_ctor(void** out, NiNode& arNode)
{
    *out = 0;

    uint8_t bit = (uint8_t)(arNode.m_uFlags >> 47) & 1;
    if (bit)
    {
        void* r = NiObjectNET_GetExtraData(&arNode, NodeChildLockTag);
        *out = r;

        if (r)
            BSSpinLock_Lock((char*)r + 0x18, 0);
    }

    return out;
}
}   // namespace ns_BSChildLockExtra_AutoLock_ctor

// @f4 0x1403e7220  shared/tesforms/world/TESObjectCELL_Reference.cpp:145
namespace ns_BSChildLockExtra_ctor {
extern uint8_t BSChildLockExtra_vftable[];
extern uint8_t NodeChildLockTag[];
extern void NiExtraData_ctor(void* self);
extern void NiExtraData_SetName(void* self, void* name);

struct BSChildLockExtra {
    void* vtbl;
    uint64_t pad[2];
    BSSpinLock lock;
};

BSChildLockExtra* BSChildLockExtra_ctor(BSChildLockExtra* p)
{
    NiExtraData_ctor(p);
    p->vtbl = BSChildLockExtra_vftable;
    p->lock.owningThread = 0;
    p->lock.lockCount = 0;
    p->lock;
    NiExtraData_SetName(p, NodeChildLockTag);
    return p;
}
}   // namespace ns_BSChildLockExtra_ctor

// @f4 0x1403e72d0  shared/tesforms/world/TESObjectCELL_Reference.cpp:217
namespace ns_QueuedAttachData_ctor {
extern "C" void TESObjectREFR_GetHandle(void* self, void* other);
extern "C" void LockChildAccess(void* self);

struct QueuedAttachData {
    uint32_t hChildRef;
    uint8_t RunMultiboundTest;
};

extern "C" QueuedAttachData* QueuedAttachData_ctor(QueuedAttachData* self, void* aChildRef, bool aRunMultiboundTest)
{
    TESObjectREFR_GetHandle(aChildRef, self);
    self->RunMultiboundTest = aRunMultiboundTest;
    void** vtable = *reinterpret_cast<void***>(aChildRef);
    typedef void* (*Fn)(void*);
    void* result = reinterpret_cast<Fn>(vtable[0x8C])(aChildRef);
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x28);
    if (p != nullptr) {
        LockChildAccess(p);
    }
    return self;
}
}   // namespace ns_QueuedAttachData_ctor

// @f4 0x1403e7390  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_QueuedNodeAttaches {
void BSTArray_Clear_QueuedNodeAttaches(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_QueuedNodeAttaches(void* apArg1)
{
    BSTArray_Clear_QueuedNodeAttaches(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_QueuedNodeAttaches

// @f4 0x1403e7410  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor {
struct Slot {
    uint64_t f0;
};

struct Block {
    Slot slots[128];
    Block* next;
};

struct LocalBlockQueue {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot* writeCur;
    Slot* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor();
};

// src: reasoned name (BlockQueue destructor)
void LocalBlockQueue::BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor() {
    while (count != 0) {
        ++readCur;
        Slot* end = reinterpret_cast<Slot*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor

// @f4 0x1403e7520  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTTuple_BSPointerHandle {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSTTuple_BSPointerHandle(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSTTuple_BSPointerHandle(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSTTuple_BSPointerHandle(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTTuple_BSPointerHandle

// @f4 0x1403e7650  VC/Memory:1398
namespace ns_std_unique_ptr_dtor_QueuedNodeAttaches {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned) throw();

class NiRefObject
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Member;
void BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(Member* member) throw();

struct Node
{
    NiRefObject* owner;   // 0x00
    char pad08[8];
    char member[1];             // 0x10
};

void std_unique_ptr_dtor_QueuedNodeAttaches(Node** holder)
{
    Node* node = *holder;
    if (node)
    {
        BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor((Member*)node->member);
        NiRefObject* o = node->owner;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Destroy();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
}
}   // namespace ns_std_unique_ptr_dtor_QueuedNodeAttaches

// @f4 0x1403e7750
namespace ns_QueuedNodeAttaches_dtor {
uint64_t BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(uint64_t);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t QueuedNodeAttaches_dtor(uint64_t self)
{
    const uint64_t callResult1 = BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor((self + 16));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    if (value2 == 0) {
        return callResult1;
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return callResult1;
    }
    return reinterpret_cast<NiRefObject*>(value2)->DeleteThis();
}
}   // namespace ns_QueuedNodeAttaches_dtor

// @f4 0x1403e77a0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSMultiBound_operator_assign_TESObjectCELL_Reference(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1403e77e0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSMultiBoundNode_operator_assign_TESObjectCELL_Reference(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x1403e79f0  shared/animation/animationsystemutils_visitor.h:28
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_FindUserControlledClipGenerator {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object6* volatile m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x370];
    Object5* m370; // +0x370
};

struct Object5
{
    uint8_t pad0[0x190];
    unsigned char m190; // +0x190
};

struct Object6
{
    unsigned char m0; // +0x0
};

extern void* BShkbAnimationGraph_GraphTypeName;
Object2* BShkbAnimationGraph_GetGraphTypeImpl(void*, Object*);

int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_FindUserControlledClipGenerator(Object3* apArg1, Object* aspGraph)
{
    int value7 = 1;
    if (aspGraph->m0 != 0)
    {
        int value6 = 1;
        if ((BShkbAnimationGraph_GetGraphTypeImpl(aspGraph->m0, aspGraph))->m0 == BShkbAnimationGraph_GraphTypeName)
        {
            int value5 = 1;
            Object4* graph = (&aspGraph->m0)[0];
            Object6* out = apArg1->m0;
            if (graph->m370 != 0)
            {
                int value4 = 1;
                if (graph->m370->m190 != 0)
                {
                    out->m0 = 1;
                    value4 = 0;
                }
                value5 = value4;
            }
            value6 = value5;
        }
        value7 = value6;
    }
    return value7;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_FindUserControlledClipGenerator

// @f4 0x1403e7a60  VC/Memory:1149
namespace ns_std_default_delete_QueuedNodeAttaches_operator_call {
struct Arg1;
class NiRefObject;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	NiRefObject* p0;
	char pad08[0x8];
	Member10_Arg1 k10;
};

class NiRefObject
{

public:
	virtual void V0();
	virtual void DeleteThis();
	volatile long u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);

void std_default_delete_QueuedNodeAttaches_operator_call(void*, Arg1* _Ptr)
{
	if (_Ptr)
	{
	BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(&_Ptr->k10);
	NiRefObject* v0 = _Ptr->p0;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->DeleteThis();
	}
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(_Ptr, false);
	}
}
}   // namespace ns_std_default_delete_QueuedNodeAttaches_operator_call

// @f4 0x1403e7ae0  shared/tesforms/world/TESObjectCELL_Reference.cpp:130
void TESObjectREFR_ApplyDecal(void*, void*);

int ApplyAllDecalsRefFunctor_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        TESObjectREFR_ApplyDecal(apArg2, apArg2);
    }
    return 1;
}

// @f4 0x1403e7b30  shared/tesforms/world/TESObjectCELL_Reference.cpp:115
void TESObjectREFR_UpdateDecal(void*, void*);

int UpdateAllDecalsRefFunctor_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        TESObjectREFR_UpdateDecal(apArg2, apArg2);
    }
    return 1;
}

// @f4 0x1403e7b50
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple_BSPointerHandle(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1403e7ba0
namespace ns_std_unique_ptr_scalar_deleting_dtor_QueuedNodeAttaches {
struct Object;
struct QueuedNodeAttaches;
struct NiNode;

struct Object
{
    QueuedNodeAttaches* m0; // +0x0
};

struct QueuedNodeAttaches
{
    NiNode* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct NiNode
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* std_unique_ptr_scalar_deleting_dtor_QueuedNodeAttaches(Object* apArg1, int apArg2)
{
    void* value7 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        QueuedNodeAttaches* value = apArg1->m0;
        BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(&apArg1->m0->m10, apArg2);
        if (value->m0 != 0)
        {
            NiNode* value3 = value->m0;
            long count0 = _InterlockedDecrement((long*)&value->m0->m_uiRefCount);
            if (count0 == 0)
            {
                value3->DeleteThis();
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        value7 = value;
    }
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
}   // namespace ns_std_unique_ptr_scalar_deleting_dtor_QueuedNodeAttaches

// @f4 0x1403e7c50
namespace ns_ApplyAllDecalsRefFunctor_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectCELL_IDecalRefFunctor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ApplyAllDecalsRefFunctor_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectCELL_IDecalRefFunctor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ApplyAllDecalsRefFunctor_scalar_deleting_dtor

// @f4 0x1403e7cb0
namespace ns_BSChildLockExtra_scalar_deleting_dtor {
struct ChildLockExtraVTable;
struct MemoryManager;

struct BSChildLockExtra
{
    const ChildLockExtraVTable* vtable;
};

extern const ChildLockExtraVTable BSChildLockExtra_vftable;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiExtraData_dtor(BSChildLockExtra* extra);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BSChildLockExtra* BSChildLockExtra_scalar_deleting_dtor(BSChildLockExtra* extra, uint32_t flags)
{
    extra->vtable = &BSChildLockExtra_vftable;
    NiExtraData_dtor(extra);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, extra, false);
    }
    return extra;
}
}   // namespace ns_BSChildLockExtra_scalar_deleting_dtor

// @f4 0x1403e7d10
namespace ns_QueuedCellAttachManager_scalar_deleting_dtor {
struct QueuedCellAttachManager;

struct QueuedCellAttachManager
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;
void* BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(void*, int);
void* BSTArray_Clear_QueuedNodeAttaches(void*, unsigned char);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* QueuedCellAttachManager_scalar_deleting_dtor(QueuedCellAttachManager* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(&apArg1->m28, apArg2);
    BSTArray_Clear_QueuedNodeAttaches(&apArg1->m8, 1);
    BSTArrayBase_dtor(&apArg1->m18);
    BSTArrayHeapAllocator_dtor(&apArg1->m8);
    BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager = 0;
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
}   // namespace ns_QueuedCellAttachManager_scalar_deleting_dtor

// @f4 0x1403e7da0
namespace ns_QueuedNodeAttaches_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NiNode;
struct SharedObjectMethods
{
    void (*Destroy)(NiNode*);
    void (*DeleteThis)(NiNode*);
};

struct NiNode
{
    SharedObjectMethods* methods;
    long m_uiRefCount;
};

struct EntryList
{
    void* entries;
};

void BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(EntryList* list);

struct QueuedNodeAttaches
{
    NiNode* shared;
    void* owner;
    EntryList list;
    QueuedNodeAttaches* QueuedNodeAttaches_scalar_deleting_dtor(uint32_t flags);
};

QueuedNodeAttaches* QueuedNodeAttaches::QueuedNodeAttaches_scalar_deleting_dtor(uint32_t flags)
{
    BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(&list);
    NiNode* object = shared;
    if (object && !_InterlockedDecrement(&object->m_uiRefCount))
        object->methods->DeleteThis(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }

    return this;
}
}   // namespace ns_QueuedNodeAttaches_scalar_deleting_dtor

// @f4 0x1403e7e10
namespace ns_UpdateAllDecalsRefFunctor_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectCELL_IDecalRefFunctor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* UpdateAllDecalsRefFunctor_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectCELL_IDecalRefFunctor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_UpdateAllDecalsRefFunctor_scalar_deleting_dtor

// @f4 0x1403e7e70  bscore/BSTArray.inl:584
namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_Add {
// LOADED_CELL_DATA::AnimatedRefObject
struct AnimatedRefObject {
    AnimatedRefObject(const AnimatedRefObject& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const AnimatedRefObject& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t LOADED_CELL_DATA_AnimatedRefObjectArray::Add(const AnimatedRefObject& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(AnimatedRefObject));
    if (index != (uint32_t)-1) {
        new (&static_cast<AnimatedRefObject*>(data)[index]) AnimatedRefObject(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_Add

// @f4 0x1403e7ee0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_QueuedNodeAttaches {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_0
{
	unsigned __int64 u0;
};

unsigned int BSTArray_Add_QueuedNodeAttaches(Object* apThis, Arg1* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 8);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	unsigned __int64 v2 = amValue->u0;
	amValue->u0 = 0;
	v1->u0 = (unsigned __int64)v2;
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_QueuedNodeAttaches

// @f4 0x1403e7f40  bscore/BSTObjectArena.h:185
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Add {
extern "C" void* BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Reserve(void* self);

struct QueuedAttachData {
    uint32_t hChildRef;
    uint8_t RunMultiboundTest;
};

struct Obj {
    uint64_t unk00[6];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Add(Obj* self, QueuedAttachData* amValue)
{
    void* result = BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Reserve(self);
    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(result) = amValue->hChildRef;
        *(reinterpret_cast<uint8_t*>(result) + 4) = amValue->RunMultiboundTest;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Add

// @f4 0x1403e7f90  bsmain/BSMultiBoundRoom.h:85
namespace ns_BSMultiBoundRoom_AddJoinedMultiBound {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

// Reference-counted object: refcount at +0x8, virtual slot 1 deletes it.
struct BSMultiBound
{
    virtual ~BSMultiBound();
    virtual void DeleteThis();

    volatile long refCount;
};

// Smart pointer that holds a reference to its object.
struct Pointer
{
    Pointer(BSMultiBound* p) throw() : object(p) { if (object) _InterlockedIncrement(&object->refCount); }
    ~Pointer() throw()
    {
        if (object && AtomicDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
    Pointer& operator=(const Pointer& other) throw()
    {
        BSMultiBound* old = object;
        if (old != other.object)
        {
            if (other.object)
                _InterlockedIncrement(&other.object->refCount);
            object = other.object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    BSMultiBound* object;
};

struct ListItem
{
    ListItem* next;
    ListItem* prev;
    Pointer element;
};

struct Allocator
{
    ListItem* BSPointerAllocator_Allocate() throw();

    uint32_t count;
};

// Doubly linked pointer list (head, tail, allocator with the count).
struct PointerList
{
    void AddTail(const Pointer& element) throw()
    {
        ListItem* item = allocator.BSPointerAllocator_Allocate();
        item->element = element;
        item->next = 0;
        item->prev = tail;
        if (tail)
            tail->next = item;
        else
            head = item;
        ++allocator.count;
        tail = item;
    }

    ListItem* head;       // 0x180
    ListItem* tail;       // 0x188
    Allocator allocator;  // 0x190
};

struct BSMultiBoundRoom
{
    void BSMultiBoundRoom_AddJoinedMultiBound(BSMultiBound* object);

    char pad00[0x180];
    PointerList list;     // 0x180
};

// Appends the object to the list, holding a reference to it.
void BSMultiBoundRoom::BSMultiBoundRoom_AddJoinedMultiBound(BSMultiBound* apJoinedShape)
{
    Pointer pointer(apJoinedShape);
    list.AddTail(pointer);
}
}   // namespace ns_BSMultiBoundRoom_AddJoinedMultiBound

// @f4 0x1403e80b0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_AddTail {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned alignment, bool aligned);


template <unsigned N, unsigned M>
struct BSUntypedPointerHandle
{
    unsigned value;
};

template <class T, class H>
struct BSPointerHandle
{
    H handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSSimpleList<RefHandle> RefList;
typedef RefList* (*RefAllocFn)(const RefHandle*, void*);

static inline RefList* InitRefListNode(RefList* node, const RefHandle& item)
{
    RefList** nodeNext = &node->m_pkNext;
    node->m_item = item;
    *nodeNext = nullptr;
    return node;
}

// src: PC_PDB_2019 0x1403e80b0
void BSSimpleList_AddTail(RefList* self, const RefHandle& item, RefAllocFn apAllocateFn, void* apArg)
{
    if (item.handle.value != 0)
    {
        RefList* last = self;
        RefList** next = &self->m_pkNext;
        if (*next)
        {
            do
            {
                last = *next;
                next = &last->m_pkNext;
            } while (*next);
        }

        if (last->m_item.handle.value != 0)
        {
            if (apAllocateFn)
            {
                RefHandle copy = item;
                last->m_pkNext = apAllocateFn(&copy, apArg);
            }
            else
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                RefList* node = (RefList*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x10, 0, false);
                last->m_pkNext = node ? InitRefListNode(node, item) : node;
            }
        }
        else
            last->m_item = item;
    }
}
}   // namespace ns_BSSimpleList_AddTail

// @f4 0x1403e8190  gamebryo/corelibs/nimain/nitpointerlistbase.inl:220
namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_AddTail {
// One link of the intrusive list: the chain pointers and the stored value.
// src: reasoned name
struct ListNode {
    ListNode* next;  // +0x00
    ListNode* prev;  // +0x08
    void* value;     // +0x10
};

// The list head, tail and length.  src: reasoned name
struct ValueList {
    ListNode* head;   // +0x00
    ListNode* tail;   // +0x08
    uint32_t count;   // +0x10
};

// Takes a fresh node from the pool.  src: reasoned name
extern "C" ListNode* BSPointerAllocator_Allocate(void* pool);

// Appends the value to the list.  src: reasoned name
void NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_AddTail(ValueList* self, void** element)
{
    ListNode* node = BSPointerAllocator_Allocate(&self->count);

    node->value = *element;
    node->next = NULL;
    node->prev = self->tail;

    if (self->tail != NULL)
        self->tail->next = node;
    else
        self->head = node;

    ++self->count;
    self->tail = node;
}
}   // namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_AddTail

// @f4 0x1403e81f0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:220
namespace ns_NiTPointerListBase_AddTail_BSMultiBound {
struct BSMultiBound {
    virtual void slot0();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct ListNode {
    ListNode* next;
    ListNode* previous;
    BSMultiBound* item;
};

struct List {
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

extern ListNode* BSPointerAllocator_Allocate(unsigned int* pool);

// Appends a node holding a counted reference to the list.
void NiTPointerListBase_AddTail_BSMultiBound(List* list, BSMultiBound** element)
{
    ListNode* node = BSPointerAllocator_Allocate(&list->count);
    BSMultiBound* old = node->item;
    BSMultiBound* item = *element;
    if (old != item) {
        if (item) {
            _InterlockedIncrement(&item->m_uiRefCount);
        }
        node->item = item;
        if (old) {
            unsigned int newRefCount = _InterlockedDecrement(&old->m_uiRefCount);
            if (newRefCount == 0) {
                old->DeleteThis();
            }
        }
    }
    node->next = 0;
    node->previous = list->tail;
    if (list->tail) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    ++list->count;
    list->tail = node;
}
}   // namespace ns_NiTPointerListBase_AddTail_BSMultiBound

// @f4 0x1403e8280  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_LOADED_CELL_DATA {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LOADED_CELL_DATA_AnimatedRefObjectArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(LOADED_CELL_DATA::AnimatedRefObject) */);
}
}   // namespace ns_BSTArray_AddUninitialized_LOADED_CELL_DATA

// @f4 0x1403e82c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_QueuedNodeAttaches {
struct Std_unique_ptrAnonymous_namespace_QueuedNodeAttaches;  // std::unique_ptr<`anonymous_namespace'::QueuedNodeAttaches>

// BSTArray<std::unique_ptr<`anonymous_namespace'::QueuedNodeAttaches>, BSTArrayHeapAllocator>
struct Std_unique_ptrAnonymous_namespace_QueuedNodeAttachesArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrAnonymous_namespace_QueuedNodeAttachesArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<`anonymous_namespace'::QueuedNodeAttaches>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_QueuedNodeAttaches

// @f4 0x1403e8300  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSMultiBoundNode_BSPointerHandle {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry {
    void* key;
    uint32_t value;
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>>
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSMultiBoundNode_BSPointerHandle(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSMultiBoundNode_BSPointerHandle(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSMultiBoundNode_BSPointerHandle

// @f4 0x1403e8350  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectREFR_BSTSetKeyValuePolicy {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESObjectREFR_BSTSetKeyValuePolicy(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectREFR_BSTSetKeyValuePolicy

// @f4 0x1403e83a0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTTuple_BSPointerHandle {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(auiCount) * 24, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTTuple_BSPointerHandle

// @f4 0x1403e83f0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_NiNode {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_NiNode(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_NiNode(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_NiNode

// @f4 0x1403e8440  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_TESForm {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_TESForm(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_TESForm(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_TESForm

// @f4 0x1403e8490  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiPointer_BSMultiBoundNode {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<BSMultiBoundNode>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<BSMultiBoundNode>>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_BSMultiBoundNode(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_BSMultiBoundNode(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiPointer_BSMultiBoundNode

// @f4 0x1403e84e0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Begin {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Begin() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Begin

// @f4 0x1403e8550  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_QueuedNodeAttaches {
struct Object;
struct Object2;
struct Object3;
struct NiRefObject;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    NiRefObject* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayHeapAllocator_Deallocate(Object*);

void BSTArray_Clear_QueuedNodeAttaches(Object* apArg1, unsigned char abFreeMemory)
{
    Object2* value14 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value12 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value11;
            do
            {
                value11 = cur->m0;
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(&cur->m0->m10);
                    if (value5->m0 != 0)
                    {
                        NiRefObject* value7 = value5->m0;
                        long count0 = _InterlockedDecrement((long*)&value5->m0->m_uiRefCount);
                        if (count0 == 0)
                        {
                            value7->DeleteThis();
                        }
                    }
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
                    value11 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value12 = cur;
        }
        if (abFreeMemory != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value14 = value12;
    }
}
}   // namespace ns_BSTArray_Clear_QueuedNodeAttaches

// @f4 0x1403e8630  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Clear {
struct QueuePage {
    uint64_t items[128];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 128) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (abFreeMemory) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Clear

// @f4 0x1403e8770  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_ClearFront {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page {
    uint64_t items[128];
    Page* next;
};

struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* q, bool abFreeMemory)
{
    unsigned char take = abFreeMemory;
    q->curItem += 1;
    Page* cur = q->head;
    uint64_t* pageEnd = cur->items + 128;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_ClearFront

// @f4 0x1403e88e0  bscore/bstsingleton.h:217
extern int cBuffer_52;
extern int cBuffer_80;
extern unsigned char BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint[];
extern unsigned char BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_TESObjectCELL_Reference[];
extern unsigned char cBuffer_24_TESObjectCELL_Reference[];
extern void* BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;
extern void* cBuffer_44_TESObjectCELL_Reference;
extern void* cBuffer_56_TESObjectCELL_Reference;
extern void* cBuffer_72_TESObjectCELL_Reference;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Create()
{
    BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager = BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_QBuffer_cBuffer;
    BSTArrayHeapAllocator_ctor(cBuffer_8_TESObjectCELL_Reference);
    BSTArrayBase_ctor(cBuffer_24_TESObjectCELL_Reference);
    cBuffer_44_TESObjectCELL_Reference = 0;
    cBuffer_52 = 0;
    cBuffer_72_TESObjectCELL_Reference = 0;
    cBuffer_56_TESObjectCELL_Reference = BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint;
    cBuffer_80 = 0;
    return BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_QBuffer_cBuffer;
}

// @f4 0x1403e8940  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTTuple_BSPointerHandle {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSTTuple_BSPointerHandle(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTTuple_BSPointerHandle

// @f4 0x1403e89d0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_QueuedNodeAttaches {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);
extern void BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(void*);


namespace {
class QueuedNodeAttaches {
    NiNode* node;
    void* context;
    struct AttachQueue {
        void* data;
    } attaches;
public:
    ~QueuedNodeAttaches() throw()
    {
        BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(&attaches);
        if (node)
            node->DecRefCount();
    }
    void operator delete(void* storage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
};
}

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned, unsigned);
};
typedef std::unique_ptr<QueuedNodeAttaches> Attachment;
template<>
// src: PC_PDB_2019 0x1403e89d0
void BSTArray<Attachment, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    Attachment* next = static_cast<Attachment*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~Attachment();
}
}   // namespace ns_BSTArray_DestructItems_QueuedNodeAttaches

// @f4 0x1403e8ae0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference_2 {
// One bucket-chain entry: key (handle bits + tag), value, and the next entry.
// src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int first;      // key first (handle bits)
    unsigned int second;     // key second (tag)
    unsigned int value;      // stored value
    unsigned int reserved;   // aligns next to its natural boundary
    ScatterEntry* next;      // +0x10
};

struct ScatterKey
{
    unsigned int first;
    unsigned int second;
};

// Per-table kernel state: bucket count at +4, chain terminator at +0x10.
// src: PDB 1.10.155
struct ScatterTable
{
    unsigned char reserved0[4];
    unsigned int uiSize;      // +4
    unsigned int uiFree;      // +8
    unsigned int uiLastFree;  // +0xc
    ScatterEntry* terminator; // +0x10

    // Returns the entry matching aKey in the bucket chain, or null.
    const ScatterEntry* GetAt(const ScatterEntry* apTable, unsigned int hash, const ScatterKey* key) const
    {
        const ScatterEntry* found = nullptr;
        if (apTable)
        {
            const ScatterEntry* entry = &apTable[hash & (uiSize - 1)];
            if (entry && entry->next)
            {
                while (entry->first != key->first || entry->second != key->second)
                {
                    entry = entry->next;
                    if (!entry)
                        return found;
                    if (entry == terminator)
                        return nullptr;
                }
                found = entry;
            }
        }
        return found;
    }
};

// BSTScatterTableKernel<BSTTuple<BSPointerHandle<TESObjectREFR>,unsigned int>,...>::GetAt
// src: PC_PDB_2019 0x1403e8ae0
const ScatterEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference_2(ScatterTable* table, const ScatterEntry* apTable, unsigned int aHashValue, const ScatterKey* aKey)
{
    return table->GetAt(apTable, aHashValue, aKey);
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference_2

// @f4 0x1403e8b50  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSTTuple_BSPointerHandle {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, uint64_t key, uint32_t unk);

struct HashEntry {
    uint32_t keyLow;
    uint32_t keyHigh;
    uint32_t value;
    uint32_t unk0c;
    HashEntry *next;
};

struct HashTable {
    uint32_t unk000;
    uint32_t mask;
    uint32_t unk008;
    uint32_t unk00c;
    HashEntry *end;
    uint64_t unk018;
    HashEntry *buckets;
};

struct HashKey {
    uint32_t low;
    uint32_t high;
};

bool BSTScatterTableBase_GetAtImpl_BSTTuple_BSPointerHandle(HashTable *table, const HashKey *aKey, uint32_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *(const uint64_t *)aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->keyLow == aKey->low && entry->keyHigh == aKey->high) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTTuple_BSPointerHandle

// @f4 0x1403e8c40  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSMultiBoundNode_BSPointerHandle {
// BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry {
    void* key;
    uint32_t value;
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* next;
};

// BSTScatterTableKernel for keys BSMultiBoundNode* and values BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>: the counts of a hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* BSTScatterTableKernel_GetNewEntry_BSMultiBoundNode_BSPointerHandle(BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryKernel::BSTScatterTableKernel_GetNewEntry_BSMultiBoundNode_BSPointerHandle(BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* apTable)
{
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSMultiBoundNode_BSPointerHandle

// @f4 0x1403e8ca0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectREFR_BSTSetKeyValuePolicy {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_BSTSetKeyValuePolicy(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectREFR_BSTSetKeyValuePolicy

// @f4 0x1403e8cf0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTTuple_BSPointerHandle {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BSTTuple_BSPointerHandle(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BSTTuple_BSPointerHandle(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTTuple_BSPointerHandle

// @f4 0x1403e8d50  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSPointerHandle_NiNode {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values NiNode*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* BSTScatterTableKernel_GetNewEntry_BSPointerHandle_NiNode(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryKernel::BSTScatterTableKernel_GetNewEntry_BSPointerHandle_NiNode(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* apTable)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSPointerHandle_NiNode

// @f4 0x1403e8db0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSPointerHandle_TESForm {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values TESForm*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* BSTScatterTableKernel_GetNewEntry_BSPointerHandle_TESForm(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryKernel::BSTScatterTableKernel_GetNewEntry_BSPointerHandle_TESForm(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* apTable)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSPointerHandle_TESForm

// @f4 0x1403e8e10  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiPointer_BSMultiBoundNode {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<BSMultiBoundNode>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values NiPointer<BSMultiBoundNode>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* BSTScatterTableKernel_GetNewEntry_NiPointer_BSMultiBoundNode(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryKernel::BSTScatterTableKernel_GetNewEntry_NiPointer_BSMultiBoundNode(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* apTable)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiPointer_BSMultiBoundNode

// @f4 0x1403e8e70  shared/tesforms/objects/TESLight.h:330
struct TESObjectLIGH;

struct TESObjectLIGH
{
	char pad00[0x154];
	unsigned int data_flags;
    unsigned char GetNoFlicker();
};

unsigned char TESObjectLIGH::GetNoFlicker()
{
	unsigned int u1542 = data_flags;
	if (!((unsigned char)(u1542 >> 3) & 1))
	{
	if (!((unsigned char)(u1542 >> 6) & 1))
	{
	if (!((unsigned char)(u1542 >> 7) & 1))
	{
	if (!((unsigned char)(u1542 >> 8) & 1))
	{
	return 1;
	}
	}
	}
	}
	return 0;
}

// @f4 0x1403e8ea0  shared/formcomponents/TESForm.h:526
namespace ns_TESForm_GetReflectedByAutoWater {
struct TESForm
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned int iFormFlags;
    unsigned char GetReflectedByAutoWater() const;
};
unsigned char TESForm::GetReflectedByAutoWater() const
{
    unsigned char bits = static_cast<unsigned char>(iFormFlags >> 28);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESForm_GetReflectedByAutoWater

// @f4 0x1403e8eb0  shared/sky/Sky.h:490
    struct Sky { char m_pad[1];
    Sky* GetSkyStaticColor();
};
Sky* Sky::GetSkyStaticColor() { return (Sky*)(this + 0x144); }

// @f4 0x1403e8ec0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSMultiBoundNode_Hash {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_BSMultiBoundNode_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSMultiBoundNode_Hash

// @f4 0x1403e8ee0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_Hash_BSTTuple {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash_BSTTuple(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Hash_BSTTuple

// @f4 0x1403e9030  bscore/bstsingleton.h:184
extern void* BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;
void* BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Create();

void BSTSingletonSDM_InitSDM_QueuedCellAttachManager()
{
    if (BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager = BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Create();
    }
}

// @f4 0x1403e9050  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_QueuedCellAttachManager {
extern void* BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;
void* BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Create();

void BSTSingletonSDMBase_InitSDM_QueuedCellAttachManager()
{
    if (BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager = BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Create();
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_QueuedCellAttachManager

// @f4 0x1403e91f0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTTuple_BSPointerHandle {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTTuple_BSPointerHandle()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTTuple_BSPointerHandle

// @f4 0x1403e9200  bscore/BSTObjectArena.h:66
void* BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}

// @f4 0x1403e9210  bscore/BSTObjectArena.h:68
void* BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}

// @f4 0x1403e9220  shared/tesforms/world/TESObjectCELL_Reference.cpp:253
namespace ns_QueuedAttachData_PerformAttach {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }


class TESObjectREFR
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v76();
    virtual void v77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual NiNode* GetNiNode();     // 0x460

    char pad08[0x18];
    class Handle {
    public:
        virtual void Slot0();
        virtual void DeleteThis() throw();
        volatile long count;
        void DecRefHandle() throw()
        {
            if ((AtomicDecrement(&count) & 0x3ff) == 0)
                DeleteThis();
        }
    } handle;           // 0x20
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, TESObjectREFR** out) throw();

class QueuedAttachData
{
public:
    // src: PC_PDB_2019 0x1403e9220
    void QueuedAttachData_PerformAttach(const NiPointer<NiNode>& aspParent, void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool)) const;

    uint32_t handle;    // 0x00
    bool flag;          // 0x04
};

void QueuedAttachData::QueuedAttachData_PerformAttach(const NiPointer<NiNode>& aspParent, void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool)) const
{
    TESObjectREFR* spchildRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &spchildRef);
    TESObjectREFR* childRef = spchildRef;
    if (childRef)
    {
        if (childRef->GetNiNode())
            apPerformAttachFunc(*childRef, aspParent.m_pObject, flag);
        childRef->handle.DecRefHandle();
    }
}
}   // namespace ns_QueuedAttachData_PerformAttach

// @f4 0x1403e9620  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSMultiBoundNode_BSPointerHandle {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_5(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSMultiBoundNode_BSPointerHandle(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_5(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSMultiBoundNode_BSPointerHandle
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e9730  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TESObjectREFR_BSTSetKeyValuePolicy {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESObjectREFR_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_TESObjectREFR_BSTSetKeyValuePolicy(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectREFR_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectREFR_BSTSetKeyValuePolicy
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e9840  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSTTuple_BSPointerHandle {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSTTuple_BSPointerHandle(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTTuple_BSPointerHandle
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e9950  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSPointerHandle_NiNode {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline void Free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);


struct IdScatterTable
{
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_6(TableEntry* table, uint32_t hash, const TableEntry* source);
    void BSTScatterTableBase_Rehash_BSPointerHandle_NiNode();
};

// Doubles the table (eight entries at first) and reinserts every used entry from the old storage.
void IdScatterTable::BSTScatterTableBase_Rehash_BSPointerHandle_NiNode()
{
    uint32_t oldCapacity = capacity;
    TableEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    TableEntry* newEntries = static_cast<TableEntry*>(Allocate(newCapacity * sizeof(TableEntry)));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeOffset = newCapacity;
    if (newEntries)
    {
        TableEntry* entry = newEntries;
        for (uint32_t remaining = newCapacity; remaining; --remaining)
        {
            entry->next = 0;
            ++entry;
        }
    }

    if (oldEntries)
    {
        TableEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_6(entries, hash, entry);
            }
            ++entry;
        }
        Free(oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSPointerHandle_NiNode

// @f4 0x1403e9a60  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSPointerHandle_TESForm {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_7(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSPointerHandle_TESForm(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_7(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSPointerHandle_TESForm
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e9b70  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiPointer_BSMultiBoundNode {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_8(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_NiPointer_BSMultiBoundNode();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_NiPointer_BSMultiBoundNode() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_8(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiPointer_BSMultiBoundNode

// @f4 0x1403e9c80  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESObjectREFR_NiNode {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_NiNode(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_TESObjectREFR_NiNode(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_NiNode(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESObjectREFR_NiNode

// @f4 0x1403e9cd0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESObjectREFR_TESForm {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_TESForm(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_TESObjectREFR_TESForm(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_TESForm(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESObjectREFR_TESForm

// @f4 0x1403e9d20  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESObjectREFR_NiNode {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_NiNode(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESObjectREFR_NiNode(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_NiNode(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESObjectREFR_NiNode

// @f4 0x1403e9d40  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESObjectREFR_TESForm {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_TESForm(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESObjectREFR_TESForm(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_TESForm(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESObjectREFR_TESForm

// @f4 0x1403e9d60  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_QueuedAttachData {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_QueuedAttachData(Queue* q, bool abFreeMemory) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_QueuedAttachData

// @f4 0x1403e9de0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectREFR_NiNode {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_NiNode(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_TESObjectREFR_NiNode(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_NiNode(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectREFR_NiNode

// @f4 0x1403e9e30  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectREFR_TESForm {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_TESForm(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_TESObjectREFR_TESForm(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_TESForm(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectREFR_TESForm

// @f4 0x1403e9e80  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x400) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x408);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Reserve

// @f4 0x1403e9f70  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_5 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSMultiBoundNode_BSPointerHandle(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_5(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSMultiBoundNode_BSPointerHandle(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_5

// @f4 0x1403ea0c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_TESObjectREFR_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1403ea260  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSTTuple_BSPointerHandle(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTTuple_BSPointerHandle(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}

// @f4 0x1403ea3b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_6 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPointerHandle_NiNode(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_6(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPointerHandle_NiNode(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_6

// @f4 0x1403ea500  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_7 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPointerHandle_TESForm(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_7(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPointerHandle_TESForm(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_7

// @f4 0x1403ea650  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_8 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiPointer_BSMultiBoundNode(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_8(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiPointer_BSMultiBoundNode(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_8

// @f4 0x1403ea7a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_5 {
struct TableKey;


struct PointerTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_5(TableKey* const& key, const uint32_t& value);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference(PointerTable* table, TableEntry* entries, uint32_t hash,
    TableKey* const& key, const uint32_t& value, bool* inserted);
void BSTScatterTableBase_Rehash_BSMultiBoundNode_BSPointerHandle(PointerTable* table);

void PointerTable::BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_5(TableKey* const& aKey, const uint32_t& aValue)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_uint64(&computedHash, aKey, 0);
    const uint32_t hash = computedHash;
    bool functor;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference(this, entries, hash, aKey, aValue, &functor))
        BSTScatterTableBase_Rehash_BSMultiBoundNode_BSPointerHandle(this);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_5

// @f4 0x1403ea830  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
// Scatter hash table mapping a reference pointer to a reference pointer, as used by
// the cell's reference table.  // src: PDB 1.10.155


bool BSCRC32_GenerateCRC_uint64(uint32_t* crc, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectREFR_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(void* table, ScatterTableEntry* entries, uint32_t hash,
                   void* const* key, void* const* value, bool* previousValue);
void BSTScatterTableBase_Rehash_TESObjectREFR_BSTSetKeyValuePolicy(void* table);

struct ScatterTable
{
    uint8_t capacity[0x20];     // table bookkeeping; only the entry array is touched here
    ScatterTableEntry* entries; // 0x20  // src: PDB 1.10.155 (pTable)
};

// Inserts the key/value pair, growing the table until an entry could be taken.
bool BSTScatterTableBase_SetAtImpl_TESObjectREFR_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(ScatterTable* table, void* const* aKey, void* const* aValue)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(&crc, (uint64_t)*aKey, 0);
    uint32_t hash = crc;

    bool previousValue;
    bool taken = BSTScatterTableKernel_SetAt_TESObjectREFR_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, &previousValue);
    while (!taken)
    {
        BSTScatterTableBase_Rehash_TESObjectREFR_BSTSetKeyValuePolicy(table);
        taken = BSTScatterTableKernel_SetAt_TESObjectREFR_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, &previousValue);
    }
    return taken;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1403ea8c0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSTTuple_BSPointerHandle(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSTTuple_BSPointerHandle(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTTuple_BSPointerHandle_TESObjectCELL_Reference_2

// @f4 0x1403ea950  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_6 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSPointerHandle_NiNode(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_6(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSPointerHandle_NiNode(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_6

// @f4 0x1403ea9e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_7 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSPointerHandle_TESForm(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_7(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSPointerHandle_TESForm(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_7

// @f4 0x1403eaa70  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_4(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_NiPointer_BSMultiBoundNode(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_8(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_NiPointer_BSMultiBoundNode(map);
    }
}

// @f4 0x1403eabe0  bsmain/BSOcclusionShape.h:76
namespace ns_BSOcclusionShape_SetRotation {
struct NiPoint4
{
    float v[4];

    NiPoint4& operator=(const NiPoint4& o) throw()
    {
        Set(o.v[0], o.v[1], o.v[2], o.v[3]);
        return *this;
    }

    void Set(float a, float b, float c, float d) throw()
    {
        v[0] = a;
        v[1] = b;
        v[2] = c;
        v[3] = d;
    }
};

struct NiMatrix3
{
    NiPoint4 rows[3];
};

struct BSOcclusionShape
{
    char pad00[0x20];
    NiMatrix3 transform;    // 0x20
    char pad50[4];
    bool bDirtyVertices;                         // 0x54

    void BSOcclusionShape_SetRotation(const NiMatrix3& value);
};

void BSOcclusionShape::BSOcclusionShape_SetRotation(const NiMatrix3& arRotation)
{
    for (int i = 0; i < 3; ++i)
        transform.rows[i] = arRotation.rows[i];
    bDirtyVertices = true;
}
}   // namespace ns_BSOcclusionShape_SetRotation

// @f4 0x1403eac50  bsmain/BSPortal.h:146
// A reference-counted object that frees itself.  src: reasoned name
struct BSPortalSharedNode {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x140.  src: reasoned name
struct BSPortal {
    char unknown000[0x140];
    BSPortalSharedNode* spSharedGeometry;

    void BSPortal_SetSharedGeometryNode(BSPortalSharedNode* other);
};

// Takes a reference to the new object and releases the old one.
void BSPortal::BSPortal_SetSharedGeometryNode(BSPortalSharedNode* other)
{
    BSPortalSharedNode* old = spSharedGeometry;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        spSharedGeometry = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}

// @f4 0x1403eac90  bscore/BSTScatterTable.h:221
namespace ns_BSTScatterTableKernel_SetTableCounters_BSMultiBoundNode_BSPointerHandle {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_BSMultiBoundNode_BSPointerHandle(ThreeInts* ptr, int auiSize)
{
    ptr->second = auiSize;
    ptr->third = auiSize;
    ptr->fourth = auiSize;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_BSMultiBoundNode_BSPointerHandle

// @f4 0x1403eaca0  bscore/BSTScatterTable.h:221
namespace ns_BSTScatterTableKernel_SetTableCounters_TESObjectREFR_BSTSetKeyValuePolicy {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_TESObjectREFR_BSTSetKeyValuePolicy(ThreeInts* ptr, int auiSize)
{
    ptr->second = auiSize;
    ptr->third = auiSize;
    ptr->fourth = auiSize;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_TESObjectREFR_BSTSetKeyValuePolicy

// @f4 0x1403eacb0  bscore/BSTScatterTable.h:221
namespace ns_BSTScatterTableKernel_SetTableCounters_BSTTuple {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_BSTTuple(ThreeInts* ptr, int auiSize)
{
    ptr->second = auiSize;
    ptr->third = auiSize;
    ptr->fourth = auiSize;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_BSTTuple

// @f4 0x1403eacc0  bscore/BSTScatterTable.h:221
namespace ns_BSTScatterTableKernel_SetTableCounters_NiNode {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_NiNode(ThreeInts* ptr, int auiSize)
{
    ptr->second = auiSize;
    ptr->third = auiSize;
    ptr->fourth = auiSize;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_NiNode

// @f4 0x1403eacd0  bscore/BSTScatterTable.h:221
namespace ns_BSTScatterTableKernel_SetTableCounters_TESForm {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_TESForm(ThreeInts* ptr, int auiSize)
{
    ptr->second = auiSize;
    ptr->third = auiSize;
    ptr->fourth = auiSize;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_TESForm

// @f4 0x1403eace0  bscore/BSTScatterTable.h:221
namespace ns_BSTScatterTableKernel_SetTableCounters_NiPointer {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_NiPointer(ThreeInts* ptr, int auiSize)
{
    ptr->second = auiSize;
    ptr->third = auiSize;
    ptr->fourth = auiSize;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_NiPointer

// @f4 0x1403eacf0  shared/misc/handletypes.h:119
namespace ns_HandleDetail_AsKeyStorage_SetValue_NiNode {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void HandleDetail_AsKeyStorage_SetValue_NiNode(Object* obj, void** aValue)
{
    obj->ptr = *aValue;
}
}   // namespace ns_HandleDetail_AsKeyStorage_SetValue_NiNode

// @f4 0x1403ead00  shared/misc/handletypes.h:119
namespace ns_HandleDetail_AsKeyStorage_SetValue_TESForm {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void HandleDetail_AsKeyStorage_SetValue_TESForm(Object* obj, void** aValue)
{
    obj->ptr = *aValue;
}
}   // namespace ns_HandleDetail_AsKeyStorage_SetValue_TESForm

// @f4 0x1403ead10  shared/misc/handletypes.h:119
namespace ns_HandleDetail_AsKeyStorage_SetValue_NiPointer {
class BSMultiBoundNode
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct RefHolder
{
    void* unk00;
    BSMultiBoundNode* ptr;   // 0x08
};

void HandleDetail_AsKeyStorage_SetValue_NiPointer(RefHolder* self, BSMultiBoundNode** aValue)
{
    BSMultiBoundNode* newObj = *aValue;
    BSMultiBoundNode* oldObj = self->ptr;
    if (oldObj != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        self->ptr = newObj;
        if (oldObj && _InterlockedDecrement(&oldObj->refCount) == 0)
            oldObj->DeleteThis();
    }
}
}   // namespace ns_HandleDetail_AsKeyStorage_SetValue_NiPointer

// @f4 0x1403ead40  bscore/BSTScatterTable.h:1617
// Stores *apValue into the 32-bit field at offset 8. Name unknown.
struct BSTScatterTableDefaultKVStorage_SetValue_BSMultiBoundNode_Object
{
    void* pField00;          // 00
    unsigned int uiField08;  // 08
};

void BSTScatterTableDefaultKVStorage_SetValue_BSMultiBoundNode(BSTScatterTableDefaultKVStorage_SetValue_BSMultiBoundNode_Object* apObject, const unsigned int* apValue)
{
    apObject->uiField08 = *apValue;
}

// @f4 0x1403ead50  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSTTuple_BSPointerHandle {
struct Self {
    void* f000;
    int value;
};

// src: reasoned - field accessor at offset 0x8
void BSTScatterTableDefaultKVStorage_SetValue_BSTTuple_BSPointerHandle(Self* self, const int* aValue)
{
    self->value = *aValue;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSTTuple_BSPointerHandle

// @f4 0x1403ead60  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_BSMultiBoundNode_BSPointerHandle {
struct Self {
    void* f000;
    int value;
};

// src: reasoned - field accessor at offset 0x8
void BSTScatterTableEntry_SetValue_BSMultiBoundNode_BSPointerHandle(Self* self, const int* aValue)
{
    self->value = *aValue;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_BSMultiBoundNode_BSPointerHandle

// @f4 0x1403ead70  bscore/BSTScatterTable.h:79
// Does nothing (an empty override or callback).
void BSTScatterTableEntry_SetValue_TESObjectREFR_BSTSetKeyValuePolicy()
{
}

// @f4 0x1403ead80  bscore/BSTScatterTable.h:79
// Object whose second field receives a 32-bit value from an external source.
class Unk1403EAD80 {
public:
    void BSTScatterTableEntry_SetValue_BSTTuple_uint(const int* value);

    void* unk00;
    int unk08;
};

// Copies the pointed-to value into the object's second field.
void Unk1403EAD80::BSTScatterTableEntry_SetValue_BSTTuple_uint(const int* value)
{
    unk08 = *value;
}

// @f4 0x1403ead90  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_NiNode {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue_NiNode(Object* obj, void** aValue)
{
    obj->ptr = *aValue;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_NiNode

// @f4 0x1403eada0  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_TESForm {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue_TESForm(Object* obj, void** aValue)
{
    obj->ptr = *aValue;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_TESForm

// @f4 0x1403eadb0  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_NiPointer_BSMultiBoundNode {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
};

struct Holder
{
    void* pad00;
    NiRefObject* ptr;     // 0x08

    void BSTScatterTableEntry_SetValue_NiPointer_BSMultiBoundNode(NiRefObject* const* other);
};

void Holder::BSTScatterTableEntry_SetValue_NiPointer_BSMultiBoundNode(NiRefObject* const* aValue)
{
    NiRefObject* object = *aValue;
    NiRefObject* old = ptr;
    if (old != object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSTScatterTableEntry_SetValue_NiPointer_BSMultiBoundNode

// @f4 0x1403eade0  bscore/bstset.h:34
// Empty function: no observable work. Name unknown.
void BSTSetKeyValuePolicy_TESObjectREFR_TESObjectREFR_SetValue()
{
}

// @f4 0x1403eadf0  bscore/BSTArray.h:346
struct Swap18 { void* p; uint32_t a; uint32_t pad; uint32_t b; };
template <class T> inline void SwapValues(T& x, T& y) { T t = x; x = y; y = t; }
void SwapEntryFields(Swap18* x, Swap18* y) { SwapValues(y->b, x->b); SwapValues(y->a, x->a); SwapValues(y->p, x->p); }

// @f4 0x1403eae20  bscore/BSNonReentrantSpinLock.h:64
// Reasoned: a spin lock word; tries to take it (with a fence on success).
struct BSNonReentrantSpinLock_TryLock_Lock
{
    bool BSNonReentrantSpinLock_TryLock();
    volatile long state;
};

bool BSNonReentrantSpinLock_TryLock_Lock::BSNonReentrantSpinLock_TryLock()
{
    bool taken = _InterlockedCompareExchange(&state, 1, 0) == 0;
    if (taken)
        _mm_mfence();
    return taken;
}

// @f4 0x1403eaed0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_begin {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_begin() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_begin

// @f4 0x1429ccb70  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL_Reference {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL_Reference();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL_Reference() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL_Reference);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL_Reference

// @f4 0x1429ccba0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectCELL_Reference()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429ccbb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCELL_Reference {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCELL_Reference();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCELL_Reference()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCELL_Reference);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCELL_Reference

// @f4 0x1429ccbc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL_Reference {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL_Reference();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL_Reference()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL_Reference);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL_Reference

// @f4 0x1429ccbd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL_Reference {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL_Reference();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL_Reference()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL_Reference);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL_Reference

// @f4 0x1429ccbe0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectCELL_Reference();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectCELL_Reference()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectCELL_Reference);
}

// @f4 0x1429ccbf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCELL_Reference {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCELL_Reference();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCELL_Reference()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCELL_Reference);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCELL_Reference

// @f4 0x1429ccc00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL_Reference {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL_Reference();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL_Reference()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL_Reference);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL_Reference

// @f4 0x1429ccc10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL_Reference {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL_Reference();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL_Reference()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL_Reference);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL_Reference

// @f4 0x1429ccc20  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectCELL_Reference();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectCELL_Reference()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectCELL_Reference);
}

// @f4 0x1429ccc30  shared/tesforms/world/TESObjectCELL_Reference.cpp:848
extern int AddRefLock_uiLockCount;

void init_AddRefLock()
{
    AddRefLock_uiLockCount = 0;
}

// @f4 0x1429ccc40  shared/tesforms/world/TESObjectCELL_Reference.cpp:187
extern int ChildLockLock_uiLockCount;

void init_ChildLockLock()
{
    ChildLockLock_uiLockCount = 0;
}

// @f4 0x1429ccc50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESObjectCELL_Reference {
extern float DEG_1_TESObjectCELL_Reference;
extern float real_41700000;
extern float DEG_15_TESObjectCELL_Reference;

void init_DEG_15_TESObjectCELL_Reference()
{
	DEG_15_TESObjectCELL_Reference = real_41700000 * DEG_1_TESObjectCELL_Reference;
}
}   // namespace ns_init_DEG_15_TESObjectCELL_Reference

// @f4 0x1429ccc70  bscore/bscoremath.h:44
extern float DEG_TO_RAD_TESObjectCELL_Reference;
extern float DEG_1_TESObjectCELL_Reference;

void init_DEG_1_TESObjectCELL_Reference()
{
    DEG_1_TESObjectCELL_Reference = DEG_TO_RAD_TESObjectCELL_Reference;
}

// @f4 0x1429ccc90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESObjectCELL_Reference[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectCELL_Reference()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectCELL_Reference, 0);
}

// @f4 0x1429ccca0  shared/tesforms/world/TESObjectCELL_Reference.cpp:1937
namespace ns_init_LoadedRefArrayLock {
void atexit_LoadedRefArrayLock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LoadedRefArrayLock()
{
    atexit_atonexit(atexit_LoadedRefArrayLock);
}
}   // namespace ns_init_LoadedRefArrayLock

// @f4 0x1429cccb0  shared/tesforms/world/TESObjectCELL_Reference.cpp:1938
namespace ns_init_LoadedRefArrayRefOpMap {
void atexit_LoadedRefArrayRefOpMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LoadedRefArrayRefOpMap()
{
    atexit_atonexit(atexit_LoadedRefArrayRefOpMap);
}
}   // namespace ns_init_LoadedRefArrayRefOpMap

// @f4 0x1429cccc0  shared/tesforms/world/TESObjectCELL_Reference.cpp:139
extern unsigned char NodeChildLockTag[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_NodeChildLockTag();

void init_NodeChildLockTag()
{
    BSFixedString_ctor_char(NodeChildLockTag, "NCL");
    atexit_atonexit(atexit_NodeChildLockTag);
}

// @f4 0x1429cccf0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectCELL_Reference {
extern float fHk2BSScaleSC_TESObjectCELL_Reference;
extern float fBS2HkScaleSC_TESObjectCELL_Reference;

float init_bhkConvert_fBS2HkScaleSC_TESObjectCELL_Reference()
{
    fBS2HkScaleSC_TESObjectCELL_Reference = 1.0f / fHk2BSScaleSC_TESObjectCELL_Reference;
    return 1.0f / fHk2BSScaleSC_TESObjectCELL_Reference;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectCELL_Reference

// @f4 0x1429ccd10  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectCELL_Reference {
extern float DEG_15_TESObjectCELL_Reference;
extern float fMaxAngleToConsiderForwardC_TESObjectCELL_Reference;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectCELL_Reference()
{
    fMaxAngleToConsiderForwardC_TESObjectCELL_Reference = DEG_15_TESObjectCELL_Reference;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectCELL_Reference

// @f4 0x1429ccd30  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectCELL_Reference {
extern float DEG_1_TESObjectCELL_Reference;
extern float fSmallAngleS_TESObjectCELL_Reference;

void init_Movement_Constants_fSmallAngleS_TESObjectCELL_Reference()
{
    fSmallAngleS_TESObjectCELL_Reference = DEG_1_TESObjectCELL_Reference;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectCELL_Reference

// @f4 0x1429ccd50  bspathfinding/MovementDefines.h:208
extern float DEG_1_TESObjectCELL_Reference;
extern float fSmallAngleSpeedS_TESObjectCELL_Reference;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectCELL_Reference()
{
    fSmallAngleSpeedS_TESObjectCELL_Reference = DEG_1_TESObjectCELL_Reference;
}

// @f4 0x1429ccd70  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectCELL_Reference {
extern "C" float fBS2HkScaleSC_TESObjectCELL_Reference;
extern "C" float vBS2HkScaleSC_TESObjectCELL_Reference;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectCELL_Reference;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectCELL_Reference;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectCELL_Reference()
{
    float v = fBS2HkScaleSC_TESObjectCELL_Reference;
    vBS2HkScaleSC_TESObjectCELL_Reference = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectCELL_Reference = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectCELL_Reference = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectCELL_Reference

// @f4 0x1429ccda0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectCELL_Reference {
extern "C" float fHk2BSScaleSC_TESObjectCELL_Reference;
extern "C" float vHk2BSScaleSC_TESObjectCELL_Reference;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectCELL_Reference;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectCELL_Reference;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectCELL_Reference()
{
    float v = fHk2BSScaleSC_TESObjectCELL_Reference;
    vHk2BSScaleSC_TESObjectCELL_Reference = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectCELL_Reference = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectCELL_Reference = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectCELL_Reference

// @f4 0x142b697c0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b69820
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectCELL_Reference()
{
}

// @f4 0x142b69830
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL_Reference {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL_Reference()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectCELL_Reference

// @f4 0x142b69840
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL_Reference {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL_Reference()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectCELL_Reference

// @f4 0x142b69850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectCELL_Reference {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectCELL_Reference()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectCELL_Reference

// @f4 0x142b69860
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectCELL_Reference()
{
}

// @f4 0x142b69870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL_Reference {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL_Reference()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectCELL_Reference

// @f4 0x142b69880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL_Reference {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL_Reference()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectCELL_Reference

// @f4 0x142b69890
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectCELL_Reference {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectCELL_Reference()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectCELL_Reference

// @f4 0x142b698a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_LoadedRefArrayLock()
{
}

// @f4 0x142b698b0
namespace ns_atexit_LoadedRefArrayRefOpMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadedRefArrayRefOpMap_at_8;
void BSTScatterTableBase_dtor_BSTTuple_BSPointerHandle(void *object);

void atexit_LoadedRefArrayRefOpMap() { BSTScatterTableBase_dtor_BSTTuple_BSPointerHandle(&LoadedRefArrayRefOpMap_at_8); }
}   // namespace ns_atexit_LoadedRefArrayRefOpMap

// @f4 0x142b698c0
namespace ns_atexit_NodeChildLockTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NodeChildLockTag;
void BSFixedString_dtor(void *object);

void atexit_NodeChildLockTag() { BSFixedString_dtor(&NodeChildLockTag); }
}   // namespace ns_atexit_NodeChildLockTag
