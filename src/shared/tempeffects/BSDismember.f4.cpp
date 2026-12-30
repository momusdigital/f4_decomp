// Functions of shared/tempeffects/BSDismember in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <Windows.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <string.h>
#include "NiExtraData.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BSTArrayIterator.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/HandleManager.h"
#include "shared/BGSObjectInstance.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "NiAVObject.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "BSReadWriteLock.h"
#include "types/HavokBodySaveLoad.h"
#include "types/BSGeometry.h"
#include "types/NiNode.h"
#include "types/BGSBodyPart.h"
#include "NiObjectNET.h"
#include "types/BGSBodyPartData.h"
#include "types/BSDismembermentExtraData.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ScrapHeap.h"
#include "types/NiCamera.h"
#include "types/NiExtraDataContainer.h"
#include "types/BSGeometrySegmentData.h"
#include "types/bhkNPCollisionObject.h"
#include "enums/BGSBodyPartDefs.h"
#include "enums/BSContainer.h"

// @f4 0x1402adc00  shared/tempeffects/BSDismember.cpp:1167
namespace ns_BGSDismembermentManager_ProcessQueuedDismemberments {

template <class T0, class T1>
class BSPointerHandle : public T1 {
public:
    BSPointerHandle(const BSPointerHandle& other) : T1(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->iBits == other.iBits; }
};

struct FinalizeDismembermentData {
    ~FinalizeDismembermentData();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};

namespace {
    void FinalizeDismembermentForActor(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > actorHandle,
        FinalizeDismembermentData* data);
}

class BSNonReentrantSpinLock {
public:
    struct SpinWait {
        uint32_t count;
        SpinWait() : count(0) {}
        void Wait() {
            if (count < 10000) {
                ++count;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
    };

    void Lock() {
        SpinWait wait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            wait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};

class BGSDismembermentManager {
public:
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

    class DismemberState {
    public:
        char pad00[0x40];
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > actorHandle;
    };

    struct DismemberStateRing {
        char pad00[0x7a00];
        DismemberState* states[256];
        char pad8200[0x40];
        volatile uint64_t headIndex;
        char pad82c8[0x38];
        uint64_t processIndex;
        char pad8308[0x38];
        volatile uint64_t tailIndex;
        char pad8348[0xb8];

        bool HasPending() const {
            uint64_t process = processIndex;
            return process != headIndex;
        }
        bool IsIdle() const { return tailIndex == headIndex; }
        DismemberState* GetProcessState() const { return states[processIndex % 256]; }
        DismemberState* GetState(uint64_t index) const { return states[index % 256]; }
    };

    struct FinalizeEntry {
        ObjectRefHandle key;
        uint32_t pad04;
        FinalizeDismembermentData* value;
        FinalizeEntry* next;
    };

    struct FinalizeMap {
        char pad00[0x0c];
        uint32_t size;
        uint32_t freeCount;
        uint32_t lastFree;
        char pad20[0x10];
        FinalizeEntry* entries;

        uint32_t GetCount() const { return size - freeCount; }
    };

    void ProcessQueuedDismemberments();

private:
    void ApplyDismemberment(DismemberState& state);

    char pad00[0x80];
    DismemberStateRing StateRing;
    BSNonReentrantSpinLock FinalizeDismembermentMapLock;
    FinalizeMap FinalizeDismembermentMap;
};

// src: PC_PDB_2019 0x1402adc00
void BGSDismembermentManager::ProcessQueuedDismemberments()
{
    if (StateRing.HasPending())
    {
        DismemberState* current = StateRing.GetProcessState();
        bool bActorInProgress = false;
        for (uint64_t i = StateRing.tailIndex; !bActorInProgress && i != StateRing.processIndex; ++i)
        {
            bActorInProgress = (StateRing.GetState(i)->actorHandle == current->actorHandle);
        }
        if (!bActorInProgress)
        {
            ApplyDismemberment(*current);
            ++StateRing.processIndex;
        }
        return;
    }

    if (StateRing.IsIdle() && FinalizeDismembermentMap.GetCount() != 0)
    {
        BSAutoLock<BSNonReentrantSpinLock> lock(FinalizeDismembermentMapLock);
        auto fn = [](ObjectRefHandle handle, FinalizeDismembermentData* data) {
            FinalizeDismembermentForActor(handle, data);
            delete data;
        };
        FinalizeEntry* entry = FinalizeDismembermentMap.entries;
        if (entry)
        {
            uint32_t remaining = FinalizeDismembermentMap.size;
            while (remaining-- != 0)
            {
                if (entry->next != 0)
                {
                    fn(entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        }
        else
        {
            FinalizeDismembermentMap.size = 0;
        }
        FinalizeDismembermentMap.freeCount = FinalizeDismembermentMap.size;
        FinalizeDismembermentMap.lastFree = FinalizeDismembermentMap.size;
    }
}
}   // namespace ns_BGSDismembermentManager_ProcessQueuedDismemberments

// @f4 0x1402af400  shared/tempeffects/BSDismember.cpp:3301
namespace ns_BGSDismembermentManager_AddFinalizeDismembermentObject {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  long value;
  void acquire() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
      spin.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct QueueGuard {
  BSNonReentrantSpinLock *lock;
  QueueGuard(BSNonReentrantSpinLock &mutex) : lock(&mutex) { lock->acquire(); }
  ~QueueGuard() {
    if (lock) {
      lock->release();
    }
  }
};

template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &h) : Handle(h) {}
  bool operator==(const BSPointerHandle &other) const {
    return this->value == other.value;
  }
};
typedef BSPointerHandle<TESObjectREFR> ActorHandle;
class NiAVObject {
public:
  struct Dispatch {
    void (*destructor)(NiAVObject *, unsigned);
    void (*DeleteThis)(NiAVObject *);
    void *other[43];
    void (*setCulled)(NiAVObject *, bool);
  } *vtable;
  long refCount;
  char sceneState[0xfc];
  unsigned __int64 m_uFlags;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    if (!_InterlockedDecrement(&refCount))
      vtable->DeleteThis(this);
  }
};
template <class T, class U> struct BSTTuple {
  T first;
  U second;
};
typedef BSTTuple<NiPointer<NiAVObject>, bool> DetachObject;

template <class T, class A = BSTObjectArenaHeapAlloc, unsigned Count = 16>
class BSTObjectArena {
  struct Page;
  Page *pHead;
  Page **ppTail;
  Page *pCurr, *pAvail;
  char *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;
  void *Reserve();

public:
  BSTObjectArena()
      : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0),
        pCurrHeadPos(0), Size(0) {}
  template <class Arg> void Add(const Arg &value) {
    void *slot = Reserve();
    if (slot)
      new (slot) T(value);
  }
};
struct FinalizeDismembermentData {
  BSTObjectArena<DetachObject> DetachObjects;
  BSTObjectArena<NiPointer<NiAVObject>> UncullObjects;
  BSTObjectArena<HavokBodySaveLoad> CachedHavokPhysicsSaveLoadData;
};
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
template <class K> struct BSTScatterTableDefaultHashPolicy {};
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
  static unsigned Hash(const typename Traits::Key &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key.value, 0);
    return hash;
  }
  Entry *GetNewEntry(Entry *);
  __forceinline Entry *FindEntry(const typename Traits::Key &key) const {
    unsigned hash = Hash(key);
    Entry *match = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            match = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return match;
  }
  __forceinline bool get(const typename Traits::Key &key, V &value) const {
    Entry *result = FindEntry(key);
    if (result)
      value = result->value;
    return result != 0;
  }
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

protected:
  bool QContainsKeyImpl(const typename Traits::Key &) const;

public:
  bool contains(const typename Traits::Key &key) const {
    return QContainsKeyImpl(key);
  }
  __forceinline void set(const typename Traits::Key &key,
                         const typename Traits::Value &value) {
    unsigned hash = Kernel::Hash(key);
    typename Kernel::NoOpPreviousValueFunctor previous;
    while (!this->SetAt(this->entries, hash, key, value, previous))
      Rehash();
  }
};
typedef BSTScatterTableEntry<ActorHandle, FinalizeDismembermentData *,
                             BSTScatterTableDefaultKVStorage>
    MapEntry;
typedef BSTScatterTableTraits<ActorHandle, FinalizeDismembermentData *,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<ActorHandle>,
                              BSTScatterTableHeapAllocator<MapEntry>, 8>
    MapTraits;
typedef BSTScatterTableBase<MapTraits> FinalizeTable;
class BGSDismembermentManager {
public:
  char managerState[0x8400];
  BSNonReentrantSpinLock FinalizeDismembermentMapLock;
  struct FinalizeMap {
    void *hashPolicy;
    FinalizeTable table;
  } FinalizeDismembermentMap;
  void AddFinalizeDismembermentObject(ActorHandle, NiAVObject *, bool, bool);
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
struct MarkGeometry {
  int operator()(BSGeometry *geometry) const {
    geometry->m_uFlags |= 0x100000;
    return 0;
  }
};
extern int BSVisit_TraverseScenegraphGeometries_lambda_aac01282(NiAVObject *, const MarkGeometry &);

extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);

// src: PC_PDB_2019 0x1402af400
void BGSDismembermentManager::AddFinalizeDismembermentObject(
    ActorHandle ahActor, NiAVObject *apObject, bool abRetarget3D,
    bool abDetach) {
  FinalizeDismembermentData *pfinalizeData = 0;
  QueueGuard guard(FinalizeDismembermentMapLock);
  FinalizeTable &map = FinalizeDismembermentMap.table;
  if (map.contains(ahActor)) {
    map.get(ahActor, pfinalizeData);
  } else {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *mem = MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                              sizeof(FinalizeDismembermentData), 0, false);
    pfinalizeData = mem ? new (mem) FinalizeDismembermentData : 0;
    map.set(ahActor, pfinalizeData);
  }
  if (abDetach) {
    BSVisit_TraverseScenegraphGeometries_lambda_aac01282(apObject, MarkGeometry());
    DetachObject detachObj;
    detachObj.first = apObject;
    detachObj.second = abRetarget3D;
    pfinalizeData->DetachObjects.Add(detachObj);
  } else {
    apObject->vtable->setCulled(apObject, true);
    pfinalizeData->UncullObjects.Add(apObject);
  }
}
}   // namespace ns_BGSDismembermentManager_AddFinalizeDismembermentObject

// @f4 0x1402af6d0  shared/tempeffects/BSDismember.cpp:3341
namespace ns_BGSDismembermentManager_AddFinalizeDismembermentPhysicsLoad {

struct HavokBodySaveLoad {
    char data[0x38];
};

template <class T0, class T1>
class BSPointerHandle : public T1 {
public:
    BSPointerHandle(const BSPointerHandle& other) : T1(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->iBits == other.iBits; }
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& out, uint32_t val, uint32_t seed);
}

class BSNonReentrantSpinLock {
public:
    struct SpinWait {
        uint32_t count;
        SpinWait() : count(0) {}
        void Wait() {
            if (count < 10000) {
                ++count;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
    };

    void Lock() {
        SpinWait wait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            wait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};


struct BSTObjectArenaScrapAlloc {};

template <class T, class Alloc, uint32_t PageSize>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[PageSize];
        Page* next;
    };

    BSTObjectArena()
        : head(0), nextPage(&head), current(0), freePages(0), currAlloc(0), currFront(0), count(0) {}

    void RemoveHeadPage(bool bFreePages) {
        Page* next = head->next;
        if (head == current) {
            currAlloc = 0;
            currFront = 0;
            nextPage = &head;
            current = 0;
        } else {
            currFront = next->items;
        }
        if (bFreePages) {
            Alloc::Deallocate(head);
        } else {
            head->next = freePages;
            freePages = head;
        }
        head = next;
    }

    void ClearFront(bool bFreePages) {
        ++currFront;
        if (currFront >= &head->items[PageSize]) {
            RemoveHeadPage(bFreePages);
        }
        --count;
    }

    void Clear(bool bFreePages) {
        while (count != 0) {
            ClearFront(bFreePages);
        }
        while (head != 0) {
            RemoveHeadPage(bFreePages);
        }
        nextPage = &head;
        current = 0;
        currAlloc = 0;
        currFront = 0;
        if (bFreePages) {
            while (freePages != 0) {
                Page* next = freePages->next;
                Alloc::Deallocate(freePages);
                freePages = next;
            }
        }
    }

    template <class DstAlloc, uint32_t DstPageSize>
    void CopyTo(BSTObjectArena<T, DstAlloc, DstPageSize>& dst) const;

    Page* head;
    Page** nextPage;
    Page* current;
    Page* freePages;
    T* currAlloc;
    T* currFront;
    uint32_t count;
};

struct FinalizeObjectEntry {
    char data[0x10];
};

struct FinalizePartEntry {
    char data[0x08];
};

struct FinalizeDismembermentData {
    static void* operator new(size_t sz) { return MemoryManager::Instance().Allocate(sz, 0, false); }
    BSTObjectArena<FinalizeObjectEntry, BSTObjectArenaHeapAlloc, 16> objects;
    BSTObjectArena<FinalizePartEntry, BSTObjectArenaHeapAlloc, 16> parts;
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16> havokBodies;
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    uint32_t pad04;
    Value value;
    BSTScatterTableEntry* next;
};


template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
struct BSTScatterTableKernel {
    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(
        typename Traits::EntryType* table,
        uint32_t hash,
        const typename Traits::KeyType& key,
        const typename Traits::ValueType& val,
        Functor& prevFunctor);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    EntryType* sentinel;
    uint64_t pad18;
    EntryType* entries;

    static uint32_t ComputeHash(const KeyType& key) {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key.iBits, 0);
        return hash;
    }

    EntryType* FindEntry(const KeyType& key, uint32_t hash) const {
        EntryType* found = 0;
        if (entries) {
            EntryType* e = &entries[hash & (size - 1)];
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

    bool GetAt(const KeyType& key, ValueType& outVal) const {
        EntryType* e = FindEntry(key, ComputeHash(key));
        if (e) {
            outVal = e->value;
            return true;
        }
        return false;
    }

    bool SetAt(const KeyType& key, const ValueType& val) {
        uint32_t hash = ComputeHash(key);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor prevFunctor;
        while (!BSTScatterTableKernel<Traits>::SetAt(entries, hash, key, val, prevFunctor)) {
            Rehash();
        }
        return true;
    }

    bool Contains(const KeyType& key) const { return QContainsKeyImpl(key); }

protected:
    bool QContainsKeyImpl(const KeyType& key) const;

private:
    void Rehash();
};

class BGSDismembermentManager {
public:
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
    typedef BSTScatterTableEntry<ObjectRefHandle, FinalizeDismembermentData*, BSTScatterTableDefaultKVStorage> FinalizeEntry;
    typedef BSTScatterTableTraits<
        ObjectRefHandle,
        FinalizeDismembermentData*,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<ObjectRefHandle>,
        BSTScatterTableHeapAllocator<FinalizeEntry>,
        8> FinalizeTraits;

    struct FinalizeMap {
        uint64_t pad00;
        BSTScatterTableBase<FinalizeTraits> table;
    };

    void AddFinalizeDismembermentPhysicsLoad(
        ObjectRefHandle actorHandle,
        BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>& havokBodies);

private:
    char pad00[0x8400];
    BSNonReentrantSpinLock FinalizeDismembermentMapLock;
    FinalizeMap FinalizeDismembermentMap;
};

// src: PC_PDB_2019 0x1402af6d0
void BGSDismembermentManager::AddFinalizeDismembermentPhysicsLoad(
    ObjectRefHandle ahActor,
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>& arCachedPhysicsLoadData)
{
    FinalizeDismembermentData* pfinalizeData = 0;
    FinalizeDismembermentData* data;
    BSAutoLock<BSNonReentrantSpinLock> lock(FinalizeDismembermentMapLock);
    if (FinalizeDismembermentMap.table.Contains(ahActor))
    {
        FinalizeDismembermentMap.table.GetAt(ahActor, pfinalizeData);
        data = pfinalizeData;
    }
    else
    {
        data = new FinalizeDismembermentData();
        pfinalizeData = data;
        FinalizeDismembermentMap.table.SetAt(ahActor, pfinalizeData);
    }
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>& dst = data->havokBodies;
    dst.Clear(true);
    arCachedPhysicsLoadData.CopyTo(dst);
}
}   // namespace ns_BGSDismembermentManager_AddFinalizeDismembermentPhysicsLoad

// @f4 0x1402afc70  shared/tempeffects/BSDismember.cpp:902
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSDismembermentManager_DismemberStateRing_TryPush {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long auiMilliseconds);

// src: PC_PDB_2019 (DISMEMBERMENT_CREATION_DATA, 0xA0 bytes: the reference pose, the actor, the nodes and texture sets,
// the cut and its flags; copied out of line)
struct DISMEMBERMENT_CREATION_DATA
{
    DISMEMBERMENT_CREATION_DATA(const DISMEMBERMENT_CREATION_DATA& arData);
    ~DISMEMBERMENT_CREATION_DATA();

    char cData[0xA0];
};

// src: PC_PDB_2019 (BSTAtomicValue: a value changed with interlocked operations)
template <class T>
struct BSTAtomicValue
{
    T Value;
};

namespace BSTLocklessQueue
{
    // src: PC_PDB_2019 (PtrMultiProdCons: a lockless queue of pointers, many producers and consumers, 0xA00 bytes)
    template <class T, int SIZE, int FLAGS>
    class PtrMultiProdCons
    {
    public:
        // Takes the next pointer, or null when the queue is empty.
        T* Next();

        char cData[0xA00];
    };
}

class BGSDismembermentManager
{
public:
    // src: PC_PDB_2019 (DismemberState: the creation data, then the cut's working arrays and nodes)
    class DismemberState
    {
    public:
        __forceinline explicit DismemberState(const DISMEMBERMENT_CREATION_DATA& arData) :
            kData(arData),
            pFirstNode(0),
            pSecondNode(0)
        {
        }
        ~DismemberState();

        DISMEMBERMENT_CREATION_DATA kData;                    // 0x00
        BSTArray<void*, BSTArrayHeapAllocator> kFirstArray;   // 0xA0
        BSTArray<void*, BSTArrayHeapAllocator> kSecondArray;  // 0xB8
        void* pFirstNode;                                     // 0xD0
        void* pSecondNode;                                    // 0xD8
    };

    // src: PC_PDB_2019 (DismemberStateRing, 0x8380 bytes: the free states, their storage, a 256-slot ring of pending
    // states and its cursors, each on its own cache line)
    class DismemberStateRing
    {
    public:
        bool TryPush(const DISMEMBERMENT_CREATION_DATA& aData);

        BSTLocklessQueue::PtrMultiProdCons<DismemberState, 256, 0> Free;   // 0x0000
        char BufferA[0x7000];                                             // 0x0A00
        DismemberState* PendingA[256];                                    // 0x7A00
        BSTAtomicValue<unsigned __int64> Claimed;                         // 0x8200
        char cPad8208[0x38];
        volatile unsigned __int64 Committed;                              // 0x8240
        char cPad8248[0x38];
        unsigned __int64 ProcessCursor;                                   // 0x8280
        char cPad8288[0x38];
        volatile unsigned __int64 PostProcessCursor;                      // 0x82C0
        char cPad82C8[0x38];
        BSTAtomicValue<unsigned __int64> ConsumptionBarrier;              // 0x8300
        char cPad8308[0x78];
    };
};

// Takes a free state, claims the next pending slot (unless the ring is full up to the post-process cursor), builds
// the state there from the creation data and commits the slot in claim order. Returns whether a free state was taken.
// src: PC_PDB_2019 0x1402afc70
bool BGSDismembermentManager::DismemberStateRing::TryPush(const DISMEMBERMENT_CREATION_DATA& aData)
{
    DismemberState* pState = Free.Next();
    const bool bHaveState = pState != 0;
    if (bHaveState)
    {
        unsigned int uiSpins = 0;
        unsigned __int64 uiSeen = Claimed.Value;
        unsigned __int64 uiNext = uiSeen + 1;
        unsigned __int64 uiSlot = uiSeen;
        while (static_cast<unsigned char>(PostProcessCursor ^ uiNext) != 0)
        {
            uiSeen = static_cast<unsigned __int64>(_InterlockedCompareExchange64(reinterpret_cast<__int64*>(&Claimed.Value),
                static_cast<__int64>(uiNext), static_cast<__int64>(uiSlot)));
            if (uiSeen == uiSlot)
            {
                PendingA[static_cast<unsigned char>(uiSlot)] = new (pState) DismemberState(aData);
                _mm_mfence();
                while (Committed != uiSlot)
                {
                    if (uiSpins < 10000)
                    {
                        ++uiSpins;
                        Sleep(0);
                    }
                    else
                    {
                        Sleep(1);
                    }
                }
                Committed = uiNext;
                break;
            }
            if (uiSpins < 10000)
            {
                ++uiSpins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
            uiNext = uiSeen + 1;
            uiSlot = uiSeen;
        }
    }
    return bHaveState;
}
}   // namespace ns_BGSDismembermentManager_DismemberStateRing_TryPush
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1402b0280  shared/tempeffects/BSDismember.cpp:1231
namespace ns_BGSDismembermentManager_HandleLimbReplacement {
// src: PC_PDB_2019 0x1402b0280


class NiRefObjectT {
public:
    virtual ~NiRefObjectT();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;
};

class NiAVObject : public NiRefObjectT {
public:
    virtual void GetRTTI();
    virtual void V003();
    virtual NiNode* IsNode();
};



template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace BGSBodyPartDefs {
enum LIMB_ENUM { };
enum CAUSE_OF_DEATH { };
}



class TESFormT {
public:
    virtual ~TESFormT();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V005();
    virtual void V006();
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
    virtual void V032();
    virtual void V033();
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
    virtual void V04c();
    virtual void V04d();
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
    virtual void V070();
    virtual void V071();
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
    virtual NiAVObject* Get3D(bool abBackground) const;

    unsigned char pad08[0x12];
    unsigned char cFormType;   // 0x1a
    unsigned char pad1b[5];
};


class TESObjectREFR : public TESFormT, public BSHandleRefObject {
public:
    void SetDismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb, const BGSObjectInstance& arObject, BGSBodyPartDefs::CAUSE_OF_DEATH aeCause, BGSBodyPartDefs::LIMB_ENUM aeLimb2, bool abExplode, const BSFixedString& arBoneName, float afCutOffset);
    void SetDismembermentAppliedTo3D(BGSBodyPartDefs::LIMB_ENUM aeLimb);
    void UpdateReference3DStencilRef();
    static bool AddAddonNodes(NiNode* apNode);
    static bool AddMasterParticleAddonNodes(NiNode* apNode, bool abFlag);
};

class Actor : public TESObjectREFR {
public:
    BGSBodyPartData* GetBodyPartData() const;
    void ProcessNonLethalDismemberment(BGSBodyPart* apBodyPart);
};

template <int A, int B> class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};


template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abA, bool abB);
};


class NiAVObjectNamed {
public:
    unsigned char pad00[0x10];
    BSFixedString m_kName;   // 0x10
};

class BSShaderTextureSet;
class ActorValueInfo;
struct DISMEMBERMENT_CREATION_DATA {
    NiTransform ReferencePose;                                           // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;       // 0x40
    NiPointer<NiNode> spModelRoot;                                       // 0x48
    NiPointer<NiAVObjectNamed> spDismemberBone;                          // 0x50
    BSShaderTextureSet* spDismemberTexSet;                                             // 0x58
    BSShaderTextureSet* spMeatCollarTexSet;                                            // 0x60
    BGSObjectInstance DismemberObject;                                   // 0x68
    const ActorValueInfo* pDismemberLocation;                                      // 0x78
    float fCutOffset;                                                    // 0x80
    float fCutRadius;                                                    // 0x84
    float fTessellationFactor;                                           // 0x88
    BGSBodyPartDefs::LIMB_ENUM eLimb;                                    // 0x8c
    BGSBodyPartDefs::CAUSE_OF_DEATH eDismemberCause;                     // 0x90
    unsigned int uiSeg;                                                  // 0x94
    bool bAlreadyDismembered;                                            // 0x98
    bool bBodyBloodSpray;                                                // 0x99
    bool bSpawnEffects;                                                  // 0x9a
    bool bExplode;                                                       // 0x9b
    bool bBloodyMess;                                                    // 0x9c
    bool bModelSwapDismemberment;                                        // 0x9d
    bool bNoBodyStump;                                                   // 0x9e
    bool bFindFirstValidChildBone;                                       // 0x9f
};

class BSDismembermentLimbExtraData {
public:
    enum GEOMETRY_TYPE { };

    BSDismembermentLimbExtraData(int aiLimb, GEOMETRY_TYPE aeType);
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

    unsigned char pad00[0x20];
};

extern BSFixedString FixedStrings_strLimbNodeName;
extern BSFixedString BSDismembermentLimbExtraData_sTag;

class BGSDismembermentManager {
public:
    void ProcessDismemberedLimb(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& arLimbreplacement, NiPointer<NiNode>& aspPrevLimbReplacement);

private:
    void HandleLimbReplacement(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& arLimbreplacement, NiPointer<NiNode>& aspPrevLimbReplacement);
};

void BGSDismembermentManager::HandleLimbReplacement(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& arLimbreplacement, NiPointer<NiNode>& aspPrevLimbReplacement)
{
    NiPointer<Actor> spactorhandle;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arInput.hActor, spactorhandle);
    Actor* pActor = spactorhandle->cFormType == 0x41 ? spactorhandle.m_pObject : 0;
    NiAVObject* p3D = pActor->Get3D(false);
    if (arLimbreplacement) {
        NiAVObject* pObject = BSUtilities::GetObjectByName(p3D, FixedStrings_strLimbNodeName, true, true);
        if ((arInput.bExplode && arInput.eLimb == ::BGSBodyPartDefs::LIMB_TORSO) || arLimbreplacement) {
            BGSBodyPartData* pBodyPartData = pActor->GetBodyPartData();
            pActor->ProcessNonLethalDismemberment(pBodyPartData ? pBodyPartData->GetBodyPart(arInput.eLimb) : 0);
            ProcessDismemberedLimb(arInput, arLimbreplacement, aspPrevLimbReplacement);
            if (arLimbreplacement) {
                BSDismembermentLimbExtraData* pExtraData = new BSDismembermentLimbExtraData(arInput.eLimb, (BSDismembermentLimbExtraData::GEOMETRY_TYPE)0);
                arLimbreplacement->RemoveExtraData(BSDismembermentLimbExtraData_sTag);
                arLimbreplacement->AddExtraData(reinterpret_cast<NiExtraData*>(pExtraData));
            }
            pActor->SetDismembered(arInput.eLimb, arInput.DismemberObject, arInput.eDismemberCause, arInput.eLimb, arInput.bExplode, arInput.spDismemberBone->m_kName, arInput.fCutOffset);
            pActor->SetDismembermentAppliedTo3D(arInput.eLimb);
            if (pObject) {
                NiNode* pNode = pObject->IsNode();
                if (pNode) {
                    TESObjectREFR::AddAddonNodes(pNode);
                    TESObjectREFR::AddMasterParticleAddonNodes(pNode, false);
                }
            }
            pActor->UpdateReference3DStencilRef();
        }
    }
}
}   // namespace ns_BGSDismembermentManager_HandleLimbReplacement

// @f4 0x1402b27c0  shared/tempeffects/BSDismember.cpp:783
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_FixRootBoneCollision {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const float real_3f800000;
extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;

static __forceinline __m128 Rotate(const NiMatrix3 &rotation, __m128 v) {
  __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
  __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
  __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
  return _mm_add_ps(_mm_add_ps(x, y), z);
}

// The last lane of the translation vector holds the uniform scale.
static __forceinline void InvertTransform(NiTransform &dest, const NiTransform &world) {
  struct TransposePairs {
    __m128 abLow, abHigh, cdLow, cdHigh, translation;
  } pairs;
  const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
  __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
  __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
  __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
  pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
  pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
  pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
  pairs.translation = _mm_load_ps(&world.m_Translate.x);
  pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
  NiMatrix3 &rotation = dest.m_Rotate;
  __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
  _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
  _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
  _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
  __m128 reciprocal =
      _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
  __m128 offset = Rotate(rotation, negative);
  offset = _mm_mul_ps(offset, reciprocal);
  // Exchange x and w to insert the inverse scale in the low lane.
  offset = _mm_shuffle_ps(offset, offset, 0x27);
  offset = _mm_move_ss(offset, reciprocal);
  _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

extern BSFixedString BSDismembermentLimbExtraData_sTag;

class NiNode;
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

class NiTimeController;
class NiRTTI;
class NiObjectNET : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  BSFixedString m_kName;
  NiPointer<NiTimeController> m_spControllers;
  NiExtraDataContainer *pExtra;
  NiExtraData *GetExtraData(const BSFixedString &kKey) const;
  bool AddExtraData(NiExtraData *pkExtra);
  bool RemoveExtraData(const BSFixedString &kKey);
};

class NiAVObject : public NiObjectNET {
public:
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  void Update(NiUpdateData &arData);
};

class NiNode : public NiAVObject {
public:
  // Unused inherited virtuals precede AttachChild at slot 58.
  virtual void IsSwitchNode();
  virtual void IsFadeNode();
  virtual void IsMultiBoundNode();
  virtual void IsGeometry();
  virtual void IsTriStrips();
  virtual void IsTriShape();
  virtual void IsDynamicTriShape();
  virtual void IsSegmentedTriShape();
  virtual void IsSubIndexTriShape();
  virtual void IsNiGeometry();
  virtual void IsNiTriBasedGeom();
  virtual void IsNiTriShape();
  virtual void IsParticlesGeom();
  virtual void IsParticleSystem();
  virtual void IsLinesGeom();
  virtual void IsLight();
  virtual void IsBhkNiCollisionObject();
  virtual void IsBhkBlendCollisionObject();
  virtual void IsBhkRigidBody();
  virtual void IsBhkLimitedHingeConstraint();
  virtual void IsbhkNPCollisionObject();
  virtual void CreateClone();
  virtual void LoadBinary();
  virtual void LinkObject();
  virtual void RegisterStreamables();
  virtual void SaveBinary();
  virtual void IsEqual();
  virtual void ProcessClone();
  virtual void PostLinkObject();
  virtual void StreamCanSkip();
  virtual void GetStreamableRTTI();
  virtual void GetBlockAllocationSize();
  virtual void GetGroup();
  virtual void SetGroup();
  virtual void IsNiControllerManager();
  virtual void UpdateControllers();
  virtual void PerformOp();
  virtual void AttachProperty();
  virtual void SetMaterialNeedsUpdate();
  virtual void SetDefaultMaterialNeedsUpdateFlag();
  virtual void SetAppCulled();
  virtual void GetObjectByName();
  virtual void SetSelectiveUpdateFlags();
  virtual void UpdateDownwardPass();
  virtual void UpdateSelectedDownwardPass();
  virtual void UpdateRigidDownwardPass();
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData();
  virtual void UpdateTransformAndBounds();
  virtual void UpdateTransforms();
  virtual void PreAttachUpdate();
  virtual void PostAttachUpdate();
  virtual void OnVisible();
  virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
  virtual void InsertChildAt(unsigned i, NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild, NiPointer<NiAVObject> &aspAVObject);
};

class bhkNPCollisionObject : public NiRefObject {
public:
  NiAVObject *m_pkSceneObject;
};
namespace bhkUtilFunctions {
bhkNPCollisionObject *FindFirstCollisionObject(NiAVObject *apObject);
}

namespace {
// src: PC_PDB_2019 0x1402b27c0
void FixRootBoneCollision(NiPointer<NiNode> &arspRootBone) {
  bhkNPCollisionObject *collision = bhkUtilFunctions::FindFirstCollisionObject(arspRootBone);
  NiPointer<NiNode> node(collision && collision->m_pkSceneObject
                            ? collision->m_pkSceneObject->IsNode()
                            : nullptr);
  if (node != arspRootBone && node && node->m_pkParent) {
    NiUpdateData updateData;
    arspRootBone->Update(updateData);
    node->m_pkParent->DetachChild(node);

    NiTransform newRootTransfLS;
    {
      NiTransform colObjTransfInv;
      colObjTransfInv.m_fScale = real_3f800000;
      InvertTransform(colObjTransfInv, node->m_kWorld);
      const NiTransform product = colObjTransfInv * arspRootBone->m_kWorld;
      newRootTransfLS = product;
    }
    arspRootBone->m_kLocal = newRootTransfLS;
    node->AttachChild(arspRootBone, true);

    if (arspRootBone) {
      NiExtraData *extra = arspRootBone->GetExtraData(BSDismembermentLimbExtraData_sTag);
      if (extra) {
        node->AddExtraData(extra);
        arspRootBone->RemoveExtraData(BSDismembermentLimbExtraData_sTag);
      }
    }
    arspRootBone = node;
  }
}
}
}   // namespace ns_FixRootBoneCollision
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x1402b2a70  shared/tempeffects/BSDismember.cpp:1009
#pragma push_macro("VSLOT")
namespace ns_ApplyCachedHavokPhysicsLoadData {

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abTestCollision);
};

extern BSFixedString FixedStrings_strLimbNodeName;

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dc7b90 / 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld();   // TESObjectCELL::GetbhkWorld
};

#define VSLOT(n) virtual void VirtualSlot##n();

class TESObjectREFR
{
public:
    VSLOT(000) VSLOT(001) VSLOT(002) VSLOT(003) VSLOT(004) VSLOT(005) VSLOT(006) VSLOT(007) VSLOT(008) VSLOT(009)
    VSLOT(010) VSLOT(011) VSLOT(012) VSLOT(013) VSLOT(014) VSLOT(015) VSLOT(016) VSLOT(017) VSLOT(018) VSLOT(019)
    VSLOT(020) VSLOT(021) VSLOT(022) VSLOT(023) VSLOT(024) VSLOT(025) VSLOT(026) VSLOT(027) VSLOT(028) VSLOT(029)
    VSLOT(030) VSLOT(031) VSLOT(032) VSLOT(033) VSLOT(034) VSLOT(035) VSLOT(036) VSLOT(037) VSLOT(038) VSLOT(039)
    VSLOT(040) VSLOT(041) VSLOT(042) VSLOT(043) VSLOT(044) VSLOT(045) VSLOT(046) VSLOT(047) VSLOT(048) VSLOT(049)
    VSLOT(050) VSLOT(051) VSLOT(052) VSLOT(053) VSLOT(054) VSLOT(055) VSLOT(056) VSLOT(057) VSLOT(058) VSLOT(059)
    VSLOT(060) VSLOT(061) VSLOT(062) VSLOT(063) VSLOT(064) VSLOT(065) VSLOT(066) VSLOT(067) VSLOT(068) VSLOT(069)
    VSLOT(070) VSLOT(071) VSLOT(072) VSLOT(073) VSLOT(074) VSLOT(075) VSLOT(076) VSLOT(077) VSLOT(078) VSLOT(079)
    VSLOT(080) VSLOT(081) VSLOT(082) VSLOT(083) VSLOT(084) VSLOT(085) VSLOT(086) VSLOT(087) VSLOT(088) VSLOT(089)
    VSLOT(090) VSLOT(091) VSLOT(092) VSLOT(093) VSLOT(094) VSLOT(095) VSLOT(096) VSLOT(097) VSLOT(098) VSLOT(099)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    uint8_t pad008[0xb8 - 0x8];
    TESObjectCELL* pParentCell;   // B8
};



template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char Buffer[sizeof(T) * N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
        iterator() {}
        iterator& operator=(const iterator& arRHS) { pPos = arRHS.pPos; pPage = arRHS.pPage; return *this; }
        bool operator!=(const iterator& arRHS) const { return pPos != arRHS.pPos; }

        char* pPos;
        Page* pPage;
    };

    char* GetEndPos() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= (char*)&pCurr->pNext && pCurr->pNext)
            pPos = (char*)pCurr->pNext;
        return pPos;
    }

    iterator begin()
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    iterator end() { return iterator(GetEndPos(), 0); }

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30
};

typedef BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16> LimbPhysicsArena;

// stand-in for the lambda passed to BSVisit::TraverseScenegraphNPCollision (captures by reference)
struct ApplyLimbLoadDataFunctor
{
    ApplyLimbLoadDataFunctor(LimbPhysicsArena::iterator& arIter, bool& arApplied, LimbPhysicsArena& arArena)
        : rIter(arIter), rApplied(arApplied), rArena(arArena) {}

    LimbPhysicsArena::iterator& rIter;
    bool& rApplied;
    LimbPhysicsArena& rArena;
};

namespace BSVisit
{
    void TraverseScenegraphNPCollision(NiAVObject* apObject, const ApplyLimbLoadDataFunctor& afFunctor);   // TraverseScenegraphNPCollision<lambda>
}

namespace
{
    // src: PC_PDB_2019 0x1402b2a70
    bool ApplyCachedHavokPhysicsLoadData(TESObjectREFR& arRefr, LimbPhysicsArena& arLimbPhysicsLoadData)
    {
        bool appliedData = false;
        if (arLimbPhysicsLoadData.Size)
        {
            NiAVObject* p3D = arRefr.Get3D();
            if (p3D)
            {
                NiAVObject* pObject = BSUtilities::GetObjectByName(p3D, FixedStrings_strLimbNodeName, true, true);
                if (pObject)
                {
                    bhkWorldLock lock(arRefr.pParentCell ? arRefr.pParentCell->GetbhkWorld() : 0, bhkWorldLock::kWrite);
                    LimbPhysicsArena::iterator limbPhysicsLoadDataIter = arLimbPhysicsLoadData.begin();
                    if (limbPhysicsLoadDataIter != arLimbPhysicsLoadData.end())
                        BSVisit::TraverseScenegraphNPCollision(pObject, ApplyLimbLoadDataFunctor(limbPhysicsLoadDataIter, appliedData, arLimbPhysicsLoadData));
                }
            }
        }
        return appliedData;
    }
}
}   // namespace ns_ApplyCachedHavokPhysicsLoadData
#pragma pop_macro("VSLOT")

// @f4 0x1402b4200  shared/tempeffects/BSDismember.cpp:1986
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_BSDismember_lambda_b9bbc979_operator_call {
#define NIPOINT3A_SPECIAL_MEMBERS

struct NiAVObject : NiRefObject {
  BSFixedString name;
};


namespace BSGraphics {
class VertexBuffer;
class IndexBuffer;
class StructuredBuffer;
class Renderer {
public:
  void SetComputeConstants(unsigned char *apData, unsigned int auiBytes);
  void CSSetStructuredBufferUAV(unsigned int auiSlot, StructuredBuffer *apBuffer);
  void CSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer *apBuffer);
  void MarkStructuredBufferForReadBack(StructuredBuffer *apBuffer);
  void ClearBufferUAVSRV(VertexBuffer *apBuffer);
  void ClearBufferUAVSRV(IndexBuffer *apBuffer);
  void ClearComputeShader();
};
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSGraphics_Renderer_CreateBufferSR_VertexBuffer(BSGraphics::Renderer *self, BSGraphics::VertexBuffer *apBuffer);
extern void BSGraphics_Renderer_CreateBufferSR_IndexBuffer(BSGraphics::Renderer *self, BSGraphics::IndexBuffer *apBuffer);
extern void BSGraphics_Renderer_CreateBufferUAV_IndexBuffer(BSGraphics::Renderer *self, BSGraphics::IndexBuffer *apBuffer);
extern void BSGraphics_Renderer_CreateBufferUAV_VertexBuffer(BSGraphics::Renderer *self, BSGraphics::VertexBuffer *apBuffer);
extern void BSGraphics_Renderer_Lock(BSGraphics::Renderer *self);
extern void BSGraphics_Renderer_CSSetBufferSR_IndexBuffer(BSGraphics::Renderer *self, unsigned int aSlot, BSGraphics::IndexBuffer *apBuffer);
extern void BSGraphics_Renderer_CSSetBufferSR_VertexBuffer(BSGraphics::Renderer *self, unsigned int aSlot, BSGraphics::VertexBuffer *apBuffer);
extern void BSGraphics_Renderer_CSSetBufferUAV_VertexBuffer(BSGraphics::Renderer *self, unsigned int aSlot, BSGraphics::VertexBuffer *apBuffer);
extern void BSGraphics_Renderer_CSSetBufferUAV_IndexBuffer(BSGraphics::Renderer *self, unsigned int aSlot, BSGraphics::IndexBuffer *apBuffer);
extern void BSGraphics_Renderer_Unlock(BSGraphics::Renderer *self);

class BSComputeShader {
public:
  virtual void Slot0();
  virtual void DeleteThis();
  virtual void Run(unsigned int, unsigned int, unsigned int, unsigned int);
};
extern BSComputeShader *BSDismemberCompute_pDismemberCS;

struct RendererData {
  char state[8];
  BSGraphics::VertexBuffer *vertexBuffer;
  BSGraphics::IndexBuffer *indexBuffer;
};

class BSSubIndexTriShape {
public:
  struct Operations {
    void (*baseOperations[59])();
    BSGeometrySegmentData *(*getSegmentData)(BSSubIndexTriShape *);
    void (*segmentOperation)();
    BSGraphics::IndexBuffer *(*getCustomIndexBuffer)(BSSubIndexTriShape *);
  };
  const Operations *vtable;
  char sceneObjectBoundsAndProperties[0x140 - sizeof(Operations *)];
  void *pSkin;
  RendererData *rendererData;
  BSGeometrySegmentData *GetSegmentData() { return vtable->getSegmentData(this); }
  BSGraphics::IndexBuffer *GetCustomIndexBuffer() { return vtable->getCustomIndexBuffer(this); }
};


struct Chunk {
  unsigned int entries[32];
  Chunk *next;
};
struct ChunkQueue {
  BSTObjectArenaScrapAllocBase allocator;
  Chunk *head, **tailLink, *tail, *freeList;
  unsigned int *write, *read;
  unsigned int count;
  ChunkQueue() : head(0), tailLink(&head), tail(0), freeList(0), write(0), read(0), count(0) {}
  ~ChunkQueue();
};
struct IndexList : ChunkQueue {};
// The fourth argument receives the matching indices in the chunk queue.
extern void BSGeometrySegmentData_GetSubSegmentIndicesForBoneName(const BSGeometrySegmentData *, unsigned int, const BSFixedString &, IndexList *,
                          bool);

struct ArenaIterator {
  unsigned int *p;
  Chunk *chunk;
  unsigned int *end;
  __forceinline ArenaIterator(IndexList &list) : p(list.read), chunk(list.head), end(chunk->entries + 32) {}
  __forceinline unsigned int operator*() const { return *p; }
  __forceinline void operator++() {
    if (++p >= end) {
      chunk = chunk->next;
      if (chunk) {
        p = chunk->entries;
        end = chunk->entries + 32;
      }
    }
  }
};
static __forceinline bool Contains(IndexList &list, unsigned int value) {
  if (list.count == 0)
    return false;
  ArenaIterator it(list);
  bool found = false;
  unsigned int keepGoing = 1;
  for (unsigned int remaining = list.count; remaining; ++it) {
    --remaining;
    if (keepGoing != 1)
      break;
    if (*it == value) {
      found = true;
      keepGoing = 0;
    } else {
      keepGoing = 1;
    }
  }
  return found;
}
class BGSDismembermentManager;
namespace BSDismember {
struct ComputeSegmentData {
  unsigned int range, whole, below, above;
  __forceinline void Set(unsigned int start, unsigned int primitives, unsigned int aWhole,
                         unsigned int aBelow, unsigned int aAbove) {
    range = (start << 16) | (unsigned short)primitives;
    whole = aWhole;
    below = aBelow;
    above = aAbove;
  }
};
struct DismemberCSData {
  NiPoint3A RefPoseBinormal;
  NiPoint3A RefPoseTangent;
  NiTransform RefPose;
  char outputState[0x70];
  unsigned int OriginalStride;
  unsigned int NewStride;
  unsigned __int64 OriginalVertexDesc;
  unsigned __int64 NewVertexDesc;
  unsigned int CreatedVertexBufferSize;
  BSGraphics::VertexBuffer *pNewVertexBuffer;
  unsigned int NewVertexBufferSize;
  BSGraphics::StructuredBuffer *pOutputStructuredBuffer;
  BSGraphics::IndexBuffer *pNewBodyIndexBuffer;
  unsigned int NewBodyIndexBufferSize;
  BSGraphics::IndexBuffer *pNewLimbIndexBuffer;
  unsigned int NewLimbIndexBufferSize;
  unsigned int NewSubsegmentBufferSize;
  BSGraphics::IndexBuffer *pNewStumpIndexBuffer;
  BSGraphics::IndexBuffer *pNewLimbStumpIndexBuffer;
  BSGraphics::IndexBuffer *pNewBodyMeatCuffIndexBuffer;
  BSGraphics::IndexBuffer *pNewLimbMeatCuffIndexBuffer;
  NiTransform SharedXForm;
  NiTransform OriginOffset;
  __m128 CutPos;
  __m128 CutNormal;
  BSSubIndexTriShape *pOriginalTri;
  unsigned int SegmentId;
  // The two cut vectors arrive as aligned copies.
  DismemberCSData(BSSubIndexTriShape *apTri, const __m128 &arCutPos, const __m128 &arCutNormal,
                  const NiTransform &arSharedXForm, const NiTransform &arReferencePose,
                  unsigned int aSegmentId);
};
} // namespace BSDismember

struct DataArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline void Add(BSDismember::DismemberCSData *const &value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, capacity, sizeof(BSDismember::DismemberCSData *));
    if (index != 0xffffffff) {
      BSDismember::DismemberCSData **slot = static_cast<BSDismember::DismemberCSData **>(data) + index;
      if (slot)
        *slot = value;
    }
  }
};
struct DismemberInfo {
  NiTransform referencePose;
  char poseState[0x10];
  NiAVObject *bone;
  char boneState[0x3c];
  unsigned int segmentId;
  char idState[8];
  DataArray dataA;
};

// The callback receives the captured state first and the shape by reference.
struct Closure {
  NiPoint3A &cutPos;
  NiPoint3A &cutNormal;
  NiTransform &sharedXForm;
  DismemberInfo &info;
  BGSDismembermentManager *manager;
};

template <class T> static inline void AddToBuffer(unsigned char *apBuffer, unsigned int &auiOffset, const T &aValue) {
  *reinterpret_cast<T *>(apBuffer + auiOffset) = aValue;
  auiOffset += sizeof(T);
}

static inline void AlignBuffer(unsigned int &auiOffset) { auiOffset = (auiOffset + 15) & ~15u; }

// The manager arrives first, followed by the source and output arguments.
// @f4-second-body 0x1402b00b0
void BGSDismembermentManager_FillConstantBuffer(BGSDismembermentManager *manager, const BSDismember::DismemberCSData &arDismemberData,
                   BSDismember::ComputeSegmentData *const apComputeSegmentData,
                   const unsigned int &numSegments,
                   const unsigned int &aConstantBufferSizeMax,
                   unsigned char *apConstantBuffer) {
  unsigned int uiOffset = 0;
  const unsigned int normalOffset = (unsigned int)((arDismemberData.OriginalVertexDesc >> 14) & 0x3c);
  const unsigned int tangentOffset = (unsigned int)((arDismemberData.OriginalVertexDesc >> 18) & 0x3c);
  const unsigned int texCoordOffset = (unsigned int)((arDismemberData.OriginalVertexDesc >> 6) & 0x3c);
  const unsigned int secondaryTexCoordOffset = (unsigned int)((arDismemberData.OriginalVertexDesc >> 10) & 0x3c);
  const unsigned int colorOffset = (unsigned int)((arDismemberData.OriginalVertexDesc >> 22) & 0x3c);
  const unsigned int skinOffset = (unsigned int)((arDismemberData.OriginalVertexDesc >> 26) & 0x3c);
  const unsigned int newAttributeOffset = (unsigned int)((arDismemberData.NewVertexDesc >> 34) & 0x3c);
  const unsigned int originalStride = arDismemberData.OriginalStride;

  // Each rotation column occupies three floats and one unused lane.
  NiPoint4 tmp;
  tmp.m_pt[0] = arDismemberData.RefPose.m_Rotate.m_pEntry[0].v.x;
  tmp.m_pt[1] = arDismemberData.RefPose.m_Rotate.m_pEntry[1].v.x;
  tmp.m_pt[2] = arDismemberData.RefPose.m_Rotate.m_pEntry[2].v.x;
  AddToBuffer(apConstantBuffer, uiOffset, _mm_load_ps(tmp.m_pt));
  tmp.m_pt[0] = arDismemberData.RefPose.m_Rotate.m_pEntry[0].v.y;
  tmp.m_pt[1] = arDismemberData.RefPose.m_Rotate.m_pEntry[1].v.y;
  tmp.m_pt[2] = arDismemberData.RefPose.m_Rotate.m_pEntry[2].v.y;
  AddToBuffer(apConstantBuffer, uiOffset, _mm_load_ps(tmp.m_pt));
  tmp.m_pt[0] = arDismemberData.RefPose.m_Rotate.m_pEntry[0].v.z;
  tmp.m_pt[1] = arDismemberData.RefPose.m_Rotate.m_pEntry[1].v.z;
  tmp.m_pt[2] = arDismemberData.RefPose.m_Rotate.m_pEntry[2].v.z;
  AddToBuffer(apConstantBuffer, uiOffset, _mm_load_ps(tmp.m_pt));
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.CutPos);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.CutNormal);
  AddToBuffer(apConstantBuffer, uiOffset, originalStride);
  AddToBuffer(apConstantBuffer, uiOffset, normalOffset);
  AddToBuffer(apConstantBuffer, uiOffset, tangentOffset);
  AddToBuffer(apConstantBuffer, uiOffset, texCoordOffset);
  AddToBuffer(apConstantBuffer, uiOffset, secondaryTexCoordOffset);
  AddToBuffer(apConstantBuffer, uiOffset, colorOffset);
  AddToBuffer(apConstantBuffer, uiOffset, skinOffset);
  AddToBuffer(apConstantBuffer, uiOffset, newAttributeOffset);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.NewStride);
  AlignBuffer(uiOffset);
  AddToBuffer(apConstantBuffer, uiOffset, 1u);
  AddToBuffer(apConstantBuffer, uiOffset, numSegments);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.NewBodyIndexBufferSize);
  AlignBuffer(uiOffset);
  for (unsigned int i = 0; i < 12; ++i) {
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].range);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].whole);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].below);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].above);
  }
}

// src: PC_PDB_2019 0x1402b4200
int BSDismember_lambda_b9bbc979_operator_call(Closure *self, BSSubIndexTriShape *const &arShape) {
  BSDismember::DismemberCSData *data;
  void *memory = MemoryManager::Instance().Allocate(sizeof(BSDismember::DismemberCSData), 0, false);
  if (memory) {
    const DismemberInfo &info = self->info;
    BSSubIndexTriShape *tri = arShape;
    data = ::new (memory) BSDismember::DismemberCSData(tri, self->cutPos, self->cutNormal, self->sharedXForm,
                                                       info.referencePose, info.segmentId);
  } else
    data = 0;
  BSGeometrySegmentData *segments = arShape->GetSegmentData();
  BSGraphics::IndexBuffer *indexBuffer = data->pOriginalTri->GetCustomIndexBuffer();
  RendererData *rendererData = data->pOriginalTri->rendererData;
  if (!indexBuffer)
    indexBuffer = rendererData->indexBuffer;
  BSGraphics_Renderer_CreateBufferSR_VertexBuffer(&BSGraphics_gRenderer, rendererData->vertexBuffer);
  BSGraphics_Renderer_CreateBufferSR_IndexBuffer(&BSGraphics_gRenderer, indexBuffer);
  BSGraphics_Renderer_CreateBufferUAV_IndexBuffer(&BSGraphics_gRenderer, data->pNewBodyIndexBuffer);
  BSGraphics_Renderer_CreateBufferUAV_VertexBuffer(&BSGraphics_gRenderer, data->pNewVertexBuffer);
  BSGraphics_Renderer_CreateBufferUAV_IndexBuffer(&BSGraphics_gRenderer, data->pNewStumpIndexBuffer);
  BSGraphics_Renderer_CreateBufferUAV_IndexBuffer(&BSGraphics_gRenderer, data->pNewLimbIndexBuffer);
  BSGraphics_Renderer_CreateBufferUAV_IndexBuffer(&BSGraphics_gRenderer, data->pNewLimbStumpIndexBuffer);
  BSGraphics_Renderer_CreateBufferUAV_IndexBuffer(&BSGraphics_gRenderer, data->pNewBodyMeatCuffIndexBuffer);
  BSGraphics_Renderer_CreateBufferUAV_IndexBuffer(&BSGraphics_gRenderer, data->pNewLimbMeatCuffIndexBuffer);

  typedef BSDismember::ComputeSegmentData Segment;
  enum { segmentLimit = 12, segmentBytes = segmentLimit * sizeof(Segment), constantBytes = 0x150 };

  // The final probe can write a thirteenth record. The output reuses its space after the loop.
  __declspec(align(16)) unsigned char scratch[segmentBytes + constantBytes];
  Segment *computeSegmentData = ::new (scratch) Segment[segmentLimit + 1];
  memset(computeSegmentData, 0, segmentBytes);
  const unsigned int subSegmentCount = segments->GetSubSegmentCount(self->info.segmentId);
  unsigned int numSegments;
  const unsigned int limitedCount =
      subSegmentCount < segmentLimit - 1 ? subSegmentCount : segmentLimit - 1;
  if (limitedCount != 0) {
    IndexList subSegsPerBipedPartA;
    BSGeometrySegmentData_GetSubSegmentIndicesForBoneName(segments, self->info.segmentId, self->info.bone->name, &subSegsPerBipedPartA, true);
    unsigned int minIndex = ~0u;
    unsigned int maxIndex = ~0u;
    {
      Chunk *chunk = subSegsPerBipedPartA.head;
      unsigned int *p = subSegsPerBipedPartA.read;
      uintptr_t end = reinterpret_cast<uintptr_t>(chunk) + sizeof(chunk->entries);
      unsigned int remaining = subSegsPerBipedPartA.count;
      while (remaining) {
        unsigned int value = *p;
        --remaining;
        if (minIndex == ~0u || value < minIndex)
          minIndex = value;
        if (maxIndex == ~0u || value > maxIndex)
          maxIndex = value;
        if (reinterpret_cast<uintptr_t>(++p) >= end) {
          chunk = chunk->next;
          if (chunk) {
            p = chunk->entries;
            end = reinterpret_cast<uintptr_t>(chunk) + sizeof(chunk->entries);
          }
        }
      }
    }
    for (unsigned int i = 0; segmentLimit >= i; ++i) {
      unsigned int start = segments->GetStartIndex(self->info.segmentId, i);
      unsigned int primitives = segments->GetNumPrimitives(self->info.segmentId, i);
      if (segments->GetSegmentEmpty(self->info.segmentId, i))
        continue;
      if (subSegsPerBipedPartA.count) {
        bool found = Contains(subSegsPerBipedPartA, i);
        if (found && segments->IsSubSegmentCuttable(self->info.segmentId, i)) {
          computeSegmentData[i].Set(start, primitives, 0, 0, 0);
          continue;
        }
        bool below = subSegsPerBipedPartA.count != 0 && i < minIndex;
        bool above = subSegsPerBipedPartA.count != 0 && i > maxIndex;
        if (below || above) {
          computeSegmentData[i].Set(start, primitives, 0, below, above);
        } else {
          computeSegmentData[i].Set(start, primitives, 1, 0, 0);
        }
      } else {
        computeSegmentData[i].Set(start, primitives, 1, 0, 0);
      }
    }
    numSegments = limitedCount;
  } else {
    unsigned int start = segments->GetStartIndex(self->info.segmentId, 0xff);
    unsigned int primitives = segments->GetNumPrimitives(self->info.segmentId, 0xff);
    computeSegmentData[0].Set(start, primitives, 1, 0, 0);
    numSegments = 1;
  }
  unsigned char *constantBuffer = scratch + segmentBytes;
  {
    const unsigned int constantBufferSizeC = constantBytes;
    BGSDismembermentManager_FillConstantBuffer(self->manager, *data, computeSegmentData, numSegments, constantBufferSizeC,
                  constantBuffer);
  }
  BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
  BSGraphics_gRenderer.SetComputeConstants(constantBuffer, constantBytes);
  BSGraphics_Renderer_CSSetBufferSR_IndexBuffer(&BSGraphics_gRenderer, 0, indexBuffer);
  BSGraphics_Renderer_CSSetBufferSR_VertexBuffer(&BSGraphics_gRenderer, 1, rendererData->vertexBuffer);
  BSGraphics_gRenderer.CSSetStructuredBufferUAV(0, data->pOutputStructuredBuffer);
  BSGraphics_Renderer_CSSetBufferUAV_VertexBuffer(&BSGraphics_gRenderer, 1, data->pNewVertexBuffer);
  BSGraphics_Renderer_CSSetBufferUAV_IndexBuffer(&BSGraphics_gRenderer, 2, data->pNewBodyIndexBuffer);
  BSGraphics_Renderer_CSSetBufferUAV_IndexBuffer(&BSGraphics_gRenderer, 3, data->pNewStumpIndexBuffer);
  BSGraphics_Renderer_CSSetBufferUAV_IndexBuffer(&BSGraphics_gRenderer, 4, data->pNewLimbIndexBuffer);
  BSGraphics_Renderer_CSSetBufferUAV_IndexBuffer(&BSGraphics_gRenderer, 5, data->pNewLimbStumpIndexBuffer);
  BSGraphics_Renderer_CSSetBufferUAV_IndexBuffer(&BSGraphics_gRenderer, 6, data->pNewBodyMeatCuffIndexBuffer);
  BSGraphics_Renderer_CSSetBufferUAV_IndexBuffer(&BSGraphics_gRenderer, 7, data->pNewLimbMeatCuffIndexBuffer);
  BSDismemberCompute_pDismemberCS->Run(0, 1, 1, 1);
  BSGraphics_gRenderer.MarkStructuredBufferForReadBack(data->pOutputStructuredBuffer);
  BSGraphics_gRenderer.CSSetStructuredBufferSR(0, 0);
  BSGraphics_gRenderer.CSSetStructuredBufferSR(1, 0);
  BSGraphics_gRenderer.CSSetStructuredBufferUAV(0, 0);
  BSGraphics_gRenderer.CSSetStructuredBufferUAV(1, 0);
  BSGraphics_gRenderer.CSSetStructuredBufferUAV(2, 0);
  BSGraphics_gRenderer.CSSetStructuredBufferUAV(3, 0);
  BSGraphics_gRenderer.CSSetStructuredBufferUAV(4, 0);
  BSGraphics_gRenderer.CSSetStructuredBufferUAV(5, 0);
  BSGraphics_gRenderer.CSSetStructuredBufferUAV(6, 0);
  BSGraphics_gRenderer.CSSetStructuredBufferUAV(7, 0);
  BSGraphics_gRenderer.ClearBufferUAVSRV(rendererData->vertexBuffer);
  BSGraphics_gRenderer.ClearBufferUAVSRV(indexBuffer);
  BSGraphics_gRenderer.ClearComputeShader();
  BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);

  self->info.dataA.Add(data);
  return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_b9bbc979_operator_call
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x1402b7290  shared/tempeffects/BSDismember.cpp:2771
namespace ns_BSDismember_lambda_a925fb6c_operator_call {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class Unknown_Element;
class Unknown_Decal;

class Unknown_Manager {
public:
    uint8_t auiData00[0xF8];
    BSTArray<Unknown_Element*, BSTArrayHeapAllocator> kArray;  // +0xF8
    BSSpinLock kLock;  // +0x110
};

extern Unknown_Manager* BSTSingletonSDMBase_pinstanceS_ProcessLists;

struct LocalUnknown_Lambda {
    BSContainer::ForEachResult BSDismember_lambda_5a24c1c7_operator_call(Unknown_Element*& arElement) const;

    Unknown_Decal* pDecal;
    uint64_t uiCapture08;
    uint64_t uiCapture10;
};

struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(Unknown_Decal& arDecal) const;

    uint64_t uiCapture00;
    uint64_t uiCapture08;
};

// src: PC_PDB_2019 0x1402b7290
BSContainer::ForEachResult Unknown_Lambda::operator()(Unknown_Decal& arDecal) const
{
    LocalUnknown_Lambda kFunctor = { &arDecal, uiCapture00, uiCapture08 };
    Unknown_Manager* pManager = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    BSAutoLock<BSSpinLock> kAutoLock(pManager->kLock);
    for (Unknown_Element*& rElement : pManager->kArray) {
        if (kFunctor.BSDismember_lambda_5a24c1c7_operator_call(rElement) != BSContainer::kContinue)
            break;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSDismember_lambda_a925fb6c_operator_call

// @f4 0x1402b92d0  gamebryo/corelibs/nimain/NiExtraData.h:166
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_d2df51ce {
// src: PC_PDB_2019 0x1402b92d0


template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};



class NiExtraDataContainer;

class MemoryManager {
    friend class NiExtraDataContainer;
public:
    void* Allocate(unsigned long long size, unsigned int align, bool zero);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};



template <class T, class Alloc>
class BSTArray {
public:
    template <class U>
    unsigned int Add(U item);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

inline void* operator new(unsigned long long, void* ptr) { return ptr; }
inline void operator delete(void*, void*) {}

class NiExtraDataContainer {
public:
    NiExtraData** data;
    char unk08[0x10];
    BSReadWriteLock lock;

    NiExtraData* GetOrCreate(const BSFixedString& name);
protected:
    int FindIndex(const BSFixedString& name) const;
private:
    void CheckLargeSize() const;
};

NiExtraData* NiExtraDataContainer::GetOrCreate(const BSFixedString& arKey) {
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> guard(lock);
    int idx = FindIndex(arKey);
    if (idx >= 0) {
        return data[static_cast<unsigned int>(idx)];
    }

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Instance_cbuffer.Allocate(0x198, 0, false);
    BSDismembermentExtraData* created = mem ? new (mem) BSDismembermentExtraData() : 0;
    if (created) {
        reinterpret_cast<BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>*>(this)->Add(
            created);
        CheckLargeSize();
    }
    return created;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_d2df51ce

// @f4 0x1402b9420  gamebryo/corelibs/nimain/NiExtraData.h:166
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_fef31736 {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);


void BSReadWriteLock_LockForWrite(BSReadWriteLock* a_lock);

// Holds a lock for writing while it lives.
struct WriteLockGuard
{
	BSReadWriteLock* lock;

	WriteLockGuard(BSReadWriteLock* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
	~WriteLockGuard()
	{
		if (lock)
			lock->UnlockWrite();
	}
};

// A 0x38-byte entry of the registry.
struct RegistryEntry
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
};

RegistryEntry* BSDismember_BSShaderDismembermentExtraData_ctor_bool(void* a_memory, void* a_arg);

// A sorted BSTArray of entries guarded by a read-write lock.
struct NiExtraDataContainer
{
	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
	uint32_t unk14;
	BSReadWriteLock lock;             // 18

	RegistryEntry* NiExtraDataContainer_GetOrCreate_lambda_fef31736(void* a_key);
};

int NiExtraDataContainer_FindIndex(NiExtraDataContainer* a_registry, void* a_key);
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(NiExtraDataContainer* a_registry, RegistryEntry* a_entry);
void NiExtraDataContainer_CheckLargeSize(NiExtraDataContainer* a_registry);

// Under the write lock: returns the entry found for the key or, when there is none, a new one from the game's memory
// manager, added to the array, which is then put back in order.
RegistryEntry* NiExtraDataContainer::NiExtraDataContainer_GetOrCreate_lambda_fef31736(void* arKey)
{
	WriteLockGuard guard(&lock);
	int index = NiExtraDataContainer_FindIndex(this, arKey);
	if (index >= 0)
		return static_cast<RegistryEntry**>(allocator.data)[static_cast<uint32_t>(index)];
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(RegistryEntry), 0, false);
	RegistryEntry* entry = memory ? BSDismember_BSShaderDismembermentExtraData_ctor_bool(memory, 0) : 0;
	if (entry)
	{
		BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(this, entry);
		NiExtraDataContainer_CheckLargeSize(this);
	}
	return entry;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_fef31736

// @f4 0x1402b98e0  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_PreviousValueInvokedDetect {
typedef NiPointer<bhkNPCollisionObject> CollisionPtr;
template <class Key> struct BSTScrapSet
{
    struct Entry
    {
        Key key;
        Entry() {}
        Entry(const Entry& other) : key(other.key) {}
    };
};
template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<CollisionPtr, CollisionPtr, BSTScrapSet<CollisionPtr>::Entry, BSTObjectArenaScrapAlloc,
                       128, false>
    CollisionScrapTree;

template <>
class BSTBTreePolicy<CollisionPtr, CollisionPtr, BSTScrapSet<CollisionPtr>::Entry, BSTObjectArenaScrapAlloc,
                     128, false>
{
    typedef CollisionPtr Key;
    typedef BSTScrapSet<Key>::Entry Entry;
    enum
    {
        Half = 3,
        Capacity = 2 * Half
    };
    struct Node
    {
        Entry keys[Capacity];
        Node* children[Capacity + 1];
        unsigned size;
    };
    static void ShiftRight(Node*, unsigned, unsigned);
    static void MoveToNode(Node*, unsigned, Node*, unsigned, unsigned);
    struct EntryAccum
    {
        Entry entry;
        Node* right;
        void AdoptNodeEntry(Node*, unsigned);
    };
    struct NoOpFunctor
    {
    };
    template <class Functor> struct PreviousValueInvokedDetect
    {
        Functor* visitor;
        unsigned countAdded;
    };
    Node* NewNode();
    template <class Visitor>
    bool InsertEntry(Node*, unsigned&, EntryAccum&, const Key&, const Key&, Visitor&, bool);
};

// src: PC_PDB_2019 0x1402b98e0
template <>
bool CollisionScrapTree::InsertEntry(Node* apNode, unsigned& aruiHeightModified, EntryAccum& arAccum,
                                     const Key& arKey, const Key& arValue,
                                     PreviousValueInvokedDetect<NoOpFunctor>& arPreviousValue,
                                     bool abRequireUnique)
{
    bool success;
    const unsigned size = apNode->size;
    unsigned lo = 0, hi = size;
    while (lo < hi)
    {
        const unsigned mid = (lo + hi) >> 1;
        if (arKey <= apNode->keys[mid].key)
            hi = mid;
        else
            lo = mid + 1;
    }
    if (hi < size && apNode->keys[hi].key == arKey)
    {
        success = false;
        arPreviousValue.countAdded = 0;
        if (!abRequireUnique)
            success = true;
    }
    else
    {
        Node* child = apNode->children[hi];
        EntryAccum accum;
        accum.right = 0;
        if (child)
        {
            success = InsertEntry(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue,
                                  abRequireUnique);
        }
        else
        {
            accum.entry.key = arKey;
            aruiHeightModified = 1;
        }
        if (aruiHeightModified)
        {
            if (size < Capacity)
            {
                ShiftRight(apNode, hi, size);
                new (apNode->keys + hi) Entry(accum.entry);
                apNode->children[hi + 1] = accum.right;
                apNode->size = size + 1;
                aruiHeightModified = 0;
            }
            else
            {
                Node* right = NewNode();
                if (hi < Half)
                {
                    arAccum.AdoptNodeEntry(apNode, Half - 1);
                    const unsigned moveCount = Half - 1 - hi;
                    if (moveCount)
                    {
                        Entry* firstKey = apNode->keys + hi;
                        size_t bytes = moveCount * sizeof(Entry);
                        memmove_s(firstKey + 1, bytes, firstKey, bytes);
                        bytes = moveCount * sizeof(Node*);
                        memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
                    }
                    new (apNode->keys + hi) Entry(accum.entry);
                    apNode->children[hi + 1] = accum.right;
                    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half, Half * sizeof(Entry));
                    memcpy_s(right->children + 1, Half * sizeof(Node*), apNode->children + Half + 1,
                             Half * sizeof(Node*));
                }
                else
                {
                    unsigned dest = 0;
                    const unsigned shift = hi - Half;
                    if (shift)
                    {
                        arAccum.AdoptNodeEntry(apNode, Half);
                        const unsigned prefix = shift - 1;
                        MoveToNode(right, 0, apNode, Half + 1, prefix);
                        new (right->keys + prefix) Entry(accum.entry);
                        right->children[prefix + 1] = accum.right;
                        dest = shift;
                    }
                    else
                    {
                        arAccum.entry.key = accum.entry.key;
                        arAccum.right = accum.right;
                    }
                    if (dest < Half)
                        MoveToNode(right, dest, apNode, Half + dest, Half - dest);
                }
                apNode->size = Half;
                right->size = Half;
                right->children[0] = arAccum.right;
                arAccum.right = right;
            }
            success = true;
        }
    }
    return success;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_PreviousValueInvokedDetect

// @f4 0x1402b9c50  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_BSFixedString_BSDismember_BoneMapEntry_PreviousValueInvokedDetect {
class BSFixedString {
public:
  const void *entry;
  BSFixedString(const char *);
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
  const char *QString() const;
  bool operator<=(const BSFixedString &rhs) const {
    const char *key = QString();
    return key <= rhs.QString();
  }
  bool operator==(const BSFixedString &rhs) const { return entry == rhs.entry; }
};
struct BSDismember {
  struct BoneMapEntry {
    BSFixedString key;
    BoneMapEntry() : key(0) {}
    BoneMapEntry(const BoneMapEntry &rhs) : key(rhs.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BSFixedString, unsigned, BSDismember::BoneMapEntry,
                       BSTObjectArenaScrapAlloc, 128, false>
    BoneMapTree;

template <>
class BSTBTreePolicy<BSFixedString, unsigned, BSDismember::BoneMapEntry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BSFixedString Key;
  typedef BSDismember::BoneMapEntry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
  };
  static void ShiftRight(Node *, unsigned, unsigned);
  static void MoveToNode(Node *, unsigned, Node *, unsigned, unsigned);
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &,
                   const unsigned &, Visitor &, bool);
};

// src: PC_PDB_2019 0x1402b9c50
template <>
bool BoneMapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum,
    const Key &arKey, const unsigned &arValue,
    PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  bool ok;
  {
    Node *child = apNode->children[hi];
    EntryAccum accum;
    accum.right = 0;
    if (child) {
      ok = InsertEntry(child, aruiHeightModified, accum, arKey, arValue,
                       arPreviousValue, abRequireUnique);
    } else {
      accum.entry.key = arKey;
      aruiHeightModified = 1;
    }
    if (aruiHeightModified) {
      if (size < Capacity) {
        ShiftRight(apNode, hi, size);
        new (apNode->keys + hi) Entry(accum.entry);
        apNode->children[hi + 1] = accum.right;
        apNode->size = size + 1;
        aruiHeightModified = 0;
      } else {
        Node *right = NewNode();
        if (hi < Half) {
          const unsigned moveCount = Half - 1 - hi;
          arAccum.AdoptNodeEntry(apNode, Half - 1);
          if (moveCount) {
            const size_t bytes = moveCount * sizeof(Entry);
            memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);

            memmove_s(apNode->children + 2 + hi, bytes,
                      apNode->children + 1 + hi, bytes);
          }
          new (apNode->keys + hi) Entry(accum.entry);
          apNode->children[hi + 1] = accum.right;
          memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
                   Half * sizeof(Entry));
          memcpy_s(right->children + 1, Half * sizeof(Node *),
                   apNode->children + Half + 1, Half * sizeof(Node *));
        } else {
          unsigned dest = 0;
          const unsigned shift = hi - Half;
          if (shift) {
            arAccum.AdoptNodeEntry(apNode, Half);
            const unsigned prefix = shift - 1;
            MoveToNode(right, 0, apNode, Half + 1, prefix);
            new (right->keys + prefix) Entry(accum.entry);
            right->children[prefix + 1] = accum.right;
            dest = shift;
          } else {
            arAccum.entry.key = accum.entry.key;
            arAccum.right = accum.right;
          }
          if (dest < Half)
            MoveToNode(right, dest, apNode, Half + dest, Half - dest);
        }
        apNode->size = Half;
        right->size = Half;
        right->children[0] = arAccum.right;
        arAccum.right = right;
      }
      ok = true;
    }
  }
  return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSFixedString_BSDismember_BoneMapEntry_PreviousValueInvokedDetect

// @f4 0x1402b9fc0  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_BSTScrapSet {
// src: PC_PDB_2019 0x1402b9fc0

// The engine's reference-counted base: vtable first, the count at +8, and
// DeleteThis on vtable slot 1 (the destructor holds slot 0).
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) {}
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    unsigned int DecRefCount() { return (unsigned int)_InterlockedDecrement((long*)&m_uiRefCount); }
private:
    unsigned int m_uiRefCount;
};

class bhkNPCollisionObject : public NiRefObject
{
};

// A pointer that keeps the object alive (the shape the PDB calls NiPointer).
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& arRHS) : m_pObject(arRHS.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(const NiPointer& arRHS)
    {
        m_pObject = arRHS.m_pObject;
        T* pObject = arRHS.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
        return *this;
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject && pObject->DecRefCount() == 0)
            pObject->DeleteThis();
    }
    T* m_pObject;
};

// The scrap arena allocator the policy is built on.
class ScrapHeap;

// src: RTTI (class key); the set the collision objects are kept in.
template <class T>
struct BSTScrapSet
{
    struct Entry
    {
        T m_Value;
    };
};

template <class T_Key, class T_Value, class T_Entry, class T_Allocator, unsigned int N, bool B>
class BSTBTreePolicy : public T_Allocator
{
public:
    struct Node
    {
        T_Entry Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    // The entry handed up to a parent after an insert, plus the node that was
    // split off to the right of it.
    struct EntryAccum
    {
        EntryAccum() : m_pNode(NULL) {}
        T_Entry m_Entry;
        Node* m_pNode;
    };

    struct NoOpFunctor
    {
    };

    // Wraps the caller's previous-value functor and counts the entries the
    // insert really added (cleared when a duplicate was found).
    template <class T_Functor>
    struct PreviousValueInvokedDetect
    {
        PreviousValueInvokedDetect(T_Functor& arFunctor) : pFunctor(&arFunctor), uiNewEntries(1) {}
        T_Functor* pFunctor;
        unsigned int uiNewEntries;
    };

private:
    template <class T_Functor>
    bool InsertEntry(Node*& arpNode, const T_Key& arKey, const T_Value& arValue, T_Functor& arFunctor, bool abRequireUnique);

    // The walk itself, which reports through aruiheightModified whether the tree
    // grew and hands any split-off entry up through arAccum.
    template <class T_Functor>
    bool InsertEntry(Node* apNode, unsigned int& aruiheightModified, EntryAccum& arAccum, const T_Key& arKey, const T_Value& arValue, T_Functor& arFunctor, bool abRequireUnique);

public:
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};


// The insert that grows the tree: a fresh root above the old one, holding one
// entry, the old root on its left and the node split off on its right.
template <class T_Key, class T_Value, class T_Entry, class T_Allocator, unsigned int N, bool B>
template <class T_Functor>
bool BSTBTreePolicy<T_Key, T_Value, T_Entry, T_Allocator, N, B>::InsertEntry(Node*& arpNode, const T_Key& arKey, const T_Value& arValue, T_Functor& arPreviousValue, bool abRequireUnique)
{
    EntryAccum accum;
    unsigned int uiheightModified = 0;
    PreviousValueInvokedDetect<T_Functor> pvhid(arPreviousValue);

    Node* pOldRoot = arpNode;
    bool bInserted = this->template InsertEntry<PreviousValueInvokedDetect<T_Functor> >(pOldRoot, uiheightModified, accum, arKey, arValue, pvhid, abRequireUnique);
    if (uiheightModified)
    {
        Node* pNewRoot = pAvailNodes;
        if (pNewRoot)
        {
            pAvailNodes = pNewRoot->pNodes[0];
        }
        else
        {
            pNewRoot = (Node*)Allocate(128);
            uiAllocatedSize += 6;
        }
        pNewRoot->uiUsedEntries = 1;
        pNewRoot->pNodes[0] = pOldRoot;
        pNewRoot->Entries[0] = accum.m_Entry;
        pNewRoot->pNodes[1] = accum.m_pNode;
        arpNode = pNewRoot;
    }
    uiActiveEntry += pvhid.uiNewEntries;
    return bInserted;
}

template bool BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry, BSTObjectArenaScrapAlloc, 128, false>::InsertEntry<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry, BSTObjectArenaScrapAlloc, 128, false>::NoOpFunctor>(Node*& arpNode, const NiPointer<bhkNPCollisionObject>& arKey, const NiPointer<bhkNPCollisionObject>& arValue, NoOpFunctor& arFunctor, bool abRequireUnique);
}   // namespace ns_BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_BSTScrapSet

// @f4 0x1402ba0d0  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_BSFixedString_uint_BSDismember_BoneMapEntry {

// Inserts a key into a B-tree; when the root splits, a new root holding the promoted entry is made.

class BSFixedString
{
public:
    BSFixedString(const char* str);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};


namespace BSDismember
{
    struct BoneMapEntry
    {
        BoneMapEntry() : name(0) {}

        BSFixedString name;
    };
}

template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
class BSTBTreePolicy : public Allocator
{
public:
    struct Node
    {
        Entry entries[6];
        Node* children[7];
        uint32_t count;
    };

    struct EntryAccum
    {
        EntryAccum() : right(0) {}

        Entry entry;
        Node* right;
    };

    struct NoOpFunctor
    {
    };

    template <class Functor>
    struct PreviousValueInvokedDetect
    {
        PreviousValueInvokedDetect(Functor& f) : functor(f), added(1) {}

        Functor& functor;
        uint32_t added;
    };

private:
    Node* NewNode()
    {
        Node* node = freeList;
        if (node)
        {
            freeList = node->children[0];
        }
        else
        {
            node = static_cast<Node*>(this->Allocate(NodeSize));
            capacity += 6;
        }
        node->children[0] = 0;
        node->count = 0;
        return node;
    }

    template <class Functor>
    bool InsertEntry(Node*& root, const Key& key, const Value& value, Functor& functor, bool replace);

    template <class Functor>
    bool InsertEntry(Node* node, unsigned int& promoted, EntryAccum& accum, const Key& key, const Value& value, Functor& functor, bool replace);

    uint32_t size;
    uint32_t capacity;
    Node* root;
    Node* freeList;
};

// src: PC_PDB_2019 0x1402ba0d0
template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
template <class Functor>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, NodeSize, Flags>::InsertEntry(Node*& arpNode, const Key& arKey, const Value& arValue, Functor& arPreviousValue, bool abRequireUnique)
{
    EntryAccum accum;
    unsigned int uiheightModified = 0;
    Node* oldRoot = arpNode;
    PreviousValueInvokedDetect<Functor> pvhid(arPreviousValue);
    bool result = InsertEntry(oldRoot, uiheightModified, accum, arKey, arValue, pvhid, abRequireUnique);
    if (uiheightModified)
    {
        Node* newRoot = NewNode();
        newRoot->count = 1;
        newRoot->children[0] = oldRoot;
        new (&newRoot->entries[0]) Entry(accum.entry);
        newRoot->children[1] = accum.right;
        arpNode = newRoot;
    }
    size += pvhid.added;
    return result;
}

typedef BSTBTreePolicy<BSFixedString, uint32_t, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> BoneMapTreePolicy;

template bool BoneMapTreePolicy::InsertEntry<BoneMapTreePolicy::NoOpFunctor>(BoneMapTreePolicy::Node*&, const BSFixedString&, const uint32_t&, BoneMapTreePolicy::NoOpFunctor&, bool);
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSFixedString_uint_BSDismember_BoneMapEntry

// @f4 0x1402bc5c0  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_NiPointer {

template <class T>
class NiPointer
{
public:
    T* m_pObject; // 00

    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    ~NiPointer()
    {
        Release();
    }
};

template <class T>
struct BSTScrapSet
{
    struct Entry
    {
        T m_key; // 00
    };
};

// Arena allocator state shared by the B-tree policies.
struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pArena; // 00
    ~BSTObjectArenaScrapAllocBase();
};


void BSTObjectArenaScrapAlloc_Deallocate(const BSTObjectArenaScrapAllocBase* allocator, void* pMemory);

template <class Key, class Value, class Entry, class Alloc, uint32_t PageSize, bool Unique>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry aEntries[6];      // 00
        Node* aChildren[7];     // 30
        uint32_t uiActiveEntry; // 68
        uint32_t unk6C;         // 6C
        uint64_t unk70;         // 70
        uint64_t unk78;         // 78
    };

    struct NoOpFunctor
    {
    };

    ~BSTBTreePolicy(); // src: PC_PDB_2019 0x1402bc5c0

    BSTObjectArenaScrapAllocBase m_allocator; // 00
    uint32_t uiActiveEntry;                   // 08
    uint32_t uiAllocatedSize;                 // 0C
    Node* volatile pRoot;                     // 10
    Node* volatile pAvailNodes;               // 18

private:
    template <class Functor>
    void ClearNode(Node** ppNode, Functor& functor, bool bDeallocate);
};

template <class Key, class Value, class Entry, class Alloc, uint32_t PageSize, bool Unique>
BSTBTreePolicy<Key, Value, Entry, Alloc, PageSize, Unique>::~BSTBTreePolicy()
{
    Node* pNode = pRoot;
    if (pNode)
    {
        if (pNode->uiActiveEntry)
        {
            NoOpFunctor functor;
            Entry* pEntry = pNode->aEntries;
            Node** ppChild = pNode->aChildren;
            uint32_t uiCount = pNode->uiActiveEntry;
            do
            {
                ClearNode(ppChild, functor, true);
                pEntry->m_key.Release();
                ++pEntry;
                ++ppChild;
            } while (--uiCount);
            ClearNode(ppChild, functor, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(&m_allocator, pNode);
        uiAllocatedSize -= 6;
    }
    pRoot = nullptr;
    Node* pAvail = pAvailNodes;
    while (pAvail)
    {
        Node* pCurrent = pAvail;
        pAvail = pAvail->aChildren[0];
        BSTObjectArenaScrapAlloc_Deallocate(&m_allocator, pCurrent);
    }
    uiActiveEntry = 0;
}

template class BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry, BSTObjectArenaScrapAlloc, 128, 0>;
}   // namespace ns_BSTBTreePolicy_dtor_NiPointer

// @f4 0x1402bce10  shared/tempeffects/BSDismember.cpp:167
namespace ns_FinalizeDismembermentData_dtor {



template <class T1, class T2>
struct BSTTuple
{
	T1 first;    // 00
	T2 second;   // 08
};



// A queue of objects kept in pages of N; objects are read from the head page and written to the tail page.
template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
	struct Page
	{
		T Items[N];
		Page* pNext;
	};

	~BSTObjectArena();

	__forceinline void PopPage(Page* pPage, Page* pNext)
	{
		if (pPage == pTail)
		{
			pWrite = 0;
			pRead = 0;
			ppTailLink = &pHead;
			pTail = 0;
		}
		else
			pRead = pNext->Items;
		Allocator::Deallocate(pPage);
		pHead = pNext;
	}
	__forceinline void Clear()
	{
		while (uiSize)
		{
			pRead->~T();
			++pRead;
			Page* pPage = pHead;
			T* pEnd = pPage->Items + N;
			if (pRead >= pEnd)
				PopPage(pPage, *reinterpret_cast<Page**>(pEnd));
			--uiSize;
		}
		while (pHead)
			PopPage(pHead, pHead->pNext);
		ppTailLink = &pHead;
		pTail = 0;
		pWrite = 0;
		pRead = 0;
		while (pFree)
		{
			Page* pNext = pFree->pNext;
			Allocator::Deallocate(pFree);
			pFree = pNext;
		}
	}

	Page* pHead;          // 00
	Page** ppTailLink;    // 08
	Page* pTail;          // 10
	Page* pFree;          // 18
	T* pWrite;            // 20
	T* pRead;             // 28
	unsigned int uiSize;  // 30
};

class FinalizeDismembermentData
{
public:
	~FinalizeDismembermentData();

	BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16> DetachObjects;   // 00
	BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16> UncullObjects;                     // 38
	BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16> CachedHavokPhysicsSaveLoadData;        // 70
};

// src: PC_PDB_2019 0x1402bce10
// Empties the three queues, releasing the objects still in them, before the queues themselves are destroyed.
FinalizeDismembermentData::~FinalizeDismembermentData()
{
	DetachObjects.Clear();
	UncullObjects.Clear();
	CachedHavokPhysicsSaveLoadData.Clear();
}
}   // namespace ns_FinalizeDismembermentData_dtor

// @f4 0x1402be0a0  shared/tempeffects/BSDismember.h:506
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSDismembermentExtraData_AnySeveredLimbObjectsForBodyPart {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BGSBodyPartDefs {
    // src: PC_PDB_2019 (name); values not needed here
    enum LIMB_ENUM { LIMB_NONE = -1 };
}

extern BSFixedString BSDismembermentLimbExtraData_sTag;   // the limb extra data's name



// src: RTTI (name); layout reasoned from its constructor's GEOMETRY_TYPE argument
class BSDismembermentLimbExtraData : public NiExtraData {
public:
    enum GEOMETRY_TYPE { kSevered = 6 };   // reasoned: the one type that does not count

    unsigned int uiPad18;
    GEOMETRY_TYPE eGeometryType;           // 0x1c
};


typedef BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> LimbObjectArray;


template <class T, class A>
BSTArrayIterator<T> ArrayBegin(BSTArray<T, A>& arArray)
{
    T* pEntry = 0;
    if (arArray.size)
        pEntry = static_cast<T*>(arArray.QBuffer());
    return BSTArrayIterator<T>(pEntry);
}

template <class T, class A>
BSTArrayIterator<T> ArrayEnd(BSTArray<T, A>& arArray)
{
    T* pEntry = 0;
    if (arArray.size)
        pEntry = static_cast<T*>(arArray.QBuffer()) + arArray.size;
    return BSTArrayIterator<T>(pEntry);
}

// src: PC_PDB_2019 (class key, layout); only what this function needs
class BSDismembermentExtraData : public NiExtraData {
public:
    bool AnySeveredLimbObjectsForBodyPart(BGSBodyPartDefs::LIMB_ENUM aeBodyPart);

    LimbObjectArray LimbObjectsA[16];      // 0x18
};

// Whether any object kept for the body part is a severed limb piece.  src: PC_PDB_2019 0x1402be0a0
bool BSDismembermentExtraData::AnySeveredLimbObjectsForBodyPart(BGSBodyPartDefs::LIMB_ENUM aeBodyPart)
{
    bool bAny = false;
    LimbObjectArray& rObjects = LimbObjectsA[aeBodyPart];
    BSTArrayIterator<NiPointer<NiAVObject> > kIter = ArrayBegin(rObjects);
    BSTArrayIterator<NiPointer<NiAVObject> >& rIter = kIter;   // Q14: the loop runs through a reference, which keeps the iterator in its stack slot as the original does
    for (BSTArrayIterator<NiPointer<NiAVObject> > kEnd = ArrayEnd(rObjects); rIter != kEnd; ++rIter) {
        NiPointer<NiAVObject> spObject = *rIter;
        if (spObject) {
            BSDismembermentLimbExtraData* pData = static_cast<BSDismembermentLimbExtraData*>(spObject->GetExtraData(BSDismembermentLimbExtraData_sTag));
            if (pData) {
                BSDismembermentLimbExtraData::GEOMETRY_TYPE eType = pData->eGeometryType;
                if ((eType & ~6) == 0 && eType != BSDismembermentLimbExtraData::kSevered)
                    bAny = true;
            }
        }
    }
    return bAny;
}
}   // namespace ns_BSDismembermentExtraData_AnySeveredLimbObjectsForBodyPart
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
