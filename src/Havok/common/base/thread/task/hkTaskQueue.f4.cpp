// Functions of Havok/common/base/thread/task/hkTaskQueue in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "havok_base.h"
#include <windows.h>
#include <new>
#include <intrin.h>
#include "types/hkTask.h"
#include "types/hkSemaphore.h"

// @f4 0x141761e10  Havok/common/base/thread/task/hkTaskQueue.cpp:490
namespace ns_hkTaskQueue_ctor {
// hkTaskQueue::hkTaskQueue(int spinCount)
// src: PC_PDB_2019 0x141761e10

class hkSemaphore
{
public:
    hkSemaphore(int initialCount = 0, int maxCount = 1000, int spinCount = 0);
    ~hkSemaphore();
private:
    void* m_platformSemaphore;
};

class _RTL_CRITICAL_SECTION_DEBUG;
class hkCriticalSection
{
public:
    hkCriticalSection(int spinCount);
    ~hkCriticalSection();
private:
    _RTL_CRITICAL_SECTION_DEBUG* m_ownerThread;        // +0x00
    int   m_lockCount;          // +0x08
    int   m_recursionCount;     // +0x0c
    void* m_semaphore;          // +0x10
    void* m_event;              // +0x18
    int   m_spinCount;          // +0x20
    int   m_pad;                // +0x24
};

class hkMinHeapArray
{
public:
    hkMinHeapArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
private:
    void* m_data;               // +0x00
    int   m_size;               // +0x08
    int   m_capacityAndFlags;   // +0x0c
};

class hkMinHeap
{
public:
    hkMinHeap() : m_heap() {}
private:
    hkMinHeapArray m_heap;      // +0x00
};

class hkGraphInfoArray
{
public:
    hkGraphInfoArray()
        : m_data(0), m_size(0), m_capacityAndFlags(0x80000000), m_freeList(-1) {}
private:
    void* m_data;               // +0x00
    int   m_size;               // +0x08
    int   m_capacityAndFlags;   // +0x0c
    int   m_freeList;           // +0x10
    int   m_pad;                // +0x14
};

extern "C" void hkFreeListArray_grow_hkTaskQueue(hkGraphInfoArray* self, int capacity);

class hkTaskQueue : public hkReferencedObject
{
public:
    class EmptyTask : public hkReferencedObject
    {
    };

    hkTaskQueue(int spinCount);

private:
    hkGraphInfoArray  m_graphInfos;                  // +0x10
    hkSemaphore       m_graphSignals[8];             // +0x28
    hkMinHeap         m_queue;                       // +0x68
    hkMinHeap         m_queueSpu;                    // +0x78
    hkCriticalSection m_queueLock;                   // +0x88
    EmptyTask         m_emptyTask;                   // +0xb0
    int               m_numThreadsWaiting;           // +0xc0
    int               m_numRemainingTasks;           // +0xc4
    hkSemaphore       m_taskAvailableSignal;         // +0xc8
    hkSemaphore       m_taskAvailableSignalSpu;      // +0xd0
    bool              m_isWaitingSpu;                // +0xd8
    bool              m_isQueueOpen;                 // +0xd9
    bool              m_signalWhenNoTasksRemaining;  // +0xda
};

hkTaskQueue::hkTaskQueue(int spinCount)
    : m_graphInfos()
    , m_queue()
    , m_queueSpu()
    , m_queueLock(spinCount)
    , m_emptyTask()
    , m_numThreadsWaiting(0)
    , m_numRemainingTasks(0)
    , m_taskAvailableSignal()
    , m_taskAvailableSignalSpu()
    , m_isQueueOpen(true)
    , m_signalWhenNoTasksRemaining(false)
{
    hkFreeListArray_grow_hkTaskQueue(&m_graphInfos, 8);
}
}   // namespace ns_hkTaskQueue_ctor

// @f4 0x141761f40  Havok/common/base/thread/task/hkTaskQueue.cpp:497
namespace ns_hkTaskQueue_addGraph {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




template<typename T, typename Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(int(0x80000000)) {}

    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};



class hkCriticalSection
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void enter() { EnterCriticalSection(&m_section); }
    __forceinline void leave() { LeaveCriticalSection(&m_section); }

    CRITICAL_SECTION m_section;
};

class hkSemaphore
{
public:
    void release(int count);

    HANDLE m_semaphore;
};






struct hkTaskGraph
{
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;

    hkArray<hkTask*, hkContainerHeapAllocator> m_tasks;
};

class hkTaskScheduler
{
public:
    struct TaskInfo;

    enum ExecutionPolicy
    {
    };

    hkTaskScheduler() {}
    ~hkTaskScheduler();

    void init(const hkTaskGraph* taskGraph, ExecutionPolicy executionPolicy);

    hkUint32 finishTask(hkTaskGraph::TaskId taskId);

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

template<typename T>
struct hkFreeListArrayElement
{
    T m_element;
};

template<typename ELEMENT, typename INDEX, int MINIMUM_GROWTH, typename OPERATIONS>
struct hkFreeListArray
{
    ELEMENT& operator[](INDEX index) { return m_elements[index.value()].m_element; }

    void grow(int growth);

    INDEX allocate()
    {
        if (m_firstFree < 0)
            grow(MINIMUM_GROWTH);
        const int index = m_firstFree;
        ELEMENT& element = (*this)[INDEX(index)];
        m_firstFree = OPERATIONS::getNext(element);
        ::new (&element) ELEMENT();
        return INDEX(index);
    }

    void release(INDEX index)
    {
        ELEMENT& element = m_elements[index.value()].m_element;
        element.~ELEMENT();
        OPERATIONS::setEmpty(element, m_firstFree);
        m_firstFree = index.value();
    }

    hkArray<hkFreeListArrayElement<ELEMENT>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

template<typename T>
struct hkMinHeapDefaultOperations;

template<typename T, typename Operations = hkMinHeapDefaultOperations<T> >
class hkMinHeap
{
public:
    hkArray<T, hkContainerHeapAllocator> m_contents;
};

class hkTaskQueue : public hkReferencedObject
{
public:
    struct GraphIdDiscriminant;
    typedef hkHandle<hkUint8, 255, GraphIdDiscriminant> GraphId;

    enum LockMode
    {
        DO_NOT_LOCK,
        LOCK
    };

    struct PrioritizedTask
    {
        hkUint32 m_priorityAndTaskId;
        GraphId m_graphId;
        hkUint8 m_reaminingMultiplicity;
    };

    struct GraphInfo
    {
        // Free slots keep the next free index in their first word and are flagged in unk4c.
        struct FreeListArrayOperations
        {
            static int getNext(const GraphInfo& info) { return *reinterpret_cast<const int*>(&info); }

            static void setEmpty(GraphInfo& info, int next)
            {
                *reinterpret_cast<int*>(&info) = next;
                info.unk4c = true;
            }
        };

        GraphInfo() : m_numTasks(0), unk48(3), unk4c(false), unk50(0) {}

        hkTaskScheduler m_scheduler;
        int m_numTasks;
        hkUint8 m_priority;
        int unk48;  // 3 while the graph is not running
        hkBool unk4c;
        int unk50;
    };

    class EmptyTask : public hkTask
    {
    };

    GraphId addGraph(const hkTaskGraph* taskGraph, hkUint8 priority, hkTaskScheduler::ExecutionPolicy executionPolicy);
    void removeGraph(GraphId graphId);
    void finishTask(const PrioritizedTask& finishedTask);

    hkFreeListArray<GraphInfo, GraphId, 8, GraphInfo::FreeListArrayOperations> m_graphInfos;
    hkSemaphore m_graphSignals[8];
    hkMinHeap<PrioritizedTask> m_queue;
    hkMinHeap<PrioritizedTask> m_queueSpu;
    hkCriticalSection m_queueLock;
    EmptyTask m_emptyTask;
    int m_numThreadsWaiting;
    int m_numRemainingTasks;
};

class hkTaskQueueEx : public hkTaskQueue
{
public:
    void addAvailableTasksInGraph(GraphId graphId, LockMode lockMode);
};

// Takes a free graph slot, initialises its scheduler from the graph and queues the graph's first tasks.
// src: PC_PDB_2019 0x141761f40
hkTaskQueue::GraphId hkTaskQueue::addGraph(const hkTaskGraph* taskGraph, hkUint8 priority, hkTaskScheduler::ExecutionPolicy executionPolicy)
{
    m_queueLock.enter();
    const GraphId graphId = m_graphInfos.allocate();
    m_graphInfos[graphId].m_numTasks = taskGraph->m_tasks.getSize();
    m_numRemainingTasks += m_graphInfos[graphId].m_numTasks;
    m_queueLock.leave();

    if (graphId.value() >= 8)
    {
        // HK_ERROR(0x4f36a4b8, "You cannot have more than " << 8 << " task graphs in a task queue at any given time")
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "You cannot have more than " << 8 << " task graphs in a task queue at any given time";
            if (hkError::messageError(0x4f36a4b8, assertBuf, "Thread\x5cTask\x5chkTaskQueue.cpp", 510))
                __debugbreak();
        }
        return GraphId(0xff);
    }

    GraphInfo& graphInfo = m_graphInfos[graphId];
    graphInfo.m_scheduler.init(taskGraph, executionPolicy);
    graphInfo.m_priority = priority;
    static_cast<hkTaskQueueEx*>(this)->addAvailableTasksInGraph(graphId, LOCK);
    return graphId;
}
}   // namespace ns_hkTaskQueue_addGraph

// @f4 0x1417626f0  Havok/common/base/thread/task/hkTaskQueue.cpp:150
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkTaskQueueEx_finishTaskAndGetNextImpl_1 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout; layout copy additions cite the Havok 2014 SDK file:line next to each member
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkMinHeapDefaultOperations;
template<class T0, class T1> class hkMinHeap;
template<class T0> struct hkFreeListArrayElement { T0 m_pod; };   // hkFreeListArray.h (POD wrapper)
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkCriticalSection;
struct hkTaskGraph;
class hkTaskQueue;
class hkTaskQueueEx;
class hkTaskScheduler;
// winnt.h:17231  (size 0x28)
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;   // 0x0
    long LockCount;   // 0x8
    long RecursionCount;   // 0xc
    void* OwningThread;   // 0x10
    void* LockSemaphore;   // 0x18
    unsigned __int64 SpinCount;   // 0x20
};
// havok/source/common/base/thread/criticalsection/hkcriticalsection.h:56  (size 0x28)
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;   // 0x0
};
// generic: one definition for 1 instance(s) here (hkFreeListArray<hkTaskQueue::GraphInfo,hkHandle<unsigned char,255,hkTaskQueue::GraphIdDiscriminant>,8,hkTaskQueue::GraphInfo::FreeListArrayOperations>)
// havok/source/common/base/container/freelistarray/hkfreelistarray.h:63  (size 0x18)
template<class T0, class T1, int V2, class T3> struct hkFreeListArray
{
    T0& operator[](T1 index) { return (T0&)m_elements[(int)index.value()]; }   // src: Havok 2014 SDK hkFreeListArray.inl:166-177 (HK_FORCE_INLINE)
    hkArray<hkFreeListArrayElement<T0>,hkContainerHeapAllocator> m_elements;   // 0x0
    int m_firstFree;   // 0x10
};
// generic: one definition for 1 instance(s) here (hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>)
// Havok/common/base/container/minheap/hkminheap.h:15  (size 0x1)
template<class T0> struct hkMinHeapDefaultOperations
{
};
// generic: one definition for 1 instance(s) here (hkMinHeap<hkTaskQueue::PrioritizedTask,hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask> >)
// havok/source/common/base/container/minheap/hkminheap.h:28  (size 0x10)
template<class T0, class T1> class hkMinHeap
{
public:
    void addEntry(T0 const & entry);   // callee 0x141763e70
    void removeEntry(int removeIndex);   // callee 0x1417645a0
    T0& getEntry(int i) { return m_contents[i]; }   // src: Havok 2014 SDK hkMinHeap.h:58
    hkArray<T0,hkContainerHeapAllocator>& getContents() { return m_contents; }   // hkMinHeap.h:80
    hkArray<T0,hkContainerHeapAllocator> m_contents;   // 0x0
};
// havok/source/common/base/thread/task/hktaskgraph.h:20  (size 0x20)
struct hkTaskGraph
{
    struct Dependency;
    struct TaskIdDiscriminant;
    struct TaskInfo;
    // havok/source/common/base/thread/task/hktaskgraph.h:24  (size 0x1)
    struct TaskIdDiscriminant
    {
    };
    // havok/source/common/base/thread/task/hktaskgraph.h:28  (size 0x10)
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;   // 0x0
        int m_multiplicity;   // 0x8
    };
    // havok/source/common/base/thread/task/hktaskgraph.h:37  (size 0x4)
    struct Dependency
    {
        hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant> m_parentId;   // 0x0
        hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant> m_childId;   // 0x2
    };
    hkArray<hkTaskGraph::TaskInfo,hkContainerHeapAllocator> m_tasks;   // 0x0
    hkArray<hkTaskGraph::Dependency,hkContainerHeapAllocator> m_dependencies;   // 0x10
};
// havok/source/common/base/thread/task/hktaskscheduler.h:21  (size 0x40)
class hkTaskScheduler
{
public:
    struct TaskInfo;
    // havok/source/common/base/thread/task/hktaskscheduler.h:87  (size 0x18)
    struct TaskInfo
    {
        hkTask* m_task;   // 0x0
        int m_firstChildIndex;   // 0x8
        unsigned short m_numUnfinishedParents;   // 0xc
        unsigned short m_numChildren;   // 0xe
        unsigned char m_reaminingMultiplicity;   // 0x10
    };
    unsigned int finishTask(hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant> taskId);   // callee 0x1418e5970
    unsigned int getNextTask();   // callee 0x1418e5900
    __forceinline int getNumAvailableTasks() const { return m_numAvailableTasks; }   // hkTaskScheduler.h (HK_FORCE_INLINE)
    __forceinline unsigned int getNumUnfinishedTasks() const { return m_numUnfinishedTasks; }
    hkArray<hkTaskScheduler::TaskInfo,hkContainerHeapAllocator> m_taskInfos;   // 0x0
    hkArray<hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant>,hkContainerHeapAllocator> m_children;   // 0x10
    hkArray<hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant>,hkContainerHeapAllocator> m_availableTasks;   // 0x20
    int m_nextTask;   // 0x30
    int m_numAvailableTasks;   // 0x34
    unsigned int m_numUnfinishedTasks;   // 0x38
};
// havok/source/common/base/thread/task/hktaskqueue.h:34  (size 0xe0)
class hkTaskQueue : public hkReferencedObject
{
public:
    class EmptyTask;
    struct GraphIdDiscriminant;
    struct GraphInfo;
    struct PrioritizedTask;
    enum GetNextTaskResult {};   // enumerators are not in the PDB facts
    enum WaitingMode {};   // enumerators are not in the PDB facts
    // havok/source/common/base/thread/task/hktaskqueue.h:215  (size 0x58)
    struct GraphInfo
    {
        struct FreeListArrayOperations;
        // havok/source/common/base/thread/task/hktaskqueue.h:220  (size 0x1)
        struct FreeListArrayOperations
        {
        };
        hkTaskScheduler m_scheduler;   // 0x0
        int m_numRemainingTasks;   // 0x40
        unsigned char m_priority;   // 0x44
        hkTaskQueue::WaitingMode m_ownerWaitingMode;   // 0x48
        hkBool m_isEmpty;   // 0x4c
        hkDebugOnlyMember<int> m_ownerThreadId;   // 0x50
    };
    // havok/source/common/base/thread/task/hktaskqueue.h:39  (size 0x1)
    struct GraphIdDiscriminant
    {
    };
    // havok/source/common/base/thread/task/hktaskqueue.h:97  (size 0x8)
    struct PrioritizedTask
    {
        PrioritizedTask() : m_priorityAndTaskId(0), m_graphId(0), m_reaminingMultiplicity(0) {}   // hkTaskQueue.h:98
        __forceinline void setPriorityAndTaskId(unsigned char priority, hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant> taskId) { m_priorityAndTaskId = (priority << 16) | taskId.value(); }   // hkTaskQueue.h:99-102 (HK_FORCE_INLINE)
        __forceinline hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant> getTaskId() const { return hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant>(m_priorityAndTaskId & 0xFFFF); }   // hkTaskQueue.h:104
        unsigned int m_priorityAndTaskId;   // 0x0
        hkHandle<unsigned char,255,hkTaskQueue::GraphIdDiscriminant> m_graphId;   // 0x4
        unsigned char m_reaminingMultiplicity;   // 0x5
    };
    // havok/source/common/base/thread/task/hktaskqueue.h:260  (size 0x10)
    class EmptyTask : public hkTask
    {
    public:
    };
    hkFreeListArray<hkTaskQueue::GraphInfo,hkHandle<unsigned char,255,hkTaskQueue::GraphIdDiscriminant>,8,hkTaskQueue::GraphInfo::FreeListArrayOperations> m_graphInfos;   // 0x10
    hkSemaphore m_graphSignals[8];   // 0x28
    hkMinHeap<hkTaskQueue::PrioritizedTask,hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask> > m_queue;   // 0x68
    hkMinHeap<hkTaskQueue::PrioritizedTask,hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask> > m_queueSpu;   // 0x78
    hkCriticalSection m_queueLock;   // 0x88
    hkTaskQueue::EmptyTask m_emptyTask;   // 0xb0
    int m_numThreadsWaiting;   // 0xc0
    int m_numRemainingTasks;   // 0xc4
    hkSemaphore m_taskAvailableSignal;   // 0xc8
    hkSemaphore m_taskAvailableSignalSpu;   // 0xd0
    hkBool m_isWaitingSpu;   // 0xd8
    hkBool m_isQueueOpen;   // 0xd9
    hkBool m_signalWhenNoTasksRemaining;   // 0xda
};
// Havok/common/base/thread/task/hktaskqueue.cpp:16  (size 0xe0)
class hkTaskQueueEx : public hkTaskQueue
{
public:
    // the target is a member template instance: hkTaskQueue::GetNextTaskResult finishTaskAndGetNextImpl<1>(hkTaskQueue::PrioritizedTask * nextTask, hkTaskQueue::WaitingMode waitingMode, hkHandle<unsigned char,255,hkTaskQueue::GraphIdDiscriminant> groupId, hkTaskQueue::PrioritizedTask const * finishedTask)
    template<int V0> hkTaskQueue::GetNextTaskResult finishTaskAndGetNextImpl(hkTaskQueue::PrioritizedTask * nextTask, hkTaskQueue::WaitingMode waitingMode, hkHandle<unsigned char,255,hkTaskQueue::GraphIdDiscriminant> groupId, hkTaskQueue::PrioritizedTask const * finishedTask);   // the target (member template declaration)
};
// winnt.h:993  (size 0x10)
struct _LIST_ENTRY
{
    _LIST_ENTRY* Flink;   // 0x0
    _LIST_ENTRY* Blink;   // 0x8
};
// winnt.h:17198  (size 0x30)
struct _RTL_CRITICAL_SECTION_DEBUG
{
    unsigned short Type;   // 0x0
    unsigned short CreatorBackTraceIndex;   // 0x2
    _RTL_CRITICAL_SECTION* CriticalSection;   // 0x8
    _LIST_ENTRY ProcessLocksList;   // 0x10
    unsigned long EntryCount;   // 0x20
    unsigned long ContentionCount;   // 0x24
    unsigned long Flags;   // 0x28
    unsigned short CreatorBackTraceIndexHigh;   // 0x2c
    unsigned short SpareWORD;   // 0x2e
};
extern "C" void hkSemaphore_acquire_hkWin32Semaphore(hkSemaphore* self);   // hkSemaphore::acquire (PDB 1.10.155; no decorated name in the symbol map, so the call binds by address)


// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1417626f0); timer record modelled on Havok 2014.1 hkMonitorStream.inl HK_TIMER_INTERN / hkTimeFunctionHelper (hkMonitorStream.inl:162-168, 256-267, 326-328)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);
extern const char str_Et[];

struct hkl_TimerCommand
{
    const char* m_commandAndMonitor;
    unsigned int m_time0;
    unsigned int m_time1;
};
struct hkl_MonitorStream
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};
struct hkl_TimeFunctionHelper
{
    hkl_MonitorStream* m_streamPtr;
    __forceinline hkl_TimeFunctionHelper(hkl_MonitorStream* ptr) : m_streamPtr(ptr) {}
    __forceinline ~hkl_TimeFunctionHelper()
    {
        hkl_MonitorStream& stream = *m_streamPtr;
        if (stream.m_end < stream.m_capacityMinus16)
        {
            hkl_TimerCommand* __restrict h = (hkl_TimerCommand*)stream.m_end;
            h->m_commandAndMonitor = str_Et;
            h->m_time0 = (unsigned int)__rdtsc();
            stream.m_end = (char*)(h + 1);
        }
    }
};

template<int TASK_TYPE>
hkTaskQueue::GetNextTaskResult hkTaskQueueEx::finishTaskAndGetNextImpl(hkTaskQueue::PrioritizedTask* nextTask, hkTaskQueue::WaitingMode waitingMode, hkHandle<unsigned char,255,hkTaskQueue::GraphIdDiscriminant> groupId, const hkTaskQueue::PrioritizedTask* finishedTask)
{
    typedef hkHandle<unsigned char,255,hkTaskQueue::GraphIdDiscriminant> GraphId;
    typedef hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant> TaskId;
    hkl_MonitorStream* streamPtr = (hkl_MonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    if (streamPtr->m_end < streamPtr->m_capacityMinus16)
    {
        hkl_TimerCommand* __restrict h = (hkl_TimerCommand*)streamPtr->m_end;
        h->m_commandAndMonitor = "TtFinishTaskAndGetNext";
        h->m_time0 = (unsigned int)__rdtsc();
        streamPtr->m_end = (char*)(h + 1);
    }
    hkl_TimeFunctionHelper timerHelper(streamPtr);

    int numThreadsToWakeUp = 0;
    bool wakeUpSpu = false;
    if (finishedTask)
    {
        const GraphId finishedTaskGraphId = finishedTask->m_graphId;
        hkTaskQueue::GraphInfo& finishedTaskGraphInfo = m_graphInfos[finishedTaskGraphId];
        hkTaskScheduler& scheduler = finishedTaskGraphInfo.m_scheduler;
        TaskId finishedTaskId = finishedTask->getTaskId();

        EnterCriticalSection(&m_queueLock.m_section);

        const unsigned int isGroupFinished = scheduler.finishTask(finishedTaskId);
        if (!isGroupFinished)
        {
            int numAvailableTasks = scheduler.getNumAvailableTasks();
            if (numAvailableTasks)
            {
                int numAvailableTasksCpu = 0;
                hkTaskQueue::PrioritizedTask prioritizedTask;
                prioritizedTask.m_graphId = finishedTaskGraphId;
                for (int i = 0; i < numAvailableTasks; ++i)
                {
                    unsigned int taskIdAndMultiplicity = scheduler.getNextTask();
                    const TaskId taskId(taskIdAndMultiplicity & 0xFFFF);
                    prioritizedTask.setPriorityAndTaskId(finishedTaskGraphInfo.m_priority, taskId);
                    unsigned char multiplicity = (unsigned char)(taskIdAndMultiplicity >> 16);
                    prioritizedTask.m_reaminingMultiplicity = multiplicity;

                    numAvailableTasksCpu += multiplicity;
                    m_queue.addEntry(prioritizedTask);
                }

                if (finishedTaskGraphInfo.m_ownerWaitingMode != 3 &&
                    (numAvailableTasksCpu > 1 ||
                    (numAvailableTasksCpu == 1 &&
                    ((TASK_TYPE == 1 && groupId != finishedTaskGraphId)))))
                {
                    finishedTaskGraphInfo.m_ownerWaitingMode = (hkTaskQueue::WaitingMode)3;
                    m_graphSignals[finishedTaskGraphId.value()].release(1);
                    --numAvailableTasksCpu;
                }

                if (m_numThreadsWaiting)
                {
                    const int numTasksTaken = (TASK_TYPE == 1 && groupId != finishedTaskGraphId) ? 1 : 0;
                    numThreadsToWakeUp = hkMath::min2(m_numThreadsWaiting, numAvailableTasksCpu - numTasksTaken);
                    m_numThreadsWaiting -= numThreadsToWakeUp;
                }
            }
        }
        else
        {
            if (TASK_TYPE == 1 && finishedTaskGraphId == groupId)
            {
                LeaveCriticalSection(&m_queueLock.m_section);
                return (hkTaskQueue::GetNextTaskResult)2;
            }

            if (finishedTaskGraphInfo.m_ownerWaitingMode != 3)
            {
                finishedTaskGraphInfo.m_ownerWaitingMode = (hkTaskQueue::WaitingMode)3;
                m_graphSignals[finishedTaskGraphId.value()].release(1);
            }
        }
    }
    else
    {
        EnterCriticalSection(&m_queueLock.m_section);
    }

    hkTaskQueue::GraphInfo* __restrict groupInfo = 0;
    if (TASK_TYPE == 1)
    {
        groupInfo = &m_graphInfos[groupId];
    }

    hkTaskQueue::GetNextTaskResult result = (hkTaskQueue::GetNextTaskResult)0;
    while (1)
    {
        if (TASK_TYPE == 1)
        {
            if (waitingMode == 1 && groupInfo->m_numRemainingTasks == 0)
            {
                result = (hkTaskQueue::GetNextTaskResult)1;
                break;
            }

            if (!groupInfo->m_scheduler.getNumUnfinishedTasks())
            {
                result = (hkTaskQueue::GetNextTaskResult)2;
                break;
            }

            const hkArray<hkTaskQueue::PrioritizedTask,hkContainerHeapAllocator>& tasks = m_queue.getContents();
            const int numTasks = tasks.getSize();
            int entryIndex = 0;
            for (; (entryIndex < numTasks) && (tasks[entryIndex].m_graphId != groupId); ++entryIndex) {}
            if (entryIndex < numTasks)
            {
                hkTaskQueue::PrioritizedTask& taskInGroup = m_queue.getEntry(entryIndex);
                *nextTask = taskInGroup;
                if (taskInGroup.m_reaminingMultiplicity == 1)
                {
                    m_queue.removeEntry(entryIndex);
                    m_numRemainingTasks--;
                    groupInfo->m_numRemainingTasks--;
                }
                else
                {
                    taskInGroup.m_reaminingMultiplicity--;
                }
                break;
            }
        }

        if (!m_isQueueOpen)
        {
            result = (hkTaskQueue::GetNextTaskResult)3;
            break;
        }

        if (waitingMode == 3)
        {
            result = (hkTaskQueue::GetNextTaskResult)1;
            break;
        }

        if (TASK_TYPE == 1)
        {
            groupInfo->m_ownerWaitingMode = waitingMode;
        }
        LeaveCriticalSection(&m_queueLock.m_section);

        if (TASK_TYPE == 1)
        {
            hkSemaphore_acquire_hkWin32Semaphore(&m_graphSignals[groupId.value()]);
        }

        EnterCriticalSection(&m_queueLock.m_section);
    }

    if (result == 0)
    {
        const GraphId nextTaskGraphId = nextTask->m_graphId;
        hkTaskQueue::GraphInfo& nextTaskGraphInfo = m_graphInfos[nextTaskGraphId];

        if (nextTaskGraphInfo.m_numRemainingTasks == 0 &&
            nextTaskGraphInfo.m_ownerWaitingMode == 1)
        {
            nextTaskGraphInfo.m_ownerWaitingMode = (hkTaskQueue::WaitingMode)3;
            m_graphSignals[nextTaskGraphId.value()].release(1);
        }

        if (m_numRemainingTasks == 0 && m_signalWhenNoTasksRemaining)
        {
            m_signalWhenNoTasksRemaining = false;
            numThreadsToWakeUp += m_numThreadsWaiting;
            m_numThreadsWaiting = 0;
            if (m_isWaitingSpu)
            {
                m_isWaitingSpu = false;
                wakeUpSpu = true;
            }
        }
    }

    LeaveCriticalSection(&m_queueLock.m_section);

    if (numThreadsToWakeUp)
    {
        m_taskAvailableSignal.release(numThreadsToWakeUp);
    }

    if (wakeUpSpu)
    {
        m_taskAvailableSignalSpu.release(1);
    }

    return result;
}

template hkTaskQueue::GetNextTaskResult hkTaskQueueEx::finishTaskAndGetNextImpl<1>(hkTaskQueue::PrioritizedTask*, hkTaskQueue::WaitingMode, hkHandle<unsigned char,255,hkTaskQueue::GraphIdDiscriminant>, const hkTaskQueue::PrioritizedTask*);


}   // namespace ns_hkTaskQueueEx_finishTaskAndGetNextImpl_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
