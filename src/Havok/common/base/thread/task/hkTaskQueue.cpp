// Functions of Havok/common/base/thread/task/hkTaskQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "types/hkSemaphore.h"
#include "types/hkTask.h"

// @f4 0x1417620e0  Havok/common/base/thread/task/hkTaskQueue.cpp:530
namespace ns_hkTaskQueue_removeGraph {
// winnt.h (Windows SDK)
struct _RTL_CRITICAL_SECTION_DEBUG;
typedef struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
public:
	inline void enter() { EnterCriticalSection(&m_section); }
	inline void leave() { LeaveCriticalSection(&m_section); }

	CRITICAL_SECTION m_section;
};


// Havok 2014.1 hkMinHeap.h
template <typename T>
class hkMinHeap
{
protected:
	hkArray<T> m_contents;
};

// Havok 2014.1 hkTask.h
__declspec(align(16)) class hkTask : public hkReferencedObject
{
public:
	virtual void process() = 0;
};

// Havok 2014.1 hkTaskGraph.h
struct hkTaskGraph
{
	struct TaskIdDiscriminant {};
	typedef hkHandle<hkUint16, 0xFFFF, TaskIdDiscriminant> TaskId;
};

// Havok 2014.1 hkTaskScheduler.h
class hkTaskScheduler
{
public:
	~hkTaskScheduler();

	typedef hkTaskGraph::TaskId TaskId;
	typedef hkUint8 Multiplicity;

	__forceinline hkTask* getTask(TaskId taskId) const
	{
		return m_taskInfos[taskId.value()].m_task;
	}

protected:
	struct TaskInfo
	{
		hkTask* m_task;
		int m_firstChildIndex;
		TaskId::Type m_numUnfinishedParents;
		TaskId::Type m_numChildren;
		Multiplicity m_reaminingMultiplicity;
	};

	hkArray<TaskInfo> m_taskInfos;
	hkArray<TaskId> m_children;
	hkArray<TaskId> m_availableTasks;
	int m_nextTask;
	int m_numAvailableTasks;
	hkUint32 m_numUnfinishedTasks;
};

// Havok 2014.1 hkFreeListArray.h
template <typename VALUE_TYPE>
struct hkFreeListArrayElement
{
	VALUE_TYPE m_pod;
};

template <typename VALUE_TYPE, typename INDEX_TYPE, int GROWTH, typename OPERATIONS>
struct hkFreeListArray
{
	typedef hkFreeListArray<VALUE_TYPE, INDEX_TYPE, GROWTH, OPERATIONS> ThisType;
	typedef hkFreeListArrayElement<VALUE_TYPE> ElementAsPod;

	__forceinline void release(INDEX_TYPE index);

	__forceinline VALUE_TYPE& operator[](INDEX_TYPE index)
	{
		return const_cast<VALUE_TYPE&>(const_cast<const ThisType&>(*this).operator[](index));
	}

	__forceinline const VALUE_TYPE& operator[](INDEX_TYPE index) const
	{
		return (const VALUE_TYPE&) m_elements[index.value()];
	}

protected:
	hkArray<ElementAsPod> m_elements;
	hkInt32 m_firstFree;
};

// Havok 2014.1 hkTaskQueue.h
class hkTaskQueue : public hkReferencedObject
{
public:
	struct GraphIdDiscriminant {};
	typedef hkHandle<hkUint8, 0xFF, GraphIdDiscriminant> GraphId;
	typedef hkUint8 Priority;

	enum { MAX_GRAPHS = 8 };

	enum WaitingMode
	{
		WAIT_UNTIL_ALL_TASKS_FINISHED,
		WAIT_UNTIL_NO_TASKS_REMAIN,
		WAIT_UNTIL_QUEUE_CLOSED,
		DONT_WAIT
	};

	struct PrioritizedTask
	{
		hkUint32 m_priorityAndTaskId;
		GraphId m_graphId;
		hkTaskScheduler::Multiplicity m_reaminingMultiplicity;
	};

	void removeGraph(GraphId graphId);

protected:
	struct GraphInfo
	{
		struct FreeListArrayOperations
		{
			__forceinline static void setEmpty(GraphInfo& graphInfo, hkUint32 next);
		};

		hkTaskScheduler m_scheduler;
		int m_numRemainingTasks;
		Priority m_priority;
		WaitingMode m_ownerWaitingMode;
		hkBool m_isEmpty;
		hkDebugOnlyMember<int> m_ownerThreadId;
	};

	typedef hkFreeListArray<GraphInfo, GraphId, MAX_GRAPHS, GraphInfo::FreeListArrayOperations> FreeListArray;

	FreeListArray m_graphInfos;
	hkSemaphore m_graphSignals[MAX_GRAPHS];
	hkMinHeap<PrioritizedTask> m_queue;
	hkMinHeap<PrioritizedTask> m_queueSpu;
	hkCriticalSection m_queueLock;
};

// Havok 2014.1 hkFreeListArray.inl
template <typename VALUE_TYPE, typename INDEX_TYPE, int GROWTH, typename OPERATIONS>
__forceinline void hkFreeListArray<VALUE_TYPE, INDEX_TYPE, GROWTH, OPERATIONS>::release(INDEX_TYPE index)
{
	VALUE_TYPE& element = operator[](index);
	element.~VALUE_TYPE();
	OPERATIONS::setEmpty(element, m_firstFree);
	m_firstFree = index.value();
}

// Havok 2014.1 hkTaskQueue.inl (the game build also stores the next free index, read back by getNext)
__forceinline void hkTaskQueue::GraphInfo::FreeListArrayOperations::setEmpty(hkTaskQueue::GraphInfo& graphInfo, hkUint32 next)
{
	*((hkUint32*) &graphInfo) = next;
	graphInfo.m_isEmpty = true;
}

// src: PC_PDB_2019 0x1417620e0
void hkTaskQueue::removeGraph(GraphId graphId)
{
	m_queueLock.enter();
	m_graphInfos.release(graphId);
	m_queueLock.leave();
}
}   // namespace ns_hkTaskQueue_removeGraph

// @f4 0x141762160  Havok/common/base/thread/task/hkTaskQueue.cpp:591
namespace ns_hkTaskQueue_processTasks {

// src: PC_PDB_2019 (hkTaskQueue, fields this function uses)
class hkTaskQueue
{
public:
    enum WaitingMode
    {
        WAIT_UNTIL_QUEUE_CLOSED = 0,
        DONT_WAIT = 1
    };

    enum GetNextTaskResult
    {
        TASK_OBTAINED = 0,
        NO_TASK_AVAILABLE = 1,
        QUEUE_CLOSED = 2
    };

    // src: Havok (task handle: index in its graph and the graph slot)
    struct TaskId
    {
        TaskId() : m_taskIndex(0), m_graphId(0), m_flags(0) {}

        uint32_t m_taskIndex;   // 00
        uint8_t m_graphId;      // 04
        uint8_t m_flags;        // 05
    };

    // src: Havok (one entry per task of a graph)
    struct TaskInfo
    {
        hkTask* m_task;        // 00
        void* m_dependents;    // 08
        int m_numDependents;   // 10
        int m_flags;           // 14
    };

    // src: Havok (per graph data, 0x58 bytes)
    struct GraphInfo
    {
        TaskInfo* m_tasks;           // 00
        char m_graphState[0x50];     // 08 not used here
    };

    void processTasks(WaitingMode waitingMode);
    // hkTaskQueue::finishTaskAndGetNextForSpu
    GetNextTaskResult hkTaskQueue_finishTaskAndGetNext(TaskId* nextTaskId, WaitingMode waitingMode, const TaskId* finishedTaskId);

    hkTask* getTask(const TaskId& taskId)
    {
        hkTask* task = m_graphInfos[taskId.m_graphId].m_tasks[(uint16_t)taskId.m_taskIndex].m_task;
        return task ? task : &m_emptyTask;
    }

    void* m_vtable;                  // 00 hkReferencedObject
    uint32_t m_memSizeAndRefCount;   // 08
    GraphInfo* m_graphInfos;         // 10 hkFreeListArray elements
    char m_queueState[0x98];         // 18 not used here
    hkTask m_emptyTask;              // b0
};

// src: PC_PDB_2019 0x141762160
void hkTaskQueue::processTasks(WaitingMode waitingMode)
{
    TaskId prioritizedTask;
    GetNextTaskResult result = hkTaskQueue_finishTaskAndGetNext(&prioritizedTask, waitingMode, 0);
    while (result == TASK_OBTAINED) {
        getTask(prioritizedTask)->process();
        result = hkTaskQueue_finishTaskAndGetNext(&prioritizedTask, waitingMode, &prioritizedTask);
    }
}
}   // namespace ns_hkTaskQueue_processTasks

// @f4 0x141762200  Havok/common/base/thread/task/hkTaskQueue.cpp:603
namespace ns_hkTaskQueue_processGraph {
// winnt.h (Windows SDK)
struct _RTL_CRITICAL_SECTION_DEBUG;
typedef struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
} CRITICAL_SECTION;

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
public:
	CRITICAL_SECTION m_section;
};


// Havok 2014.1 hkMinHeap.h
template <typename T>
class hkMinHeap
{
protected:
	hkArray<T> m_contents;
};

// Havok 2014.1 hkTask.h
__declspec(align(16)) class hkTask : public hkReferencedObject
{
public:
	virtual void process() = 0;
};

// Havok 2014.1 hkTaskGraph.h
struct hkTaskGraph
{
	struct TaskIdDiscriminant {};
	typedef hkHandle<hkUint16, 0xFFFF, TaskIdDiscriminant> TaskId;
};

// Havok 2014.1 hkTaskScheduler.h
class hkTaskScheduler
{
public:
	typedef hkTaskGraph::TaskId TaskId;
	typedef hkUint8 Multiplicity;

	__forceinline hkTask* getTask(TaskId taskId) const
	{
		return m_taskInfos[taskId.value()].m_task;
	}

protected:
	struct TaskInfo
	{
		hkTask* m_task;
		int m_firstChildIndex;
		TaskId::Type m_numUnfinishedParents;
		TaskId::Type m_numChildren;
		Multiplicity m_reaminingMultiplicity;
	};

	hkArray<TaskInfo> m_taskInfos;
	hkArray<TaskId> m_children;
	hkArray<TaskId> m_availableTasks;
	int m_nextTask;
	int m_numAvailableTasks;
	hkUint32 m_numUnfinishedTasks;
};

// Havok 2014.1 hkFreeListArray.h
template <typename VALUE_TYPE>
struct hkFreeListArrayElement
{
	VALUE_TYPE m_pod;
};

template <typename VALUE_TYPE, typename INDEX_TYPE, int GROWTH, typename OPERATIONS>
struct hkFreeListArray
{
	typedef hkFreeListArray<VALUE_TYPE, INDEX_TYPE, GROWTH, OPERATIONS> ThisType;
	typedef hkFreeListArrayElement<VALUE_TYPE> ElementAsPod;

	__forceinline const VALUE_TYPE& operator[](INDEX_TYPE index) const
	{
		return (const VALUE_TYPE&) m_elements[index.value()];
	}

protected:
	hkArray<ElementAsPod> m_elements;
	hkInt32 m_firstFree;
};

// Havok 2014.1 hkTaskQueue.h
class hkTaskQueue : public hkReferencedObject
{
public:
	struct GraphIdDiscriminant {};
	typedef hkHandle<hkUint8, 0xFF, GraphIdDiscriminant> GraphId;
	typedef hkTaskGraph::TaskId TaskId;
	typedef hkTaskScheduler::Multiplicity Multiplicity;
	typedef hkUint8 Priority;

	enum { MAX_GRAPHS = 8 };

	enum WaitingMode
	{
		WAIT_UNTIL_ALL_TASKS_FINISHED,
		WAIT_UNTIL_NO_TASKS_REMAIN,
		WAIT_UNTIL_QUEUE_CLOSED,
		DONT_WAIT
	};

	enum GetNextTaskResult
	{
		TASK_OBTAINED,
		NO_TASK_AVAILABLE,
		GRAPH_FINISHED,
		QUEUE_CLOSED
	};

	struct PrioritizedTask
	{
		PrioritizedTask() : m_priorityAndTaskId(0), m_graphId(0), m_reaminingMultiplicity(0) {}

		__forceinline TaskId getTaskId() const { return TaskId(m_priorityAndTaskId & 0xFFFF); }

		hkUint32 m_priorityAndTaskId;
		GraphId m_graphId;
		Multiplicity m_reaminingMultiplicity;
	};

	void processGraph(GraphId graphId, WaitingMode waitingMode);

	__forceinline hkTask* getTask(const PrioritizedTask& prioritizedTask) const;

	GetNextTaskResult finishTaskAndGetNextInGraph(
		PrioritizedTask* nextTask, WaitingMode waitingMode, GraphId graphId, const PrioritizedTask* finishedTask = 0);

protected:
	struct GraphInfo
	{
		struct FreeListArrayOperations
		{
		};

		hkTaskScheduler m_scheduler;
		int m_numRemainingTasks;
		Priority m_priority;
		WaitingMode m_ownerWaitingMode;
		hkBool m_isEmpty;
		hkDebugOnlyMember<int> m_ownerThreadId;
	};

	typedef hkFreeListArray<GraphInfo, GraphId, MAX_GRAPHS, GraphInfo::FreeListArrayOperations> FreeListArray;

	class EmptyTask : public hkTask
	{
	public:
		virtual void process() {}
	};

	FreeListArray m_graphInfos;
	hkSemaphore m_graphSignals[MAX_GRAPHS];
	hkMinHeap<PrioritizedTask> m_queue;
	hkMinHeap<PrioritizedTask> m_queueSpu;
	hkCriticalSection m_queueLock;
	EmptyTask m_emptyTask;
};

// Havok 2014.1 hkTaskQueue.inl
__forceinline hkTask* hkTaskQueue::getTask(const hkTaskQueue::PrioritizedTask& prioritizedTask) const
{
	hkTask* task = m_graphInfos[prioritizedTask.m_graphId].m_scheduler.getTask(prioritizedTask.getTaskId());
	return task ? task : (hkTask*) &m_emptyTask;
}

// src: PC_PDB_2019 0x141762200
void hkTaskQueue::processGraph(GraphId graphId, WaitingMode waitingMode)
{
	PrioritizedTask prioritizedTask;
	GetNextTaskResult result = finishTaskAndGetNextInGraph(&prioritizedTask, waitingMode, graphId);
	while (result == TASK_OBTAINED)
	{
		getTask(prioritizedTask)->process();
		result = finishTaskAndGetNextInGraph(&prioritizedTask, waitingMode, graphId, &prioritizedTask);
	}
}
}   // namespace ns_hkTaskQueue_processGraph

// @f4 0x1417622b0  Havok/common/base/thread/task/hkTaskQueue.cpp:641
namespace ns_hkTaskQueue_close {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);


struct GraphInfo
{
    char pad00[0x48];
    int state;          // 0x48
    bool hasWaiter;     // 0x4c
    char pad4d[0x58 - 0x4d];
};

struct GraphList
{
    GraphInfo* m_elements;
    char pad[0x10];
    GraphInfo& operator[](unsigned char id) { return m_elements[id]; }
};

struct hkCriticalSection
{
    char data[0x28];
};

class hkTaskQueue
{
public:
    // src: PC_PDB_2019 0x1417622b0
    void close();

    virtual void v0();
    char pad08[0x10 - 0x8];
    GraphList m_graphInfos;                 // 0x10
    hkSemaphore m_graphSignals[8];          // 0x28
    char pad68[0x88 - 0x68];
    hkCriticalSection m_queueLock;          // 0x88
    char padB0[0xc0 - 0xb0];
    int m_numThreadsWaiting;                // 0xc0
    int pad_c4;
    hkSemaphore m_taskAvailableSignal;      // 0xc8
    hkSemaphore m_taskAvailableSignalSpu;   // 0xd0
    bool m_isWaitingSpu;                    // 0xd8
    bool m_isQueueOpen;                     // 0xd9
};

void hkTaskQueue::close()
{
    EnterCriticalSection(&m_queueLock);
    if (m_isQueueOpen)
    {
        m_isQueueOpen = false;
        for (int i = 0; i < 8; i++)
        {
            unsigned char id = (unsigned char)i;
            if (!m_graphInfos[id].hasWaiter && m_graphInfos[id].state != 3)
            {
                m_graphInfos[id].state = 3;
                m_graphSignals[i].release(1);
            }
        }
        int waiting = m_numThreadsWaiting;
        if (waiting)
        {
            m_numThreadsWaiting = 0;
            m_taskAvailableSignal.release(waiting);
        }
        if (m_isWaitingSpu)
        {
            m_isWaitingSpu = false;
            m_taskAvailableSignalSpu.release(1);
        }
    }
    LeaveCriticalSection(&m_queueLock);
}
}   // namespace ns_hkTaskQueue_close

// @f4 0x1417623a0  Havok/common/base/thread/task/hkTaskQueue.cpp:545
namespace ns_hkTaskQueue_activateTask {
struct _RTL_CRITICAL_SECTION { void* DebugInfo; long LockCount; long RecursionCount; void* OwningThread; void* LockSemaphore; uint64_t SpinCount; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* cs);
class hkCriticalSection {
public:
    void enter() { EnterCriticalSection(&m_section); }
    void leave() { LeaveCriticalSection(&m_section); }
    _RTL_CRITICAL_SECTION m_section;
};
class hkTaskGraph { public: struct TaskIdDiscriminant {}; typedef hkHandle<unsigned short, 0xffff, TaskIdDiscriminant> TaskId; };
class hkTaskScheduler {
public:
    void activateTask(hkTaskGraph::TaskId taskId, hkTask* task);
    uint64_t m_taskInfos_m_data;
    uint64_t unk08;
    uint64_t m_children_m_data;
    uint64_t unk18;
    uint64_t m_availableTasks_m_data;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};
class hkTaskQueue {
public:
    struct GraphIdDiscriminant {};
    typedef hkHandle<unsigned char, 255, GraphIdDiscriminant> GraphId;
    void activateTask(GraphId graphId, hkTaskGraph::TaskId taskId, hkTask* task);
    uint64_t unk00;
    uint64_t unk08;
    hkTaskScheduler* m_graphs;   // 10 (hkArray data)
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
    uint64_t m_queue_m_contents_m_data;
    uint64_t unk70;
    uint64_t m_queueSpu_m_contents_m_data;
    uint64_t unk80;
    hkCriticalSection m_lock;    // 88
};

// src: PC_PDB_2019 0x1417623a0
void hkTaskQueue::activateTask(GraphId graphId, hkTaskGraph::TaskId taskId, hkTask* task) {
    m_lock.enter();
    m_graphs[graphId.value()].activateTask(taskId, task);
    m_lock.leave();
}
}   // namespace ns_hkTaskQueue_activateTask

// @f4 0x141762410  Havok/common/base/thread/task/hkTaskQueue.cpp:617
namespace ns_hkTaskQueue_finishTaskAndGetNext {
class hkTaskQueue;
struct hkHandle
{
    unsigned char value;
};

int hkTaskQueueEx_finishTaskAndGetNextImpl_0(void* pThis, void* nextTask, int waitingMode, hkHandle handle, const void* finishedTask);

int hkTaskQueue_finishTaskAndGetNext(hkTaskQueue* pThis, void* nextTask, int waitingMode, const void* finishedTask)
{
    hkHandle handle;
    handle.value = 0xFF;
    return hkTaskQueueEx_finishTaskAndGetNextImpl_0(pThis, nextTask, waitingMode, handle, finishedTask);
}
}   // namespace ns_hkTaskQueue_finishTaskAndGetNext

// @f4 0x141762430  Havok/common/base/thread/task/hkTaskQueue.cpp:625
namespace ns_hkTaskQueue_finishTaskAndGetNextInGraph {
// src: PC_PDB_2019 0x141762430


class hkTaskQueue
{
public:
    enum GetNextTaskResult
    {
        RESULT_NONE = 0,
        RESULT_MORE = 1
    };

    enum WaitingMode
    {
        WAIT_NONE = 0,
        WAIT_SOME = 1
    };

    struct GraphIdDiscriminant
    {
    };

    struct PrioritizedTask
    {
        uint8_t m_reserved[8];
    };

    GetNextTaskResult finishTaskAndGetNextInGraph(PrioritizedTask* nextTask, WaitingMode waitingMode,
                                                 hkHandle<unsigned char, 255, GraphIdDiscriminant> graphId,
                                                 PrioritizedTask const* finishedTask);
};

// The queue's implementation layer, which holds the templated graph walk.
class hkTaskQueueEx : public hkTaskQueue
{
public:
    template <int N>
    hkTaskQueue::GetNextTaskResult finishTaskAndGetNextImpl(
        hkTaskQueue::PrioritizedTask* nextTask, hkTaskQueue::WaitingMode waitingMode,
        hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> graphId,
        hkTaskQueue::PrioritizedTask const* finishedTask);
};

// src: PC_PDB_2019 0x141762430
hkTaskQueue::GetNextTaskResult hkTaskQueue::finishTaskAndGetNextInGraph(
    PrioritizedTask* nextTask, WaitingMode waitingMode,
    hkHandle<unsigned char, 255, GraphIdDiscriminant> graphId, PrioritizedTask const* finishedTask)
{
    return static_cast<hkTaskQueueEx*>(this)->finishTaskAndGetNextImpl<1>(nextTask, waitingMode, graphId,
                                                                         finishedTask);
}
}   // namespace ns_hkTaskQueue_finishTaskAndGetNextInGraph

// @f4 0x141762450  Havok/common/base/thread/task/hkTaskQueue.cpp:633
namespace ns_hkTaskQueue_finishTaskAndGetNextForSpu {
class hkTaskQueue
{
public:
    enum GetNextTaskResult : int;
    enum WaitingMode : int;

    struct PrioritizedTask;

    GetNextTaskResult finishTaskAndGetNextForSpu(PrioritizedTask* nextTask, WaitingMode waitingMode,
                                                 const PrioritizedTask* finishedTask);
};

// The queue's finish entry (no name in the shared symbol map).
hkTaskQueue::GetNextTaskResult hkTaskQueueEx_finishTaskAndGetNextImpl_2(hkTaskQueue* pQueue, hkTaskQueue::PrioritizedTask* nextTask,
                                             hkTaskQueue::WaitingMode waitingMode, unsigned char graphId,
                                             const hkTaskQueue::PrioritizedTask* finishedTask);

// src: PC_PDB_2019 0x141762450
hkTaskQueue::GetNextTaskResult hkTaskQueue::finishTaskAndGetNextForSpu(
    hkTaskQueue::PrioritizedTask* nextTask, hkTaskQueue::WaitingMode waitingMode,
    const hkTaskQueue::PrioritizedTask* finishedTask)
{
    return hkTaskQueueEx_finishTaskAndGetNextImpl_2(this, nextTask, waitingMode, 0xff, finishedTask);
}
}   // namespace ns_hkTaskQueue_finishTaskAndGetNextForSpu

// @f4 0x141762470  Havok/common/base/thread/task/hkTaskQueue.cpp:553
namespace ns_hkTaskQueue_finishTask {
struct PrioritizedTask;
struct hkTaskQueue;
struct Object3;

struct PrioritizedTask
{
    unsigned short m0;
    uint8_t pad2[0x2];
    unsigned char m4;
};

struct hkTaskQueue
{
    uint8_t pad0[0x10];
    void* m_graphInfos_m_elements_m_data;
    uint8_t pad18[0x10];
    unsigned char m28;
    uint8_t pad29[0x5f];
    unsigned char m88;
    void finishTask(PrioritizedTask* apArg2);
};

struct Object3
{
    uint8_t pad0[0x48];
    int m48;
};

extern void* imp_EnterCriticalSection;
extern void* imp_LeaveCriticalSection;
void hkTaskQueueEx_addAvailableTasksInGraph(void*, unsigned char, int);
uint32_t hkTaskScheduler_finishTask(void*, uint16_t);
void hkSemaphore_release_hkWin32Semaphore(void*, int);

void hkTaskQueue::finishTask(PrioritizedTask* finishedTask)
{
    unsigned char graphId = finishedTask->m4;
    uint16_t taskId = finishedTask->m0;
    Object3* task = (Object3*)((uint8_t*)m_graphInfos_m_elements_m_data + ((uint64_t)graphId * 0x58));
    ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&m88);
    if (hkTaskScheduler_finishTask(task, taskId) != 0)
    {
        if (task->m48 == 3)
        {
            ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&m88);
            return;
        }
        task->m48 = 3;
        hkSemaphore_release_hkWin32Semaphore((uint8_t*)&m28 + ((uint64_t)finishedTask->m4) * 8, 1);
    }
    else
    {
        hkTaskQueueEx_addAvailableTasksInGraph(this, finishedTask->m4, 0);
    }
    ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&m88);
}
}   // namespace ns_hkTaskQueue_finishTask

// @f4 0x141762520  Havok/common/base/thread/task/hkTaskQueue.cpp:30
namespace ns_hkTaskQueueEx_addAvailableTasksInGraph {
namespace hkTaskQueue
{
enum LockMode
{
    LOCKMODE_NONE = 0,
    LOCKMODE_LOCK = 1
};

struct GraphIdDiscriminant
{
};

struct PrioritizedTask
{
    uint32_t task;
    uint8_t graphId;
    uint8_t priority;
};
}

class hkSemaphore
{
public:
    void release(int count);
};

class hkTaskGraph
{
public:
    uint64_t pad00[6];
    uint32_t pad30;
    int32_t taskCount;
    uint32_t pad38;
    uint32_t pad3c;
    uint32_t pad40;
    uint8_t graphByte;
    uint8_t pad45;
    uint16_t pad46;
    uint32_t state;
    uint64_t pad50;
};

class hkMinHeap
{
public:
    uint64_t pad00[13];
};

class hkTaskQueueBase
{
public:
    uint64_t pad00[2];
    hkTaskGraph* graphs;
    uint64_t pad18[10];
    hkMinHeap heap;
    CRITICAL_SECTION criticalSection;
    uint64_t padB0[2];
    int32_t availableCount;
    uint32_t padC4;
    hkSemaphore completionSemaphore;
    hkSemaphore graphSemaphores[13];
};

class hkTaskQueueEx : public hkTaskQueueBase
{
public:
    void addAvailableTasksInGraph(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> graphId, hkTaskQueue::LockMode lockMode);
};

uint32_t hkTaskScheduler_getNextTask(hkTaskGraph* graph);
void hkMinHeap_addEntry(hkMinHeap* heap, const hkTaskQueue::PrioritizedTask& task);

// src: PC_PDB_2019 0x141762520
void hkTaskQueueEx::addAvailableTasksInGraph(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> graphId, hkTaskQueue::LockMode lockMode)
{
    hkTaskGraph* graph = graphs + graphId.m_value;
    int32_t taskCount = graph->taskCount;
    if (taskCount == 0)
        return;

    if (lockMode == hkTaskQueue::LOCKMODE_LOCK)
        EnterCriticalSection((CRITICAL_SECTION*)((uint8_t*)this + 0x88));

    int32_t released = 0;
    int32_t prioritySum = 0;

    hkTaskQueue::PrioritizedTask prioritizedTask;
    prioritizedTask.graphId = graphId.m_value;
    prioritizedTask.task = 0;
    prioritizedTask.priority = 0;
    for (int32_t i = 0; i < taskCount; i++)
    {
        uint32_t nextTask = hkTaskScheduler_getNextTask(graph);
        uint32_t packed = ((uint32_t)graph->graphByte << 16) | (uint16_t)nextTask;
        uint8_t priority = (uint8_t)(nextTask >> 16);
        prioritizedTask.priority = priority;
        prioritizedTask.task = packed;
        prioritySum += priority;
        hkMinHeap_addEntry((hkMinHeap*)((uint8_t*)this + 0x68), prioritizedTask);
    }

    bool graphReleased = false;
    if (prioritySum != 0)
    {
        if (graph->state != 3)
        {
            graph->state = 3;
            graphReleased = true;
            prioritySum--;
        }
        if (prioritySum != 0)
        {
            int32_t available = *(int32_t*)((uint8_t*)this + 0xc0);
            if (available != 0)
            {
                released = prioritySum;
                if (available < released)
                    released = available;
                *(int32_t*)((uint8_t*)this + 0xc0) = available - released;
            }
        }
    }

    if (lockMode == hkTaskQueue::LOCKMODE_LOCK)
        LeaveCriticalSection((CRITICAL_SECTION*)((uint8_t*)this + 0x88));

    if (graphReleased)
        ((hkSemaphore*)((uint8_t*)this + 8 * ((uint64_t)graphId.m_value + 5)))->release(1);

    if (released != 0)
        ((hkSemaphore*)((uint8_t*)this + 0xc8))->release(released);
}
}   // namespace ns_hkTaskQueueEx_addAvailableTasksInGraph

// @f4 0x141762ae0  Havok/common/base/thread/task/hkTaskQueue.cpp:150
namespace ns_hkTaskQueueEx_finishTaskAndGetNextImpl_2 {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void *);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
}
extern unsigned long hkMonitorStream_m_instance;
struct TaskTimerCommand {
  const char *command;
  unsigned time0, time1;
};
struct hkMonitorStream {
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;
  void record(const char *text) {
    TaskTimerCommand *command = reinterpret_cast<TaskTimerCommand *>(m_end);
    if (m_end < m_capacityMinus16) {
      command->command = text;
      command->time0 = (unsigned)__rdtsc();
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};
extern void hkSemaphore_acquire_hkWin32Semaphore(hkSemaphore *);
class hkTaskGraph {
public:
  struct TaskIdDiscriminant;
  typedef hkHandle<unsigned short, 65535, TaskIdDiscriminant> TaskId;
};
class hkTaskScheduler {
public:
  struct SchedulerArray {
    void *m_data;
    int m_size, m_capacityAndFlags;
  };
  SchedulerArray m_taskInfos, m_children, m_availableTasks;
  int m_nextTask, m_numAvailableTasks, m_numUnfinishedTasks;
  unsigned finishTask(hkTaskGraph::TaskId);
  unsigned getNextTask();
};
class hkTaskQueue : public hkReferencedObject {
public:
  enum WaitingMode { Wait, WaitForAll, WaitForGraph, NoWait };
  enum GetNextTaskResult { TaskAvailable, NoTask, GraphFinished, QueueClosed };
  struct GraphIdDiscriminant;
  typedef hkHandle<unsigned char, 255, GraphIdDiscriminant> GraphId;
  struct PrioritizedTask {
    unsigned m_priorityAndTaskId;
    GraphId m_graphId;
    unsigned char m_reaminingMultiplicity;
  };
  struct GraphInfo {
    hkTaskScheduler m_scheduler;
    int m_numRemainingTasks;
    unsigned char m_priority;
    WaitingMode m_ownerWaitingMode;
    bool m_isEmpty;
    unsigned __int64 m_ownerThreadId;
  };
  struct TaskHeap {
    PrioritizedTask *data;
    int size, capacity;
  };
  GraphInfo *m_graphInfos;
  char graphFreeList[16];
  hkSemaphore m_graphSignals[8];
  TaskHeap m_queue, m_queueSpu;
  char m_queueLock[40], m_emptyTask[16];
  int m_numThreadsWaiting, m_numRemainingTasks;
  hkSemaphore m_taskAvailableSignal, m_taskAvailableSignalSpu;
  bool m_isWaitingSpu, m_isQueueOpen, m_signalWhenNoTasksRemaining;
};
extern void hkMinHeap_addEntry(void *, const hkTaskQueue::PrioritizedTask &);
extern void hkMinHeap_removeEntry(void *, int);
class hkTaskQueueEx : public hkTaskQueue {
public:
  template <int mode>
  GetNextTaskResult finishTaskAndGetNextImpl(PrioritizedTask *, WaitingMode,
                                             GraphId, const PrioritizedTask *);
};
// src: PC_PDB_2019 0x141762ae0
template <>
hkTaskQueue::GetNextTaskResult hkTaskQueueEx::finishTaskAndGetNextImpl<2>(
    PrioritizedTask *nextTask, WaitingMode waitingMode, GraphId groupId,
    const PrioritizedTask *finishedTask) {
  hkMonitorStream *monitor =
      static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  monitor->record("TtFinishTaskAndGetNext");
  int releaseCount = 0;
  bool wakeSpu = false;
  GetNextTaskResult result = TaskAvailable;
  if (finishedTask) {
    GraphId graphId = finishedTask->m_graphId;
    hkTaskGraph::TaskId taskId(finishedTask->m_priorityAndTaskId & 0xffff);
    GraphInfo &graph = m_graphInfos[graphId.value()];
    EnterCriticalSection(m_queueLock);
    if (!graph.m_scheduler.finishTask(taskId)) {
      int num = graph.m_scheduler.m_numAvailableTasks;
      if (num) {
        int total = 0;
        PrioritizedTask prioritizedTask;
        prioritizedTask.m_priorityAndTaskId = 0;
        prioritizedTask.m_graphId = graphId;
        prioritizedTask.m_reaminingMultiplicity = 0;
        for (int i = 0; i < num; ++i) {
          unsigned packed = graph.m_scheduler.getNextTask();
          prioritizedTask.m_priorityAndTaskId =
              (unsigned(graph.m_priority) << 16) | (packed & 65535);
          prioritizedTask.m_reaminingMultiplicity =
              static_cast<unsigned char>(packed >> 16);
          total += prioritizedTask.m_reaminingMultiplicity;
          hkMinHeap_addEntry(&m_queue, prioritizedTask);
        }
        if (graph.m_ownerWaitingMode != NoWait &&
            total >= 1) {
          graph.m_ownerWaitingMode = NoWait;
          m_graphSignals[graphId.value()].release(1);
          --total;
        }
        if (m_numThreadsWaiting) {
          releaseCount = total;
          if (m_numThreadsWaiting < releaseCount)
            releaseCount = m_numThreadsWaiting;
          m_numThreadsWaiting -= releaseCount;
        }
      }
    } else {
      if (graph.m_ownerWaitingMode != NoWait) {
        graph.m_ownerWaitingMode = NoWait;
        m_graphSignals[graphId.value()].release(1);
      }
    }
  } else
    EnterCriticalSection(m_queueLock);
  for (;;) {
    if (waitingMode == WaitForAll && !m_numRemainingTasks) {
      result = NoTask;
      break;
    }
    if (m_queueSpu.size) {
      PrioritizedTask &top = m_queueSpu.data[0];
      *nextTask = top;
      {
        --m_numRemainingTasks;
        --m_graphInfos[top.m_graphId.value()].m_numRemainingTasks;
        hkMinHeap_removeEntry(&m_queueSpu, 0);
      }
      GraphId id = nextTask->m_graphId;
      GraphInfo &graph = m_graphInfos[id.value()];
      if (!graph.m_numRemainingTasks &&
          graph.m_ownerWaitingMode == WaitForAll) {
        graph.m_ownerWaitingMode = NoWait;
        m_graphSignals[id.value()].release(1);
      }
      if (!m_numRemainingTasks && m_signalWhenNoTasksRemaining) {
        releaseCount += m_numThreadsWaiting;
        m_numThreadsWaiting = 0;
        m_signalWhenNoTasksRemaining = false;
        if (m_isWaitingSpu) {
          m_isWaitingSpu = false;
          wakeSpu = true;
        }
      }
      break;
    }
    if (!m_isQueueOpen) {
      result = QueueClosed;
      break;
    }
    if (waitingMode == NoWait) {
      result = NoTask;
      break;
    }
    if (waitingMode == WaitForAll)
      m_signalWhenNoTasksRemaining = true;
    m_isWaitingSpu = true;
    LeaveCriticalSection(m_queueLock);
    hkSemaphore_acquire_hkWin32Semaphore(&m_taskAvailableSignalSpu);
    EnterCriticalSection(m_queueLock);
  }
  LeaveCriticalSection(m_queueLock);
  if (releaseCount)
    m_taskAvailableSignal.release(releaseCount);
  if (wakeSpu)
    m_taskAvailableSignalSpu.release(1);
  monitor->record("Et");
  return result;
}
}   // namespace ns_hkTaskQueueEx_finishTaskAndGetNextImpl_2

// @f4 0x1417633b0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkTaskQueue {
// src: PC_PDB_2019 0x1417633b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct Elem
{
	char m_pad[88];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1417633b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_hkTaskQueue

// @f4 0x141763410  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkTaskGraph {
// src: PC_PDB_2019 0x141763410
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class Unnamed;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141763410
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141763410
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Unnamed, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_hkTaskGraph

// @f4 0x141763470  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkTaskQueue_PrioritizedTask_hkContainerHeapAllocator_dtor {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator of Havok's containers: the heap allocator.
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
    void bufFree(void* p, int numBytes) { get().bufFree(p, numBytes); }
};


template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray()
    {
        this->clear();
        if ((this->m_capacityAndFlags & this->DONT_DEALLOCATE_FLAG) == 0)
            Allocator().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = this->DONT_DEALLOCATE_FLAG;
    }
};

class hkTaskQueue {
public:
    struct PrioritizedTask {
        void* task;
    };
};

// src: PC_PDB_2019 0x141763470
template hkArray<hkTaskQueue::PrioritizedTask, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkTaskQueue_PrioritizedTask_hkContainerHeapAllocator_dtor

// @f4 0x1417634d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkTaskScheduler_TaskInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417634d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkTaskScheduler_TaskInfo_hkContainerHeapAllocator_dtor

// @f4 0x141763570  Havok/common/base/container/freelistarray/hkfreelistarray.inl:24
namespace ns_hkFreeListArray_dtor_hkTaskQueue {
// src: PC_PDB_2019 0x141763570

class hkMemoryAllocator {
public:
    virtual void Method0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, int size);
};

extern char hkContainerHeapAllocator_s_alloc[];
extern void hkTaskScheduler_dtor(void* element);

class FreeListElement {
public:
    char m_pad[0x4c];
    unsigned char m_flag;
    char m_rest[0x0b];
};

class ElementArray {
public:
    FreeListElement* m_data;
    int m_size;
    int m_capacityAndFlags;

    void ClearAndDeallocate();
};

inline void ElementArray::ClearAndDeallocate() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(m_data,
            (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(FreeListElement)));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

class FreeListArray {
public:
    ElementArray m_elements;
    int m_firstFree;
};

void hkFreeListArray_dtor_hkTaskQueue(FreeListArray* self) {
    for (int i = 0; i < self->m_elements.m_size; ++i) {
        FreeListElement* element = &self->m_elements.m_data[i];
        if (element->m_flag == 0)
            hkTaskScheduler_dtor(element);
    }
    self->m_elements.ClearAndDeallocate();
}
}   // namespace ns_hkFreeListArray_dtor_hkTaskQueue

// @f4 0x141763600
namespace ns_hkMinHeap_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141763600)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkMinHeap_dtor

// @f4 0x141763680
namespace ns_hkTaskQueue_dtor {
struct hkTaskQueue;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct Object3
{
    void* m0;
    int m8;
    uint32_t mc;
};

struct hkTaskQueue
{
    void* m0;
    uint8_t pad8[0x8];
    void* m_graphInfos_m_elements_m_data;
    int m_graphInfos_m_elements_m_size;
    int m_graphInfos_m_elements_m_capacityAndFlags;
    uint8_t pad20[0x48];
    unsigned char m68;
    uint8_t pad69[0x7];
    void* m70;
    void* m_queueSpu_m_contents_m_data;
    int m_queueSpu_m_contents_m_size;
    int m_queueSpu_m_contents_m_capacityAndFlags;
    bool m88;
    uint8_t pad89[0x27];
    void* mb0;
    uint8_t padb8[0x10];
    unsigned char mc8;
    void hkTaskQueue_dtor();
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

struct Object4
{
    uint8_t pad0[0x4c];
    unsigned char m4c;
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
void hkTaskScheduler_dtor(void* apArg1);
void hkSemaphore_dtor(void* apArg1);

static inline void deallocate(Object3* arr, int elemSize)
{
    int cap = arr->mc;
    if (cap >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(arr->m0, (cap & 0x3fffffff) * elemSize);
    }
    arr->m0 = 0;
    arr->mc = 0x80000000;
}

static inline void clearAndDeallocate(Object3* arr, int elemSize)
{
    int cap = arr->mc;
    arr->m8 = 0;
    if (cap >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(arr->m0, (cap & 0x3fffffff) * elemSize);
    }
    arr->m0 = 0;
    arr->mc = 0x80000000;
}

void hkTaskQueue::hkTaskQueue_dtor()
{
    hkTaskQueue* apArg1 = this;
    hkSemaphore_dtor((uint8_t*)apArg1 + 0xd0);
    hkSemaphore_dtor(&apArg1->mc8);
    void* vtbl = hkBaseObject_vftable;
    (&apArg1->mb0)[0] = vtbl;
    DeleteCriticalSection(&apArg1->m88);
    clearAndDeallocate((Object3*)&apArg1->m_queueSpu_m_contents_m_data, 8);
    Object3* rdi = (Object3*)((char*)apArg1 + 0x68);
    clearAndDeallocate(rdi, 8);
    int esi = 7;
    do
    {
        rdi = (Object3*)(((uint8_t*)rdi) - 8);
        hkSemaphore_dtor(rdi);
        --esi;
    } while (esi >= 0);
    for (int i = 0; i < apArg1->m_graphInfos_m_elements_m_size; ++i)
    {
        Object4* sub2 = (Object4*)((uint8_t*)apArg1->m_graphInfos_m_elements_m_data + (__int64)i * 0x58);
        if (!sub2->m4c)
        {
            hkTaskScheduler_dtor(sub2);
        }
    }
    apArg1->m_graphInfos_m_elements_m_size = 0;
    deallocate((Object3*)&apArg1->m_graphInfos_m_elements_m_data, 0x58);
    (&apArg1->m0)[0] = vtbl;
}
}   // namespace ns_hkTaskQueue_dtor

// @f4 0x1417637f0
namespace ns_hkTaskScheduler_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];


struct hkTaskSchedulerTaskInfo
{
    uint8_t data[24];
};

template <typename T>
struct hkTaskSchedulerArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkTaskSchedulerHandle
{
    uint16_t value;
};

class hkTaskScheduler
{
public:
    hkTaskSchedulerArray<hkTaskSchedulerTaskInfo> m_taskInfos;
    hkTaskSchedulerArray<hkTaskSchedulerHandle> m_children;
    hkTaskSchedulerArray<hkTaskSchedulerHandle> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    unsigned int m_numUnfinishedTasks;

    ~hkTaskScheduler();
};

// src: PC_PDB_2019 0x1417637f0
hkTaskScheduler::~hkTaskScheduler()
{
    m_availableTasks.clearAndDeallocate();
    m_children.clearAndDeallocate();
    m_taskInfos.clearAndDeallocate();
}
}   // namespace ns_hkTaskScheduler_dtor

// @f4 0x1417638b0  Havok/common/base/thread/task/hkTaskQueue.h:264
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTaskQueue_EmptyTask_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141763900  Havok/common/base/thread/task/hkTaskQueue.h:228
namespace ns_hkTaskQueue_GraphInfo_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkTaskQueue_GraphInfo_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x58));
  }
  return;
}
}   // namespace ns_hkTaskQueue_GraphInfo_operator_delete

// @f4 0x141763940  Havok/common/base/thread/task/hkTaskQueue.h:120
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTaskQueue_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141763a70
namespace ns_hkTaskQueue_EmptyTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTaskQueue_EmptyTask_scalar_deleting_dtor

// @f4 0x141763ad0
namespace ns_hkTaskQueue_GraphInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkTaskScheduler_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkTaskScheduler_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace ns_hkTaskQueue_GraphInfo_scalar_deleting_dtor

// @f4 0x141763b20
namespace ns_hkTaskQueue_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkTaskQueue_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkTaskQueue_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTaskQueue_scalar_deleting_dtor

// @f4 0x141763b80  Havok/common/base/container/freelistarray/hkfreelistarray.inl:71
namespace ns_hkFreeListArray_clear_hkTaskQueue_GraphInfo_hkHandle_hkTaskQueue {
struct Item {
    uint8_t unk00[0x4c];
    uint8_t flag;
    uint8_t unk4d[0x0b];
};

struct Container {
    Item* items;
    int count;
};

void hkTaskScheduler_dtor(Item* item);

void hkFreeListArray_clear_hkTrait(Container* container)
{
    int i = 0;
    if (container->count > 0) {
        do {
            Item* item = &container->items[i];
            if (item->flag == 0)
                hkTaskScheduler_dtor(item);
            ++i;
        } while (i < container->count);
    }
    container->count = 0;
}
}   // namespace ns_hkFreeListArray_clear_hkTaskQueue_GraphInfo_hkHandle_hkTaskQueue

// @f4 0x141763bf0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkTaskQueue {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

struct Object2 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_hkTaskQueue(Object2* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x58;
        alloc->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkTaskQueue

// @f4 0x141763c50  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkTaskGraph {
// src: PC_PDB_2019 0x141763c50
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

struct StandIn
{
	unsigned short m_value;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141763c50
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<StandIn>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkTaskGraph

// @f4 0x141763cb0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkTaskQueue_PrioritizedTask_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkTaskQueue_PrioritizedTask_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkTaskQueue_PrioritizedTask_clearAndDeallocate

// @f4 0x141763d10  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkTaskScheduler_TaskInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x141763d10

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkTaskScheduler_TaskInfo_clearAndDeallocate

// @f4 0x141763d60  Havok/common/base/container/minheap/hkminheap.inl:39
namespace ns_hkMinHeap_getSmallerChild {
struct PrioritizedTask {
    unsigned int priority;
    int unk04;
};

// src: PC_PDB_2019 0x141763d60 (hkMinHeap::_getSmallerChild; template name bound by address)
class MinHeap {
public:
    int hkMinHeap_getSmallerChild(int i) const;
private:
    PrioritizedTask* m_contents;
    int m_size;
    int unk0c;
};

int MinHeap::hkMinHeap_getSmallerChild(int i) const
{
    i += i;
    int right = i + 2;
    int left = i + 1;
    if (right >= m_size) return left;
    return m_contents[left].priority < m_contents[right].priority ? left : right;
}
}   // namespace ns_hkMinHeap_getSmallerChild

// @f4 0x141763d90  Havok/common/base/container/freelistarray/hkfreelistarray.inl:212
bool hkFreeListArray_isAllocated(int64_t *self,uint8_t index)
{
  return *(char *)((uint64_t)index * 0x58 + 0x4c + *self) == '\0';
}

// @f4 0x141763db0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkTaskQueue_PrioritizedTask_pushBack {
struct EntryArray;

struct PtrArray {
    void** items;
    int32_t size;
    uint32_t sizeAndFlags;
};
void hkArrayUtil_reserveMore(void*,EntryArray*,int32_t);

void hkArrayBase_hkTaskQueue_PrioritizedTask_pushBack(PtrArray* array, void* alloc, void** t)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (EntryArray*)array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *t;
    ++array->size;
}
}   // namespace ns_hkArrayBase_hkTaskQueue_PrioritizedTask_pushBack

// @f4 0x141763e10  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkFreeListArrayElement_hkTaskQueue_GraphInfo_reserveExactly {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkFreeListArrayElement_hkTaskQueue_GraphInfo_reserveExactly(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        hkArrayUtil_reserve(slot, alloc, table, n, 0x58);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkFreeListArrayElement_hkTaskQueue_GraphInfo_reserveExactly

// @f4 0x141763e70  Havok/common/base/container/minheap/hkminheap.inl:30
namespace ns_hkMinHeap_addEntry {
typedef uint8_t hkUint8;
typedef uint32_t hkUint32;




class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}


namespace hkAlgorithm
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }
}


class hkTaskQueue
{
public:
    struct GraphIdDiscriminant;
    typedef hkHandle<hkUint8, 255, GraphIdDiscriminant> GraphId;

    struct PrioritizedTask
    {
        bool operator<(const PrioritizedTask& other) const { return m_priorityAndTaskId < other.m_priorityAndTaskId; }

        hkUint32 m_priorityAndTaskId;
        GraphId m_graphId;
        hkUint8 m_reaminingMultiplicity;
    };
};

template<typename T>
struct hkMinHeapDefaultOperations
{
    static bool lessThan(const T& a, const T& b) { return a < b; }
};

template<typename T, typename Operations = hkMinHeapDefaultOperations<T> >
class hkMinHeap
{
public:
    void addEntry(const T& entry);
    int upHeap(int i);
    int downHeap(int i);

protected:
    int _getSmallerChild(int i) const;

public:
    hkArray<T, hkContainerHeapAllocator> m_contents;
};

// Appends the entry and sifts it up into place.
// src: PC_PDB_2019 0x141763e70
template<typename T, typename Operations>
void hkMinHeap<T, Operations>::addEntry(const T& entry)
{
    const int i = m_contents.getSize();
    m_contents.pushBack(entry);
    upHeap(i);
}

template void hkMinHeap<hkTaskQueue::PrioritizedTask>::addEntry(const hkTaskQueue::PrioritizedTask& entry);
}   // namespace ns_hkMinHeap_addEntry

// @f4 0x141763ee0  Havok/common/base/container/freelistarray/hkfreelistarray.inl:106
namespace ns_hkFreeListArray_allocate_hkTaskQueue {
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

    // src: PC_PDB_2019 0x141763ee0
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

template hkTaskQueue::GraphId hkFreeListArray<hkTaskQueue::GraphInfo, hkTaskQueue::GraphId, 8, hkTaskQueue::GraphInfo::FreeListArrayOperations>::allocate();
}   // namespace ns_hkFreeListArray_allocate_hkTaskQueue

// @f4 0x141763fd0  Havok/common/base/container/freelistarray/hkfreelistarray.inl:41
namespace ns_hkFreeListArray_clear_hkTaskQueue_GraphInfo_hkHandle_hkTaskQueue_2 {
struct Item;

struct LocalItem {
    uint8_t unk00[0x4c];
    uint8_t flag;
    uint8_t unk4d[0x0b];
};

struct Container {
    LocalItem* items;
    int count;
};
void hkTaskScheduler_dtor(Item*);

void hkFreeListArray_clear_hkTaskQueue(Container* container)
{
    int i = 0;
    if (container->count > 0) {
        do {
            LocalItem* item = &container->items[i];
            if (item->flag == 0)
                hkTaskScheduler_dtor((Item*)item);
            ++i;
        } while (i < container->count);
    }
    container->count = 0;
}
}   // namespace ns_hkFreeListArray_clear_hkTaskQueue_GraphInfo_hkHandle_hkTaskQueue_2

// @f4 0x141764040  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_GraphInfo {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray {
public:
    void clearAndDeallocate();
    void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
struct hkTaskQueue { struct GraphInfo {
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
    }; };
template <typename T> struct hkFreeListArrayElement { T m_element; };

// src: PC_PDB_2019 0x141764040
template <>
void hkArray<hkFreeListArrayElement<hkTaskQueue::GraphInfo>, hkContainerHeapAllocator>::clearAndDeallocate() {
    clear();
    releaseMemory();
}
}   // namespace ns_hkArray_clearAndDeallocate_GraphInfo

// @f4 0x1417640a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_TaskIdDiscriminant {
// src: PC_PDB_2019 0x1417640a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class Unnamed;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1417640a0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1417640a0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_TaskIdDiscriminant

// @f4 0x141764100  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_PrioritizedTask {
// src: PC_PDB_2019 0x140060630 (twin 0x141764100)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_PrioritizedTask

// @f4 0x141764160  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_TaskInfo {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141764160)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_TaskInfo

// @f4 0x1417641c0  Havok/common/base/container/minheap/hkminheap.inl:75
namespace ns_hkMinHeap_downHeap {
// Havok 2014.1 hkTaskQueue.h
class hkTaskQueue
{
	public:
		typedef hkUint8 Multiplicity;
		struct GraphIdDiscriminant {};
		typedef hkHandle<hkUint8, 0xFF, GraphIdDiscriminant> GraphId;

		struct PrioritizedTask
		{
			__forceinline hkBool32 operator<( const PrioritizedTask& other ) const
			{
				return ( this->m_priorityAndTaskId < other.m_priorityAndTaskId );
			}

			hkUint32 m_priorityAndTaskId;
			GraphId m_graphId;
			Multiplicity m_reaminingMultiplicity;
		};
};

// Havok 2014.1 hkMinHeap.h
template <typename T>
struct hkMinHeapDefaultOperations
{
	public:
		__forceinline static hkBool32 lessThan( const T& a, const T& b ) { return ( a < b ); }
		__forceinline static void swap( T& a, T& b ) { hkMath::swap( a, b ); }
};

template <typename T, typename OPS = hkMinHeapDefaultOperations<T> >
class hkMinHeap
{
	public:
		int downHeap( int i );

	protected:
		int _getSmallerChild( int i ) const;

		hkArray<T> m_contents;
};

// Havok 2014.1 hkMinHeap.inl
// src: PC_PDB_2019 0x1417641c0
template <>
int hkMinHeap<hkTaskQueue::PrioritizedTask>::downHeap( int i )
{
	int currentIndex = i;
	int heapSize = m_contents.getSize();

	int swapIndex = _getSmallerChild( currentIndex );

	while ( swapIndex < heapSize && hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>::lessThan( m_contents[swapIndex], m_contents[currentIndex] ) )
	{
		hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>::swap( m_contents[currentIndex], m_contents[swapIndex] );

		currentIndex = swapIndex;
		swapIndex = _getSmallerChild( currentIndex );
	}

	return currentIndex;
}
}   // namespace ns_hkMinHeap_downHeap

// @f4 0x1417643c0  Havok/common/base/container/freelistarray/hkfreelistarray.inl:87
namespace ns_hkFreeListArray_grow_hkTaskQueue {
// Havok: free-list array of task-queue graph records; grow() enlarges the storage and threads the new slots onto the free list.


// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;





// src: Havok (class name)
class hkTaskQueue {
public:
    // src: Havok (nested type name)
    struct GraphIdDiscriminant {
    };

    // src: Havok (nested type name)
    struct GraphInfo {
        GraphInfo() {}

        // src: Havok (nested type name)
        struct FreeListArrayOperations {
            static void setEmpty(GraphInfo& info, uint32_t next)
            {
                info.unk00 = next;
                info.unk4C = 1;
            }
        };

        uint32_t unk00;
        uint32_t unk04;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint32_t unk48;
        uint8_t unk4C;
        uint8_t unk4D;
        uint16_t unk4E;
        uint64_t unk50;
    };
};

// src: Havok (class name)
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
class hkFreeListArray {
public:
    void grow(int growth);

    hkArray<ELEMENT> m_elements;  // src: Havok
    int m_firstFree;              // src: Havok
};

// src: PC_PDB_2019 0x1417643c0
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
void hkFreeListArray<ELEMENT, INDEX, GROWTH, OPERATIONS>::grow(int growth)
{
    const int oldCapacity = m_elements.getSize();
    int newCapacity = oldCapacity ? oldCapacity * 2 : 1;
    if (oldCapacity + growth > newCapacity) {
        newCapacity = oldCapacity + growth;
    }
    const int numAdded = newCapacity - oldCapacity;
    m_elements.reserveExactly(newCapacity);
    m_elements.expandByUnchecked(numAdded);

    // Link the new slots into the free list, the last one onto the old head.
    const int lastIndex = newCapacity - 1;
    for (int i = oldCapacity; i <= lastIndex; ++i) {
        ELEMENT* element = &m_elements[INDEX(i).value()];
        const int next = (i < lastIndex) ? i + 1 : m_firstFree;
        new (element) ELEMENT();
        OPERATIONS::setEmpty(*element, next);
    }
    m_firstFree = oldCapacity;
}

template void hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<uint8_t, 0xFF, hkTaskQueue::GraphIdDiscriminant>, 8,
                              hkTaskQueue::GraphInfo::FreeListArrayOperations>::grow(int);
}   // namespace ns_hkFreeListArray_grow_hkTaskQueue

// @f4 0x1417644f0  Havok/common/base/thread/task/hkTaskQueue.h:265
namespace ns_hkTaskQueue_EmptyTask_process {
class hkTaskQueue
{
public:
    class EmptyTask
    {
    public:
        virtual void process();
    };
};

// src: PC_PDB_2019 0x1417644f0
void hkTaskQueue::EmptyTask::process()
{
}
}   // namespace ns_hkTaskQueue_EmptyTask_process

// @f4 0x141764500  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkTaskQueue_PrioritizedTask_hkContainerHeapAllocator_pushBack {
struct PtrArray;

struct EntryArray {
    uint64_t* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PtrArray*,int32_t);

void hkArray_hkTaskQueue_PrioritizedTask_hkContainerHeapAllocator_pushBack(EntryArray* array, const uint64_t* e)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PtrArray*)array, 8);

    uint64_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *e;
    ++array->size;
}
}   // namespace ns_hkArray_hkTaskQueue_PrioritizedTask_hkContainerHeapAllocator_pushBack

// @f4 0x141764560  Havok/common/base/container/freelistarray/hkfreelistarray.inl:138
namespace ns_hkFreeListArray_release_hkTaskQueue {
struct hkTaskQueue_GraphInfo
{
    int32_t firstFree;
    uint8_t pad04[0x48];
    uint8_t flag;
    uint8_t pad4d[3];
};

struct hkHandle
{
    uint8_t value;
};

struct hkFreeListArray
{
    hkTaskQueue_GraphInfo* elements;
    uint8_t pad08[8];
    int32_t firstFree;
};

extern "C" void hkTaskScheduler_dtor(hkTaskQueue_GraphInfo* element);

// src: PC_PDB_2019 0x141764560
void release(hkFreeListArray* owner, hkHandle index)
{
    uint64_t offset = (uint64_t)index.value * 0x58;
    hkTaskQueue_GraphInfo* element = (hkTaskQueue_GraphInfo*)((uint8_t*)owner->elements + offset);
    hkTaskScheduler_dtor(element);
    element->firstFree = (&owner->firstFree)[0];
    (&element->flag)[0] = 1;
    owner->firstFree = (&index.value)[0];
}
}   // namespace ns_hkFreeListArray_release_hkTaskQueue

// @f4 0x1417645a0  Havok/common/base/container/minheap/hkminheap.inl:97
namespace ns_hkMinHeap_removeEntry {
struct PrioritizedTask {
    uint32_t key;
    uint8_t flag4;
    uint8_t flag5;
    uint8_t unk06;
    uint8_t unk07;
};

struct Object {
    PrioritizedTask* elements;
    uint32_t count;
};

void hkMinHeap_upHeap(Object* array, int index);
void hkMinHeap_downHeap(Object* array, int index);

void hkMinHeap_removeEntry(Object* array, int removeIndex)
{
    int lastIndex = (int)(array->count - 1);
    if (removeIndex == lastIndex) {
        array->count = lastIndex;
        return;
    }
    PrioritizedTask* last = &array->elements[lastIndex];
    PrioritizedTask* slot = &array->elements[removeIndex];
    uint32_t lastKey = last->key;
    uint32_t moveUp = lastKey < slot->key;
    slot->key = lastKey;
    slot->flag4 = last->flag4;
    slot->flag5 = last->flag5;
    array->count--;
    if (moveUp)
        return hkMinHeap_upHeap(array, removeIndex);
    return hkMinHeap_downHeap(array, removeIndex);
}
}   // namespace ns_hkMinHeap_removeEntry

// @f4 0x141764600  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_reserveExactly_hkTaskQueue {
struct HashSlot;
struct HashTable;

extern uint8_t hkContainerHeapAllocator_s_alloc;

struct Source {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t index;
};

struct Target {
    uint32_t result;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

Target* hkArray_reserveExactly_hkTaskQueue(Source* source, Target* target, int size)
{
    uint32_t index = source->index;
    if ((int)(index & 0x3fffffff) < size) {
        hkArrayUtil_reserve((HashSlot*)target, (void*)&hkContainerHeapAllocator_s_alloc, (HashTable*)source, size, 0x58);
        return target;
    }
    target->result = 0;
    return target;
}
}   // namespace ns_hkArray_reserveExactly_hkTaskQueue

// @f4 0x1417646c0  Havok/common/base/container/minheap/hkminheap.inl:11
namespace ns_hkMinHeap_upHeap {
typedef uint8_t hkUint8;
typedef uint32_t hkUint32;




class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}


namespace hkAlgorithm
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }
}


class hkTaskQueue
{
public:
    struct GraphIdDiscriminant;
    typedef hkHandle<hkUint8, 255, GraphIdDiscriminant> GraphId;

    struct PrioritizedTask
    {
        bool operator<(const PrioritizedTask& other) const { return m_priorityAndTaskId < other.m_priorityAndTaskId; }

        hkUint32 m_priorityAndTaskId;
        GraphId m_graphId;
        hkUint8 m_reaminingMultiplicity;
    };
};

template<typename T>
struct hkMinHeapDefaultOperations
{
    static bool lessThan(const T& a, const T& b) { return a < b; }
};

template<typename T, typename Operations = hkMinHeapDefaultOperations<T> >
class hkMinHeap
{
public:
    void addEntry(const T& entry);
    int upHeap(int i);
    int downHeap(int i);

protected:
    int _getSmallerChild(int i) const;

public:
    hkArray<T, hkContainerHeapAllocator> m_contents;
};

// Moves the entry at i towards the root while its parent is not smaller; returns its final index.
// src: PC_PDB_2019 0x1417646c0
template<typename T, typename Operations>
int hkMinHeap<T, Operations>::upHeap(int i)
{
    int index = i;
    int parent = (index - 1) >> 1;
    while (parent >= 0 && !Operations::lessThan(m_contents[parent], m_contents[index]))
    {
        hkAlgorithm::swap(m_contents[index], m_contents[parent]);
        index = parent;
        parent = (index - 1) >> 1;
    }
    return index;
}

template int hkMinHeap<hkTaskQueue::PrioritizedTask>::upHeap(int i);
}   // namespace ns_hkMinHeap_upHeap
