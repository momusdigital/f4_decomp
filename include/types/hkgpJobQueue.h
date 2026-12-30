// hkgpJobQueue: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkCriticalSection;
class hkSemaphore;

struct hkgpJobQueue
{
public:
    void waitForCompletion();
    void push(void *);
    void threadMain();
    static void *threadStart(void *);

    __declspec(align(8)) uint8_t m_threads[0x50];   // hkInplaceArray<hkThread *,8,hkContainerHeapAllocator>, 0x0
    hkCriticalSection *m_jobsLock;   // 0x50
    hkSemaphore *m_newJobEvent;   // 0x58
    hkSemaphore *m_endJobEvent;   // 0x60
    hkSemaphore *m_endThreadEvent;   // 0x68
    __declspec(align(8)) uint8_t m_jobs[0x10];   // hkArray<hkgpJobQueue::IJob *,hkContainerHeapAllocator>, 0x70
    __declspec(align(8)) uint8_t m_jobsToDelete[0x10];   // hkArray<hkgpJobQueue::IJob *,hkContainerHeapAllocator>, 0x80
    __declspec(align(8)) uint8_t m_pendingJobIds[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x90
    int m_numPendings;   // 0xa0
};   // 0xa8
