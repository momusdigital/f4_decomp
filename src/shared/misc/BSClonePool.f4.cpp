// Functions of shared/misc/BSClonePool in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <Windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "enums/BSContainer.h"

// @f4 0x1401ca070  shared/misc/BSClonePool.cpp:52
namespace ns_BSClonePools_Update {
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

struct AutoMemContext {
    uint32_t oldContext;
    explicit AutoMemContext(uint32_t ctx) : oldContext(etMemContextS) { etMemContextS = ctx; }
    ~AutoMemContext() { etMemContextS = oldContext; }
};

class BSClonePools {
public:
    class ClonePool;

    struct PoolEntry {
        uint64_t key;
        ClonePool* value;
        PoolEntry* next;
    };

    struct PoolMap {
        uint64_t pad00;
        uint32_t pad08;
        uint32_t size;
        uint32_t freeCount;
        uint32_t lastFree;
        PoolEntry* sentinel;
        uint64_t pad20;
        PoolEntry* entries;

        struct Iterator {
            PoolEntry* cur;
            PoolEntry* end;

            Iterator() : cur(0), end(0) {}
            Iterator(PoolEntry* c, PoolEntry* e) : cur(c), end(e) {}

            Iterator& operator++() {
                do {
                    ++cur;
                } while (cur < end && !cur->next);
                return *this;
            }

            bool operator!=(const Iterator& o) const { return cur != o.cur; }
        };

        Iterator Begin() const {
            Iterator it;
            if (entries) {
                it.cur = entries;
                it.end = entries + size;
                bool found = false;
                while (!found && it.cur < it.end) {
                    if (it.cur->next) {
                        found = true;
                    } else {
                        ++it.cur;
                    }
                }
            }
            return it;
        }

        Iterator End() const {
            if (entries) {
                return Iterator(entries + size, entries + size);
            }
            return Iterator(0, 0);
        }
    };

    struct UpdateFunctor {
        uint32_t BSClonePool_lambda_0c6397cb_operator_call(uint64_t key, ClonePool*& pool);
    };

    void Update();

private:
    uint64_t pad00;
    PoolMap pools;
    BSNonReentrantSpinLock lock;
};

// src: PC_PDB_2019 0x1401ca070
void BSClonePools::Update()
{
    AutoMemContext ctx(0x6a);
    BSAutoLock<BSNonReentrantSpinLock> guard(lock);
    UpdateFunctor fn;
    uint32_t res = 1;
    for (PoolMap::Iterator it = pools.Begin(), end = pools.End(); it != end && res == 1; ++it)
    {
        res = fn.BSClonePool_lambda_0c6397cb_operator_call(it.cur->key, it.cur->value);
    }
}
}   // namespace ns_BSClonePools_Update

// @f4 0x1401ca1b0  shared/misc/BSClonePool.cpp:72
namespace ns_BSClonePools_MakeClones {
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

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(etMemContextS) {
    etMemContextS = value;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
extern void BSCRC32_GenerateCRC_uint64(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue);
template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *);
};
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &p) : ptr(p.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~BSTSmartPointer() { Policy<T>::Release(ptr); }
  void assign(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      Policy<T>::Release(old);
    }
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &p) {
    if (ptr != p.ptr) {
      BSTSmartPointer copy(p);
      T *old = ptr;
      ptr = copy.ptr;
      copy.ptr = old;
    }
    return *this;
  }
  BSTSmartPointer &operator=(T *p) {
    assign(p);
    return *this;
  }
  T *operator->() const { return ptr; }
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V pool;
  BSTScatterTableEntry *next;
  BSTScatterTableEntry(const K &k, const V &value, BSTScatterTableEntry *n)
      : key(k), pool(value), next(n) {}
  void Init(const K &k, const V &value, BSTScatterTableEntry *n) {
    new (this) BSTScatterTableEntry(k, value, n);
  }
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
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
  static unsigned Hash(size_t key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    return hash;
  }
  Entry *GetNewEntry(Entry *);
  __forceinline bool find(size_t key, Entry *&found) const {
    unsigned hash = Hash(key);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool get(size_t key, V &pool) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      pool = entry->pool;
    return found;
  }

  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const size_t &key, const V &value,
             Previous &previous) {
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
        entry->pool = value;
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
  __forceinline void set(const size_t &key,
                         const typename Traits::Value &value) {
    unsigned hash = Kernel::Hash(key);
    typename Kernel::NoOpPreviousValueFunctor previous;
    while (!this->SetAt(this->entries, hash, key, value, previous))
      Rehash();
  }
};
class BSClonePools {
public:
  class ClonePool;
  typedef BSTSmartPointer<ClonePool, BSTSmartPointerIntrusiveRefCount> PoolPtr;
  typedef BSTScatterTableEntry<size_t, PoolPtr, BSTScatterTableDefaultKVStorage>
      Entry;
  typedef BSTScatterTableTraits<size_t, PoolPtr,
                                BSTScatterTableDefaultKVStorage,
                                BSTScatterTableDefaultHashPolicy<size_t>,
                                BSTScatterTableHeapAllocator<Entry>, 8>
      Traits;
  typedef BSTScatterTableBase<Traits> Table;
  char singleton[8];
  struct {
    char policy[8];
    Table table;
  } Pools;
  BSNonReentrantSpinLock Lock;
  void MakeClones(NiAVObject *apKey, unsigned auiCloneCount);
};
class BSClonePools::ClonePool {
public:
  long refCount;
  BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> AvailableClones,
      UsedClones;
  NiPointer<NiAVObject> spBaseObject;
  unsigned uiDesiredClones;
  ClonePool(NiAVObject *, unsigned);
  static void *operator new(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), n, 0,
                         false);
  }
};
// src: PC_PDB_2019 0x1401ca1b0
void BSClonePools::MakeClones(NiAVObject *apKey, unsigned auiCloneCount) {
  if (apKey && auiCloneCount) {
    MemoryContext context(106);
    QueueGuard guard(Lock);
    size_t poolKey = reinterpret_cast<size_t>(apKey);
    PoolPtr sppool;
    if (Pools.table.get(poolKey, sppool))
      sppool->uiDesiredClones += auiCloneCount;
    else {
      sppool = new ClonePool(apKey, auiCloneCount);
      Pools.table.set(poolKey, sppool);
    }
  }
}
}   // namespace ns_BSClonePools_MakeClones

// @f4 0x1401caaa0  shared/misc/BSClonePool.cpp:56
namespace ns_BSClonePool_lambda_0c6397cb_operator_call {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class NiCloningProcess;

// The base of every scene object.  src: PC_PDB_2019 NiObject (base NiRefObject: refcount at 0x08)
class NiObject {
public:
    virtual ~NiObject();

    NiObject* Clone(NiCloningProcess& arCloning);
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    uint32_t m_uiRefCount;
};

// Holds a reference to a NiObject.  src: PC_PDB_2019 NiPointer<NiObject>
class Unknown_ObjectPtr {
public:
    Unknown_ObjectPtr(NiObject* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiObject* m_pObject;
};

// A BSTArray<NiPointer<NiObject> >.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(NiObject* apObject)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_ObjectPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_ObjectPtr*>(data) + index) Unknown_ObjectPtr(apObject);
        }
    }
};

// The empty-chain markers of the two cloning tables.
extern const uint32_t BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern const uint32_t BSTScatterTableKernel_deadbeef_NiObject_bool_256;

// The default copy type and name suffix of a clone.  src: PC_PDB_2019 NiObjectNET
extern int32_t NiObjectNET_ms_eCopyType;
extern char NiObjectNET_ms_cAppendCharacter;

// The scatter table of a BSTHashMap.  src: PC_PDB_2019 BSTScatterTableBase
struct Unknown_Table {
    explicit Unknown_Table(const void* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pEntries(nullptr) {}

    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocator;
    void* pEntries;
};

// src: f4decomp_symbols.json (~BSTScatterTableBase<NiObject*,NiObject*> and ~BSTScatterTableBase<NiObject*,bool>)
void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(Unknown_Table* apTable) throw();
void BSTScatterTableBase_dtor_NiObject_bool_256(Unknown_Table* apTable) throw();

// src: PC_PDB_2019 BSTHashMap<NiObject*,NiObject*,NiCloningProcess::TableType>
struct Unknown_CloneMap {
    Unknown_CloneMap() : kTable(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256) {}
    ~Unknown_CloneMap() { BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(&kTable); }

    uint64_t unk00;
    Unknown_Table kTable;
};

// src: PC_PDB_2019 BSTHashMap<NiObject*,bool,NiCloningProcess::TableType>
struct Unknown_ProcessMap {
    Unknown_ProcessMap() : kTable(&BSTScatterTableKernel_deadbeef_NiObject_bool_256) {}
    ~Unknown_ProcessMap() { BSTScatterTableBase_dtor_NiObject_bool_256(&kTable); }

    uint64_t unk00;
    Unknown_Table kTable;
};

// The state of one cloning.  src: PC_PDB_2019 NiCloningProcess
class NiCloningProcess {
public:
    NiCloningProcess() : m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) { Scale.x = Scale.y = Scale.z = 1.0f; }

    Unknown_CloneMap m_kCloneMap;
    Unknown_ProcessMap m_kProcessMap;
    int32_t m_eCopyType;
    char m_cAppendChar;
    NiPoint3 Scale;
};

// A pool of clones of one object.
class Unknown_Pool {
public:
    uint64_t unk00;
    Unknown_Array kAvailable;
    Unknown_Array kInUse;
    NiObject* spSource;
    uint32_t uiPoolSize;
};

// Holds a reference to a pool.  src: PC_PDB_2019 BSTSmartPointer
struct Unknown_PoolPtr {
    Unknown_Pool* operator->() const { return pObject; }

    Unknown_Pool* pObject;
};

class Unknown_Key;

// The lambda that fills a clone pool up to its size.  src: PC_PDB_2019 0x1401caaa0 (a lambda's operator())
struct Unknown_Lambda {
    uint32_t BSClonePool_lambda_0c6397cb_operator_call(const Unknown_Key& akKey, const Unknown_PoolPtr& aspPool) const;
};

uint32_t Unknown_Lambda::BSClonePool_lambda_0c6397cb_operator_call(const Unknown_Key&, const Unknown_PoolPtr& aspPool) const
{
    uint32_t uiCount = aspPool->kInUse.size + aspPool->kAvailable.size;
    while (uiCount < aspPool->uiPoolSize) {
        NiCloningProcess process;
        Unknown_Pool* pPool = aspPool.pObject;
        pPool->kAvailable.Add(pPool->spSource->Clone(process));
        ++uiCount;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSClonePool_lambda_0c6397cb_operator_call

// @f4 0x1401cafe0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSClonePools {
extern void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(void* p);
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

__forceinline void BSFree(void* p) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
}

struct NiAVObject {
    virtual ~NiAVObject();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    NiAVObject* ptr;
    __forceinline ~NiPtr() {
        NiAVObject* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }
};

struct SubList {
    uint8_t unk00[0x18];
    __forceinline ~SubList() {
        BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(this);
    }
};

struct ClonePool {
    volatile long refCount;
    uint32_t unk04;
    SubList listA;
    SubList listB;
    NiPtr niObj;
};

struct SmartPtr {
    ClonePool* ptr;
    __forceinline ~SmartPtr() {
        ClonePool* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->~ClonePool();
            BSFree(p);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmartPtr value;
    ScatterEntry* next;
    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

typedef void (*Callback)(const uint64_t&, const SmartPtr&);

struct ScatterTableBase {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    void KillTable(Callback fn, bool freeMem);
};

// src: PC_PDB_2019 0x1401cafe0
void ScatterTableBase::KillTable(Callback aFunctor, bool abFreeMemory) {
    ScatterEntry* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                aFunctor(cur->key, cur->value);
                cur->~ScatterEntry();
            }
            ++cur;
        }
        if (abFreeMemory) {
            BSFree(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSClonePools

// @f4 0x1401cb9d0
namespace ns_BSCloneReserver_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count
extern void* BSTSingletonSDMBase_pinstanceS_BSClonePools;           // clone pool

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSClonePools_KillClones(void* pool, void* object, uint32_t count) throw();

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    volatile long refCount;   // 0x08
};

struct NiPointer
{
    NiRefObject* object;
};

// src: RTTI (BSCloneReserver, virtual slot 0: deleting destructor)
class BSCloneReserver : public NiRefObject
{
public:
    virtual ~BSCloneReserver()
    {
        if (object.object && count && BSTSingletonSDMBase_pinstanceS_BSClonePools)
            BSClonePools_KillClones(BSTSingletonSDMBase_pinstanceS_BSClonePools, object.object, count);
        NiRefObject* held = object.object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->DeleteThis();
    }

    void* BSCloneReserver_scalar_deleting_dtor(uint32_t flags);

    NiPointer object;   // 0x10
    uint32_t count;               // 0x18
};

// Destroys the reserver (returning its reserved clones to the pool) and frees it when bit 0 is set.
void* BSCloneReserver::BSCloneReserver_scalar_deleting_dtor(uint32_t flags)
{
    this->BSCloneReserver::~BSCloneReserver();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSCloneReserver_scalar_deleting_dtor
