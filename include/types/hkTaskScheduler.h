// hkTaskScheduler: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkTaskGraph;

class hkTaskScheduler
{
public:
    void init(const hkTaskGraph *, int);
    unsigned int getNextTask();
    int getNumAvailableTasks() const;
    unsigned int getNumUnfinishedTasks() const;
    void reorderTasksForExecutionPolicy(int);

    __declspec(align(8)) uint8_t m_taskInfos[0x10];   // hkArray<hkTaskScheduler::TaskInfo,hkContainerHeapAllocator>, 0x0
    __declspec(align(8)) uint8_t m_children[0x10];   // hkArray<hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant>,hkContainerHeapAllo, 0x10
    __declspec(align(8)) uint8_t m_availableTasks[0x10];   // hkArray<hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant>,hkContainerHeapAllo, 0x20
    int m_nextTask;   // 0x30
    int m_numAvailableTasks;   // 0x34
    unsigned int m_numUnfinishedTasks;   // 0x38
};   // 0x40
