// Functions of Havok/cloth/cloth/job/operatorsequence/hclOperatorSequenceJobCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hclOperator.h"
#include "types/hclClothInstance.h"

// @f4 0x141e20360  Havok/cloth/cloth/job/operatorsequence/hclOperatorSequenceJobCpu.cpp:57
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MONITOR_ADD_VALUE")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_BEGIN_OBJECT_NAME")
#pragma push_macro("HK_TIMER_END")
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, hkJobQueue.h (hkJobType, hkJobSpuType, hkJob)
enum hkJobType
{
    HK_JOB_TYPE_DYNAMICS,
    HK_JOB_TYPE_COLLIDE,
    HK_JOB_TYPE_COLLISION_QUERY,
    HK_JOB_TYPE_RAYCAST_QUERY,
    HK_JOB_TYPE_ANIMATION_SAMPLE_AND_COMBINE,
    HK_JOB_TYPE_ANIMATION_SAMPLE_AND_BLEND,
    HK_JOB_TYPE_ANIMATION_MAPPING,
    HK_JOB_TYPE_BEHAVIOR,
    HK_JOB_TYPE_CLOTH,
    HK_JOB_TYPE_DESTRUCTION,
    HK_JOB_TYPE_UNIT_TEST,
    HK_JOB_TYPE_CHARACTER_PROXY,
    HK_JOB_TYPE_VEHICLE,
    HK_JOB_TYPE_COLLIDE_STATIC_COMPOUND,
    HK_JOB_TYPE_HAVOK_MAX,
    HK_JOB_TYPE_USER_0 = HK_JOB_TYPE_HAVOK_MAX,
    HK_JOB_TYPE_MAX
};

enum hkJobSpuType
{
    HK_JOB_SPU_TYPE_INVALID,
    HK_JOB_SPU_TYPE_ENABLED,
    HK_JOB_SPU_TYPE_DISABLED
};

struct hkJob
{
    __declspec(align(16)) uint8_t m_jobSubType;
    hkEnum<hkJobType, hkUint8> m_jobType;
    hkEnum<hkJobSpuType, hkUint8> m_jobSpuType;
    uint16_t m_size;
    int16_t m_threadAffinity;
};

class hclWorld;

// src: PDB 1.10.155 (member layout)
class hclOperatorExecutionData
{
public:
    float m_timeStep;
    uint8_t unknown004[4];
    hclWorld* m_world;
    hclClothInstance* m_clothInstance;
    void* m_runtimeBuffer;
    uint8_t m_onTheFlyNotifications;
    uint8_t unknown021[3];
    float m_stateTiming;
};

// src: PDB 1.10.155 (member layout)
struct hclJob : hkJob
{
    hclOperatorExecutionData m_executionData;
    uint8_t unknown038[8];
};

struct hclClothRunTimeSequence;

// src: PDB 1.10.155 (member layout)
struct hclOperatorSequenceJob : hclJob
{
    int m_currentOperator;
    const hclClothRunTimeSequence* m_runtimeSequence;
    const char* m_clothNamePpu;
    uint8_t unknown058[8];
};

extern uint32_t hkMonitorStream_m_instance;   // hkMonitorStream thread-local slot

// src: Havok 2014.1.0 SDK, hkMonitorStream.h (hkMonitorStream and its commands)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : Command
    {
        uint32_t m_time0;
        uint32_t m_time1;

        void setTime() { m_time0 = (uint32_t)__rdtsc(); }
    };

    struct TimerBeginObjectNameCommand : TimerCommand
    {
        const char* m_objectName;
    };

    struct AddValueCommand : Command
    {
        float m_value;
    };

    static hkMonitorStream* getInstancePtr() { return (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance); }
    static hkMonitorStream& getInstance() { return *getInstancePtr(); }

    char* getEnd() { return m_end; }
    char* getCapacityMinus16() { return m_capacityMinus16; }
    hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    void setEnd(char* ptr) { m_end = ptr; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, hkMonitorStream.inl (timer macros)
#define HK_TIMER_BEGIN_OBJECT_NAME(STREAM, OBJECT_NAME) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerBeginObjectNameCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = "O" "t"; h->m_objectName = OBJECT_NAME; h->setTime(); (STREAM).setEnd((char*)(h + 1)); } }
#define HK_TIMER_BEGIN(NAME) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "T" "t" NAME; h->setTime(); mStream.setEnd((char*)(h + 1)); } }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "E" "t" ""; h->setTime(); mStream.setEnd((char*)(h + 1)); } }
#define HK_MONITOR_ADD_VALUE(NAME, VALUE) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::AddValueCommand* __restrict h = reinterpret_cast<hkMonitorStream::AddValueCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "M" "i" NAME; h->m_value = VALUE; mStream.setEnd((char*)(h + 1)); } }

// src: PDB 1.10.155 (member layout; the entry fields this function touches)
struct hclClothRunTimeSequence
{
    struct Entry
    {
        const hclOperator* m_operator;
        uint8_t unknown008[2];
        uint16_t unknown00a;
        uint8_t unknown00c[4];
    };

    static void* operator new(unsigned __int64 nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)sizeof(hclClothRunTimeSequence)); }
    static void operator delete(void* p, unsigned __int64 nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes); }

    hclClothRunTimeSequence(const hclOperatorExecutionData& data);

    Entry m_entries[100];
    uint32_t m_numEntries;
};

unsigned __int64 hkStopwatch_getTickCounter();   // hkStopwatch::getTickCounter (src: PDB 1.10.155)
unsigned __int64 hkStopwatch_getTicksPerSecond();   // hkStopwatch::getTicksPerSecond (src: PDB 1.10.155)

// src: Havok 2014.1.0 SDK, hkStopwatch.h (secondsFromTicks, divide64)
class hkStopwatch
{
public:
    static float secondsFromTicks(unsigned __int64 ticks) { return divide64(ticks, hkStopwatch_getTicksPerSecond()); }

protected:
    static float divide64(unsigned __int64 numerator, unsigned __int64 denominator);
};

// src: PDB 1.10.155 (methods)
class hclWorld
{
public:
    bool _reusingBuffers() const;
    void* _getNextAvailableBuffer();
};


// src: PDB 1.10.155 (method)
class hclOperatorDispatcher
{
public:
    static void _dispatchCpu(const hclOperator* op, const hclOperatorExecutionData& data);
};

// src: Havok 2014.1.0 SDK, hkJobQueue.h (hkJobQueue)
class hkJobQueue
{
public:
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

    enum JobStatus
    {
        JOB_INVALID = -1,
        GOT_NEXT_JOB,
        NO_JOBS_AVAILABLE,
        ALL_JOBS_FINISHED,
        JOBS_AVAILABLE_BUT_NOT_FOR_CURRENT_ELF,
        SPU_QUIT_ELF
    };

    struct JobQueueEntry : hkJob
    {
        uint8_t m_data[256 - sizeof(hkJob)];
    };

    JobStatus finishAddAndGetNextJob(hkJobType oldJobType, JobPriority priority, JobQueueEntry& jobInOut, WaitStatus waitStatus);
    JobStatus finishJobAndGetNextJob(const JobQueueEntry* oldJob, JobQueueEntry& jobOut, WaitStatus waitStatus);
};

// src: PC_PDB_2019 0x141e20360
hkJobQueue::JobStatus hclOperatorSequenceJobCpu(hkJobQueue& jobQueue, hkJobQueue::JobQueueEntry& jobInOut)
{
    const hclClothRunTimeSequence* runtimeSequence = reinterpret_cast<hclOperatorSequenceJob&>(jobInOut).m_runtimeSequence;
    hclOperatorSequenceJob& job = reinterpret_cast<hclOperatorSequenceJob&>(jobInOut);
    bool finished = false;
    bool failed = false;
    unsigned __int64 startTicks = hkStopwatch_getTickCounter();

    while (true)
    {
        HK_TIMER_BEGIN_OBJECT_NAME(hkMonitorStream::getInstance(), job.m_clothNamePpu);

        if (job.m_currentOperator == -1)
        {
            if (job.m_executionData.m_world->_reusingBuffers())
            {
                job.m_executionData.m_runtimeBuffer = job.m_executionData.m_world->_getNextAvailableBuffer();
                if (!job.m_executionData.m_runtimeBuffer)
                {
                    failed = true;
                }
            }

            if (!failed)
            {
                job.m_executionData.m_clothInstance->_preExecuteCloth(job.m_executionData);
                void* memory = hkMemoryRouter::getInstance().heap().blockAlloc((int)sizeof(hclClothRunTimeSequence));

                if (memory)
                {
                    runtimeSequence = ::new (reinterpret_cast<hkPlacementNewArg*>(memory)) hclClothRunTimeSequence(job.m_executionData);
                }
                else
                {
                    runtimeSequence = 0;
                }

                job.m_runtimeSequence = runtimeSequence;
            }
        }
        else if (job.m_currentOperator >= (int)runtimeSequence->m_numEntries)
        {
            job.m_executionData.m_stateTiming += hkStopwatch::secondsFromTicks(hkStopwatch_getTickCounter() - startTicks);
            job.m_executionData.m_clothInstance->_postExecuteCloth(job.m_executionData);
            const hclClothRunTimeSequence* sequence = job.m_runtimeSequence;   // measured without this local: 817 bytes; with it: 818 bytes
            finished = true;

            if (sequence)
            {
                hkMemoryRouter::getInstance().heap().blockFree((void*)sequence, (int)sizeof(hclClothRunTimeSequence));
            }
        }
        else
        {
            HK_TIMER_BEGIN("Execute Operators");
            hclOperatorDispatcher::_dispatchCpu(runtimeSequence->m_entries[job.m_currentOperator].m_operator, job.m_executionData);
            HK_TIMER_END();
        }

        HK_TIMER_END();

        if (!finished && !failed)
        {
            ++job.m_currentOperator;
            job.m_jobSpuType = runtimeSequence->m_entries[job.m_currentOperator].unknown00a ? HK_JOB_SPU_TYPE_ENABLED : HK_JOB_SPU_TYPE_DISABLED;

            if (job.m_jobSpuType == HK_JOB_SPU_TYPE_ENABLED)
            {
                hkJobType jobType = job.m_jobType;   // measured without this local: 787 bytes; with it: 818 bytes
                job.m_executionData.m_stateTiming += hkStopwatch::secondsFromTicks(hkStopwatch_getTickCounter() - startTicks);
                return jobQueue.finishAddAndGetNextJob(jobType, hkJobQueue::JOB_LOW_PRIORITY, jobInOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
            }
        }
        else if (failed)
        {
            HK_MONITOR_ADD_VALUE("[Num SimBuffer Waits]", 1);
            return jobQueue.finishAddAndGetNextJob(job.m_jobType, hkJobQueue::JOB_LOW_PRIORITY, jobInOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
        }
        else
        {
            return jobQueue.finishJobAndGetNextJob(&jobInOut, jobInOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
        }
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MONITOR_ADD_VALUE")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_BEGIN_OBJECT_NAME")
#pragma pop_macro("HK_TIMER_END")
