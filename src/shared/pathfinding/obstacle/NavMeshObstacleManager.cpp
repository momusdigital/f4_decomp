// Functions of shared/pathfinding/obstacle/NavMeshObstacleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiTransform.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "BSReadWriteLock.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <string.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <float.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <cstdint>
#include "shared/AlwaysMatch.h"
#include "shared/AlwaysMatchFunctor.h"
#include "shared/EntryManager.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapEntry.h"
#include "shared/HashTable.h"
#include "shared/InstancePool.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/PoolState.h"
#include "shared/RefBase.h"
#include "shared/RefObject.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterEntry.h"
#include "NiPointer.h"
#include "shared/TESChildCell.h"
#include "BSTArray_inst.h"
#include "shared/NiRefObj.h"
#include "TESObjectREFR.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "NiAVObject.h"
#include "shared/BSTArrayIterator.h"
#include "shared/ItemList.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ScatterTableEntry.h"
#include "shared/Scratch.h"
#include "hknpCollisionTypes.h"
#include "shared/ScatterTable.h"
#include "NiExtraData.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3A.h"
#include "havok_base.h"
#include "shared/PointerEntry.h"
#include "types/hknpEventHandlerInput.h"
#include "types/hknpEvent.h"
#include "types/ScrapHeap.h"
#include "types/BSNavmeshObstacleCoverData.h"
#include "types/BSDynamicTriShape.h"
#include "types/NiCollisionObject.h"
#include "types/BSNavmeshReferenceObstacleArray.h"
#include "types/bhkNPCollisionObject.h"
#include "types/bhkPhysicsSystem.h"
#include "types/BSTaskJobber.h"
#include "types/BSNavmeshInfo.h"
#include "enums/BSContainer.h"
#include "enums/DEBUGTEXT_LOCATION.h"
#include "types/hknpEventType.h"

// @f4 0x140756860  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:323
namespace ns_NavMeshObstacleManager_ctor {
struct NavMeshObstacleManager;
extern NavMeshObstacleManager *BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern char BSTScatterTableKernel_deadbeef_BSNavmeshReferenceObstacleArray, BSTScatterTableKernel_deadbeef_bhkNPCollisionObject_BSNavmeshObstacleData, BSTScatterTableKernel_deadbeef_bhkNPCollisionObject_BSTSetKeyValuePolicy, BSTScatterTableKernel_deadbeef_ObstacleTaskData;
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct ObstacleArray {
  BSTArrayHeapAllocator heap;
  BSTArrayBase count;
  void init() {
    BSTArrayHeapAllocator_ctor(&heap);
    BSTArrayBase_ctor(&count);
  }
};
struct ObstacleMap {
  char allocator[12];
  unsigned capacity, freeCount, freeIndex;
  const char *sentinel;
  void *allocatorState, *entries;
  void init(const char *end) {
    capacity = 0;
    freeCount = 0;
    freeIndex = 0;
    sentinel = end;
    entries = 0;
  }
};
struct TaskName {
  const char *text;
};
extern void BSTaskJobber_ctor(BSTaskJobber *, bool, unsigned);
extern TaskName *BSFixedString_ctor_char(TaskName *, const char *);
extern void BSFixedString_dtor(TaskName *);
extern void BSTaskJobber_Initialize(BSTaskJobber *, const TaskName &, const TaskName &,
                          unsigned char, unsigned, bool);
struct BSSpinLock {
  union {
    struct {
      volatile unsigned pending, finished;
    } counts;
    volatile unsigned __int64 state;
  };
  void init() {
    counts.pending = 0;
    counts.finished = 0;
    state;
  }
};
struct NavMeshObstacleManager {
  char singleton;
  bool active;
  ObstacleMap obstacles;
  ObstacleArray pending[5];
  ObstacleMap tracked, inserted, removed;
  ObstacleArray deferred[3];
  ObstacleMap queued, processed;
  BSTaskJobber jobs;
  ObstacleMap workerMap;
  ObstacleArray completed[2];
  BSSpinLock updates;
  unsigned index;
  bool running;
  float interval;
};
NavMeshObstacleManager *NavMeshObstacleManager_ctor(NavMeshObstacleManager *manager) {
  BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager = manager;
  manager->active = false;
  manager->obstacles.init(&BSTScatterTableKernel_deadbeef_BSNavmeshReferenceObstacleArray);
  manager->pending[0].init();
  manager->pending[1].init();
  manager->pending[2].init();
  manager->pending[3].init();
  manager->pending[4].init();
  manager->tracked.init(&BSTScatterTableKernel_deadbeef_bhkNPCollisionObject_BSNavmeshObstacleData);
  manager->inserted.init(&BSTScatterTableKernel_deadbeef_bhkNPCollisionObject_BSTSetKeyValuePolicy);
  manager->removed.init(&BSTScatterTableKernel_deadbeef_bhkNPCollisionObject_BSTSetKeyValuePolicy);
  manager->deferred[0].init();
  manager->deferred[1].init();
  manager->deferred[2].init();
  manager->queued.init(&BSTScatterTableKernel_deadbeef_BSNavmeshReferenceObstacleArray);
  manager->processed.init(&BSTScatterTableKernel_deadbeef_BSNavmeshReferenceObstacleArray);
  BSTaskJobber_ctor(&manager->jobs, false, 128);
  manager->workerMap.init(&BSTScatterTableKernel_deadbeef_ObstacleTaskData);
  manager->completed[0].init();
  manager->completed[1].init();
  manager->updates.init();
  manager->index = 0;
  manager->running = false;
  manager->interval = 0.5f;
  TaskName first, second;
  const TaskName *end = BSFixedString_ctor_char(&second, "Obstacle1");
  const TaskName *start = BSFixedString_ctor_char(&first, "Obstacle0");
  BSTaskJobber_Initialize(&manager->jobs, *start, *end, 61, 4, true);
  BSFixedString_dtor(&first);
  BSFixedString_dtor(&second);
  return manager;
}
}   // namespace ns_NavMeshObstacleManager_ctor

// @f4 0x140756ae0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:341
namespace ns_NavMeshObstacleManager_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct NavMeshObstacleManager;

struct NavMeshObstacleManager
{
    ~NavMeshObstacleManager();
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    void* QueuedRefsToAddA_pBuffer; // +0x38
    uint8_t pad40[0x8];
    int QueuedRefsToAddA_iSize; // +0x48
    uint8_t pad4c[0x4];
    void* QueuedRefsToRemoveA_pBuffer; // +0x50
    uint8_t pad58[0x8];
    int QueuedRefsToRemoveA_iSize; // +0x60
    uint8_t pad64[0x4];
    unsigned char m68; // +0x68
    uint8_t pad69[0x17];
    void* ObstaclesToAddToUpdateA_pBuffer; // +0x80
    uint8_t pad88[0x8];
    int ObstaclesToAddToUpdateA_iSize; // +0x90
    uint8_t pad94[0x4];
    void* ObstaclesToRemoveFromUpdateA_pBuffer; // +0x98
    uint8_t pada0[0x8];
    int ObstaclesToRemoveFromUpdateA_iSize; // +0xa8
    uint8_t padac[0x4];
    unsigned char mb0; // +0xb0
    uint8_t padb1[0x7];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x2f];
    unsigned char me8; // +0xe8
    uint8_t pade9[0x2f];
    unsigned char m118; // +0x118
    uint8_t pad119[0x27];
    void* QueuedClosedDoorA_pBuffer; // +0x140
    uint8_t pad148[0x8];
    int QueuedClosedDoorA_iSize; // +0x150
    uint8_t pad154[0x4];
    void* QueuedOpenDoorA_pBuffer; // +0x158
    uint8_t pad160[0x8];
    int QueuedOpenDoorA_iSize; // +0x168
    uint8_t pad16c[0x4];
    void* QueuedRemovedDoorA_pBuffer; // +0x170
    uint8_t pad178[0x8];
    int QueuedRemovedDoorA_iSize; // +0x180
    uint8_t pad184[0xc];
    unsigned char m190; // +0x190
    uint8_t pad191[0x2f];
    unsigned char m1c0; // +0x1c0
    uint8_t pad1c1[0x27];
    unsigned char m1e8; // +0x1e8
    uint8_t pad1e9[0x5f];
    unsigned char m248; // +0x248
    uint8_t pad249[0x27];
    void* BackgroundTasks_pBuffer; // +0x270
    uint8_t pad278[0x8];
    int BackgroundTasks_iSize; // +0x280
    uint8_t pad284[0x4];
    void* ProcessedTasks_pBuffer; // +0x288
    uint8_t pad290[0x8];
    int ProcessedTasks_iSize; // +0x298
};

extern __declspec(thread) int etMemContextS;
extern void* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
void* NavMeshObstacleManager_ClearAllObstacles(void*);
void NavMeshObstacleManager_RemoveColObjHelper();
void* BSContainer_ForEachKey(void*, void (*)());
void* BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(void*);
void* BSTScatterTableBase_dtor_ObstacleTaskData(void*);
void* BSTScatterTableBase_dtor_BSNavmeshReferenceObstacleArray(void*);
void* BSTScatterTableBase_dtor_bhkNPCollisionObject_BSTSetKeyValuePolicy(void*);
void* BSTScatterTableBase_dtor_bhkNPCollisionObject_BSNavmeshObstacleData(void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSTaskJobber_dtor(void*);
void* BSTaskJobber_Shutdown(void*);

// src: PC_PDB_2019 0x140756ae0
NavMeshObstacleManager::~NavMeshObstacleManager()
{
    int value = etMemContextS;
    etMemContextS = 0x4b;
    BSContainer_ForEachKey(&this->mb0, NavMeshObstacleManager_RemoveColObjHelper);
    NavMeshObstacleManager_ClearAllObstacles(this);
    BSTaskJobber_Shutdown(&this->m1e8);
    etMemContextS = value;
    if (this->ProcessedTasks_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->ProcessedTasks_pBuffer);
        this->ProcessedTasks_iSize = 0;
    }
    BSTArrayBase_dtor(&this->ProcessedTasks_iSize);
    BSTArrayHeapAllocator_dtor(&this->ProcessedTasks_pBuffer);
    if (this->BackgroundTasks_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->BackgroundTasks_pBuffer);
        this->BackgroundTasks_iSize = 0;
    }
    BSTArrayBase_dtor(&this->BackgroundTasks_iSize);
    BSTArrayHeapAllocator_dtor(&this->BackgroundTasks_pBuffer);
    BSTScatterTableBase_dtor_ObstacleTaskData(&this->m248);
    BSTaskJobber_dtor(&this->m1e8);
    BSTScatterTableBase_dtor_BSNavmeshReferenceObstacleArray(&this->m1c0);
    BSTScatterTableBase_dtor_BSNavmeshReferenceObstacleArray(&this->m190);
    if (this->QueuedRemovedDoorA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->QueuedRemovedDoorA_pBuffer);
        this->QueuedRemovedDoorA_iSize = 0;
    }
    BSTArrayBase_dtor(&this->QueuedRemovedDoorA_iSize);
    BSTArrayHeapAllocator_dtor(&this->QueuedRemovedDoorA_pBuffer);
    if (this->QueuedOpenDoorA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->QueuedOpenDoorA_pBuffer);
        this->QueuedOpenDoorA_iSize = 0;
    }
    BSTArrayBase_dtor(&this->QueuedOpenDoorA_iSize);
    BSTArrayHeapAllocator_dtor(&this->QueuedOpenDoorA_pBuffer);
    if (this->QueuedClosedDoorA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->QueuedClosedDoorA_pBuffer);
        this->QueuedClosedDoorA_iSize = 0;
    }
    BSTArrayBase_dtor(&this->QueuedClosedDoorA_iSize);
    BSTArrayHeapAllocator_dtor(&this->QueuedClosedDoorA_pBuffer);
    BSTScatterTableBase_dtor_bhkNPCollisionObject_BSTSetKeyValuePolicy(&this->m118);
    BSTScatterTableBase_dtor_bhkNPCollisionObject_BSTSetKeyValuePolicy(&this->me8);
    BSTScatterTableBase_dtor_bhkNPCollisionObject_BSNavmeshObstacleData(&this->mb8);
    if (this->ObstaclesToRemoveFromUpdateA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->ObstaclesToRemoveFromUpdateA_pBuffer);
        this->ObstaclesToRemoveFromUpdateA_iSize = 0;
    }
    BSTArrayBase_dtor(&this->ObstaclesToRemoveFromUpdateA_iSize);
    BSTArrayHeapAllocator_dtor(&this->ObstaclesToRemoveFromUpdateA_pBuffer);
    if (this->ObstaclesToAddToUpdateA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->ObstaclesToAddToUpdateA_pBuffer);
        this->ObstaclesToAddToUpdateA_iSize = 0;
    }
    BSTArrayBase_dtor(&this->ObstaclesToAddToUpdateA_iSize);
    BSTArrayHeapAllocator_dtor(&this->ObstaclesToAddToUpdateA_pBuffer);
    BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(&this->m68);
    if (this->QueuedRefsToRemoveA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->QueuedRefsToRemoveA_pBuffer);
        this->QueuedRefsToRemoveA_iSize = 0;
    }
    BSTArrayBase_dtor(&this->QueuedRefsToRemoveA_iSize);
    BSTArrayHeapAllocator_dtor(&this->QueuedRefsToRemoveA_pBuffer);
    if (this->QueuedRefsToAddA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->QueuedRefsToAddA_pBuffer);
        this->QueuedRefsToAddA_iSize = 0;
    }
    BSTArrayBase_dtor(&this->QueuedRefsToAddA_iSize);
    BSTArrayHeapAllocator_dtor(&this->QueuedRefsToAddA_pBuffer);
    BSTScatterTableBase_dtor_BSNavmeshReferenceObstacleArray(&this->m10);
    BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager = 0;
}
}   // namespace ns_NavMeshObstacleManager_dtor

// @f4 0x140756d80  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:380
namespace ns_NavMeshObstacleManager_ClearAllObstacles {
template <class T> struct NiPointer;
class BSNavmeshObstacleData;
class NavMeshObstacleManager;
class ObstacleTaskData;
extern void NavMeshObstacleManager_ForceUpdateAllObstacles(NavMeshObstacleManager *self) throw();
extern int ClearObstaclesFtor_operator_call(void *self, unsigned int __formal,
                         void *aspArray) throw();
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer,
                          unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired) throw();
extern void
BSTScatterTableKernel_NoOpFunctor_BSNavmeshReferenceObstacleArray(unsigned int const &arg0,
              const NiPointer<BSNavmeshReferenceObstacleArray> &arg1) throw();
extern void BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObject_BSNavmeshObstacleData(class bhkNPCollisionObject const *const &arg0,
                          const NiPointer<BSNavmeshObstacleData> &arg1) throw();
extern void BSTScatterTableKernel_NoOpFunctor_ObstacleTaskData(unsigned const &key,
                          ObstacleTaskData *const &value) throw();
extern BSReadWriteLock UpdateLock;
extern unsigned __declspec(thread) etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
class BSNavmeshObstacleData : public NiRefObject {};
template <class T> struct NiPointer {
  T *ptr;
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
};
typedef const bhkNPCollisionObject *CollisionPtr;
struct ClearObstaclesFtor {
  void operator()(unsigned key,
                  NiPointer<BSNavmeshReferenceObstacleArray> &value) throw() {
    ClearObstaclesFtor_operator_call(this, key, &value);
  }
};
template <class T, class Entry>
static inline void ClearSlot(NiPointer<T> &p, Entry &entry) {
  T *object = p.ptr;
  entry.next = 0;
  if (object)
    object->DecRefCount();
}
template <class Entry>
static inline void ClearSlot(ObstacleTaskData *&, Entry &entry) {
  entry.next = 0;
}
template <class K, class V> class ObstacleTable {
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  char policy[12];
  unsigned capacity;
  unsigned freeCount, freeOffset;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

public:
  template <class F>
  __forceinline void Clear(F &visitor, bool freeMemory = true) throw() {
    Entry *entry = entries;
    if (entry) {
      unsigned left = capacity;
      while (left--) {
        if (entry->next) {
          visitor(entry->key, entry->value);
          ClearSlot(entry->value, *entry);
        }
        ++entry;
      }
      if (freeMemory) {
        Entry *mem = entries;
        if (MemoryManager_Instance_uiinitFence != 2)
          MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer),
                        &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, mem, false);
        entries = 0;
        capacity = 0;
      }
    } else
      capacity = 0;
    freeCount = capacity;
    freeOffset = capacity;
  }
};
template <class T>
class ObstacleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Clear() throw() {
    T *p = static_cast<T *>(data);
    if (p) {
      unsigned n = size;
      if (n) {
        size_t remaining = n;
        do {
          p->~T();
          ++p;
        } while (--remaining);
      }
      size = 0;
    }
  }
};
class NavMeshObstacleManager {
  char state[8];
  ObstacleTable<unsigned, NiPointer<BSNavmeshReferenceObstacleArray>> FormIDMap;
  ObstacleArray<TESObjectREFR *> QueuedRefsToAddA;
  ObstacleArray<unsigned> QueuedRefsToRemoveA;
  ObstacleArray<NiPointer<BSNavmeshObstacleData>> ObstaclesUpdateA;
  ObstacleArray<CollisionPtr> ObstaclesToAddToUpdateA,
      ObstaclesToRemoveFromUpdateA;
  ObstacleTable<CollisionPtr, NiPointer<BSNavmeshObstacleData>>
      ColObjToObstacleMap;
  char removeSignalAndLostSets[0x60];
  ObstacleArray<TESObjectREFR *> QueuedClosedDoorA;
  ObstacleArray<unsigned> QueuedOpenDoorA, QueuedRemovedDoorA;
  ObstacleTable<unsigned, NiPointer<BSNavmeshReferenceObstacleArray>>
      OpenDoorMap, ClosedDoorMap;
  char ObstacleTaskletJobber[0x58];
  ObstacleTable<unsigned, ObstacleTaskData *> CurrentNavMeshTaskMap;
  ObstacleArray<ObstacleTaskData *> BackgroundTasks, ProcessedTasks;

public:
  void ClearAllObstacles() throw();
};
struct ScopedObstacleMemory {
  unsigned previous;
  ScopedObstacleMemory() : previous(etMemContextS) { etMemContextS = 0x4b; }
  ~ScopedObstacleMemory() { etMemContextS = previous; }
};
// src: PC_PDB_2019 0x140756d80
void NavMeshObstacleManager::ClearAllObstacles() throw() {
  UpdateLock.LockForWrite();
  {
    ScopedObstacleMemory memory;
    NavMeshObstacleManager_ForceUpdateAllObstacles(this);

    ClearObstaclesFtor clear;
    FormIDMap.Clear(clear);
    OpenDoorMap.Clear(BSTScatterTableKernel_NoOpFunctor_BSNavmeshReferenceObstacleArray);
    ClosedDoorMap.Clear(BSTScatterTableKernel_NoOpFunctor_BSNavmeshReferenceObstacleArray);
    ColObjToObstacleMap.Clear(BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObject_BSNavmeshObstacleData);
    QueuedClosedDoorA.Clear();
    QueuedOpenDoorA.Clear();
    QueuedRemovedDoorA.Clear();
    QueuedRefsToAddA.Clear();
    QueuedRefsToRemoveA.Clear();
    ObstaclesToAddToUpdateA.Clear();
    ObstaclesToRemoveFromUpdateA.Clear();
    ObstaclesUpdateA.Clear();
    BackgroundTasks.Clear();
    ProcessedTasks.Clear();
    CurrentNavMeshTaskMap.Clear(BSTScatterTableKernel_NoOpFunctor_ObstacleTaskData);
  }
  UpdateLock.UnlockWrite();
}
}   // namespace ns_NavMeshObstacleManager_ClearAllObstacles

// @f4 0x1407571c0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:421
namespace ns_NavMeshObstacleManager_AddObstacleForReference {
// Private layouts until the shared headers define them.
struct TESObjectREFR {
    char pad[16];
    uint32_t flags;
    uint32_t formID;
    bool IsDisabled() const { return (flags >> 11) & 1; }
    bool IsDeleted() const { return (flags >> 5) & 1; }
};


struct RefArray {
    void* data;
    uint32_t capacity;
    uint32_t size;
};

struct NavMeshObstacleManager {
    bool bUpdateAllObstacles;
    char pad[55];
    RefArray QueuedRefsToAddA;
    void AddObstacleForReference(TESObjectREFR* apRef);
};

extern BSReadWriteLock UpdateLock;  // UpdateLock
uint32_t AddUnique_TESObjectREFR_BSTArrayHeapAllocator(RefArray* arr, TESObjectREFR* const* item);  // AddUnique<TESObjectREFR*>

// src: PC_PDB_2019 0x1407571c0
void NavMeshObstacleManager::AddObstacleForReference(TESObjectREFR* apRef)
{
    if (apRef && !apRef->IsDisabled() && !apRef->IsDeleted() && apRef->formID) {
        uint32_t saved = etMemContextS;
        etMemContextS = 75;
        UpdateLock.LockForWrite();
        AddUnique_TESObjectREFR_BSTArrayHeapAllocator(&QueuedRefsToAddA, &apRef);
        UpdateLock.UnlockWrite();
        etMemContextS = saved;
    }
}
}   // namespace ns_NavMeshObstacleManager_AddObstacleForReference

// @f4 0x140757260  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:437
namespace ns_NavMeshObstacleManager_RemoveObstacleForReference {
class TESObjectREFR {
public:
  char formData[0x14];
  unsigned formID;
};

struct BSAutoWriteLock {
  BSReadWriteLock *lock;
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : lock(&arLock) { lock->LockForWrite(); }
  ~BSAutoWriteLock() throw() { lock->UnlockWrite(); }
};
extern BSReadWriteLock UpdateLock;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) throw() : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContextScope() throw() { etMemContextS = previous; }
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() throw() {
    if (!_InterlockedDecrement(&refCount))
      DeleteThis();
  }
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *next) throw() {
    if (ptr != next) {
      T *old = ptr;
      ptr = next;
      if (next)
        _InterlockedIncrement(&next->refCount);
      if (old)
        old->DecRefCount();
    }
  }
  T *operator->() const throw() { return ptr; }
};

struct BSNavmeshObstacleData;
struct ObstacleCollisionData {
  char data[0x10];
  const bhkNPCollisionObject *pCollisionObject;
};
class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
  char refData[0x4];
  ObstacleCollisionData **ObstacleA;
  unsigned capacity;
  char pad[4];
  unsigned size;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) throw() { return static_cast<T *>(data)[i]; }
  void RemoveFast(unsigned index) throw() {
    unsigned count = size - index - 1;
    if (count > 1) count = 1;
    MoveItems(data, index, size - count, count, sizeof(T));
    --size;
  }
  unsigned Find(const T &item) const throw() {
    unsigned index = -1;
    for (unsigned i = 0; i < size && index == -1; ++i)
      if (static_cast<T *>(data)[i] == item)
        index = i;
    return index;
  }
  void Add(const T &item) throw() {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned index = AddUninitialized(functor, capacity, sizeof(T));
    if (index != -1)
      new (&(*this)[index]) T(item);
  }
};

extern void BSCRC32_GenerateCRC_2(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue) throw();
template <class K, class V> class ObstacleTable {
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  char policy[12];
  unsigned capacity;
  unsigned freeCount, freeOffset;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

public:
  bool GetAt(const K &key, V &out) throw() {
    unsigned crc;
    BSCRC32_GenerateCRC_2(crc, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = &entries[crc & (capacity - 1)];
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
    bool success = found != 0;
    if (success)
      out.Set(found->value.ptr);
    return success;
  }
};

template <class T, class A, class U>
bool RemoveFirstEqualFast(BSTArray<T, A> &arArray, const U &arValue) throw() {
  unsigned index = arArray.Find(arValue);
  if (index != -1)
    arArray.RemoveFast(index);
  return index != -1;
}

class NavMeshObstacleManager {
  char state[8];
  ObstacleTable<unsigned, NiPointer<BSNavmeshReferenceObstacleArray> > FormIDMap;
  BSTArray<TESObjectREFR *> QueuedRefsToAddA;
  BSTArray<unsigned> QueuedRefsToRemoveA;

  void RemoveActivationListener(const bhkNPCollisionObject *apColObj) throw();

public:
  void RemoveObstacleForReference(TESObjectREFR *apRef);
};

// src: PC_PDB_2019 0x140757260
void NavMeshObstacleManager::RemoveObstacleForReference(TESObjectREFR *apRef) {
  if (!apRef)
    return;
  BSAutoWriteLock lock(UpdateLock);
  MemoryContextScope scope(0x4b);
  RemoveFirstEqualFast(QueuedRefsToAddA, apRef);
  unsigned formID = apRef->formID;
  if (QueuedRefsToRemoveA.Find(formID) == -1) {
    NiPointer<BSNavmeshReferenceObstacleArray> spArray;
    if (FormIDMap.GetAt(formID, spArray)) {
      for (unsigned i = 0; i < spArray->size; ++i)
        RemoveActivationListener(spArray->ObstacleA[i]->pCollisionObject);
      QueuedRefsToRemoveA.Add(formID);
    }
  }
}
}   // namespace ns_NavMeshObstacleManager_RemoveObstacleForReference

// @f4 0x140757710  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:539
namespace ns_NavMeshObstacleManager_OnDoorRemove {
class TESBoundObject {
public:
  char formData[0x1a];
  unsigned char formType;
  char objectData[0x130 - 0x1b];
  unsigned char doorFlags;
};
class TESObjectREFR {
public:
  char formData[0x14];
  unsigned formID;
  unsigned GetFormID() const throw() { return formID; }
  char refData[0xe0 - 0x18];
  TESBoundObject *pObjectReference;
};
class bhkNPCollisionObject;

struct BSAutoWriteLock {
  BSReadWriteLock *lock;
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : lock(&arLock) { lock->LockForWrite(); }
  ~BSAutoWriteLock() throw() { lock->UnlockWrite(); }
};
extern BSReadWriteLock UpdateLock;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) throw() : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContextScope() throw() { etMemContextS = previous; }
};


struct BSNavmeshObstacleData;
struct ObstacleCollisionData {
  char data[0x10];
  const bhkNPCollisionObject *pCollisionObject;
};
class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
  char refData[0x4];
  ObstacleCollisionData **ObstacleA;
  unsigned capacity;
  char pad[4];
  unsigned size;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) throw() { return static_cast<T *>(data)[i]; }
  void RemoveFast(unsigned index) throw() {
    unsigned count = (size - index - 1 < 1) ? size - index - 1 : 1;
    MoveItems(data, index, size - count, count, sizeof(T));
    --size;
  }
  unsigned Find(const T &item) const throw() {
    unsigned index = -1;
    for (unsigned i = 0; i < size && index == -1; ++i)
      if (static_cast<T *>(data)[i] == item)
        index = i;
    return index;
  }
  __forceinline void Add(const T &item) throw() {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned index = AddUninitialized(functor, capacity, sizeof(T));
    if (index != -1)
      new (&(*this)[index]) T(item);
  }
};

extern void BSCRC32_GenerateCRC_2(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue) throw();
template <class K, class V> class ObstacleTable {
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  char policy[12];
  unsigned capacity;
  unsigned freeCount, freeOffset;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

public:
  bool GetAt(const K &key, V &out) throw() {
    unsigned crc;
    BSCRC32_GenerateCRC_2(crc, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = &entries[crc & (capacity - 1)];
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
    bool success = found != 0;
    if (success)
      out.Set(found->value.ptr);
    return success;
  }
};

template <class T, class A, class U>
bool RemoveFirstEqualFast(BSTArray<T, A> &arArray, const U &arValue) throw() {
  unsigned index = arArray.Find(arValue);
  if (index != -1)
    arArray.RemoveFast(index);
  return index != -1;
}

class NavMeshObstacleManager {
  char state[8];
  ObstacleTable<unsigned, NiPointer<BSNavmeshReferenceObstacleArray> > FormIDMap;
  BSTArray<TESObjectREFR *> QueuedRefsToAddA;
  BSTArray<unsigned> QueuedRefsToRemoveA;
  char obstacleState[0x140 - 0x68];
  BSTArray<TESObjectREFR *> QueuedClosedDoorA;
  BSTArray<unsigned> QueuedOpenDoorA;
  BSTArray<unsigned> QueuedRemovedDoorA;

public:
  void RemoveObstacleForReference(TESObjectREFR *apRef) throw();
  void OnDoorRemove(TESObjectREFR *apDoorRef);
};

// src: PC_PDB_2019 0x140757710
void NavMeshObstacleManager::OnDoorRemove(TESObjectREFR *apDoorRef) {
  MemoryContextScope scope(0x4b);
  BSAutoWriteLock lock(UpdateLock);
  TESBoundObject *pDoor = apDoorRef->pObjectReference;
  if (pDoor->formType == 0x20) {
    if (!(pDoor->doorFlags & 0x10))
      RemoveObstacleForReference(apDoorRef);
    RemoveFirstEqualFast(QueuedRefsToAddA, apDoorRef);
    RemoveFirstEqualFast(QueuedClosedDoorA, apDoorRef);
    unsigned index = QueuedOpenDoorA.Find(apDoorRef->GetFormID());
    if (index != -1)
      QueuedOpenDoorA.RemoveFast(index);
    if (QueuedRemovedDoorA.Find(apDoorRef->GetFormID()) == -1)
      QueuedRemovedDoorA.Add(apDoorRef->GetFormID());
  }
}
}   // namespace ns_NavMeshObstacleManager_OnDoorRemove

// @f4 0x1407578d0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:563
struct UnkObject {
    uint8_t unk00;
    uint8_t unk01;
};

void NavMeshObstacleManager_QueueUpdateAllObstacle(UnkObject* self) {
    self->unk01 = 1;
}

// @f4 0x1407578e0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2479
namespace ns_NavMeshObstacleManager_RemoveTasksForNavmesh {
extern BSReadWriteLock UpdateLock;
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *) throw();
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *) throw();
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned) throw();
struct WriteGuard {
  BSReadWriteLock *lock;
  WriteGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForWrite(lock); }
  ~WriteGuard() throw() {
    if (lock)
      BSReadWriteLock_UnlockWrite(lock);
  }
};
class ObstacleTaskData {
public:
  virtual ~ObstacleTaskData() throw();
  static void dispose(ObstacleTaskData *task) throw() { delete task; }
  char taskState[0x10];
  const BSNavmeshInfo *pInfo;
};
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!count)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->release();
  }
  __forceinline void set(T *next) throw() {
    if (ptr != next) {
      T *old = ptr;
      ptr = next;
      if (next)
        _InterlockedIncrement(&next->refCount);
      if (old)
        old->release();
    }
  }
};
template <class T> struct ObstacleArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  template <class U> unsigned find(const U &value) const {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if ((*this)[i] == value)
        index = i;
    return index;
  }
  __forceinline void removeAt(unsigned index) throw() {
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
      --size;
    }
  }
  __forceinline void removeUnordered(unsigned i) throw() {
    unsigned remaining = size - i - 1;
    unsigned count = remaining < 1 ? remaining : 1;
    MoveItems(data, i, size - count, count, sizeof(T));
    --size;
  }
};
class BSNavmeshObstacleData : public NiRefObject {
public:
  char shapeState[0x110];
  bool bActive;
  ObstacleArray<BSNavmeshInfo *> Navmeshes;
};
class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
  unsigned SourceFormID;
  float SourceScale;
  ObstacleArray<NiPointer<BSNavmeshObstacleData>> Obstacles;
};
template <class T> struct ObstacleMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
  };
  char state[12];
  unsigned capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *find(unsigned key) const throw() {
    unsigned crc;
    BSCRC32_GenerateCRC_2(crc, key, 0);
    if (entries) {
      Entry *entry = entries + ((capacity - 1) & size_t(crc));
      if (entry && entry->next) {
        do {
          if (entry->key == key)
            return entry;
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return 0;
  }
  __forceinline void erase(unsigned key) throw() {
    unsigned crc;
    BSCRC32_GenerateCRC_2(crc, key, 0);
    if (!entries)
      return;
    Entry *entry = entries + ((capacity - 1) & size_t(crc));
    if (entry->next) {
      Entry *previous = 0;
      do {
        if (entry->key == key) {
          Entry *next = entry->next;
          if (next == sentinel) {
            if (previous)
              previous->next = sentinel;
            entry->next = 0;
          } else {
            entry->next = 0;
            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
            next->next = 0;
          }
          ++freeCount;
          break;
        }
        previous = entry;
        entry = entry->next;
      } while (entry != sentinel);
    }
  }
  struct ConstIterator {
    Entry *pCurr;
    const Entry *pEnd;
    ConstIterator(Entry *first, const Entry *last) throw()
        : pCurr(first), pEnd(last) {}
    ConstIterator &operator++() throw() {
      do {
        ++pCurr;
      } while (pCurr < pEnd && !pCurr->next);
      return *this;
    }
    bool operator!=(const ConstIterator &other) const {
      return pCurr != other.pCurr;
    }
    void get(T &out) const throw() {
      if (pCurr)
        out.set(pCurr->value.ptr);
    }
  };
  struct Iterator : ConstIterator {
    Iterator(Entry *first, const Entry *last) throw()
        : ConstIterator(first, last) {}
  };
  __forceinline Iterator begin() throw() {
    Entry *first = 0;
    const Entry *last = 0;
    if (entries) {
      first = entries;
      last = entries + capacity;
      bool found = false;
      while (!found && first < last) {
        if (first->next)
          found = true;
        else
          ++first;
      }
    }
    return Iterator(first, last);
  }
  __forceinline Iterator end() throw() {
    Entry *last = entries ? entries + capacity : 0;
    return Iterator(last, last);
  }
};
class NavMeshObstacleManager {
public:
  char managerState[8];
  typedef ObstacleMap<NiPointer<BSNavmeshReferenceObstacleArray>> FormMap;
  FormMap FormIDMap;
  char obstacleState[0x240 - 0x38];
  ObstacleMap<ObstacleTaskData *> CurrentNavMeshTaskMap;
  ObstacleArray<ObstacleTaskData *> BackgroundTasks, ProcessedTasks;
  void RemoveTasksForNavmesh(BSNavmeshInfo const *const apNavmeshInfo);
};
// src: PC_PDB_2019 0x1407578e0
void NavMeshObstacleManager::RemoveTasksForNavmesh(
    BSNavmeshInfo const *const apNavmeshInfo) {
  unsigned id = apNavmeshInfo->NavMeshID;
  WriteGuard guard(UpdateLock);
  if (CurrentNavMeshTaskMap.find(id))
    CurrentNavMeshTaskMap.erase(id);
  FormMap::Iterator end = FormIDMap.end();
  NiPointer<BSNavmeshReferenceObstacleArray> obstacles;
  for (auto &&iter = FormIDMap.begin(); iter != end; ++iter) {
    iter.get(obstacles);
    if (obstacles.ptr)
      for (unsigned i = 0; i < obstacles.ptr->Obstacles.size; ++i) {
        const NiPointer<BSNavmeshObstacleData> &obstacle =
            obstacles->Obstacles[i];
        if (obstacle->bActive) {
          unsigned index = obstacle->Navmeshes.find(apNavmeshInfo);
          if (index != ~0u)
            obstacle->Navmeshes.removeAt(index);
        }
      }
  }
  for (unsigned i = 0; i < BackgroundTasks.size; ++i) {
    ObstacleTaskData *task = BackgroundTasks[i];
    if (task && task->pInfo == apNavmeshInfo) {
      if (ProcessedTasks.find(task) == ~0u)
        ObstacleTaskData::dispose(task);
      BackgroundTasks.removeUnordered(i--);
    }
  }
  for (unsigned i = 0; i < ProcessedTasks.size; ++i) {
    ObstacleTaskData *task = ProcessedTasks[i];
    if (task && task->pInfo == apNavmeshInfo) {
      ObstacleTaskData::dispose(task);
      ProcessedTasks.removeUnordered(i--);
    }
  }
}
}   // namespace ns_NavMeshObstacleManager_RemoveTasksForNavmesh

// @f4 0x140758280  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2443
// Reasoned: moves the state at 0x2a8 to 2 when it is 0 or 1.
struct NavMeshObstacleManager_RequestPause_Object
{
    void NavMeshObstacleManager_RequestPause();

    uint8_t  unk000[0x2a8];
    uint32_t state; // 0x2a8
};

void NavMeshObstacleManager_RequestPause_Object::NavMeshObstacleManager_RequestPause()
{
    switch (state)
    {
    case 0:
        state = 2;
        break;
    case 1:
        state = 2;
        break;
    }
}

// @f4 0x1407582a0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2462
uint32_t NavMeshObstacleManager_Resume(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x2a8);
    if ((value1 + 0xfffffffeu) > 1) {
        return (value1 + 0xfffffffeu);
    }
    *reinterpret_cast<uint32_t*>(self + 0x2a8) = 0;
    return (value1 + 0xfffffffeu);
}

// @f4 0x140758890  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2407
namespace ns_NavMeshObstacleManager_IsDoorInLists {
extern "C" BSReadWriteLock UpdateLock;
class DoorArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    TESObjectREFR* const* Doors() const { return static_cast<TESObjectREFR* const*>(data); }
};
class NavMeshObstacleManager {
public:
    const DoorArray& Doors() const { return *reinterpret_cast<const DoorArray*>(reinterpret_cast<const char*>(this) + 0x140); }
    bool IsDoorInLists(TESObjectREFR* door) const;
};

// src: PC_PDB_2019 0x140758890
bool NavMeshObstacleManager::IsDoorInLists(TESObjectREFR* apDoor) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(UpdateLock);
    const DoorArray& doors = Doors();
    unsigned int found = UINT32_MAX;
    for (unsigned int i = 0; i < doors.size && found == UINT32_MAX; ++i) {
        if (doors.Doors()[i] == apDoor)
            found = i;
    }
    return found != UINT32_MAX;
}
}   // namespace ns_NavMeshObstacleManager_IsDoorInLists

// @f4 0x140758910  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1137
namespace ns_NavMeshObstacleManager_AddObstaclesForReference {


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    void clear()
    {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
};

class TESObjectREFR : public TESForm {
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk04C();
    virtual void Unk04D();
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
    virtual void Unk070();
    virtual void Unk071();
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
    virtual void Unk08B();
    virtual NiAVObject* Get3D() const;
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDynamic(bool abCheck);

    float GetScale() const;
};


class BSNavmeshObstacleData : public NiRefObject {
public:
    const bhkNPCollisionObject* pCollisionObject;
    uint64_t spCoverData_m_pObject;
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
    uint64_t iLastUpdateTime;
    unsigned int uiFormID;
    float fScale;
    uint8_t unk120;
    uint8_t bExterior;
    bool bActive;
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    unsigned int uiFormID;
    float fScale;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};

class NavMeshObstacleManager {
public:
    static bool AddObstaclesForReference(TESObjectREFR* apRef, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray);
    template <class Allocator>
    static void GatherObstaclesForReference(const TESObjectREFR* const apRef, bool abFlag, BSTArray<NiPointer<BSNavmeshObstacleData>, Allocator>& arObstacleA);

private:
    void AddObstacleToUpdateList(const bhkNPCollisionObject* apColObj);
};

extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;

// src: PC_PDB_2019 0x140758910
bool NavMeshObstacleManager::AddObstaclesForReference(TESObjectREFR* apRef, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray)
{
    arspOUTObstacleArray->ObstacleA.clear();
    if (!apRef || !apRef->Get3D())
        return false;
    unsigned int uiFormID = apRef->iFormID;
    float fScale = apRef->GetScale();
    arspOUTObstacleArray->uiFormID = uiFormID;
    arspOUTObstacleArray->fScale = fScale;
    GatherObstaclesForReference<BSTArrayHeapAllocator>(apRef, false, arspOUTObstacleArray->ObstacleA);
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& obstacles = arspOUTObstacleArray->ObstacleA;
    for (NiPointer<BSNavmeshObstacleData>* it = obstacles.begin(), *itEnd = obstacles.end(); it != itEnd; ++it) {
        (*it)->uiFormID = uiFormID;
        (*it)->fScale = fScale;
        if ((*it)->bActive)
            BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->AddObstacleToUpdateList((*it)->pCollisionObject);
    }
    return true;
}
}   // namespace ns_NavMeshObstacleManager_AddObstaclesForReference

// @f4 0x140758a50  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1168
namespace ns_NavMeshObstacleManager_AddObstaclesFor3D {
class TESObjectREFR;


template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class BSNavmeshObstacleData : public NiRefObject
{
public:
    const bhkNPCollisionObject* pCollisionObject;   // inferred: passed to AddObstacleToUpdateList
    NiPointer<NiRefObject> spUnknown18;   // meaning unknown; cleared before the obstacle is updated
    // Fields +0x20..+0x110: meaning unknown.
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
    uint64_t uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    uint64_t uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0, uiUnknownC8;
    uint64_t uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108;
    uint64_t uiUnknown110;
    int iUnknown118;      // meaning unknown; reset to -1
    float fUnknown11C;    // meaning unknown; reset to 1
    bool bUnknown120;     // meaning unknown
    bool bUnknown121;     // meaning unknown; cleared for 3D without a reference
    bool bUnknown122;     // meaning unknown; the obstacle goes to the update list when set
};

class BSNavmeshReferenceObstacleArray : public NiRefObject
{
public:
    int iUnknown10;       // meaning unknown; reset to -1
    float fUnknown14;     // meaning unknown; reset to 1
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesA;   // name is a guess
};

class TESObjectREFR
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* ap3D);
};

bool HasNavmmeshObstacleCollider_Recursive_NiAVObject(NiAVObject* ap3D);

class NavMeshObstacleManager
{
public:
    static bool AddObstaclesFor3D(NiAVObject* ap3D, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray);
    template <class A>
    static void GatherObstaclesForReference(const TESObjectREFR* const apRef, bool abForceObstacleCreation,
        BSTArray<NiPointer<BSNavmeshObstacleData>, A>& arOUTspObstaclesA);

private:
    void AddObstacleToUpdateList(const bhkNPCollisionObject* apCollisionObject);
    static bool UpdateObstacleData(BSNavmeshObstacleData* apObstacle);
    template <class A>
    static void GatherObstaclesFor3DRecursive(NiAVObject* ap3D, bool abForceObstacleCreation,
        BSTArray<NiPointer<BSNavmeshObstacleData>, A>& arOUTspObstaclesA);
};

extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;   // the manager instance

// src: PC_PDB_2019 0x140758a50
bool NavMeshObstacleManager::AddObstaclesFor3D(NiAVObject* ap3D, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray)
{
    if (ap3D)
    {
        arspOUTObstacleArray->iUnknown10 = -1;
        arspOUTObstacleArray->fUnknown14 = 1.0f;
        TESObjectREFR* pRef = TESObjectREFR::FindReferenceFor3D(ap3D);
        if (pRef)
        {
            GatherObstaclesForReference(pRef, false, arspOUTObstacleArray->ObstaclesA);
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& rObstacles = arspOUTObstacleArray->ObstaclesA;
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator it(0), itEnd(0);
            for (it = rObstacles.begin(), itEnd = rObstacles.end(); it != itEnd; ++it)
            {
                NiPointer<BSNavmeshObstacleData>& spObstacle = *it;
                spObstacle->iUnknown118 = -1;
                spObstacle->fUnknown11C = 1.0f;
                if (spObstacle->bUnknown122)
                    BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->AddObstacleToUpdateList(spObstacle->pCollisionObject);
            }
        }
        else
        {
            bool bForce = !HasNavmmeshObstacleCollider_Recursive_NiAVObject(ap3D);   // name is a guess
            GatherObstaclesFor3DRecursive(ap3D, bForce, arspOUTObstacleArray->ObstaclesA);
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& rObstacles = arspOUTObstacleArray->ObstaclesA;
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator it(0), itEnd(0);
            for (it = rObstacles.begin(), itEnd = rObstacles.end(); it != itEnd; ++it)
            {
                NiPointer<BSNavmeshObstacleData>& spObstacle = *it;
                spObstacle->bUnknown121 = false;
                spObstacle->bUnknown122 = true;
                spObstacle->spUnknown18 = 0;
                spObstacle->iUnknown118 = -1;
                spObstacle->fUnknown11C = 1.0f;
                UpdateObstacleData(spObstacle.m_pObject);
                BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->AddObstacleToUpdateList(spObstacle->pCollisionObject);
            }
        }
    }
    return arspOUTObstacleArray->ObstaclesA.size > 0;
}
}   // namespace ns_NavMeshObstacleManager_AddObstaclesFor3D

// @f4 0x140758bf0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2429
namespace ns_NavMeshObstacleManager_GatherObstaclesForReferenceID {
// Stand-in for the form record resolved from a form handle.  src: call site — the only
// virtual slot reached is byte offset 0x198 (slot 51); the class is never constructed, so
// no vftable is emitted and the dispatch stays a plain `call [vptr+0x198]`.
class TESForm {
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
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
    virtual void* v51();   // 0x198
};

// Stand-in for the item collection forwarded through to the callee.

// Placeholder callees (Q9): signatures inferred from this call site and the callees' prologues.
extern TESForm* TESForm_GetFormByNumericID(uint32_t handle);
extern void NavMeshObstacleManager_GatherObstaclesForReference_BSTArrayHeapAllocator(void* target, bool flag, ItemList* items);

// Resolves a form handle, asks the form for the target object (vtable slot 0x198), then
// forwards the target, the flag and the item list to the worker.  Each failed lookup is a
// silent no-op.
void NavMeshObstacleManager_GatherObstaclesForReferenceID(uint32_t aRefID, bool abGatherAll, ItemList* arOUTspObstaclesA)
{
    TESForm* form = TESForm_GetFormByNumericID(aRefID);
    if (form == 0)
        return;
    void* target = form->v51();
    if (target == 0)
        return;
    NavMeshObstacleManager_GatherObstaclesForReference_BSTArrayHeapAllocator(target, abGatherAll, arOUTspObstaclesA);
}
}   // namespace ns_NavMeshObstacleManager_GatherObstaclesForReferenceID

// @f4 0x140758c40  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:300
namespace ns_NavMeshObstacleManager_SubscribeToBodyRemoval {
extern __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;      // thread already holds the world lock

void hknpBSWorld_markForWrite(void* target) throw();   // lock for read
void hknpBSWorld_unmarkForWrite(void* target) throw();   // unlock read
void hknpBSWorld_unmarkForRead(void* target) throw();   // unlock write

struct Table;

struct hknpBSWorld
{
    char pad00[0x4e0];
    Table* m_signals_m_bodyRemoved;     // 0x4e0 (address taken)
};

struct bhkWorld
{
    char pad00[0x60];
    hknpBSWorld* spWorldNP;   // 0x60
};

// Holds the world lock for reading unless this thread already holds it.
struct WorldLock
{
    void* target;
    int mode;

    explicit WorldLock(bhkWorld* world) throw()
    {
        mode = 1;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (world)
            {
                target = world->spWorldNP;
                if (target)
                    hknpBSWorld_markForWrite(target);
            }
            else
                target = 0;
        }
        else
        {
            mode = 2;
            target = 0;
        }
    }

    ~WorldLock() throw()
    {
        if (target)
        {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(target);
            else
                hknpBSWorld_unmarkForWrite(target);
        }
    }
};

class NavMeshObstacleManager;

struct Callback
{
    void (*function)(NavMeshObstacleManager* manager);
    int flags;
};

void NavMeshObstacleManager_onBodyRemovedSignal(NavMeshObstacleManager* manager);
void hkSignal2_subscribe_hknpBodyId_NavMeshObstacleManager(Table** table, NavMeshObstacleManager* manager, Callback callback, const char* name) throw();

class NavMeshObstacleManager
{
public:
    void NavMeshObstacleManager_SubscribeToBodyRemoval(bhkWorld& world);
};

void NavMeshObstacleManager::NavMeshObstacleManager_SubscribeToBodyRemoval(bhkWorld& arWorld)
{
    WorldLock lock(&arWorld);
    Callback callback = { NavMeshObstacleManager_onBodyRemovedSignal, 0 };
    hkSignal2_subscribe_hknpBodyId_NavMeshObstacleManager(&arWorld.spWorldNP->m_signals_m_bodyRemoved, this, callback, "NavMeshObstacleManager");
}
}   // namespace ns_NavMeshObstacleManager_SubscribeToBodyRemoval

// @f4 0x140758fc0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1616
namespace ns_NavMeshObstacleManager_ProcessLostCollisionObjects {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);


extern void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    unsigned capacity;
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate() throw();
};

template <class T> class ArrayIterator {
    T* current;
public:
    ArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    void operator++() { ++current; }
    bool operator!=(const ArrayIterator& rhs) const { return current != rhs.current; }
};

template <class T> class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ScrapArray() throw() { BSTArrayBase_ctor(this); }
    ~ScrapArray() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    bool empty() const { return size == 0; }
    ArrayIterator<T> begin() const { return empty() ? 0 : static_cast<T*>(data); }
    ArrayIterator<T> end() const { return empty() ? 0 : static_cast<T*>(data) + size; }
};

extern void BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObject_BSTSetKeyValuePolicy(const bhkNPCollisionObject* const& arg0, const bhkNPCollisionObject* const& arg1) throw();

struct CollisionObjectSet {
    struct Entry {
        const bhkNPCollisionObject* key;
        Entry* next;
    };
    static bool AtOccupiedOrEnd(const Entry* e, const Entry* l) { return e >= l || e->next; }
    struct iterator {
        Entry* current;
        Entry* last;
        iterator(Entry* e, Entry* l) : current(e), last(l) {}
        const bhkNPCollisionObject* operator*() const { return current->key; }
        void operator++() {
            do {
                ++current;
            } while (current < last && !current->next);
        }
        bool operator!=(const iterator& rhs) const { return current != rhs.current; }
    };
    char policy[12];
    unsigned capacity;
    unsigned free;
    unsigned lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    iterator begin() {
        Entry* e = 0;
        Entry* l = 0;


        if (entries) {
            l = entries + capacity;
            e = entries;
            while (!AtOccupiedOrEnd(e, l))
                ++e;

        }
        return iterator(e, l);
    }
    iterator end() {
        Entry* l = entries ? entries + capacity : 0;
        return iterator(l, l);
    }
    void clear() {
        if (entries) {
            Entry* e = entries;
            unsigned n = capacity;
            while (n--) {
                if (e->next) {
                    BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObject_BSTSetKeyValuePolicy(e->key, e->key);
                    e->next = 0;
                }
                ++e;
            }
        } else {
            capacity = 0;
        }
        free = capacity;
        lastFree = capacity;
    }
};

extern char LostCollisionSetLock[];

class NavMeshObstacleManager;
struct CollectLostRefs {
    NavMeshObstacleManager* pManager;
    ScrapArray<TESObjectREFR*>* pRefsToRemoveA;
};
extern int NavMeshObstacleManager_lambda_8fa1de8f_operator_call(CollectLostRefs* self, const bhkNPCollisionObject* apObject) throw();

class NavMeshObstacleManager {
public:
    char managerData[0x110];
    CollisionObjectSet LostCollisionObjectSet;
    void RemoveObstacleForReference(TESObjectREFR* apRef) throw();
    void ProcessLostCollisionObjects();
};

// src: PC_PDB_2019 0x140758fc0
void NavMeshObstacleManager::ProcessLostCollisionObjects()
{
    ScrapArray<TESObjectREFR*> refsToRemoveA;
    EnterCriticalSection(LostCollisionSetLock);
    CollectLostRefs functor = { this, &refsToRemoveA };
    CollisionObjectSet::iterator it = LostCollisionObjectSet.begin();
    CollisionObjectSet::iterator last = LostCollisionObjectSet.end();
    int eResult = 1;
    for (; it != last && eResult == 1; ++it)


        eResult = NavMeshObstacleManager_lambda_8fa1de8f_operator_call(&functor, *it);
    LostCollisionObjectSet.clear();
    LeaveCriticalSection(LostCollisionSetLock);
    for (ArrayIterator<TESObjectREFR*> it = refsToRemoveA.begin(), last = refsToRemoveA.end(); it != last; ++it)
        RemoveObstacleForReference(*it);
}
}   // namespace ns_NavMeshObstacleManager_ProcessLostCollisionObjects

// @f4 0x140759a50  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1214
namespace ns_NavMeshObstacleManager_ProcessAllClosedDoors {
class BSNavmeshObstacleData;

class TESFileArray;
class NavMesh
{
public:
    virtual ~NavMesh();

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t formState;
    void* childCellVtable;
    void* navmeshVtable;
    volatile long refCount;
};

class NavMeshPointer
{
public:
    ~NavMeshPointer()
    {
        NavMesh* previous = mesh;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            delete previous;
    }

    NavMesh* mesh;
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* scrapHeap;
    void* buffer;
    uint32_t capacity;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

class NavMeshScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    NavMeshScrapArray()
    {
        scrapHeap = 0;
        buffer = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }

    void Clear()
    {
        NavMeshPointer* meshes = static_cast<NavMeshPointer*>(buffer);
        if (meshes)
        {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                meshes[i].~NavMeshPointer();
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template <class T>
struct ObstacleArray : BSTArrayHeapAllocator, BSTArrayBase {};

template <class Key, class Value>
struct ObstacleMap
{
    struct Entry
    {
        Key key;
        Value value;
        Entry* next;
    };

    uint64_t allocatorState;
    unsigned int hashSeed;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    void Begin(Entry*& entry, Entry*& end) const
    {
        if (entries)
        {
            entry = entries;
            end = entry + capacity;
            bool found = false;
            while (!found && entry < end)
            {
                if (entry->next)
                    found = true;
                else
                    ++entry;
            }
        }
    }

    Entry* End() const
    {
        return entries ? entries + capacity : 0;
    }
};

struct ObstacleSet
{
    ObstacleMap<const bhkNPCollisionObject*, const bhkNPCollisionObject*> table;
};

class NavMeshObstacleManager
{
    void ProcessAllClosedDoors();

    uint8_t singletonState;
    bool updateAllObstacles;
    ObstacleMap<uint32_t, BSNavmeshReferenceObstacleArray*> formIDMap;
    ObstacleArray<TESObjectREFR*> queuedRefsToAdd;
    ObstacleArray<uint32_t> queuedRefsToRemove;
    ObstacleArray<BSNavmeshObstacleData*> obstaclesUpdate;
    ObstacleArray<const bhkNPCollisionObject*> obstaclesToAddToUpdate;
    ObstacleArray<const bhkNPCollisionObject*> obstaclesToRemoveFromUpdate;
    ObstacleMap<const bhkNPCollisionObject*, BSNavmeshObstacleData*> collisionObjectToObstacle;
    ObstacleSet removeSignalSet;
    ObstacleSet lostCollisionObjectSet;
    ObstacleArray<TESObjectREFR*> queuedClosedDoors;
    ObstacleArray<uint32_t> queuedOpenDoors;
    ObstacleArray<uint32_t> queuedRemovedDoors;
    ObstacleMap<uint32_t, BSNavmeshReferenceObstacleArray*> openDoorMap;
    ObstacleMap<uint32_t, BSNavmeshReferenceObstacleArray*> closedDoorMap;
};

struct ClosedDoorVisitor
{
    NavMeshObstacleManager* manager;
    NavMeshScrapArray* navmeshes;
};

enum VisitResult { Stop, Continue };
extern "C" VisitResult NavMeshObstacleManager_lambda_5ce1cbf0_operator_call(ClosedDoorVisitor* visitor, uint32_t formID,
                         BSNavmeshReferenceObstacleArray*& obstacles);

// src: PC_PDB_2019 0x140759a50
void NavMeshObstacleManager::ProcessAllClosedDoors()
{
    NavMeshScrapArray navmeshesA;
    ClosedDoorVisitor visitor = { this, &navmeshesA };
    typedef ObstacleMap<uint32_t, BSNavmeshReferenceObstacleArray*>::Entry Entry;
    Entry* current = 0;
    Entry* scanEnd = 0;
    closedDoorMap.Begin(current, scanEnd);
    Entry* end = closedDoorMap.End();
    VisitResult result = Continue;
    while (current != end && result == Continue)
    {
        result = NavMeshObstacleManager_lambda_5ce1cbf0_operator_call(&visitor, current->key, current->value);
        do
        {
            ++current;
        } while (current < scanEnd && !current->next);
    }
    navmeshesA.Clear();
}
}   // namespace ns_NavMeshObstacleManager_ProcessAllClosedDoors

// @f4 0x140759bb0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1814
namespace ns_NavMeshObstacleManager_ProcessMovingReferences {
extern float fObstacleUpdateDeltaWhenMoving_uValue_str;
extern const void* const appTimer_uiLastTime;

struct BSNavmeshObstacleData
{
    uint8_t pad0[0x110];
    uint64_t uiLastUpdate;
};

bool BSNavmeshObstacleData_CheckMoved(const BSNavmeshObstacleData* apData) throw();

struct NiPointer
{
    BSNavmeshObstacleData* m_pObject;

    bool IsValid() const { return m_pObject != 0; }
    uint64_t TimeSinceLastUpdate() const { return (uint64_t)appTimer_uiLastTime - m_pObject->uiLastUpdate; }

    bool HasMoved(uint32_t auiMaxAgeMs) const
    {
        return IsValid() && TimeSinceLastUpdate() >= auiMaxAgeMs && BSNavmeshObstacleData_CheckMoved(m_pObject);
    }
};

struct NavMeshObstacleManager;

void NavMeshObstacleManager_UpdateObstacle(NavMeshObstacleManager* apThis, NiPointer& arObstacle) throw();

struct ObstacleArray
{
    NiPointer* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;

    NiPointer* begin() const { return uiSize == 0 ? 0 : pData; }
    NiPointer* end() const { return uiSize == 0 ? 0 : pData + uiSize; }
};

struct NavMeshObstacleManager
{
    char pad00[0x68];
    ObstacleArray ObstaclesUpdateA;

    void NavMeshObstacleManager_ProcessMovingReferences();
};

void NavMeshObstacleManager::NavMeshObstacleManager_ProcessMovingReferences()
{
    const uint32_t uiMaxAgeMs = (uint32_t)(fObstacleUpdateDeltaWhenMoving_uValue_str * 1000.0f);
    for (NiPointer& spObstacle : ObstaclesUpdateA)
    {
        if (spObstacle.HasMoved(uiMaxAgeMs))
            NavMeshObstacleManager_UpdateObstacle(this, spObstacle);
    }
}
}   // namespace ns_NavMeshObstacleManager_ProcessMovingReferences

// @f4 0x140759ea0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1577
namespace ns_NavMeshObstacleManager_SwapNavmeshes {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ObstacleTaskData
{
    bool ReplaceNavMesh();
};

struct NavMeshObstacleManager
{
    uint8_t unknown000[0x288];
    ObstacleTaskData** tasks;
    uint8_t unknown290[0x8];
    uint32_t count;
    bool SwapNavmeshes();
};

bool NavMeshObstacleManager::SwapNavmeshes()
{
    bool found = false;
    uint32_t count = this->count;
    if (count != 0)
    {
        uint64_t index = 0;
        uint64_t remaining = count;
        uint32_t next = (uint32_t)index + 1;
        do
        {
            ObstacleTaskData* task = tasks[index];
            if (task->ReplaceNavMesh())
                found = next != 0;
            ++index;
        } while (--remaining != 0);
    }
    return found;
}
}   // namespace ns_NavMeshObstacleManager_SwapNavmeshes

// @f4 0x140759f20  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1599
namespace ns_NavMeshObstacleManager_DeleteCurrentTasks {
class ObstacleTaskData
{
public:
    virtual ~ObstacleTaskData();
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t uiIndex) const { return static_cast<T*>(this->data)[uiIndex]; }

    void Clear()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
};

class NavMeshObstacleManager
{
private:
    bool DeleteCurrentTasks();

public:
    uint8_t uiUnknown000;  // meaning unknown
    bool bUpdateAllObstacles;  // 01
    uint16_t uiUnknown002;  // meaning unknown
    uint32_t uiUnknown004;  // meaning unknown
    uint64_t uiUnknown008;  // meaning unknown
    uint64_t uiUnknown010;  // meaning unknown
    uint64_t uiUnknown018;  // meaning unknown
    uint64_t uiUnknown020;  // meaning unknown
    uint64_t uiUnknown028;  // meaning unknown
    uint64_t uiUnknown030;  // meaning unknown
    uint64_t uiUnknown038;  // meaning unknown
    uint64_t uiUnknown040;  // meaning unknown
    uint64_t uiUnknown048;  // meaning unknown
    uint64_t uiUnknown050;  // meaning unknown
    uint64_t uiUnknown058;  // meaning unknown
    uint64_t uiUnknown060;  // meaning unknown
    uint64_t uiUnknown068;  // meaning unknown
    uint64_t uiUnknown070;  // meaning unknown
    uint64_t uiUnknown078;  // meaning unknown
    uint64_t uiUnknown080;  // meaning unknown
    uint64_t uiUnknown088;  // meaning unknown
    uint64_t uiUnknown090;  // meaning unknown
    uint64_t uiUnknown098;  // meaning unknown
    uint64_t uiUnknown0A0;  // meaning unknown
    uint64_t uiUnknown0A8;  // meaning unknown
    uint64_t uiUnknown0B0;  // meaning unknown
    uint64_t uiUnknown0B8;  // meaning unknown
    uint64_t uiUnknown0C0;  // meaning unknown
    uint64_t uiUnknown0C8;  // meaning unknown
    uint64_t uiUnknown0D0;  // meaning unknown
    uint64_t uiUnknown0D8;  // meaning unknown
    uint64_t uiUnknown0E0;  // meaning unknown
    uint64_t uiUnknown0E8;  // meaning unknown
    uint64_t uiUnknown0F0;  // meaning unknown
    uint64_t uiUnknown0F8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    uint64_t uiUnknown110;  // meaning unknown
    uint64_t uiUnknown118;  // meaning unknown
    uint64_t uiUnknown120;  // meaning unknown
    uint64_t uiUnknown128;  // meaning unknown
    uint64_t uiUnknown130;  // meaning unknown
    uint64_t uiUnknown138;  // meaning unknown
    uint64_t uiUnknown140;  // meaning unknown
    uint64_t uiUnknown148;  // meaning unknown
    uint64_t uiUnknown150;  // meaning unknown
    uint64_t uiUnknown158;  // meaning unknown
    uint64_t uiUnknown160;  // meaning unknown
    uint64_t uiUnknown168;  // meaning unknown
    uint64_t uiUnknown170;  // meaning unknown
    uint64_t uiUnknown178;  // meaning unknown
    uint64_t uiUnknown180;  // meaning unknown
    uint64_t uiUnknown188;  // meaning unknown
    uint64_t uiUnknown190;  // meaning unknown
    uint64_t uiUnknown198;  // meaning unknown
    uint64_t uiUnknown1A0;  // meaning unknown
    uint64_t uiUnknown1A8;  // meaning unknown
    uint64_t uiUnknown1B0;  // meaning unknown
    uint64_t uiUnknown1B8;  // meaning unknown
    uint64_t uiUnknown1C0;  // meaning unknown
    uint64_t uiUnknown1C8;  // meaning unknown
    uint64_t uiUnknown1D0;  // meaning unknown
    uint64_t uiUnknown1D8;  // meaning unknown
    uint64_t uiUnknown1E0;  // meaning unknown
    uint64_t uiUnknown1E8;  // meaning unknown
    uint64_t uiUnknown1F0;  // meaning unknown
    uint64_t uiUnknown1F8;  // meaning unknown
    uint64_t uiUnknown200;  // meaning unknown
    uint64_t uiUnknown208;  // meaning unknown
    uint64_t uiUnknown210;  // meaning unknown
    uint64_t uiUnknown218;  // meaning unknown
    uint64_t uiUnknown220;  // meaning unknown
    uint64_t uiUnknown228;  // meaning unknown
    uint64_t uiUnknown230;  // meaning unknown
    uint64_t uiUnknown238;  // meaning unknown
    uint64_t uiUnknown240;  // meaning unknown
    uint64_t uiUnknown248;  // meaning unknown
    uint64_t uiUnknown250;  // meaning unknown
    uint64_t uiUnknown258;  // meaning unknown
    uint64_t uiUnknown260;  // meaning unknown
    uint64_t uiUnknown268;  // meaning unknown
    BSTArray<ObstacleTaskData*, BSTArrayHeapAllocator> BackgroundTasks;  // 270
    BSTArray<ObstacleTaskData*, BSTArrayHeapAllocator> ProcessedTasks;   // 288
};

// src: PC_PDB_2019 0x140759f20
bool NavMeshObstacleManager::DeleteCurrentTasks()
{
    uint32_t uiCount = ProcessedTasks.size;
    for (uint32_t i = 0; i < uiCount; ++i)
        delete ProcessedTasks[i];
    ProcessedTasks.Clear();
    BackgroundTasks.Clear();
    return true;
}
}   // namespace ns_NavMeshObstacleManager_DeleteCurrentTasks

// @f4 0x140759fd0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1883
namespace ns_NavMeshObstacleManager_ProcessOpenDoors {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis() = 0;
  long m_uiRefCount;
  void retain() { _InterlockedIncrement(&m_uiRefCount); }
  void release() {
    long left = _InterlockedDecrement(&m_uiRefCount);
    if (!left)
      DeleteThis();
  }
};
template <class T> struct ObstacleArrayIterator {
  T *current;
  ObstacleArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  ObstacleArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const ObstacleArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T> struct ObstacleArray : BSTArrayHeapAllocator, BSTArrayBase {
  ObstacleArrayIterator<T> begin() const {
    return !size ? 0 : static_cast<T *>(data);
  }
  ObstacleArrayIterator<T> end() const {
    return !size ? 0 : static_cast<T *>(data) + size;
  }
};
struct BSNavmeshInfo;
struct BSNavmeshObstacleData : NiRefObject {
  char objectData[0x118];
  ObstacleArray<BSNavmeshInfo *> meshes;
};
class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
  void *context;
  ObstacleArray<BSNavmeshObstacleData *> obstacles;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  T *operator->() const { return ptr; }
  void assign(T *next) {
    T *old = ptr;
    if (next != old) {
      if (next)
        next->retain();
      ptr = next;
      if (old)
        old->release();
    }
  }
  void reset() {
    if (ptr && !_InterlockedDecrement(&ptr->m_uiRefCount))
      ptr->DeleteThis();
    ptr = 0;
  }
};

template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits;

template <class K, class V, class S> struct BSTScatterTableEntry {
  void construct(K key, const V &value, BSTScatterTableEntry *link) {
    id = key;
    group.ptr = value.ptr;
    BSNavmeshReferenceObstacleArray *p = value.ptr;
    if (p)
      p->retain();
    group.ptr = p;
    next = link;
  }
  K id;
  V group;
  BSTScatterTableEntry *next;
};
typedef BSTScatterTableEntry<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTScatterTableDefaultKVStorage> DoorBucket;
typedef BSTScatterTableTraits<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<DoorBucket>, 8> DoorMapTraits;
extern void BSCRC32_GenerateCRC_2(unsigned *, unsigned, unsigned);
inline unsigned hashDoor(unsigned id) {
  unsigned result;
  BSCRC32_GenerateCRC_2(&result, id, 0);
  return result;
}
template <class Traits> struct BSTScatterTableKernel;
typedef BSTScatterTableKernel<DoorMapTraits> DoorObstacleMap;
extern DoorBucket *BSTScatterTableKernel_GetNewEntry_BSNavmeshReferenceObstacleArray(DoorObstacleMap *);
template <class Traits> struct BSTScatterTableKernel {
  struct NoOpPreviousValueFunctor {};
  template <class F>
  bool SetAt(DoorBucket *entries, unsigned int hash, const unsigned int &key,
             const NiPointer<BSNavmeshReferenceObstacleArray> &value, F &functor);
  unsigned policy, capacity, freeCount, lastFree;
  DoorBucket *end;
  void *allocator;
  DoorBucket *entries;
  bool find(unsigned id, NiPointer<BSNavmeshReferenceObstacleArray> &group) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    DoorBucket *match = 0;
    if (entries) {
      DoorBucket *p = entries + (hash & (capacity - 1));
      if (p && p->next) {
        do {
          if (p->id == id) {
            match = p;
            break;
          }
          p = p->next;
        } while (p && p != end);
      }
    }
    bool found = match != 0;
    if (found)
      group.assign(match->group.ptr);
    return found;
  }
};
struct NavMeshObstacleManager {
  char registry[0x158];
  ObstacleArray<unsigned> queuedOpenDoors;
  ObstacleArray<unsigned> removedDoors;
  void *openDoorPolicy;
  DoorObstacleMap openDoors;
  void *closedDoorPolicy;
  DoorObstacleMap closedDoors;

private:
  void ProcessOpenDoors();
};
enum ObstacleOperation { RemoveObstacle = 0x40 };
struct ObstacleTaskData;
extern ObstacleTaskData *NavMeshObstacleManager_GetTaskForNavMesh(NavMeshObstacleManager *,
                                       BSNavmeshInfo *);
extern void ObstacleTaskData_AddOperation(ObstacleTaskData *, BSNavmeshObstacleData *const &,
                          unsigned);
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(DoorBucket *entries, unsigned int hash,
                                          const unsigned int &key,
                                          const NiPointer<BSNavmeshReferenceObstacleArray> &value,
                                          F &functor) {
  if (entries) {
    DoorBucket *bucket = entries + (hash & (capacity - 1));
    if (!bucket->next) {
      bucket->construct(key, value, end);
      --freeCount;
      return true;
    }
    DoorBucket *entry = bucket;
    do {
      if (entry->id == key) {
        BSNavmeshReferenceObstacleArray *prior = entry->group.ptr;
        BSNavmeshReferenceObstacleArray *add = value.ptr;
        if (prior != add) {
          if (add)
            add->retain();
          entry->group.ptr = add;
          if (prior)
            prior->release();
        }
        return true;
      }
      entry = entry->next;
    } while (entry != end);
    DoorBucket *slot = BSTScatterTableKernel_GetNewEntry_BSNavmeshReferenceObstacleArray(this);
    if (slot) {
      DoorBucket *home = entries + (hashDoor(bucket->id) & (capacity - 1));
      if (bucket == home) {
        slot->construct(key, value, bucket->next);
        bucket->next = slot;
      } else {
        while (home->next != bucket)
          home = home->next;
        memcpy_s(slot, sizeof(*slot), bucket, sizeof(*bucket));
        home->next = slot;
        bucket->construct(key, value, end);
      }
      return true;
    }
    return false;
  }
  return false;
}

extern void BSTScatterTableBase_Rehash_BSNavmeshReferenceObstacleArray(DoorObstacleMap *);
// src: PC_PDB_2019 0x140759fd0
void NavMeshObstacleManager::ProcessOpenDoors() {
  NavMeshObstacleManager *store = this;
  for (auto &&idIt = store->queuedOpenDoors.begin(),
            idEnd = store->queuedOpenDoors.end();
       idIt != idEnd; ++idIt) {
    unsigned doorId = *idIt;
    NiPointer<BSNavmeshReferenceObstacleArray> spArray;
    if (store->closedDoors.find(doorId, spArray)) {
      auto &obstacles = spArray->obstacles;
      for (auto &&obstacle = obstacles.begin(), last = obstacles.end();
           obstacle != last; ++obstacle) {
        BSNavmeshObstacleData *const &obstacleData = *obstacle;
        auto &meshes = obstacleData->meshes;
        for (auto &&mesh = meshes.begin(), meshEnd = meshes.end();
             mesh != meshEnd; ++mesh)
          ObstacleTaskData_AddOperation(NavMeshObstacleManager_GetTaskForNavMesh(store, *mesh), obstacleData,
                        RemoveObstacle);
      }
      {
        unsigned hash;
        BSCRC32_GenerateCRC_2(&hash, doorId, 0);
        if (store->closedDoors.entries) {
          DoorBucket *p = store->closedDoors.entries +
                          (hash & (store->closedDoors.capacity - 1));
          if (p->next) {
            DoorBucket *prev = 0;
            do {
              if (p->id == doorId) {
                DoorBucket *next = p->next;
                if (next == store->closedDoors.end) {
                  if (prev)
                    prev->next = store->closedDoors.end;
                  p->next = 0;
                  if (p->group.ptr)
                    p->group->release();
                } else {
                  p->next = 0;
                  if (p->group.ptr)
                    p->group->release();
                  memcpy_s(p, sizeof(*p), next, sizeof(*next));
                  next->next = 0;
                }
                ++store->closedDoors.freeCount;
                break;
              }
              prev = p;
              p = p->next;
            } while (p != store->closedDoors.end);
          }
        }
      }

      DoorObstacleMap::NoOpPreviousValueFunctor policy;
      const unsigned hash = hashDoor(doorId);

      while (!store->openDoors.SetAt(store->openDoors.entries, hash, doorId, spArray, policy))
        BSTScatterTableBase_Rehash_BSNavmeshReferenceObstacleArray(&store->openDoors);
    }
    spArray.reset();
  }
  if (store->queuedOpenDoors.data)
    store->queuedOpenDoors.size = 0;
}
}   // namespace ns_NavMeshObstacleManager_ProcessOpenDoors

// @f4 0x14075a360  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1911
namespace ns_NavMeshObstacleManager_ProcessClosedDoors {
extern "C" int NavMeshObstacleManager_lambda_3e7442e0_operator_call(void* closure, void* item, bool* remove);
class NavMeshObstacleManager {
    char pad0[0x140];
    void** m_data;
    char pad1[8];
    BSTArrayBase m_array;
public:
    void ProcessClosedDoors();
};
// src: PC_PDB_2019 0x14075a360
void NavMeshObstacleManager::ProcessClosedDoors()
{
    unsigned int changed = 0;
    unsigned int removeSlot = 0;
    BSTArrayBase* array = &m_array;
    void* closure = this;
    void** current;
    if (array->size == 0)
        current = 0;
    else
        current = m_data;
    int result = 1;
    for (;;) {
        unsigned int size = array->size;
        changed |= 1;
        void** end = size == 0 ? (void**)0 : m_data + size;
        bool proceed = current != end && result == 1;
        if (changed & 1) changed &= ~1;
        if (!proceed) break;
        *(bool*)&removeSlot = false;
        result = NavMeshObstacleManager_lambda_3e7442e0_operator_call(&closure, current, (bool*)&removeSlot);
        if (*(bool*)&removeSlot) {
            unsigned int oldSize = array->size;
            unsigned int index = (unsigned int)(current - m_data);
            unsigned int moveCount = 1;
            unsigned int tail = oldSize - index - 1;
            if (tail < moveCount) moveCount = tail;
            array->MoveItems(m_data, index, oldSize - moveCount, moveCount, 8);
            --array->size;
            if (array->size == 0)
                current = 0;
            else
                current = m_data + index;
        } else {
            ++current;
        }
    }
}
}   // namespace ns_NavMeshObstacleManager_ProcessClosedDoors

// @f4 0x14075b1b0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2118
namespace ns_NavMeshObstacleManager_PushTask {
// src: PC_PDB_2019 0x14075b1b0

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class ObstacleTaskData;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t idx = AddUninitialized(functor, Allocator::capacity, sizeof(T));
        if (idx != 0xffffffffu) {
            T* slot = &static_cast<T*>(Allocator::data)[idx];
            if (slot) {
                *slot = item;
            }
        }
        return idx;
    }
    void RemoveItem(const T& item) {
        uint32_t found = 0xffffffffu;
        uint32_t count = BSTArrayBase::size;
        for (uint32_t i = 0; i < count; ++i) {
            if (found != 0xffffffffu) {
                break;
            }
            if (static_cast<T*>(Allocator::data)[i] == item) {
                found = i;
            }
        }
        if (found != 0xffffffffu) {
            Remove(found, 1);
        }
    }
    T& operator[](uint32_t i) { return Allocator::data[i]; }
    void Remove(uint32_t idx, uint32_t count);
};

class BSTaskJobber {
public:
    class Task;
    bool AttachTask(Task* task);
    uint8_t m_unk00[0x88];
};

class ObstacleJobber {
public:
    bool QueueTask(ObstacleTaskData* task);

    uint8_t m_unk00[0x1e8];
    BSTaskJobber m_jobber;
    BSTArray<ObstacleTaskData*, BSTArrayHeapAllocator> m_tasks;
    uint8_t m_unk288[0x2a0 - 0x288];
    BSSpinLock m_lock;
};

bool ObstacleJobber::QueueTask(ObstacleTaskData* apTaskData) {
    m_lock.Lock();
    m_tasks.Add(apTaskData);
    m_lock.Unlock();

    uint32_t tries = 0;
    while (!m_jobber.AttachTask((BSTaskJobber::Task*)apTaskData)) {
        if (++tries >= 100) {
            m_lock.Lock();
            m_tasks.RemoveItem(apTaskData);
            m_lock.Unlock();
            return false;
        }
        Sleep(0);
    }
    return true;
}
}   // namespace ns_NavMeshObstacleManager_PushTask

// @f4 0x14075bca0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:333
namespace ns_NavMeshObstacleManager_RemoveColObjHelper {
class bhkNPCollisionObject;
extern void* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
void NavMeshObstacleManager_RemoveActivationListener(void*, void*);

int NavMeshObstacleManager_RemoveColObjHelper(void* apKey)
{
    NavMeshObstacleManager_RemoveActivationListener(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, apKey);
    return BSContainer::Continue;
}
}   // namespace ns_NavMeshObstacleManager_RemoveColObjHelper

// @f4 0x14075bcd0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:881
namespace ns_NavMeshObstacleManager_RemoveActivationListener {
extern unsigned tls_index;                              // _tls_index
extern "C" __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;  // per-thread physics world lock state

extern "C" void* bhkNPCollisionObject_GetWorld(void* apCollisionObject);                        // bhkNPCollisionObject::GetWorld
extern "C" void hknpBSWorld_markForWrite(void* apWorld);                                   // hknpBSWorld::markForWrite
extern "C" void hknpBSWorld_unmarkForWrite(void* apWorld);                                   // hknpBSWorld::unmarkForWrite
extern "C" void hknpBSWorld_unmarkForRead(void* apWorld);                                   // hknpBSWorld::unmarkForRead
extern "C" void* bhkPhysicsSystem_accessWorld(void* apPhysicsSystem);                           // bhkPhysicsSystem::accessWorld
extern "C" unsigned int* bhkNPCollisionObject_GetBodyId(void* apCollisionObject, unsigned int* auiBodyId);
extern "C" void* hknpWorld_getEventSignal_hknpBodyId(void* apPhysicsWorld, unsigned int aeEventType, unsigned int auiBodyId);
extern "C" unsigned int BSCRC32_GenerateCRC_uint64(unsigned int* auiHash, const void* apData, unsigned int auiStart);
extern "C" __declspec(dllimport) int memcpy_s(void* apDestination, size_t auiDestinationSize,
                                              const void* apSource, size_t auiCount);


struct hknpBSWorld
{
    unsigned char pad00[0x01];
};

struct hknpWorld
{
    unsigned char pad00[0x01];
};

struct ScatterEntry  // one node of the manager's pointer set  // src: PDB 1.10.155
{
    const bhkNPCollisionObject* pKey;                          // +0x00
    ScatterEntry* pNext;                                       // +0x08
};

struct ScatterSet  // src: PDB 1.10.155
{
    unsigned char pad00[0x04];
    unsigned int m_uiSize;                                     // +0x04, entry count
    unsigned int m_uiFree;                                     // +0x08, freed entries
    unsigned char pad0C[0x04];
    ScatterEntry* m_pTerminator;                               // +0x10
    unsigned char pad18[0x08];
    ScatterEntry* m_pTable;                                    // +0x20
};

struct NavMeshObstacleManager  // src: PDB 1.10.155
{
    unsigned char pad00[0xe8];
    ScatterSet RemoveSignalSet;                                // +0xe8
    void RemoveActivationListener(bhkNPCollisionObject* apCollisionObject);
};

// A member-function pointer of the listener: the entry point and its this-adjustor.  // src: PDB 1.10.155
struct EventHandler
{
    void* pfn;                                                 // +0x00
    unsigned int adjustor;                                     // +0x08
};

extern "C" void NavMeshObstacleManager_onBodyDeactivatedEvent(const void* apInput, const void* apEvent);  // onBodyDeactivatedEvent
extern "C" void hkSignal2_unsubscribe_NavMeshObstacleManager(void* apSignal, unsigned char* apbRemoved, NavMeshObstacleManager* apListener,
                              EventHandler aMethod);          // hkSignal2::unsubscribe

// NavMeshObstacleManager::RemoveActivationListener: stops listening for the body's activation signal and
// drops the collision object from the pending-removal set.  // src: PDB 1.10.155
void NavMeshObstacleManager::RemoveActivationListener(bhkNPCollisionObject* apCollisionObject)
{
    hknpBSWorld* pWorld = (hknpBSWorld*)bhkNPCollisionObject_GetWorld(apCollisionObject);
    int unlockMode = 1;
    if (bhkAutoWorldMark_UseEmptyMarks == 0)
    {
        if (pWorld != nullptr)
            hknpBSWorld_markForWrite(pWorld);
    }
    else
    {
        pWorld = nullptr;
        unlockMode = 2;
    }

    hknpWorld* pPhysicsWorld = (hknpWorld*)bhkPhysicsSystem_accessWorld(apCollisionObject->spSystem);
    if (pPhysicsWorld != nullptr)
    {
        unsigned int uiBodyId;
        unsigned int* pBodyId = bhkNPCollisionObject_GetBodyId(apCollisionObject, &uiBodyId);
        void* pSignal = hknpWorld_getEventSignal_hknpBodyId(pPhysicsWorld, hknpEventType::BODY_ACTIVATION, *pBodyId);

        unsigned int uiRemoved;
        EventHandler method;
        method.adjustor = 0;
        method.pfn = NavMeshObstacleManager_onBodyDeactivatedEvent;
        hkSignal2_unsubscribe_NavMeshObstacleManager(pSignal, (unsigned char*)&uiRemoved, this, method);
        BSCRC32_GenerateCRC_uint64(&uiRemoved, apCollisionObject, 0);

        ScatterSet* pSet = &RemoveSignalSet;
        ScatterEntry* pTable = pSet->m_pTable;
        if (pTable != nullptr)
        {
            ScatterEntry* pEntry = &pTable[uiRemoved & (pSet->m_uiSize - 1)];
            if (pEntry->pNext != nullptr)
            {
                ScatterEntry* pPrev = nullptr;
            checkEntry:
                if (pEntry->pKey == apCollisionObject)
                    goto foundEntry;
                pPrev = pEntry;
                pEntry = pEntry->pNext;
                if (pEntry != pSet->m_pTerminator)
                    goto checkEntry;
                goto unlock;

            foundEntry:
                ScatterEntry* pNext = pEntry->pNext;
                if (pNext == pSet->m_pTerminator)
                {
                    if (pPrev != nullptr)
                        pPrev->pNext = pSet->m_pTerminator;
                    pEntry->pNext = nullptr;
                }
                else
                {
                    pEntry->pNext = nullptr;
                    memcpy_s(pEntry, sizeof(ScatterEntry), pNext, sizeof(ScatterEntry));
                    pNext->pNext = nullptr;
                }
                ++pSet->m_uiFree;
            }
        }
    }

unlock:
    if (pWorld != nullptr)
    {
        if (unlockMode == 0)
        {
            hknpBSWorld_unmarkForRead(pWorld);
            return;
        }
        hknpBSWorld_unmarkForWrite(pWorld);
    }
}
}   // namespace ns_NavMeshObstacleManager_RemoveActivationListener

// @f4 0x14075be70  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:282
namespace ns_NavMeshObstacleManager_onBodyDeactivatedEvent {
class NavMeshObstacleManager;
extern "C" void* bhkNPCollisionObject_Getbhk_hknpBSWorld(void* self, void* key);
extern "C" void NavMeshObstacleManager_AddObstacleToUpdateList(void* self, void* ptr);
extern "C" void NavMeshObstacleManager_RemoveObstacleFromUpdateList(void* self, void* ptr);

extern "C" void NavMeshObstacleManager_onBodyDeactivatedEvent(NavMeshObstacleManager* self, const hknpEventHandlerInput* input, uint8_t* eventIn)
{
    void* result = bhkNPCollisionObject_Getbhk_hknpBSWorld(input->m_world, eventIn + 8);
    if (result != nullptr) {
        if (eventIn[0xc] != 0) {
            NavMeshObstacleManager_AddObstacleToUpdateList(self, result);
        } else {
            NavMeshObstacleManager_RemoveObstacleFromUpdateList(self, result);
        }
    }
}
}   // namespace ns_NavMeshObstacleManager_onBodyDeactivatedEvent

// @f4 0x14075bed0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:294
namespace ns_NavMeshObstacleManager_onBodyRemovedSignal {
// src: PC_PDB_2019 0x14075bed0
class hknpWorld;
class hknpBSWorld;

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 aData, unsigned int auiSeed);
}

struct Entry
{
    const bhkNPCollisionObject* key;
    Entry* pNext;
};

struct Set
{
    unsigned int pad00;
    unsigned int uiCapacity;        // +0x04
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;     // +0x10
    void* pad18;
    Entry* pTable;        // +0x20

    __forceinline bool Contains(const bhkNPCollisionObject* apKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)apKey, 0);
        if (!pTable)
            return false;
        Entry* pEntry = &pTable[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext)
            return false;
        do
        {
            if (pEntry->key == apKey)
                return true;
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return false;
    }
};

class NavMeshObstacleManager
{
public:
    void onBodyRemovedSignal(hknpWorld* world, hknpBodyId bodyId);
private:
    void OnLostCollisionObject(const bhkNPCollisionObject* apObject);
public:
    char pad00[0xe8];
    Set kCollisionObjects; // +0xe8
};

extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager; // NavMeshObstacleManager::pinstanceS

void NavMeshObstacleManager::onBodyRemovedSignal(hknpWorld* world, hknpBodyId bodyId)
{
    bhkNPCollisionObject* pObject = bhkNPCollisionObject::Getbhk((const hknpBSWorld*)world, bodyId);
    if (pObject && kCollisionObjects.Contains(pObject))
        BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->OnLostCollisionObject(pObject);
}
}   // namespace ns_NavMeshObstacleManager_onBodyRemovedSignal

// @f4 0x14075ce50  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1125
namespace ns_NavMeshObstacleManager_UpdateObstacleActiveStatus {
// src: PC_PDB_2019 0x14075ce50


struct hkVector4f
{
    __m128 m_quad;

    hkVector4f operator-(const hkVector4f& akOther) const
    {
        hkVector4f kResult;
        kResult.m_quad = _mm_sub_ps(m_quad, akOther.m_quad);
        return kResult;
    }
};


struct hkAabb
{
    hkVector4f m_min;      // +0x00
    hkVector4f m_max;      // +0x10
};

class BSNavmeshObstacleData
{
public:
    void* m_vtable;                            // +0x000
    uint32_t m_refCount;                       // +0x008
    uint32_t m_unk00C;                         // +0x00C
    bhkNPCollisionObject* m_pCollisionObject;  // +0x010
    uint64_t m_unk018;                         // +0x018
    hkVector4f m_position;                     // +0x020
    hkVector4f m_rotation;                     // +0x030
    NiMatrix3 m_matrix40;                      // +0x040
    NiMatrix3 m_matrix70;                      // +0x070
    hkVector4f m_unk0A0;                       // +0x0A0
    hkVector4f m_unk0B0;                       // +0x0B0
    hkAabb m_localAabb;                        // +0x0C0
    hkAabb m_worldAabb;                        // +0x0E0
    uint64_t m_unk100;                         // +0x100
    uint64_t m_unk108;                         // +0x108
    uint64_t m_unk110;                         // +0x110
    uint32_t m_unk118;                         // +0x118
    float m_unk11C;                            // +0x11C
    bool m_bActive;                            // +0x120
};


class NavMeshObstacleManager
{
private:
    static void UpdateObstacleActiveStatus(NiPointer<BSNavmeshObstacleData>& aspObstacle);
};

extern float fObstacleManagerMinHeightS_uValue_str;
extern float fObstacleManagerMinWidthS_uValue_str;

void NavMeshObstacleManager::UpdateObstacleActiveStatus(NiPointer<BSNavmeshObstacleData>& aspObstacle)
{
    BSNavmeshObstacleData* pObstacle = aspObstacle;
    const float fMinHeight = fObstacleManagerMinHeightS_uValue_str;
    const float fMinWidth = fObstacleManagerMinWidthS_uValue_str;
    hkVector4f kSize = pObstacle->m_worldAabb.m_max - pObstacle->m_worldAabb.m_min;

    if (kSize.m_quad.m128_f32[2] >= fMinHeight * 2.0f
        || (kSize.m_quad.m128_f32[2] >= fMinHeight
            && (kSize.m_quad.m128_f32[0] >= fMinWidth || kSize.m_quad.m128_f32[1] >= fMinWidth)))
    {
        pObstacle->m_bActive = true;
    }
    else
    {
        pObstacle->m_bActive = false;
    }
}
}   // namespace ns_NavMeshObstacleManager_UpdateObstacleActiveStatus

// @f4 0x14075ced0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:899
namespace ns_NavMeshObstacleManager_FindFirstObstacleFor3D {
struct BSNavmeshObstacleData {
    uint8_t unk00[0x10];
    bhkNPCollisionObject* pColObj;
    uint8_t unk18[0x10a];
    uint8_t bExternallyControlled;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_ba8eb634(void* context, void** slot);

bool NavMeshObstacleManager_FindFirstObstacleFor3D(NiAVObject* ap3D, BSNavmeshObstacleData& target)
{
    void* slot = &target;
    BSVisit_TraverseScenegraphNPCollision_lambda_ba8eb634(ap3D, &slot);
    if (target.pColObj != 0 || target.bExternallyControlled != 0)
        return true;
    return false;
}
}   // namespace ns_NavMeshObstacleManager_FindFirstObstacleFor3D

// @f4 0x14075cf30  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2235
namespace ns_NavMeshObstacleManager_CheckTasks {

extern uint8_t ValidateTask;
void BSTScatterTableBase_ForEachImpl_BSNavmeshReferenceObstacleArray_ForEachResult(ScatterTable* table, const void* callback);

struct TES {
    uint64_t unk00;
};

struct TESWorldSpace;
struct Object2;

struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint8_t flag40;
    uint8_t unk41[0x87];
    TESWorldSpace* pWorldSpace;

    void TESObjectCELL_GetDataXandY(int16_t* x, int16_t* y);
    Object2* TESObjectCELL_GetNavMeshArray();
};

struct TESWorldSpace {
    uint64_t unk00;
    TESObjectCELL* TESWorldSpace_GetCellFromKey(uint32_t key);
};

extern TES* tes_2;
TESObjectCELL* TES_GetCurrentCell(TES* tes);

struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct Task {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t kind;
    uint32_t unk14;
    NiRefObject* target;
};

struct NavMesh {
    virtual void unk00(uint32_t flags);
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long uiRefCount;
    uint8_t unk34[0xf4];
    Task** Obstacles_pBuffer;
    uint64_t unk130;
    uint32_t Obstacles_iSize;
};

struct Object2 {
    NavMesh** items;
    uint64_t unk08;
    uint32_t count;
};

struct Object3 {
    uint64_t unk00;
};

extern Object3 NavMeshArray_ArrayAccessLock;
void BSReadWriteLock_LockForRead(Object3* lock);
void BSReadWriteLock_UnlockRead(Object3* lock);

struct NavMeshObstacleManager {
    uint64_t unk00;
    uint64_t unk08;
    ScatterTable table;
    void CheckTasks();
};

void NavMeshObstacleManager::CheckTasks()
{
    BSTScatterTableBase_ForEachImpl_BSNavmeshReferenceObstacleArray_ForEachResult(&table, &ValidateTask);

    int16_t icellx;
    int16_t icelly;
    TESObjectCELL* cell = TES_GetCurrentCell(tes_2);
    cell->TESObjectCELL_GetDataXandY(&icellx, &icelly);
    int16_t x = icellx;
    int16_t y = icelly;

    TESObjectCELL* current = TES_GetCurrentCell(tes_2);
    if ((current->flag40 & 1) != 0)
        return;
    TESWorldSpace* world = current->pWorldSpace;
    if (!world)
        return;

    for (int16_t cx = static_cast<int16_t>(x - 1); cx <= x + 1; ++cx)
    {
        for (int16_t cy = static_cast<int16_t>(y - 1); cy <= y + 1; ++cy)
        {
            uint32_t key = (static_cast<uint32_t>(cx) << 16) | static_cast<uint16_t>(cy);
            TESObjectCELL* targetCell = world->TESWorldSpace_GetCellFromKey(key);
            if (!targetCell)
                continue;
            Object2* nav = targetCell->TESObjectCELL_GetNavMeshArray();
            if (!nav)
                continue;
            for (uint32_t i = 0; i < nav->count; ++i)
            {
                BSReadWriteLock_LockForRead(&NavMeshArray_ArrayAccessLock);
                NavMesh* obstacle;
                if (i >= nav->count)
                    obstacle = 0;
                else
                {
                    obstacle = nav->items[i];
                    if (obstacle)
                        _InterlockedIncrement(&obstacle->uiRefCount);
                }
                BSReadWriteLock_UnlockRead(&NavMeshArray_ArrayAccessLock);

                for (uint32_t t = 0; t < obstacle->Obstacles_iSize; ++t)
                {
                    Task* task = obstacle->Obstacles_pBuffer[t];
                    if (task->kind == 1 && task->target)
                    {
                        NiRefObject* ref = task->target;
                        _InterlockedIncrement(&ref->m_uiRefCount);
                        long refRemaining = _InterlockedDecrement(&ref->m_uiRefCount);
                        if (refRemaining == 0)
                            ref->DeleteThis();
                    }
                }
                long obstacleRemaining = _InterlockedDecrement(&obstacle->uiRefCount);
                if (obstacleRemaining == 0)
                    obstacle->unk00(1);
            }
        }
    }
}
}   // namespace ns_NavMeshObstacleManager_CheckTasks

// @f4 0x14075d160  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2286
namespace ns_NavMeshObstacleManager_CheckNavMeshesVersusObstacle {
class NavMeshObstacleManager;
// A reference-counted object: the count at +0x08, the release slot at +0x08.
// src: reasoned name
class NiRefObject {
public:
    virtual void slot0();     // +0x00
    virtual void DeleteThis();     // +0x08
    long m_uiRefCount;         // +0x08
};

// Takes a temporary reference for the length of the scope.  src: reasoned name
class ObjectPtr {
public:
    ObjectPtr(NiRefObject* pObject) : m_pObject(pObject)
    {
        if (m_pObject != NULL)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }

    ~ObjectPtr()
    {
        if (m_pObject != NULL &&
            _InterlockedDecrement(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis();
    }

    NiRefObject* m_pObject;
};

// One queued element: the kind at +0x10 and the object at +0x18.
// src: reasoned name
struct Element {
    uint8_t m_pad00[0x10];
    uint32_t m_ui10;       // +0x10
    uint8_t m_pad14[0x04];
    NiRefObject* m_pObject18; // +0x18
};

// The owner of the element array.  src: reasoned name
struct Holder {
    uint8_t m_pad000[0x128];
    Element** m_ppElements128;  // +0x128
    uint8_t m_pad130[0x08];
    uint32_t m_uiCount138;      // +0x138
};

// Drops the temporary reference of every queued element of the given kind.
// src: reasoned name
void NavMeshObstacleManager_CheckNavMeshesVersusObstacle(NavMeshObstacleManager* unused, Holder** apNavMesh)
{
    for (uint32_t i = 0; i < (*apNavMesh)->m_uiCount138; ++i)
    {
        Element* pElement = (*apNavMesh)->m_ppElements128[i];
        if (pElement->m_ui10 == 1)
        {
            NiRefObject* pObject = pElement->m_pObject18;
            if (pObject != NULL)
            {
                ObjectPtr reference(pObject);
            }
        }
    }
}
}   // namespace ns_NavMeshObstacleManager_CheckNavMeshesVersusObstacle

// @f4 0x14075d1d0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2414
namespace ns_NavMeshObstacleManagerAutoLock_ctor {
struct NavMeshObstacleManagerAutoLock;
extern unsigned char UpdateLock[];
void BSReadWriteLock_LockForRead(void*);

void* NavMeshObstacleManagerAutoLock_ctor(NavMeshObstacleManagerAutoLock* apArg1)
{
    BSReadWriteLock_LockForRead(UpdateLock);
    return apArg1;
}
}   // namespace ns_NavMeshObstacleManagerAutoLock_ctor

// @f4 0x14075d200  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2420
namespace ns_NavMeshObstacleManagerAutoLock_dtor {
extern uint8_t UpdateLock;
void* BSReadWriteLock_UnlockRead(void*);

void* NavMeshObstacleManagerAutoLock_dtor(void) {
    return BSReadWriteLock_UnlockRead(&UpdateLock);
}
}   // namespace ns_NavMeshObstacleManagerAutoLock_dtor

// @f4 0x14075d220  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:125
namespace ns_GetCurrentOrPendingNavmeshAndTask {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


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

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }


private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMap<K, V, BSTDefaultScatterTable> {
};

class BSNavmesh {
public:
    virtual void DeleteThis(unsigned int flags);
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    void Reset()
    {
        T* old = pPtr;
        if (old) {
            pPtr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
    }

    T* pPtr;
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh) const;

    unsigned int GetID() const { return NavMeshID; }

    unsigned int NavMeshID;
};

class ObstacleTaskData {
public:
    bool GetNewNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh);
};

namespace {

// src: PC_PDB_2019 0x14075d220
bool GetCurrentOrPendingNavmeshAndTask(BSNavmeshInfo* apNavmeshInfo, BSTScrapHashMap<unsigned int, ObstacleTaskData*>& arMeshToTaskMap, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspOutNavmesh, ObstacleTaskData*& arpOutTask)
{
    arspOutNavmesh.Reset();
    arpOutTask = 0;
    unsigned int id = apNavmeshInfo->NavMeshID;
    if (arMeshToTaskMap.GetAt(id, arpOutTask) && arpOutTask)
        arpOutTask->GetNewNavMesh(arspOutNavmesh);
    else
        apNavmeshInfo->GetNavMesh(arspOutNavmesh);
    return arspOutNavmesh.pPtr != 0;
}

}
}   // namespace ns_GetCurrentOrPendingNavmeshAndTask

// @f4 0x14075d310  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:144
namespace ns_HasNavmmeshObstacleCollider_Recursive {
class NiNode;
class NiTimeController;
struct NiRTTI;

// src: RTTI for the scene graph smart pointer.
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void ReservedVirtual();
    virtual NiNode* IsNode();
};

class NiObjectNET : public NiObject {
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraData* m_pkExtraData;
};


// src: PC_PDB_2019 0x14075d310
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

// src: RTTI for the scene graph child array and its allocator.
template <class T>
class NiTNewInterface;

template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    uint16_t GetSize() const { return m_usSize; }
    const T& GetAt(uint32_t index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

// src: Modding community child array layout.
class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

// src: Reasoned name for the packed collision filter.
class CFilter {
public:
    uint32_t GetLayer() const { return filterInfo & 0x7f; }

private:
    uint32_t filterInfo;
};

// src: PC_PDB_2019 0x141d7f370
class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* object);
    CFilter GetCollisionFilterInfo() const; // src: PC_PDB_2019 0x141d80640
};

class TESDescription {
public:
    virtual ~TESDescription();

    uint32_t fileOffset;
    uint32_t stringID;
};

// src: Modding community collision layer form layout.
class BGSCollisionLayer : public TESForm, public TESDescription {
public:
    static const BGSCollisionLayer* GetCollisionLayerFromIndex(uint32_t index); // src: PC_PDB_2019 0x1404a7310

    const char* layerName;
    uint32_t layerIndex;
    uint32_t debugColor;
    uint32_t isTrigger : 1;
    uint32_t isSensor : 1;
    uint32_t isNavmeshObstacle : 1;

    bool IsNavmeshObstacle() const { return isNavmeshObstacle != 0; }
};

namespace {

// src: PC_PDB_2019 0x14075d310
bool HasNavmmeshObstacleCollider_Recursive(NiAVObject* const ap3D)
{
    bool found = false;
    bhkNPCollisionObject* collision = bhkNPCollisionObject::GetbhkNPCollisionObject(ap3D);
    if (collision) {
        const BGSCollisionLayer* layer =
            BGSCollisionLayer::GetCollisionLayerFromIndex(collision->GetCollisionFilterInfo().GetLayer());
        if (layer && layer->IsNavmeshObstacle()) {
            found = true;
        }
    }

    if (!found && ap3D) {
        NiNode* node = ap3D->IsNode();
        if (node) {
            // src: Reasoned values from child visitation.
            enum class VisitResult { Stop, Continue };
            VisitResult visitResult = VisitResult::Continue;
            for (uint32_t index = 0; visitResult == VisitResult::Continue && index < node->m_kChildren.GetSize();
                 ++index) {
                const NiPointer<NiAVObject>& child = node->m_kChildren.GetAt(index);
                if (child) {
                    found = HasNavmmeshObstacleCollider_Recursive(child);
                    visitResult = found ? VisitResult::Stop : VisitResult::Continue;
                }
            }
        }
    }

    return found;
}

} // namespace
}   // namespace ns_HasNavmmeshObstacleCollider_Recursive

// @f4 0x14075d3f0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:163
namespace ns_NavMeshObstacleManager_lambda_64e5c9ff_operator_call {
// Target of this unit.  src: address in the executable (placeholder name, Q9).
bool HasNavmmeshObstacleCollider_Recursive_NiAVObject(void* obj);

// NavMeshObstacleManager_lambda_64e5c9ff_operator_call: evaluate the object, cache the boolean result through the
// out-pointer, and report whether the cached value is false.
bool NavMeshObstacleManager_lambda_64e5c9ff_operator_call(bool** out, void* apObject)
{
    bool result = HasNavmmeshObstacleCollider_Recursive_NiAVObject(apObject);
    **out = result;
    return **out == false;
}
}   // namespace ns_NavMeshObstacleManager_lambda_64e5c9ff_operator_call

// @f4 0x14075d420  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:191
namespace ns_GetCellListForObstacle {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// src: PC_PDB_2019 (class NiPoint3)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float x;
    float y;
    float z;
};

class TESWorldSpace;

// A cell; only the fields used here.  src: PC_PDB_2019 (TESObjectCELL layout: cCellState at 0x44)
class TESFileArray;
class TESObjectCELL {
public:
    TESWorldSpace* GetWorldSpace() const;

    void* vtable;
    TESFileArray* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
    void* unk20;
    void* strFullName_StringData_pData;
    uint64_t GrassCreateLock;
    uint64_t GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
};

// src: f4decomp_symbols.json
class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(uint32_t aiKey) const;
};

// src: f4decomp_symbols.json
class TES {
public:
    TESObjectCELL* GetCurrentCell();
};

extern TES* tes_2;

// src: f4decomp_symbols.json
class BSPathing {
public:
    bool DoAABBsOverlap(const NiPoint3& arMinA, const NiPoint3& arMaxA, const NiPoint3& arMinB, const NiPoint3& arMaxB) const;
};

extern BSPathing* BSTSingletonSDMBase_pinstanceS_Pathing;

// The width of an exterior cell, 4096 units.
extern float CELL_WIDTH_FLOAT;

// A BSScrapArray<TESObjectCELL*>.
class Unknown_CellArray {
public:
    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// A NiPoint3 padded to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class NiPoint3A : public NiPoint3 {
public:
    float w;
};


// An obstacle on the navmeshes; only the fields up to the bounds.  src: PC_PDB_2019 BSNavmeshObstacleData
class BSNavmeshObstacleData : public NiRefObject {
public:
    bhkNPCollisionObject* pColObj;
    BSNavmeshObstacleCoverData* spCoverData;
    NiPoint3A Center;
    hkQuaternionf hkRot;
    NiMatrix3 OriginalOrientation;
    NiMatrix3 Orientation;
    NiPoint3A OriginalMin;
    NiPoint3A OriginalMax;
    NiPoint3A BoxMin;
    NiPoint3A BoxMax;
    NiPoint3A aabbMin;
    NiPoint3A aabbMax;
};

// A NiPointer<BSNavmeshObstacleData>.
class Unknown_ObstaclePtr {
public:
    BSNavmeshObstacleData* operator->() const { return object; }

    BSNavmeshObstacleData* object;
};

// The largest whole number not above afValue.
inline float Floor(float afValue)
{
    float fResult = static_cast<float>(static_cast<int32_t>(afValue));
    if (!(afValue - fResult >= 0.0f)) {
        fResult -= 1.0f;
    }
    return fResult;
}

// The key of the exterior cell at grid position (aX, aY).
inline uint32_t CellKey(int16_t aX, int16_t aY)
{
    return (aX << 16) | static_cast<uint16_t>(aY);
}

// (anonymous namespace)::GetCellListForObstacle: the current cell when it is an interior; otherwise the attached
// cells of the 3x3 block around the obstacle whose bounds overlap the obstacle's.  src: PC_PDB_2019 0x14075d420
void GetCellListForObstacle(const Unknown_ObstaclePtr& apData, Unknown_CellArray& arReturnCellArray)
{
    TESObjectCELL* pCurrentCell = tes_2->GetCurrentCell();
    if (pCurrentCell) {
        if (pCurrentCell->sCellFlags & 1) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &arReturnCellArray.allocator;
            uint32_t index = arReturnCellArray.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arReturnCellArray.allocator.capacity, sizeof(TESObjectCELL*));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                TESObjectCELL** slot = static_cast<TESObjectCELL**>(arReturnCellArray.allocator.data) + index;
                if (slot) {
                    *slot = pCurrentCell;
                }
            }
        } else {
            int32_t iCellX = static_cast<int32_t>(Floor(apData->Center.x)) >> 12;
            int32_t iCellY = static_cast<int32_t>(Floor(apData->Center.y)) >> 12;
            for (int32_t x = iCellX - 1; x <= iCellX + 1; ++x) {
                for (int32_t y = iCellY - 1; y <= iCellY + 1; ++y) {
                    TESWorldSpace* pWorld = pCurrentCell->GetWorldSpace();
                    TESObjectCELL* pCell = pWorld->GetCellFromKey(CellKey(static_cast<int16_t>(x), static_cast<int16_t>(y)));
                    if (pCell && pCell->cCellState == 8) {
                        NiPoint3 gridcellMin(static_cast<float>(x << 12), static_cast<float>(y << 12), -FLT_MAX);
                        NiPoint3 gridcellMax(CELL_WIDTH_FLOAT + gridcellMin.x, CELL_WIDTH_FLOAT + gridcellMin.y, FLT_MAX);
                        if (BSTSingletonSDMBase_pinstanceS_Pathing->DoAABBsOverlap(gridcellMin, gridcellMax, apData->aabbMin, apData->aabbMax)) {
                            Unknown_Functor functor;
                            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                            functor.allocator = &arReturnCellArray.allocator;
                            uint32_t index = arReturnCellArray.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arReturnCellArray.allocator.capacity, sizeof(TESObjectCELL*));
                            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                            if (index != 0xffffffff) {
                                TESObjectCELL** slot = static_cast<TESObjectCELL**>(arReturnCellArray.allocator.data) + index;
                                if (slot) {
                                    *slot = pCell;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_GetCellListForObstacle

// @f4 0x14075d910  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:901
namespace ns_NavMeshObstacleManager_lambda_ba8eb634_operator_call {
// <lambda_ba8eb63499612935aea6af78ca4414e6>::operator()
// src: PC_PDB_2019 0x14075d910
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class CFilter
{
public:
    CFilter() {}
    unsigned int uiFilter;
    unsigned int GetLayer() const { return uiFilter & 0x7f; }
};

class BGSCollisionLayer
{
public:
    static const BGSCollisionLayer* GetCollisionLayerFromIndex(unsigned int auiIndex);
    char pad[0x40];
    unsigned int uiFlags; // +0x40
    bool IsBit2() const { return (uiFlags >> 2) & 1; }
};

class bhkNPCollisionObject
{
public:
    virtual ~bhkNPCollisionObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    CFilter GetCollisionFilterInfo() const;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() { if (_InterlockedDecrement(&m_uiRefCount) == 0) DeleteThis(); }
};


class BSNavmeshObstacleData
{
public:
    char pad00[0x10];
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +0x10
    char pad18[0x100];
    unsigned int iIndex; // +0x118
    float fScale;    // +0x11c
    char pad120[2];
    bool bForce;     // +0x122
};

class NavMeshObstacleManager
{
    friend struct Lambda;
private:
    static bool UpdateObstacleData(BSNavmeshObstacleData* apData);
};

struct Lambda
{
    BSNavmeshObstacleData* pData;
    BSContainer::ForEachResult operator()(bhkNPCollisionObject* apObject) const;
};

BSContainer::ForEachResult Lambda::operator()(bhkNPCollisionObject* apObject) const
{
    const BGSCollisionLayer* pLayer = BGSCollisionLayer::GetCollisionLayerFromIndex(apObject->GetCollisionFilterInfo().GetLayer());
    if ((pLayer && pLayer->IsBit2()) || pData->bForce)
    {
        pData->iIndex = 0xffffffff;
        pData->fScale = 1.0f;
        pData->spCollisionObject = apObject;
        NavMeshObstacleManager::UpdateObstacleData(pData);
        return BSContainer::kContinue;
    }
    return BSContainer::kStop;
}
}   // namespace ns_NavMeshObstacleManager_lambda_ba8eb634_operator_call

// @f4 0x14075d9f0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1217
namespace ns_NavMeshObstacleManager_lambda_5ce1cbf0_operator_call {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return Unknown_Iterator<T>(first);
    }
    Unknown_Iterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return Unknown_Iterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t i = 0;
        uint32_t index = (uint32_t)-1;
        for (; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Free()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};


// src: f4decomp_symbols.json
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    // BSNavmesh::QNavmeshInfo.  src: PC_PDB_2019 0x1424acdf0
    BSNavmeshInfo* QNavmeshInfo();
};

// The form part of a navmesh.  src: PC_PDB_2019 (TESForm layout)
class Unknown_Form {
public:
    virtual ~Unknown_Form();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
    uint64_t unk20;
};

// A NavMesh: a form whose navmesh part, at 0x28, holds the reference count.
class NavMesh : public Unknown_Form {
public:
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            delete this;
        }
    }

    BSNavmesh navmesh;
    uint32_t uiRefCount;
};

// A BSTSmartPointer<NavMesh>.
class Unknown_NavMeshPtr {
public:
    ~Unknown_NavMeshPtr()
    {
        NavMesh* pObject = object;
        if (pObject) {
            pObject->DecRef();
        }
    }
    NavMesh* operator->() const { return object; }

    NavMesh* object;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSScrapArray<BSTSmartPointer<NavMesh> >.
class Unknown_NavMeshList {
public:
    Unknown_Iterator<Unknown_NavMeshPtr> begin()
    {
        Unknown_NavMeshPtr* first = nullptr;
        if (base.size) {
            first = static_cast<Unknown_NavMeshPtr*>(allocator.data);
        }
        return Unknown_Iterator<Unknown_NavMeshPtr>(first);
    }
    Unknown_Iterator<Unknown_NavMeshPtr> end()
    {
        Unknown_NavMeshPtr* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_NavMeshPtr*>(allocator.data) + base.size;
        }
        return Unknown_Iterator<Unknown_NavMeshPtr>(last);
    }

    void Clear()
    {
        if (allocator.data) {
            Unknown_NavMeshPtr* item = static_cast<Unknown_NavMeshPtr*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~Unknown_NavMeshPtr();
                ++item;
            }
            base.size = 0;
        }
    }

    Unknown_ScrapAllocator allocator;
    BSTArrayBase base;
};


// An obstacle on the navmeshes.  src: PC_PDB_2019 BSNavmeshObstacleData
class BSNavmeshObstacleData : public NiRefObject {
public:
    bhkNPCollisionObject* pColObj;
    BSNavmeshObstacleCoverData* spCoverData;
    NiPoint3A Center;
    hkQuaternionf hkRot;
    NiMatrix3 OriginalOrientation;
    NiMatrix3 Orientation;
    NiPoint3A OriginalMin;
    NiPoint3A OriginalMax;
    NiPoint3A BoxMin;
    NiPoint3A BoxMax;
    NiPoint3A aabbMin;
    NiPoint3A aabbMax;
    NiPoint3A Rotation;
    uint64_t iLastUpdateTime;
    uint32_t SourceFormID;
    float SourceScale;
    bool bActive;
    bool bExterior;
    bool bExternallyControlled;
    Unknown_Array<BSNavmeshInfo*> Navmeshes;
    BSDynamicTriShape* sp3DNode;
};

// src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The obstacles placed by one reference.  src: PC_PDB_2019 BSNavmeshReferenceObstacleArray
class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint32_t SourceFormID;
    float SourceScale;
    Unknown_Array<NiPointer<BSNavmeshObstacleData> > Obstacles;
};

// src: PC_PDB_2019 OBSTACLE_TASK_TYPE (the enumerator names are descriptive, not the real ones)
enum OBSTACLE_TASK_TYPE {
    OBSTACLE_TASK_ENTER_NAVMESH = 0x30,
    OBSTACLE_TASK_LEAVE_NAVMESH = 0x40
};

// src: f4decomp_symbols.json
class ObstacleTaskData {
public:
    bool AddOperation(const NiPointer<BSNavmeshObstacleData>& aspObstacle, OBSTACLE_TASK_TYPE aeType);
};

// (anonymous namespace)::GetNavMeshListForObstacle.  src: PC_PDB_2019 0x14075d6b0
bool GetNavMeshListForObstacle(const NiPointer<BSNavmeshObstacleData>& apData, Unknown_NavMeshList& arReturnNavMeshArray);

// src: PC_PDB_2019 NavMeshObstacleManager
class NavMeshObstacleManager {
private:
    ObstacleTaskData* GetTaskForNavMesh(BSNavmeshInfo* apInfo);
    static bool UpdateObstacleData(BSNavmeshObstacleData* apData);

public:
    // What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum Unknown_Result {
        kUnknown_Stop = 0,
        kUnknown_Continue = 1
    };

    // The lambda that moves every obstacle of a reference onto the navmeshes it now overlaps.
    struct Unknown_Lambda {
        // src: PC_PDB_2019 0x14075d9f0
        Unknown_Result NavMeshObstacleManager_lambda_5ce1cbf0_operator_call(const uint32_t& __formal, NiPointer<BSNavmeshReferenceObstacleArray>& arObstaclesA) const;

        NavMeshObstacleManager* pManager;
        Unknown_NavMeshList* pNavMeshList;
    };
};

// For each obstacle: removes it from the navmeshes it was on, updates it, and adds it to the navmeshes it overlaps now.
// src: PC_PDB_2019 0x14075d9f0
NavMeshObstacleManager::Unknown_Result NavMeshObstacleManager::Unknown_Lambda::NavMeshObstacleManager_lambda_5ce1cbf0_operator_call(const uint32_t& __formal, NiPointer<BSNavmeshReferenceObstacleArray>& arObstaclesA) const
{
    for (auto& spObstacle : arObstaclesA->Obstacles) {
        for (auto pNavInfo : spObstacle->Navmeshes) {
            pManager->GetTaskForNavMesh(pNavInfo)->AddOperation(spObstacle, OBSTACLE_TASK_LEAVE_NAVMESH);
        }
        spObstacle->Navmeshes.Free();
        UpdateObstacleData(spObstacle.m_pObject);
        GetNavMeshListForObstacle(spObstacle, *pNavMeshList);
        for (auto& spNavMesh : *pNavMeshList) {
            pManager->GetTaskForNavMesh(spNavMesh->navmesh.QNavmeshInfo())->AddOperation(spObstacle, OBSTACLE_TASK_ENTER_NAVMESH);
            BSNavmeshInfo* pInfo = spNavMesh->navmesh.QNavmeshInfo();
            Unknown_Array<BSNavmeshInfo*>& navmeshes = spObstacle->Navmeshes;
            if (navmeshes.GetItemIndex(pInfo) == (uint32_t)-1) {
                navmeshes.Add(pInfo);
            }
        }
        pNavMeshList->Clear();
    }
    return kUnknown_Continue;
}
}   // namespace ns_NavMeshObstacleManager_lambda_5ce1cbf0_operator_call

// @f4 0x14075dcd0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1621
namespace ns_NavMeshObstacleManager_lambda_8fa1de8f_operator_call {
// addr: 0x14075dcd0
// src: public symbol PC_PDB_2019 0x14075dcd0
// NavMeshObstacleManager lambda operator()(apColObj)

class TESForm;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

class Pathing
{
public:
    TESForm* Pathing_GetFormByNumericID(unsigned int auiFormID) const throw();   // GetFormByNumericID
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

class BSScrapArrayAllocator;

struct Obstacle
{
    virtual void Unk00();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long iNewCount = _InterlockedDecrement(&iRefCount);
        if (iNewCount == 0)
            DeleteThis();
    }

    volatile long iRefCount;
    char pad0c[0x118 - 0xc];
    unsigned int uiFormID;
};

struct ObstacleEntry
{
    void* key;
    Obstacle* value;
    ObstacleEntry* next;
};

struct ObstacleMap
{
    char pad00[0xbc];
    unsigned int uiCapacity;
    char padc0[0x8];
    ObstacleEntry* pSentinel;
    char padd0[0x8];
    ObstacleEntry* pEntries;

    ObstacleEntry* Find(unsigned int auiHash, void* const& arKey) const
    {
        ObstacleEntry* result = 0;
        if (pEntries)
        {
            ObstacleEntry* entry = &pEntries[auiHash & (uiCapacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == arKey)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pSentinel);
            }
        }
        return result;
    }

    bool GetAt(void* const& arKey, Obstacle*& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        ObstacleEntry* pEntry = Find(uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
        {
            Obstacle* pValue = pEntry->value;
            if (pValue)
            {
                arValue = pValue;
                _InterlockedIncrement(&pValue->iRefCount);
            }
        }
        return bFound;
    }
};

struct FormArray
{
    void* vtbl;
    TESForm** pData;
    unsigned int uiCapacity;
    unsigned int pad14;
    BSTArrayBase kBase;

    unsigned int Add(TESForm* const& arItem)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kAllocator((BSScrapArrayAllocator*)this);
        unsigned int uiIndex = kBase.AddUninitialized(kAllocator, uiCapacity, sizeof(TESForm*));
        if (uiIndex != (unsigned int)-1)
            ::new (&pData[uiIndex]) TESForm*(arItem);
        return uiIndex;
    }
};

class Lambda
{
public:
    int NavMeshObstacleManager_lambda_8fa1de8f_operator_call(void* apColObj) const;

    ObstacleMap* pManager;
    FormArray* pForms;
};

int Lambda::NavMeshObstacleManager_lambda_8fa1de8f_operator_call(void* apColObj) const
{
    Obstacle* spObstacle = 0;
    if (pManager->GetAt(apColObj, spObstacle))
    {
        TESForm* pForm = BSTSingletonSDMBase_pinstanceS_Pathing->Pathing_GetFormByNumericID(spObstacle->uiFormID);
        if (pForm)
        {
            pForms->Add(pForm);
        }
        spObstacle->DecRefCount();
    }
    return BSContainer::Continue;
}
}   // namespace ns_NavMeshObstacleManager_lambda_8fa1de8f_operator_call

// @f4 0x14075e030  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1720
namespace ns_CheckObstacles3DFunctor {
// Forward declarations
struct TESForm; // src: PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Pathing;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;

// Callee declarations
extern TESForm* __fastcall Pathing_GetFormByNumericID(unsigned __int64, unsigned int);
extern void __fastcall NavMeshObstacleManager_RemoveObstacleForReference(unsigned __int64, TESObjectREFR*);
extern void __fastcall NavMeshObstacleManager_AddObstacleForReference(unsigned __int64, TESObjectREFR*);

__int64 __fastcall CheckObstacles3DFunctor(
    unsigned int auiFormID,
    const void *__formal)
{
    TESForm* pForm = Pathing_GetFormByNumericID(BSTSingletonSDMBase_pinstanceS_Pathing, auiFormID);
    TESObjectREFR* pRef = (TESObjectREFR*)pForm;
    if (pForm != nullptr && ((void*(*)(TESForm*))(((__int64*)*(void**)pForm)[0x460 / 8]))(pForm) == nullptr)
    {
        NavMeshObstacleManager_RemoveObstacleForReference(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, pRef);
        NavMeshObstacleManager_AddObstacleForReference(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, pRef);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CheckObstacles3DFunctor

// @f4 0x14075e4e0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2218
namespace ns_ValidateTask {
// Same code as 0x142302720 (matched). Original name unknown.
int ValidateTask(void* self) { return BSContainer::Continue; }
}   // namespace ns_ValidateTask

// @f4 0x14075e500  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshObstacleManager_lambda_247771fc_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMeshObstacleManager_lambda_247771fc_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_NavMeshObstacleManager_lambda_247771fc_operator_call

// @f4 0x14075e580  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshObstacleManager_lambda_396b34f1_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMeshObstacleManager_lambda_396b34f1_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_NavMeshObstacleManager_lambda_396b34f1_operator_call

// @f4 0x14075e600  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshObstacleManager_lambda_61c0c2c1_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMeshObstacleManager_lambda_61c0c2c1_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_NavMeshObstacleManager_lambda_61c0c2c1_operator_call

// @f4 0x14075e6d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshObstacleManager_lambda_073d2146_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool NavMeshObstacleManager_lambda_073d2146_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_NavMeshObstacleManager_lambda_073d2146_operator_call

// @f4 0x14075e720  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshObstacleManager_lambda_073d2146_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshObstacleManager_lambda_073d2146_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_NavMeshObstacleManager_lambda_073d2146_helper_func_cdecl

// @f4 0x14075e7a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshObstacleManager_lambda_c214d74f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NavMeshObstacleManager_lambda_c214d74f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NavMeshObstacleManager_lambda_c214d74f_operator_call

// @f4 0x14075e7c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshObstacleManager_lambda_c214d74f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool NavMeshObstacleManager_lambda_c214d74f_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NavMeshObstacleManager_lambda_c214d74f_helper_func_cdecl

// @f4 0x14075e7f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshObstacleManager_lambda_a84d2e16_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshObstacleManager_lambda_a84d2e16_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NavMeshObstacleManager_lambda_a84d2e16_operator_call

// @f4 0x14075e840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshObstacleManager_lambda_a84d2e16_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshObstacleManager_lambda_a84d2e16_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NavMeshObstacleManager_lambda_a84d2e16_helper_func_cdecl

// @f4 0x14075e8c0  shared/pathfinding/obstacle/NavMeshObstacleManager.inl:36
extern "C" {
    void NavMeshObstacleManager_GatherObstaclesFor3DRecursive(void* param_rcx, uint8_t param_edx, void* param_r8);
}

int32_t NavMeshObstacleManager_lambda_7346a7c8_operator_call(void* self, void* apObject)
{
    void* param_rcx_vtable = *(void**)self;
    void* param_r8 = *(void**)((uint8_t*)self + 8);
    void* param_rcx_r9 = apObject;
    uint8_t param_edx = *(uint8_t*)param_rcx_vtable;

    NavMeshObstacleManager_GatherObstaclesFor3DRecursive(param_rcx_r9, param_edx, param_r8);

    return 1;
}

// @f4 0x14075e910  shared/pathfinding/obstacle/NavMeshObstacleManager.inl:36
extern "C" {
    void NavMeshObstacleManager_GatherObstaclesFor3DRecursive_BSScrapArrayAllocator(void* param_rcx, uint8_t param_edx, void* param_r8);
}

int32_t NavMeshObstacleManager_lambda_8bb11850_operator_call(void* self, void* apObject)
{
    void* param_rcx_vtable = *(void**)self;
    void* param_r8 = *(void**)((uint8_t*)self + 8);
    void* param_rcx_r9 = apObject;
    uint8_t param_edx = *(uint8_t*)param_rcx_vtable;

    NavMeshObstacleManager_GatherObstaclesFor3DRecursive_BSScrapArrayAllocator(param_rcx_r9, param_edx, param_r8);

    return 1;
}

// @f4 0x14075e9c0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

class BSNavmeshObstacleData;

// A BSTArray of NiPointer<BSNavmeshObstacleData>: data, capacity, then the array base holding the size.
class BSNavmeshObstacleDataNiPtrArray
{
public:
	struct Allocator
	{
		NiPointer<BSNavmeshObstacleData>* m_data;    // 00
		unsigned int m_capacity;    // 08
	};

	Allocator m_allocator;          // 00 (the heap allocator: data and capacity, padded to 16 bytes)
	unsigned int m_size;        // 10

	unsigned int Find(const NiPointer<BSNavmeshObstacleData>& a_object) const
	{
		unsigned int result = 0xFFFFFFFF;
		for (unsigned int i = 0; i < m_size && result == 0xFFFFFFFF; ++i) {
			if (m_allocator.m_data[i].m_object == a_object.m_object) {
				result = i;
			}
		}
		return result;
	}

	unsigned int Add(const NiPointer<BSNavmeshObstacleData>& a_object);
	unsigned int AddUnique_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator(const NiPointer<BSNavmeshObstacleData>& a_object);
};

// Adds the pointer unless the array already holds it; returns its index either way.
unsigned int BSNavmeshObstacleDataNiPtrArray::AddUnique_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator(const NiPointer<BSNavmeshObstacleData>& arValue)
{
	unsigned int index = Find(arValue);
	if (index == 0xFFFFFFFF) {
		index = Add(arValue);
	}
	return index;
}
}   // namespace ns_AddUnique_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator

// @f4 0x14075ea20  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_bhkNPCollisionObject_NavMeshObstacleManager: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_bhkNPCollisionObject_NavMeshObstacleManager(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x14075ea40  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_bhkNPCollisionObject_BSIntToType_NavMeshObstacleManager {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_bhkNPCollisionObject_BSIntToType_NavMeshObstacleManager(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_bhkNPCollisionObject_BSIntToType_NavMeshObstacleManager

// @f4 0x14075ea80  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_3e7442e0 {
extern "C" int NavMeshObstacleManager_lambda_3e7442e0_operator_call(void* ctx, uint64_t* item, bool* removeFlag);

struct UInt64Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint64_t* Data() const { return static_cast<uint64_t*>(data); }

    uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt64EndIter {
    uint64_t* ptr;
    UInt64EndIter(const UInt64Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt64EndIter() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt64Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    bool bshouldDelete = false;
    uint64_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt64EndIter(this).ptr && result == 1) {
        bshouldDelete = false;
        result = NavMeshObstacleManager_lambda_3e7442e0_operator_call(aFunctor, it, &bshouldDelete);
        if (bshouldDelete) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_3e7442e0

// @f4 0x14075ebf0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_700f89ad {
extern "C" int NavMeshObstacleManager_lambda_700f89ad_operator_call(void* ctx, uint64_t* item, bool* removeFlag);

struct UInt64Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint64_t* Data() const { return static_cast<uint64_t*>(data); }

    uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt64EndIter {
    uint64_t* ptr;
    UInt64EndIter(const UInt64Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt64EndIter() {}
};

// Iterates 64-bit array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt64Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    bool bshouldDelete = false;
    uint64_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt64EndIter(this).ptr && result == 1) {
        bshouldDelete = false;
        result = NavMeshObstacleManager_lambda_700f89ad_operator_call(aFunctor, it, &bshouldDelete);
        if (bshouldDelete) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_700f89ad

// @f4 0x14075ed60  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ObstacleTaskData {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ObstacleTaskData

// @f4 0x14075ee30  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSNavmeshReferenceObstacleArray {
struct BSNavmeshReferenceObstacleArray {
    virtual ~BSNavmeshReferenceObstacleArray();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    BSNavmeshReferenceObstacleArray* ptr;

    __forceinline ~NiPtr() {
        BSNavmeshReferenceObstacleArray* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry {
    uint32_t key;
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

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x14075ee30
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSNavmeshReferenceObstacleArray

// @f4 0x14075ef50  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSTSetKeyValuePolicy {
struct ScatterTableEntry
{
    uint64_t key;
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey)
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSTSetKeyValuePolicy

// @f4 0x14075f010  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSNavmeshObstacleData {
struct BSNavmeshObstacleData {
    virtual ~BSNavmeshObstacleData();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    BSNavmeshObstacleData* ptr;

    __forceinline ~NiPtr() {
        BSNavmeshObstacleData* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry {
    uint64_t key;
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

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x14075f010
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSNavmeshObstacleData

// @f4 0x14075f250  bscore/bstarrayalg.h:197
namespace ns_Find_NavMeshObstacleManager {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_NavMeshObstacleManager(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NavMeshObstacleManager

// @f4 0x14075f2a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSNavmeshInfo_BSTArrayHeapAllocator_BSNavmeshInfo_NavMeshObstacleManager {
struct ArrayElement;

struct PointerArray
{
    ArrayElement** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find_BSNavmeshInfo_BSTArrayHeapAllocator_BSNavmeshInfo_NavMeshObstacleManager(ArrayElement* const& element);
};

uint32_t PointerArray::Find_BSNavmeshInfo_BSTArrayHeapAllocator_BSNavmeshInfo_NavMeshObstacleManager(ArrayElement* const& arValue)
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != uint32_t(-1))
            break;
        if (entries[index] == arValue)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSNavmeshInfo_BSTArrayHeapAllocator_BSNavmeshInfo_NavMeshObstacleManager

// @f4 0x14075f2f0  bscore/bstarrayalg.h:197
namespace ns_Find_ObstacleTaskData {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ObstacleTaskData(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ObstacleTaskData

// @f4 0x14075f340  bscore/bstarrayalg.h:220
namespace ns_Find_ObstacleTaskData_BSTArrayHeapAllocator_ObstacleTaskData {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_ObstacleTaskData_BSTArrayHeapAllocator_ObstacleTaskData(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ObstacleTaskData_BSTArrayHeapAllocator_ObstacleTaskData

// @f4 0x14075f390  bscore/bstarrayalg.h:197
namespace ns_Find_NiPointer_BSNavmeshObstacleData_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_NiPointer_BSNavmeshObstacleData_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_BSNavmeshObstacleData_ArrayEqualFunctor

// @f4 0x14075f3e0  bscore/bstarrayalg.h:220
namespace ns_Find_NiPointer_BSNavmeshObstacleData_BSTArray {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_NiPointer_BSNavmeshObstacleData_BSTArray(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_BSNavmeshObstacleData_BSTArray

// @f4 0x14075f470  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_bhkNPCollisionObject {
extern "C" uint32_t NavMeshObstacleManager_lambda_8fa1de8f_operator_call(void* visitor, uint64_t key);

struct Entry {
    uint64_t key;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void* arFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = NavMeshObstacleManager_lambda_8fa1de8f_operator_call(arFunctor, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_bhkNPCollisionObject

// @f4 0x14075f520  gamebryo/corelibs/nimain/NiNode.inl:64
struct ListedItem
{
	bool HasNavmmeshObstacleCollider_Recursive_NiAVObject();  // the tested condition
};

// Stores the item's result and keeps going while it is false.
struct AnyItemFunctor
{
	uint32_t operator()(ListedItem* a_item)
	{
		*result = a_item->HasNavmmeshObstacleCollider_Recursive_NiAVObject();
		return *result == false;
	}

	bool* result;  // 00
};

// src: reasoned - ForEach over the item list at +0x128 until the functor stops.
struct ItemListOwner
{
	uint32_t NiNode_ForEachChild_lambda_64e5c9ff(AnyItemFunctor& a_functor);

	uint8_t      unk000[0x128];
	ListedItem** items;     // 128
	uint16_t     capacity;  // 130
	uint16_t     count;     // 132
};

uint32_t ItemListOwner::NiNode_ForEachChild_lambda_64e5c9ff(AnyItemFunctor& a_functor)
{
	uint32_t result = 1;
	for (uint32_t i = 0; result == 1 && i < count; ++i) {
		if (items[i])
			result = a_functor(items[i]);
	}
	return result;
}

// @f4 0x14075f590  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_7346a7c8 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// The collision object of a scene-graph object.  src: RTTI

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_8bb1185025f586c04dc06955354bb931_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult NiNode_ForEachChild_lambda_7346a7c8(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// A navmesh obstacle.  src: RTTI
class BSNavmeshObstacleData;


// src: RTTI
class NavMeshObstacleManager {
public:
    // NavMeshObstacleManager::GatherObstaclesFor3DRecursive<BSScrapArrayAllocator>  // src: modding community
    // (Buffout 4 PDB)
    static void NavMeshObstacleManager_GatherObstaclesFor3DRecursive(NiAVObject* object, bool flag,
                              BSTArray<NiPointer<BSNavmeshObstacleData>, BSScrapArrayAllocator>& obstacles);
};

// _lambda_8bb1185025f586c04dc06955354bb931_: gathers the obstacles of each child (its type has no name in C++).
struct GatherObstacles8bb11850 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        NavMeshObstacleManager::NavMeshObstacleManager_GatherObstaclesFor3DRecursive(child, flag, obstacles);
        return BSContainer::kContinue;
    }

    bool& flag;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSScrapArrayAllocator>& obstacles;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_lambda_7346a7c8<GatherObstacles8bb11850>(GatherObstacles8bb11850& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_7346a7c8

// @f4 0x14075f600  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_8bb11850 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// The collision object of a scene-graph object.  src: RTTI

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_8bb1185025f586c04dc06955354bb931_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult NiNode_ForEachChild_lambda_8bb11850(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// A navmesh obstacle.  src: RTTI
class BSNavmeshObstacleData;


// src: RTTI
class NavMeshObstacleManager {
public:
    // NavMeshObstacleManager::GatherObstaclesFor3DRecursive<BSScrapArrayAllocator>  // src: modding community
    // (Buffout 4 PDB)
    static void NavMeshObstacleManager_GatherObstaclesFor3DRecursive_BSScrapArrayAllocator(NiAVObject* object, bool flag,
                              BSTArray<NiPointer<BSNavmeshObstacleData>, BSScrapArrayAllocator>& obstacles);
};

// _lambda_8bb1185025f586c04dc06955354bb931_: gathers the obstacles of each child (its type has no name in C++).
struct GatherObstacles8bb11850 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        NavMeshObstacleManager::NavMeshObstacleManager_GatherObstaclesFor3DRecursive_BSScrapArrayAllocator(child, flag, obstacles);
        return BSContainer::kContinue;
    }

    bool& flag;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSScrapArrayAllocator>& obstacles;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_lambda_8bb11850<GatherObstacles8bb11850>(GatherObstacles8bb11850& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_8bb11850

// @f4 0x14075f670  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BSNavmeshReferenceObstacleArray_ForEachResult {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// The navmesh obstacles of a reference.  src: RTTI
class BSNavmeshReferenceObstacleArray;

// A hash table: ids to navmesh obstacle arrays.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ObstacleTable {
public:
    struct Entry {
        uint32_t key;
        NiPointer<BSNavmeshReferenceObstacleArray> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSContainer::ForEachResult_  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BSNavmeshReferenceObstacleArray_ForEachResult(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ObstacleTable::BSTScatterTableBase_ForEachImpl_BSNavmeshReferenceObstacleArray_ForEachResult<BSContainer::ForEachResult(uint32_t, NiPointer<BSNavmeshReferenceObstacleArray>&)>(BSContainer::ForEachResult (&functor)(uint32_t, NiPointer<BSNavmeshReferenceObstacleArray>&))
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSNavmeshReferenceObstacleArray_ForEachResult

// @f4 0x14075f710  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_ObstacleTaskData {
struct Context;
void ObstacleTaskData_PrintDebugText(void* value, uint32_t flags, Context* context);

// One slot of the map: the key, the value and the chain link, which is null while the slot is free.
struct MapEntry {
    uint64_t key;
    void* value;
    MapEntry* next;
};

// Walks the used slots of a map.
struct MapIterator {
    MapIterator() : entry(0), end(0) {}

    void SkipFree()
    {
        while (IsFree()) {
            ++entry;
        }
    }

    // Whether the iterator stands on a slot that holds nothing.
    bool IsFree() const { return entry < end && !entry->next; }

    MapIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < end && !entry->next);
        return *this;
    }

    MapEntry* entry;
    MapEntry* end;
};

// Hands each value on with the same context.
struct DebugTextPrinterFunctor {
    void operator()(void* value) const { ObstacleTaskData_PrintDebugText(value, DTL_LEFT, context); }

    Context* context;
};

// Scatter table from keys to pointers.  src: modding community (BSTScatterTable layout)
struct PointerMap {
    void BSTScatterTableBase_ForEachImpl_ObstacleTaskData(DebugTextPrinterFunctor& functor);

    MapIterator begin()
    {
        MapIterator it;
        if (entries) {
            it.entry = entries;
            it.end = entries + capacity;
            it.SkipFree();
        }
        return it;
    }

    MapEntry* end() { return entries ? entries + capacity : 0; }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    MapEntry* sentinel;
    uint64_t unk18;
    MapEntry* entries;
};

// Calls the functor for every value in the map.
void PointerMap::BSTScatterTableBase_ForEachImpl_ObstacleTaskData(DebugTextPrinterFunctor& aFunctor)
{
    MapIterator it = begin();
    MapEntry* last = end();
    for (; it.entry != last; ++it) {
        aFunctor(it.entry->value);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ObstacleTaskData

// @f4 0x14075f7b0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_BSNavmeshReferenceObstacleArray_DebugTextPrinterFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other)
    {
        T* object = other.ptr;
        if (object) {
            object->IncRefCount();
        }
        ptr = object;
    }

    T* ptr;
};

// A hash table: navmesh ids to their obstacle arrays.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ObstacleTable {
public:
    struct Entry {
        uint32_t key;
        NiPointer<BSNavmeshReferenceObstacleArray> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::DebugTextPrinterFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BSNavmeshReferenceObstacleArray_DebugTextPrinterFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Prints the obstacles of each navmesh.  src: modding community (Buffout 4 PDB, name)
struct DebugTextPrinterFunctor {
    // `anonymous_namespace'::DebugTextPrinterFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult DebugTextPrinterFunctor_operator_call_NiPointer(uint32_t navmeshID, NiPointer<BSNavmeshReferenceObstacleArray> obstacles);

    BSContainer::ForEachResult operator()(uint32_t& navmeshID, NiPointer<BSNavmeshReferenceObstacleArray>& obstacles)
    {
        return DebugTextPrinterFunctor_operator_call_NiPointer(navmeshID, obstacles);
    }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void ObstacleTable::BSTScatterTableBase_ForEachImpl_BSNavmeshReferenceObstacleArray_DebugTextPrinterFunctor<DebugTextPrinterFunctor>(DebugTextPrinterFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSNavmeshReferenceObstacleArray_DebugTextPrinterFunctor

// @f4 0x14075f860  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5ce1cbf0 {
int NavMeshObstacleManager_lambda_5ce1cbf0_operator_call(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int BSTScatterTableBase_ForEachImpl_lambda_5ce1cbf0(EntryTable* table, void* aFunctor)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = NavMeshObstacleManager_lambda_5ce1cbf0_operator_call(aFunctor, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5ce1cbf0

// @f4 0x14075f900  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_bhkNPCollisionObject_ForEachKeyFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A collision object.  src: RTTI
class bhkNPCollisionObject;

// A navmesh obstacle.  src: RTTI
class BSNavmeshObstacleData;

namespace BSContainer {
// Calls a functor with the key of each entry.  src: modding community (Buffout 4 PDB, name)
template <class K, class V, class F>
struct ForEachKeyFunctor {
    ForEachResult operator()(K& key, V& value) { return functor(key); }

    F& functor;
};

// Calls a functor with the value of each entry.  src: modding community (Buffout 4 PDB, name)
template <class K, class V, class F>
struct ForEachValueFunctor {
    ForEachResult operator()(K& key, V& value) { return functor(value); }

    F& functor;
};
}

// A hash table: collision objects to navmesh obstacles.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ObstacleDataTable {
public:
    struct Entry {
        bhkNPCollisionObject* key;
        NiPointer<BSNavmeshObstacleData> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSContainer::ForEachKeyFunctor<bhkNPCollisionObject*,NiPointer<BSNavmeshObstac  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_bhkNPCollisionObject(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ObstacleDataTable::BSTScatterTableBase_ForEachImpl_bhkNPCollisionObject<BSContainer::ForEachKeyFunctor<bhkNPCollisionObject*, NiPointer<BSNavmeshObstacleData>, BSContainer::ForEachResult(bhkNPCollisionObject*)>>(BSContainer::ForEachKeyFunctor<bhkNPCollisionObject*, NiPointer<BSNavmeshObstacleData>, BSContainer::ForEachResult(bhkNPCollisionObject*)>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_bhkNPCollisionObject_ForEachKeyFunctor

// @f4 0x14075f9a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8fa1de8f {
extern "C" uint32_t NavMeshObstacleManager_lambda_8fa1de8f_operator_call(void* visitor, uint64_t key);

struct Entry {
    uint64_t key;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void** aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = NavMeshObstacleManager_lambda_8fa1de8f_operator_call(*aFunctor, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8fa1de8f

// @f4 0x14075fa40  bscore/bsthashmaputils.h:141
namespace ns_BSContainer_ForEachKey_bhkNPCollisionObject {
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x14075fa40
void TraverseEntries(Table* arHashMap, uint32_t (*arFunctor)(uint64_t)) {
    Iter it = arHashMap->Begin();
    Entry* end = arHashMap->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = arFunctor(it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSContainer_ForEachKey_bhkNPCollisionObject

// @f4 0x14075fe60  shared/pathfinding/obstacle/NavMeshObstacleManager.inl:50
namespace ns_NavMeshObstacleManager_GatherObstaclesForReference_BSScrapArrayAllocator {
struct NiRefObject {
    virtual void Unk_00();
    virtual void DeleteThis();
};
typedef unsigned char (*Callback)(__int64, __int64, int);
typedef __int64 (*Callback2)(__int64);

__int64 BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance();
unsigned char TESForm_IsCreated(__int64);
__int64 InteractionUtils_GetCutNavmeshWhenLandedKeyword();
__int64 PowerArmor_GetFurnitureKeyword();
__int64 NavMeshObstacleCoverManager_GetObstacleCoverData(__int64, __int64, int);
__int64 TESObjectREFR_GetModel(__int64);
__int64 TESObjectREFR_GetWorldSpace();
void NavMeshObstacleManager_UpdateObstacleData(__int64);
unsigned char HasNavmmeshObstacleCollider_Recursive_NiAVObject(__int64);
void NavMeshObstacleManager_GatherObstaclesFor3DRecursive_BSScrapArrayAllocator(__int64, unsigned char, __int64);
void BSFixedString_ctor_char(__int64, __int64);
void BSFixedString_dtor(__int64);

void NavMeshObstacleManager_GatherObstaclesForReference_BSScrapArrayAllocator(__int64 obj, unsigned char flag, __int64 arOUTspObstaclesA)
{
    unsigned char flag2;
    __int64 value;
    unsigned char flag3;
    __int64 value2;
    unsigned char flag4;
    __int64 value3;
    unsigned int index;
    __int64 index2;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    int interlockedDecrement;
    flag2 = TESObjectREFR_GetWorldSpace() != 0;
    BSFixedString_ctor_char((__int64)&value, TESObjectREFR_GetModel(obj));
    if ((unsigned char)(unsigned int)flag == 0) {
        if (((Callback)*(__int64*)((char*)*(__int64*)(obj + 0x50) + 8))(obj + 80, PowerArmor_GetFurnitureKeyword(), 0) == 0) {
            if (((Callback)*(__int64*)((char*)*(__int64*)(obj + 0x50) + 8))(obj + 80, InteractionUtils_GetCutNavmeshWhenLandedKeyword(), 0) == 0) {
                if (TESForm_IsCreated(obj) == 0) {
                    flag3 = 0;
                    goto done;
                }
            }
        }
    }
    flag3 = 1;
    done:
    value2 = ((Callback2)*(__int64*)((char*)*(__int64*)obj + 0x460))(obj);
    if (value2 != 0) {
        if (flag3 != 0) {
            if (HasNavmmeshObstacleCollider_Recursive_NiAVObject(value2) == 0) {
                flag4 = 1;
                goto done2;
            }
        }
        flag4 = 0;
        done2:
        NavMeshObstacleManager_GatherObstaclesFor3DRecursive_BSScrapArrayAllocator(value2, flag4, arOUTspObstaclesA);
    }
    value3 = (unsigned int)*(int*)(arOUTspObstaclesA + 0x18);
    index = 0;
    index2 = index;
    if (value3 > 0) {
        do {
            ptr = *(__int64*)(arOUTspObstaclesA + 8);
            ptr2 = ptr + (index2 << 3);
            *(unsigned char*)((char*)*(__int64*)(ptr + index2 * 8) + 0x121) = flag2;
            *(unsigned char*)((char*)*(__int64*)ptr2 + 0x122) = flag3;
            ptr3 = *(__int64*)ptr2;
            ptr4 = NavMeshObstacleCoverManager_GetObstacleCoverData(BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance(), (__int64)&value, index);
            ptr5 = *(__int64*)(ptr3 + 0x18);
            if (ptr5 != ptr4) {
                if (ptr4 != 0) {
                    _InterlockedIncrement((long*)(ptr4 + 8));
                }
                *(__int64*)(ptr3 + 0x18) = ptr4;
                if (ptr5 != 0) {
                    interlockedDecrement = _InterlockedDecrement((long*)(ptr5 + 8));
                    if (interlockedDecrement == 0) {
                        ((NiRefObject*)ptr5)->DeleteThis();
                    }
                }
            }
            NavMeshObstacleManager_UpdateObstacleData(*(__int64*)ptr2);
            index2 = index2 + 1;
            index = index + 1;
        } while (index2 < value3);
    }
    BSFixedString_dtor((__int64)&value);
}
}   // namespace ns_NavMeshObstacleManager_GatherObstaclesForReference_BSScrapArrayAllocator

// @f4 0x14075ffc0  shared/pathfinding/obstacle/NavMeshObstacleManager.inl:50
namespace ns_NavMeshObstacleManager_GatherObstaclesForReference_BSTArrayHeapAllocator {
struct NiRefObject {
    virtual void Unk_00();
    virtual void DeleteThis();
};
typedef unsigned char (*Callback)(__int64, __int64, int);
typedef __int64 (*Callback2)(__int64);

__int64 BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance();
unsigned char TESForm_IsCreated(__int64);
__int64 InteractionUtils_GetCutNavmeshWhenLandedKeyword();
__int64 PowerArmor_GetFurnitureKeyword();
__int64 NavMeshObstacleCoverManager_GetObstacleCoverData(__int64, __int64, int);
__int64 TESObjectREFR_GetModel(__int64);
__int64 TESObjectREFR_GetWorldSpace();
void NavMeshObstacleManager_UpdateObstacleData(__int64);
unsigned char HasNavmmeshObstacleCollider_Recursive_NiAVObject(__int64);
void NavMeshObstacleManager_GatherObstaclesFor3DRecursive(__int64, unsigned char, __int64);
void BSFixedString_ctor_char(__int64, __int64);
void BSFixedString_dtor(__int64);

void NavMeshObstacleManager_GatherObstaclesForReference_BSTArrayHeapAllocator(__int64 obj, unsigned char flag, __int64 arOUTspObstaclesA)
{
    unsigned char flag2;
    __int64 value;
    unsigned char flag3;
    __int64 value2;
    unsigned char flag4;
    __int64 value3;
    unsigned int index;
    __int64 index2;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    int interlockedDecrement;
    flag2 = TESObjectREFR_GetWorldSpace() != 0;
    BSFixedString_ctor_char((__int64)&value, TESObjectREFR_GetModel(obj));
    if ((unsigned char)(unsigned int)flag == 0) {
        if (((Callback)*(__int64*)((char*)*(__int64*)(obj + 0x50) + 8))(obj + 80, PowerArmor_GetFurnitureKeyword(), 0) == 0) {
            if (((Callback)*(__int64*)((char*)*(__int64*)(obj + 0x50) + 8))(obj + 80, InteractionUtils_GetCutNavmeshWhenLandedKeyword(), 0) == 0) {
                if (TESForm_IsCreated(obj) == 0) {
                    flag3 = 0;
                    goto done;
                }
            }
        }
    }
    flag3 = 1;
    done:
    value2 = ((Callback2)*(__int64*)((char*)*(__int64*)obj + 0x460))(obj);
    if (value2 != 0) {
        if (flag3 != 0) {
            if (HasNavmmeshObstacleCollider_Recursive_NiAVObject(value2) == 0) {
                flag4 = 1;
                goto done2;
            }
        }
        flag4 = 0;
        done2:
        NavMeshObstacleManager_GatherObstaclesFor3DRecursive(value2, flag4, arOUTspObstaclesA);
    }
    value3 = (unsigned int)*(int*)(arOUTspObstaclesA + 0x10);
    index = 0;
    index2 = index;
    if (value3 > 0) {
        do {
            ptr = *(__int64*)arOUTspObstaclesA;
            ptr2 = ptr + (index2 << 3);
            *(unsigned char*)((char*)*(__int64*)(ptr + index2 * 8) + 0x121) = flag2;
            *(unsigned char*)((char*)*(__int64*)ptr2 + 0x122) = flag3;
            ptr3 = *(__int64*)ptr2;
            ptr4 = NavMeshObstacleCoverManager_GetObstacleCoverData(BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance(), (__int64)&value, index);
            ptr5 = *(__int64*)(ptr3 + 0x18);
            if (ptr5 != ptr4) {
                if (ptr4 != 0) {
                    _InterlockedIncrement((long*)(ptr4 + 8));
                }
                *(__int64*)(ptr3 + 0x18) = ptr4;
                if (ptr5 != 0) {
                    interlockedDecrement = _InterlockedDecrement((long*)(ptr5 + 8));
                    if (interlockedDecrement == 0) {
                        ((NiRefObject*)ptr5)->DeleteThis();
                    }
                }
            }
            NavMeshObstacleManager_UpdateObstacleData(*(__int64*)ptr2);
            index2 = index2 + 1;
            index = index + 1;
        } while (index2 < value3);
    }
    BSFixedString_dtor((__int64)&value);
}
}   // namespace ns_NavMeshObstacleManager_GatherObstaclesForReference_BSTArrayHeapAllocator

// @f4 0x140760120  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_NavMeshObstacleManager(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager

// @f4 0x140760190  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager_2 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_NavMeshObstacleManager_2(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager_2

// @f4 0x140760260  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_ObstacleTaskData_NoOpPreviousValueFunctor {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_ObstacleTaskData_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ObstacleTaskData_NoOpPreviousValueFunctor

// @f4 0x1407602c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSNavmeshReferenceObstacleArray_NoOpPreviousValueFunctor {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_BSNavmeshReferenceObstacleArray_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSNavmeshReferenceObstacleArray_NoOpPreviousValueFunctor

// @f4 0x140760320  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager_3 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr
{
    NiRefObject* object;

    RefPtr& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr& out);
};

bool HashTable::Get(HashEntry* apTable, unsigned int auiHashValue, const unsigned __int64* aKey, RefPtr& aValue)
{
    HashEntry* found = 0;
    if (apTable)
    {
        HashEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager_3

// @f4 0x1407603c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager_4 {
struct BSNavmeshReferenceObstacleArray {
    virtual void unk00();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
};

struct HashEntry {
    uint32_t key;
    uint32_t unk04;
    BSNavmeshReferenceObstacleArray* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t mask;
    uint64_t m_next;
    HashEntry* end;
    uint64_t unk18;
    HashEntry* buckets;
};

bool BSTScatterTableKernel_GetAt_NavMeshObstacleManager_4(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, BSNavmeshReferenceObstacleArray** aValue)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[(table->mask - 1) & auiHashValue];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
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
    if (result) {
        BSNavmeshReferenceObstacleArray* incoming = found->value;
        BSNavmeshReferenceObstacleArray* current = *aValue;
        if (current != incoming) {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->m_uiRefCount);
            *aValue = incoming;
            if (current && _InterlockedDecrement((long*)&current->m_uiRefCount) == 0)
                current->DeleteThis();
        }
    }

    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager_4

// @f4 0x140760460  bscore/bstarrayalg.h:305
namespace ns_IsInArray_uint_ArrayEqualFunctor {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4(const BSTArrayHeapAllocator* arArray, const uint32_t* arValue) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *arValue) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace ns_IsInArray_uint_ArrayEqualFunctor

// @f4 0x1407604c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_unsigned_int_BSTArrayHeapAllocator_unsigned_int {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4(const BSTArrayHeapAllocator* arArray, const uint32_t* arValue) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *arValue) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace ns_IsInArray_unsigned_int_BSTArrayHeapAllocator_unsigned_int

// @f4 0x140760520  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESObjectREFR_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_TESObjectREFR_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESObjectREFR_ArrayEqualFunctor

// @f4 0x140760580  bscore/bstarrayalg.h:310
namespace ns_IsInArray_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR

// @f4 0x1407605e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ObstacleTaskData {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_ObstacleTaskData(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ObstacleTaskData

// @f4 0x1407606a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiPointer_BSNavmeshReferenceObstacleArray {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int MemoryManager_Instance_uiinitFence;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}


// A counted pointer that releases its object when destroyed.
struct RefPointer
{
	BSNavmeshReferenceObstacleArray* m_object;

	~RefPointer()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry
{
	void* m_key;                        // 00
	RefPointer m_value;       // 08
	HashMapEntry* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry* m_entries;  // 20

	void BSTScatterTableBase_KillTable_NiPointer_BSNavmeshReferenceObstacleArray(void (*a_visit)(HashMapEntry*, RefPointer*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap::BSTScatterTableBase_KillTable_NiPointer_BSNavmeshReferenceObstacleArray(void (*aFunctor)(HashMapEntry*, RefPointer*), bool abFreeMemory)
{
	if (m_entries)
	{
		HashMapEntry* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				aFunctor(entry, &entry->m_value);
				BSNavmeshReferenceObstacleArray* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (abFreeMemory)
		{
			HashMapEntry* entries = m_entries;
			GetMemoryManager().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiPointer_BSNavmeshReferenceObstacleArray

// @f4 0x140760770  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_bhkNPCollisionObject_BSTSetKeyValuePolicy {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_bhkNPCollisionObject_BSTSetKeyValuePolicy(EntryTable* table, void (*aFunctor)(Entry*, Entry*), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    aFunctor(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_bhkNPCollisionObject_BSTSetKeyValuePolicy

// @f4 0x140760830  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_bhkNPCollisionObject_BSNavmeshObstacleData {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int MemoryManager_Instance_uiinitFence;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class BSNavmeshObstacleData
{
public:
	virtual ~BSNavmeshObstacleData();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer
{
	BSNavmeshObstacleData* m_object;

	~RefPointer()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry
{
	void* m_key;                        // 00
	RefPointer m_value;       // 08
	HashMapEntry* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry* m_entries;  // 20

	void BSTScatterTableBase_KillTable_bhkNPCollisionObject_BSNavmeshObstacleData(void (*a_visit)(HashMapEntry*, RefPointer*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap::BSTScatterTableBase_KillTable_bhkNPCollisionObject_BSNavmeshObstacleData(void (*aFunctor)(HashMapEntry*, RefPointer*), bool abFreeMemory)
{
	if (m_entries)
	{
		HashMapEntry* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				aFunctor(entry, &entry->m_value);
				BSNavmeshObstacleData* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (abFreeMemory)
		{
			HashMapEntry* entries = m_entries;
			GetMemoryManager().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_bhkNPCollisionObject_BSNavmeshObstacleData

// @f4 0x140760900  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ClearObstaclesFtor {
class MemoryManager;
void BSTScatterTableBase_KillTable_ClearObstaclesFtor(int64_t a1,uint64_t a2,char a3);
class MemoryManager {
    friend void BSTScatterTableBase_KillTable_ClearObstaclesFtor(int64_t a1,uint64_t a2,char a3);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
uint8_t ClearObstaclesFtor_operator_call(uint64_t, uint32_t, uint32_t *);

inline uint32_t decref_17(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v2 + 8))(v2);
    }
    return count;
}

void BSTScatterTableBase_KillTable_ClearObstaclesFtor(int64_t self,uint64_t aFunctor,char abFreeMemory)
{
    int64_t *v1;
    int64_t *v2;
    uint8_t *v3;
    int v4;
    uint32_t *v5;

    v5 = *(uint32_t **)(self + 0x20);
    if (v5 != (uint32_t *)0x0) {
        v4 = *(int *)(self + 4);
        while (v4 != 0) {
            v4 = v4 + -1;
            if (*(int64_t *)(v5 + 4) != 0) {
                ClearObstaclesFtor_operator_call(aFunctor,*v5,v5 + 2);
                v2 = *(int64_t **)(v5 + 2);
                *(uint64_t *)(v5 + 4) = 0;
                if (v2 != (int64_t *)0x0) {
                    v1 = v2 + 1;
                    decref_17(v1, v2);
                }
            }
            v5 = v5 + 6;
        }
        if (abFreeMemory != '\0') {
            v3 = *(uint8_t **)(self + 0x20);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v3), false);
            *(uint32_t *)(self + 4) = 0;
            *(uint64_t *)(self + 0x20) = 0;
        }
    }
    else {
        *(uint32_t *)(self + 4) = 0;
    }
    *(uint32_t *)(self + 8) = *(uint32_t *)(self + 4);
    *(uint32_t *)(self + 0xc) = *(uint32_t *)(self + 4);
    return;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ClearObstaclesFtor

// @f4 0x1407609e0  bscore/bstarrayalg.h:454
// Layout of the array object this routine operates on.
struct ArrayStub {
    BSTArrayHeapAllocator allocator;  // data + capacity
    BSTArrayBase base;                // element count
};

// Removes the first element equal to *value by moving the last element into
// its slot, then shrinking the array. Returns whether a match was removed.
bool RemoveFirstEqualFast_uint(ArrayStub* arr, const uint32_t* value)
{
    uint32_t count = arr->base.size;
    BSTArrayBase* base = &arr->base;
    int found = -1;
    for (uint32_t i = 0; i < count; ++i) {
        if (found != -1)
            break;
        if (((uint32_t*)arr->allocator.data)[i] == *value)
            found = (int)i;
    }
    if (found != -1) {
        uint32_t moveCount = 1;
        uint32_t remaining = count - (uint32_t)found - 1;
        if (remaining < moveCount)
            moveCount = remaining;
        uint32_t newCount = count - moveCount;
        base->MoveItems(arr->allocator.data, (uint32_t)found, newCount, moveCount, 4);
        --base->size;
    }
    return found != -1;
}

// @f4 0x140760a80  bscore/bstarrayalg.h:462
struct StandInArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

// src: reasoned
bool RemoveFirstEqualFast_unsigned_int_BSTArrayHeapAllocator_unsigned_int(StandInArray* self, const uint32_t* value) {
    uint32_t found = 0xFFFFFFFF;
    uint32_t n = self->base.size;
    for (uint32_t i = 0; i < n; i++) {
        if (found != 0xFFFFFFFF) break;
        if (((uint32_t*)self->alloc.data)[i] == *value) found = i;
    }
    if (found != 0xFFFFFFFF) {
        uint32_t size = self->base.size;
        uint32_t remaining = size - found - 1;
        uint32_t count = remaining < 1 ? remaining : 1;
        self->base.MoveItems(self->alloc.data, found, size - count, count, 4);
        self->base.size--;
    }
    return found != 0xFFFFFFFF;
}

// @f4 0x140760b20  bscore/bstarrayalg.h:454
namespace ns_RemoveFirstEqualFast_TESObjectREFR {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_TESObjectREFR(ObjectArray* arArray, ListedObject** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = arArray->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        arArray->base.MoveItems(arArray->allocator.data, index, arArray->base.size - count, count, sizeof(ListedObject*));
        --arArray->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqualFast_TESObjectREFR

// @f4 0x140760bc0  bscore/bstarrayalg.h:462
namespace ns_RemoveFirstEqualFast_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR(ObjectArray* arArray, ListedObject** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = arArray->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        arArray->base.MoveItems(arArray->allocator.data, index, arArray->base.size - count, count, sizeof(ListedObject*));
        --arArray->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqualFast_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR

// @f4 0x140760c60  bscore/bstarrayalg.h:454
namespace ns_RemoveFirstEqualFast_NiPointer_BSNavmeshObstacleData_ArrayEqualFunctor {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_RemoveFast_BSNavmeshObstacleData(PointerArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqualFast_NiPointer_BSNavmeshObstacleData_ArrayEqualFunctor(PointerArray* arArray, void* const* arValue)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = arArray->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->heap.data)[i] == *arValue) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        BSTArray_RemoveFast_BSNavmeshObstacleData(arArray, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqualFast_NiPointer_BSNavmeshObstacleData_ArrayEqualFunctor

// @f4 0x140760cd0  bscore/bstarrayalg.h:462
namespace ns_RemoveFirstEqualFast_NiPointer {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_RemoveFast_BSNavmeshObstacleData(PointerArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqualFast_NiPointer(PointerArray* arArray, void* const* arValue)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = arArray->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->heap.data)[i] == *arValue) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        BSTArray_RemoveFast_BSNavmeshObstacleData(arArray, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqualFast_NiPointer

// @f4 0x140760d40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_ObstacleTaskData_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_ObstacleTaskData(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_ObstacleTaskData_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ObstacleTaskData(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ObstacleTaskData_NoOpPreviousValueFunctor

// @f4 0x140760eb0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_BSNavmeshReferenceObstacleArray_NoOpPreviousValueFunctor {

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
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSNavmeshReferenceObstacleArray(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x140760eb0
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSNavmeshReferenceObstacleArray(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_BSNavmeshReferenceObstacleArray_NoOpPreviousValueFunctor

// @f4 0x140761080  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_bhkNPCollisionObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObject_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey) {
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObject_BSTSetKeyValuePolicy(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_bhkNPCollisionObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x1407611b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NavMeshObstacleManager {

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
    uint64_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObject_BSNavmeshObstacleData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x1407611b0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const NiPtr* aValue) {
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObject_BSNavmeshObstacleData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_NavMeshObstacleManager

// @f4 0x140761380  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_ObstacleTaskData_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_ObstacleTaskData_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_ObstacleTaskData(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_ObstacleTaskData_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_ObstacleTaskData_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_ObstacleTaskData(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_ObstacleTaskData_BSTScatterTableKernel

// @f4 0x140761410  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiPointer_BSNavmeshReferenceObstacleArray_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_NiPointer_BSNavmeshReferenceObstacleArray_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSNavmeshReferenceObstacleArray(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_NiPointer_BSNavmeshReferenceObstacleArray_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_NiPointer_BSNavmeshReferenceObstacleArray_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSNavmeshReferenceObstacleArray(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiPointer_BSNavmeshReferenceObstacleArray_BSTScatterTableKernel

// @f4 0x1407614a0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_BSTSetKeyValuePolicy_BSTScatterTableKernel {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_bhkNPCollisionObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_BSTSetKeyValuePolicy_BSTScatterTableKernel(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_bhkNPCollisionObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x140761530  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_NavMeshObstacleManager {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_NavMeshObstacleManager(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSNavmeshObstacleData(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_NavMeshObstacleManager(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_NavMeshObstacleManager(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSNavmeshObstacleData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NavMeshObstacleManager

// @f4 0x1407615c0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_ba8eb634 {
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

int NavMeshObstacleManager_lambda_ba8eb634_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_ba8eb634(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = NavMeshObstacleManager_lambda_ba8eb634_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_ba8eb634(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_ba8eb634

// @f4 0x1407616a0  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpEventHandlerInput_NavMeshObstacleManager {
// hkSignal2_subscribe_hknpEventHandlerInput_NavMeshObstacleManager: subscribes a member function of an NavMeshObstacleManager to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);


// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_hknpEventHandlerInput_NavMeshObstacleManager(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};


// src: RTTI (class name)
class __multiple_inheritance NavMeshObstacleManager;

typedef hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> hknpEventSignal;
typedef void (NavMeshObstacleManager::*CollisionHandler)(const hknpEventHandlerInput&, const hknpEvent&);

template hknpEventSignal::Slot* hknpEventSignal::hkSignal2_subscribe_hknpEventHandlerInput_NavMeshObstacleManager<NavMeshObstacleManager, CollisionHandler>(NavMeshObstacleManager* object, CollisionHandler method, const char* name);
}   // namespace ns_hkSignal2_subscribe_hknpEventHandlerInput_NavMeshObstacleManager

// @f4 0x140761730  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpBodyId_NavMeshObstacleManager {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

class __multiple_inheritance NavMeshObstacleManager;
class hknpWorld;


extern unsigned long hkMemoryRouter_s_memoryRouter; // hkMemoryRouter thread-local index

class hkSlot;

// The list head keeps two flag bits in the low bits of the first slot's address.
struct hkSignal {
    hkSlot* getSlots() const { return reinterpret_cast<hkSlot*>(m_slots & ~static_cast<uintptr_t>(3)); }
    void setSlots(hkSlot* slot) { m_slots = reinterpret_cast<uintptr_t>(slot) | static_cast<uint32_t>(m_slots & 3); }
    uintptr_t m_slots;
};

// A subscription in a signal's slot list.
class hkSlot
{
public:
    hkSlot(hkSignal* signal, void* object) : m_next(signal->getSlots())
    {
        void*& connectedObject = m_object;
        connectedObject = object;
        signal->setSlots(this);
    }
    virtual ~hkSlot();
    static void* operator new(size_t size)
    {
        char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(router + 0x58);
        return heap->blockAlloc(static_cast<int>(size));
    }
    hkSlot* m_next;
    void* m_object;
};

template <class P0, class P1>
class hkSignal2 : public hkSignal
{
public:
    template <class Object, class Method>
    class MemberSlot : public hkSlot
    {
    public:
        MemberSlot(hkSignal2* signal, Object* object, Method method) : hkSlot(signal, object), m_method(method) {}
        virtual ~MemberSlot();
        Method m_method;
    };
};

typedef void (NavMeshObstacleManager::*NavMeshBodyHandler)(hknpWorld*, hknpBodyId);
typedef hkSignal2<hknpWorld*, hknpBodyId> hknpBodySignal;

hkSlot* hkSignal2_subscribe_hknpBodyId_NavMeshObstacleManager(hknpBodySignal* signal, NavMeshObstacleManager* object, NavMeshBodyHandler method)
{
    return new hknpBodySignal::MemberSlot<NavMeshObstacleManager, NavMeshBodyHandler>(signal, object, method);
}
}   // namespace ns_hkSignal2_subscribe_hknpBodyId_NavMeshObstacleManager

// @f4 0x1407617c0  Havok/common/base/types/hkSignalSlots.hxx:110
namespace ns_hkSignal2_unsubscribe_NavMeshObstacleManager {
void hkSignal_unsubscribeInternal(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkSignal2_unsubscribe_NavMeshObstacleManager(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 object, unsigned __int64 method)
{
	hkSignal_unsubscribeInternal(auiArg0, auiArg1, object, method, 0x10);
	return auiArg1;
}
}   // namespace ns_hkSignal2_unsubscribe_NavMeshObstacleManager

// @f4 0x1407617e0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_TESObjectCELL_ctor_NavMeshObstacleManager {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_TESObjectCELL_ctor_NavMeshObstacleManager();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_TESObjectCELL_ctor_NavMeshObstacleManager()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_TESObjectCELL_ctor_NavMeshObstacleManager

// @f4 0x140761810  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ctor_NavMesh {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_ctor_NavMesh();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_ctor_NavMesh()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_ctor_NavMesh

// @f4 0x140761840  bscore/BSTArray.inl:43
namespace ns_BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_ctor

// @f4 0x140761860  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_ctor_NavMeshObstacleManager {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_TESObjectCELL_BSScrapArrayAllocator_ctor_NavMeshObstacleManager();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_TESObjectCELL_BSScrapArrayAllocator_ctor_NavMeshObstacleManager()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_ctor_NavMeshObstacleManager

// @f4 0x140761890  bscore/BSTArray.inl:43
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_ctor_NavMeshObstacleManager {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_ctor_NavMeshObstacleManager(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_ctor_NavMeshObstacleManager

// @f4 0x1407618b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x1407618e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_NavMeshObstacleManager {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_NavMeshObstacleManager(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_NavMeshObstacleManager

// @f4 0x140761fc0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_dtor {
struct ObstacleTaskData;  // ObstacleTaskData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ObstacleTaskData*, BSTArrayHeapAllocator>
struct ObstacleTaskDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ObstacleTaskDataPtrArray::BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_dtor

// @f4 0x140762000  bscore/BSTArray.inl:155
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor_NavMeshObstacleManager {
struct BhkNPCollisionObject;  // bhkNPCollisionObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>
struct BhkNPCollisionObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor_NavMeshObstacleManager();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkNPCollisionObjectPtrArray::BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor_NavMeshObstacleManager()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor_NavMeshObstacleManager

// @f4 0x140762040  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
class NavMesh
{
public:
    virtual void* Destroy(uint32_t flags);
    char pad08[0x28];
    uint32_t uiRefCount;              // 0x30
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

struct Owner_BSTArray_dtor_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator
{
    ~Owner_BSTArray_dtor_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator() throw();

    void* unknown00;                // 0x00
    NavMesh** data;    // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    BSTArrayBase_dtor_ base;    // 0x18
};

void BSScrapArrayAllocator_Deallocate(Owner_BSTArray_dtor_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator* owner) throw();

Owner_BSTArray_dtor_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator::~Owner_BSTArray_dtor_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator() throw()
{
    NavMesh** entry = data;
    if (entry)
    {
        uint32_t count = base.size;
        if (count)
        {
            uint64_t n = count;
            do
            {
                NavMesh* object = *entry;
                if (object && _InterlockedDecrement((long*)&object->uiRefCount) == 0)
                    object->Destroy(1);
                ++entry;
            } while (--n);
        }
        BSScrapArrayAllocator_Deallocate(this);
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_dtor_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x1407620b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor

// @f4 0x140762210  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ObstacleTaskData {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct Entry {
    uint8_t key[0x8];
    uint8_t value[0x8];
    Entry* next;
};

struct Table {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    uint8_t unk10[0x10];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_ObstacleTaskData(Entry* entry, void* value);

// Destroys every used entry, frees the storage and resets the table.
void BSTScatterTableBase_dtor_ObstacleTaskData(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_ObstacleTaskData(entry, entry->value);
                entry->next = nullptr;
            }
            ++entry;
        }
        Entry* entries = table->entries;
        MemoryManager_Deallocate(GetMemoryManager(), entries, false);
        table->capacity = 0;
        table->free = 0;
        table->entries = nullptr;
        table->good = 0;
    } else {
        table->capacity = 0;
        table->free = 0;
        table->good = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ObstacleTaskData

// @f4 0x1407622d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSNavmeshReferenceObstacleArray {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry
{
    void* key;
    NiRefObject* value;
    Entry* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry* pTable;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_BSNavmeshReferenceObstacleArray(Entry* apEntry, NiRefObject** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor_BSNavmeshReferenceObstacleArray(Table* apThis)
{
    if (apThis->pTable)
    {
        Entry* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_BSNavmeshReferenceObstacleArray(pEntry, &pEntry->value);
                NiRefObject* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSNavmeshReferenceObstacleArray

// @f4 0x1407623a0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_bhkNPCollisionObject_BSTSetKeyValuePolicy {
// One slot of the scatter table: the key/value pair followed by the chain pointer.
// src: PDB 1.10.155
struct BSTScatterTableEntry
{
    const void* Item;
    BSTScatterTableEntry* pNext;
};

// Hash table storage of the navmesh obstacle set; the entry block is owned by the GameHeap.
// src: PDB 1.10.155
struct BSTScatterTableBase
{
    uint8_t gap0[4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
    uint8_t gap18[8];
    BSTScatterTableEntry* pTable;
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObject_BSTSetKeyValuePolicy(const void* lhs, const void* rhs);
void MemoryManager_UpdateInitState(void* manager, unsigned int* initFence);
void MemoryManager_Deallocate(void* manager, void* data, bool aligned);

// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject const*, bhkNPCollisionObject const*,
// BSTSetKeyValuePolicy, ...> >::~BSTScatterTableBase: drops every entry's chain pointer, then frees the block.
// src: PDB 1.10.155
void BSTScatterTableBase_dtor_bhkNPCollisionObject_BSTSetKeyValuePolicy(BSTScatterTableBase* table)
{
    BSTScatterTableEntry* entry = table->pTable;
    if (entry != nullptr)
    {
        uint32_t remaining = table->uiSize;
        for (; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->pNext != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObject_BSTSetKeyValuePolicy(&entry->Item, &entry->Item);
                entry->pNext = nullptr;
            }
        }
        entry = table->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entry, false);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = nullptr;
        table->uiLastFree = 0;
    }
    else
    {
        table->uiSize = 0;
        table->uiFree = 0;
        table->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_bhkNPCollisionObject_BSTSetKeyValuePolicy

// @f4 0x140762460  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_bhkNPCollisionObject_BSNavmeshObstacleData {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

class NiRefObject
{
public:
	virtual void v0();
	virtual void Destroy() throw();
	volatile long refCount;        // 0x08
};

struct Entry
{
	void* key;                     // 0x00
	NiRefObject* value;    // 0x08
	void* next;                    // 0x10: null when the slot is empty
};

void BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObject_BSNavmeshObstacleData(Entry* entry, NiRefObject** value) throw();

struct Table
{
	uint32_t pad00;
	uint32_t capacity;             // 0x04
	uint32_t freeCount;            // 0x08
	uint32_t freeIndex;            // 0x0c
	char pad10[0x10];
	Entry* entries;      // 0x20

	void BSTScatterTableBase_dtor_bhkNPCollisionObject_BSNavmeshObstacleData();
};

void Table::BSTScatterTableBase_dtor_bhkNPCollisionObject_BSNavmeshObstacleData()
{
	Entry* entry = entries;
	if (entry)
	{
		uint32_t n = capacity;
		if (n)
		{
			do
			{
				--n;
				if (entry->next)
				{
					BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObject_BSNavmeshObstacleData(entry, &entry->value);
					NiRefObject* v = entry->value;
					entry->next = 0;
					if (v && AtomicDecrement(&v->refCount) == 0)
						v->Destroy();
				}
				++entry;
			} while (n);
		}
		Entry* storage = entries;
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(storage, false);
		capacity = 0;
		entries = 0;
	}
	else
	{
		capacity = 0;
	}
	freeCount = capacity;
	freeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_dtor_bhkNPCollisionObject_BSNavmeshObstacleData

// @f4 0x1407627b0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpEventHandlerInput_NavMeshObstacleManager {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpEventHandlerInput_NavMeshObstacleManager()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpEventHandlerInput_NavMeshObstacleManager

// @f4 0x1407627e0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpBodyId_NavMeshObstacleManager {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpBodyId_NavMeshObstacleManager()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpBodyId_NavMeshObstacleManager

// @f4 0x140762810  bspathfinding/BSNavmeshObstacleData.h:66
namespace ns_BSNavmeshObstacleData_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSNavmeshObstacleData_operator_new(size_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_BSNavmeshObstacleData_operator_new

// @f4 0x140762860  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpEventHandlerInput_NavMeshObstacleManager {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_hknpEventHandlerInput_NavMeshObstacleManager(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpEventHandlerInput_NavMeshObstacleManager

// @f4 0x1407628a0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpBodyId_NavMeshObstacleManager {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_hknpBodyId_NavMeshObstacleManager(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpBodyId_NavMeshObstacleManager

// @f4 0x1407628f0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_NavMeshObstacleManager {
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_NavMeshObstacleManager(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_NavMeshObstacleManager(RefObject* apRhs)
{
    RefObject* old = object;
    if (apRhs != old) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        object = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_NavMeshObstacleManager

// @f4 0x140762930  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSNavmeshObstacleCoverData_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSNavmeshObstacleCoverData_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSNavmeshObstacleCoverData_operator_assign

// @f4 0x140762970  gamebryo/corelibs/nimain/nismartpointer.h:143
// A ref-counted engine object: vtable pointer at offset 0, refcount at offset 8.
// The second virtual method is invoked when the refcount drops to zero.
struct RefCountedObject {
    virtual void unusedVirtual();
    virtual void release();
    volatile long refCount;  // offset 8
};

// A wrapper holding one reference-counted pointer at offset 0.
struct RefCountedHandle {
    RefCountedObject* object;  // offset 0

    RefCountedHandle& NiPointer_BSNavmeshReferenceObstacleArray_operator_assign_NavMeshObstacleManager(const RefCountedHandle& other);  // src: reasoned name from refcount assignment semantics
};

RefCountedHandle& RefCountedHandle::NiPointer_BSNavmeshReferenceObstacleArray_operator_assign_NavMeshObstacleManager(const RefCountedHandle& other) {
    RefCountedObject* newObject = other.object;
    RefCountedObject* oldObject = this->object;
    if (oldObject == newObject)
        return *this;
    if (newObject)
        _InterlockedIncrement(&newObject->refCount);
    this->object = newObject;
    if (oldObject) {
        if (_InterlockedDecrement(&oldObject->refCount) == 0)
            oldObject->release();
    }
    return *this;
}

// @f4 0x1407629b0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSNavmeshReferenceObstacleArray_operator_assign_NavMeshObstacleManager_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSNavmeshReferenceObstacleArray_operator_assign_NavMeshObstacleManager_2(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSNavmeshReferenceObstacleArray_operator_assign_NavMeshObstacleManager_2

// @f4 0x140762cb0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:360
namespace ns_ClearObstaclesFtor_operator_call {
class BSNavmesh
{
public:
    virtual void DeleteThis(uint32_t flags);

    long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        T* held = object;
        if (held && _InterlockedDecrement(&held->uiRefCount) == 0)
            held->DeleteThis(1);
    }

    T* object;
};

struct Child;

template <class T>
struct SimpleArray
{
    T operator[](uint32_t index) const { return items[index]; }

    T* items;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t count;
};

class Node : public BSNavmesh
{
};

extern bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(Child* child, NiPointer<Node>* result) throw();
extern void BSNavmesh_ClearAllObstacles(Node* node, bool value) throw();

struct Group
{
    uint8_t pad00[0x128];
    SimpleArray<Child*> children;
};

struct GroupList
{
    uint8_t pad00[0x18];
    SimpleArray<Group*> groups;
};

uint32_t ClearObstaclesFtor_operator_call(void* unused1, void* unused2, GroupList** list)
{
    for (uint32_t i = 0; i < (*list)->groups.count; ++i)
    {
        for (uint32_t j = 0; j < (*list)->groups.items[i]->children.count; ++j)
        {
            NiPointer<Node> node;
            Child** children = (*list)->groups.items[i]->children.items;
            if (BSNavmeshInfo_GetNavMesh_BSTSmartPointer(children[j], &node))
                BSNavmesh_ClearAllObstacles(node.object, true);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ClearObstaclesFtor_operator_call

// @f4 0x140762d90  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:2304
namespace ns_DebugTextPrinterFunctor_operator_call_ObstacleTaskData {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void ObstacleTaskData_PrintDebugText(unsigned __int64, unsigned int, unsigned __int64);

unsigned int DebugTextPrinterFunctor_operator_call_ObstacleTaskData(Object* apThis, void*, unsigned __int64 apTaskData)
{
	ObstacleTaskData_PrintDebugText(apTaskData, 0, apThis->u0);
	return BSContainer::Continue;
}
}   // namespace ns_DebugTextPrinterFunctor_operator_call_ObstacleTaskData

// @f4 0x140762ed0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ObstacleTaskData {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_ObstacleTaskData(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ObstacleTaskData

// @f4 0x140762f20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSNavmeshReferenceObstacleArray {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSNavmeshReferenceObstacleArray(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSNavmeshReferenceObstacleArray

// @f4 0x140762f90
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkNPCollisionObject_BSTSetKeyValuePolicy {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_bhkNPCollisionObject_BSTSetKeyValuePolicy(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkNPCollisionObject_BSTSetKeyValuePolicy

// @f4 0x140762fe0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkNPCollisionObject_BSNavmeshObstacleData {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_bhkNPCollisionObject_BSNavmeshObstacleData(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkNPCollisionObject_BSNavmeshObstacleData

// @f4 0x140763050
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpEventHandlerInput_NavMeshObstacleManager {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfNavMeshObstacleManager; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfNavMeshObstacleManager(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpEventHandlerInput_NavMeshObstacleManager

// @f4 0x140763090
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpBodyId_NavMeshObstacleManager {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_MemberSlot_scalar_deleting_dtor_NavMeshObstacleManager(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x28);
    }
    return self;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpBodyId_NavMeshObstacleManager

// @f4 0x1407630d0
namespace ns_NiPointer_BSNavmeshObstacleData_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_BSNavmeshObstacleData_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_BSNavmeshObstacleData_scalar_deleting_dtor

// @f4 0x140763140
namespace ns_BSNavmeshReferenceObstacleArray_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Count of live reference-counted objects (NiRefObject::ms_uiObjects).
extern long NiRefObject_ms_uiObjects;

// Base of reference-counted engine objects.
class NiRefObject
{
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    long refCount;  // 0x08
};

struct ObstacleList;

void BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(ObstacleList* list) throw();

// Array of obstacle references (torn down by BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor).
struct ObstacleList
{
    ~ObstacleList() { BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(this); }

    uint8_t data[0x18];
};

// Navmesh obstacles contributed by one reference.
class BSNavmeshReferenceObstacleArray : public NiRefObject
{
public:
    virtual ~BSNavmeshReferenceObstacleArray() {}

    BSNavmeshReferenceObstacleArray* BSNavmeshReferenceObstacleArray_scalar_deleting_dtor(uint32_t flags);

    uint64_t unk10;
    ObstacleList obstacles;  // 0x18
};

// Deleting destructor: destroys the object and frees it when asked to.
BSNavmeshReferenceObstacleArray* BSNavmeshReferenceObstacleArray::BSNavmeshReferenceObstacleArray_scalar_deleting_dtor(uint32_t flags)
{
    this->BSNavmeshReferenceObstacleArray::~BSNavmeshReferenceObstacleArray();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSNavmeshReferenceObstacleArray_scalar_deleting_dtor

// @f4 0x1407631e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_Add

// @f4 0x140763240  bscore/BSTArray.inl:584

// The array object: the heap block and its capacity, followed by the element count.
struct PointerSlotArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends a copy of `entry`, growing the array first when it is full, and returns its index.
uint32_t BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_Add_NavMeshObstacleManager(PointerSlotArray* array, const PointerEntry& entry)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(entry));
    if (index != uint32_t(-1))
    {
        new (static_cast<PointerEntry*>(array->storage.data) + index) PointerEntry(entry);
    }
    return index;
}

// @f4 0x1407632a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
struct Object;
struct Arg1;
struct Elem2_8;
struct NavMesh;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	NavMesh* p0;
};

struct Elem2_8
{
	NavMesh* p0;
};

struct NavMesh
{
	char pad00[0x30];
	volatile long u30;
};

unsigned int BSTArray_Add_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(Object* apThis, Arg1* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->p0 = aValue->p0;
	NavMesh* v2 = aValue->p0;
	if (v2)
	{
	_InterlockedIncrement(&v2->u30);
	}
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x140763310  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSScrapArrayAllocator_Add {

// src: RTTI (class key)
class BSNavmeshObstacleData : public NiRefObject {
};


// BSTArray<NiPointer<BSNavmeshObstacleData>, BSScrapArrayAllocator>
struct BSNavmeshObstacleDataNiPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<BSNavmeshObstacleData>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmeshObstacleDataNiPtrArrayScrap::Add(const NiPointer<BSNavmeshObstacleData>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<BSNavmeshObstacleData>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<BSNavmeshObstacleData>*>(data)[index]) NiPointer<BSNavmeshObstacleData>(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSScrapArrayAllocator_Add

// @f4 0x140763380  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_Add {

// src: RTTI (class key)
class BSNavmeshObstacleData : public NiRefObject {
};


// BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>
struct BSNavmeshObstacleDataNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<BSNavmeshObstacleData>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmeshObstacleDataNiPtrArray::Add(const NiPointer<BSNavmeshObstacleData>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<BSNavmeshObstacleData>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<BSNavmeshObstacleData>*>(data)[index]) NiPointer<BSNavmeshObstacleData>(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_Add

// @f4 0x140763400  bscore/BSTArray.inl:731
namespace ns_BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_AddUninitialized {
struct ObstacleTaskData;  // ObstacleTaskData

// BSTArray<ObstacleTaskData*, BSTArrayHeapAllocator>
struct ObstacleTaskDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ObstacleTaskDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ObstacleTaskData*));
}
}   // namespace ns_BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140763440  bscore/BSTArray.inl:731
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_AddUninitialized_NavMeshObstacleManager {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_AddUninitialized_NavMeshObstacleManager

// @f4 0x140763480  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
struct BSTSmartPointerNavMeshBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerNavMeshBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerNavMeshBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x1407634c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NiPointer_BSNavmeshObstacleData_BSScrapArrayAllocator {
struct NiPointerBSNavmeshObstacleData;  // NiPointer<BSNavmeshObstacleData>
class ScrapHeap;

// BSTArray<NiPointer<BSNavmeshObstacleData>, BSScrapArrayAllocator>
struct NiPointerBSNavmeshObstacleDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSNavmeshObstacleDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSNavmeshObstacleData>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NiPointer_BSNavmeshObstacleData_BSScrapArrayAllocator

// @f4 0x140763500  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NiPointer_BSNavmeshObstacleData {
struct NiPointerBSNavmeshObstacleData;  // NiPointer<BSNavmeshObstacleData>

// BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>
struct NiPointerBSNavmeshObstacleDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSNavmeshObstacleDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSNavmeshObstacleData>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NiPointer_BSNavmeshObstacleData

// @f4 0x140763540  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ObstacleTaskData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ObstacleTaskData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ObstacleTaskData

// @f4 0x140763590  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSNavmeshReferenceObstacleArray {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSNavmeshReferenceObstacleArray(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSNavmeshReferenceObstacleArray

// @f4 0x1407635e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_bhkNPCollisionObject_BSTSetKeyValuePolicy {
// BSTScatterTableHeapAllocator_Allocate_bhkNPCollisionObject_BSTSetKeyValuePolicy: allocator callback. Allocates room for a_count 16-byte elements from the pool,
// setting the pool up first if needed.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, unsigned __int64 a_size, unsigned int a_alignment, bool a_aligned);

struct Element16
{
    unsigned char pad00[0x10];
};

struct Element16Allocator
{
    void* BSTScatterTableHeapAllocator_Allocate_bhkNPCollisionObject_BSTSetKeyValuePolicy(unsigned int a_count);
};

void* Element16Allocator::BSTScatterTableHeapAllocator_Allocate_bhkNPCollisionObject_BSTSetKeyValuePolicy(unsigned int auiCount)
{
    if (MemoryManager_Instance_uiinitFence.state != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * sizeof(Element16), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_bhkNPCollisionObject_BSTSetKeyValuePolicy

// @f4 0x140763630  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_bhkNPCollisionObject_BSNavmeshObstacleData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_bhkNPCollisionObject_BSNavmeshObstacleData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_bhkNPCollisionObject_BSNavmeshObstacleData

// @f4 0x140763880  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_Clear {
struct ObstacleTaskData;  // ObstacleTaskData

// BSTArray<ObstacleTaskData*, BSTArrayHeapAllocator>
struct ObstacleTaskDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ObstacleTaskDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_Clear

// @f4 0x1407638b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_Clear_NavMeshObstacleManager {
// A dynamic array of pointers (BSTArray<T*, BSTArrayHeapAllocator>): the block,
// its capacity and the element count, nothing else.
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers and need no destructor, so
// only the block is released, and only when freeMemory is set.
void BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_Clear(PtrArray* array, bool abFreeMemory)
{
    if (array->data) {
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_Clear_NavMeshObstacleManager

// @f4 0x1407638e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
class NavMesh
{
public:
    virtual void* Delete(uint32_t flags);
    char pad[0x28];
    volatile long refCount;     // 0x30
};

class Elem
{
public:
    ~Elem() throw()
    {
        NavMesh* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Delete(1);
    }
    NavMesh* ptr;
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    void Deallocate();
    ScrapHeap* heap;                 // 0x00
    Elem* data;       // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

void BSTArray_Clear_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(ScrapArray* array, bool abFreeMemory)
{
    Elem* e = array->data;
    if (e)
    {
        uint32_t n = array->base.size;
        if (n)
        {
            for (uint64_t i = n; i != 0; --i, ++e)
                e->~Elem();
        }
        if (abFreeMemory)
            array->Deallocate();
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x140763960  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_Clear

// @f4 0x140763b40  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ObstacleTaskData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ObstacleTaskData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ObstacleTaskData

// @f4 0x140763b80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSNavmeshReferenceObstacleArray {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSNavmeshReferenceObstacleArray(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSNavmeshReferenceObstacleArray

// @f4 0x140763bc0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkNPCollisionObject_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_bhkNPCollisionObject_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkNPCollisionObject_BSTSetKeyValuePolicy

// @f4 0x140763c00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkNPCollisionObject_BSNavmeshObstacleData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_bhkNPCollisionObject_BSNavmeshObstacleData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkNPCollisionObject_BSNavmeshObstacleData

// @f4 0x140763cc0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
class TESFileArray;
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    long refCount;
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    virtual ~NavMesh();
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    T* ptr;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> MeshPointer;

template<>
// src: PC_PDB_2019 0x140763cc0
void BSTArray<MeshPointer, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    MeshPointer* first = static_cast<MeshPointer*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~MeshPointer();
}
}   // namespace ns_BSTArray_DestructItems_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x140763d10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSNavmeshObstacleData {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_DestructItems_BSNavmeshObstacleData(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_BSNavmeshObstacleData

// @f4 0x140763f00  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSNavmeshReferenceObstacleArray {
// BSTHashMapBase_GetAt_BSNavmeshReferenceObstacleArray: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_NavMeshObstacleManager_4(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_GetAt_BSNavmeshReferenceObstacleArray(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_GetAt_BSNavmeshReferenceObstacleArray(const uint32_t& aKey, void* aValue)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_NavMeshObstacleManager_4(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSNavmeshReferenceObstacleArray

// @f4 0x140763f60  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_bhkNPCollisionObject {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_NavMeshObstacleManager_3(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_NavMeshObstacleManager_3(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_bhkNPCollisionObject(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_bhkNPCollisionObject

// @f4 0x140763fc0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager_5 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_NavMeshObstacleManager_5(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_NavMeshObstacleManager_5(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager_5

// @f4 0x140764020  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager_6 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_NavMeshObstacleManager_6(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_NavMeshObstacleManager_6(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager_6

// @f4 0x140764080  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager_7 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_NavMeshObstacleManager_7(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_NavMeshObstacleManager_7(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager_7

// @f4 0x140764130  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager_8 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_NavMeshObstacleManager_8(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_NavMeshObstacleManager_8

// @f4 0x140764190  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_ObstacleTaskData {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t m_next;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_uint_ObstacleTaskData(HashTable* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_ObstacleTaskData

// @f4 0x140764220  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ObstacleTaskData_BSTScatterTableScrapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_ObstacleTaskData_BSTScatterTableScrapAllocator(const HashMap* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ObstacleTaskData_BSTScatterTableScrapAllocator

// @f4 0x1407642b0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSNavmeshReferenceObstacleArray {
// BSTScatterTableBase_GetAtImpl_BSNavmeshReferenceObstacleArray: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_NavMeshObstacleManager_4(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSNavmeshReferenceObstacleArray(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSNavmeshReferenceObstacleArray(const uint32_t& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_NavMeshObstacleManager_4(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSNavmeshReferenceObstacleArray

// @f4 0x140764300  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_bhkNPCollisionObject_BSTSetKeyValuePolicy {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct Entry {
    uint64_t val;
    Entry* next;
};

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;
    uint64_t f18;
    Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find(const uint64_t* key, uint64_t* out);
};

bool Table::Find(const uint64_t* aKey, uint64_t* aValue) {
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, *aKey, 0);
    Entry* found = 0;
    if (entries) {
        Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *aKey;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_bhkNPCollisionObject_BSTSetKeyValuePolicy

// @f4 0x140764390  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_bhkNPCollisionObject_BSNavmeshObstacleData {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed); // CRC-32 of an 8-byte key

struct Entry;

// A hash table keyed by 8-byte values.
struct Table
{
    Entry* BSTScatterTableKernel_GetAt_NavMeshObstacleManager_3(Entry* entries, uint32_t hash, const uint64_t* key, uint64_t value); // looks the key up
    Entry* BSTScatterTableBase_GetAtImpl_bhkNPCollisionObject_BSNavmeshObstacleData(const uint64_t* key, uint64_t value);

    uint8_t          unk00[0x20];
    Entry* entries; // 0x20
};

// Hashes the key and looks it up.
Entry* Table::BSTScatterTableBase_GetAtImpl_bhkNPCollisionObject_BSNavmeshObstacleData(const uint64_t* aKey, uint64_t aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return BSTScatterTableKernel_GetAt_NavMeshObstacleManager_3(entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_bhkNPCollisionObject_BSNavmeshObstacleData

// @f4 0x1407643f0  shared/pathfinding/obstacle/NavMeshObstacleManager.h:361
namespace ns_NavMeshObstacleManager_GetBackgroundTaskCount {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

typedef volatile long InterlockedCount;

class BSSafeSleep {
public:
    BSSafeSleep() : yields(0) {}

    void Wait()
    {
        if (yields < 10000) {
            ++yields;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

private:
    unsigned int yields;
};

struct ObstacleTaskData;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class NavMeshObstacleManager {
    unsigned char obstacleState[0x270];
    BSTArray<ObstacleTaskData*> BackgroundTasks;
    BSTArray<ObstacleTaskData*> ProcessedTasks;
    BSSpinLock ProcessedTaskLock;

    unsigned int GetBackgroundTaskCount();
};

// src: PC_PDB_2019 0x1407643f0
unsigned int NavMeshObstacleManager::GetBackgroundTaskCount()
{
    BSSpinLock& lock = ProcessedTaskLock;
    const unsigned long thread = GetCurrentThreadId();
    InterlockedCount* const count = reinterpret_cast<InterlockedCount*>(&lock.lockCount);
    if (lock.owningThread == thread) {
        _InterlockedIncrement(count);
    } else {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(count, 1, 0) != 0)
            sleeper.Wait();
        lock.owningThread = thread;
        _mm_mfence();
    }
    const unsigned int taskCount = BackgroundTasks.size;
    lock.Unlock();
    return taskCount;
}
}   // namespace ns_NavMeshObstacleManager_GetBackgroundTaskCount

// @f4 0x1407644e0  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_bhkNPCollisionObject {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains(Owner* owner, const uint64_t& arElem)
{
    return owner->table.find(arElem) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_bhkNPCollisionObject

// @f4 0x140764570  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ObstacleTaskData {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_ObstacleTaskData(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ObstacleTaskData

// @f4 0x1407645d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSNavmeshReferenceObstacleArray {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BSNavmeshReferenceObstacleArray(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSNavmeshReferenceObstacleArray

// @f4 0x140764630  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObject_BSTSetKeyValuePolicy {
// Scatter-table entry: key plus the link to the next entry in its bucket.
// src: PDB 1.10.155 (BSTScatterTableEntry<bhkNPCollisionObject const *,...,BSTSetKeyValuePolicy>)
struct ObstacleTableEntry
{
    const void* Item;               // offset 0
    ObstacleTableEntry* pNext;      // offset 8
};

// Scatter-table kernel: tracks the free-list state of the table.
// src: PDB 1.10.155 (BSTScatterTableKernel<BSTScatterTableTraits<...>,8>)
struct ObstacleTableKernel
{
    char reserved;                  // offset 0
    unsigned int uiSize;            // offset 4
    unsigned int uiFree;            // offset 8
    unsigned int uiLastFree;        // offset 0xC
    ObstacleTableEntry* pTerminator; // offset 0x10

    ObstacleTableEntry* BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObject_BSTSetKeyValuePolicy(ObstacleTableEntry* apTable);
};

// Returns an unused entry from the table's free list, or null when none is free.
ObstacleTableEntry* ObstacleTableKernel::BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObject_BSTSetKeyValuePolicy(ObstacleTableEntry* apTable)
{
    unsigned int freeCount = uiFree;
    ObstacleTableEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;
        do
        {
            uiLastFree = mask & (uiLastFree - 1);
            ObstacleTableEntry* entry = &apTable[uiLastFree];
            if (entry->pNext == nullptr)
                result = entry;
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObject_BSTSetKeyValuePolicy

// @f4 0x140764680  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObject_BSNavmeshObstacleData {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObject_BSNavmeshObstacleData(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObject_BSNavmeshObstacleData

// @f4 0x140764760  shared/pathfinding/obstacle/NavMeshObstacleManager.h:351
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct SpinCounter
{
    uint32_t count;
};

class NavMeshObstacleManager
{
public:
    unsigned int GetProcessedTaskCount();

private:
    uint8_t m_bUpdateAllObstacles;
    uint64_t m_kFormIDMap[6];
    uint64_t m_kQueuedRefsToAdd[3];
    uint64_t m_kQueuedRefsToRemove[3];
    uint64_t m_kObstaclesUpdate[3];
    uint64_t m_kObstaclesToAddToUpdate[3];
    uint64_t m_kObstaclesToRemoveFromUpdate[3];
    uint64_t m_kColObjToObstacleMap[6];
    uint64_t m_kRemoveSignalSet[6];
    uint64_t m_kLostCollisionObjectSet[6];
    uint64_t m_kQueuedClosedDoor[3];
    uint64_t m_kQueuedOpenDoor[3];
    uint64_t m_kQueuedRemovedDoor[3];
    uint64_t m_kOpenDoorMap[6];
    uint64_t m_kClosedDoorMap[6];
    uint64_t m_kObstacleTaskletJobber[11];
    uint64_t m_kCurrentNavMeshTaskMap[6];
    uint64_t m_kBackgroundTasks[3];
    uint64_t m_kProcessedTasksData;
    uint64_t m_kProcessedTasksCapacity;
    uint32_t m_uiProcessedTaskCount;
    uint32_t m_uiProcessedTaskPad;
    BSSpinLock ProcessedTaskLock;
};

// src: PC_PDB_2019 0x140764760
unsigned int NavMeshObstacleManager::GetProcessedTaskCount()
{
    uint32_t threadId = GetCurrentThreadId();
    if (ProcessedTaskLock.owningThread == threadId)
    {
        _InterlockedIncrement((long*)&ProcessedTaskLock.lockCount);
    }
    else
    {
        SpinCounter spins = { 0 };
        while (_InterlockedCompareExchange((long*)&ProcessedTaskLock.lockCount, 1, 0) != 0)
        {
            if (spins.count < 10000)
            {
                ++spins.count;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        ProcessedTaskLock.owningThread = threadId;
        _mm_mfence();
    }

    uint32_t result = m_uiProcessedTaskCount;
    ProcessedTaskLock.Unlock();
    return result;
}

// @f4 0x140764910  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_bhkNPCollisionObject_Hash_NavMeshObstacleManager {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_bhkNPCollisionObject_Hash_NavMeshObstacleManager(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_bhkNPCollisionObject_Hash_NavMeshObstacleManager

// @f4 0x140764b20  bscore/BSTArray.inl:1478
namespace ns_BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_MoveItems

// @f4 0x140764b50  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_MoveItems {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESObjectREFRPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(TESObjectREFR*));
}
}   // namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_MoveItems

// @f4 0x140764b80  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_MoveItems {
struct NiPointerBSNavmeshObstacleData;  // NiPointer<BSNavmeshObstacleData>

// BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>
struct NiPointerBSNavmeshObstacleDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSNavmeshObstacleDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<BSNavmeshObstacleData>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_MoveItems

// @f4 0x140764bb0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ObstacleTaskData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ObstacleTaskData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ObstacleTaskData

// @f4 0x140764bc0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSNavmeshReferenceObstacleArray {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSNavmeshReferenceObstacleArray()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSNavmeshReferenceObstacleArray

// @f4 0x140764bd0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObject_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObject_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObject_BSTSetKeyValuePolicy

// @f4 0x140764be0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObject_BSNavmeshObstacleData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObject_BSNavmeshObstacleData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObject_BSNavmeshObstacleData

// @f4 0x140764bf0  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_ObstacleTaskData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_ObstacleTaskData(void*);

void BSTHashMapBase_QContainsKey_ObstacleTaskData(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_ObstacleTaskData(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_ObstacleTaskData

// @f4 0x140764c00  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_BSNavmeshReferenceObstacleArray {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BSNavmeshReferenceObstacleArray(void*);

void BSTHashMapBase_QContainsKey_BSNavmeshReferenceObstacleArray(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BSNavmeshReferenceObstacleArray(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSNavmeshReferenceObstacleArray

// @f4 0x140764c10  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_ObstacleTaskData {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey_ObstacleTaskData(HashTable* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_ObstacleTaskData

// @f4 0x140764c70  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_BSNavmeshReferenceObstacleArray {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey_BSNavmeshReferenceObstacleArray(HashTable* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BSNavmeshReferenceObstacleArray

// @f4 0x140764cd0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_ObstacleTaskData {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl_ObstacleTaskData(HashTable* table, const unsigned int* aKey)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_ObstacleTaskData

// @f4 0x140764d60  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSNavmeshReferenceObstacleArray {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl_BSNavmeshReferenceObstacleArray(HashTable* table, const unsigned int* aKey)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSNavmeshReferenceObstacleArray

// @f4 0x140764f70  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ObstacleTaskData {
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
extern "C" void BSTScatterTableKernel_SetAt_ObstacleTaskData_BSTScatterTableHeapAllocator(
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
    void BSTScatterTableBase_Rehash_ObstacleTaskData();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_ObstacleTaskData() {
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
                BSTScatterTableKernel_SetAt_ObstacleTaskData_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ObstacleTaskData

// @f4 0x140765080  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSNavmeshReferenceObstacleArray {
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
extern "C" void BSTScatterTableKernel_SetAt_NiPointer_BSNavmeshReferenceObstacleArray_BSTScatterTableHeapAllocator(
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
    void BSTScatterTableBase_Rehash_BSNavmeshReferenceObstacleArray();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BSNavmeshReferenceObstacleArray() {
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
                BSTScatterTableKernel_SetAt_NiPointer_BSNavmeshReferenceObstacleArray_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSNavmeshReferenceObstacleArray

// @f4 0x140765190  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy* next;
};

struct Table_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy* entries;
};

void BSTScatterTableKernel_SetAt_bhkNPCollisionObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy* table, Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy* source);

void BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy* entries = (Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_bhkNPCollisionObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy

// @f4 0x1407652a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSNavmeshObstacleData {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_NavMeshObstacleManager_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSNavmeshObstacleData();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSNavmeshObstacleData() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_NavMeshObstacleManager_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSNavmeshObstacleData

// @f4 0x1407653d0  bscore/BSTArray.inl:1040
void BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x140765430  bscore/BSTArray.inl:1040
void BSTArray_TESObjectREFR_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x140765490  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_ObstacleTaskData {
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
bool BSTScatterTableKernel_ConditionalRemoveAt_ObstacleTaskData(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_ObstacleTaskData(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_ObstacleTaskData(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_ObstacleTaskData

// @f4 0x1407654e0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSNavmeshReferenceObstacleArray {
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
bool BSTScatterTableKernel_ConditionalRemoveAt_BSNavmeshReferenceObstacleArray(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BSNavmeshReferenceObstacleArray(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSNavmeshReferenceObstacleArray(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSNavmeshReferenceObstacleArray

// @f4 0x140765530  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_bhkNPCollisionObject {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSNavmeshObstacleData(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_bhkNPCollisionObject(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSNavmeshObstacleData(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_bhkNPCollisionObject

// @f4 0x140765580  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_ObstacleTaskData {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_ObstacleTaskData(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_ObstacleTaskData(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_ObstacleTaskData(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_ObstacleTaskData

// @f4 0x1407655a0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSNavmeshReferenceObstacleArray {

void* BSTScatterTableKernel_ConditionalRemoveAt_BSNavmeshReferenceObstacleArray(void* p1, void* p2, void* p3, void* p4, Scratch* scratch);

void* BSTScatterTableKernel_Remove_BSNavmeshReferenceObstacleArray(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    Scratch functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSNavmeshReferenceObstacleArray(self, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSNavmeshReferenceObstacleArray

// @f4 0x1407655c0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_bhkNPCollisionObject_BSTSetKeyValuePolicy {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSTSetKeyValuePolicy(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_bhkNPCollisionObject_BSTSetKeyValuePolicy(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSTSetKeyValuePolicy(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_bhkNPCollisionObject_BSTSetKeyValuePolicy

// @f4 0x1407655e0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_bhkNPCollisionObject_BSNavmeshObstacleData {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSNavmeshObstacleData(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_bhkNPCollisionObject_BSNavmeshObstacleData(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSNavmeshObstacleData(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_bhkNPCollisionObject_BSNavmeshObstacleData

// @f4 0x140765600  bscore/BSTArray.inl:1076
namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_TESObjectREFR_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_TESObjectREFR_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1407656a0  bscore/bstset.h:84
namespace ns_BSTSetBase_RemoveElement_bhkNPCollisionObject {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSTSetKeyValuePolicy(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement_bhkNPCollisionObject(UnkOwner* owner, uint64_t* arElem)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *arElem, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSTSetKeyValuePolicy(table, table->unk20, hash, arElem, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_bhkNPCollisionObject

// @f4 0x1407656f0  bscore/BSTArray.inl:1146
void BSTArray_ObstacleTaskData_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140765750  bscore/BSTArray.inl:1121
namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1407657e0  bscore/BSTArray.inl:1146
void BSTArray_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140765840  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSNavmeshObstacleData {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_RemoveFast_BSNavmeshObstacleData(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_RemoveFast_BSNavmeshObstacleData(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = size - aiIndex - aiHowMany;
	uint32_t moveCount = tail < aiHowMany ? tail : aiHowMany;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i)
		items[i].Release();
	MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSNavmeshObstacleData

// @f4 0x1407658e0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_ObstacleTaskData {
void BSCRC32_GenerateCRC_2(unsigned int* aiCRC, unsigned int key, unsigned int seed);

struct ObstacleTaskData;

struct ObstacleScatterTable
{
    char reserved[0x20];
    void* pTable;
};

__int64 BSTScatterTableKernel_ConditionalRemoveAt_ObstacleTaskData(ObstacleScatterTable* self, void* pTable, unsigned int crc, unsigned int* aKey,
                      AlwaysMatchFunctor* functor);

// BSTScatterTableBase<ObstacleTaskData>::RemoveImpl  // src: PDB 1.10.155
__int64 BSTScatterTableBase_RemoveImpl_ObstacleTaskData(ObstacleScatterTable* self, unsigned int* aKey)
{
    AlwaysMatchFunctor functor;
    unsigned int aiCRC;
    BSCRC32_GenerateCRC_2(&aiCRC, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_ObstacleTaskData(self, self->pTable, aiCRC, aKey, &functor);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_ObstacleTaskData

// @f4 0x140765930  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSNavmeshReferenceObstacleArray {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSNavmeshReferenceObstacleArray(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BSNavmeshReferenceObstacleArray(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSNavmeshReferenceObstacleArray(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSNavmeshReferenceObstacleArray

// @f4 0x140765980  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_bhkNPCollisionObject_BSTSetKeyValuePolicy {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSTSetKeyValuePolicy(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_bhkNPCollisionObject_BSTSetKeyValuePolicy(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSTSetKeyValuePolicy(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_bhkNPCollisionObject_BSTSetKeyValuePolicy

// @f4 0x1407659d0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_bhkNPCollisionObject_BSNavmeshObstacleData {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSNavmeshObstacleData(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_bhkNPCollisionObject_BSNavmeshObstacleData(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObject_BSNavmeshObstacleData(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_bhkNPCollisionObject_BSNavmeshObstacleData

// @f4 0x140765a60  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_ObstacleTaskData_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ObstacleTaskData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_ObstacleTaskData_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ObstacleTaskData(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_ObstacleTaskData_BSTScatterTableHeapAllocator

// @f4 0x140765bb0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_BSNavmeshReferenceObstacleArray_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSNavmeshReferenceObstacleArray(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_NiPointer_BSNavmeshReferenceObstacleArray_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSNavmeshReferenceObstacleArray(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_BSNavmeshReferenceObstacleArray_BSTScatterTableHeapAllocator

// @f4 0x140765d00  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_bhkNPCollisionObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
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
bool BSTScatterTableKernel_SetAt_bhkNPCollisionObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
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
}   // namespace ns_BSTScatterTableKernel_SetAt_bhkNPCollisionObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140765ea0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NavMeshObstacleManager_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObject_BSNavmeshObstacleData(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_NavMeshObstacleManager_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObject_BSNavmeshObstacleData(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_NavMeshObstacleManager_2

// @f4 0x140765ff0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_ObstacleTaskData_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_ObstacleTaskData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_ObstacleTaskData(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_ObstacleTaskData_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_ObstacleTaskData_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_ObstacleTaskData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_ObstacleTaskData_BSTScatterTableHeapAllocator

// @f4 0x140766080  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_NiPointer_BSNavmeshReferenceObstacleArray {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiPointer_BSNavmeshReferenceObstacleArray_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSNavmeshReferenceObstacleArray(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_NiPointer_BSNavmeshReferenceObstacleArray(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_NiPointer_BSNavmeshReferenceObstacleArray_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSNavmeshReferenceObstacleArray(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_NiPointer_BSNavmeshReferenceObstacleArray

// @f4 0x140766110  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_bhkNPCollisionObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy(HashMap* map);

void BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_bhkNPCollisionObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSTSetKeyValuePolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1407661a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_NavMeshObstacleManager_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NavMeshObstacleManager(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSNavmeshObstacleData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_NavMeshObstacleManager_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NavMeshObstacleManager(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_bhkNPCollisionObject_BSNavmeshObstacleData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NavMeshObstacleManager_2

// @f4 0x1407663d0  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hknpEventHandlerInput_NavMeshObstacleManager {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
    void (*unknown018)(uint64_t);
    int32_t unknown020;
};

void hkSignal2_MemberSlot_call_hknpEventHandlerInput_NavMeshObstacleManager(Object* object)
{
    object->unknown018(object->unknown010 + object->unknown020);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpEventHandlerInput_NavMeshObstacleManager

// @f4 0x1407663e0  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hknpBodyId_NavMeshObstacleManager {
// Fires a signal slot that is bound to a member of NavMeshObstacleManager. This
// pack's RTTI owner string (src: RTTI) puts it at virtual function slot 2 of the
// member slot of the two argument signal carrying a world pointer and a body
// identifier, so this is the navigation system's listener being fired by a physics
// body report.
//
// The slot, as evidenced by these 23 bytes:
//   +0x10  a pointer that a signed count is added to: the bound object.
//   +0x18  the address actually called, taken straight out of memory. A call
//          through the object's own table would read the table first, so this is a
//          per slot callable - which is why the pack lists no callees.
//   +0x20  a signed 32 bit value, sign extended before the add: the adjustment
//          applied to the bound object, so the callable is entered with the
//          adjusted address rather than with this object.
//   +0x08  is never read here, so only that something sits between the table
//          pointer and the bound object is implied, not what it holds.
// The slot holds three separate fields rather than one pointer to member: that
// representation keeps the adjustment below the function address, and here the
// adjustment sits above it.
//
// The frame is 32 bytes of call home space and nothing else, and the callable is
// entered with a real call rather than the tail jump this body would otherwise
// allow. That is the by value handle: a class typed argument of register size keeps
// the call a call while the value itself never leaves its register. The owner string
// names that argument as a struct type, and the frame is where even that shows;
// nothing here reads it, so its layout is not evidenced beyond being a struct of
// register size passed by value.
//
// Nothing about the receiving class enters this function - the bound object is
// reached through the slot and never cast, and the payload is only forwarded - so
// the code a slot bound to a navigation obstacle manager emits is the code a slot
// bound to any other class emits. That is why this function and the identically
// typed physics interface slot are the same 23 bytes: one adapter shape, instantiated
// per receiving class, with nothing in it about what it is bound to. The world
// pointer is spelled a class and the body identifier a struct because that is how the
// owner string encodes them, which is a claim about the signature rather than about
// the code: the two spellings compile alike here.

class hknpWorld;


// A two argument signal slot bound to a member of NavMeshObstacleManager: the same
// signal shape as the physics interface's, and so the same fields, but a slot of
// its own.
struct hkNavMeshObstacleBodySlot2
{
    typedef void (*hkSignalSlotFn)(void* object, hknpWorld* world, hknpBodyId bodyId);

    void hkSignal2_MemberSlot_call_hknpBodyId_NavMeshObstacleManager(hknpWorld* world, hknpBodyId bodyId);

    void* m_table;              // +0x00  where this slot's own table pointer sits: the owner string
                                //        puts this function at virtual function slot 2
    void* m_next;               // +0x08  not touched by this function
    char* m_object;             // +0x10  the bound object
    hkSignalSlotFn m_function;  // +0x18  the callable
    int m_offset;               // +0x20  signed adjustment to m_object
};

void hkNavMeshObstacleBodySlot2::hkSignal2_MemberSlot_call_hknpBodyId_NavMeshObstacleManager(hknpWorld* p0, hknpBodyId p1)
{
    m_function(m_object + m_offset, p0, p1);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpBodyId_NavMeshObstacleManager

// @f4 0x140766490  Havok/common/base/types/hkSignalSlots.hxx:61
namespace ns_hkSignal2_MemberSlot_matchMethod_hknpEventHandlerInput_NavMeshObstacleManager {
struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_hknpEventHandlerInput_NavMeshObstacleManager(hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self* self, hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2* methodData, uint32_t methodLength)
{
    uint8_t typeMatch = (methodLength == 0x10);
    uint64_t value = methodData->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || methodData->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_hknpEventHandlerInput_NavMeshObstacleManager

// @f4 0x1407664d0  Havok/common/base/types/hkSignalSlots.hxx:61
namespace ns_hkSignal2_MemberSlot_matchMethod_hknpBodyId_NavMeshObstacleManager {
struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_hknpBodyId_NavMeshObstacleManager(hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self* self, hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2* methodData, uint32_t methodLength)
{
    uint8_t typeMatch = (methodLength == 0x10);
    uint64_t value = methodData->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || methodData->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_hknpBodyId_NavMeshObstacleManager

// @f4 0x142a64d40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleManager

// @f4 0x142a64d50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleManager

// @f4 0x142a64d60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleManager

// @f4 0x142a64d70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshObstacleManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshObstacleManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshObstacleManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshObstacleManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshObstacleManager

// @f4 0x142a64d80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NavMeshObstacleManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NavMeshObstacleManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NavMeshObstacleManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NavMeshObstacleManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NavMeshObstacleManager

// @f4 0x142a64d90  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:270
extern uint32_t AddObstaclesLock_uiLockCount;

void init_AddObstaclesLock()
{
    AddObstaclesLock_uiLockCount = 0;
}

// @f4 0x142a64da0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_NavMeshObstacleManager {
extern float DEG_1_NavMeshObstacleManager;
extern float DEG_15_NavMeshObstacleManager;

// Derives one global setting from another at startup.
void init_DEG_15_NavMeshObstacleManager()
{
    DEG_15_NavMeshObstacleManager = DEG_1_NavMeshObstacleManager * 15.0f;
}
}   // namespace ns_init_DEG_15_NavMeshObstacleManager

// @f4 0x142a64dc0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_NavMeshObstacleManager {
extern float DEG_TO_RAD_NavMeshObstacleManager;
extern float DEG_1_NavMeshObstacleManager;

void init_DEG_1_NavMeshObstacleManager()
{
    DEG_1_NavMeshObstacleManager = DEG_TO_RAD_NavMeshObstacleManager;
}
}   // namespace ns_init_DEG_1_NavMeshObstacleManager

// @f4 0x142a64de0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_NavMeshObstacleManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NavMeshObstacleManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NavMeshObstacleManager, 0);
}

// @f4 0x142a64df0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:176
namespace ns_init_LostCollisionSetLock {
extern unsigned char LostCollisionSetLock[];
extern unsigned char atexit_LostCollisionSetLock[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_LostCollisionSetLock()
{
    InitializeCriticalSection(&LostCollisionSetLock);
    atexit_atonexit((void (*)())&atexit_LostCollisionSetLock);
}
}   // namespace ns_init_LostCollisionSetLock

// @f4 0x142a64e20  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:271
extern uint32_t RemoveObstaclesLock_uiLockCount;

void init_RemoveObstaclesLock()
{
    RemoveObstaclesLock_uiLockCount = 0;
}

// @f4 0x142a64e30  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:175
namespace ns_init_UpdateLock_NavMeshObstacleManager {
void BSReadWriteLock_ctor(void* object);
extern char UpdateLock;

void init_UpdateLock_NavMeshObstacleManager()
{
    BSReadWriteLock_ctor(&UpdateLock);
}
}   // namespace ns_init_UpdateLock_NavMeshObstacleManager

// @f4 0x142a64f00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_NavMeshObstacleManager {
extern float fHk2BSScaleSC_NavMeshObstacleManager;
extern float fBS2HkScaleSC_NavMeshObstacleManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_NavMeshObstacleManager()
{
    fBS2HkScaleSC_NavMeshObstacleManager = 1.0f / fHk2BSScaleSC_NavMeshObstacleManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_NavMeshObstacleManager

// @f4 0x142a64f20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshObstacleManager {
extern float DEG_15_NavMeshObstacleManager;
extern float fMaxAngleToConsiderForwardC_NavMeshObstacleManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshObstacleManager()
{
    fMaxAngleToConsiderForwardC_NavMeshObstacleManager = DEG_15_NavMeshObstacleManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshObstacleManager

// @f4 0x142a65100  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_NavMeshObstacleManager {
extern float DEG_1_NavMeshObstacleManager;
extern float fSmallAngleS_NavMeshObstacleManager;

void init_Movement_Constants_fSmallAngleS_NavMeshObstacleManager()
{
    fSmallAngleS_NavMeshObstacleManager = DEG_1_NavMeshObstacleManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_NavMeshObstacleManager

// @f4 0x142a65120  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NavMeshObstacleManager {
extern float DEG_1_NavMeshObstacleManager;
extern float fSmallAngleSpeedS_NavMeshObstacleManager;

void init_Movement_Constants_fSmallAngleSpeedS_NavMeshObstacleManager()
{
    fSmallAngleSpeedS_NavMeshObstacleManager = DEG_1_NavMeshObstacleManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NavMeshObstacleManager

// @f4 0x142a65140  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_NavMeshObstacleManager {
extern float fBS2HkScaleSC_NavMeshObstacleManager;
extern float vBS2HkScaleSC_NavMeshObstacleManager;
extern float vBS2HkScaleSC_m128_f32_1_NavMeshObstacleManager;
extern float vBS2HkScaleSC_m128_f32_2_NavMeshObstacleManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_NavMeshObstacleManager()
{
    vBS2HkScaleSC_NavMeshObstacleManager = fBS2HkScaleSC_NavMeshObstacleManager;
    vBS2HkScaleSC_m128_f32_1_NavMeshObstacleManager = fBS2HkScaleSC_NavMeshObstacleManager;
    vBS2HkScaleSC_m128_f32_2_NavMeshObstacleManager = fBS2HkScaleSC_NavMeshObstacleManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_NavMeshObstacleManager

// @f4 0x142a65170  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_NavMeshObstacleManager {
extern float fHk2BSScaleSC_NavMeshObstacleManager;
extern float vHk2BSScaleSC_NavMeshObstacleManager;
extern float vHk2BSScaleSC_m128_f32_1_NavMeshObstacleManager;
extern float vHk2BSScaleSC_m128_f32_2_NavMeshObstacleManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_NavMeshObstacleManager()
{
    vHk2BSScaleSC_NavMeshObstacleManager = fHk2BSScaleSC_NavMeshObstacleManager;
    vHk2BSScaleSC_m128_f32_1_NavMeshObstacleManager = fHk2BSScaleSC_NavMeshObstacleManager;
    vHk2BSScaleSC_m128_f32_2_NavMeshObstacleManager = fHk2BSScaleSC_NavMeshObstacleManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_NavMeshObstacleManager

// @f4 0x142bbdcd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleManager

// @f4 0x142bbdce0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleManager

// @f4 0x142bbdcf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleManager

// @f4 0x142bbdd00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshObstacleManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshObstacleManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshObstacleManager

// @f4 0x142bbdd10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NavMeshObstacleManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NavMeshObstacleManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NavMeshObstacleManager

// @f4 0x142bbdd20
namespace ns_atexit_LostCollisionSetLock {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION LostCollisionSetLock;

void atexit_LostCollisionSetLock()
{
    DeleteCriticalSection(&LostCollisionSetLock);
}
}   // namespace ns_atexit_LostCollisionSetLock

// @f4 0x142bbddb0
namespace ns_atexit_fObstacleManagerMinHeightS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fObstacleManagerMinHeight:Pathfinding".
extern SettingT<INISettingCollection> fObstacleManagerMinHeightS;

// Exit-time destructor of the INI setting "fObstacleManagerMinHeight:Pathfinding".  src: STRING "fObstacleManagerMinHeight:Pathfinding" (the setting's key)
void DestroyINISetting_fObstacleManagerMinHeight_Pathfinding()
{
    fObstacleManagerMinHeightS.~SettingT();
}
}   // namespace ns_atexit_fObstacleManagerMinHeightS

// @f4 0x142bbddf0
namespace ns_atexit_fObstacleManagerMinWidthS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fObstacleManagerMinWidth:Pathfinding".
extern SettingT<INISettingCollection> fObstacleManagerMinWidthS;

// Exit-time destructor of the INI setting "fObstacleManagerMinWidth:Pathfinding".  src: STRING "fObstacleManagerMinWidth:Pathfinding" (the setting's key)
void DestroyINISetting_fObstacleManagerMinWidth_Pathfinding()
{
    fObstacleManagerMinWidthS.~SettingT();
}
}   // namespace ns_atexit_fObstacleManagerMinWidthS
