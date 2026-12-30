// hkTaskQueue: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkCriticalSection.h"
#include "types/hkSemaphore.h"

class hkTaskQueue : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum WaitingMode
    {
        WAIT_UNTIL_ALL_TASKS_FINISHED,
        WAIT_UNTIL_NO_TASKS_REMAIN,
        WAIT_UNTIL_QUEUE_CLOSED,
        DONT_WAIT,
    };

    virtual ~hkTaskQueue();
    void processTasks(int);
    void close();
    int finishTaskAndGetNextForSpu(void *, int, void *);

    __declspec(align(8)) uint8_t m_graphInfos[0x18];   // hkFreeListArray<hkTaskQueue::GraphInfo,hkHandle<unsigned char,255,hkTaskQueue::GraphIdDisc, 0x10
    hkSemaphore m_graphSignals[8];   // 0x28
    __declspec(align(8)) uint8_t m_queue[0x10];   // hkMinHeap<hkTaskQueue::PrioritizedTask,hkMinHeapDefaultOperations<hkTaskQueue::Prioritized, 0x68
    __declspec(align(8)) uint8_t m_queueSpu[0x10];   // hkMinHeap<hkTaskQueue::PrioritizedTask,hkMinHeapDefaultOperations<hkTaskQueue::Prioritized, 0x78
    hkCriticalSection m_queueLock;   // 0x88
    __declspec(align(8)) uint8_t m_emptyTask[0x10];   // hkTaskQueue::EmptyTask, 0xb0
    int m_numThreadsWaiting;   // 0xc0
    int m_numRemainingTasks;   // 0xc4
    hkSemaphore m_taskAvailableSignal;   // 0xc8
    hkSemaphore m_taskAvailableSignalSpu;   // 0xd0
    hkBool m_isWaitingSpu;   // 0xd8
    hkBool m_isQueueOpen;   // 0xd9
    hkBool m_signalWhenNoTasksRemaining;   // 0xda

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool open();
    int finishTaskAndGetNext(void *, int, void *);
};   // 0xe0
