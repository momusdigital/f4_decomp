// Functions of Havok/common/base/thread/jobqueue/hkJobQueue in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "types/_LIST_ENTRY.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkCriticalSection.h"
#include "types/hkSemaphore.h"

// @f4 0x1418f1b00  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:1082
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout; layout copy additions cite the Havok 2014 SDK file:line next to each member

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> class hkQueue;
class hkExternalJobProfiler;
struct hkJob;
class hkJobQueue;
struct hkJobQueueHwSetup;
struct hkSpuThreadPool;
enum hkJobSpuType {};   // enumerators are not in the PDB facts
enum hkJobType {};   // enumerators are not in the PDB facts
// havok/source/common/base/thread/jobqueue/hkjobqueue.h:60  (size 0x10)
struct hkJob
{
    __declspec(align(16)) unsigned char m_jobSubType;   // 0x0 (src: Havok 2014 SDK hkJobQueue.h:64 HK_ALIGN16)
    hkEnum<hkJobType,unsigned char> m_jobType;   // 0x1
    hkEnum<hkJobSpuType,unsigned char> m_jobSpuType;   // 0x2
    unsigned short m_size;   // 0x4
    short m_threadAffinity;   // 0x6
    unsigned char pad_0008[0x8];
};
// havok/source/common/base/thread/jobqueue/hkjobqueue.h:84  (size 0x20)
struct hkJobQueueHwSetup
{
    enum CellRules {};   // enumerators are not in the PDB facts
    enum SpuSchedulePolicy {};   // enumerators are not in the PDB facts
    hkJobQueueHwSetup::CellRules m_cellRules;   // 0x0
    hkBool m_noSpu;   // 0x4
    hkJobQueueHwSetup::SpuSchedulePolicy m_spuSchedulePolicy;   // 0x8
    int m_numCpuThreads;   // 0xc
    hkArray<hkArray<int,hkContainerHeapAllocator>,hkContainerHeapAllocator> m_threadIdsSharingCaches;   // 0x10
};
// generic: one definition for 1 instance(s) here (hkQueue<hkJobQueue::JobQueueEntry>)
// havok/source/common/base/container/queue/hkqueue.h:20  (size 0x18)
template<class T0> class hkQueue
{
public:
    void enqueueInFront(T0 const & element);   // callee 0x1418f19e0
    bool isEmpty() const { return m_elementsInUse == 0; }   // src: Havok 2014 SDK hkQueue.inl (isEmpty)
    int getSize() const { return m_elementsInUse; }   // hkQueue.inl (getSize)
    void dequeue(T0& data)   // hkQueue.inl (dequeue)
    {
        data = m_data[m_head];
        if (++m_head == m_capacity)
        {
            m_head = 0;
        }
        m_elementsInUse--;
    }
    T0* m_data;   // 0x0
    int m_capacity;   // 0x8
    int m_head;   // 0xc
    int m_tail;   // 0x10
    int m_elementsInUse;   // 0x14
};
// havok/source/common/base/thread/jobqueue/hkjobqueue.h:128  (size 0x350)
class hkJobQueue
{
public:
    struct CustomJobType;
    struct CustomJobTypeSetup;
    struct DynamicData;
    struct JobQueueEntry;
    struct hkJobHandlerFuncs;
    enum JobStatus { JOB_INVALID = -1, GOT_NEXT_JOB, NO_JOBS_AVAILABLE, ALL_JOBS_FINISHED, JOBS_AVAILABLE_BUT_NOT_FOR_CURRENT_ELF, SPU_QUIT_ELF };   // hkJobQueue.h:254-264
    enum WaitPolicy { WAIT_UNTIL_ALL_WORK_COMPLETE, WAIT_INDEFINITELY };   // hkJobQueue.h:164-168
    enum WaitStatus { WAIT_FOR_NEXT_JOB, DO_NOT_WAIT_FOR_NEXT_JOB };   // hkJobQueue.h:239-243
    enum JobPopFuncResult { POP_QUEUE_ENTRY, DO_NOT_POP_QUEUE_ENTRY };   // hkJobQueue.h:222-228
    typedef JobPopFuncResult (__cdecl *JobPopFunc)(hkJobQueue& queue, hkJobQueue::DynamicData* data, JobQueueEntry& jobIn, JobQueueEntry& jobOut);   // hkJobQueue.h:230
    // havok/source/common/base/thread/jobqueue/hkjobqueue.h:162  (size 0x100)
    struct JobQueueEntry : public hkJob
    {
        JobQueueEntry() {}   // hkJobQueue.h:153
        unsigned char m_data[240];   // 0x10
    };
    // havok/source/common/base/thread/jobqueue/hkjobqueue.h:200  (size 0x220)
    struct DynamicData
    {
        __declspec(align(16)) short m_numActiveJobs[15];   // 0x0 (hkJobQueue.h:192 HK_ALIGN16)
        int m_masterThreadFinishingFlags;   // 0x20
        hkJobQueue::WaitPolicy m_waitPolicy;   // 0x24
        hkBool m_outOfMemory;   // 0x28
        unsigned short m_numThreadsWaiting[5];   // 0x2a
        hkQueue<hkJobQueue::JobQueueEntry> m_jobQueue[20];   // 0x38
        unsigned char pad_0218[0x8];
    };
    // havok/source/common/base/thread/jobqueue/hkjobqueue.h:512  (size 0x8)
    struct CustomJobType
    {
        hkJobType m_jobType;   // 0x0
        unsigned char m_jobSubType;   // 0x4
        unsigned char m_queueId;   // 0x5
    };
    // havok/source/common/base/thread/jobqueue/hkjobqueue.h:288  (size 0x20)
    struct hkJobHandlerFuncs
    {
        void* m_processJobFuncs;   // 0x0; function pointer of unrecorded signature
        int m_numProcessJobFuncs;   // 0x8
        void* m_popJobFunc;   // 0x10; function pointer of unrecorded signature
        void* m_finishJobFunc;   // 0x18; function pointer of unrecorded signature
    };
    // havok/source/common/base/thread/jobqueue/hkjobqueue.h:559  (size 0xc)
    struct CustomJobTypeSetup
    {
        hkJobType m_jobType;   // 0x0
        unsigned char m_jobSubType;   // 0x4
        int m_threadId;   // 0x8
    };
    hkJobQueue::JobStatus findJobInternal(int queueIndexOfNewJob, hkJobQueue::DynamicData * data, hkJobQueue::WaitStatus waitStatus, hkJobQueue::JobQueueEntry & jobOut);   // the target
    void checkQueueAndReleaseOneWaitingThread(int queueIndex, hkJobQueue::DynamicData * data);   // callee 0x1418f0580
    void unlockQueue(hkJobQueue::DynamicData * dynamicDataStorage);   // callee 0x1418f06e0
    void releaseWaitingThreads(hkJobQueue::DynamicData * data);   // callee 0x1418f05c0
    __forceinline int findNextJob(JobQueueEntry& jobOut, DynamicData* data);   // hkJobQueue.h:427 (HK_FORCE_INLINE)
    __forceinline int getSemaphoreIndex(int threadNumber) { return m_cpuThreadIndexToSemaphoreIndex[threadNumber]; }   // hkJobQueue.h:439
    hkCriticalSection m_criticalSection;   // 0x0
    hkJobQueue::DynamicData* m_data;   // 0x28
    JobPopFunc m_popJobFunc;   // 0x30
    void* m_finishJobFunc;   // 0x38; function pointer of unrecorded signature
    const int m_numJobTypes;   // 0x40
    int m_cpuCacheQueuesBegin;   // 0x44
    int m_cpuCustomQueuesBegin;   // 0x48
    int m_cpuTypesQueuesBegin;   // 0x4c
    int m_numJobQueues;   // 0x50
    hkJobQueue::CustomJobType m_customJobs[2];   // 0x54
    int m_numCustomJobs;   // 0x64
    int m_cpuSemaphoreBegin;   // 0x68
    int m_directMapSemaphoreEnd;   // 0x6c
    int m_masterThreadQueue;   // 0x70
    hkJobQueueHwSetup m_hwSetup;   // 0x78
    hkBool m_queryRulesAreUpdated;   // 0x98
    hkSemaphore* m_queueSemaphores[5];   // 0xa0
    int m_numQueueSemaphores;   // 0xc8
    char m_nextQueueToGet[5][22];   // 0xcc
    char m_cpuThreadIndexToSemaphoreIndex[12];   // 0x13a
    hkJobQueue::hkJobHandlerFuncs m_jobFuncs[15];   // 0x148
    hkSpuThreadPool* m_threadPool;   // 0x328
    hkArray<hkJobQueue::CustomJobTypeSetup,hkContainerHeapAllocator> m_customJobSetup;   // 0x330
    hkExternalJobProfiler* m_externalJobProfiler;   // 0x340
    unsigned char pad_0348[0x8];
};
// havok/source/common/base/thread/jobqueue/hkjobqueue.h:73  (size 0x8)
class hkExternalJobProfiler
{
public:
    // virtual list not emitted: no vftable symbol for hkExternalJobProfiler in the symbol map
    virtual ~hkExternalJobProfiler();   // the vptr at 0 (declared only)
};
extern "C" void hkSemaphore_release_hkWin32Semaphore_2(hkSemaphore * semaphore, int count);   // hkSemaphore::release (PDB 1.10.155; no decorated name in the symbol map, so the call binds by address)
extern "C" void hkSemaphore_acquire_hkWin32Semaphore_2(hkSemaphore * semaphore);   // hkSemaphore::acquire (PDB 1.10.155; binds by address)

// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1418f1b00); timer record modelled on Havok 2014.1 hkMonitorStream.inl HK_TIMER_INTERN (hkMonitorStream.inl:162-168); thread number as hkThreadLocalData<int>::getData (hkThreadLocalData.h win32 branch)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern unsigned long hkThreadNumber;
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

__forceinline int hkl_getThreadNumber()
{
    return (int)(__int64)TlsGetValue(hkThreadNumber);
}

__forceinline int hkJobQueue::findNextJob(hkJobQueue::JobQueueEntry& jobOut, hkJobQueue::DynamicData* data)
{
    int queueIndex;
    hkQueue<hkJobQueue::JobQueueEntry>* queue;
    {
        int index = hkl_getThreadNumber() == 0 ? m_masterThreadQueue : getSemaphoreIndex(hkl_getThreadNumber());
        char* queueIndices = m_nextQueueToGet[index];
        while ((queueIndex = queueIndices[0]) >= 0)
        {
            queue = &data->m_jobQueue[queueIndex];
            queueIndices++;
            if (!queue->isEmpty())
            {
                goto GOT_JOB;
            }
        }
    }
    return -1;

GOT_JOB:
    {
        __declspec(align(16)) hkJobQueue::JobQueueEntry job;
        queue->dequeue(job);

        if (m_popJobFunc(*this, data, job, jobOut) == DO_NOT_POP_QUEUE_ENTRY)
        {
            queue->enqueueInFront(job);
            checkQueueAndReleaseOneWaitingThread(queueIndex, data);
        }
        data->m_numActiveJobs[job.m_jobType]++;
    }
    return queueIndex;
}

hkJobQueue::JobStatus hkJobQueue::findJobInternal(int queueIndexOfNewJob, hkJobQueue::DynamicData* data, hkJobQueue::WaitStatus waitStatus, hkJobQueue::JobQueueEntry& jobOut)
{
    int queueIndexOfFoundJob = findNextJob(jobOut, data);

    if ((queueIndexOfNewJob != -1) && (queueIndexOfNewJob != queueIndexOfFoundJob))
    {
        checkQueueAndReleaseOneWaitingThread(queueIndexOfNewJob, data);
    }

    if (queueIndexOfFoundJob >= 0)
    {
        unlockQueue(data);
        return GOT_NEXT_JOB;
    }

    bool masterThreadShouldFinish = false;
    bool allWorkComplete = false;
    {
        int numCpuCacheJobsOnQueues = 0;
        for (int i = m_cpuSemaphoreBegin; i < m_directMapSemaphoreEnd; ++i)
        {
            numCpuCacheJobsOnQueues += data->m_jobQueue[i].getSize();
        }

        if (numCpuCacheJobsOnQueues == 0)
        {
            int currentFlags = 0;
            for (int i = 0; i < m_numJobTypes; ++i)
            {
                int typeActive = (data->m_numActiveJobs[i] > 0) || !data->m_jobQueue[m_cpuTypesQueuesBegin + i].isEmpty();
                currentFlags |= typeActive << i;
            }
            masterThreadShouldFinish = (currentFlags & data->m_masterThreadFinishingFlags) == 0;
            allWorkComplete = (currentFlags == 0);
        }
    }

    if (masterThreadShouldFinish)
    {
        if (hkl_getThreadNumber() == 0)
        {
            if (allWorkComplete)
            {
                releaseWaitingThreads(data);
            }
            unlockQueue(data);
            return ALL_JOBS_FINISHED;
        }
        else
        if (data->m_numThreadsWaiting[m_cpuThreadIndexToSemaphoreIndex[0]] > 0)
        {
            data->m_numThreadsWaiting[m_cpuThreadIndexToSemaphoreIndex[0]]--;
            hkSemaphore_release_hkWin32Semaphore_2(m_queueSemaphores[m_cpuThreadIndexToSemaphoreIndex[0]], 1);
        }
    }

    if (allWorkComplete)
    {
        if (data->m_waitPolicy != WAIT_INDEFINITELY)
        {
            releaseWaitingThreads(data);
            unlockQueue(data);
            return ALL_JOBS_FINISHED;
        }
    }

    if (waitStatus == DO_NOT_WAIT_FOR_NEXT_JOB)
    {
        unlockQueue(data);
        return NO_JOBS_AVAILABLE;
    }

    {
        int mySemaphoreIndex = getSemaphoreIndex(hkl_getThreadNumber());
        data->m_numThreadsWaiting[mySemaphoreIndex]++;
        unlockQueue(data);
        {
            hkl_MonitorStream& mStream = *(hkl_MonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
            if (mStream.m_end < mStream.m_capacityMinus16)
            {
                hkl_TimerCommand* __restrict h = (hkl_TimerCommand*)mStream.m_end;
                h->m_commandAndMonitor = "TtNoJobAvailable";
                h->m_time0 = (unsigned int)__rdtsc();
                mStream.m_end = (char*)(h + 1);
            }
        }
        hkSemaphore_acquire_hkWin32Semaphore_2(m_queueSemaphores[mySemaphoreIndex]);
        {
            hkl_MonitorStream& mStream = *(hkl_MonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
            if (mStream.m_end < mStream.m_capacityMinus16)
            {
                hkl_TimerCommand* __restrict h = (hkl_TimerCommand*)mStream.m_end;
                h->m_commandAndMonitor = str_Et;
                h->m_time0 = (unsigned int)__rdtsc();
                mStream.m_end = (char*)(h + 1);
            }
        }
    }

    return JOB_INVALID;
}

#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
