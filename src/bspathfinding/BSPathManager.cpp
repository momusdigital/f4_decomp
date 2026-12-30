// Functions of bspathfinding/BSPathManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSReadWriteLock.h"
#include "BSNonReentrantSpinLock.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include "BSPathingLocation.h"
#include <string.h>
#include <xlocale>
#include "shared/RefCountedBlock.h"
#include "shared/RefObj.h"
#include "shared/SavedContext.h"
#include "shared/ScatterTable.h"
#include "NiAVObject.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "BSTArray_inst.h"
#include "shared/HashEntry.h"
#include "types/BSPathingSolution.h"
#include "shared/IPathBuilder.h"
#include "types/BSActorPathingMessageQueue.h"
#include "types/PathingTaskData.h"
#include "enums/BSContainer.h"

// @f4 0x1424a4370  bspathfinding/BSPathManager.cpp:1984
namespace ns_BSPathManagerUtils_QIsTaskletThread {
extern "C" int atexit(void (*)(void));
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern void* BSPathManager_QInstance_instance;
extern void* instance_UpdateTimer_iStartTime;
extern void* instance_UpdateTimer_iTargetTime;
extern uint8_t instance_bForceImmediate;
extern uint32_t BSPathManager_QInstance_local_static_guard;
extern void atexit_BSPathManager_QInstance_instance();

struct BSPathManagerTaskletThreadInfo
{
    uint8_t pad0[0x40];
    uint32_t threadId;
};

static bool QTaskletThreadIdMatches(uint32_t threadId)
{
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard |= 1;
        instance_UpdateTimer_iStartTime = nullptr;
        instance_UpdateTimer_iTargetTime = nullptr;
        instance_bForceImmediate = 0;
        BSPathManager_QInstance_instance = nullptr;
        atexit(&atexit_BSPathManager_QInstance_instance);
    }
    return threadId == ((BSPathManagerTaskletThreadInfo*)BSPathManager_QInstance_instance)->threadId;
}

namespace BSPathManagerUtils {
    bool QIsTaskletThread();
}

// src: PC_PDB_2019 0x1424a4370
bool BSPathManagerUtils::QIsTaskletThread()
{
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard |= 1;
        instance_UpdateTimer_iStartTime = nullptr;
        instance_UpdateTimer_iTargetTime = nullptr;
        instance_bForceImmediate = 0;
        BSPathManager_QInstance_instance = nullptr;
        atexit(&atexit_BSPathManager_QInstance_instance);
    }
    return BSPathManager_QInstance_instance != nullptr && QTaskletThreadIdMatches(GetCurrentThreadId());
}
}   // namespace ns_BSPathManagerUtils_QIsTaskletThread

// @f4 0x1424a4430  bspathfinding/BSPathManager.cpp:69
struct TargetStruct
{
    int32_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* BSActorPathingMessage_ctor_BSPathManager(TargetStruct* self)
{
    self->unk00 = -1;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1424a4450  bspathfinding/BSPathManager.cpp:78
namespace ns_BSActorPathingMessage_ctor_PATHING_MESSAGE_TYPE {
extern "C" long _InterlockedIncrement(long* addend);

struct BSPathingRequest
{
    uint8_t unknown000[8];
    long uiRefCount;
};

struct BSPathingSolution
{
    long uiRefCount;
};

struct BSActorPathingMessage
{
    uint32_t msgType;
    uint8_t unknown004[4];
    BSPathingRequest* spRequest;
    BSPathingSolution* spSolution;
};

BSActorPathingMessage* BSActorPathingMessage_ctor_PATHING_MESSAGE_TYPE(BSActorPathingMessage* object, uint32_t aType, BSPathingRequest** aspRequest, BSPathingSolution** aspSolution)
{
    object->msgType = aType;
    object->spRequest = *aspRequest;
    BSPathingRequest* firstRef = *aspRequest;
    if (firstRef != NULL)
        _InterlockedIncrement(&firstRef->uiRefCount);
    object->spSolution = *aspSolution;
    BSPathingSolution* secondRef = *aspSolution;
    if (secondRef != NULL)
        _InterlockedIncrement(&secondRef->uiRefCount);
    return object;
}
}   // namespace ns_BSActorPathingMessage_ctor_PATHING_MESSAGE_TYPE

// @f4 0x1424a4490  bspathfinding/BSPathManager.cpp:87
struct RefCountedA
{
    void* vtable;
    long refCount;
};

struct RefCountedB
{
    long refCount;
};

struct SourceData
{
    uint32_t value;
    RefCountedA* first;
    RefCountedB* second;
};

struct DestData
{
    uint32_t value;
    RefCountedA* first;
    RefCountedB* second;
};

DestData* BSActorPathingMessage_ctor_BSPathManager_2(DestData* dest, const SourceData* src)
{
    dest->value = src->value;
    dest->first = src->first;
    RefCountedA* first = src->first;
    if (first)
        _InterlockedIncrement(&first->refCount);
    dest->second = src->second;
    RefCountedB* second = src->second;
    if (second)
        _InterlockedIncrement(&second->refCount);
    return dest;
}

// @f4 0x1424a44d0  bspathfinding/BSPathManager.cpp:96
extern "C" void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(void* a, void* b);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Cls {
    uint32_t unk00;
    uint32_t pad04;
    RefCounted* ptr08;
    uint8_t unk10[0x10];
};

extern "C" Cls* BSActorPathingMessage_operator_assign(Cls* self, Cls* other)
{
    self->unk00 = other->unk00;
    RefCounted* src = other->ptr08;
    RefCounted* dst = self->ptr08;
    if (src != dst) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        self->ptr08 = src;
        if (dst != nullptr) {
            if (_InterlockedDecrement(&dst->refCount) == 0) {
                void** vt = dst->vtable;
                typedef void (*DtorFn)(RefCounted*, int);
                reinterpret_cast<DtorFn>(vt[0])(dst, 1);
            }
        }
    }
    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(&self->unk10, &other->unk10);
    return self;
}

// @f4 0x1424a4540  bspathfinding/BSPathManager.cpp:112
namespace ns_BSActorPathingMessageQueue_Push {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct BSActorPathingMessageQueue {
    uint8_t unk00[8];
    uint8_t sub8[0x28];
    BSSpinLock lock;
    bool Push(void* arg);
};

extern "C" void BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Add(void* sub, void* arg);

bool BSActorPathingMessageQueue::Push(void* arMessage) {
    LockGuard guard(&lock);
    BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Add(sub8, arMessage);
    return true;
}
}   // namespace ns_BSActorPathingMessageQueue_Push

// @f4 0x1424a45c0  bspathfinding/BSPathManager.cpp:123
namespace ns_BSActorPathingMessageQueue_TryPush {
// src: reasoned name unknown; kept as the placeholder.
// Runs BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Add on the inner object only if the spin lock can be taken without waiting; returns whether it ran.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

inline bool TryLock(BSSpinLock& lock)
{
    uint32_t thread = GetCurrentThreadId();
    bool locked;
    if (lock.owningThread == thread)
    {
        _InterlockedIncrement((long*)&lock.lockCount);
        locked = true;
    }
    else
    {
        locked = _InterlockedCompareExchange((long*)&lock.lockCount, 1, 0) == 0;
        if (locked)
        {
            lock.owningThread = thread;
            _mm_mfence();
        }
    }
    return locked;
}

inline void Unlock(BSSpinLock& lock)
{
    uint32_t count = lock.lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

struct Inner
{
    void BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Add(void* argument);
};

struct BSActorPathingMessageQueue
{
    void* unk00;
    Inner inner;
    uint8_t unk09[0x30 - 0x09];
    BSSpinLock lock;

    bool BSActorPathingMessageQueue_TryPush(void* argument);
};

bool BSActorPathingMessageQueue::BSActorPathingMessageQueue_TryPush(void* arMessage)
{
    bool locked = TryLock(lock);
    if (locked)
    {
        inner.BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Add(arMessage);
        Unlock(lock);
    }
    return locked;
}
}   // namespace ns_BSActorPathingMessageQueue_TryPush

// @f4 0x1424a4830  bspathfinding/BSPathManager.cpp:1742
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields8And10And19And0(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    fields[25] = 0;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    return fields;
}

// @f4 0x1424a49e0  bspathfinding/BSPathManager.cpp:1768
namespace ns_BSPathManager_Release {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// worker thread object (dtor at 0x1424a6cd0)
class PathManagerImpl
{
public:
    ~PathManagerImpl() throw();

    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }

    char pad00[0x60];
    void* Server_HaveWork;    // 0x60
    void* Server_WorkComplete;       // 0x68
    char pad70[4];
    bool Server_bOpen;       // 0x74
    bool Server_bShutdown;          // 0x75
};

struct BSPathManager
{
    PathManagerImpl* worker;

    void BSPathManager_Release();
};

// Stops the worker thread, waits for it to exit and frees it.
void BSPathManager::BSPathManager_Release()
{
    ScopedMemoryContext context(0x4a);
    PathManagerImpl* w = worker;
    w->Server_bOpen = false;
    SetEvent(w->Server_HaveWork);
    w->Server_bShutdown = true;
    SetEvent(w->Server_HaveWork);
    WaitForSingleObjectEx(w->Server_WorkComplete, 0xffffffff, 0);
    delete worker;
    worker = 0;
}
}   // namespace ns_BSPathManager_Release

// @f4 0x1424a4e90  bspathfinding/BSPathManager.cpp:1848
namespace ns_BSPathManager_DrawPath_NiAVObject {
// Under memory context 8, hands the block to one of the owner's two allocators (+0x100 when the flag is set,
// +0x2e00 otherwise) through its virtual slot 1; always returns true. Real name unknown.

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() throw() { etMemContextS = saved; }
    uint32_t saved;
};

class BlockAllocator
{
public:
    virtual ~BlockAllocator();
    virtual void Release(void* block);

    void ReleaseBlock(void* block) throw() { Release(block); }
};

struct PathManagerImpl
{
    char unk0000[0x100];
    BlockAllocator first;                     // 0100
    char unk0108[0x2e00 - 0x108];
    BlockAllocator second;                    // 2e00
};

struct BSPathManager
{
    bool BSPathManager_DrawPath_NiAVObject(void* block, bool useFirst);

    PathManagerImpl* allocators;
};

bool BSPathManager::BSPathManager_DrawPath_NiAVObject(void* aspNode, bool abDraw)
{
    MemoryContextScope scope(8);
    BlockAllocator& allocator = abDraw ? allocators->first : allocators->second;
    allocator.ReleaseBlock(aspNode);
    return true;
}
}   // namespace ns_BSPathManager_DrawPath_NiAVObject

// @f4 0x1424a4f00  bspathfinding/BSPathManager.cpp:1855
namespace ns_BSPathManager_DrawPath_NiNode {
extern __declspec(thread) uint32_t etMemContextS;

struct Pool
{
    virtual ~Pool();
    virtual void Push(void* block);
};

struct PathManagerImpl
{
    uint8_t unk0000[0x100];
    Pool primary;
    uint8_t unk0108[0x2cf8];
    Pool secondary;
};

struct BSPathManager
{
    PathManagerImpl* pools;

    bool BSPathManager_DrawPath_NiNode(void* block, bool usePrimary);
};

bool BSPathManager::BSPathManager_DrawPath_NiNode(void* aspNode, bool abDraw)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 8;
    Pool* pool = abDraw ? &pools->primary : &pools->secondary;
    pool->Push(aspNode);
    etMemContextS = saved.value;
    return true;
}
}   // namespace ns_BSPathManager_DrawPath_NiNode

// @f4 0x1424a4f70  bspathfinding/BSPathManager.cpp:1870
namespace ns_BSPathManager_GetRayCastPath {
struct BSPathManager;

struct BSPathManager
{
	unsigned __int64 pImpl;
    void GetRayCastPath(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4);
};

extern __declspec(thread) unsigned int etMemContextS;
void PathManagerImpl_GetRayCastPath(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSPathManager::GetRayCastPath(unsigned __int64 aspRequest, unsigned __int64 aStartLocation, unsigned __int64 aGoalLocation, unsigned __int64 aRetPath)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x4a;
	PathManagerImpl_GetRayCastPath(pImpl, aspRequest, aStartLocation, aGoalLocation, aRetPath);
	etMemContextS = v0;
}
}   // namespace ns_BSPathManager_GetRayCastPath

// @f4 0x1424a4fd0  bspathfinding/BSPathManager.cpp:1863
namespace ns_BSPathManager_GetRayCastPathToNavMesh {
struct BSPathManager;

struct BSPathManager
{
	unsigned __int64 pImpl;
    void GetRayCastPathToNavMesh(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, bool auiArg5);
};

extern __declspec(thread) unsigned int etMemContextS;
void PathManagerImpl_GetRayCastPathToNavmesh(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void BSPathManager::GetRayCastPathToNavMesh(unsigned __int64 aspRequest, unsigned __int64 aEdges, unsigned __int64 aGoalLocation, unsigned __int64 aRetPath, bool abStart)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x4a;
	PathManagerImpl_GetRayCastPathToNavmesh(pImpl, aspRequest, aEdges, aGoalLocation, aRetPath, (unsigned char)((unsigned char)abStart));
	etMemContextS = v0;
}
}   // namespace ns_BSPathManager_GetRayCastPathToNavMesh

// @f4 0x1424a5030  bspathfinding/BSPathManager.cpp:1879
void PathManagerImpl_QueueHavokPathRequest(void*);

void BSPathManager_QueueHavokPathRequest(void* apArg1)
{
    PathManagerImpl_QueueHavokPathRequest(*(void**)apArg1);
}

// @f4 0x1424a5040  bspathfinding/BSPathManager.cpp:1886
namespace ns_BSPathManager_Update {
// Runs PathManagerImpl_Update on the object at +0x0 inside the thread's memory context 0x4a, restoring the previous context afterwards.
// Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

struct Target;
void PathManagerImpl_Update(Target* target, void* argument) throw();

struct Owner
{
    void Run(void* argument);
    Target* target;   // 0
};

void Owner::Run(void* apPhysicsPathingJobList)
{
    MemoryContextScope scope(0x4a);
    PathManagerImpl_Update(target, apPhysicsPathingJobList);
}
}   // namespace ns_BSPathManager_Update

// @f4 0x1424a5130  bspathfinding/BSPathManager.cpp:1909
// The object reached through the owner's first pointer field.
struct InnerObject {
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
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    uint32_t unk98;
};

// The owner of that object.
struct OuterObject {
    InnerObject* inner;
};

// True when the inner object's state word equals two.
bool BSPathManager_QPaused(OuterObject* self)
{
    InnerObject* inner = self->inner;
    return inner->unk98 == 2;
}

// @f4 0x1424a51a0  bspathfinding/BSPathManager.cpp:1915
struct BSPathManager_QIdle_Data
{
    uint8_t  unk00[0x98];
    uint32_t count; // 0x98
};

// Reasoned: whether the referenced data's count is 0.
struct BSPathManager_QIdle_Ref
{
    BSPathManager_QIdle_Data* data;
    bool BSPathManager_QIdle() const;
};

bool BSPathManager_QIdle_Ref::BSPathManager_QIdle() const
{
    return data->count == 0;
}

// @f4 0x1424a5260  bspathfinding/BSPathManager.cpp:1955
void PathManagerImpl_SetRequestPathBuilder(void*);

void BSPathManager_SetRequestPathBuilder(void* apArg1)
{
    PathManagerImpl_SetRequestPathBuilder(*(void**)apArg1);
}

// @f4 0x1424a5270  bspathfinding/BSPathManager.cpp:1962
void PathManagerImpl_GetRequestPathBuilder(void*);

void BSPathManager_GetRequestPathBuilder(void* apArg1)
{
    PathManagerImpl_GetRequestPathBuilder(*(void**)apArg1);
}

// @f4 0x1424a5280  bspathfinding/BSPathManager.cpp:595
namespace ns_PathingTaskData_ctor_BSPathManager {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// How many pathing tasks exist.  src: reasoned (.data)
extern uint32_t ActivePathingTaskDatas;

// One path request and the state of its search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSPathingRequest;
class PathingTaskData {
public:
    PathingTaskData();

    uint32_t state;
    BSPathingRequest* request;
    BSPathingSolution* messageQueue;
    IPathBuilder* path;
    PathingTaskData* searcher;
    BSReadWriteLock lock;
    BSTArray startNodes;
    BSTArray goalNodes;
    BSActorPathingMessageQueue* result;
    uint32_t flags;
    bool done;
    bool cancelled;
};

// src: modding community (Buffout 4 PDB)
PathingTaskData::PathingTaskData() : state(0), request(0), messageQueue(0), path(0), searcher(0), result(0), flags(0),
    done(false), cancelled(false)
{
    ++ActivePathingTaskDatas;
}
}   // namespace ns_PathingTaskData_ctor_BSPathManager

// @f4 0x1424a5300  bspathfinding/BSPathManager.cpp:602
namespace ns_PathingTaskData_ctor_BSTSmartPointer {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// How many pathing tasks exist.  src: reasoned (.data)
extern uint32_t ActivePathingTaskDatas;

// A counted pointer.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTSmartPointer {
    void* object;
};

// One path request and the state of its search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSPathingRequest;
class PathingTaskData {
public:
    PathingTaskData();
    PathingTaskData(BSTSmartPointer& request, BSTSmartPointer& messageQueue);

    // PathingTaskData::SetRequest  // src: modding community (Buffout 4 PDB)
    void PathingTaskData_Setup(BSTSmartPointer& request, BSTSmartPointer& messageQueue);

    uint32_t state;
    BSPathingRequest* request;
    BSPathingSolution* messageQueue;
    IPathBuilder* path;
    PathingTaskData* searcher;
    BSReadWriteLock lock;
    BSTArray startNodes;
    BSTArray goalNodes;
    BSActorPathingMessageQueue* result;
    uint32_t flags;
    bool done;
    bool cancelled;
};

// src: modding community (Buffout 4 PDB)
PathingTaskData::PathingTaskData(BSTSmartPointer& request, BSTSmartPointer& messageQueue) : state(0), request(0), messageQueue(0), path(0), searcher(0), result(0), flags(0),
    done(false), cancelled(false)
{
    ++ActivePathingTaskDatas;
    PathingTaskData_Setup(request, messageQueue);
}
}   // namespace ns_PathingTaskData_ctor_BSTSmartPointer

// @f4 0x1424a5790  bspathfinding/BSPathManager.cpp:610
namespace ns_PathingTaskData_Setup {
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    volatile long refCount;
};

struct BSActorPathingMessageQueue {
    volatile long refCount;
};

void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* set, uint32_t flags);

struct PropertyPointer {
    PropertyPointer& operator=(const PropertyPointer& other) {
        BSPathingRequest* incoming = other.object;
        BSPathingRequest* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    BSPathingRequest* object;
};

struct TexturePointer {
    TexturePointer& operator=(const TexturePointer& other) {
        BSActorPathingMessageQueue* incoming = other.object;
        BSActorPathingMessageQueue* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSActorPathingMessageQueue_scalar_deleting_dtor(old, 1);
            }
        }
        return *this;
    }

    BSActorPathingMessageQueue* object;
};

struct PathingTaskData {
    void PathingTaskData_Setup(const PropertyPointer& newProperty, const TexturePointer& newTextures);

    uint64_t unk00;
    PropertyPointer spRequest;
    uint8_t unk10[0x50];
    TexturePointer spMessageQueue;
};

// Sets both the shader property and the texture set.
void PathingTaskData::PathingTaskData_Setup(const PropertyPointer& aspRequest, const TexturePointer& aspMessageQueue) {
    spRequest = aspRequest;
    spMessageQueue = aspMessageQueue;
}
}   // namespace ns_PathingTaskData_Setup

// @f4 0x1424a7570  bspathfinding/BSPathManager.cpp:1245
extern "C" bool PathManagerImpl_DrawPath_NiAVObject(void* self, uint32_t aspNode, uint8_t flag)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    void** obj;
    if (flag) {
        obj = reinterpret_cast<void**>(p + 0x100);
    } else {
        obj = reinterpret_cast<void**>(p + 0x2E00);
    }
    void** vtable = static_cast<void**>(*obj);
    typedef void (*Fn)(void*);
    Fn fn = reinterpret_cast<Fn>(vtable[1]);
    fn(obj);
    return true;
}

// @f4 0x1424a75b0  bspathfinding/BSPathManager.cpp:1256
extern "C" bool PathManagerImpl_DrawPath_NiNode(void* self, uint32_t unused, bool flag)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    if (flag) {
        p += 0x100;
    } else {
        p += 0x2E00;
    }
    void** vtbl = *reinterpret_cast<void***>(p);
    typedef void (*Fn)(void*);
    Fn fn = reinterpret_cast<Fn>(vtbl[1]);
    fn(p);
    return true;
}

// @f4 0x1424a79b0  bspathfinding/BSPathManager.cpp:1310
namespace ns_PathManagerImpl_RequestPause {
// Under the object's spin lock (+0xb0): an idle state (0) becomes 1 (clearing the following word), state 3
// becomes 2; the request counter (+0xb8) is bumped either way. Real names unknown.

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();   // BSSpinLock::Lock

// Holds a BSSpinLock for a scope.  src: modding community (BSAutoLock)
struct LocalBSAutoLock
{
    LocalBSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~LocalBSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct StatefulObject
{
    void Request();

    char unk00[0x98];
    int32_t state;        // 98
    int32_t stateData;    // 9c
    char unka0[0xb0 - 0xa0];
    BSSpinLock lock;      // b0
    int32_t requests;     // b8
};

void StatefulObject::Request()
{
    LocalBSAutoLock locker(&lock);
    switch (state) {
    case 0:
        state = 1;
        stateData = 0;
        break;
    case 3:
        state = 2;
        break;
    }
    ++requests;
}
}   // namespace ns_PathManagerImpl_RequestPause

// @f4 0x1424a7a40  bspathfinding/BSPathManager.cpp:1335
namespace ns_PathManagerImpl_Pause {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct PathManagerImpl
{
    void PathManagerImpl_Pause() throw();
    void PathManagerImpl_RequestPause() throw();
    void PathManagerImpl_Update(void* arg) throw();

    char pad00[0x98];
    int state;              // 0x98
    char pad9c[0xb0 - 0x9c];
    BSSpinLock lock;        // 0xb0
};

struct Spinner
{
    Spinner() : count(0) {}
    void Yield()
    {
        if (count < 10000)
        {
            ++count;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    uint32_t count;
};

void PathManagerImpl::PathManagerImpl_Pause() throw()
{
    BSAutoLock guard(&lock);
    PathManagerImpl_RequestPause();
    Spinner spinner;
    while (state != 2)
    {
        PathManagerImpl_Update(0);
        spinner.Yield();
    }
}
}   // namespace ns_PathManagerImpl_Pause

// @f4 0x1424a7b10  bspathfinding/BSPathManager.cpp:1361
namespace ns_PathManagerImpl_Resume {
// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

void PathManagerImpl_Update(void* self, int arg) throw();

// Backs off while waiting: yields the time slice for the first 10000 spins, then sleeps 1 ms each time.
struct SpinWait
{
    SpinWait() throw() : spins(0) {}
    void Yield() throw()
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

    uint32_t spins;
};

struct PathManagerImpl
{
    bool PathManagerImpl_Resume();

    char pad00[0x98];
    int state;         // 0x98
    char pad9c[0xb0 - 0x9c];
    BSSpinLock lock;            // 0xb0
    int uiRequestPauseCount;               // 0xb8
};

bool PathManagerImpl::PathManagerImpl_Resume()
{
    BSAutoLock guard(&lock);
    bool last = --uiRequestPauseCount == 0;
    if (last)
    {
        switch (state)
        {
        case 1:
            state = 0;
            break;
        case 2:
            state = 3;
            break;
        }
        SpinWait wait;
        while (state != 0)
        {
            PathManagerImpl_Update(this, 0);
            wait.Yield();
        }
    }
    return last;
}
}   // namespace ns_PathManagerImpl_Resume

// @f4 0x1424a7c30  bspathfinding/BSPathManager.cpp:1417
namespace ns_PathManagerImpl_CancelCurrentPathsAndPause {
extern "C" {
__declspec(dllimport) int __stdcall SetEvent(void* hEvent);
__declspec(dllimport) int __stdcall ResetEvent(void* hEvent);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
}


void BSReadWriteLock_LockForWrite(BSReadWriteLock* self);   // LockForWrite
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* self);   // UnlockWrite

template <class T>
struct BSAutoLockSpinPolicy {
    static void Lock(T& arLock)
    {
        unsigned int uiSpins = 0;
        while (_InterlockedCompareExchange((long*)(&arLock.uiLock), 1, 0) != 0)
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
        _mm_mfence();
    }
    static void Unlock(T& arLock)
    {
        _mm_mfence();
        _InterlockedExchange((long*)(&arLock.uiLock), 0);
    }
};


class PathingTaskData
{
public:
    ~PathingTaskData();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

    void Process();
    unsigned int uiRefCount;
    PathingTaskData* pNext;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement((long*)(&apPtr->uiRefCount));
            pPtr = apPtr;
            if (pOld && _InterlockedDecrement((long*)(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement((long*)(&pObject->uiRefCount)) == 0)
            delete pObject;
    }

    T* pPtr;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Continue,
        Stop
    };
}

namespace
{
    struct ClearDataMapFunctor
    {
        BSContainer::ForEachResult operator()(BSPathingRequest* apRequest, const BSTSmartPointer<PathingTaskData>& aspData);
    };
}

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 BSTHashMap<BSPathingRequest *,BSTSmartPointer<PathingTaskData>> (BSTScatterTableBase layout)
class RequestDataMap
{
public:
    typedef BSTScatterTableEntry<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTScatterTableDefaultKVStorage> Entry;

    template <class Functor>
    __forceinline void KillTable(Functor& aFunctor, bool abFreeMemory)
    {
        Entry* entry = pTable;
        if (entry)
        {
            for (unsigned remaining = uiSize; remaining--; ++entry)
            {
                if (entry->pNext)
                {
                    aFunctor(entry->key, entry->value);
                    entry->pNext = 0;
                    entry->~Entry();
                }
            }
            if (abFreeMemory)
            {
                MemoryManager::Instance().Deallocate(pTable, false);
                uiSize = 0;
                pTable = 0;
            }
        }
        else
            uiSize = 0;
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    unsigned __int64 uiHashPad;   // +00
    unsigned int uiPad08;         // +08
    unsigned int uiSize;          // +0C
    unsigned int uiFree;          // +10
    unsigned int uiLastFree;      // +14
    Entry* pTerminator;           // +18
    unsigned __int64 uiAllocPad;  // +20
    Entry* pTable;                // +28
};

namespace
{
    struct PathManagerServer
    {
        // BSThread base (0x00-0x50)
        void* pThreadVtbl;              // 0x00
        void* pCSDebugInfo;             // 0x08 (CRITICAL_SECTION)
        long lCSLockCount;              // 0x10
        long lCSRecursionCount;         // 0x14
        void* hCSOwningThread;          // 0x18
        void* hCSLockSemaphore;         // 0x20
        unsigned __int64 uiCSSpinCount; // 0x28
        void* hThread;                  // 0x30
        void* hMainThread;              // 0x38
        unsigned int uiThreadID;        // 0x40
        unsigned int uiMainThreadID;    // 0x44
        bool bInitialized;              // 0x48
        PathingTaskData* pTaskHead;
        PathingTaskData** ppTaskTail;
        void* hWakeEvent;           // 0x60
        void* hCompletionEvent;     // 0x68
        BSNonReentrantSpinLock kTaskLock;
        bool bAttachOpen;           // 0x74

        void WaitForCompletion(bool abPoll)
        {
            if (abPoll)
            {
                BSTSmartPointer<PathingTaskData> spTask;
                bool bHasTask;
                do
                {
                    {
                        BSAutoLock<BSNonReentrantSpinLock, BSAutoLockSpinPolicy> kLocker(kTaskLock);
                        PathingTaskData* pTask = pTaskHead;
                        bHasTask = pTask != 0;
                        spTask = pTask;
                        if (bHasTask)
                        {
                            _InterlockedDecrement((long*)(&pTask->uiRefCount));
                            if (pTask->pNext)
                            {
                                pTaskHead = pTask->pNext;
                            }
                            else
                            {
                                pTaskHead = 0;
                                ppTaskTail = &pTaskHead;
                            }
                        }
                    }
                    if (bHasTask)
                        spTask->Process();
                } while (bHasTask);
            }
            else
            {
                WaitForSingleObjectEx(hCompletionEvent, 0xFFFFFFFF, 0);
            }
        }
        void OpenAttach()
        {
            if (!bAttachOpen)
            {
                ResetEvent(hCompletionEvent);
                bAttachOpen = true;
            }
        }
    };
}

// BSTArray<PathManagerMessage,BSTArrayHeapAllocator> (0x18)
struct PathManagerMessageArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// BSTCommonStaticMessageQueue<NiPointer<NiAVObject>,256> (0x2D00, 128-byte aligned)
struct __declspec(align(128)) PathQueue
{
    void* pQueueVtbl;                   // 0x00
    BSSpinLock kQueueLock;              // 0x08
    char cQueueBuffer[0x2D00 - 0x20];   // 0x10, the static queue storage
    unsigned int uiNumEntries;          // 0x2CF0
    unsigned int uiPushIndex;           // 0x2CF4
    unsigned int uiPopIndex;            // 0x2CF8
};

class PathManagerImpl
{
public:
    enum PATH_MANAGER_STATE
    {
        RUNNING,
        PAUSE_REQUESTED,
        PAUSED
    };

    void CancelCurrentPathsAndPause() throw();

private:
    void ProcessTaskletMessages();

    PathManagerServer Server;                 // 0x00
    BSSpinLock TaskletsCompleteQueueLock;     // 0x78
    PathManagerMessageArray TaskletsCompleteQueue;// 0x80
    PATH_MANAGER_STATE eState;                // 0x98
    unsigned int iPauseRetryCount;            // 0x9C
    BSSpinLock TaskCountLock;                 // 0xA0
    unsigned int iCurrentTaskCount;           // 0xA8
    bool bCancelPaths;                        // 0xAC
    BSSpinLock UpdateSpinLock;                // 0xB0
    unsigned int uiRequestPauseCount;         // 0xB8
    PathQueue PathsToDraw;                    // 0x100
    PathQueue PathsToRemove;                  // 0x2E00
    BSReadWriteLock RequestDataMapLock;       // 0x5B00
    RequestDataMap RequestToTaskletDataMap;   // 0x5B08
};

// src: PC_PDB_2019 0x1424a7c30
void PathManagerImpl::CancelCurrentPathsAndPause() throw()
{
    BSAutoLock<BSSpinLock> kUpdateLock(UpdateSpinLock);

    Server.bAttachOpen = false;
    SetEvent(Server.hWakeEvent);
    bCancelPaths = true;
    Server.WaitForCompletion(false);
    ProcessTaskletMessages();

    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kMapLock(RequestDataMapLock);
        ClearDataMapFunctor kFunctor;
        RequestToTaskletDataMap.KillTable(kFunctor, false);
    }

    ++uiRequestPauseCount;
    eState = PAUSE_REQUESTED;
    struct RetryBox { unsigned int v; } retryBox; retryBox.v = 0;
    TaskCountLock.Lock();
    while (iCurrentTaskCount > 0)
    {
        TaskCountLock.Unlock();
        if (retryBox.v < 10000)
        {
            ++retryBox.v;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
        BSSpinLock& rTaskLock = TaskCountLock;
        unsigned int uiThread = GetCurrentThreadId();
        if (rTaskLock.owningThread == uiThread)
        {
            _InterlockedIncrement((long*)(&rTaskLock.lockCount));
        }
        else
        {
            struct SpinBox { unsigned int v; } spinBox; spinBox.v = 0;
            while (_InterlockedCompareExchange((long*)(&rTaskLock.lockCount), 1, 0) != 0)
            {
                if (spinBox.v < 10000)
                {
                    ++spinBox.v;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
            }
            rTaskLock.owningThread = uiThread;
            _mm_mfence();
        }
    }
    eState = PAUSED;
    TaskCountLock.Unlock();

    bCancelPaths = false;
    Server.OpenAttach();
}
}   // namespace ns_PathManagerImpl_CancelCurrentPathsAndPause

// @f4 0x1424a7f60  bspathfinding/BSPathManager.cpp:1481
namespace ns_PathManagerImpl_TaskTryLock {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct PathManagerImpl {
    uint8_t unk00[0x98];
    uint32_t eState;
    uint32_t iPauseRetryCount;
    BSSpinLock lock;
    uint32_t iCurrentTaskCount;
    bool TaskTryLock();
};

bool PathManagerImpl::TaskTryLock() {
    LockGuard guard(&lock);
    bool empty = (eState == 0);
    if (empty) {
        ++iCurrentTaskCount;
    }
    return empty;
}
}   // namespace ns_PathManagerImpl_TaskTryLock

// @f4 0x1424a7fe0  bspathfinding/BSPathManager.cpp:1492
namespace ns_PathManagerImpl_TaskUnlock {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct PathManagerImpl {
    uint8_t unk00[0xa0];
    BSSpinLock lock;
    int32_t iCurrentTaskCount;
    void TaskUnlock();
};

void PathManagerImpl::TaskUnlock() {
    LockGuard guard(&lock);
    --iCurrentTaskCount;
}
}   // namespace ns_PathManagerImpl_TaskUnlock

// @f4 0x1424a8610  bspathfinding/BSPathManager.cpp:1106
namespace ns_BSPathManager_lambda_86052b62_operator_call {
uint64_t BSJobs_JobList_AddJob(uint64_t, uint64_t, uint64_t, uint32_t);

extern unsigned char PathingTaskData_ProcessPhysicsPathingTask_address[];

uint32_t BSPathManager_lambda_86052b62_operator_call(uint64_t self, uint64_t arg2, uint64_t aspTaskData)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(aspTaskData);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x68);
    if (value2 != 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3);
        *reinterpret_cast<uint8_t*>(value1 + 0x6d) = static_cast<uint8_t>(value4 == 0);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(aspTaskData);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value6);
        const uint64_t callResult1 = BSJobs_JobList_AddJob(value8, reinterpret_cast<uintptr_t>(PathingTaskData_ProcessPhysicsPathingTask_address), value7, 0);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(self);
        *reinterpret_cast<uint32_t*>(value10) = (*reinterpret_cast<const uint32_t*>(value10) + 1);
        return BSContainer::Continue;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1 + 0x69);
    if (value3 == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4);
    *reinterpret_cast<uint8_t*>(value1 + 0x6d) = static_cast<uint8_t>(value5 == 0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(aspTaskData);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value7);
    const uint64_t callResult1 = BSJobs_JobList_AddJob(value9, reinterpret_cast<uintptr_t>(PathingTaskData_ProcessPhysicsPathingTask_address), value8, 0);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint32_t*>(value11) = (*reinterpret_cast<const uint32_t*>(value11) + 1);
    return BSContainer::Continue;
}
}   // namespace ns_BSPathManager_lambda_86052b62_operator_call

// @f4 0x1424a8670  bspathfinding/BSPathManager.cpp:1120
namespace ns_BSPathManager_lambda_51e1baeb_operator_call {
int64_t BSPrecisionTimer_GetTimer();
int atexit_atonexit(void (*func)());

// A countdown measured in performance-counter ticks.
struct TickTimer {
    void* unk00;
    int64_t start;
    int64_t duration;
    bool unk18;
    bool unk19;

    bool IsExpired() const { return duration != 0 && BSPrecisionTimer_GetTimer() - start > duration; }
};

// The shared timer, the guard bit that records its construction, and its exit-time cleanup.
extern TickTimer BSPathManager_QInstance_instance;
extern uint32_t BSPathManager_QInstance_local_static_guard;
void atexit_BSPathManager_QInstance_instance();

// Returns the shared timer, constructing it and registering its cleanup on first use.
inline TickTimer& GetTimer()
{
    if (!(BSPathManager_QInstance_local_static_guard & 1)) {
        BSPathManager_QInstance_local_static_guard |= 1;
        BSPathManager_QInstance_instance.start = 0;
        BSPathManager_QInstance_instance.duration = 0;
        BSPathManager_QInstance_instance.unk19 = false;
        BSPathManager_QInstance_instance.unk00 = 0;
        atexit_atonexit(atexit_BSPathManager_QInstance_instance);
    }
    return BSPathManager_QInstance_instance;
}

// The object whose pending work is flushed before the timer is read.
struct TimedOwner {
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
    void* unk50;
    void* unk58;
    void* unk60;
    bool unk68;
    bool unk69;
};

void PathingTaskData_ProcessPhysicsPathingTask(TimedOwner* owner);

// Flushes the owner's pending work, then returns nonzero while the shared timer has not run out.
int BSPathManager_lambda_51e1baeb_operator_call(void*, void*, TimedOwner** aspTaskData)
{
    TimedOwner* owner = *aspTaskData;
    if (owner->unk68 || owner->unk69) {
        PathingTaskData_ProcessPhysicsPathingTask(owner);
    }
    return !GetTimer().IsExpired();
}
}   // namespace ns_BSPathManager_lambda_51e1baeb_operator_call

// @f4 0x1424a8740  bspathfinding/BSPathManager.cpp:1131
uint64_t PathManagerServer_AttachTask(uint64_t, uint64_t);

uint32_t BSPathManager_lambda_0e022c9f_operator_call(uint64_t self, uint64_t arg2, uint64_t aspTaskData)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(aspTaskData);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x68);
    if (value2 != 0) {
        return 1;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1 + 0x69);
    if (value3 != 0) {
        return 1;
    }
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value1 + 0x6c);
    if (value4 == 0) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self);
    PathManagerServer_AttachTask(value5, aspTaskData);
    return 1;
}

// @f4 0x1424a8770  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSPathingRequest_BSPathManager: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSPathingRequest_BSPathManager(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1424a8790  bscore/BSCRC32.h:96
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSPathingRequest_BSIntToType_BSPathManager(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *source, scale);
    return value;
}

// @f4 0x1424a87d0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PathingTaskData {
// Releases the entry's value object.  src: reasoned (call on removal)
extern void BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(void* value);

struct ScatterTableEntry
{
    uint64_t key;
    void* value;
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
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
                        BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(entry->value);
                    } else {
                        entry->next = 0;
                        BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(entry->value);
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PathingTaskData

// @f4 0x1424a8990  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSPathingNode_BSScrapArrayAllocator {
struct FormatResource;
struct FormatName;

struct BSPathingNode;
BSPathingNode* BSPathingNode_ctor_2(BSPathingNode* destination, const BSPathingNode& source) throw();

struct BSPathingNode
{
    __forceinline BSPathingNode(const BSPathingNode& source) throw()
    {
        BSPathingNode_ctor_2(this, source);
    }

    uint32_t Location_Location_x;
    float Location_Location_y;
    float Location_Location_z;
    const FormatName* Location_pNavMesh;
    const FormatName* Location_pNavMeshes;
    FormatResource* Location_spCell;
    uint16_t Location_usTriangle;
    uint8_t Location_uiFlags;
    uint8_t Location_uiClientData;
    FormatResource* spActionAtNode;
    uint32_t Tangent_x;
    float Tangent_y;
    uint32_t Tangent_z;
};

struct StyleArray
{
    void* heap;
    BSPathingNode* entries;
};


void BSTArray_ConstructItems_BSPathingNode_BSScrapArrayAllocator(StyleArray* array, uint32_t aiStartIndex, uint32_t aiCount, const BSPathingNode& aP0)
{
    BSPathingNode* destination = array->entries + aiStartIndex;
    if (aiCount != 0)
    {
        size_t remaining = aiCount;
        do
        {
            new (destination) BSPathingNode(aP0);
            ++destination;
        }
        while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSPathingNode_BSScrapArrayAllocator

// @f4 0x1424a8a30  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSPathManager {
// Reference counter of the engine's intrusive smart pointers.  // src: PC_PDB_2019
struct BSIntrusiveRefCounted
{
    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

// The message a path node carries an action for.  // src: PC_PDB_2019
class MovementMessage : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementMessage();
};

// Intrusive smart pointer: assigning releases the old target and takes a reference on the new one.  // src: CommonLibF4
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        if (arRHS.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }

    T* pPtr;  // 0x00
};

// Copies a location's position, cell and triangle.  // BSPathingLocation::operator= at 0x1424891f0
extern "C" void BSPathingLocation_operator_assign(BSPathingLocation* pDest, const BSPathingLocation* pSource);

// Copy a vector field by field.  // src: reasoned
inline void AssignPoint(NiPoint3& arDest, const NiPoint3& arSource)
{
    arDest.x = arSource.x;
    arDest.y = arSource.y;
    arDest.z = arSource.z;
}

// One waypoint of a built path: where it is and how it is left.  // src: PC_PDB_2019
class BSPathingNode
{
public:
    BSPathingLocation Location;                                                          // 0x00
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;   // 0x30
    NiPoint3 Tangent;                                                                    // 0x38
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apEntry) : pEntry(apEntry) {}

        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const T* pEntry;
    };

    const_iterator begin() const
    {
        const T* first = 0;
        if (size)
            first = static_cast<const T*>(this->data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<const T*>(this->data) + size;
        return const_iterator(last);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// Copies every node into the destination array, growing it only when its buffer is too small.
// src: PC_PDB_2019 0x1424a8a30
template <>
template <>
bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::CopyTo<BSPathingNode, BSScrapArrayAllocator>(BSTArray<BSPathingNode, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (const BSPathingNode& rItem : *this)
        {
            BSPathingNode& rDest = arDestArray[uiIndex++];
            BSPathingLocation_operator_assign(&rDest.Location, &rItem.Location);
            rDest.spActionAtNode = rItem.spActionAtNode;
            AssignPoint(rDest.Tangent, rItem.Tangent);
        }
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size
            || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingNode)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const BSPathingNode& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                {
                    BSPathingNode& rDest = arDestArray[uiIndex++];
                    BSPathingLocation_operator_assign(&rDest.Location, &rItem.Location);
                    rDest.spActionAtNode = rItem.spActionAtNode;
                    AssignPoint(rDest.Tangent, rItem.Tangent);
                }
                else
                {
                    arDestArray.Add(rItem);
                }
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSPathManager

// @f4 0x1424a8c40  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0e022c9f {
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


// A request for a path.  src: modding community (Buffout 4 PDB, name)

// The work of one pathing task.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (flags at +0x68,
// +0x69 and +0x6c)
class PathingTaskData {
public:
    uint8_t pad00[0x68];
    bool flag68;
    bool flag69;
    uint8_t pad6a[2];
    bool flag6c;
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }

    T* object;
};

namespace {
// The server that runs pathing tasks.  src: modding community (Buffout 4 PDB, name)
class PathManagerServer {
public:
    // `anonymous_namespace'::PathManagerServer::AttachTask  // src: modding community (Buffout 4 PDB)
    void PathManagerServer_AttachTask(BSTSmartPointer<PathingTaskData>& task);
};
}

// A hash table: pathing requests to their tasks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class TaskTable {
public:
    struct Entry {
        BSPathingRequest* key;
        BSTSmartPointer<PathingTaskData> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_0e022c9fd02e0c8f945772d4ffe4a671_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_0e022c9f(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_0e022c9fd02e0c8f945772d4ffe4a671_: attaches each task whose flags allow it (its type has no name in C++).
struct AttachReadyTasks {
    BSContainer::ForEachResult operator()(BSPathingRequest*& request, BSTSmartPointer<PathingTaskData>& task)
    {
        if (!task->flag68 && !task->flag69 && task->flag6c) {
            server->PathManagerServer_AttachTask(task);
        }
        return BSContainer::kContinue;
    }

    PathManagerServer* server;
};

// Calls the functor on each used entry until it says to stop.
template <>
void TaskTable::BSTScatterTableBase_ForEachImpl_lambda_0e022c9f<AttachReadyTasks>(AttachReadyTasks& functor)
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
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0e022c9f

// @f4 0x1424a8cf0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_51e1baeb {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSPathingRequest;

struct PathingTaskData {
    unsigned char pad[0x68];
    unsigned char flag68;
    unsigned char flag69;
};

extern "C" {
extern int64_t instance_UpdateTimer_iStartTime;
extern int64_t instance_UpdateTimer_iTargetTime;
extern unsigned char instance_bForceImmediate;
extern int64_t BSPathManager_QInstance_instance;
extern unsigned int BSPathManager_QInstance_local_static_guard;
extern unsigned char atexit_BSPathManager_QInstance_instance_address;
extern void PathingTaskData_ProcessPhysicsPathingTask(PathingTaskData* aTask);
extern int64_t BSPrecisionTimer_GetTimer(void);
extern void atexit_atonexit(void* aFunction);
}

struct PathingFunctor {
    BSContainer::ForEachResult operator()(BSPathingRequest* const&, PathingTaskData* const& aValue) const;
};

BSContainer::ForEachResult PathingFunctor::operator()(BSPathingRequest* const&, PathingTaskData* const& aValue) const
{
    PathingTaskData* object = aValue;
    if (object->flag68 != 0 || object->flag69 != 0)
        PathingTaskData_ProcessPhysicsPathingTask(object);

    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard |= 1;
        instance_UpdateTimer_iStartTime = 0;
        instance_UpdateTimer_iTargetTime = 0;
        instance_bForceImmediate = 0;
        BSPathManager_QInstance_instance = 0;
        atexit_atonexit(&atexit_BSPathManager_QInstance_instance_address);
    }

    unsigned int e = instance_UpdateTimer_iTargetTime != 0 && (BSPrecisionTimer_GetTimer() - instance_UpdateTimer_iStartTime) > instance_UpdateTimer_iTargetTime;
    return *(unsigned char const*)&e ? BSContainer::kStop : BSContainer::kContinue;
}

struct Entry {
    BSPathingRequest* key;
    PathingTaskData* value;
    Entry* next;
};

struct Table {
    unsigned char pad0[4];
    unsigned int uiSize;
    unsigned char pad1[0x18];
    Entry* pTable;
};

// src: PC_PDB_2019 0x1424a8cf0
void BSTScatterTableBase_ForEachImpl_lambda_51e1baeb(Table const* self, PathingFunctor const& aFunctor)
{
    Entry* p = 0;
    Entry* end1 = 0;
    if (self->pTable) {
        end1 = self->pTable + self->uiSize;
        p = self->pTable;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->next != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    Entry* end2 = self->pTable ? self->pTable + self->uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (p != end2) {
        do {
            if (result != BSContainer::kContinue) break;
            result = aFunctor(p->key, p->value);
            do { p += 1; } while (p < end1 && p->next == 0);
        } while (p != end2);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_51e1baeb

// @f4 0x1424a8e10  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_86052b62 {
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


// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

// A request for a path.  src: modding community (Buffout 4 PDB, name)

// The work of one pathing task.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (flags at +0x68,
// +0x69 and +0x6d)
class PathingTaskData {
public:
    // PathingTaskData::ProcessPhysicsPathingTask  // src: modding community (Buffout 4 PDB)
    static void PathingTaskData_ProcessPhysicsPathingTask(void* task);

    uint8_t pad00[0x68];
    bool flag68;
    bool flag69;
    uint8_t pad6a[3];
    bool flag6d;
};

namespace BSJobs {
// A list of jobs for the job threads.  src: modding community (Buffout 4 PDB, name)
class JobList {
public:
    // BSJobs::JobList::AddJob  // src: modding community (Buffout 4 PDB)
    void BSJobs_JobList_AddJob(void (*job)(void*), void* data, const char* name);
};
}

// A hash table: pathing requests to their tasks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class TaskTable {
public:
    struct Entry {
        BSPathingRequest* key;
        BSTSmartPointer<PathingTaskData> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_86052b62d1e7bb4edac03888b0675c35_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_86052b62(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_86052b62d1e7bb4edac03888b0675c35_: adds a physics job for each task whose flags ask for one (its type has no name in C++).
struct AddPhysicsJobs {
    BSContainer::ForEachResult operator()(BSPathingRequest*& request, BSTSmartPointer<PathingTaskData>& task)
    {
        if (task->flag68 || task->flag69) {
            task->flag6d = count == 0;
            jobs->BSJobs_JobList_AddJob(PathingTaskData::PathingTaskData_ProcessPhysicsPathingTask, task, 0);
            ++count;
        }
        return BSContainer::kContinue;
    }

    uint32_t& count;
    BSJobs::JobList*& jobs;
};

// Calls the functor on each used entry until it says to stop.
template <>
void TaskTable::BSTScatterTableBase_ForEachImpl_lambda_86052b62<AddPhysicsJobs>(AddPhysicsJobs& functor)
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
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_86052b62

// @f4 0x1424a8ee0  bscore/BSTScatterTable.h:342

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_BSPathingRequest_PathingTaskData_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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

// @f4 0x1424a8f50  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSPathManager {
struct ScatterValue {
    void* object;
};

void BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager(ScatterValue& out, const ScatterValue* value);

struct ScatterEntry {
    uint64_t key;
    ScatterValue value;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    ScatterEntry* sentinel;

    bool GetImpl(ScatterEntry* entries, uint32_t hash, const uint64_t& key, ScatterValue& out);
};

// src: reasoned name (scatter-table lookup that copies the value out when the key is found)
bool ScatterTable::GetImpl(ScatterEntry* apTable, uint32_t auiHashValue, const uint64_t& aKey,
                                    ScatterValue& aValue)
{
    ScatterEntry* result = 0;
    if (apTable) {
        ScatterEntry* e = &apTable[auiHashValue & (capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == aKey) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager(aValue, &result->value);
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPathManager

// @f4 0x1424a8fc0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPathingRequest_PathingTaskData {
// Clears a hash map's buckets: runs the entry callback on every chained entry,
// releases its stored value, then frees the bucket block when asked to.
// src: reasoned name (hash map clear)

void BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(void* object);
void MemoryManager_Deallocate(void*, void*, bool);
void MemoryManager_UpdateInitState(void*, int*);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct MapEntry {
    void* key;                 // 0x00
    void* value;               // 0x08
    MapEntry* next;  // 0x10
};

struct HashMap {
    uint32_t unk00;                // 0x00
    uint32_t count;                // 0x04
    uint32_t unk08;                // 0x08
    uint32_t unk0c;                // 0x0c
    uint32_t unk10;                // 0x10
    uint32_t unk14;                // 0x14
    void* allocator;               // 0x18
    MapEntry* buckets;   // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, void** value);

int BSTScatterTableBase_KillTable_BSPathingRequest_PathingTaskData(HashMap* map, EntryCallback aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    aFunctor(entry, &entry->value);
                    entry->next = 0;
                    BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(entry->value);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            MapEntry* released = map->buckets;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, released, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
    return map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPathingRequest_PathingTaskData

// @f4 0x1424a90a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ClearDataMapFunctor {
// Clears a hash map's buckets: runs the entry callback on every chained entry,
// releases its stored value, then frees the bucket block when asked to.
// src: reasoned name (hash map clear)

void BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(void* object);
void ClearDataMapFunctor_operator_call(void* owner, void* key, void** value);
void MemoryManager_Deallocate(void*, void*, bool);
void MemoryManager_UpdateInitState(void*, int*);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct MapEntry {
    void* key;                 // 0x00
    void* value;               // 0x08
    MapEntry* next;  // 0x10
};

struct HashMap {
    uint32_t unk00;                // 0x00
    uint32_t count;                // 0x04
    uint32_t unk08;                // 0x08
    uint32_t unk0c;                // 0x0c
    uint32_t unk10;                // 0x10
    uint32_t unk14;                // 0x14
    void* allocator;               // 0x18
    MapEntry* buckets;   // 0x20
};

int BSTScatterTableBase_KillTable_ClearDataMapFunctor(HashMap* map, void* aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    ClearDataMapFunctor_operator_call(aFunctor, entry->key, &entry->value);
                    entry->next = 0;
                    BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(entry->value);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            MapEntry* released = map->buckets;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, released, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
    return map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ClearDataMapFunctor

// @f4 0x1424a9180  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSPathManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void PathingTaskData_dtor(RefObj* obj);
}

struct SmartPtr {
    RefObj* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                PathingTaskData_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmartPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PathingTaskData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x1424a9180
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const SmartPtr* aValue) {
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PathingTaskData(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSPathManager

// @f4 0x1424a9370  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSPathManager {
void BSTScatterTableBase_Rehash_PathingTaskData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSPathManager(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSPathManager(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSPathManager(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_PathingTaskData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSPathManager

// @f4 0x1424a9400  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSRayCastPath_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSRayCastPath_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1424a9420  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSRayCastPathRequest_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSRayCastPathRequest_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1424a9440  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_PathManagerMessage_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_PathManagerMessage_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1424a9460  bssystem/BSTMessageQueue.h:237
namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_ctor {
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor_NiAVObject_512(void* queue);
extern "C" char BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_vftable[];  // vtable of BSTCommonStaticMessageQueue<NiPointer<NiAVObject>, 0xBAA>

// The queue storage embedded in the object.  src: reasoned name
struct MessageQueue {
    char data[0x2c00];
};

// A static message queue that keeps a pointer to its own inline storage.
// src: reasoned name
struct StaticMessageQueue {
    void* vfptr;             // +0x00
    char pad08[0x78];        // +0x08
    MessageQueue queue;      // +0x80
    MessageQueue* pQueue;    // +0x2c80
};

// src: reasoned name
StaticMessageQueue* BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_ctor(StaticMessageQueue* self)
{
    self->vfptr = BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_vftable;

    MessageQueue* queue = &self->queue;
    if (queue != NULL) {
        BSTLocklessQueue_ObjQueueBase_ctor_NiAVObject_512(queue);
        self->pQueue = queue;
    } else {
        self->pQueue = NULL;
    }

    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_ctor

// @f4 0x1424a9530  bscore/BSTObjectArena.h:145
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_PathingTaskData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}

// @f4 0x1424a9670
void BSTLocklessQueue_ObjQueueBase_ctor_NiAVObject_512(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_256_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_NiAVObject_512(apThis);
	return apThis;
}

// @f4 0x1424a9690  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_NiAVObject_512 {
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x1424a9690
template <>
ObjQueueBase<
    PtrMultiProdCons<NiPointer<NiAVObject>, 512, 0>,
    NiPointer<NiAVObject>,
    256,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 256; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_NiAVObject_512

// @f4 0x1424a9860  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x1000];
    uint32_t count1000;
    char unknown1004[0x7c];
    uint32_t count1080;
    char unknown1084[0x7c];
    uint32_t count1100;
    char unknown1104[0x7c];
    uint32_t count1180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_ctor()
{
    memset(data, 0, sizeof(data));
    count1000 = 0;
    count1100 = 0;
    count1080 = 0;
    count1180 = 0;
    return this;
}

// @f4 0x1424a9900  bspathfinding/BSPathManager.cpp:340
namespace ns_PathManagerServer_ctor {
struct PathManagerServer;
struct Object2;

struct PathManagerServer
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* ppTail; // +0x58
    void* HaveWork; // +0x60
    void* WorkComplete; // +0x68
    int QueueProtect; // +0x70
    uint8_t bOpen;
    int8_t bShutdown; // +0x74
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char PathManagerServer_vftable[];
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int32_t);
void BSThread_ctor(void*);

void* PathManagerServer_ctor(PathManagerServer* apArg1)
{
    BSThread_ctor(apArg1);
    apArg1->m0 = PathManagerServer_vftable;
    Object2* __restrict sub = (Object2*)&apArg1->m50;
    sub->m0 = 0;
    apArg1->ppTail = sub;
    apArg1->HaveWork = (CreateEventA(0, 0, 0, 0));
    (&apArg1->WorkComplete)[0] = (CreateEventA(0, 0 + 1, 0, 0));
    apArg1->QueueProtect = 0;
    (&apArg1->bOpen)[0] = 0x0; apArg1->bShutdown = 0x0;
    return apArg1;
}
}   // namespace ns_PathManagerServer_ctor

// @f4 0x1424a9970  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSRayCastPath_BSTArrayHeapAllocator_dtor {
struct BSRayCastPath;  // BSRayCastPath
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSRayCastPath*, BSTArrayHeapAllocator>
struct BSRayCastPathPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSRayCastPath_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSRayCastPathPtrArray::BSTArray_BSRayCastPath_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSRayCastPath_BSTArrayHeapAllocator_dtor

// @f4 0x1424a99b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSRayCastPathRequest_BSTArrayHeapAllocator_dtor {
struct BSRayCastPathRequest;  // BSRayCastPathRequest
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSRayCastPathRequest*, BSTArrayHeapAllocator>
struct BSRayCastPathRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSRayCastPathRequest_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSRayCastPathRequestPtrArray::BSTArray_BSRayCastPathRequest_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSRayCastPathRequest_BSTArrayHeapAllocator_dtor

// @f4 0x1424a99f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_PathManagerMessage_BSTArrayHeapAllocator_dtor {
void BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_PathManagerMessage_BSTArrayHeapAllocator_dtor(int64_t *self)

{
  uint64_t *value1;
  uint64_t value2;

  value1 = (uint64_t *)*self;
  if (value1 != (uint64_t *)0x0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release((uint64_t)(*value1));
        value1 = value1 + 2;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSTArray_PathManagerMessage_BSTArrayHeapAllocator_dtor

// @f4 0x1424a9c40  bscore/BSTScatterTable.h:1024
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_PathingTaskData(uint64_t, uint64_t);
void BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_dtor_PathingTaskData(int64_t self)

{
  uint64_t value1;
  int64_t value2;
  int value3;

  value2 = *(int64_t *)(self + 0x20);
  if (value2 != 0) {
    value3 = *(int *)(self + 4);
    while (value3 != 0) {
      value3 = value3 + -1;
      if (*(int64_t *)(value2 + 0x10) != 0) {
        BSTScatterTableKernel_NoOpFunctor_PathingTaskData((uint64_t)(value2),(uint64_t)(value2 + 8));
        *(uint64_t *)(value2 + 0x10) = 0;
        BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release((uint64_t)(*(uint64_t *)(value2 + 8)));
      }
      value2 = value2 + 0x18;
    }
    value1 = *(uint64_t *)(self + 0x20);
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    *(uint64_t *)(self + 4) = 0;
    *(uint64_t *)(self + 0x20) = 0;
    *(uint32_t *)(self + 0xc) = 0;
    return;
  }
  *(uint64_t *)(self + 4) = 0;
  *(uint32_t *)(self + 0xc) = 0;
  return;
}

// @f4 0x1424a9d70  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_PathingTaskData_BSTSmartPointerIntrusiveRefCount_dtor {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void PathingTaskData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_PathingTaskData_BSTSmartPointerIntrusiveRefCount_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    PathingTaskData_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_PathingTaskData_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x1424a9dd0
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_NiAVObject_512 {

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


// Two hundred and fifty-six reference-counted pointers; BSTLocklessQueue_ObjQueueBase_dtor_NiAVObject_512 releases them last to first.
struct PointerArray256
{
	NiPointer<NiRefObject> m_items[256];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_NiAVObject_512();
};

void PointerArray256::BSTLocklessQueue_ObjQueueBase_dtor_NiAVObject_512()
{
	NiPointer<NiRefObject>* item = m_items + 256;
	for (int i = 255; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_NiAVObject_512

// @f4 0x1424a9e40  bspathfinding/BSPathManager.cpp:343
namespace ns_PathManagerServer_dtor {
extern "C" void* PathManagerServer_vftable;
extern "C" void* imp_CloseHandle;
extern "C" void BSThread_dtor(void* self);

struct PathManagerServer {
    void* vtable;
    uint64_t unk08[11];
    void* handle60;
    void* handle68;
};

extern "C" void PathManagerServer_dtor(PathManagerServer* self)
{
    self->vtable = &PathManagerServer_vftable;
    reinterpret_cast<void(__stdcall*)(void*)>(imp_CloseHandle)(self->handle68);
    reinterpret_cast<void(__stdcall*)(void*)>(imp_CloseHandle)(self->handle60);
    BSThread_dtor(self);
}
}   // namespace ns_PathManagerServer_dtor

// @f4 0x1424a9e80  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager {


// src: PDB 1.10.155 (BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>)
struct BSTSmartPointerPathingTaskData
{
    PathingTaskData* pPtr;
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void PathingTaskData_dtor(PathingTaskData* apTaskData);
void MemoryManager_UpdateInitState(void* apBuffer, unsigned int* apInitState);
void MemoryManager_Deallocate(void* apBuffer, void* apMemory, bool abUnk);

// BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>::operator=  // src: PDB 1.10.155
BSTSmartPointerPathingTaskData* BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager(BSTSmartPointerPathingTaskData* self, const BSTSmartPointerPathingTaskData* aRhs)
{
    if (aRhs->pPtr != self->pPtr)
    {
        PathingTaskData* pNew = aRhs->pPtr;
        PathingTaskData* pOld = self->pPtr;
        if (pNew != NULL)
            _InterlockedIncrement((long*)&pNew->uiRefCount);
        self->pPtr = pNew;
        if (pOld != NULL && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
        {
            PathingTaskData_dtor(pOld);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pOld, false);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager

// @f4 0x1424a9f00  bssystem/BSTSmartPointer.h:175
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void PathingTaskData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager_2(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            PathingTaskData_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}

// @f4 0x142b38d40  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSPathManager {
extern float DEG_1_BSPathManager;
extern float real_41700000;
extern float DEG_15_BSPathManager;

void init_DEG_15_BSPathManager()
{
	DEG_15_BSPathManager = real_41700000 * DEG_1_BSPathManager;
}
}   // namespace ns_init_DEG_15_BSPathManager

// @f4 0x142b38d60  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSPathManager;
extern float DEG_1_BSPathManager;

void init_DEG_1_BSPathManager()
{
    DEG_1_BSPathManager = DEG_TO_RAD_BSPathManager;
}

// @f4 0x142b38e40  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathManager {
extern float DEG_15_BSPathManager;
extern float fMaxAngleToConsiderForwardC_BSPathManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathManager()
{
    fMaxAngleToConsiderForwardC_BSPathManager = DEG_15_BSPathManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathManager

// @f4 0x142b38ed0  bspathfinding/MovementDefines.h:205
extern float DEG_1_BSPathManager;
extern float fSmallAngleS_BSPathManager;

void init_Movement_Constants_fSmallAngleS_BSPathManager()
{
    fSmallAngleS_BSPathManager = DEG_1_BSPathManager;
}

// @f4 0x142b38ef0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPathManager {
extern float DEG_1_BSPathManager;
extern float fSmallAngleSpeedS_BSPathManager;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathManager()
{
    fSmallAngleSpeedS_BSPathManager = DEG_1_BSPathManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPathManager
