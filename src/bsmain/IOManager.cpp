// Functions of bsmain/IOManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <cstring>
#include "BSTEventSource.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <xmmintrin.h>
#include <Windows.h>
#include "Setting.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTaskManagerTaskCycleComleteEvent.h"
#include "shared/Bucket.h"
#include "shared/RbNode.h"
#include "shared/RbTree.h"
#include "shared/TreeNode.h"
#include "shared/IOTask.h"
#include "shared/BSTAtomicValue.h"
#include "NiPointer.h"
#include "shared/CriticalSection.h"
#include "fields/IOManager.h"
#include "stddef.h"
#include "types/IOManagerScheduleAccess.h"
#include "types/IOSystemTask.h"
#include "enums/BS_TASK_STATE.h"

// @f4 0x141ca21b0  bsmain/IOManager.cpp:62
namespace ns_BSTaskThread_ctor {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);

extern const void* BSTaskThread_vftable[];

struct BSThread {
    const void* const* vtable;  // 0x00
    uint8_t unk08[0x78];

    BSThread() { BSThread_ctor(); }
    BSThread* BSThread_ctor();
};

// src: RTTI (BSTaskThread vtable, base BSThread)
struct BSTaskThread : BSThread {
    void* PauseResumeRequest_Value;                // 0x80
    void* event;                // 0x88
    bool stopRequested;         // 0x90

    BSTaskThread();
};

BSTaskThread::BSTaskThread()
{
    vtable = BSTaskThread_vftable;
    void** pending = &PauseResumeRequest_Value;
    *pending = 0;
    event = CreateEventA(0, 0, 0, 0);
    bool* stop = &stopRequested;
    *stop = false;
}
}   // namespace ns_BSTaskThread_ctor

// @f4 0x141ca2200  bsmain/IOManager.cpp:66
namespace ns_BSTaskThread_dtor {
void BSThread_dtor(void* object);

class BSTaskThread
{
public:
    virtual void unknown000();

    ~BSTaskThread()
    {
        CloseHandle(threadHandle);
        BSThread_dtor(this);
    }

    uint8_t unknown008[0x80];
    HANDLE threadHandle;
};

void BSTaskThread_dtor(BSTaskThread* object)
{
    object->~BSTaskThread();
}
}   // namespace ns_BSTaskThread_dtor

// @f4 0x141ca2240  bsmain/IOManager.cpp:70
namespace ns_BSTaskThread_SignalTask {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

struct BSTaskThread {
    char unk00[0x40];
    unsigned long m_ThreadID;  // 40
    char unk44[0x44];
    void* TaskEvent;             // 88
    void SignalTask();
};

// src: Windows imports (GetCurrentThreadId, SetEvent); wakes the thread unless called from it. Name unknown.
void BSTaskThread::SignalTask()
{
    if (GetCurrentThreadId() != m_ThreadID) {
        SetEvent(TaskEvent);
    }
}
}   // namespace ns_BSTaskThread_SignalTask

// @f4 0x141ca2280  bsmain/IOManager.cpp:94
namespace ns_BSTaskThread_Pause {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Back-off for a contended interlocked update: yield first, then sleep.
struct SpinWait
{
    uint32_t count;

    SpinWait() : count(0) {}

    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

template <class T>
struct BSTAtomicValue;

template <>
struct BSTAtomicValue<unsigned __int64>
{
    volatile long long value;

    long long CompareSwap(long long desired, long long expected)
    {
        return _InterlockedCompareExchange64(&value, desired, expected);
    }
};

class BSTaskThread
{
public:
    bool Pause();

    char pad00[0x80];                                    // 00 - BSThread
    BSTAtomicValue<unsigned __int64> PauseResumeRequest; // 80
};

// Low dword counts pause requests, high dword counts resumes; both wrap.
inline uint64_t Outstanding(uint32_t pauses, uint32_t resumes)
{
    return pauses > resumes ? (uint64_t)(pauses - resumes) : (uint64_t)pauses - resumes + 0x100000000ULL;
}

// src: PC_PDB_2019 0x141ca2280
bool BSTaskThread::Pause()
{
    SpinWait spin; // Q14: declared before the first read
    long long oldValue = PauseResumeRequest.value;
    uint32_t pauses = (uint32_t)oldValue + 1;
    uint32_t resumes = (uint32_t)((uint64_t)oldValue >> 32);
    long long current = PauseResumeRequest.CompareSwap((oldValue & 0xffffffff00000000ULL) | pauses, oldValue);
    while (current != oldValue) {
        oldValue = current;
        pauses = (uint32_t)oldValue + 1;
        resumes = (uint32_t)((uint64_t)oldValue >> 32);
        spin.Wait();
        current = PauseResumeRequest.CompareSwap((oldValue & 0xffffffff00000000ULL) | pauses, oldValue);
    }
    return Outstanding(pauses, resumes) > 1;
}
}   // namespace ns_BSTaskThread_Pause

// @f4 0x141ca2380  bsmain/IOManager.cpp:117
namespace ns_BSTaskThread_Resume {
// src: PC_PDB_2019 0x141ca2380
typedef struct {
    char m_pad00[0x40];
    unsigned int m_ownerThread;      // 0x40
    char m_pad44[0x3c];
    volatile long long m_request;    // 0x80  (PauseResumeRequest) - atomic counter
    HANDLE m_taskEvent;              // 0x88  (TaskEvent)
    char m_pad90[0x30];
    bool Resume();
} BSTaskThread;

typedef struct { unsigned int n; } RetryCount;

bool BSTaskThread::Resume() {
    unsigned __int64 oldValue = (unsigned __int64)m_request;
    RetryCount retries = { 0 };
    unsigned int high = (unsigned int)(oldValue >> 32);
    unsigned int low = (unsigned int)oldValue;
    unsigned int newHigh = high + 1;
    unsigned __int64 desired = ((unsigned __int64)newHigh << 32) | low;
    unsigned __int64 actual = (unsigned __int64)_InterlockedCompareExchange64(&m_request, desired, oldValue);
    if (actual != oldValue) {
        do {
            oldValue = actual;
            high = (unsigned int)(oldValue >> 32);
            low = (unsigned int)oldValue;
            newHigh = high + 1;
            if (retries.n < 10000) { ++retries.n; Sleep(0); } else { Sleep(1); }
            desired = ((unsigned __int64)newHigh << 32) | low;
            actual = (unsigned __int64)_InterlockedCompareExchange64(&m_request, desired, oldValue);
        } while (actual != oldValue);
    }
    bool result = (newHigh == low);
    if (result) {
        if (GetCurrentThreadId() != m_ownerThread)
            SetEvent(m_taskEvent);
    }
    return result;
}
}   // namespace ns_BSTaskThread_Resume

// @f4 0x141ca2460  bsmain/IOManager.cpp:89
namespace ns_BSTaskThread_WaitTask {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct BSTaskThread {
    char unk00[0x88];
    void* TaskEvent;  // 88
    unsigned long WaitTask(unsigned int milliseconds) const;
};

// src: Windows import (WaitForSingleObjectEx); waits on the thread handle, not alertable. Name unknown.
unsigned long BSTaskThread::WaitTask(unsigned int aTimeoutMS) const
{
    return WaitForSingleObjectEx(TaskEvent, aTimeoutMS, 0);
}
}   // namespace ns_BSTaskThread_WaitTask

// @f4 0x141ca2480  bsmain/IOManager.cpp:508
namespace ns_IOManager_ProcessQueue_ctor {
namespace BSTLocklessQueue {
template<class T,unsigned int Count,unsigned int Allocator>class PtrMultiProdCons {
public:
    T* QueueA[Count];
    __declspec(align(128)) volatile unsigned int uiQueueStart;
    __declspec(align(128)) volatile unsigned int uiQueueFetched;
    __declspec(align(128)) volatile unsigned int uiQueueEnd;
    __declspec(align(128)) volatile unsigned int uiQueueAlloced;
    PtrMultiProdCons() {
        memset(QueueA,0,sizeof(QueueA));
        uiQueueStart=0;uiQueueEnd=0;uiQueueFetched=0;uiQueueAlloced=0;
    }
};
}
class BSNonReentrantSpinLock {public:unsigned int uiLock;BSNonReentrantSpinLock():uiLock(0){}};
namespace IOManager {
class ProcessQueue {
public:
    BSTLocklessQueue::PtrMultiProdCons<IOTask,512,1> AddQueue;
    unsigned int IndexQueueA[7][2];
    void* pMemoryRoot;IOTask** TaskA;unsigned int* LinkA;BSNonReentrantSpinLock Lock;
    unsigned int uiTableSize,uiTableAlloc;volatile unsigned int uiCount;
    ProcessQueue();
};
// src: PC_PDB_2019 0x141ca2480
ProcessQueue::ProcessQueue():pMemoryRoot(0),TaskA(0),LinkA(0),uiTableSize(0),uiTableAlloc(0),uiCount(0) {
    for(unsigned int i=0;i<7;++i){IndexQueueA[i][0]=~0u;IndexQueueA[i][1]=~0u;}
}
}
}   // namespace ns_IOManager_ProcessQueue_ctor

// @f4 0x141ca25e0  bsmain/IOManager.cpp:516
namespace ns_IOManager_ProcessQueue_dtor {
extern "C" void IOManager_ProcessQueue_RemoveAll(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct ProcessQueue {
    uint8_t unk00[0x1238];
    void* ptr1238;
};

extern "C" void IOManager_ProcessQueue_dtor(ProcessQueue* self)
{
    IOManager_ProcessQueue_RemoveAll(self);
    void* p = self->ptr1238;
    if (p != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    }
}
}   // namespace ns_IOManager_ProcessQueue_dtor

// @f4 0x141ca2640  bsmain/IOManager.cpp:639
namespace ns_IOManager_ProcessQueue_Push {
extern "C" bool BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd(void* self, void* arg);
extern "C" void IOManager_ProcessQueue_ConsumeAdds(void* self);

struct IOTask {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct ProcessQueue {
    uint8_t unk00[0x125C];
    volatile long counter;
};

extern "C" void IOManager_ProcessQueue_Push(ProcessQueue* self, IOTask* apTask)
{
    _InterlockedIncrement(&apTask->refCount);
    _InterlockedIncrement(&self->counter);
    if (!BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd(self, apTask)) {
        do {
            IOManager_ProcessQueue_ConsumeAdds(self);
        } while (!BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd(self, apTask));
    }
}
}   // namespace ns_IOManager_ProcessQueue_Push

// @f4 0x141ca2690  bsmain/IOManager.cpp:652
namespace ns_IOManager_ProcessQueue_Pop {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155 0x141ca2690 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)


// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};


// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static IOTask* QParent(const IOTask* apNode);
    static IOTask* QLeftChild(const IOTask* apNode);
    static IOTask* QRightChild(const IOTask* apNode);

    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : protected TB
{
public:
    struct LeftRight;
    friend class IOManager;

    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
    static void Remove(IOTask* apNode);

private:
    template <class TDirection>
    static IOTask* Iterate(IOTask* apNode);
};

// src: PDB 1.10.155 (class, member, Lock and Unlock with their bodies equal to the game's copies)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange((long*)&uiLock, 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange((long*)&uiLock, 0);
    }

    unsigned int uiLock;
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        void Pop(NiPointer<IOTask>& aspTask);

private:
        void ConsumeAdds();

        unsigned int PopIndexQueue(unsigned int auiQueueIndex)
        {
            unsigned int uiIndex = IndexQueueA[auiQueueIndex][0];
            if (uiIndex != 0xffffffff)
            {
                unsigned int uiNext = LinkA[uiIndex];
                if (uiNext == 0xffffffff)
                {
                    IndexQueueA[auiQueueIndex][1] = uiNext;
                }
                IndexQueueA[auiQueueIndex][0] = uiNext;
            }
            return uiIndex;
        }

        void PushIndexQueue(unsigned int auiQueueIndex, unsigned int auiIndex)
        {
            unsigned int uiTail = IndexQueueA[auiQueueIndex][1];
            if (uiTail == 0xffffffff)
            {
                IndexQueueA[auiQueueIndex][0] = auiIndex;
            }
            else
            {
                LinkA[uiTail] = auiIndex;
            }
            IndexQueueA[auiQueueIndex][1] = auiIndex;
            LinkA[auiIndex] = 0xffffffff;
        }

public:

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC = 6;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        BSNonReentrantSpinLock Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

private:
    bool UnscheduleTask(IOTask* apTask);

public:

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PDB 1.10.155 0x141ca2690
void IOManager::ProcessQueue::Pop(NiPointer<IOTask>& aspTask)
{
    IOTask* pTask = 0;
    ConsumeAdds();
    for (unsigned int uiQueue = 0; uiQueue < 6 && !pTask; ++uiQueue)
    {
        BSAutoLock<BSNonReentrantSpinLock> autoLock(Lock);
        unsigned int uiIndex = PopIndexQueue(uiQueue);
        if (uiIndex != 0xffffffff)
        {
            PushIndexQueue(uiAvailQueueIndexC, uiIndex);
            pTask = TaskA[uiIndex];
            TaskA[uiIndex] = 0;
        }
    }
    if (pTask)
    {
        aspTask = pTask;
        pTask->DecRefCount();
        _InterlockedDecrement((long*)&uiCount);
    }
    else
    {
        aspTask = 0;
    }
}
}   // namespace ns_IOManager_ProcessQueue_Pop

// @f4 0x141ca2f60  bsmain/IOManager.cpp:778
namespace ns_IOManager_dtor {
class IOManager;
class MemoryManager;
void IOManager_dtor(uint8_t *self);
class IOManager {
public:
    class ProcessQueue;
    class ProcessQueue {
    public:
        void RemoveAll();
    };
public:
    void Shutdown();
};
class MemoryManager {
    friend void IOManager_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t IOManager_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern int uiIOManagerShutdown;

void BSTArrayBase_dtor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);

void BSTEventSource_BSTaskManagerTaskCycleComleteEvent_dtor(uint8_t *);
void BSTEventSource_BSTaskManagerWaitAction_dtor(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(uint8_t *);

void IOManager_dtor(uint8_t *self)
{
    uint64_t *v1;
    struct { uint8_t *v; } w_v2;

    *(uint8_t ***)self = (uint8_t **)(&IOManager_vftable);
    if (uiIOManagerShutdown == 0) {
        ((IOManager *)(self))->Shutdown();
    }
    v1 = *(uint64_t * *)&((fields::IOManager *)self)->pThread;
    if (v1 != (uint64_t *)0x0) {
        (*(void (**)(uint64_t *, uint64_t))*v1)(v1,1);
    }
    w_v2.v = *(uint8_t * *)&((fields::IOManager *)self)->pBucketCounts;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(w_v2.v), false);
    DeleteCriticalSection((uint8_t *)(self + 0x1398));
    if (*(int64_t *)&((fields::IOManager *)self)->ResourceDBA_pBuffer != 0) {
        BSTArrayHeapAllocator_Deallocate((uint8_t *)(self + 0x1380));
        ((fields::IOManager *)self)->ResourceDBA_iSize = 0;
    }
    BSTArrayBase_dtor((uint8_t *)(self + 0x1390));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0x1380));
    ((IOManager::ProcessQueue *)((uint8_t *)(self + 0x100)))->RemoveAll();
    w_v2.v = *(uint8_t * *)&((fields::IOManager *)self)->PostProcessQueue_pMemoryRoot;
    if (w_v2.v != (uint8_t *)0x0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(w_v2.v), false);
    }
    BSTEventSource_BSTaskManagerTaskCycleComleteEvent_dtor ((uint8_t *)(self + 0x60));
    BSTEventSource_BSTaskManagerWaitAction_dtor((uint8_t *)(self + 8));
    return;
}
}   // namespace ns_IOManager_dtor

// @f4 0x141ca31c0  bsmain/IOManager.cpp:978
namespace ns_IOManager_RemoveTask {
struct IOTask
{
    uint64_t pad00;
    uint64_t iKey;               // 0x08
};

struct IOManager
{
    bool IOManager_RemoveTask(IOTask* item);

    char pad00[0x13c8];
    long* pBucketCounts;               // 0x13c8
    char pad13d0[0x142c - 0x13d0];
    long uiBucketCountTotal;                 // 0x142c
    long uiQueuedCount;                // 0x1430
};

bool IOManager_UnscheduleTask(IOManager* pool, IOTask* item);

bool IOManager::IOManager_RemoveTask(IOTask* apTask)
{
    bool removed = IOManager_UnscheduleTask(this, apTask);
    if (removed)
    {
        uint64_t key = apTask->iKey;
        uint32_t high = (uint32_t)(key >> 0x38);
        uint32_t low = (uint8_t)(key >> 0x30);
        uint32_t index = high * 5 + low;
        _InterlockedDecrement(&pBucketCounts[index]);
        _InterlockedDecrement(&uiBucketCountTotal);
        _InterlockedDecrement(&uiQueuedCount);
    }
    return removed;
}
}   // namespace ns_IOManager_RemoveTask

// @f4 0x141ca3220  bsmain/IOManager.cpp:932
namespace ns_IOManager_AddTask {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

typedef volatile long InterlockedWord;
extern InterlockedWord IOTask_iStaticCounter;

enum IO_TASK_PRIORITY {
    kImmediatePriority = 0,
    kNoLoadingPriority = 6
};

enum BS_TASK_STATE {
    kTaskQueued = 1,
    kTaskScheduling = 2,
    kTaskCancelled = 6
};

class IOTask {
    friend class IOManager;

public:
    virtual ~IOTask();
    virtual bool GetName(char* name, unsigned int length);
    virtual void OnTaskFinished();
    virtual void Run() = 0;
    virtual void OnTaskCancelled();
    virtual bool HasPostProcess();
    virtual void PostProcess();
    virtual bool SetPriority(IO_TASK_PRIORITY priority);
    virtual void GenerateKey();

private:
    union {
        uint64_t iKey;
        struct {
            uint16_t sequence;
            uint8_t order[4];
            uint8_t category;
            uint8_t priority;
        } keyParts;
    };
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;

    const bool bPausable;

    BS_TASK_STATE ReadStateForUpdate() const volatile { return eState; }
};

class IOManagerThread {
public:
    unsigned char threadState[0x40];
    unsigned long iThreadID;
    unsigned char threadHandles[0x44];
    void* hWakeEvent;
};

class IOManager {
public:
    bool AddTask(IOTask* apTask);

private:
    bool ScheduleTask(IOTask* apTask);

    unsigned char managerState[0x13c0];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    unsigned char schedulingState[0x54];
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
};

// src: PC_PDB_2019 0x141ca3220
bool IOManager::AddTask(IOTask* apTask)
{
    if (eLoadingQueuedPriority != kNoLoadingPriority &&
        apTask->keyParts.priority <= eLoadingQueuedPriority) {
        apTask->keyParts.priority = kImmediatePriority;
    }
    apTask->GenerateKey();

    while (apTask->eState != kTaskCancelled) {
        const BS_TASK_STATE previousState = apTask->ReadStateForUpdate();
        if (previousState != kTaskCancelled &&
            _InterlockedCompareExchange(reinterpret_cast<InterlockedWord*>(&apTask->eState),
                                        kTaskScheduling, previousState) == previousState) {
            if (ScheduleTask(apTask)) {
                const uint64_t key = apTask->iKey;
                const unsigned int bucket = 5 * static_cast<unsigned int>(key >> 56) +
                                            static_cast<uint8_t>(key >> 48);
                _InterlockedIncrement(reinterpret_cast<InterlockedWord*>(&pBucketCounts[bucket]));
                _InterlockedIncrement(&uiBucketCountTotal);
                _InterlockedIncrement(&uiQueuedCount);
                apTask->eState = kTaskQueued;

                IOManagerThread* thread = pThread;
                if (GetCurrentThreadId() != thread->iThreadID) {
                    SetEvent(thread->hWakeEvent);
                }
                break;
            }
            apTask->eState = previousState;
        }

        const uint16_t sequence = static_cast<uint16_t>(_InterlockedIncrement(&IOTask_iStaticCounter));
        apTask->iKey = (apTask->iKey & ~uint64_t(0xffff)) + sequence;
    }
    return true;
}
}   // namespace ns_IOManager_AddTask

// @f4 0x141ca3340  bsmain/IOManager.cpp:995
namespace ns_IOManager_RequeueTask {
enum IO_TASK_PRIORITY
{
    kPriorityLow = 0,
    kPriorityNormal = 1,
    kPriorityHigh = 2,
};

class IOTask
{
public:
    void* vtbl;                       // 0x00
    unsigned __int64 iKey;            // 0x08
    char pad10[0x34 - 0x10];
    volatile long eState;             // 0x34
};

class IOManager
{
public:
    bool RequeueTask(IOTask* apTask, IO_TASK_PRIORITY aeNewPriority);
    bool RemoveTask(IOTask* apTask);
    bool AddTask(IOTask* apTask);
};

// src: PC_PDB_2019 0x141ca3340
bool IOManager::RequeueTask(IOTask* apTask, IO_TASK_PRIORITY aeNewPriority)
{
    long eState = apTask->eState;
    bool result = false;

    if (eState == 0)
    {
        apTask->iKey = (apTask->iKey & 0x00ffffffffffffffULL) + ((unsigned __int64)(unsigned __int8)aeNewPriority << 56);
        result = true;
    }
    else if (eState <= 1 && _InterlockedCompareExchange(&apTask->eState, 2, eState) == eState)
    {
        RemoveTask(apTask);
        apTask->iKey = (apTask->iKey & 0x00ffffffffffffffULL) + ((unsigned __int64)(unsigned __int8)aeNewPriority << 56);
        if (_InterlockedCompareExchange(&apTask->eState, 0, 2) == 2)
            AddTask(apTask);
        result = true;
    }
    return result;
}
}   // namespace ns_IOManager_RequeueTask

// @f4 0x141ca3710  bsmain/IOManager.cpp:1187
namespace ns_IOManager_WaitForTask {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

enum BSTaskManagerWaitAction
{
    BSTASKMANAGER_WAIT_ACTION_WAITING = 1
};

enum BS_TASK_STATE
{
    BS_TASK_STATE_NONE = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVED = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHING = 4,
    BS_TASK_STATE_COMPLETED = 5
};

template <class T>
class BSTEventSource
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50;
    void Notify(const T& arEvent);
};

class IOTask
{
public:
    virtual ~IOTask();
    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
};

class IOManager : public BSTEventSource<BSTaskManagerWaitAction>
{
public:
    virtual ~IOManager();
    void WaitForTask(IOTask* apTask);
};

// src: PC_PDB_2019 0x141ca3710
void IOManager::WaitForTask(IOTask* apTask)
{
    unsigned int uiSpins = 0;
    while (apTask->eState == BS_TASK_STATE_RUNNING || apTask->eState == BS_TASK_STATE_FINISHING) {
        BSTaskManagerWaitAction eAction = BSTASKMANAGER_WAIT_ACTION_WAITING;
        Notify(eAction);
        if (uiSpins < 10000) {
            ++uiSpins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
}
}   // namespace ns_IOManager_WaitForTask

// @f4 0x141ca3790  bsmain/IOManager.cpp:1660
namespace ns_IOManager_ForceSignal {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct IOManagerThread {
    uint64_t unk00;
    uint64_t CriticalSection_CriticalSection_DebugInfo;
    uint64_t unk10;
    uint64_t CriticalSection_CriticalSection_OwningThread;
    uint64_t CriticalSection_CriticalSection_LockSemaphore;
    uint64_t CriticalSection_CriticalSection_SpinCount;
    uint64_t m_ThreadHandle;
    uint64_t m_ParentHandle;
    uint32_t m_ThreadID;
    uint32_t m_ParentID;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t PauseResumeRequest;
    void* TaskEvent;
};

struct IOManager {
    uint8_t unk00[0x13c0];
    IOManagerThread* pThread;
};

extern "C" void IOManager_ForceSignal(IOManager* self)
{
    IOManagerThread* p = self->pThread;
    if (GetCurrentThreadId() != p->m_ThreadID) {
        SetEvent(p->TaskEvent);
    }
}
}   // namespace ns_IOManager_ForceSignal

// @f4 0x141ca39b0  bsmain/IOManager.cpp:1262
namespace ns_IOManager_AddPostProcessTask {
// A job: counted by reference (the count at +0x30).
struct IOTask
{
	void* vtable;           // 00
	void* iKey;
	IOTask* pLeft;
	IOTask* pRight;
	void* ppRoot;
	void* uiParentAndBlack;
	volatile long refCount; // 30
};

// A bounded queue of 512 job slots; its counters each sit on their own cache line.
struct ProcessQueue
{
	IOTask* slots[512];                                   // 0000
	__declspec(align(128)) volatile long unk1000;      // 1000
	__declspec(align(128)) volatile long tail;         // 1080
	__declspec(align(128)) volatile long head;         // 1100
	__declspec(align(128)) volatile long reserved;     // 1180
	__declspec(align(128)) void* unk1200;              // 1200
	void* unk1208;
	void* unk1210;
	void* unk1218;
	void* unk1220;
	void* unk1228;
	uint32_t unk1230;                                  // 1230
	uint32_t unk1234;
	void* unk1238;
	void* unk1240;
	uint32_t* unk1248;                                 // 1248
	volatile long lock;                                // 1250
	uint32_t unk1254;
	uint32_t unk1258;
	volatile long pending;                             // 125C

	bool BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd(IOTask* a_job);
	void IOManager_ProcessQueue_ConsumeAdds();
};

// The owner of the queue (at +0x100).
struct IOManager
{
	void* vtable;                                      // 00
	__declspec(align(128)) uint32_t unk80;             // 80
	ProcessQueue PostProcessQueue;                                    // 100

	void IOManager_AddPostProcessTask(IOTask* a_job);
};

// Queues a job: takes a reference on it, counts it as pending, then offers it to the queue until it is taken,
// letting the queue do work between attempts.
void IOManager::IOManager_AddPostProcessTask(IOTask* apTask)
{
	ProcessQueue& jobs = PostProcessQueue;
	_InterlockedIncrement(&apTask->refCount);
	_InterlockedIncrement(&jobs.pending);
	while (!jobs.BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd(apTask))
		jobs.IOManager_ProcessQueue_ConsumeAdds();
}
}   // namespace ns_IOManager_AddPostProcessTask

// @f4 0x141ca3a10  bsmain/IOManager.cpp:1302
namespace ns_IOManager_LoadQueuedPriority {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern bool BSTaskThread_sDoUpdateSleep;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
class MemoryManager {
public:
    static MemoryManager *GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
    }
};
extern void MemoryManager_CleanCompactingStore(MemoryManager *self, bool abAlwaysCompact);
extern void MemoryManager_CleanPools(MemoryManager *self);
class BSSystemUtility {
public:
    char state[0xbd];
    bool bQuitRequested;
};
extern BSSystemUtility &BSSystemUtility_QInstance();
struct IOManagerThread {
    char threadState[64];
    unsigned threadID;
    char eventState[0x44];
    void *workEvent;
};
enum IO_TASK_PRIORITY { IO_PRIORITY_HIGH, IO_PRIORITY_NONE = 6, IO_PRIORITY_DISABLED };
enum BSTaskManagerWaitAction { WAIT_BEGIN, WAIT_UPDATE };
extern void BSTEventSource_BSTaskManagerWaitAction_Notify(void *self, const BSTaskManagerWaitAction &arEvent);
class IOManager;
extern void IOManager_RequeuePrioritiesToNewPriority(IOManager *self, IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority);
extern bool IOManager_UpdateQueue(IOManager *self);
struct ProcessQueue {
    char queueState[0x125c];
    volatile unsigned count;
    char tail[0x20];
};
class IOManager {
    char managerBase[8];
    char waitEventSource[88];
    char taskCycleSource[160];
    ProcessQueue PostProcessQueue;
    char resourcesAndLock[64];
    IOManagerThread *pThread;
    volatile int *pBucketCounts;
    void *pSchedRoot, *pSchedLowest, *pSystemTasks;
    unsigned (*pGetExternalCountCallback)();
    void (*pUpdateQueueCallback)(), (*pUpdateSecondaryQueueCallback)();
    void (*pLoadQueuedPriorityCallback)(float);
    void (*pLoadQueuedPriorityStartedCallback)(), (*pPauseCallback)(), (*pResumeCallback)();
    unsigned iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    unsigned uiNumTaskBuckets;
    volatile unsigned uiBucketCountTotal, uiQueuedCount;
    unsigned GetBucketCount(IO_TASK_PRIORITY priority) const {
        unsigned count = 0;
        for (unsigned i = 0; i <= static_cast<unsigned>(priority) * 5 + 4; ++i)
            count += pBucketCounts[i];
        return count;
    }
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

// src: PC_PDB_2019 0x141ca3a10
void IOManager::LoadQueuedPriority(IO_TASK_PRIORITY aePriority) {
    if (eLoadingQueuedPriority == IO_PRIORITY_DISABLED) return;
    MemoryManager_CleanCompactingStore(MemoryManager::GetSingleton(), false);
    MemoryManager_CleanPools(MemoryManager::GetSingleton());
    BSTaskThread_sDoUpdateSleep = false;
    if (!uiQueuedCount && !PostProcessQueue.count && (!pGetExternalCountCallback || !pGetExternalCountCallback())) {
        eLoadingQueuedPriority = IO_PRIORITY_NONE;
        BSTaskThread_sDoUpdateSleep = true;
        return;
    }
    if (pLoadQueuedPriorityStartedCallback) pLoadQueuedPriorityStartedCallback();
    eLoadingQueuedPriority = aePriority;
    IOManager_RequeuePrioritiesToNewPriority(this, aePriority, IO_PRIORITY_HIGH);
    unsigned iloadCount;
    {
        unsigned buckets = GetBucketCount(aePriority);
        unsigned post = PostProcessQueue.count;
        iloadCount = buckets + (pGetExternalCountCallback ? pGetExternalCountCallback() : 0) + post;
    }
    unsigned icurrentCount = iloadCount;
    bool bqueueResult = false;
    size_t waitTime = 0;
    while ((icurrentCount || !bqueueResult) && !BSSystemUtility_QInstance().bQuitRequested) {
        BSTEventSource_BSTaskManagerWaitAction_Notify(waitEventSource, WAIT_UPDATE);
        if (pLoadQueuedPriorityCallback)
            pLoadQueuedPriorityCallback(static_cast<float>(iloadCount - icurrentCount) / static_cast<float>(iloadCount) * 100.0f);
        size_t delay = uiQueuedCount > PostProcessQueue.count ? 50 : 1;
        waitTime += delay;
        Sleep(static_cast<unsigned long>(delay));
        if (waitTime > 500) {
            IOManagerThread *thread = pThread;
            if (GetCurrentThreadId() != thread->threadID) SetEvent(thread->workEvent);
        }
        bqueueResult = IOManager_UpdateQueue(this);
        {
            unsigned buckets = GetBucketCount(aePriority);
            unsigned post = PostProcessQueue.count;
            icurrentCount = buckets + (pGetExternalCountCallback ? pGetExternalCountCallback() : 0) + post;
        }
    }
    eLoadingQueuedPriority = IO_PRIORITY_NONE;
    if (pLoadQueuedPriorityCallback) pLoadQueuedPriorityCallback(100.0f);
    MemoryManager_CleanCompactingStore(MemoryManager::GetSingleton(), false);
    MemoryManager_CleanPools(MemoryManager::GetSingleton());
    BSTaskThread_sDoUpdateSleep = true;
}
}   // namespace ns_IOManager_LoadQueuedPriority

// @f4 0x141ca40a0  bsmain/IOManager.cpp:1499
namespace ns_IOManager_Pause {
extern "C" void BSTEventSource_BSTaskManagerWaitAction_Notify(void* self, void* arg);
extern "C" bool BSTaskThread_Pause(void* self);
extern "C" uint8_t BSTaskThread_sDoPauseSleep;

class IOManagerThread;
struct IOManager {
    uint8_t unk00[0x8];
    uint8_t unk08[0x13b8];
    IOManagerThread* pThread;
    uint8_t unk13c8[0x48];
    void (*fn1410)();
    uint8_t unk1418[0x20];
    uint8_t bTasksPaused;
};

extern "C" void IOManager_Pause(IOManager* self)
{
    uint32_t local = 2;
    BSTEventSource_BSTaskManagerWaitAction_Notify(&self->unk08, &local);
    BSTaskThread_sDoPauseSleep = 0;
    if (!BSTaskThread_Pause(self->pThread)) {
        void (*fn)() = self->fn1410;
        if (fn != nullptr) {
            fn();
        }
        self->bTasksPaused = 1;
    }
}
}   // namespace ns_IOManager_Pause

// @f4 0x141ca4100  bsmain/IOManager.cpp:1521
namespace ns_IOManager_Resume {
extern "C" bool BSTaskThread_Resume(void* self);
extern "C" void BSTEventSource_BSTaskManagerWaitAction_Notify(void* self, void* arg);

class IOManagerThread;
struct IOManager {
    uint8_t unk00[0x8];
    uint8_t unk08[0x13b8];
    IOManagerThread* pThread;
    uint8_t unk13c8[0x50];
    void (*fn1418)();
    uint8_t unk1420[0x18];
    uint8_t bTasksPaused;
};

extern "C" void IOManager_Resume(IOManager* self)
{
    if (BSTaskThread_Resume(self->pThread)) {
        if (self->fn1418 != nullptr) {
            self->fn1418();
        }
        self->bTasksPaused = 0;
    }
    uint32_t local = 3;
    BSTEventSource_BSTaskManagerWaitAction_Notify(&self->unk08[0], &local);
}
}   // namespace ns_IOManager_Resume

// @f4 0x141ca4150  bsmain/IOManager.cpp:1677
namespace ns_IOManager_GetThreadID {
struct IOManager {
    char m_pad[0x1420];
    int iIOManagerThreadID;
    int GetThreadID();
};

int IOManager::GetThreadID() { return iIOManagerThreadID; }
}   // namespace ns_IOManager_GetThreadID

// @f4 0x141ca4160  bsmain/IOManager.cpp:1489
namespace ns_IOManager_GetCumulativeBucketCount {
// src: PC_PDB_2019 0x141ca4160 (BSMain/IOManager.cpp)
class IOManager
{
public:
    virtual ~IOManager();
    unsigned int GetCumulativeBucketCount(unsigned int aiBucket) const;

private:
    char padAfterVtable[0x13c8 - 0x8];
    volatile int* pBucketCounts;
};

// src: PC_PDB_2019 0x141ca4160
unsigned int IOManager::GetCumulativeBucketCount(unsigned int aiBucket) const
{
    unsigned int uiTotal = 0;
    for (unsigned int i = 0; i <= aiBucket; ++i)
    {
        uiTotal += pBucketCounts[i];
    }
    return uiTotal;
}
}   // namespace ns_IOManager_GetCumulativeBucketCount

// @f4 0x141ca4190  bsmain/IOManager.cpp:1588
namespace ns_IOManager_RegisterResourceDB {
struct IOManager;

struct IOManager
{
    uint8_t pad0[0x1380];
    unsigned char m1380; // +0x1380
    void RegisterResourceDB();
};

void BSTArray_Add_IOManager(void*);

void IOManager::RegisterResourceDB()
{
    BSTArray_Add_IOManager(&m1380);
}
}   // namespace ns_IOManager_RegisterResourceDB

// @f4 0x141ca41b0  bsmain/IOManager.cpp:1594
namespace ns_IOManager_UnregisterAllResourceDB {
struct IOManager {
    char unk0000[0x1380];
    void* ResourceDBA_pBuffer;        // 1380
    char unk1388[8];
    unsigned int ResourceDBA_iSize;  // 1390
    void UnregisterAllResourceDB();
};

// src: reasoned; clears the count when there is a buffer. Name unknown.
void IOManager::UnregisterAllResourceDB()
{
    if (ResourceDBA_pBuffer) {
        ResourceDBA_iSize = 0;
    }
}
}   // namespace ns_IOManager_UnregisterAllResourceDB

// @f4 0x141ca41d0  bsmain/IOManager.cpp:1666
namespace ns_IOManager_Notify {

struct EventCode
{
    uint32_t value;
};

struct IOManager
{
    void* vtable;
    BSSpinLock mLock;
    void Notify(EventCode event);
};

void BSTEventSource_BSTaskManagerWaitAction_Notify(BSSpinLock* source, const EventCode& event);

void IOManager::Notify(EventCode aeAction)
{
    BSTEventSource_BSTaskManagerWaitAction_Notify(&mLock, aeAction);
}
}   // namespace ns_IOManager_Notify

// @f4 0x141ca4230  bsmain/IOManager.cpp:1201
namespace ns_IOManager_GetBestTask {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4230 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 aExpect, T0 aNew);

    T0 Value;
};

template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int aExpect, unsigned int aNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)aNew, (long)aExpect);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Increment()
{
    return _InterlockedIncrement((long*)&Value);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int iResult = _InterlockedDecrement((long*)&iRefCount); // Q14: the decrement result, kept for the bytes (the PDB lists no such local)
        if (iResult == 0) delete this;
    }
    unsigned __int64 GetKey() const { return iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};


// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PC_PDB_2019 0x141ca4230
unsigned __int64 IOManager::GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey)
{
    unsigned __int64 uiResultKey = 0x7ffffffffffffffULL;
    BSSafeSleep sleeper;
    unsigned int uiCtrl = Ctrl.Get();
    unsigned int uiExpected;
    do
    {
        uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl != uiExpected)
        {
            sleeper.Sleep();
        }
    } while (uiCtrl != uiExpected);

    IOTask* pBest = 0;
    unsigned __int64 uiBestKey = uiResultKey;
    IOTask* pCurr = pSchedRoot;
    while (pCurr && uiBestKey != aMinKey)
    {
        unsigned __int64 uiCurrKey = pCurr->iKey;
        if (uiCurrKey >= aMinKey && uiCurrKey < uiBestKey)
        {
            pBest = pCurr;
            uiBestKey = uiCurrKey;
        }
        if (aMinKey < uiCurrKey)
            pCurr = pCurr->pLeft;
        else if (aMinKey > uiCurrKey)
            pCurr = pCurr->pRight;
    }

    arspTask = pBest;
    if (pBest)
        uiResultKey = pBest->iKey;
    _mm_mfence();
    Ctrl.Decrement();
    return uiResultKey;
}
}   // namespace ns_IOManager_GetBestTask

// @f4 0x141ca4340  bsmain/IOManager.cpp:1235
namespace ns_IOManager_GetFirstGreaterEqual {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4340 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 aExpect, T0 aNew);

    T0 Value;
};

template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int aExpect, unsigned int aNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)aNew, (long)aExpect);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Increment()
{
    return _InterlockedIncrement((long*)&Value);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int iResult = _InterlockedDecrement((long*)&iRefCount); // Q14: the decrement result, kept for the bytes (the PDB lists no such local)
        if (iResult == 0) delete this;
    }
    unsigned __int64 GetKey() const { return iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};


// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PC_PDB_2019 0x141ca4340
void IOManager::GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey)
{
    BSSafeSleep sleeper;
    unsigned int uiCtrl = Ctrl.Get();
    unsigned int uiExpected;
    do
    {
        uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl != uiExpected)
        {
            sleeper.Sleep();
        }
    } while (uiCtrl != uiExpected);

    IOTask* pBest = 0;
    unsigned __int64 uiBestKey = 0x7ffffffffffffffULL;
    IOTask* pCurr = pSchedRoot;
    while (pCurr && uiBestKey != aiKey)
    {
        unsigned __int64 uiCurrKey = pCurr->iKey;
        if (uiCurrKey >= aiKey && uiCurrKey < uiBestKey)
        {
            pBest = pCurr;
            uiBestKey = uiCurrKey;
        }
        if (aiKey < uiCurrKey)
            pCurr = pCurr->pLeft;
        else if (aiKey > uiCurrKey)
            pCurr = pCurr->pRight;
    }

    arspTask = pBest;
    _mm_mfence();
    Ctrl.Decrement();
}
}   // namespace ns_IOManager_GetFirstGreaterEqual

// @f4 0x141ca4470  bsmain/IOManager.cpp:738
namespace ns_IOManager_OnRequestQueuedCB {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" void* pIOManager_2;

struct IOManager_OnRequestQueuedCB_Struct {
    uint8_t unk00[0x40];
    uint32_t threadId;
    uint8_t unk44[0x44];
    void* event;
};

extern "C" void IOManager_OnRequestQueuedCB()
{
    IOManager_OnRequestQueuedCB_Struct* obj = *reinterpret_cast<IOManager_OnRequestQueuedCB_Struct**>(
        reinterpret_cast<uint8_t*>(pIOManager_2) + 0x13C0);
    if (GetCurrentThreadId() != obj->threadId) {
        SetEvent(obj->event);
    }
}
}   // namespace ns_IOManager_OnRequestQueuedCB

// @f4 0x141ca44b0  bsmain/IOManager.cpp:1736
namespace ns_IOManager_InstallSystemTask {

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* section);

struct LockScope
{
    CriticalSection* section;

    void Enter(CriticalSection* lock)
    {
        section = lock;
        EnterCriticalSection(section);
    }

    void Leave()
    {
        if (section)
            LeaveCriticalSection(section);
    }
};

struct IOSystemTask
{
    const void* dispatch;
    volatile long references;
    IOSystemTask* pLeft;
    IOSystemTask* pRight;
};

struct IOManager
{
    std::aligned_storage<0x1398, 8>::type registryState;
    CriticalSection lock;
    std::aligned_storage<0x20, 8>::type queueState;
    IOSystemTask* pSystemTasks;
    void InstallSystemTask(IOSystemTask* entry);
};

void IOManager::InstallSystemTask(IOSystemTask* apTask)
{
    LockScope scope;
    scope.Enter(&lock);
    _InterlockedIncrement(&apTask->references);
    if (pSystemTasks)
    {
        apTask->pRight = pSystemTasks;
        apTask->pLeft = pSystemTasks->pRight;
        pSystemTasks->pLeft->pRight = apTask;
        pSystemTasks->pLeft = apTask;
    }
    else
    {
        pSystemTasks = apTask;
        apTask->pLeft = apTask;
        apTask->pRight = apTask;
    }
    scope.Leave();
}
}   // namespace ns_IOManager_InstallSystemTask

// @f4 0x141ca45c0  bsmain/IOManager.cpp:1800
// Does nothing (an empty override or callback).
void IOManager_SetThreadAffinityEnabled()
{
}

// @f4 0x141ca45d0  bsmain/IOManager.cpp:1649
namespace ns_IOManager_OnTaskLoopExit {
void BSResource_IEntryDB_FlushPostFlushNotify(void* target, uint32_t index);

struct Entry_IOManager_OnTaskLoopExit {
    void* target;
    uint64_t unk08;
    uint64_t unk10;
};

struct EntryIterator_IOManager_OnTaskLoopExit {
    EntryIterator_IOManager_OnTaskLoopExit(Entry_IOManager_OnTaskLoopExit* entry) : entry(entry) {}
    bool operator!=(const EntryIterator_IOManager_OnTaskLoopExit& other) const { return entry != other.entry; }
    void operator++() { ++entry; }
    Entry_IOManager_OnTaskLoopExit* operator->() const { return entry; }

    Entry_IOManager_OnTaskLoopExit* entry;
};

struct EntryArray_IOManager_OnTaskLoopExit : BSTArrayHeapAllocator, BSTArrayBase {
    EntryIterator_IOManager_OnTaskLoopExit begin() { return size == 0 ? 0 : (Entry_IOManager_OnTaskLoopExit*)data; }
    EntryIterator_IOManager_OnTaskLoopExit end() { return size == 0 ? 0 : (Entry_IOManager_OnTaskLoopExit*)data + size; }
};

struct IOManager {
    uint8_t unk0000[0x1380];
    EntryArray_IOManager_OnTaskLoopExit ResourceDBA;  // +0x1380
    void OnTaskLoopExit();
};

void IOManager::OnTaskLoopExit()
{
    EntryIterator_IOManager_OnTaskLoopExit it = ResourceDBA.begin();
    EntryIterator_IOManager_OnTaskLoopExit last = ResourceDBA.end();
    for (; it != last; ++it) {
        void* target = it->target;
        for (uint32_t i = 0; i < 8; ++i) {
            BSResource_IEntryDB_FlushPostFlushNotify(target, i);
        }
    }
}
}   // namespace ns_IOManager_OnTaskLoopExit

// @f4 0x141ca4660  bsmain/IOManager.cpp:1610
namespace ns_IOManager_OnProcessResources {
namespace BSResource
{
    // src: PC_PDB_2019 0x141b6d580
    class IEntryDB
    {
    public:
        bool LoadIfSameOrBetter(unsigned int priority, bool loaded);
        void FlushPostFlushNotify(unsigned int priority); // src: PC_PDB_2019 0x141b6d380
    };
}

// src: PC_PDB_2019 0x141ca4660
enum BSTaskManagerWaitAction : int;


// src: PC_PDB_2019 0x141ca4660
struct IOManagerVptr { virtual ~IOManagerVptr(); };
class IOManager : public IOManagerVptr, public BSTEventSource<BSTaskManagerWaitAction>,
                  public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    virtual ~IOManager();

private:
    // src: reasoned from resource loading and notification use
    struct DBEntry
    {
        BSResource::IEntryDB* database;
        unsigned int flushInterval;
        unsigned int minimumBucket;
        unsigned int loadsUntilFlush;
        bool loaded;
    };

    // src: PC_PDB_2019 0x141ca4660 (queue storage bounded by the resource array)
    typedef std::aligned_storage<4736, 8>::type ProcessQueue;
    struct ResourceArray : BSTArrayHeapAllocator, BSTArrayBase
    {
        DBEntry* begin()
        {
            return size == 0 ? nullptr : static_cast<DBEntry*>(data);
        }

        DBEntry* end()
        {
            return size == 0 ? nullptr : static_cast<DBEntry*>(data) + size;
        }
    };

    __declspec(align(128)) ProcessQueue PostProcessQueue;
    ResourceArray ResourceDBA;

    bool OnProcessResources(unsigned __int64 aiKey);
};

// src: PC_PDB_2019 0x141ca4660
bool IOManager::OnProcessResources(unsigned __int64 aiKey)
{
    // Keep the queue's 128-byte alignment from padding the vptr itself.
    static_assert(offsetof(IOManager, ResourceDBA) == 0x1380, "resource database offset");
    const uint8_t keyPriority = static_cast<uint8_t>(aiKey >> 56);
    const unsigned int priority = keyPriority < 7 ? keyPriority : 7;

    const unsigned int bucket = static_cast<uint8_t>(aiKey >> 48);
    bool loaded = false;
    DBEntry* entry = ResourceDBA.begin();
    DBEntry* const end = ResourceDBA.end();
    for (; entry != end; ++entry)
    {
        if (loaded)
            break;

        if (bucket >= entry->minimumBucket)
        {
            // Q14: Keep the assignment in the condition to preserve both counter reset paths.
            if ((loaded = entry->loaded = entry->database->LoadIfSameOrBetter(priority, entry->loaded)))
            {
                if (--entry->loadsUntilFlush == 0)
                {
                    unsigned int level = 0;
                    do
                    {
                        entry->database->FlushPostFlushNotify(level);
                    } while (++level < 8);
                    entry->loadsUntilFlush = entry->flushInterval;
                }
            }
            else
            {
                entry->loadsUntilFlush = entry->flushInterval;
            }
        }
    }
    return loaded;
}
}   // namespace ns_IOManager_OnProcessResources

// @f4 0x141ca4760  bsmain/IOManager.cpp:814
namespace ns_IOManager_ScheduleTask {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4760 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int auiExpect, unsigned int auiNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)auiNew, (long)auiExpect);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Increment()
{
    return _InterlockedIncrement((long*)&Value);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};


// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};


// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TSortKey, class TAccess>
class BSTIntrusiveRBTree : protected TAccess
{
public:
    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
};

class IOManagerThread;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PC_PDB_2019 0x141ca4760
bool IOManager::ScheduleTask(IOTask* apTask)
{
    unsigned int uiCtrl = Ctrl.Get();
    IOTask* pcurr = apTask;
    BSSafeSleep sleeper;
    for (;;)
    {
        unsigned int uiExpected = uiCtrl & 0x7fffffff;
        unsigned int uiActual = Ctrl.CAS(uiExpected, uiExpected + 1);
        uiCtrl = uiActual;
        if (uiActual == uiExpected)
        {
            if (apTask->ppRoot)
            {
                Ctrl.Decrement();
                return false;
            }
            if (Ctrl.CAS(1, 0x80000000) == 1)
            {
                break;
            }
            uiCtrl = _InterlockedExchangeAdd((long*)&Ctrl.Value, -1);
            --uiCtrl;
        }
        sleeper.Sleep();
    }

    BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Insert(pSchedRoot, apTask, pcurr);
    bool bInserted = (apTask == pcurr);
    if (bInserted)
    {
        apTask->IncRefCount();
        if (!pSchedLowest || apTask->iKey < pSchedLowest->iKey)
        {
            pSchedLowest = apTask;
        }
        _mm_mfence();
    }
    unsigned int uiRelease = Ctrl.Get();
    unsigned int uiExpectedRelease;
    do
    {
        uiExpectedRelease = uiRelease;
        uiRelease = Ctrl.CAS(uiExpectedRelease, uiExpectedRelease - 0x80000000);
    }
    while (uiRelease != uiExpectedRelease);
    return bInserted;
}
}   // namespace ns_IOManager_ScheduleTask

// @f4 0x141ca4880  bsmain/IOManager.cpp:877
namespace ns_IOManager_UnscheduleTask {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4880 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

// src: PDB 1.10.155 (kept copy 0x1403d8950)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int auiExpect, unsigned int auiNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)auiNew, (long)auiExpect);
}

// src: PDB 1.10.155 (kept copy 0x140369d90)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};


// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};


// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : protected TB
{
public:
    struct LeftRight;
    friend class IOManager;

    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
    static void Remove(IOTask* apNode);

private:
    template <class TDirection>
    static IOTask* Iterate(IOTask* apNode);
};

class IOManagerThread;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

private:
    bool UnscheduleTask(IOTask* apTask);

public:

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PC_PDB_2019 0x141ca4880
bool IOManager::UnscheduleTask(IOTask* apTask)
{
    BSSafeSleep sleeper;
    unsigned int uiCtrl = Ctrl.Get();
    while (true)
    {
        unsigned int uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl == uiExpected)
        {
            if (!apTask->ppRoot)
            {
                Ctrl.Decrement();
                return false;
            }
            if (Ctrl.CAS(1, 0x80000000) == 1)
            {
                break;
            }
            uiCtrl = Ctrl.Decrement();
        }
        sleeper.Sleep();
    }

    if (apTask == pSchedLowest)
    {
        pSchedLowest = BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Iterate<BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::LeftRight>(apTask);
    }
    BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Remove(apTask);
    apTask->ppRoot = 0;
    apTask->pLeft = 0;
    apTask->pRight = 0;
    apTask->DecRefCount();
    _mm_mfence();
    unsigned int uiRelease = Ctrl.Get();
    unsigned int uiActual = uiRelease;   // Q14: the value the last compare-and-swap returned, kept for the bytes (the PDB lists no such local)
    do
    {
        uiRelease = uiActual;
        uiActual = Ctrl.CAS(uiRelease, uiRelease - 0x80000000);
    } while (uiActual != uiRelease);
    return true;
}
}   // namespace ns_IOManager_UnscheduleTask

// @f4 0x141ca49c0  bsmain/IOManager.cpp:1036
namespace ns_IOManager_FinishTask {
class IOTask {
public:
    virtual void Unk00();
    virtual void GetDescription();
    virtual void Unk10();
    virtual void Run();
    uint64_t iKey;
    uint8_t unk10[0x24];
    uint32_t eState;
};

class IOManager {
public:
    void IOManager_FinishTask(IOTask* job);
    uint8_t unk00[0x13c8];
    int32_t* pBucketCounts;
    uint8_t unk13d0[0x5c];
    int32_t uiBucketCountTotal;
    int32_t uiQueuedCount;
};

bool IOManager_UnscheduleTask(IOManager* manager, IOTask* job);

void IOManager::IOManager_FinishTask(IOTask* apTask)
{
    apTask->eState = BS_TASK_STATE_FINISHED;
    apTask->Run();
    apTask->eState = BS_TASK_STATE_COMPLETED;
    if (IOManager_UnscheduleTask(this, apTask)) {
        uint64_t key = apTask->iKey;
        uint32_t index = (uint32_t)(key >> 0x38) * 5 + (uint8_t)(key >> 0x30);
        _InterlockedDecrement((long*)&pBucketCounts[index]);
        _InterlockedDecrement((long*)&uiBucketCountTotal);
        _InterlockedDecrement((long*)&uiQueuedCount);
    }
}
}   // namespace ns_IOManager_FinishTask

// @f4 0x141ca4bd0  bsmain/IOManager.cpp:429
namespace ns_IOTask_ctor {
enum IO_TASK_PRIORITY : unsigned char;
enum BS_TASK_STATE : int;

extern volatile long IOTask_iTotalIOTaskCount;

// src: PC_PDB_2019 0x141ca4bd0
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    virtual ~IOTask();

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    bool bPausable;
};

IOTask::IOTask(IO_TASK_PRIORITY aePriority, bool abPausable)

{
    iKey = 0;
    pLeft = nullptr;
    pRight = nullptr;
    ppRoot = nullptr;
    uiParentAndBlack = 0;
    eState = static_cast<BS_TASK_STATE>(0);
    iRefCount = 0;
    bPausable = abPausable;
    _InterlockedIncrement(&IOTask_iTotalIOTaskCount);
    iKey = (iKey & 0x00ffffffffffffffULL) + (static_cast<unsigned __int64>(aePriority) << 56);
}
}   // namespace ns_IOTask_ctor

// @f4 0x141ca4c30  bsmain/IOManager.cpp:435
namespace ns_IOTask_dtor {
struct IOTask {
    void* m_vt;
};
extern "C" char IOTask_vftable;
extern "C" long IOTask_iTotalIOTaskCount;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void IOTask_dtor(IOTask* self) { self->m_vt = &IOTask_vftable; _InterlockedDecrement(&IOTask_iTotalIOTaskCount); }
}   // namespace ns_IOTask_dtor

// @f4 0x141ca4c50  bsmain/IOManager.cpp:488
namespace ns_IOTask_GetDescription {
class IOTask;
// IOTask_GetDescription: AttachDistant3DTask virtual slot 1. Copies the default
// name "Unnamed" into the caller's buffer and reports failure.
// The receiver (rcx) is unused by the original routine.
bool IOTask_GetDescription(const IOTask* receiver, char* apDescription, unsigned int aiSize)
{
    (void)receiver;
    strncpy_s(apDescription, (size_t)aiSize + 1, "Unnamed", (size_t)aiSize);
    return false;
}
}   // namespace ns_IOTask_GetDescription

// @f4 0x141ca4c80  bsmain/IOManager.cpp:442
class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask;

void IOTask_Run(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask*)
{
}

// @f4 0x141ca4c90  bsmain/IOManager.cpp:472
class AttachDistant3DTask;

void IOTask_Cancel(AttachDistant3DTask*)
{
}

// @f4 0x141ca4ca0  bsmain/IOManager.cpp:455
class AddCellGrassTask;

bool IOTask_Process(const AddCellGrassTask*)
{
    return false;
}

// @f4 0x141ca4cb0  bsmain/IOManager.cpp:459
class AudioLoadForPlaybackTask;

void IOTask_PostProcess(AudioLoadForPlaybackTask*)
{
}

// @f4 0x141ca4cc0  bsmain/IOManager.cpp:467
namespace ns_IOTask_Requeue {
class IOTask;
extern void* pIOManager_2;
void IOManager_RequeueTask(void*, void*, int);

void IOTask_Requeue(IOTask* apArg1, int aeNewPriority)
{
    IOManager_RequeueTask(pIOManager_2, apArg1, aeNewPriority);
}
}   // namespace ns_IOTask_Requeue

// @f4 0x141ca4ce0  bsmain/IOManager.cpp:462
namespace ns_IOTask_GenerateKey {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

class IOTask {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x141ca4ce0
void IOTask::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(4) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace ns_IOTask_GenerateKey

// @f4 0x141ca4d30  bsmain/IOManager.cpp:448
class Task {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
};

// src: reasoned; runs vtable slot 2 and returns true. Name unknown.
bool IOTask_TryCompleteTask(Task* task)
{
    task->Slot02();
    return true;
}

// @f4 0x141ca4d50  bsmain/IOManager.cpp:1790
namespace ns_IOSystemTask_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct B { unsigned int m8; B() : m8(0) {} };
// src: RTTI
struct IOSystemTask : B { virtual ~IOSystemTask(); char p10[4]; unsigned __int64 m10; unsigned __int64 m18; IOSystemTask(); };
// src: RTTI
IOSystemTask::IOSystemTask() : m10(0), m18(0) {}
}   // namespace ns_IOSystemTask_ctor

// @f4 0x141ca4d80  bsmain/IOManager.cpp:1794
namespace ns_IOSystemTask_dtor {
// The destructor of IOSystemTask: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IOSystemTask {
public:
    virtual ~IOSystemTask();
};

IOSystemTask::~IOSystemTask()
{
}
}   // namespace ns_IOSystemTask_dtor

// @f4 0x141ca4da0  bsmain/IOManager.cpp:191
void* IOManager_lambda_05ba3c6c_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x141ca4db0  bsmain/IOManager.cpp:191
struct Ctx;

struct Inner
{
	char pad[0xc0];
	Ctx* ctx;
};

struct Outer
{
	Inner* inner;
};

void IOManager_OnProcessSystemTasks(Ctx* ctx);
void* IOManager_GetBestTask(Ctx* ctx, int64_t* key, void* arg);
bool IOManager_OnProcessResources(Ctx* ctx, void* result);

void* IOManager_lambda_05ba3c6c_operator_call(Outer* self, int64_t* key, void* arg)
{
	void* result;
	do {
		IOManager_OnProcessSystemTasks(self->inner->ctx);
		result = IOManager_GetBestTask(self->inner->ctx, key, arg);
		if (*key != 0)
			break;
	} while (IOManager_OnProcessResources(self->inner->ctx, result));
	return result;
}

// @f4 0x141ca4e50  bsmain/IOManager.cpp:936
struct JobWorker {
    uint8_t unk00[0x40];
    DWORD threadId;
    uint8_t unk44[0x44];
    HANDLE wakeEvent;
};

struct JobManager {
    uint8_t unk0000[0x13c0];
    JobWorker* worker;
    volatile long* queueCounts;
    uint8_t unk13d0[0x5c];
    volatile long pending;
    volatile long total;
};

struct Job {
    uint64_t unk00;
    uint64_t key;
    uint8_t unk10[0x24];
    volatile long state;
};

bool IOManager_ScheduleTask(JobManager* manager);

struct JobQueue {
    bool IOManager_lambda_ebe25101_operator_call(Job* job);

    JobManager* manager;
};

// Moves the job from its current state to queued.
bool JobQueue::IOManager_lambda_ebe25101_operator_call(Job* job) {
    long state = job->state;
    if (state != 6 && _InterlockedCompareExchange(&job->state, 2, state) == state) {
        if (IOManager_ScheduleTask(manager)) {
    uint64_t key = job->key;
    _InterlockedIncrement(&manager->queueCounts[static_cast<uint8_t>(key >> 48) + static_cast<uint32_t>(key >> 56) * 5]);
    _InterlockedIncrement(&manager->pending);
    _InterlockedIncrement(&manager->total);
    job->state = 1;
    JobWorker* worker = manager->worker;
    if (GetCurrentThreadId() != worker->threadId) {
        SetEvent(worker->wakeEvent);
    }
    return true;
        }
        job->state = state;
    }
    return false;
}

// @f4 0x141ca4f30  bsmain/IOManager.cpp:1541
namespace ns_IOManager_lambda_15ebfcc2_operator_call {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155 0x141ca4f30 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

// src: PDB 1.10.155 (kept copy 0x1403d8950)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int auiExpect, unsigned int auiNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)auiNew, (long)auiExpect);
}

// src: PDB 1.10.155 (kept copy 0x140369d90)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != arPtr.m_pObject)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

class lambda_15ebfcc2adbc6197d977024eab38e4a6;

// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static IOTask* QParent(const IOTask* apNode);
    static IOTask* QLeftChild(const IOTask* apNode);
    static IOTask* QRightChild(const IOTask* apNode);

    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : protected TB
{
public:
    struct LeftRight;
    friend class IOManager;
    friend class lambda_15ebfcc2adbc6197d977024eab38e4a6;

    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
    static void Remove(IOTask* apNode);

private:
    template <class TDirection>
    __forceinline static IOTask* Iterate(IOTask* apNode)
    {
        IOTask* pResult = 0;
        IOTask* pCurr = apNode;
        if (apNode)
        {
            IOTask* pRight = apNode->pRight;
            if (pRight)
            {
                pResult = pRight;
                while (pResult->pLeft)
                {
                    pResult = pResult->pLeft;
                }
            }
            else
            {
                IOTask* pParent = reinterpret_cast<IOTask*>(apNode->uiParentAndBlack & ~1ULL);
                while (pParent && !pResult)
                {
                    if (pParent->pLeft == pCurr)
                    {
                        pResult = pParent;
                    }
                    else
                    {
                        pCurr = pParent;
                        pParent = reinterpret_cast<IOTask*>(pCurr->uiParentAndBlack & ~1ULL);
                    }
                }
            }
        }
        return pResult;
    }
};

class IOManagerThread;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

private:
    bool UnscheduleTask(IOTask* apTask);

public:

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is IOManager::CancelAllTasks.
// src: PDB 1.10.155 (the closure type: its capture member and its call operator)
class lambda_15ebfcc2adbc6197d977024eab38e4a6
{
public:
    IOManager* __this;

    void operator()(NiPointer<IOTask>& arspPtr) const;
};

// src: PDB 1.10.155 0x141ca4f30
void lambda_15ebfcc2adbc6197d977024eab38e4a6::operator()(NiPointer<IOTask>& arspPtr) const
{
    BSSafeSleep sleeper;
    unsigned int uiCtrl = __this->Ctrl.Get();
    unsigned int uiExpected;
    do
    {
        uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = __this->Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl != uiExpected)
        {
            sleeper.Sleep();
        }
    } while (uiCtrl != uiExpected);

    if (__this->pSchedLowest == arspPtr.m_pObject)
    {
        arspPtr = BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Iterate<BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::LeftRight>(arspPtr.m_pObject);
    }
    else
    {
        arspPtr = __this->pSchedLowest;
    }
    _mm_mfence();
    __this->Ctrl.Decrement();
}
}   // namespace ns_IOManager_lambda_15ebfcc2_operator_call

// @f4 0x141ca5080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_IOManager_lambda_c980855c_operator_call {
struct BSResource_Entry;

struct BSResource_RHandleType {
    unsigned int pEntry;
};

extern void *BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void *pStreamer, BSResource_Entry *pEntry, unsigned int pEntryInt);

// Lambda operator for IOManager texture rescheduling // src: PDB 1.10.155
bool IOManager_lambda_c980855c_operator_call(BSResource_RHandleType *aHandle, BSResource_Entry **ppEntry)
{
    BSResource_Entry *pEntry = *ppEntry;
    if (pEntry != nullptr) {
        void *pStreamer = (void *)((char *)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200);
        unsigned int entryId = aHandle->pEntry;
        BSResource_Streamer_RescheduleEntry_NiTexture(pStreamer, pEntry, entryId);
    }
    return false;
}
}   // namespace ns_IOManager_lambda_c980855c_operator_call

// @f4 0x141ca5110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_IOManager_lambda_f470e759_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool IOManager_lambda_f470e759_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_IOManager_lambda_f470e759_operator_call

// @f4 0x141ca5130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_IOManager_lambda_f470e759_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool IOManager_lambda_f470e759_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_IOManager_lambda_f470e759_helper_func_cdecl

// @f4 0x141ca5160  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_IOManager {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	char pad15[0x3];
};

unsigned int BSTArray_Add_IOManager(Object* apThis, unsigned __int64 aP0, unsigned int aP1, unsigned int aP2)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x18);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = aP0;
	v1->u8 = (unsigned int)aP1;
	v1->uc = (unsigned int)aP2;
	v1->u10 = (unsigned int)aP1;
	v1->u14 = 0;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_IOManager

// @f4 0x141ca52b0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTaskManagerTaskCycleComleteEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTaskManagerTaskCycleComleteEvent(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTaskManagerTaskCycleComleteEvent_ArrayEqualFunctor

// @f4 0x141ca5300  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTaskManagerTaskCycleComleteEvent {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray& arArray, BSTEventSinkBSTaskManagerTaskCycleComleteEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTaskManagerTaskCycleComleteEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTaskManagerTaskCycleComleteEvent

// @f4 0x141ca5350  bscore/bstarrayalg.h:197
namespace ns_Find_BSTaskManagerWaitAction_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTaskManagerWaitAction(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTaskManagerWaitAction_ArrayEqualFunctor

// @f4 0x141ca53a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTaskManagerWaitAction {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSTaskManagerWaitActionPtrArray& arArray, BSTEventSinkBSTaskManagerWaitAction*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTaskManagerWaitAction**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTaskManagerWaitAction

// @f4 0x141ca53f0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTaskManagerTaskCycleComleteEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTaskManagerTaskCycleComleteEvent* a, const BSTEventSinkBSTaskManagerTaskCycleComleteEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray& arArray, BSTEventSinkBSTaskManagerTaskCycleComleteEvent*& arValue, BSTEventSinkBSTaskManagerTaskCycleComleteEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTaskManagerTaskCycleComleteEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTaskManagerTaskCycleComleteEvent_ArrayEqualFunctor

// @f4 0x141ca5450  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTaskManagerTaskCycleComleteEvent {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray& arArray, BSTEventSinkBSTaskManagerTaskCycleComleteEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTaskManagerTaskCycleComleteEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTaskManagerTaskCycleComleteEvent

// @f4 0x141ca54b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTaskManagerWaitAction_ArrayEqualFunctor {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTaskManagerWaitAction>*, BSTEventSink<BSTaskManagerWaitAction>*>: tells whether two items are the same.
struct BSTEventSinkBSTaskManagerWaitActionEqualFunctor {
    bool operator()(const BSTEventSinkBSTaskManagerWaitAction* a, const BSTEventSinkBSTaskManagerWaitAction* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTaskManagerWaitActionPtrArray& arArray, BSTEventSinkBSTaskManagerWaitAction*& arValue, BSTEventSinkBSTaskManagerWaitActionEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTaskManagerWaitAction**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTaskManagerWaitAction_ArrayEqualFunctor

// @f4 0x141ca5510  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTaskManagerWaitAction {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTaskManagerWaitActionPtrArray& arArray, BSTEventSinkBSTaskManagerWaitAction*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTaskManagerWaitAction**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTaskManagerWaitAction

// @f4 0x141ca5570  bscore/bstintrusiverbtree.h:45
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x141ca55e0  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_IOTask_uint64_IOManagerScheduleAccess_LeftRight {
extern void BSTIntrusiveRBTree_Rotate_IOTask_uint64_IOManagerScheduleAccess_RightLeft(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_IOTask_uint64_IOManagerScheduleAccess_LeftRight(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_IOTask_uint64_IOManagerScheduleAccess_LeftRight(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateLeft(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_IOTask_uint64_IOManagerScheduleAccess_RightLeft(arpTreeRoot, sibling);
            sibling = (*arpParent)->right;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_IOTask_uint64_IOManagerScheduleAccess_LeftRight(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_IOTask_uint64_IOManagerScheduleAccess_LeftRight

// @f4 0x141ca5720  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_IOTask_uint64_IOManagerScheduleAccess_RightLeft {
extern void BSTIntrusiveRBTree_Rotate_IOTask_uint64_IOManagerScheduleAccess_LeftRight(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_IOTask_uint64_IOManagerScheduleAccess_RightLeft(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_IOTask_uint64_IOManagerScheduleAccess_RightLeft(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateRight(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_IOTask_uint64_IOManagerScheduleAccess_LeftRight(arpTreeRoot, sibling);
            sibling = (*arpParent)->left;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_IOTask_uint64_IOManagerScheduleAccess_RightLeft(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_IOTask_uint64_IOManagerScheduleAccess_RightLeft

// @f4 0x141ca5860  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_IOTask_uint64_IOManagerScheduleAccess_LeftRight(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x141ca59b0  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_IOTask_uint64_IOManagerScheduleAccess_RightLeft(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x141ca5b00  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_IOTask_uint64_IOManagerScheduleAccess_LeftRight {
struct IOTask {
    uintptr_t unknown00;
    uintptr_t unknown08;
    IOTask* pLeft;
    IOTask* pRight;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(IOTask*& arpTreeRoot, IOTask* apNode)
{
    const uintptr_t colorMask = 1;
    IOTask* pivot = apNode->pRight;
    IOTask* parent = reinterpret_cast<IOTask*>(apNode->parentAndColor & ~colorMask);
    IOTask* middle = pivot->pLeft;

    pivot->pLeft = apNode;
    apNode->parentAndColor &= colorMask;
    apNode->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    apNode->pRight = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(apNode);
    }

    if (!parent) {
        arpTreeRoot = pivot;
    } else if (parent->pLeft == apNode) {
        parent->pLeft = pivot;
    } else {
        parent->pRight = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_IOTask_uint64_IOManagerScheduleAccess_LeftRight

// @f4 0x141ca5b70  bscore/bstintrusiverbtree.h:436
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}

// @f4 0x141ca5be0  VC/type_traits:1790
void* std_move_IOTask(void* value)
{
    return value;
}

// @f4 0x141ca5bf0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTaskManagerTaskCycleComleteEvent {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_BSTaskManagerTaskCycleComleteEvent(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTaskManagerTaskCycleComleteEvent

// @f4 0x141ca5c10  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141ca5c30  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141ca5cb0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTaskManagerTaskCycleComleteEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141CA5CB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141CA5CB0();
};

// Starts unlocked with empty lists.
LockedLists141CA5CB0::LockedLists141CA5CB0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTaskManagerTaskCycleComleteEvent_ctor

// @f4 0x141ca5d20  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTaskManagerWaitAction_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141CA5D20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141CA5D20();
};

// Starts unlocked with empty lists.
LockedLists141CA5D20::LockedLists141CA5D20() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTaskManagerWaitAction_ctor

// @f4 0x141ca5dd0  bscore/bstlocklessqueue.h:193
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

    Buffers* BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_ctor()
{
    memset(data, 0, sizeof(data));
    count1000 = 0;
    count1100 = 0;
    count1080 = 0;
    count1180 = 0;
    return this;
}

// @f4 0x141ca5e10  bsmain/IOManager.h:185
namespace ns_BSTaskManagerTaskCycleComleteEvent_ctor {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();


// src: Windows import (GetCurrentThreadId); records the calling thread and returns the object. Name unknown.
BSTaskManagerTaskCycleComleteEvent* BSTaskManagerTaskCycleComleteEvent_ctor(BSTaskManagerTaskCycleComleteEvent* owner)
{
    owner->NotifyThread = GetCurrentThreadId();
    return owner;
}
}   // namespace ns_BSTaskManagerTaskCycleComleteEvent_ctor

// @f4 0x141ca5e30  bsmain/IOManager.cpp:152
namespace ns_IOManagerThread_ctor {
struct IOManagerThread;

class IOManager;
struct IOManagerThread
{
    void* m0; // +0x0
    uint8_t pad8[0x78];
    void* PauseResumeRequest; // +0x80
    void* TaskEvent; // +0x88
    unsigned char bExit; // +0x90
    uint8_t pad91[0x2f];
    void* pOwner; // +0xc0
    unsigned char bExited; // +0xc8
};

extern unsigned char BSTaskThread_vftable[];
extern unsigned char IOManagerThread_vftable[];
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void BSThread_ctor(void*, void*);

void* IOManagerThread_ctor(IOManagerThread* apArg1, IOManager* apOwner)
{
    BSThread_ctor(apArg1, apOwner);
    apArg1->m0 = BSTaskThread_vftable;
    (&apArg1->PauseResumeRequest)[0] = 0;
    apArg1->TaskEvent = CreateEventA(0, 0, 0, 0);
    (&apArg1->pOwner)[0] = apOwner;
    (&apArg1->m0)[0] = IOManagerThread_vftable;
    (&apArg1->bExit)[0] = 0;
    apArg1->bExited = 0;
    return apArg1;
}
}   // namespace ns_IOManagerThread_ctor

// @f4 0x141ca5ea0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTaskManagerTaskCycleComleteEvent {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTaskManagerTaskCycleComleteEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::BSTArray_dtor_BSTaskManagerTaskCycleComleteEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTaskManagerTaskCycleComleteEvent

// @f4 0x141ca5ee0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTaskManagerWaitActionPtrArray::BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_dtor

// @f4 0x141ca5f20  bscore/BSTArray.inl:155
namespace ns_BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_dtor {
struct IOManager_DBEntry;  // IOManager::DBEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>
struct IOManager_DBEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IOManager_DBEntryArray::BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_dtor

// @f4 0x141ca5fc0
namespace ns_BSTEventSource_BSTaskManagerTaskCycleComleteEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTaskManagerTaskCycleComleteEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTaskManagerTaskCycleComleteEvent_dtor

// @f4 0x141ca6060
namespace ns_BSTEventSource_BSTaskManagerWaitAction_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTaskManagerWaitAction_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTaskManagerWaitAction_dtor

// @f4 0x141ca6110  bsmain/IOManager.cpp:154
namespace ns_IOManagerThread_dtor {
void BSThread_dtor(void* object);

class BSTaskThread
{
public:
    virtual void unknown000();

    ~BSTaskThread()
    {
        CloseHandle(threadHandle);
        BSThread_dtor(this);
    }

    uint8_t unknown008[0x80];
    HANDLE threadHandle;
};

void IOManagerThread_dtor(BSTaskThread* object)
{
    object->~BSTaskThread();
}
}   // namespace ns_IOManagerThread_dtor

// @f4 0x141ca6140  gamebryo/corelibs/nimain/nismartpointer.h:155
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_IOTask_operator_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}

// @f4 0x141ca6280
namespace ns_BSTaskThread_scalar_deleting_dtor {
struct BSTaskThread;

struct BSTaskThread
{
    void* m0; // +0x0
    uint8_t pad8[0x80];
    void* TaskEvent; // +0x88
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTaskThread_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* BSTaskThread_scalar_deleting_dtor(BSTaskThread* apArg1, int apArg2)
{
    apArg1->m0 = BSTaskThread_vftable;
    CloseHandle(apArg1->TaskEvent);
    BSThread_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSTaskThread_scalar_deleting_dtor

// @f4 0x141ca62f0
namespace ns_IOManager_DBEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IOManager_DBEntry_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_IOManager_DBEntry_scalar_deleting_dtor

// @f4 0x141ca6340
namespace ns_IOManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IOManager_dtor(void*, int);

void* IOManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IOManager_dtor(apArg1, apArg2);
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
}   // namespace ns_IOManager_scalar_deleting_dtor

// @f4 0x141ca63a0
namespace ns_IOManagerThread_scalar_deleting_dtor {
extern const unsigned char BSTaskThread_vftable[];  // BSTaskThread vtable  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];         // MemoryManager initialization buffer  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;                // MemoryManager initialization fence  // src: PDB 1.10.155

extern "C" __declspec(dllimport) int CloseHandle(void* hObject);  // src: PDB 1.10.155

void BSThread_dtor(void* thread);  // BSThread::~BSThread  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* memory, bool aligned);  // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);  // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// src: PDB 1.10.155 (IOManagerThread : BSTaskThread; only the members this function touches).
struct IOManagerThread
{
    const void* vftable;  // 0x00
    char pad08[0x80];     // 0x08
    void* taskEvent;      // 0x88, TaskEvent.hEvent
};

// IOManagerThread::`scalar deleting destructor'  // src: PDB 1.10.155
IOManagerThread* IOManagerThread_scalar_deleting_dtor(IOManagerThread* self, int flags)
{
    self->vftable = BSTaskThread_vftable;
    CloseHandle(self->taskEvent);
    BSThread_dtor(self);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, true);
    }
    return self;
}
}   // namespace ns_IOManagerThread_scalar_deleting_dtor

// @f4 0x141ca6410
namespace ns_IOSystemTask_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IOSystemTask, vtable slot 0 is its scalar deleting destructor)
class IOSystemTask
{
public:
	virtual ~IOSystemTask() {}

	void* IOSystemTask_scalar_deleting_dtor(unsigned int flags);
};

void* IOSystemTask::IOSystemTask_scalar_deleting_dtor(unsigned int flags)
{
	this->IOSystemTask::~IOSystemTask();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IOSystemTask_scalar_deleting_dtor

// @f4 0x141ca6460
namespace ns_IOTask_scalar_deleting_dtor {
extern volatile long IOTask_iTotalIOTaskCount;
extern const void* const IOTask_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI IOTask; REASONED destroys the object and conditionally releases its storage.
void* DeleteIOTask(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = IOTask_vftable;
    _InterlockedDecrement(&IOTask_iTotalIOTaskCount);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_IOTask_scalar_deleting_dtor

// @f4 0x141ca64d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTaskManagerTaskCycleComleteEvent {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTaskManagerTaskCycleComleteEvent(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_BSTaskManagerTaskCycleComleteEvent(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTaskManagerTaskCycleComleteEvent

// @f4 0x141ca6530  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_Add {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSTaskManagerWaitAction* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSTaskManagerWaitActionPtrArray::Add(BSTEventSinkBSTaskManagerWaitAction* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSTaskManagerWaitAction*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSTaskManagerWaitAction**>(data)[index]) BSTEventSinkBSTaskManagerWaitAction*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_Add

// @f4 0x141ca6590  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTaskManagerTaskCycleComleteEvent {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTaskManagerTaskCycleComleteEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTaskManagerTaskCycleComleteEvent

// @f4 0x141ca65d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTaskManagerWaitAction {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTaskManagerWaitActionPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTaskManagerWaitAction*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTaskManagerWaitAction

// @f4 0x141ca6610  bscore/BSTArray.inl:731
namespace ns_BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_AddUninitialized {
struct IOManager_DBEntry;  // IOManager::DBEntry

// BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>
struct IOManager_DBEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IOManager_DBEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(IOManager::DBEntry) */);
}
}   // namespace ns_BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141ca6660  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTaskManagerTaskCycleComleteEvent {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTaskManagerTaskCycleComleteEvent

// @f4 0x141ca6690  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTaskManagerWaitAction {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTaskManagerWaitActionPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTaskManagerWaitAction

// @f4 0x141ca66c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_Clear {
struct IOManager_DBEntry;  // IOManager::DBEntry

// BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>
struct IOManager_DBEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IOManager_DBEntryArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_Clear

// @f4 0x141ca66f0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Clear {
// BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Clear: clears the object's 0x1000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Clear();

    uint64_t       table[0x200];  // 0
    Bucket buckets[4];    // 1000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Clear

// @f4 0x141ca67d0  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_IOTask_unsigned_int64_IOManagerScheduleAccess_Insert {
class IOTask {
public:
    virtual ~IOTask();
    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
};

struct IOManagerScheduleAccess {
    static uint64_t GetKey(const IOTask* n) { return n->iKey; }
};

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x141ca67d0
template <>
void BSTIntrusiveRBTree<IOTask, uint64_t, IOManagerScheduleAccess>::Insert(
    IOTask*& arpTreeRoot,
    IOTask* apInsertNode,
    IOTask*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->uiParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    IOTask* pparent;
    IOTask* pcurrent = arpTreeRoot;
    uint64_t insertKey = IOManagerScheduleAccess::GetKey(apInsertNode);
    bool found = false;
    do {        uint64_t curKey = IOManagerScheduleAccess::GetKey(pcurrent);

        pparent = pcurrent;
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        IOTask* cur = apInsertNode;
        IOTask* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->uiParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < IOManagerScheduleAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if ((~par->uiParentAndBlack & 1) != 0) {
            for (;;) {
                IOTask* grandParent = reinterpret_cast<IOTask*>(par->uiParentAndBlack & ~static_cast<uintptr_t>(1));
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_IOTask_unsigned_int64_IOManagerScheduleAccess_Insert

// @f4 0x141ca6910  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTaskManagerTaskCycleComleteEvent {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTaskManagerTaskCycleComleteEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTaskManagerTaskCycleComleteEvent

// @f4 0x141ca6940  bscore/BSTArray.inl:1478
struct ArrayEntry;

int BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry** entries,
    uint32_t destination, uint32_t source, uint32_t moveCount, uint32_t entrySize);

struct PointerArray {
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int BSTArray_MoveItems_BSTaskManagerWaitAction(uint32_t destination, uint32_t source, uint32_t moveCount);
};

int PointerArray::BSTArray_MoveItems_BSTaskManagerWaitAction(uint32_t destination, uint32_t source, uint32_t moveCount)
{
    return BSTArrayBase_MoveItems(&count, entries, destination, source, moveCount, sizeof(*entries));
}

// @f4 0x141ca6970  bscore/bstlocklessqueue.h:289
struct Queue
{
    void* slots[512];      // 0x0000
    volatile long readIndex;    // 0x1000
    uint8_t pad1004[0x7c];
    volatile long cleanIndex;   // 0x1080
    uint8_t pad1084[0x7c];
    volatile long writeIndex;   // 0x1100

    void* BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Next();
};

void* Queue::BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Next()
{
    long read = readIndex;
    while (read != writeIndex)
    {
        if (_InterlockedCompareExchange(&readIndex, read + 1, read) == read)
        {
            void* item = slots[read & 0x1ff];
            slots[read & 0x1ff] = 0;
            _mm_mfence();
            long clean = cleanIndex;
            while (slots[cleanIndex & 0x1ff] == 0)
            {
                if (cleanIndex == readIndex)
                    break;
                if (_InterlockedCompareExchange(&cleanIndex, clean + 1, clean) != clean)
                    break;
                clean = cleanIndex;
            }
            return item;
        }
        read = readIndex;
    }
    return 0;
}

// @f4 0x141ca6a30  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTaskManagerTaskCycleComleteEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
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

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTaskManagerTaskCycleComleteEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTaskManagerTaskCycleComleteEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTaskManagerTaskCycleComleteEvent_Notify

// @f4 0x141ca6d30  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTaskManagerWaitAction_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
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

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTaskManagerWaitAction_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTaskManagerWaitAction_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTaskManagerWaitAction_Notify

// @f4 0x141ca70e0  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_IOTask_unsigned_int64_IOManagerScheduleAccess_Remove {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode* left;
    TaggedRBNode* right;
    TaggedRBNode** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_IOTask_uint64_IOManagerScheduleAccess_LeftRight(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_IOTask_uint64_IOManagerScheduleAccess_RightLeft(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(TaggedRBNode* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode** rootPtr = node->rootPtr;
    TaggedRBNode* x;
    TaggedRBNode* pparent;
    TaggedRBNode* y = node;
    TaggedRBNode* cx;
    TaggedRBNode* cp;

    TaggedRBNode* left = node->left;
    TaggedRBNode* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        pparent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            pparent = cp;
        } else {
            cp = y->GetParent();
            pparent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_IOTask_uint64_IOManagerScheduleAccess_LeftRight(rootPtr, x, pparent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_IOTask_uint64_IOManagerScheduleAccess_RightLeft(rootPtr, x, pparent);
            }
            if (!done) {
                cx = x;
                cp = pparent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_IOTask_unsigned_int64_IOManagerScheduleAccess_Remove

// @f4 0x141ca7280  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTaskManagerTaskCycleComleteEvent {
// Element type for this array of task-cycle event sinks.
template <class EventType>
class BSTEventSink;

class BSTaskManagerTaskCycleComleteEvent;

// Layout for BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>.
// The allocator block is at offset 0x00, the base element count at 0x10.
// src: PDB 1.10.155 class layout
struct BSTArray_EventSinkPtr {
    BSTArrayHeapAllocator allocator; // offset 0x00
    BSTArrayBase base;               // offset 0x10
};

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::RemoveFast
// src: PDB 1.10.155
void BSTArray_RemoveFast_BSTaskManagerTaskCycleComleteEvent(BSTArray_EventSinkPtr *array,
                   unsigned int aiIndex, unsigned int aiHowMany)
{
    unsigned int auiCount = aiHowMany;

    if (array->base.size - aiIndex - aiHowMany < aiHowMany)
        auiCount = array->base.size - aiIndex - aiHowMany;

    array->base.MoveItems(array->allocator.data, aiIndex, array->base.size - auiCount, auiCount, 8u);
    array->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTaskManagerTaskCycleComleteEvent

// @f4 0x141ca72e0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTaskManagerWaitAction(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x141ca79d0  bscore/bstlocklessqueue.h:254
namespace ns_BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd {
// src: PC_PDB_2019 0x141ca79d0

class IOTask;

typedef volatile long LongAtomic;

struct IOTaskQueue
{
    IOTask* m_data[512];                // 0x0000
    unsigned char m_pad1000[0x80];      // 0x1000
    volatile unsigned int m_start;      // 0x1080
    unsigned char m_pad1084[0x7c];      // 0x1084
    volatile unsigned int m_fetched;    // 0x1100
    unsigned char m_pad1104[0x7c];      // 0x1104
    volatile unsigned int m_end;        // 0x1180
};

bool BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd(IOTaskQueue* self, IOTask* apElement)
{
    unsigned int end = self->m_end;
    unsigned int newEnd = end + 1;

    for (;;)
    {
        if (((self->m_start ^ newEnd) & 0x1ff) == 0)
            return false;

        if ((unsigned int)_InterlockedCompareExchange((LongAtomic*)&self->m_end, (long)newEnd, (long)end) == end)
            break;

        end = self->m_end;
        newEnd = end + 1;
    }

    self->m_data[end & 0x1ff] = apElement;
    _mm_mfence();

    unsigned int fetched = self->m_fetched;
    if (self->m_data[fetched & 0x1ff] != 0)
    {
        do
        {
            if (self->m_fetched == self->m_end)
                break;
            if ((unsigned int)_InterlockedCompareExchange((LongAtomic*)&self->m_fetched, (long)(fetched + 1), (long)fetched) != fetched)
                break;
            fetched = self->m_fetched;
        } while (self->m_data[fetched & 0x1ff] != 0);
    }

    return true;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd

// @f4 0x141ca7a90  bsmain/IOManager.cpp:157
struct WorkerCompletionFlag {
  volatile bool ready;
};

// src: reasoned wait for a worker completion flag with bounded active yielding.
void WaitForWorkerCompletion(const void *worker) {
  const uint8_t *data = static_cast<const uint8_t *>(worker);
  uint32_t attempts = 0;
  while (!reinterpret_cast<const WorkerCompletionFlag *>(data + 0xC8)->ready) {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
}

// @f4 0x142af43e0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_IOManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_IOManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_IOManager);
}

// @f4 0x142bfe390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_IOManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_IOManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_IOManager

// @f4 0x142bfe3a0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fBSTaskTime;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBSTaskTime:General" (the key of the setting at fBSTaskTime)
void DestroyINISetting_fBSTaskTime_General()
{
	fBSTaskTime = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fBSTaskTime));
	Setting_dtor(&fBSTaskTime);
}
