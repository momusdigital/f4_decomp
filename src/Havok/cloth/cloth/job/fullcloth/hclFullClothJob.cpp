// Functions of Havok/cloth/cloth/job/fullcloth/hclFullClothJob in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "shared/hclOperator.h"
#include "types/hclWorld.h"

// @f4 0x141e1ffc0  Havok/cloth/cloth/job/fullcloth/hclFullClothJob.cpp:26
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Ot[]; // "Ot" timer object-name marker
extern const char str_Et[]; // "Et" timer end marker
extern const char str_TtExecute_Operators[]; // "TtExecute Operators"

enum hkJobType;

struct hkJob
{
    unsigned char m_jobSubType;
    unsigned char m_jobType;
    unsigned char m_jobSpuType;
    unsigned char m_padding[13];
};

class hkJobQueue
{
public:
    enum JobPriority { JOB_HIGH_PRIORITY, JOB_LOW_PRIORITY };
    enum WaitStatus { WAIT_FOR_NEXT_JOB, DO_NOT_WAIT_FOR_NEXT_JOB };
    enum JobStatus { GOT_NEXT_JOB, NO_JOBS_AVAILABLE, ALL_JOBS_FINISHED };

    struct JobQueueEntry : hkJob
    {
        unsigned char m_data[240];
    };

    JobStatus finishAddAndGetNextJob(hkJobType type, JobPriority priority, JobQueueEntry& job, WaitStatus wait);
    JobStatus finishJobAndGetNextJob(const JobQueueEntry* finishedJob, JobQueueEntry& nextJob, WaitStatus wait);
};


class hclClothInstance;

class hclOperatorExecutionData
{
public:
    char m_padding[8];
    hclWorld* m_world;
    hclClothInstance* m_clothInstance;
    void* m_buffer;
    char m_paddingBeforeTime[4];
    float m_executionTime;
};

class hclOperatorDispatcher
{
public:
    static void _dispatchCpu(const hclOperator* op, const hclOperatorExecutionData& executionData);
};

class hclClothState
{
public:
    char m_padding[0x18];
    const int* m_operators_m_data;
    int m_operators_m_size;
};

class hclClothData
{
public:
    char m_padding[0x10];
    uintptr_t m_name;
    char m_paddingBeforeOperators[0x30];
    const hclOperator** m_operators;
    char m_paddingBeforeSequences[8];
    const hclClothState** m_operatorSequences;
};

class hclClothInstance
{
public:
    void _preExecuteCloth(hclOperatorExecutionData& executionData);
    void _postExecuteCloth(hclOperatorExecutionData& executionData);

    char m_padding[0x10];
    const hclClothData* m_clothData;
    int m_operatorSequenceIndex;
};

// src: reasoned (per-thread Havok timer stream, read through TlsGetValue)
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_time1;
    };

    struct ObjectNameCommand : TimerCommand
    {
        const char* m_objectName;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

extern uint64_t hkStopwatch_getTickCounter(); // hkStopwatch::getTickCounter
extern uint64_t hkStopwatch_getTicksPerSecond(); // hkStopwatch::getTicksPerSecond

class hkStopwatch
{
public:
    hkStopwatch(const char* name = 0)
        : m_name(name)
    {
        reset();
    }

    void reset()
    {
        m_ticks_at_start = 0;
        m_ticks_total = 0;
        m_ticks_at_split = 0;
        m_split_total = 0;
        m_running_flag = false;
        m_num_timings = 0;
    }

    void start();
    void stop();
    uint64_t getElapsedTicks() const;
    float getElapsedSeconds() const;

protected:
    static float divide64(uint64_t elapsedTicks, uint64_t ticksPerSecond);

    uint64_t m_ticks_at_start;
    uint64_t m_ticks_total;
    uint64_t m_ticks_at_split;
    uint64_t m_split_total;
    bool m_running_flag;
    int m_num_timings;
    const char* m_name;
};

// @f4-second-body 0x1419c8110
inline void hkStopwatch::start()
{
    m_running_flag = true;
    m_ticks_at_start = hkStopwatch_getTickCounter();
    m_ticks_at_split = m_ticks_at_start;
}

// @f4-second-body 0x1419c8130
inline void hkStopwatch::stop()
{
    m_running_flag = false;
    uint64_t ticksNow = hkStopwatch_getTickCounter();
    m_ticks_total += ticksNow - m_ticks_at_start;
    m_split_total += ticksNow - m_ticks_at_split;
    ++m_num_timings;
}

// @f4-second-body 0x1419c7c40
inline uint64_t hkStopwatch::getElapsedTicks() const
{
    uint64_t ticks = m_ticks_total;
    if (m_running_flag)
    {
        ticks += hkStopwatch_getTickCounter() - m_ticks_at_start;
    }
    return ticks;
}

// @f4-second-body 0x1419c7c00
inline float hkStopwatch::getElapsedSeconds() const
{
    return divide64(getElapsedTicks(), hkStopwatch_getTicksPerSecond());
}

// src: reasoned (the job entry viewed as the cloth job; execution data follows the 16-byte hkJob header)
struct hclFullClothJob : public hkJob
{
    hclOperatorExecutionData m_executionData;
};

// src: PC_PDB_2019 0x141e1ffc0
hkJobQueue::JobStatus hclFullClothJobCpu(hkJobQueue& jobQueue, hkJobQueue::JobQueueEntry& jobInOut)
{
    hclFullClothJob& job = static_cast<hclFullClothJob&>(static_cast<hkJob&>(jobInOut));
    hclClothInstance* instance = job.m_executionData.m_clothInstance;
    const hclClothData* clothData = instance->m_clothData;
    const int sequenceIndex = instance->m_operatorSequenceIndex;
    const hclClothState* sequence = clothData->m_operatorSequences[sequenceIndex];

    if (job.m_executionData.m_world->_reusingBuffers())
    {
        void* buffer = job.m_executionData.m_world->_getNextAvailableBuffer();
        job.m_executionData.m_buffer = buffer;
        if (!buffer)
        {
            return jobQueue.finishAddAndGetNextJob(static_cast<hkJobType>(jobInOut.m_jobType),
                hkJobQueue::JOB_LOW_PRIORITY, jobInOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
        }
    }

    hkStopwatch stopwatch;
    stopwatch.start();

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorStream* objectStream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
        const hclClothInstance* cloth = job.m_executionData.m_clothInstance;
        hkMonitorStream::ObjectNameCommand* command =
            reinterpret_cast<hkMonitorStream::ObjectNameCommand*>(objectStream->m_end);
        command->m_commandAndMonitor = str_Ot;
        command->m_objectName = reinterpret_cast<const char*>(cloth->m_clothData->m_name & ~uintptr_t(1));
        const uint64_t ticks = __rdtsc();
        const unsigned long tlsIndex = hkMonitorStream_m_instance; // the timer macro reads the TLS slot again before the store
        command->m_time0 = static_cast<uint32_t>(ticks);
        static_cast<hkMonitorStream*>(TlsGetValue(tlsIndex))->m_end = reinterpret_cast<char*>(command + 1);
    }

    job.m_executionData.m_clothInstance->_preExecuteCloth(job.m_executionData);

    stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->m_end);
        command->m_commandAndMonitor = str_TtExecute_Operators;
        command->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(command + 1);
    }

    for (int i = 0; i < sequence->m_operators_m_size; ++i)
    {
        const hclOperator* op = clothData->m_operators[sequence->m_operators_m_data[i]];
        hclOperatorDispatcher::_dispatchCpu(op, job.m_executionData);
    }

    stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->m_end);
        command->m_commandAndMonitor = str_Et;
        command->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(command + 1);
    }

    stopwatch.stop();
    job.m_executionData.m_executionTime = stopwatch.getElapsedSeconds();
    job.m_executionData.m_clothInstance->_postExecuteCloth(job.m_executionData);

    stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->m_end);
        command->m_commandAndMonitor = str_Et;
        command->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(command + 1);
    }

    return jobQueue.finishJobAndGetNextJob(&jobInOut, jobInOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}
