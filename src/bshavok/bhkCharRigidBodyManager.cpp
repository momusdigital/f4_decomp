// Functions of bshavok/bhkCharRigidBodyManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSTArray_inst.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include "shared/HashMap.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "NiPointer.h"
#include "shared/ScatterTableEntry.h"
#include "shared/HashEntry.h"
#include "MemoryManager.h"
#include "types/bhkIWorldStepListener.h"
#include "types/hkTaskGraph.h"
#include "types/bhkNPCollisionObject.h"

// @f4 0x141dd4190  bshavok/bhkCharRigidBodyManager.cpp:91
namespace ns_bhkCharRigidBodyManager_RegisterCharRigidBodyController {
class bhkCharRigidBodyController;
class bhkCharRigidBodyManager;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 pointer, unsigned int seed);
}

template <class Key> struct BSTScatterTableDefaultHashPolicy;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits> class BSTScatterTableKernel {
protected:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* endOfChain;
    unsigned char tableState[8];
    Entry* entries;

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    int SetAtIfNotPresent(Entry* entries, unsigned int hash, const Key& key, const Value& value,
                          PreviousValueFunctor& previousValue);
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    friend class bhkCharRigidBodyManager;

    void Rehash();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int slot = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (slot != static_cast<unsigned int>(-1)) {
            new (static_cast<T*>(this->data) + slot) T(value);
        }
    }
};


class bhkCharRigidBodyManager {
public:
    bool RegisterCharRigidBodyController(bhkCharRigidBodyController* controller);

private:
    typedef bhkCharRigidBodyController* Controller;
    typedef BSTScatterTableEntry<Controller, unsigned int, BSTScatterTableDefaultKVStorage> ControllerEntry;
    typedef BSTScatterTableTraits<Controller, unsigned int, BSTScatterTableDefaultKVStorage,
                                 BSTScatterTableDefaultHashPolicy<Controller>,
                                 BSTScatterTableHeapAllocator<ControllerEntry>, 8> ControllerIndexTraits;

    unsigned char managerState[0x10];
    BSTArray<Controller> controllers;
    unsigned char indexState[8];
    BSTScatterTableBase<ControllerIndexTraits> controllerIndices;
};

// src: PC_PDB_2019 0x141dd4190
bool bhkCharRigidBodyManager::RegisterCharRigidBodyController(bhkCharRigidBodyController* apController)
{
    const Controller registeredController = apController;
    const unsigned int index = controllers.GetSize();
    BSTScatterTableBase<ControllerIndexTraits>& indices = controllerIndices;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(apController), 0);
    const unsigned int controllerHash = hash;
    BSTScatterTableKernel<ControllerIndexTraits>::NoOpPreviousValueFunctor previousValue;
    int result = indices.SetAtIfNotPresent(indices.entries, controllerHash, apController, index, previousValue);
    while (result == 0) {
        indices.Rehash();
        result = indices.SetAtIfNotPresent(indices.entries, controllerHash, apController, index, previousValue);
    }
    const bool inserted = result == 1;
    if (inserted) {
        controllers.PushBack(registeredController);
    }
    return inserted;
}
}   // namespace ns_bhkCharRigidBodyManager_RegisterCharRigidBodyController

// @f4 0x141dd4290  bshavok/bhkCharRigidBodyManager.cpp:107
namespace ns_bhkCharRigidBodyManager_UnregisterCharRigidBodyController {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

class bhkCharProxyController;

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

struct ControllerEntry {
  bhkCharProxyController *key;
  unsigned int value;
  ControllerEntry *next;
  ControllerEntry(bhkCharProxyController *const &k, const unsigned &v, ControllerEntry *link)
      : key(k), value(v), next(link) {}
};

struct ControllerIndexTable {
  unsigned int hashPolicy;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiLastFree;
  ControllerEntry *pSentinel;
  void *pAllocator;
  ControllerEntry *pTable;

  bool BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor(ControllerEntry *apTable, unsigned int auiHashValue,
                     bhkCharProxyController *const &aKey, const unsigned int &aValue,
                     NoOpPreviousValueFunctor &arPreviousValueHandler);
  void BSTScatterTableBase_Rehash_bhkCharRigidBodyController();

  static unsigned int Hash(bhkCharProxyController *const &key) {
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
    return crc;
  }
  __forceinline bool GetAndRemove(bhkCharProxyController *const &key, unsigned int &value) {
    int hash = Hash(key);
    if (pTable) {
      ControllerEntry *entry = pTable + (hash & (uiCapacity - 1));
      if (entry->next) {
        ControllerEntry *prev = 0;
        do {
          if (entry->key == key) {
            ControllerEntry *next = entry->next;
            value = entry->value;
            if (next == pSentinel) {
              if (prev)
                prev->next = pSentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
              next->next = 0;
            }
            ++uiFree;
            return true;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != pSentinel);
      }
    }
    return false;
  }
  __forceinline void SetAt(bhkCharProxyController *const &key, const unsigned int &value) {
    unsigned int hash = Hash(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor(pTable, hash, key, value, functor))
      BSTScatterTableBase_Rehash_bhkCharRigidBodyController();
  }
};

// Entry allocation takes the table kernel and its slots separately.
extern ControllerEntry *BSTScatterTableKernel_GetNewEntry_bhkCharProxyController(ControllerIndexTable *self, ControllerEntry *apTable);

// @f4-second-body 0x141dd2bd0
bool ControllerIndexTable::BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor(ControllerEntry *apTable, unsigned int auiHashValue,
                                         bhkCharProxyController *const &aKey,
                                         const unsigned int &aValue,
                                         NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    ControllerEntry *slot = &apTable[(uiCapacity - 1) & size_t(auiHashValue)];
    if (!(&slot->next)[0]) {
      --uiFree;
      new (slot) ControllerEntry(aKey, aValue, pSentinel);
      result = true;
    } else {
      ControllerEntry *current = slot;
      do {
        if (current->key == aKey) {
          current->value = aValue;
          result = true;
          break;
        }
        current = current->next;
      } while (current != pSentinel);
      if (!result) {
        ControllerEntry *available = BSTScatterTableKernel_GetNewEntry_bhkCharProxyController(this, apTable);
        if (available) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>((&slot->key)[0]), 0);
          ControllerEntry *head = &apTable[(uiCapacity - 1) & size_t(hash)];
          if (slot != head) {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(ControllerEntry), slot, sizeof(ControllerEntry));
            head->next = available;
            new (slot) ControllerEntry(aKey, aValue, pSentinel);
          } else {
            new (available) ControllerEntry(aKey, aValue, slot->next);
            slot->next = available;
          }
          result = true;
        }
      }
    }
  }
  return result;
}

struct ControllerIndexMap {
  void *pAllocator;
  ControllerIndexTable kernel;

  __forceinline bool GetAndRemove(bhkCharProxyController *const &key, unsigned int &value) {
    return kernel.GetAndRemove(key, value);
  }

  __forceinline void SetAt(bhkCharProxyController *const &key, const unsigned int &value) {
    kernel.SetAt(key, value);
  }
};

class ControllerArray : public BSTArray<bhkCharProxyController *, BSTArrayHeapAllocator> {
public:
  bhkCharProxyController *&operator[](unsigned int i) {
    return static_cast<bhkCharProxyController **>(data)[i];
  }
  __forceinline void RemoveFast(unsigned int auiIndex, bhkCharProxyController *&last) {
    unsigned int oldSize = size;
    last = (*this)[oldSize - 1];
    unsigned int count = oldSize - auiIndex - 1;
    int moved = count < 1 ? count : 1;
    MoveItems(data, auiIndex, oldSize - moved, moved, sizeof(bhkCharProxyController *));
    --size;
  }
};


class bhkCharProxyManager : public bhkIWorldStepListener {
public:
  bool UnregisterCharProxyController(bhkCharProxyController *apController);

  ControllerArray ProxyControllersA;
  ControllerIndexMap mProxyControllerIndex;
};

// src: PC_PDB_2019 0x141dd4290
bool bhkCharProxyManager::UnregisterCharProxyController(bhkCharProxyController *apController) {
  unsigned int index;
  bool success;
  success = false;
  if (mProxyControllerIndex.GetAndRemove(apController, index)) {
    bhkCharProxyController *plastController;
    ProxyControllersA.RemoveFast(index, plastController);
    success = true;
    if (plastController != apController)
      mProxyControllerIndex.SetAt(plastController, index);
  }
  return success;
}
}   // namespace ns_bhkCharRigidBodyManager_UnregisterCharRigidBodyController

// @f4 0x141dd4440  bshavok/bhkCharRigidBodyManager.cpp:129
namespace ns_bhkCharRigidBodyManager_IsCharRigidBodyControllerRegistered {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct bhkCharRigidBodyController;

struct Entry {
    bhkCharRigidBodyController* key;
    uint32_t value;
    uint8_t pad0C[4];
    Entry* next;
};

struct Table {
    uint8_t pad0[4];
    uint32_t capacity;
    uint8_t pad8[8];
    Entry* sentinel;
    uint8_t pad18[8];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == (bhkCharRigidBodyController*)key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};


class bhkCharRigidBodyManager : public bhkIWorldStepListener {
public:
    uint8_t pad10[28];
    Table mRigidBodyControllerIndex;
    uint8_t pad58[48];

    bool IsCharRigidBodyControllerRegistered(bhkCharRigidBodyController* apController) const;
};

// src: PC_PDB_2019 0x141dd4440
bool bhkCharRigidBodyManager::IsCharRigidBodyControllerRegistered(bhkCharRigidBodyController* apController) const
{
    return mRigidBodyControllerIndex.find((uint64_t)apController) ? true : false;
}
}   // namespace ns_bhkCharRigidBodyManager_IsCharRigidBodyControllerRegistered

// @f4 0x141dd44d0  bshavok/bhkCharRigidBodyManager.cpp:137
namespace ns_bhkCharRigidBodyManager_UnregisterAllCharRigidBodyControllers {
struct Item
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint64_t unknown010;
};

struct bhkCharRigidBodyManager
{
    uint8_t unknown000[0x10];
    uint64_t RigidBodyControllersA_pBuffer;
    uint8_t unknown018[0x8];
    uint32_t RigidBodyControllersA_iSize;
    uint8_t unknown024[0x10];
    uint32_t mRigidBodyControllerIndex_uiSize;
    uint32_t mRigidBodyControllerIndex_uiFree;
    uint32_t mRigidBodyControllerIndex_uiLastFree;
    uint8_t unknown040[0x10];
    Item* mRigidBodyControllerIndex_pTable;
    void UnregisterAllCharRigidBodyControllers();
};

void BSTScatterTableKernel_NoOpFunctor_bhkCharRigidBodyController(Item* item, void** data);

void bhkCharRigidBodyManager::UnregisterAllCharRigidBodyControllers()
{
    if (RigidBodyControllersA_pBuffer != 0)
        RigidBodyControllersA_iSize = 0;

    Item* items = mRigidBodyControllerIndex_pTable;
    if (items != NULL)
    {
        uint32_t remaining = mRigidBodyControllerIndex_uiSize;
        while (remaining--)
        {
            if (items->unknown010 != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_bhkCharRigidBodyController(items, &items->unknown008);
                items->unknown010 = 0;
            }
            ++items;
        }
    }
    else
    {
        mRigidBodyControllerIndex_uiSize = 0;
    }

    uint32_t finalCount = mRigidBodyControllerIndex_uiSize;
    mRigidBodyControllerIndex_uiFree = finalCount;
    mRigidBodyControllerIndex_uiLastFree = finalCount;
}
}   // namespace ns_bhkCharRigidBodyManager_UnregisterAllCharRigidBodyControllers

// @f4 0x141dd4550  bshavok/bhkCharRigidBodyManager.cpp:146
namespace ns_bhkCharRigidBodyManager_BeforeWholePhysicsUpdate_GenerateGraphImpl {
// src: PC_PDB_2019 0x141dd4550
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned int hkMonitorStream_m_instance;  // TLS slot of the thread's monitor stream
extern const char str_TtbhkCharRigidBodyManager_BeforeWholePhy[];  // "Tt..." timer name
extern const char str_Et[];  // "Et" (end timer)

struct hkMonitorStream
{
    struct TimerCommand
    {
        void setTime() { ticks = (unsigned int)__rdtsc(); }
        const char* command;
        unsigned int ticks;
        unsigned int pad0c;
    };
    void* m_start_m_storage;
    char* current; // +0x08
    void* m_capacity_m_storage;
    char* end;     // +0x18

    void Marker(const char* name)
    {
        if (current < end)
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(current);
            h->command = name;
            h->setTime();
            current = reinterpret_cast<char*>(h + 1);
        }
    }
};

class bhkCharRigidBodyController
{
public:
    void BeforeWholePhysicsUpdate();
};

class bhkIWorldStepListener
{
public:
    virtual ~bhkIWorldStepListener();
};

class bhkCharRigidBodyManager : public bhkIWorldStepListener
{
public:
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph*);
    char pad08[8];
    bhkCharRigidBodyController** ppControllers; // +0x10
    char pad18[8];
    unsigned int uiControllerCount;             // +0x20
};

void bhkCharRigidBodyManager::BeforeWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph*)
{
    hkMonitorStream& stream = *(hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    stream.Marker(str_TtbhkCharRigidBodyManager_BeforeWholePhy);
    for (unsigned int i = 0; i < uiControllerCount; ++i)
        ppControllers[i]->BeforeWholePhysicsUpdate();
    stream.Marker(str_Et);
}
}   // namespace ns_bhkCharRigidBodyManager_BeforeWholePhysicsUpdate_GenerateGraphImpl

// @f4 0x141dd4600  bshavok/bhkCharRigidBodyManager.cpp:163
namespace ns_bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_GenerateGraphImpl {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

extern uint32_t hkMonitorStream_m_instance;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc;
extern void* CharRigidBodyBetweenCollideAndSolveTask_vftable;

void BSTArray_SetSize_bhkCharRigidBodyManager(void*, int32_t);
void hkArrayUtil_reserveMore(void*, void*, int32_t);

struct TlsProfileEntry {
    const char* name;
    uint32_t time;
    uint32_t pad;
};

struct TlsProfile {
    void* pad;
    TlsProfileEntry* cur;
    void* pad2;
    TlsProfileEntry* end;
};

struct TlsAlloc {
    void* pad[11];
    struct Allocator {
        virtual void f0() {}
        virtual void* Allocate(int32_t size) { return 0; }
    }* alloc;
};

struct SubObj {
    uint8_t pad0[0xa8];
    uint8_t flag;
};

struct Item {
    uint8_t pad0[0x470];
    SubObj* subObj;
};

struct hkTask {
    void* vtbl;
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long memSizeAndRefCount;
    };

    hkTask() : memSizeAndRefCount(static_cast<long>(0xffff0001u)) {}
    void Destroy() {
        typedef void (*Fn)(hkTask*);
        ((Fn*)vtbl)[3](this);
    }
};

struct CharRigidBodyBetweenCollideAndSolveTask : hkTask {
    Item* item;
    void* arg4;
    void* field58;
    void* field8;

    CharRigidBodyBetweenCollideAndSolveTask(Item* item_, void* arg4_, void* field58_, void* field8_) {
        ((void**)this)[0] = &CharRigidBodyBetweenCollideAndSolveTask_vftable;
        item = item_;
        arg4 = arg4_;
        field58 = field58_;
        field8 = field8_;
    }
};

struct TaskInfo {
    hkTask* task;
    int32_t m_multiplicity;
    int32_t pad;

    TaskInfo() : task(0) {}
};

struct hkTaskGraph {
    TaskInfo* m_tasks_m_data;
    int32_t m_tasks_m_size;
    int32_t m_tasks_m_capacityAndFlags;
};

struct bhkCharRigidBodyManager {
    void* pad0;
    void* pDeferredReleaseColObjs;
    Item** RigidBodyControllersA_pBuffer;
    uint32_t RigidBodyControllersA_iAllocSize;
    uint8_t pad1c[0x4];
    uint32_t RigidBodyControllersA_iSize;
    uint8_t pad24[0x34];
    uint8_t field58;

    void bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_GenerateGraphImpl(int32_t arg2, hkTaskGraph* arr, void* arg4);
};

void bhkCharRigidBodyManager::bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_GenerateGraphImpl(int32_t aiNumThreads, hkTaskGraph* apTaskGraphOut, void* apSolverData)
{
    TlsProfile* prof = (TlsProfile*)TlsGetValue(hkMonitorStream_m_instance);
    if (prof->cur < prof->end) {
        TlsProfileEntry* cur = prof->cur;
        cur->name = "TtbhkCharRigidBodyManager-BetweenPhysicsCollideAndSolve_GenerateGraph";
        cur->time = (uint32_t)__rdtsc();
        prof->cur = cur + 1;
    }

    BSTArray_SetSize_bhkCharRigidBodyManager(&this->field58, aiNumThreads + 1);

    for (uint32_t i = 0; i < this->RigidBodyControllersA_iSize; ++i) {
        Item* item = this->RigidBodyControllersA_pBuffer[i];
        if (item->subObj->flag != 0) {
            TlsAlloc* tlsAlloc = (TlsAlloc*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* mem = tlsAlloc->alloc->Allocate(0x30);
            CharRigidBodyBetweenCollideAndSolveTask* task = new (mem) CharRigidBodyBetweenCollideAndSolveTask(item, apSolverData, &this->field58, this->pDeferredReleaseColObjs);

            if (apTaskGraphOut->m_tasks_m_size == (apTaskGraphOut->m_tasks_m_capacityAndFlags & 0x3fffffff)) {
                hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, apTaskGraphOut, 0x10);
            }
            new (&apTaskGraphOut->m_tasks_m_data[apTaskGraphOut->m_tasks_m_size]) TaskInfo();
            TaskInfo& elem = apTaskGraphOut->m_tasks_m_data[apTaskGraphOut->m_tasks_m_size++];

            hkTask* old = elem.task;
            if (old && old != task) {
                if (old->memSizeAndFlags != 0) {
                    long oldVal;
                    long newVal;
                    do {
                        oldVal = old->memSizeAndRefCount;
                        newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xffff);
                    } while (_InterlockedCompareExchange(&old->memSizeAndRefCount, newVal, oldVal) != oldVal);
                    if ((uint16_t)newVal == 0) {
                        old->Destroy();
                    }
                }
            }
            elem.task = task;
            elem.m_multiplicity = 1;
        }
    }

    if (prof->cur < prof->end) {
        TlsProfileEntry* cur = prof->cur;
        cur->name = "Et";
        cur->time = (uint32_t)__rdtsc();
        prof->cur = cur + 1;
    }
}
}   // namespace ns_bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_GenerateGraphImpl

// @f4 0x141dd4810  bshavok/bhkCharRigidBodyManager.cpp:189
namespace ns_bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_FinishImpl {
struct MonitorEvent {
    const char* name;
    uint32_t timestamp;
};

struct MonitorStream {
    MonitorEvent* begin;
    MonitorEvent* head;
    MonitorEvent* limit;
    MonitorEvent* end;

    void Record(const char* name) {
        MonitorEvent* entry = head;
        if (entry < end) {
            entry->name = name;
            entry->timestamp = static_cast<uint32_t>(__rdtsc());
            head = entry + 1;
        }
    }
};

struct Body {
    void* shape0;           // 0x00
    char pad08[8];
    uint32_t value10;       // 0x10
    char pad14[4];
    void* shape18;          // 0x18
    char pad20[8];
    uint32_t value28;       // 0x28
    char pad2c[4];
    void* shape30;          // 0x30
    char pad38[8];
    uint32_t value40;       // 0x40
    char pad44[4];
};

struct BodyList {
    Body* data;   // 0x00
    uint32_t capacity;      // 0x08
    char pad0c[4];
    uint32_t size;          // 0x10
};

struct bhkCharRigidBodyManager {
    char pad00[0x58];
    BodyList bodies;  // 0x58

    void bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_FinishImpl();
};

extern uint32_t hkMonitorStream_m_instance;
extern const char str_TtbhkCharRigidBodyManager_BetweenPhysics[];
extern const char str_Et[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

void hknpBSCharacterRigidBody_BetweenPhysicsCollideAndSolve_Finish(BodyList* list);

void bhkCharRigidBodyManager::bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_FinishImpl() {
    MonitorStream* stream = static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    {
        MonitorEvent* entry = stream->head;
        if (entry < stream->end) {
            entry->name = str_TtbhkCharRigidBodyManager_BetweenPhysics;
            uint32_t t = static_cast<uint32_t>(__rdtsc());
            entry->timestamp = t;
            stream->head = entry + 1;
        }
    }
    hknpBSCharacterRigidBody_BetweenPhysicsCollideAndSolve_Finish(&bodies);
    for (uint32_t i = 0; i < bodies.size; ++i) {
        if (bodies.data[i].shape18 != 0)
            bodies.data[i].value28 = 0;
        if (bodies.data[i].shape0 != 0)
            bodies.data[i].value10 = 0;
        if (bodies.data[i].shape30 != 0)
            bodies.data[i].value40 = 0;
    }
    stream->Record(str_Et);
}
}   // namespace ns_bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_FinishImpl

// @f4 0x141dd48f0  bshavok/bhkCharRigidBodyManager.cpp:207
namespace ns_bhkCharRigidBodyManager_AfterWholePhysicsUpdate_GenerateGraphImpl {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMonitorStream_m_instance;
extern const char str_TtbhkCharRigidBodyManager_AfterWholePhys[];
extern const char str_Et[];



template<class T, class Allocator>
class BSTArray
{
public:
    T* data;
    uint32_t size;
    uint32_t capacity;
    uint64_t pad10;
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray;

struct ProfileEntry
{
    const char* label;
    uint32_t ticks;
};

struct ProfileStack
{
    uint8_t pad0[8];
    ProfileEntry* top;
    uint8_t pad10[8];
    ProfileEntry* limit;

    void Push(const char* label)
    {
        if (top < limit) {
            ProfileEntry* entry = top;
            entry->label = label;
            entry->ticks = static_cast<uint32_t>(__rdtsc());
            top = entry + 1;
        }
    }
};

class hknpSimulationContext
{
public:
    static int getCurrentThreadNumber();
};

class bhkCharRigidBodyController
{
public:
    void AfterWholePhysicsUpdate(CollisionArray* arrays);
};

struct bhkCharRigidBodyManager
{
    uint8_t pad0[8];
    BSTArray<CollisionArray, BSTArrayHeapAllocator>* graphArrays;
    bhkCharRigidBodyController** controllers;
    uint8_t pad18[8];
    uint32_t size;
};

// src: PC_PDB_2019 0x141dd48f0
void bhkCharRigidBodyManager_AfterWholePhysicsUpdate_GenerateGraphImpl(
    bhkCharRigidBodyManager* manager,
    int __formal,
    hkTaskGraph* taskGraph)
{
    ProfileStack* stack = static_cast<ProfileStack*>(TlsGetValue(hkMonitorStream_m_instance));
    stack->Push(str_TtbhkCharRigidBodyManager_AfterWholePhys);

    uint32_t threadNumber = hknpSimulationContext::getCurrentThreadNumber();

    for (uint32_t index = 0; index < manager->size; ++index) {
        manager->controllers[index]->AfterWholePhysicsUpdate(
            &manager->graphArrays->data[threadNumber]);
    }

    stack->Push(str_Et);
}
}   // namespace ns_bhkCharRigidBodyManager_AfterWholePhysicsUpdate_GenerateGraphImpl

// @f4 0x141dd49c0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_bhkCharRigidBodyController_bhkCharRigidBodyManager {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_bhkCharRigidBodyController_bhkCharRigidBodyManager: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_bhkCharRigidBodyController_bhkCharRigidBodyManager(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_bhkCharRigidBodyController_bhkCharRigidBodyManager

// @f4 0x141dd49e0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_bhkCharRigidBodyController_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_bhkCharRigidBodyController_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_bhkCharRigidBodyController_BSIntToType

// @f4 0x141dd4a00  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_bhkCharRigidBodyController {

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, uint32_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_bhkCharRigidBodyController

// @f4 0x141dd4b00  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor

// @f4 0x141dd4b70  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_bhkCharRigidBodyController(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkCharRigidBodyController(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor

// @f4 0x141dd4e50  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharRigidBodyController_uint_BSTScatterTableKernel {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent_bhkCharRigidBodyController(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_bhkCharRigidBodyController();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharRigidBodyController_uint_BSTScatterTableKernel(void** a_key, void* a_value, void* a_extra);
};

bool HashMap::BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharRigidBodyController_uint_BSTScatterTableKernel(void** aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash = CalculateHash(*aKey);
    int result = BSTScatterTableKernel_SetAtIfNotPresent_bhkCharRigidBodyController(entries, hash, aKey, aValue, arPreviousValue);
    while (result == 0) {
        BSTScatterTableBase_Rehash_bhkCharRigidBodyController();
        result = BSTScatterTableKernel_SetAtIfNotPresent_bhkCharRigidBodyController(entries, hash, aKey, aValue, arPreviousValue);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharRigidBodyController_uint_BSTScatterTableKernel

// @f4 0x141dd4ef0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_bhkCharRigidBodyController_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_bhkCharRigidBodyController(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_bhkCharRigidBodyController_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_bhkCharRigidBodyController(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_bhkCharRigidBodyController_uint_BSTScatterTableKernel

// @f4 0x141dd4f80  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_AddConstraintImmediateCmd {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_AddConstraintImmediateCmd: construct the array allocator and base, then return it.
void* BSTArray_ctor_AddConstraintImmediateCmd(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_AddConstraintImmediateCmd

// @f4 0x141dd4fa0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_bhkCharRigidBodyManager_HandleBumpedCharacterCmd {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkCharRigidBodyManager_HandleBumpedCharacterCmd: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkCharRigidBodyManager_HandleBumpedCharacterCmd(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkCharRigidBodyManager_HandleBumpedCharacterCmd

// @f4 0x141dd4fc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_SetCharRBLinVelCmd {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_SetCharRBLinVelCmd: construct the array allocator and base, then return it.
void* BSTArray_ctor_SetCharRBLinVelCmd(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_SetCharRBLinVelCmd

// @f4 0x141dd5050
namespace ns_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_ctor {
// The allocator base is not declared in the shared headers yet; declare the layout
// needed to construct the three deferred-command arrays.
// src: PC_PDB_2019 0x141dd5050
struct BSTAlignedHeapArrayAllocatorBase {
    BSTAlignedHeapArrayAllocatorBase();
    char data[0x10];
};

void BSTArrayBase_ctor(BSTArrayBase*);

struct bhkCharRigidBodyManager {
    struct ThreadLocalCharRBDeferredCmds {
        ThreadLocalCharRBDeferredCmds();

        struct ArrayStorage {
            BSTAlignedHeapArrayAllocatorBase allocator;
            BSTArrayBase array;
            char padding[4];
            ArrayStorage() { BSTArrayBase_ctor(&array); }
        };

        ArrayStorage setCharRBLinVelCmdA;
        ArrayStorage addConstraintImmCmdA;
        ArrayStorage handleBumpedCharacterCmdA;
    };
};

// src: PC_PDB_2019 0x141dd5050
bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::ThreadLocalCharRBDeferredCmds() {}
}   // namespace ns_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_ctor

// @f4 0x141dd50f0
namespace ns_CharRigidBodyBetweenCollideAndSolveTask_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI CharRigidBodyBetweenCollideAndSolveTask; REASONED destroys the object and conditionally releases its storage.
void* DeleteCharRigidBodyBetweenCollideAndSolveTask(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 48 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_CharRigidBodyBetweenCollideAndSolveTask_scalar_deleting_dtor

// @f4 0x141dd5150  bscore/BSTArray.inl:584
namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_Add {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BhkCharRigidBodyController* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BhkCharRigidBodyControllerPtrArray::Add(BhkCharRigidBodyController* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BhkCharRigidBodyController*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BhkCharRigidBodyController**>(data)[index]) BhkCharRigidBodyController*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_Add

// @f4 0x141dd51b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_bhkCharRigidBodyController {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkCharRigidBodyControllerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkCharRigidBodyController*));
}
}   // namespace ns_BSTArray_AddUninitialized_bhkCharRigidBodyController

// @f4 0x141dd51f0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_bhkCharRigidBodyController {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_bhkCharRigidBodyController(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_bhkCharRigidBodyController

// @f4 0x141dd5270  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager {
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* alloc);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

namespace bst_cdi {
struct SubArr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    __forceinline SubArr() {
        BSTAlignedHeapArrayAllocatorBase_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};
struct Elem {
    SubArr a0;
    SubArr a1;
    SubArr a2;
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi

extern "C" void BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager(bst_cdi::Arr* self, uint32_t aiStartIndex, uint32_t aiCount) {
    using namespace bst_cdi;
    Elem* p = static_cast<Elem*>(self->alloc.data) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++p) {
        if (p) {
            ::new (p) Elem();
        }
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager

// @f4 0x141dd5310  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_bhkCharRigidBodyController_BSTScatterTableHeapAllocator {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_bhkCharRigidBodyController_BSTScatterTableHeapAllocator(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_bhkCharRigidBodyController_BSTScatterTableHeapAllocator(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_bhkCharRigidBodyController_BSTScatterTableHeapAllocator

// @f4 0x141dd5380  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_bhkCharRigidBodyController {
// BSTScatterTableEntry<bhkCharRigidBodyController*, uint>: one slot of the hash table.
struct BhkCharRigidBodyControllerUintEntry {
    void* key;
    uint32_t value;
    BhkCharRigidBodyControllerUintEntry* next;
};

// BSTScatterTableKernel for keys bhkCharRigidBodyController* and values uint: the counts of a hash table.
struct BhkCharRigidBodyControllerUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BhkCharRigidBodyControllerUintEntry* GetNewEntry(BhkCharRigidBodyControllerUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BhkCharRigidBodyControllerUintEntry* BhkCharRigidBodyControllerUintEntryKernel::GetNewEntry(BhkCharRigidBodyControllerUintEntry* apTable)
{
    BhkCharRigidBodyControllerUintEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_bhkCharRigidBodyController

// @f4 0x141dd53e0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_bhkCharRigidBodyController_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_bhkCharRigidBodyController_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_bhkCharRigidBodyController_Hash

// @f4 0x141dd5470  bscore/BSTArray.inl:1478
namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_MoveItems {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize8(uint8_t* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, aiDestIndex, aiSrcIndex, aiCount, 0x8);
}
}   // namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_MoveItems

// @f4 0x141dd54c0  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_bhkCharRigidBodyController {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_bhkCharRigidBodyController(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_bhkCharRigidBodyController

// @f4 0x141dd5530  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_bhkCharRigidBodyController {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	bool BSTScatterTableBase_QContainsKeyImpl_bhkCharRigidBodyController(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable::BSTScatterTableBase_QContainsKeyImpl_bhkCharRigidBodyController(const unsigned __int64& aKey) const
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	ScatterEntry* found = 0;
	if (m_entries)
	{
		ScatterEntry* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == aKey)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_bhkCharRigidBodyController

// @f4 0x141dd55c0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_bhkCharRigidBodyController {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_bhkCharRigidBodyController(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_bhkCharRigidBodyController

// @f4 0x141dd56d0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_bhkCharRigidBodyController {
// BSTHashMapBase_RemoveAt_bhkCharRigidBodyController: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_bhkCharRigidBodyController(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_bhkCharRigidBodyController(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_bhkCharRigidBodyController(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_bhkCharRigidBodyController(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_bhkCharRigidBodyController

// @f4 0x141dd5730  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_bhkCharRigidBodyController {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_bhkCharRigidBodyController(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_bhkCharRigidBodyController(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_bhkCharRigidBodyController(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_bhkCharRigidBodyController

// @f4 0x141dd5760  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_bhkCharRigidBodyController {
struct InternedName;
struct NameEntry;

struct RemovedValue
{
    uint32_t* destination;
};

struct NameMap
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    uint32_t entryCount;
    NameEntry* chainEnd;
    void* allocator;
    NameEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt_bhkCharRigidBodyController(NameEntry* entries, uint32_t hash, const InternedName* const& key, RemovedValue& output);
    bool BSTScatterTableBase_RemoveAtImpl_bhkCharRigidBodyController(const InternedName* const& key, uint32_t* value);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const InternedName* key, uint32_t seed);

bool NameMap::BSTScatterTableBase_RemoveAtImpl_bhkCharRigidBodyController(const InternedName* const& aKey, uint32_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    RemovedValue output = { value };
    return BSTScatterTableKernel_ConditionalRemoveAt_bhkCharRigidBodyController(entries, hash, aKey, output);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_bhkCharRigidBodyController

// @f4 0x141dd57c0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_RemoveFast

// @f4 0x141dd5830  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_bhkCharRigidBodyController(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkCharRigidBodyController(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_BSTScatterTableHeapAllocator

// @f4 0x141dd5990  bscore/BSTScatterTable.h:1120
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharRigidBodyController {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);


// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_bhkCharRigidBodyController(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_bhkCharRigidBodyController();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharRigidBodyController(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharRigidBodyController(const unsigned __int64& aKey, void* aValue)
{
	unsigned int hash = HashKey(aKey);
	bool functor;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_bhkCharRigidBodyController(m_entries, hash, aKey, aValue, &functor)) == 0)
		BSTScatterTableBase_Rehash_bhkCharRigidBodyController();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharRigidBodyController

// @f4 0x141dd5a30  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_bhkCharRigidBodyController(HashMap* map);

void BSTScatterTableBase_SetAtImpl_bhkCharRigidBodyController_uint_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_bhkCharRigidBodyController(map);
}

// @f4 0x141dd5ac0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_bhkCharRigidBodyManager {
struct Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor
{
    ~Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor() throw();
    char pad[0x48];
};

struct Array : BSTArrayHeapAllocator
{
    BSTArrayBase base;                  // 0x10

    bool BSTArray_SetSize_bhkCharRigidBodyManager(uint32_t newSize);
};

bool BSTAlignedHeapArrayAllocatorBase_Allocate(Array* self, uint8_t alignment, uint32_t count, uint32_t itemSize);
bool BSTAlignedHeapArrayAllocatorBase_Reallocate(Array* self, uint8_t alignment, uint32_t count, uint32_t oldCount,
                   uint32_t a, uint32_t b, uint32_t itemSize);
void BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager(Array* self, uint32_t first, uint32_t count);
void BSTArray_DestructItems_bhkCharRigidBodyManager(Array* self, uint32_t first, uint32_t count);

bool Array::BSTArray_SetSize_bhkCharRigidBodyManager(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor* e = (Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor*)data;
        if (e)
        {
            uint32_t n = base.size;
            for (uint32_t i = 0; i < n; ++i)
                e[i].~Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor();
            base.size = 0;
        }
    }
    else if (aiNewSize == base.size)
    {
        result = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                result = BSTAlignedHeapArrayAllocatorBase_Allocate(this, 0x10, aiNewSize, 0x48);
            else
                result = BSTAlignedHeapArrayAllocatorBase_Reallocate(this, 0x10, aiNewSize, base.size, 0, 0, 0x48);
            if (result)
                BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager(this, base.size, aiNewSize - base.size);
        }
        else if (aiNewSize < base.size)
            BSTArray_DestructItems_bhkCharRigidBodyManager(this, aiNewSize, base.size - aiNewSize);
        else
            BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager(this, base.size, aiNewSize - base.size);
    }
    if (result)
        base.size = aiNewSize;
    return result;
}
}   // namespace ns_BSTArray_SetSize_bhkCharRigidBodyManager

// @f4 0x141dd5be0  bshavok/bhkCharRigidBodyManager.cpp:61
void hkStringBuf_operator_assign_char(void*, const char*);

void CharRigidBodyBetweenCollideAndSolveTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Character Rigid Body BetweenCollideAndSolve");
}

// @f4 0x141dd5bf0  bshavok/bhkCharRigidBodyManager.cpp:38
namespace ns_CharRigidBodyBetweenCollideAndSolveTask_process {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long hkMonitorStream_m_instance;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

class hknpSolverData
{
    uint64_t storage[9];
};


struct hknpSimulationContext
{
    static int __cdecl getCurrentThreadNumber();
};

struct bhkCharRigidBodyController
{
    uint64_t unk00[0x470 / 8];
    struct ContextData
    {
        uint64_t unk00[0xb0 / 8];
        hknpSolverData* solverData;
    }* contextData;

    void BetweenPhysicsCollideAndSolve(hknpSolverData& solverData, BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>* collisionObjects);
};

struct MonitorStream
{
    struct TimerCommand
    {
        const char* name;
        uint32_t timer;
        uint32_t secondTimer;

        void SetTime() { timer = static_cast<uint32_t>(__rdtsc()); }
    };

    uint8_t* start;
    uint8_t* current;
    uint8_t* capacity;
    uint8_t* capacityMinusCommandSize;

    bool MemoryAvailable() const { return current < capacityMinusCommandSize; }
    TimerCommand* GetCurrentCommand() const { return reinterpret_cast<TimerCommand*>(current); }
    void SetCurrentCommand(TimerCommand* command) { current = reinterpret_cast<uint8_t*>(command); }
};

namespace {

class CharRigidBodyBetweenCollideAndSolveTask
{
public:
    uint64_t unk08;
    bhkCharRigidBodyController* controller;
    hknpSolverData* solverData;
    BSTArray<hknpSolverData>* solverDataArray;
    BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> >* collisionObjectArray;

    virtual void process();
};

// src: PC_PDB_2019 0x141dd5bf0
void CharRigidBodyBetweenCollideAndSolveTask::process()
{
    MonitorStream* stream = static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream->MemoryAvailable()) {
        MonitorStream::TimerCommand* command = stream->GetCurrentCommand();
        command->name = "TtbhkCharRigidBodyManager-CharRigidBodyBetweenCollideAndSolveTask";
        command->SetTime();
        stream->SetCurrentCommand(command + 1);
    }

    bhkAutoWorldMark_UseEmptyMarks = true;

    bhkCharRigidBodyController::ContextData* ctx = controller->contextData;
    uint32_t threadNum = hknpSimulationContext::getCurrentThreadNumber();
    ctx->solverData = &(*solverDataArray)[threadNum];
    controller->BetweenPhysicsCollideAndSolve(*solverData, &(*collisionObjectArray)[threadNum]);
    ctx->solverData = 0;

    bhkAutoWorldMark_UseEmptyMarks = false;

    if (stream->MemoryAvailable()) {
        MonitorStream::TimerCommand* command = stream->GetCurrentCommand();
        command->name = "Et";
        command->SetTime();
        stream->SetCurrentCommand(command + 1);
    }
}

}
}   // namespace ns_CharRigidBodyBetweenCollideAndSolveTask_process

// @f4 0x142af92e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharRigidBodyManager {
extern float fHk2BSScaleSC_bhkCharRigidBodyManager;
extern float fBS2HkScaleSC_bhkCharRigidBodyManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharRigidBodyManager()
{
    fBS2HkScaleSC_bhkCharRigidBodyManager = 1.0f / fHk2BSScaleSC_bhkCharRigidBodyManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharRigidBodyManager

// @f4 0x142af9300  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharRigidBodyManager {
extern float fBS2HkScaleSC_bhkCharRigidBodyManager;
extern float vBS2HkScaleSC_bhkCharRigidBodyManager;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharRigidBodyManager;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharRigidBodyManager;

void init_bhkConvert_vBS2HkScaleSC_bhkCharRigidBodyManager()
{
	vBS2HkScaleSC_bhkCharRigidBodyManager = fBS2HkScaleSC_bhkCharRigidBodyManager;
	vBS2HkScaleSC_m128_f32_1_bhkCharRigidBodyManager = fBS2HkScaleSC_bhkCharRigidBodyManager;
	vBS2HkScaleSC_m128_f32_2_bhkCharRigidBodyManager = fBS2HkScaleSC_bhkCharRigidBodyManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharRigidBodyManager
