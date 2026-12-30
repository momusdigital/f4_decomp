// Functions of bspathfinding/BSPathManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include "shared/BlockPool.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/NodeQueue.h"
#include "shared/PoolBlock.h"
#include "shared/QueueNode.h"
#include "shared/RefCounted.h"
#include "shared/ScatterEntry.h"
#include "shared/TableEntry.h"
#include "shared/ScatterTable.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "types/PathingTaskData.h"

// @f4 0x1424a6aa0  bspathfinding/BSPathManager.cpp:900
namespace ns_PathManagerMessage_ctor {
struct PathManagerMessage;

struct PathManagerMessage
{
    PathingTaskData* spTaskData; // +0x0
    int msgType; // +0x8
};



extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* PathingTaskData_dtor(void*);

void* PathManagerMessage_ctor(PathManagerMessage* apArg1)
{
    apArg1->spTaskData = 0;
    (&apArg1->msgType)[0] = -1;
    void* value5 = apArg1->spTaskData;
    if (apArg1->spTaskData != 0)
    {
        PathingTaskData* value = apArg1->spTaskData;
        apArg1->spTaskData = 0;
        if (_InterlockedDecrement((long*)&value->uiRefCount) == 0)
        {
            PathingTaskData_dtor(value);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
        value5 = value;
    }
    return apArg1;
}
}   // namespace ns_PathManagerMessage_ctor

// @f4 0x1424a6b70  bspathfinding/BSPathManager.cpp:925
namespace ns_PathManagerMessage_operator_assign {
void BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager(void*, void*);

void* PathManagerMessage_operator_assign(void* apArg1, void* aMsg)
{
    BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager(apArg1, aMsg);
    int32_t value = *(int32_t*)((uint8_t*)aMsg + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_PathManagerMessage_operator_assign

// @f4 0x1424a6cd0  bspathfinding/BSPathManager.cpp:949
namespace ns_PathManagerImpl_dtor {

struct Message {
    void* unk00;
    uint8_t unk08[8];
};

struct TaskQueue {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern uint8_t BSTMessageQueue_NiPointer_NiAVObject_vftable[];

struct MessageQueue {
    void* vtable;
    uint8_t unk008[0x2c78];
    void* unk2c80;
    uint8_t unk2c88[0x78];

    void Destroy()
    {
        unk2c80 = 0;
        vtable = BSTMessageQueue_NiPointer_NiAVObject_vftable;
    }
};

struct PathManagerImpl {
    void* vtable;
    uint8_t unk08[0x58];
    HANDLE unk60;
    HANDLE unk68;
    uint8_t unk70[0x10];
    TaskQueue TaskletsCompleteQueue;
    uint8_t unk98[0x68];
    MessageQueue PathsToDraw;
    MessageQueue PathsToRemove;
    uint8_t unk5b00[0x10];
    ScatterTable unk5b10;
};

extern uint8_t PathManagerServer_vftable[];

void BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(void*);

extern "C" {
void BSTScatterTableBase_dtor_PathingTaskData(void* table);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSThread_dtor(PathManagerImpl* object);
}

// src: PC_PDB_2019 0x1424a6cd0
void PathManagerImpl_dtor(PathManagerImpl* object)
{
    BSTScatterTableBase_dtor_PathingTaskData(&object->unk5b10);

    object->PathsToRemove.Destroy();
    object->PathsToDraw.Destroy();

    TaskQueue* queue = &object->TaskletsCompleteQueue;

    Message* message = (Message*)queue->allocator.data;
    if (message != 0) {
        uint32_t count = queue->base.size;
        for (uint32_t i = 0; i != count; ++i) {
            BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(message->unk00);
            ++message;
        }
        queue->allocator.Deallocate();
        queue->base.size = 0;
    }
    BSTArrayBase_dtor(&queue->base);
    BSTArrayHeapAllocator_dtor(&queue->allocator);

    object->vtable = PathManagerServer_vftable;
    CloseHandle(object->unk68);
    CloseHandle(object->unk60);
    BSThread_dtor(object);
}
}   // namespace ns_PathManagerImpl_dtor

// @f4 0x1424a6db0  bspathfinding/BSPathManager.cpp:954
namespace ns_PathManagerImpl_Initialize {
// The dedicated pathing-server thread.  src: reasoned name
struct PathManagerImpl {
    char pad00[0x68];
    void* Server_WorkComplete;   // +0x68
    char pad70[0x04];
    uint8_t Server_bOpen;      // +0x74
    char pad75[0x23];
    void* pending98;      // +0x98
    char padA0[0x08];
    uint32_t iCurrentTaskCount;     // +0xa8
    uint8_t bCancelPaths;      // +0xac
    char padAD[0x0b];
    uint32_t uiRequestPauseCount;     // +0xb8
    bool Initialize();
};

void BSThread_Initialize(PathManagerImpl* self, int stackSize, const char* name);
void BSThread_SetThreadPriority(PathManagerImpl* self, int priority);

extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* handle);

// Starts the pathing server thread and resets its work state.  src: reasoned name
bool PathManagerImpl::Initialize()
{
    BSThread_Initialize(this, 0x10000, "Pathing Server");
    BSThread_SetThreadPriority(this, -1);

    if (!Server_bOpen) {
        ResetEvent(Server_WorkComplete);
        Server_bOpen = 1;
    }

    pending98 = 0;
    iCurrentTaskCount = 0;
    bCancelPaths = 0;
    uiRequestPauseCount = 0;
    return true;
}
}   // namespace ns_PathManagerImpl_Initialize

// @f4 0x1424a6e20  bspathfinding/BSPathManager.cpp:974
namespace ns_PathManagerImpl_Release {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);

struct PathManagerImpl {
    uint8_t unk00[0x60];
    void* Server_HaveWork;
    void* Server_WorkComplete;
    uint8_t unk70[4];
    uint8_t Server_bOpen;
    uint8_t Server_bShutdown;
};

extern "C" uint32_t PathManagerImpl_Release(PathManagerImpl* self)
{
    self->Server_bOpen = 0;
    SetEvent(self->Server_HaveWork);
    self->Server_bShutdown = 1;
    SetEvent(self->Server_HaveWork);
    return WaitForSingleObjectEx(self->Server_WorkComplete, 0xFFFFFFFFU, 0);
}
}   // namespace ns_PathManagerImpl_Release

// @f4 0x1424a6e70  bspathfinding/BSPathManager.cpp:1510
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTArray_PathManagerMessage_BSTArrayHeapAllocator_Add(void* sub, void* arg);
}

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~AutoLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct LockedUpdater {
    uint8_t pad00[0x78];
    BSSpinLock lock;
    uint8_t sub[8];

    void UpdateMember(void* arg);
};

// Acquires member spin-lock and updates subobject via BSTArray_PathManagerMessage_BSTArrayHeapAllocator_Add.
// src: reasoned name
void LockedUpdater::UpdateMember(void* arg) {
    AutoLock guard(&lock);
    BSTArray_PathManagerMessage_BSTArrayHeapAllocator_Add(sub, arg);
}

// @f4 0x1424ab070  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_PathingTaskData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_PathingTaskData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_PathingTaskData

// @f4 0x1424ab0f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_PathManagerMessage_BSTArrayHeapAllocator_DestructItems {
void BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(void* object);

struct Entry16
{
    void* object;
    void* unk08;
};

struct Owner
{
    Entry16* entries;
};

void BSTArray_PathManagerMessage_BSTArrayHeapAllocator_DestructItems(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry16* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(entry->object);
        ++entry;
    }
}
}   // namespace ns_BSTArray_PathManagerMessage_BSTArrayHeapAllocator_DestructItems

// @f4 0x1424ab1c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSPathManager_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSPathingRequest_PathingTaskData_BSTSmartPointerIntrusiveRefCount(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSPathingRequest_PathingTaskData_BSTSmartPointerIntrusiveRefCount(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPathManager_2

// @f4 0x1424ab220  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_PathingTaskData {
struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t m_next;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_PathingTaskData(HashTable* table, uint64_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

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
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_PathingTaskData

// @f4 0x1424ab2e0  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSPathingRequest*, BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPathingRequest* and values BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x1424ab340  bspathfinding/BSPathManager.cpp:283
// 198 B: spin-locked pop of a refcounted linked-list head with deferred release,
// guarded unlock (mfence + xchg 0), returning whether a head existed.
struct Node {
    volatile long refs;
    unsigned char pad[0x1C];
    Node* next20;
};

struct S {
    unsigned char pad[0x50];
    Node* head50;
    void* field58;
    unsigned char pad60[0x10];
    volatile long lock70;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern void BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager_2(void* a, Node* b);

// src: reasoned name (spin-locked head pop with deferred release)
bool PathManagerServer_GetNextTask(S* self, void* arspTask)
{
    unsigned spins = 0;
    if (_InterlockedCompareExchange(&self->lock70, 1, 0) != 0) {
        do {
            if (spins < 10000u) {
                spins++;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange(&self->lock70, 1, 0) != 0);
    }
    _mm_mfence();
    Node* head = self->head50;
    bool had = head != 0;
    BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager_2(arspTask, head);
    if (had) {
        _InterlockedDecrement(&head->refs);
        Node* next = head->next20;
        if (next != 0)
            self->head50 = next;
        else {
            self->head50 = 0;
            self->field58 = &self->head50;
        }
    }
    if (&self->lock70 != 0) {
        _mm_mfence();
        _InterlockedExchange(&self->lock70, 0);
    }
    return had;
}

// @f4 0x1424ab460  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSPathingRequest_Hash_BSPathManager {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BSPathingRequest_Hash_BSPathManager(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSPathingRequest_Hash_BSPathManager

// @f4 0x1424ab4f0  bscore/BSTArray.inl:1478
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize18(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x20)->MoveItems(items, dest, source, count, 0x18);
}

// @f4 0x1424ab530  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next {
struct LockFreeQueue {
    void* items[0x200];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x1ff];
            items[head & 0x1ff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0x1ff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x1ff]);
            }
            return item;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next

// @f4 0x1424ab5f0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_PathingTaskData()
{
}

// @f4 0x1424ab600  bspathfinding/BSPathManager.cpp:346
void PathManagerServer_OpenAttach(void *object) {
  char *bytes = static_cast<char *>(object);
  if (bytes[0x74] == 0) {
    HANDLE event = *reinterpret_cast<HANDLE *>(bytes + 0x68);
    ResetEvent(event);
    bytes[0x74] = 1;
  }
}

// @f4 0x1424ab650  bssystem/BSTMessageQueue.h:298
namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_Pop {
void BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPop();

void BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_Pop(void)
{
    BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPop();
    return;
}
}   // namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_Pop

// @f4 0x1424ab660  bspathfinding/BSPathManager.cpp:322
namespace ns_PathManagerServer_ProcessTask {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock: one lock word; spins with Sleep(0), then Sleep(1) after 10000 tries)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }

    volatile long iRefCount;   // 00
};

// src: PC_PDB_2019 (PathingTaskData, reduced to the members used here)
class PathingTaskData : public BSIntrusiveRefCounted
{
public:
    void Process();

    char unk04[0x1c];
    PathingTaskData* pNextTask;   // 20: link in the server's task queue
    char unk28[0x43];
    bool bRequeue;                // 6b: the task wants to run again
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;   // 00
};

namespace {

// src: PC_PDB_2019 (PathManagerServer, BSPathManager.cpp; reduced to the task queue)
class PathManagerServer
{
public:
    void ProcessTask(const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>& aspTask);

    void* unk00[11];
    PathingTaskData** ppTaskQueueTail;   // 58
    void* unk60[2];
    BSNonReentrantSpinLock kTaskQueueLock;   // 70
};

// src: PC_PDB_2019 0x1424ab660
// Runs a task; a task that asks to run again is appended to the queue, which keeps a reference to it.
void PathManagerServer::ProcessTask(const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>& aspTask)
{
    aspTask->Process();
    if (aspTask->bRequeue) {
        BSNonReentrantSpinLock* pLock = &kTaskQueueLock;
        pLock->Lock();
        aspTask->IncRef();
        aspTask->pNextTask = 0;
        aspTask->bRequeue = false;
        *ppTaskQueueTail = aspTask.get();
        ppTaskQueueTail = &aspTask->pNextTask;
        if (pLock)
            pLock->Unlock();
    }
}

}   // namespace
}   // namespace ns_PathManagerServer_ProcessTask

// @f4 0x1424ab740  bssystem/BSTMessageQueue.h:270
namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_Push {
void BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPush();

void BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_Push(void)
{
    BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPush();
    return;
}
}   // namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_Push

// @f4 0x1424ab750  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_QAllocSize {
struct Object
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t BSTArray_BSPathingNode_BSScrapArrayAllocator_QAllocSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_QAllocSize

// @f4 0x1424ab760  bspathfinding/BSPathManager.cpp:229
struct UnkObject {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint8_t unk6C;
};

unsigned int PathingTaskData_QAttachFailed(UnkObject* self) {
    return self->unk6C;
}

// @f4 0x1424ab770  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_BSPathingRequest {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BSPathingRequest(void*);

void BSTHashMapBase_QContainsKey_BSPathingRequest(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BSPathingRequest(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSPathingRequest

// @f4 0x1424ab780  bscore/BSTScatterTable.h:360

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_BSPathingRequest(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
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

// @f4 0x1424ab7f0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSPathingRequest {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);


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

// src: reasoned name (hash-table membership test)
bool ScatterTableContains(ScatterTable* table, const uint64_t& aKey)
{
    return table->find(aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSPathingRequest

// @f4 0x1424aba10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_PathingTaskData {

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
void BSTScatterTableKernel_SetAt_BSPathManager_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_PathingTaskData(ScatterTable* table)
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
			BSTScatterTableKernel_SetAt_BSPathManager_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_PathingTaskData

// @f4 0x1424abb20  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release {
class MemoryManager;

struct PathingTaskData {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void PathingTaskData_dtor(PathingTaskData* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(PathingTaskData* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0) {
        PathingTaskData_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release

// @f4 0x1424abb70  bscore/BSTArray.inl:1040
// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer {
    unsigned char InternalA[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    SmallArrayBuffer Buffer;
};

// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>  // src: PDB 1.10.155
struct BSTArray_BSActorPathingMessage {
    SmallArrayCore Core;
    char pad[0x10];
    BSTArrayBase Base;
};

extern "C" {
// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>::DestructItems  // src: PDB 1.10.155
void BSTArray_DestructItems_BSActorPathingMessage(BSTArray_BSActorPathingMessage* pThis, uint32_t aiIndex, uint32_t aiHowMany);
}

// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>::Remove  // src: PDB 1.10.155
void BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Remove(BSTArray_BSActorPathingMessage* pThis, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t iSize = pThis->Base.size;
    if (aiHowMany == iSize) {
        void* pBuffer;
        if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
            pBuffer = (void*)&pThis->Core.Buffer;
        else
            pBuffer = pThis->Core.Buffer.pExternal;

        if (pBuffer != nullptr) {
            BSTArray_DestructItems_BSActorPathingMessage(pThis, 0, iSize);
            pThis->Base.size = 0;
        }
    } else {
        BSTArray_DestructItems_BSActorPathingMessage(pThis, aiIndex, aiHowMany);
        uint32_t count = pThis->Base.size - aiIndex - aiHowMany;
        unsigned __int64 pExternal;
        if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
            pExternal = reinterpret_cast<unsigned __int64>(&pThis->Core.Buffer);
        else
            pExternal = reinterpret_cast<unsigned __int64>(pThis->Core.Buffer.pExternal);

        pThis->Base.MoveItems(reinterpret_cast<void*>(pExternal), aiIndex, aiIndex + aiHowMany, count, 0x18u);
        pThis->Base.size -= aiHowMany;
    }
}

// @f4 0x1424abc20  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_PathingTaskData {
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
void BSTScatterTableKernel_ConditionalRemoveAt_PathingTaskData(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_PathingTaskData(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_PathingTaskData(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_PathingTaskData

// @f4 0x1424abc70  bscore/BSTScatterTable.h:691
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_PathingTaskData(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_PathingTaskData(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_PathingTaskData(self, a, b, c, scratch);
}

// @f4 0x1424abc90  bscore/BSTObjectArena.h:105
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_PathingTaskData(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}

// @f4 0x1424abd10  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_PathingTaskData {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_PathingTaskData(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_PathingTaskData(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_PathingTaskData(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_PathingTaskData

// @f4 0x1424abd60  bscore/BSTObjectArena.h:72
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_Reserve_PathingTaskData(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}

// @f4 0x1424abdf0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_BSPathingNode_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSPathingNode_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 72);
}
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_SetAllocSize

// @f4 0x1424abe40  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSPathManager_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PathingTaskData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSPathManager_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PathingTaskData(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSPathManager_2

// @f4 0x1424abf90  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSPathManager(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_PathingTaskData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSPathManager_2(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSPathManager(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_PathingTaskData(map);
}

// @f4 0x1424ac020  bspathfinding/BSPathManager.cpp:232
// A reference-counted object released with a one-shot flag.  src: reasoned name
struct RefObject {
    virtual void Release(int flags);
};

// The owner of one such object.  src: reasoned name
struct RefOwner {
    char pad00[0x18];
    RefObject* object;  // +0x18
};

// Replaces the owner's object, releasing the old one.  src: reasoned name
void PathingTaskData_SetPathBuilder(RefOwner* self, RefObject* value)
{
    RefObject* old = self->object;
    if (old != NULL)
        old->Release(1);

    self->object = value;
}

// @f4 0x1424ac080  bspathfinding/BSPathManager.h:176
struct BSPathManager;

struct BSPathManager
{
	char pad00[0x8];
	unsigned __int64 UpdateTimer_iStartTime;
	unsigned __int64 UpdateTimer_iTargetTime;
    void SetUpdateTime(float afArg1);
};

extern float BSPrecisionTimer_fFrequencyMS;
unsigned __int64 BSPrecisionTimer_GetTimer();

void BSPathManager::SetUpdateTime(float afArg1)
{
	unsigned __int64 timer = BSPrecisionTimer_GetTimer();
	unsigned __int64 v0 = timer;
	UpdateTimer_iStartTime = v0;
	unsigned __int64 v1 = (__int64)(BSPrecisionTimer_fFrequencyMS * afArg1);
	float v2 = BSPrecisionTimer_fFrequencyMS * afArg1;
	UpdateTimer_iTargetTime = v1;
}

// @f4 0x1424ac100  bspathfinding/BSPathManager.cpp:440
struct Task
{
    uint8_t unknown000[0x60];
    void* event;
    void* waitObject;
    uint8_t unknown070[5];
    uint8_t state;
};

uint32_t PathManagerServer_Shutdown(Task* task)
{
    task->state = 1;
    SetEvent(task->event);
    return WaitForSingleObjectEx(task->waitObject, (uint32_t)-1, FALSE);
}

// @f4 0x1424ac420  bssystem/BSTMessageQueue.h:279
namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPop {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct NiRefObject;
struct NiAVObject;

struct Object
{
    uint8_t pad0[0x2c80];
    Object2* m2c80;
};

struct Object2
{
    uint8_t pad0[0x800];
    unsigned char m800;
    uint8_t pad801[0x11ff];
    unsigned char m1a00;
};

struct Object3
{
    NiAVObject* m0;
};

struct Object4
{
    NiRefObject* m0;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

void BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Add(void*, Object4*);
Object4* BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next(void*, void*);

bool BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPop(Object* apArg1, Object3* aMessage)
{
    Object4* next;
    if (apArg1->m2c80 != 0)
    {
        next = BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next((uint8_t*)apArg1->m2c80 + 0x800, aMessage);
    }
    else
    {
        next = 0;
    }
    bool value3 = next != 0;
    if (value3)
    {
        NiAVObject* oldValue = aMessage->m0;
        NiRefObject* newValue = next->m0;
        int refCount = -1;
        if (oldValue != (NiAVObject*)newValue)
        {
            if (newValue != 0)
            {
                _InterlockedIncrement((long*)&newValue->m_uiRefCount);
            }
            aMessage->m0 = (NiAVObject *)(newValue);
            if (oldValue != 0)
            {
                int result = _InterlockedExchangeAdd((long*)&oldValue->m_uiRefCount, refCount);
                if (result - 1 == 0)
                {
                    oldValue->DeleteThis();
                }
            }
        }
        if (next->m0 != 0)
        {
            NiRefObject* value9 = next->m0;
            long count0 = _InterlockedDecrement((long*)&next->m0->m_uiRefCount);
            if (count0 == 0)
            {
                value9->DeleteThis();
            }
        }
        BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Add((uint8_t*)apArg1->m2c80 + 0x1a00, next);
    }
    return value3;
}
}   // namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPop

// @f4 0x1424ac4e0  bssystem/BSTMessageQueue.h:253
namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPush {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Add(void* self, void* ptr);

struct Cls {
    uint8_t unk00[0x2c80];
    void* unk_2c80;
};

extern "C" bool BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPush(Cls* self, void** aMessage)
{
    void* rax = BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next(reinterpret_cast<uint8_t*>(self->unk_2c80) + 0x1a00);
    void* rdx = rax;
    bool bl = (rax != nullptr);
    if (bl) {
        if (rax != nullptr) {
            void* val = *aMessage;
            *reinterpret_cast<void**>(rdx) = val;
            void* val2 = *aMessage;
            if (val2 != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted*>(val2)->refCount);
            }
            *reinterpret_cast<void**>(rdx) = val2;
        } else {
            rdx = nullptr;
        }
        BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Add(reinterpret_cast<uint8_t*>(self->unk_2c80) + 0x800, rdx);
    }
    return bl;
}
}   // namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPush
