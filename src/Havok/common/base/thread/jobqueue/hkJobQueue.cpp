// Functions of Havok/common/base/thread/jobqueue/hkJobQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include "shared/ItemList.h"
#include "havok_base.h"
#include "fields/hkJobQueue.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "types/hkJob.h"

// @f4 0x1418f0010  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:718
void hkJobQueue_finishJobAndGetNextJob(void*, int, void*, int);

void hkJobQueue_getNextJob(void* apArg1, void* apArg2, int apArg3)
{
    hkJobQueue_finishJobAndGetNextJob(apArg1, 0, apArg2, apArg3);
}

// @f4 0x1418f0190  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:1309
namespace ns_hkJobQueue_finishJobAndGetNextJob {
// src: Havok (hkMonitorStream, the fields the timer macros use)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        hkUint32 m_time0;
    };

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// hkMonitorStream::m_instance: the thread's monitor stream
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

extern const char str_Et[];   // "Et": the timer-end command

enum hkJobType
{
    HK_JOB_TYPE_MAX = 28
};

// src: Havok (hkJob)
struct hkJob
{
    hkUint8 m_jobSubType;    // 00
    hkUint8 m_jobType;       // 01
    hkUint16 m_size;         // 02
};

// src: Havok (hkQueue)
template <class T>
class hkQueue
{
public:
    void enqueue(const T& element);
    void enqueueInFront(const T& element);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: Windows SDK (winnt.h RTL_CRITICAL_SECTION)
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
} CRITICAL_SECTION;

// src: Havok (hkCriticalSection, Win32 build)
class hkCriticalSection
{
public:
    CRITICAL_SECTION m_section;   // 00
};

// src: PC_PDB_2019 (hkJobQueue, the members this function needs)
class hkJobQueue
{
public:
    enum JobStatus
    {
        JOB_INVALID = -1
    };

    enum JobPriority
    {
        JOB_HIGH_PRIORITY,
        JOB_LOW_PRIORITY
    };

    enum WaitStatus
    {
        WAIT_FOR_NEXT_JOB,
        DO_NOT_WAIT_FOR_NEXT_JOB
    };

    enum JobCreationStatus
    {
        JOB_CREATED,
        NO_JOB_CREATED
    };

    struct JobQueueEntry : public hkJob
    {
        __declspec(align(16)) unsigned char m_data[240];   // 10
    };

    struct JobQueueEntryInput
    {
        JobPriority m_jobPriority;   // 00
        JobQueueEntry m_job;         // 10
    };

    struct DynamicData
    {
        short m_numActiveJobs[HK_JOB_TYPE_MAX];   // 00
        hkQueue<JobQueueEntry> m_jobQueue[20];     // 38
    };

    typedef JobCreationStatus (*FinishJobFunc)(hkJobQueue& queue, DynamicData* data, const JobQueueEntry& jobIn,
                                               JobQueueEntryInput& newJobCreated);
    typedef JobStatus (*PopJobFunc)(hkJobQueue& queue, DynamicData* data, JobQueueEntry& jobIn, JobQueueEntry& jobOut);

    DynamicData* lockQueue(char* dynamicDataStorage);
    int getQueueIndexForJob(const hkJob& job);
    JobStatus findJobInternal(int queueIndexOfNewJob, DynamicData* data, WaitStatus waitStatus, JobQueueEntry& jobOut);

    JobStatus finishJobAndGetNextJob(const JobQueueEntry* oldJob, JobQueueEntry& jobOut, WaitStatus waitStatus);

    hkCriticalSection m_criticalSection;   // 00
    DynamicData* m_data;                   // 28
    PopJobFunc m_popJobFunc;               // 30
    FinishJobFunc m_finishJobFunc;         // 38
};

// src: PC_PDB_2019 0x1418f0190 (Havok/Common/Base/Thread/JobQueue/hkJobQueue.cpp)
// Finishes the old job (queueing any job it creates) and fetches the next job to run.
hkJobQueue::JobStatus hkJobQueue::finishJobAndGetNextJob(const JobQueueEntry* oldJob, JobQueueEntry& jobOut,
                                                         WaitStatus waitStatus)
{
    hkMonitorStream* mStream = hkMonitorStream_m_instance.getData();
    if (mStream->m_end < mStream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
        h->m_commandAndMonitor = "TtGetNextJob";
        h->setTime();
        mStream->m_end = reinterpret_cast<char*>(h + 1);
    }

    __declspec(align(16)) char dynamicDataStorage[0x220];
    while (1)
    {
        DynamicData* data = lockQueue(dynamicDataStorage);
        int queueIndexOfNewJob = -1;
        if (oldJob)
        {
            JobQueueEntryInput createdJob;
            JobCreationStatus status = m_finishJobFunc(*this, data, *oldJob, createdJob);
            if (status == JOB_CREATED)
            {
                queueIndexOfNewJob = getQueueIndexForJob(createdJob.m_job);
                hkQueue<JobQueueEntry>& queue = data->m_jobQueue[queueIndexOfNewJob];
                if (createdJob.m_jobPriority == JOB_HIGH_PRIORITY)
                    queue.enqueueInFront(createdJob.m_job);
                else
                    queue.enqueue(createdJob.m_job);
            }
            data->m_numActiveJobs[oldJob->m_jobType]--;
            oldJob = 0;
        }
        JobStatus result = findJobInternal(queueIndexOfNewJob, data, waitStatus, jobOut);
        if (result != JOB_INVALID)
        {
            if (mStream->m_end < mStream->m_capacityMinus16)
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
                h->m_commandAndMonitor = str_Et;
                h->setTime();
                mStream->m_end = reinterpret_cast<char*>(h + 1);
            }
            return result;
        }
    }
}
}   // namespace ns_hkJobQueue_finishJobAndGetNextJob

// @f4 0x1418f02f0  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:1424
namespace ns_hkJobQueue_finishAddAndGetNextJob {
// src: Havok (hkMonitorStream, the fields the timer macros use)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        hkUint32 m_time0;
    };

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// hkMonitorStream::m_instance: the thread's monitor stream
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

extern const char str_Et[];   // "Et": the timer-end command

enum hkJobType
{
    HK_JOB_TYPE_MAX = 28
};


// src: Havok (hkQueue)
template <class T>
class hkQueue
{
public:
    void enqueue(const T& element);
    void enqueueInFront(const T& element);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 (hkJobQueue, the members this function needs)
class hkJobQueue
{
public:
    enum JobStatus
    {
        JOB_INVALID = -1
    };

    enum JobPriority
    {
        JOB_HIGH_PRIORITY,
        JOB_LOW_PRIORITY
    };

    enum WaitStatus
    {
        WAIT_FOR_NEXT_JOB,
        DO_NOT_WAIT_FOR_NEXT_JOB
    };

    struct JobQueueEntry : public hkJob
    {
        unsigned char m_data[240];
    };

    struct DynamicData
    {
        short m_numActiveJobs[HK_JOB_TYPE_MAX];   // 00
        hkQueue<JobQueueEntry> m_jobQueue[20];             // 38
    };

    DynamicData* lockQueue(char* dynamicDataStorage);
    int getQueueIndexForJob(const hkJob& job);
    JobStatus findJobInternal(int queueIndexOfNewJob, DynamicData* data, WaitStatus waitStatus, JobQueueEntry& jobOut);

    JobStatus finishAddAndGetNextJob(hkJobType oldJobType, JobPriority priority, JobQueueEntry& jobInOut,
                                     WaitStatus waitStatus);
};

// src: PC_PDB_2019 0x1418f02f0 (Havok/Common/Base/Thread/JobQueue/hkJobQueue.cpp)
// Puts the job back on its queue (it was split or continued) and fetches the next job to run.
hkJobQueue::JobStatus hkJobQueue::finishAddAndGetNextJob(hkJobType oldJobType, JobPriority priority,
                                                         JobQueueEntry& jobInOut, WaitStatus waitStatus)
{
    hkMonitorStream* mStream = hkMonitorStream_m_instance.getData();
    if (mStream->m_end < mStream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
        h->m_commandAndMonitor = "TtGetNextJob";
        h->setTime();
        mStream->m_end = reinterpret_cast<char*>(h + 1);
    }

    __declspec(align(16)) char dynamicDataStorage[0x220];
    bool jobNeedsAdding = true;
    while (1)
    {
        DynamicData* data = lockQueue(dynamicDataStorage);
        int queueIndex = -1;
        if (jobNeedsAdding)
        {
            data->m_numActiveJobs[oldJobType]--;
            queueIndex = getQueueIndexForJob(jobInOut);
            hkQueue<JobQueueEntry>& queue = data->m_jobQueue[queueIndex];
            if (priority == JOB_HIGH_PRIORITY)
                queue.enqueueInFront(jobInOut);
            else
                queue.enqueue(jobInOut);
            jobNeedsAdding = false;
        }
        JobStatus result = findJobInternal(queueIndex, data, waitStatus, jobInOut);
        if (result != JOB_INVALID)
        {
            if (mStream->m_end < mStream->m_capacityMinus16)
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
                h->m_commandAndMonitor = str_Et;
                h->setTime();
                mStream->m_end = reinterpret_cast<char*>(h + 1);
            }
            return result;
        }
    }
}
}   // namespace ns_hkJobQueue_finishAddAndGetNextJob

// @f4 0x1418f0470  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:723
namespace ns_hkJobQueue_releaseOneWaitingThread {
class hkSemaphore;
void hkSemaphore_release_hkWin32Semaphore_2(hkSemaphore* semaphore, int count);   // hkSemaphore::release

struct hkJobQueueEntryQueue
{
    char pad00[0x14];
    int m_numElements;                  // 0x14
    bool isEmpty() const { return m_numElements == 0; }
};

class hkJobQueue
{
public:
    struct DynamicData
    {
        char pad00[0x2a];
        unsigned short m_numThreadsWaiting[7];      // 0x2a
        hkJobQueueEntryQueue m_jobQueue[20];        // 0x38
    };

    void releaseOneWaitingThread(DynamicData* data);

    char pad00[0x50];
    int m_numJobQueues;                 // 0x50
    char pad54[0x68 - 0x54];
    int m_cpuSemaphoreBegin;            // 0x68
    int m_directMapSemaphoreEnd;        // 0x6c
    char pad70[0xa0 - 0x70];
    hkSemaphore* m_queueSemaphores[5];  // 0xa0
    int m_numQueueSemaphores;           // 0xc8
};

// src: PC_PDB_2019 0x1418f0470
void hkJobQueue::releaseOneWaitingThread(DynamicData* data)
{
    int i = m_cpuSemaphoreBegin;
    bool jobsAvailable = false;

    for (; i < m_directMapSemaphoreEnd; ++i)
    {
        if (!data->m_jobQueue[i].isEmpty())
        {
            jobsAvailable = true;
            if (data->m_numThreadsWaiting[i])
                goto release;
        }
    }
    for (; i < m_numJobQueues; ++i)
    {
        if (!data->m_jobQueue[i].isEmpty())
        {
            jobsAvailable = true;
            break;
        }
    }
    if (!jobsAvailable)
        return;

    for (i = m_cpuSemaphoreBegin; i < m_numQueueSemaphores; ++i)
    {
        if (data->m_numThreadsWaiting[i])
            goto release;
    }
    return;

release:
    data->m_numThreadsWaiting[i]--;
    hkSemaphore_release_hkWin32Semaphore_2(m_queueSemaphores[i], 1);
}
}   // namespace ns_hkJobQueue_releaseOneWaitingThread

// @f4 0x1418f0580  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:802
extern void hkSemaphore_release_hkWin32Semaphore_2(uint64_t, uint64_t);
extern void hkJobQueue_releaseOneWaitingThread(uint64_t, uint64_t);

void hkJobQueue_checkQueueAndReleaseOneWaitingThread(int64_t self,int queueIndex,int64_t data)
{
  int64_t value1;
  short value2;

  if (queueIndex < ((fields::hkJobQueue *)self)->m_numQueueSemaphores) {
    value1 = data + (int64_t)queueIndex * 2;
    value2 = *(short *)(value1 + 0x2a);
    if (value2 != 0) {
      *(short *)(value1 + 0x2a) = value2 + -1;
      hkSemaphore_release_hkWin32Semaphore_2((uint64_t)(*(uint64_t *)(self + 0xa0 + (int64_t)queueIndex * 8)), (uint64_t)(1));
      return;
    }
  }
  hkJobQueue_releaseOneWaitingThread((uint64_t)(self), (uint64_t)(data));
  return;
}

// @f4 0x1418f05c0  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:1467
namespace ns_hkJobQueue_releaseWaitingThreads {
extern "C" void hkSemaphore_release_hkWin32Semaphore_2(void*, int);

class hkJobQueue
{
public:
    struct DynamicData
    {
        char pad00[42];
        uint16_t m_numThreadsWaiting[10];
    };

    void releaseWaitingThreads(DynamicData* data);

private:
    char pad00[160];
    void* m_queueSemaphores[40];
    int m_numQueueSemaphores;
    char pad0cc[276];
};

// src: PC_PDB_2019 0x1418f05c0
void hkJobQueue::releaseWaitingThreads(DynamicData* data)
{
    int index = 0;
    if (*(int*)((uint8_t*)this + 0xc8) <= 0)
        return;

    uint16_t* counts = data->m_numThreadsWaiting;
    void** semaphores = m_queueSemaphores;
    do
    {
        int count = *counts;
        *counts = 0;
        if (count > 0)
        {
            do
            {
                hkSemaphore_release_hkWin32Semaphore_2(*semaphores, 1);
                --count;
            } while (count > 0);
        }
        ++index;
        ++counts;
        ++semaphores;
    } while (index < *(int*)((uint8_t*)this + 0xc8));
}
}   // namespace ns_hkJobQueue_releaseWaitingThreads

// @f4 0x1418f0660  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:644
namespace ns_hkJobQueue_getQueueIndexForJob {
struct hkJobQueue {
    uint8_t unk00[0x4c];
    int32_t m_cpuTypesQueuesBegin;
    uint8_t unk50[0x08];
    uint8_t entries[0x0c];
    int32_t m_numCustomJobs;
    int32_t getQueueIndexForJob(const uint8_t* key);
};

int32_t hkJobQueue::getQueueIndexForJob(const uint8_t* job)
{
    int64_t count = m_numCustomJobs;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        uint8_t* entry = entries;
        uint8_t key1 = job[1];
        do {
            if (key1 == entry[-4] && job[0] == entry[0])
                return entries[index * 8 + 1];
            ++i;
            ++index;
            entry += 8;
        } while (i < count);
    }
    return job[1] + m_cpuTypesQueuesBegin;
}
}   // namespace ns_hkJobQueue_getQueueIndexForJob

// @f4 0x1418f06c0  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:682
namespace ns_hkJobQueue_lockQueue {
// src: PC_PDB_2019 0x1418f06c0
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
void* hkJobQueue_lockQueue(void* self) {
    EnterCriticalSection(self);
    return *(void* *)&((fields::hkJobQueue *)self)->m_data;
}
}   // namespace ns_hkJobQueue_lockQueue

// @f4 0x1418f06e0  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:702
extern void (*imp_LeaveCriticalSection)(void);

void hkJobQueue_unlockQueue(void)
{
    imp_LeaveCriticalSection();
    return;
}

// @f4 0x1418f06f0  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:84
namespace ns_defaultPopDispatchFunc {
// addr: 0x1418f06f0
// src: reasoned from table dispatch on the job type byte; handler entries are 32 bytes

enum JobPopFuncResult { POP_OK = 0 };
enum JobType { JOB_TYPE_MAX = 256 };

class hkJobQueue;
struct DynamicData;

struct JobQueueEntry
{
    unsigned char m_jobSubType;
    unsigned char m_jobType;
};

typedef JobPopFuncResult (*PopJobFunc)(hkJobQueue&, DynamicData*,
                                                          JobQueueEntry&, JobQueueEntry&);

struct JobTypeFuncs
{
    PopJobFunc m_popJobFunc;
    void* m_other[3];
};

class hkJobQueue
{
public:
    unsigned char m_prefix[0x158];
    JobTypeFuncs m_jobFuncs[JOB_TYPE_MAX];
};

JobPopFuncResult defaultPopDispatchFunc(hkJobQueue& queue, DynamicData* data,
                                         JobQueueEntry& jobIn, JobQueueEntry& jobOut)
{
    JobType type = (JobType)jobIn.m_jobType;
    return queue.m_jobFuncs[type].m_popJobFunc(queue, data, jobIn, jobOut);
}
}   // namespace ns_defaultPopDispatchFunc

// @f4 0x1418f0710  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:89
namespace ns_defaultFinishDispatchFunc {
// addr: 0x1418f0710
// src: REASONED (no name in the shared symbol map; table dispatch on the entry's sub type)

struct hkJobQueue;
struct DynamicData;
struct JobQueueEntryInput;

struct JobQueueEntry
{
    unsigned char m_jobType;      // 0x00
    unsigned char m_jobSubType;   // 0x01
};

typedef int (*FinishJobFunc)(hkJobQueue& queue, DynamicData* data,
                                       const JobQueueEntry& jobIn,
                                       JobQueueEntryInput* newJobCreatedOut,
                                       void* userData);

// One 32-byte handler record per job sub type.
struct hkCriticalSection
{
    FinishJobFunc m_finishJobFunc;   // 0x00
    void* m_reserved[3];                       // 0x08
};

struct hkJobQueue
{
    hkCriticalSection m_slots[32];   // 0x00
};

// Forwards the finished job to the handler registered for its sub type.
int defaultFinishDispatchFunc(hkJobQueue& queue, DynamicData* data,
                  const JobQueueEntry& jobIn,
                  JobQueueEntryInput* newJobCreatedOut, void* userData)
{
    unsigned __int64 slot = jobIn.m_jobSubType;
    return queue.m_slots[slot + 11].m_finishJobFunc(queue, data, jobIn, newJobCreatedOut, userData);
}
}   // namespace ns_defaultFinishDispatchFunc

// @f4 0x1418f0730  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:98
int hkDefaultPopJobFunc()
{
    return 0;
}

// @f4 0x1418f0740  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:107
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkDefaultFinishJobFunc()
{
    return 1;
}

// @f4 0x1418f0750  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hkJobQueue_CustomJobTypeSetup {
namespace hkJobQueue {
// src: PC_PDB_2019 (hkJobQueue::CustomJobTypeSetup), 12 bytes
struct CustomJobTypeSetup {
    uint8_t m_data[12];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1418f0750
template void hkArrayUtil::construct<hkJobQueue::CustomJobTypeSetup>(hkJobQueue::CustomJobTypeSetup* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_construct_hkJobQueue_CustomJobTypeSetup

// @f4 0x1418f0860  Havok/common/base/memory/router/hkMemoryRouter.h:320
namespace ns_hkAllocateChunk_hkJobQueue_JobQueueEntry {
// src: PC_PDB_2019 0x1418f0860

// The per-thread allocator index and the allocator interface it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual void* Alloc(int numBytes, int alignment);
    virtual void* AllocateChunk(int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];   // 0x00
    hkMemoryAllocator* m_allocator;  // 0x58
};

namespace hkJobQueue
{

struct JobQueueEntry
{
    unsigned char m_unk000[0x10];  // 0x000
    unsigned char m_data[240];     // 0x010
};

}  // namespace hkJobQueue

template <typename T>
T* hkAllocateChunk(int numberOfObjects, int cl)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)tls->m_allocator->AllocateChunk(numberOfObjects * (int)sizeof(T));
}

template hkJobQueue::JobQueueEntry* hkAllocateChunk<hkJobQueue::JobQueueEntry>(int numberOfObjects,
                                                                               int chunkLimit);
}   // namespace ns_hkAllocateChunk_hkJobQueue_JobQueueEntry

// @f4 0x1418f0890  Havok/common/base/memory/router/hkMemoryRouter.h:327
namespace ns_hkDeallocateChunk_hkJobQueue_JobQueueEntry {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkJobQueue
{
public:
    struct JobQueueEntry;
};

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree(void* memory, uint32_t size);
};

struct ThreadStorage
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* allocator;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkDeallocateChunk_hkJobQueue_JobQueueEntry(hkJobQueue::JobQueueEntry* ptr, int numberOfObjects, int cl)
{
    ThreadStorage* storage = (ThreadStorage*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    storage->allocator->blockFree(ptr, numberOfObjects << 8);
}
}   // namespace ns_hkDeallocateChunk_hkJobQueue_JobQueueEntry

// @f4 0x1418f08d0  Havok/common/base/container/array/hkarray.inl:564
namespace ns_hkArray_int_hkContainerHeapAllocator_ctor_hkJobQueue {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount,
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount,
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};


template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
protected:
    // Copies a: allocates exactly a's size (nothing for an empty array) and copies the elements.
    // src: PC_PDB_2019 0x1418f08d0
    hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::copy(p, a.m_data, size);
    }
};


template hkArray<int, hkContainerHeapAllocator>::hkArray(const hkArray<int, hkContainerHeapAllocator>& a);
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_ctor_hkJobQueue

// @f4 0x1418f09f0  Havok/common/base/container/queue/hkqueue.inl:16
namespace ns_hkQueue_hkJobQueue_JobQueueEntry_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* hkQueue_hkJobQueue_JobQueueEntry_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_hkQueue_hkJobQueue_JobQueueEntry_ctor

// @f4 0x1418f0a10  Havok/common/base/thread/thread/hkthreadlocaldata.h:87
namespace ns_hkThreadLocalData_int_ctor {
// src: PC_PDB_2019 0x1418f0a10
extern "C" __declspec(dllimport) unsigned long TlsAlloc();
void* hkThreadLocalData_int_ctor(void* self) {
    unsigned long slot = TlsAlloc();
    *(unsigned long*)self = slot;
    return self;
}
}   // namespace ns_hkThreadLocalData_int_ctor

// @f4 0x1418f0a30
namespace ns_hkJobQueue_DynamicData_ctor {
struct Element
{
    uint8_t unk00[0x18];
};

void hkQueue_hkJobQueue_JobQueueEntry_ctor(Element* element);

struct DynamicData
{
    uint8_t unk00[0x38];
    Element elements[0x14];
};

DynamicData* hkJobQueue_DynamicData_ctor(DynamicData* self)
{
    Element* cursor = self->elements;

    for (int i = 0x13; i >= 0; --i)
    {
        hkQueue_hkJobQueue_JobQueueEntry_ctor(cursor);
        ++cursor;
    }

    return self;
}
}   // namespace ns_hkJobQueue_DynamicData_ctor

// @f4 0x1418f0ab0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkJobQueue_CustomJobTypeSetup_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418f0ab0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkJobQueue_CustomJobTypeSetup_hkContainerHeapAllocator_dtor

// @f4 0x1418f0b20  Havok/common/base/container/queue/hkqueue.inl:34
namespace ns_hkQueue_hkJobQueue_JobQueueEntry_dtor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct JobQueueEntry
{
    uint8_t unknown000[0x10];
};

struct Queue
{
    JobQueueEntry* entries;
    uint32_t count;
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree(void* memory, uint32_t bytes);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* allocator;
};

void hkQueue_hkJobQueue_JobQueueEntry_dtor(Queue* queue)
{
    uint32_t count = queue->count;
    if (count != 0)
    {
        JobQueueEntry* entries = queue->entries;
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        uint32_t bytes = count << 8;
        hkMemoryAllocator* allocator = data->allocator;
        allocator->blockFree(entries, bytes);
    }
}
}   // namespace ns_hkQueue_hkJobQueue_JobQueueEntry_dtor

// @f4 0x1418f0b70
namespace ns_hkJobQueue_DynamicData_dtor {
struct Handle {
    uint8_t unk00[0x18];
};

void hkQueue_hkJobQueue_JobQueueEntry_dtor(Handle* handle);

struct DynamicData {
    uint8_t unk00[0x218];
};

void hkJobQueue_DynamicData_dtor(DynamicData* owner)
{
    Handle* cursor = (Handle*)((char*)owner + 0x218);
    int index = 0x13;
    do {
        cursor -= 1;
        hkQueue_hkJobQueue_JobQueueEntry_dtor(cursor);
        --index;
    } while (index >= 0);
}
}   // namespace ns_hkJobQueue_DynamicData_dtor

// @f4 0x1418f0bb0
namespace ns_hkJobQueueHwSetup_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

struct hkJobQueueHwSetup {
    uint64_t unk00;
    uint64_t unk08;
    ItemList* data;
    uint32_t size;
    uint32_t capacity;
};

extern uint64_t hkContainerHeapAllocator_s_alloc;

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkJobQueueHwSetup_dtor(hkJobQueueHwSetup* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->bufFree(entry.data, (capacity & 0x3fffffff) * 4);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->bufFree(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkJobQueueHwSetup_dtor

// @f4 0x1418f0c70  Havok/common/base/thread/jobqueue/hkJobQueue.h:201
namespace ns_hkJobQueue_DynamicData_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkJobQueue_DynamicData_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x220));
  return;
}
}   // namespace ns_hkJobQueue_DynamicData_operator_new

// @f4 0x1418f0ca0  Havok/common/base/thread/semaphore/hkSemaphore.h:43
namespace ns_hkSemaphore_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSemaphore_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(8));
  return;
}
}   // namespace ns_hkSemaphore_operator_new

// @f4 0x1418f0cd0  Havok/common/base/thread/jobqueue/hkJobQueue.h:201
namespace ns_hkJobQueue_DynamicData_operator_delete {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);

extern unsigned hkMemoryRouter_s_memoryRouter;

struct hkSemaphore  // src: PDB 1.10.155
{
    void* m_semaphore;
    static void operator delete(void* p, unsigned __int64 size);
};

struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned __int64 size);
};

void hkSemaphore::operator delete(void* p, unsigned __int64 size)  // src: PC_PDB_2019 0x1418f0cd0
{
    if (p != nullptr)
    {
        void** router = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)router[11];
        allocator->blockFree(p, 0x220);
    }
}
}   // namespace ns_hkJobQueue_DynamicData_operator_delete

// @f4 0x1418f0d10  Havok/common/base/thread/semaphore/hkSemaphore.h:43
namespace ns_hkSemaphore_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSemaphore_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkSemaphore_operator_delete

// @f4 0x1418eef20  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:71
struct hkHardwareInfo
{
    char pad00[0x10];
    int m_numThreads;   // 0x10
};

extern hkHardwareInfo* hkSingleton_hkHardwareInfo_s_instance;


struct hkJobQueueHwSetup
{
    enum CellRules { THREAD_TO_PPU = 1 };
    enum SpuSchedulePolicy { SCHEDULE_NORMAL = 0 };

    hkJobQueueHwSetup() throw();

    CellRules m_cellRules;                         // 0x00
    hkBool m_noSpu;                                  // 0x04
    SpuSchedulePolicy m_spuSchedulePolicy;         // 0x08
    int m_numCpuThreads;                           // 0x0c
    hkArray<hkArray<int> > m_threadIdsSharingCaches;   // 0x10
};

// src: PC_PDB_2019 0x1418eef20
hkJobQueueHwSetup::hkJobQueueHwSetup() throw()
{
    m_cellRules = THREAD_TO_PPU;
    m_numCpuThreads = hkSingleton_hkHardwareInfo_s_instance->m_numThreads;
    m_spuSchedulePolicy = SCHEDULE_NORMAL;
    m_noSpu = true;
}

// @f4 0x1418f12d0
namespace ns_hkJobQueue_DynamicData_scalar_deleting_dtor {
struct Handle;

struct DynamicData;

struct Node {
    uint8_t unk00[0x18];
};

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(DynamicData* object, uint32_t size);
};

struct DynamicData {
    uint8_t unk00[0x38];
    Node nodes[20];
};

struct ThreadState {
    uint8_t unk00[0x58];
    hkMemoryAllocator* manager;
};

extern DWORD hkMemoryRouter_s_memoryRouter;
void hkQueue_hkJobQueue_JobQueueEntry_dtor(Handle*);

DynamicData* hkJobQueue_DynamicData_scalar_deleting_dtor(DynamicData* object, uint32_t flags)
{
    Node* node = object->nodes + 20;
    for (int i = 19; i >= 0; --i)
        hkQueue_hkJobQueue_JobQueueEntry_dtor(reinterpret_cast<Handle*>(--node));

    if ((flags & 1) && object) {
        ThreadState* state = (ThreadState*)TlsGetValue((*&hkMemoryRouter_s_memoryRouter));
        state->manager->unk10(object, 0x220);
    }

    return object;
}
}   // namespace ns_hkJobQueue_DynamicData_scalar_deleting_dtor

// @f4 0x1418f1360
namespace ns_hkSemaphore_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;


class hkMemoryRouter {
public:
    uint64_t pad00[11];
    hkMemoryAllocator* m_heap;
};

class hkSemaphore {
public:
    void* m_semaphore;

    ~hkSemaphore();

    static void operator delete(void* p) {
        if (p) {
            hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            router->m_heap->blockFree(p, sizeof(hkSemaphore));
        }
    }
};

// src: PC_PDB_2019 0x1418f1360
void* hkSemaphore_scalar_deleting_dtor(hkSemaphore* self, unsigned int flags) {
    self->~hkSemaphore();
    if (flags & 1) {
        hkSemaphore::operator delete(self);
    }
    return self;
}
}   // namespace ns_hkSemaphore_scalar_deleting_dtor

// @f4 0x1418f13b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkJobQueue_CustomJobTypeSetup_clearAndDeallocate {
// src: PC_PDB_2019 0x1418f13b0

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
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkJobQueue_CustomJobTypeSetup_clearAndDeallocate

// @f4 0x1418f1400  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkJobQueue_CustomJobTypeSetup_expandOne {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& _expandOne(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkJobQueue { public: struct CustomJobTypeSetup { int a, b, c; }; };

// src: PC_PDB_2019 0x1418f1400
template <>
hkJobQueue::CustomJobTypeSetup& hkArrayBase<hkJobQueue::CustomJobTypeSetup>::_expandOne(hkMemoryAllocator& alloc) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkJobQueue::CustomJobTypeSetup));
    return m_data[m_size++];
}
}   // namespace ns_hkArrayBase_hkJobQueue_CustomJobTypeSetup_expandOne

// @f4 0x1418f1460  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkJobQueue {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418f1460)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkJobQueue

// @f4 0x1418f14c0  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_copy {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }

    template<typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x1418f14c0
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkArray& operator=(const hkArray& a)
    {
        if (this->getCapacity() < a.getSize())
        {
            if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
                Allocator::get(this).template _bufFree<T>(this->m_data, this->getCapacity());
            int n = a.getSize();
            this->m_data = Allocator::get(this).template _bufAlloc<T>(n);
            this->m_capacityAndFlags = n;
        }
        this->m_size = a.getSize();
        hkArrayBase<T>::copy(this->m_data, a.m_data, this->m_size);
        return *this;
    }
};

template void hkArrayBase<hkArray<int, hkContainerHeapAllocator> >::copy(hkArray<int, hkContainerHeapAllocator>* dst, const hkArray<int, hkContainerHeapAllocator>* src, int n);
}   // namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_copy

// @f4 0x1418f1840  Havok/common/base/container/queue/hkqueue.inl:192
namespace ns_hkQueue_hkJobQueue_JobQueueEntry_dequeue {
struct hkJob
{
    __declspec(align(16)) uint16_t m_jobSubType;
    uint8_t m_jobType;
    uint8_t m_jobSpuType;
    uint16_t m_size;
    int16_t m_threadAffinity;
    uint64_t m_cellRules;
};

class hkJobQueue
{
public:
    struct JobQueueEntry : public hkJob
    {
        uint8_t m_data[240];
    };
};

template <class T>
class hkQueue
{
public:
    void dequeue(T& data);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 0x1418f1840
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::dequeue(hkJobQueue::JobQueueEntry& data)
{
    data = m_data[m_head];
    m_head++;
    if (m_head == m_capacity)
    {
        m_head = 0;
    }
    m_elementsInUse--;
}
}   // namespace ns_hkQueue_hkJobQueue_JobQueueEntry_dequeue

// @f4 0x1418f1900  Havok/common/base/container/queue/hkqueue.inl:154
namespace ns_hkQueue_hkJobQueue_JobQueueEntry_enqueue {
struct hkJob
{
    uint64_t m_unk00;
    uint64_t m_unk08;
};

class hkJobQueue
{
public:
    struct JobQueueEntry : public hkJob
    {
        unsigned char m_data[240];
    };
};

template <class T>
class hkQueue
{
public:
    void setCapacity(int n);
    void enqueue(const T& element);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 0x1418f1900
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::enqueue(const hkJobQueue::JobQueueEntry& element)
{
    if (m_elementsInUse >= m_capacity)
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }

    if (m_tail == m_capacity)
    {
        m_tail = 0;
    }

    m_data[m_tail] = element;
    ++m_tail;
    ++m_elementsInUse;
}
}   // namespace ns_hkQueue_hkJobQueue_JobQueueEntry_enqueue

// @f4 0x1418f19e0  Havok/common/base/container/queue/hkqueue.inl:174
namespace ns_hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront {
struct hkJob
{
    __declspec(align(16)) uint16_t m_jobSubType;
    uint8_t m_jobType;
    uint8_t m_jobSpuType;
    uint16_t m_size;
    int16_t m_threadAffinity;
    uint64_t m_cellRules;
};

class hkJobQueue
{
public:
    struct JobQueueEntry : public hkJob
    {
        uint8_t m_data[240];
    };
};

template <class T>
class hkQueue
{
public:
    void enqueueInFront(const T& element);
    void setCapacity(int capacity);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 0x1418f19e0
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::enqueueInFront(const hkJobQueue::JobQueueEntry& element)
{
    if (m_elementsInUse >= m_capacity)
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }
    if (m_head == 0)
    {
        m_head = m_capacity;
    }
    m_head--;
    m_data[m_head] = element;
    m_elementsInUse++;
}
}   // namespace ns_hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront

// @f4 0x1418f1ab0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkJobQueue_CustomJobTypeSetup_hkContainerHeapAllocator_expandOne {
// addr: 0x1414b88f0
// src: reasoned

struct CustomJobTypeSetup
{
    float v[3];
};

struct Array
{
    CustomJobTypeSetup* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(uint8_t& alloc, void* array, int sizeElem);

CustomJobTypeSetup* hkArray_hkJobQueue_CustomJobTypeSetup_hkContainerHeapAllocator_expandOne(Array* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(CustomJobTypeSetup));
    return &array->m_data[array->m_size++];
}
}   // namespace ns_hkArray_hkJobQueue_CustomJobTypeSetup_hkContainerHeapAllocator_expandOne

// @f4 0x1418f1f00  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:941
namespace ns_hkJobQueue_findNextJob {
extern uint32_t hkThreadNumber;

struct hkJobQueue;

struct JobQueueEntry
{
    uint8_t unk00;
    uint8_t unk01;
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
};

struct JobQueueStorage
{
    uint8_t* unk00;
};

struct QueueSlot
{
    JobQueueStorage unk00;
    int32_t unk08;
    int32_t unk0c;
    uint32_t unk10;
    int32_t pendingCount;
};

struct DynamicData
{
    uint16_t unk00[0x1c];
    QueueSlot unk38[0x16];
};

struct QueueOrder
{
    int8_t unk00[0x16];
};

typedef int (*PopJobFunc)(hkJobQueue* queue, DynamicData* data,
                                    JobQueueEntry* job, void* jobOut);

struct hkJobQueue
{
    uint64_t m_criticalSection_m_section_DebugInfo;
    uint64_t unk08;
    uint64_t m_criticalSection_m_section_OwningThread;
    uint64_t m_criticalSection_m_section_LockSemaphore;
    uint64_t m_criticalSection_m_section_SpinCount;
    uint64_t m_data;
    PopJobFunc unk30;
    uint64_t m_finishJobFunc;
    int32_t m_numJobTypes;
    int32_t m_cpuCacheQueuesBegin;
    int32_t m_cpuCustomQueuesBegin;
    int32_t m_cpuTypesQueuesBegin;
    int32_t m_numJobQueues;
    int32_t unk54;
    int32_t unk58;
    int32_t unk5c;
    int32_t unk60;
    int32_t m_numCustomJobs;
    int32_t m_cpuSemaphoreBegin;
    int32_t m_directMapSemaphoreEnd;
    int32_t m_masterThreadQueue;
    int32_t unk74;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t m_hwSetup_m_threadIdsSharingCaches_m_data;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    int32_t m_numQueueSemaphores;
    QueueOrder unkcc[5];
    int8_t unk13a[12];
    int findNextJob(void* jobOut, DynamicData* data);
};

void hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront(JobQueueStorage* queue, const JobQueueEntry& job);
void hkJobQueue_checkQueueAndReleaseOneWaitingThread(hkJobQueue* queue, int32_t queueIndex, DynamicData* data);

// src: PC_PDB_2019 0x1418f1f00
int hkJobQueue::findNextJob(void* jobOut, DynamicData* data)
{
    int32_t tlsThread = (int32_t)(uintptr_t)TlsGetValue(hkThreadNumber);
    int32_t threadIndex;
    if (tlsThread == 0)
        threadIndex = m_masterThreadQueue;
    else
    {
        int32_t tlsIndex = (int32_t)(uintptr_t)TlsGetValue(hkThreadNumber);
        threadIndex = unk13a[tlsIndex];
    }

    const QueueOrder* orders = unkcc;
    const int8_t* cursor = orders[threadIndex].unk00;
    int32_t queueIndex = cursor[0];

    while (queueIndex >= 0)
    {
        ++cursor;

        QueueSlot* slot = &data->unk38[queueIndex];
        if (slot->pendingCount != 0)
        {
            int32_t current = slot->unk0c;
            JobQueueEntry job;
            uint8_t* source = slot->unk00.unk00 + (static_cast<int64_t>(current) << 8);
            memcpy(&job, source, 0x100);

            int32_t next = current + 1;
            if (next == slot->unk08)
                next = 0;
            --slot->pendingCount;
            slot->unk0c = next;

            int32_t result = unk30(this, data, &job, jobOut);
            if (result == 1)
            {
                hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront(&slot->unk00, job);
                hkJobQueue_checkQueueAndReleaseOneWaitingThread(this, queueIndex, data);
            }

            uint32_t counter = job.unk01;
            ++data->unk00[counter];
            return queueIndex;
        }

        queueIndex = cursor[0];
    }

    return -1;
}
}   // namespace ns_hkJobQueue_findNextJob

// @f4 0x142ae30c0  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:37
extern uint32_t hkThreadNumber;
extern uint32_t atexit_hkThreadNumber;

void atexit_atonexit(uint32_t* key);

void init_hkThreadNumber()
{
    uint32_t key = TlsAlloc();
    hkThreadNumber = key;
    atexit_atonexit(&atexit_hkThreadNumber);
}

// @f4 0x1418ef250  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:217
namespace ns_hkJobQueue_registerJobWithCpuThread {
struct CustomJobTypeSetup {
    int32_t m_jobType;
    uint8_t m_jobSubType;
    uint8_t unk05;
    uint16_t unk06;
    int32_t m_threadId;
};

struct Object2 {
    CustomJobTypeSetup* data;
    int32_t size;
    uint32_t capacityFlags;
};

struct hkJobQueue {
    uint8_t unk000[0x330];
    Object2 m_customJobSetup;
    int32_t unk33c;
    void registerJobWithCpuThread(int32_t a, uint8_t b, int32_t c);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* allocator, Object2* array, uint32_t itemSize);
void hkJobQueue_updateJobQueryRules(hkJobQueue* owner);

void hkJobQueue::registerJobWithCpuThread(int32_t jobType, uint8_t subType, int32_t threadId)
{
    int32_t count = m_customJobSetup.size;
    if (count >= 1) {
        for (int64_t i = 0; i < count; ++i) {
            CustomJobTypeSetup* entry = &m_customJobSetup.data[i];
            if (entry->m_jobType == jobType && entry->m_jobSubType == subType && entry->m_threadId == threadId)
                return;
        }
    }

    Object2* array = &m_customJobSetup;
    if (array->size == (int32_t)(array->capacityFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0xc);

    int32_t index = array->size;
    CustomJobTypeSetup* slot = &array->data[index];
    array->size = index + 1;
    slot->m_jobType = jobType;
    slot->m_jobSubType = subType;
    slot->m_threadId = threadId;
    hkJobQueue_updateJobQueryRules(this);
}
}   // namespace ns_hkJobQueue_registerJobWithCpuThread

// @f4 0x1418ef330  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:861
namespace ns_hkJobQueue_addJobBatch {
// Job queue types are modelled privately.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

extern const char str_TtAddJobBatch[];
template <class T> struct hkQueue { uint8_t raw[24]; };

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hkMonitorTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
    uint32_t m_time1;
    void setTime() { m_time0 = (uint32_t)__rdtsc(); }
};

static inline void MonitorTimer(hkMonitorStream* apStream, const char* apName)
{
    if (apStream->m_end < apStream->m_capacityMinus16) {
        hkMonitorTimerCommand* pCommand = (hkMonitorTimerCommand*)apStream->m_end;
        pCommand->m_commandAndMonitor = apName;
        pCommand->setTime();
        apStream->m_end = (char*)(pCommand + 1);
    }
}


struct hkJobArray {
    hkJob** m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkJobQueue {
public:
    enum JobPriority { JOB_HIGH_PRIORITY = 0, JOB_LOW_PRIORITY = 1 };
    union JobQueueEntry {
        hkJob m_job;
        uint8_t m_data[256];
    };
    struct DynamicData {
        uint16_t usCounts[28];
        hkQueue<JobQueueEntry> queues[16];
    };
    uint8_t pad[0x28];

    DynamicData* lockQueue(char* apStorage) throw();
    void unlockQueue(DynamicData* apData) throw();
    int getQueueIndexForJob(const hkJob& arJob) throw();
    void checkQueueAndReleaseOneWaitingThread(int aiQueue, DynamicData* apData) throw();
    void addJobBatch(const hkJobArray& jobs, JobPriority priority) throw();
};
void hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront(hkQueue<hkJobQueue::JobQueueEntry>* apQueue, const hkJobQueue::JobQueueEntry& arEntry) throw();
void hkQueue_hkJobQueue_JobQueueEntry_enqueue(hkQueue<hkJobQueue::JobQueueEntry>* apQueue, const hkJobQueue::JobQueueEntry& arEntry) throw();
void hkString_memCpy(void* apDest, const void* apSrc, int aiSize) throw();

// src: PC_PDB_2019 0x1418ef330
void hkJobQueue::addJobBatch(const hkJobArray& jobs, JobPriority priority) throw()
{
    hkMonitorStream* pStream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    MonitorTimer(pStream, str_TtAddJobBatch);
    char dynamicDataStorage[544];
    hkJobQueue::DynamicData* pData = lockQueue(dynamicDataStorage);
    for (int i = 0; i < jobs.m_size; i++) {
        hkJobQueue::JobQueueEntry entry;
        hkString_memCpy(&entry, jobs.m_data[i], jobs.m_data[i]->m_size);
        int iQueue = getQueueIndexForJob(entry.m_job);
        if (priority == JOB_HIGH_PRIORITY) {
            hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront(&pData->queues[iQueue], entry);
        } else {
            hkQueue_hkJobQueue_JobQueueEntry_enqueue(&pData->queues[iQueue], entry);
        }
        checkQueueAndReleaseOneWaitingThread(iQueue, pData);
    }
    unlockQueue(pData);
    MonitorTimer(pStream, str_Et);
}
}   // namespace ns_hkJobQueue_addJobBatch

// @f4 0x1418ef930  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:895
namespace ns_hkJobQueue_setWaitPolicy {
struct hkJobQueue;
struct DynamicData;

struct hkJobQueue
{
    uint8_t pad0[0x28];
    DynamicData* m_data; // +0x28
    void setWaitPolicy(int apArg2);
};

struct DynamicData
{
    uint8_t pad0[0x24];
    int m_waitPolicy; // +0x24
};

void* hkJobQueue_releaseWaitingThreads(void*, void*, void*) throw();
void* hkJobQueue_lockQueue(void*, void*);
void hkJobQueue_unlockQueue(void*, void*);

void hkJobQueue::setWaitPolicy(int waitPolicy)
{
    void* __restrict result;
    {
        unsigned char dynamicDataStorage[544];
        result = hkJobQueue_lockQueue(this, dynamicDataStorage);
    }
    void* __restrict value2;
    value2 = m_data;
    m_data->m_waitPolicy = waitPolicy;
    if (0 == waitPolicy)
    {
        hkJobQueue_releaseWaitingThreads(this, result, value2);
    }
    hkJobQueue_unlockQueue(this, result);
}
}   // namespace ns_hkJobQueue_setWaitPolicy

// @f4 0x1418efc60  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:502
namespace ns_hkJobQueue_processAllJobs {
extern unsigned long hkMonitorStream_m_instance;

struct hkMonitorStream {
    struct TimerCommand {
        const char* command;
        unsigned time;
        unsigned time1;
    };
    TimerCommand *m_start, *m_end, *m_capacity, *m_capacityMinus16;
    void timer(const char* name) {
        if (m_end < m_capacityMinus16) {
            TimerCommand* entry = m_end;
            entry->command = name;
            entry->time = (unsigned)__rdtsc();
            m_end = entry + 1;
        }
    }
};

class hkExternalJobProfiler {
public:
    virtual ~hkExternalJobProfiler();
    virtual void onStartJob(int type, int subtype) = 0;
    virtual void onEndJob(int type) = 0;
};

class hkJobQueue {
public:
    enum JobStatus { GOT_NEXT_JOB };
    enum WaitStatus { WAIT_FOR_NEXT_JOB };
    struct __declspec(align(16)) JobQueueEntry {
        unsigned char m_jobSubType, m_jobType;
        unsigned char jobData[254];
    };
    struct hkJobHandlerFuncs {
        typedef JobStatus (*ProcessJob)(hkJobQueue&, JobQueueEntry&);
        ProcessJob* m_processJobFuncs;
        int m_numProcessJobFuncs;
        void *m_popJobFunc, *m_finishJobFunc;
    };
    char queueConfiguration[0x148];
    hkJobHandlerFuncs m_jobFuncs[15];
    void* m_threadPool;
    char m_customJobSetup[16];
    hkExternalJobProfiler* m_externalJobProfiler;
    JobStatus getNextJob(JobQueueEntry&, WaitStatus);
    JobStatus processAllJobs(bool addTimers);
};

// src: PC_PDB_2019 0x1418efc60
hkJobQueue::JobStatus hkJobQueue::processAllJobs(bool addTimers) {
    JobQueueEntry job;
    JobStatus status = getNextJob(job, WAIT_FOR_NEXT_JOB);
    while (status == GOT_NEXT_JOB) {
        int type = job.m_jobType;
        const char* name;
        switch (type) {
        case 0: case 1: case 13: name = "TtPhysics 2012"; break;
        case 2: name = "TtCollision Query"; break;
        case 3: name = "TtRayCast Query"; break;
        case 4: name = "TtAnimation Sample and Combine"; break;
        case 5: name = "TtAnimation Sample and Blend"; break;
        case 6: name = "TtAnimation Mapping"; break;
        case 7: name = "TtBehavior"; break;
        case 8: name = "TtCloth"; break;
        case 9: name = "TtDestruction"; break;
        case 11: name = "TtCharacter Proxy"; break;
        case 12: name = "TtVehicle"; break;
        case 14: name = "TtUserJob"; break;
        default: name = "TtOther"; break;
        }
        hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
        if (addTimers) stream->timer(name);
        if (m_externalJobProfiler) m_externalJobProfiler->onStartJob(type, job.m_jobSubType);
        status = m_jobFuncs[type].m_processJobFuncs[job.m_jobSubType](*this, job);
        if (m_externalJobProfiler) m_externalJobProfiler->onEndJob(type);
        if (addTimers) stream->timer("Et");
    }
    return status;
}
}   // namespace ns_hkJobQueue_processAllJobs

// @f4 0x1418efe80  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:1416
struct Data
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table
{
    uint8_t unk00[0x148];
    Data rows[1];
};

void hkJobQueue_registerJobHandler(Table* table, int index, Data* source)
{
    table->rows[index] = *source;
}

// @f4 0x1418efec0  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:852
namespace ns_hkJobQueue_addJob_hkJob {
class hkJobQueue;

struct JobQueueEntry
{
    uint8_t data[0x100];
};

void hkString_memCpy(JobQueueEntry* output, hkJob* source, uint16_t arg);
void hkJobQueue_addJob_JobQueueEntry(void* target, JobQueueEntry* buffer, uint32_t value);

void hkJobQueue_addJob_hkJob(hkJobQueue* target, hkJob& job, uint32_t priority)
{
    JobQueueEntry entry;
    hkString_memCpy(&entry, &job, job.m_size);
    hkJobQueue_addJob_JobQueueEntry(target, &entry, priority);
}
}   // namespace ns_hkJobQueue_addJob_hkJob

// @f4 0x1418eff10  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:839
void* hkJobQueue_addJobQueueLocked(void*, void*, void*, unsigned int);
void* hkJobQueue_lockQueue(void*, void*, int);
void hkJobQueue_unlockQueue(void*, void*);

void hkJobQueue_addJob_JobQueueEntry(void* apArg1, void* apArg2, int apArg3)
{
    void* __restrict result;
    {
        unsigned char tmp[544];
        result = hkJobQueue_lockQueue(apArg1, tmp, apArg3);
        hkJobQueue_addJobQueueLocked(apArg1, result, apArg2, apArg3);
    }
    hkJobQueue_unlockQueue(apArg1, result);
}

// @f4 0x1418eff80  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:821
int hkJobQueue_getQueueIndexForJob(void* self, void* key);
void hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront(void* entry, void* key);
void hkQueue_hkJobQueue_JobQueueEntry_enqueue(void* entry, void* key);
void hkJobQueue_checkQueueAndReleaseOneWaitingThread(void* self, int index, void* base);

void hkJobQueue_addJobQueueLocked(void* self, void* base, void* key, int flag)
{
    int index = hkJobQueue_getQueueIndexForJob(self, key);
    int64_t i = index;

    void* entry = (uint8_t*)base + (i * 2 + 7 + i) * 8;

    if (flag == 0)
        hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront(entry, key);
    else
        hkQueue_hkJobQueue_JobQueueEntry_enqueue(entry, key);

    hkJobQueue_checkQueueAndReleaseOneWaitingThread(self, index, base);
}

// @f4 0x1418f2130  Havok/common/base/container/queue/hkqueue.inl:84
namespace ns_hkQueue_hkJobQueue_JobQueueEntry_releaseMemory {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct JobQueueEntry
{
    uint8_t unknown000[0x10];
};

struct Queue
{
    JobQueueEntry* entries;
    uint32_t count;
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree(void* memory, uint32_t bytes);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* allocator;
};

void hkQueue_hkJobQueue_JobQueueEntry_releaseMemory(Queue* queue)
{
    uint32_t count = queue->count;
    if (count != 0)
    {
        JobQueueEntry* entries = queue->entries;
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        uint32_t bytes = count << 8;
        hkMemoryAllocator* allocator = data->allocator;
        allocator->blockFree(entries, bytes);
    }
}
}   // namespace ns_hkQueue_hkJobQueue_JobQueueEntry_releaseMemory

// @f4 0x1418f2170  Havok/common/base/container/queue/hkqueue.inl:94
namespace ns_hkQueue_hkJobQueue_JobQueueEntry_setCapacity {
class hkJobQueue
{
public:
    struct __declspec(align(16)) JobQueueEntry
    {
        unsigned char m_jobData[256];
    };
};

template <class T>
class hkQueue
{
public:
    void setCapacity(int capacity);

private:
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_size;
};

// Copies bytes; the byte count is a 32-bit parameter.
extern "C" void hkString_memCpy(void* destination, const void* source, int numBytes);

// src: PC_PDB_2019 0x1418f2170
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::setCapacity(int n)
{
    if (m_capacity >= n)
        return;

    const int doubledCapacity = m_capacity * 2;
    n = doubledCapacity >= n ? doubledCapacity : n;

    const int entryBytes = sizeof(hkJobQueue::JobQueueEntry);
    hkJobQueue::JobQueueEntry* data = static_cast<hkJobQueue::JobQueueEntry*>(
        hkMemoryRouter::getInstance().heap().blockAlloc(n * entryBytes));
    if (data && m_data)
    {
        if (m_size)
        {
            const int tail = m_tail;
            const int head = m_head;
            if (tail <= head)
            {
                const int firstRun = m_capacity - head;
                hkString_memCpy(data, m_data + head, firstRun * entryBytes);
                hkString_memCpy(data + firstRun, m_data, tail * entryBytes);
            }
            else
            {
                hkString_memCpy(data, m_data + head, m_size * entryBytes);
            }
        }
        m_head = 0;
        m_tail = m_size;
    }
    const int oldCapacity = m_capacity;
    if (oldCapacity)
    {
        hkJobQueue::JobQueueEntry* oldData = m_data;
        hkMemoryRouter::getInstance().heap().blockFree(oldData, oldCapacity * entryBytes);
    }
    m_data = data;
    m_capacity = n;
}
}   // namespace ns_hkQueue_hkJobQueue_JobQueueEntry_setCapacity
