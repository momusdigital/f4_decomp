// Functions of Havok/behavior/behavior/multithreaded/hkbBehaviorJobQueueUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include <new>
#include <emmintrin.h>

// @f4 0x141e1a810  Havok/behavior/behavior/multithreaded/hkbBehaviorJobQueueUtils.cpp:67
namespace ns_hkbBehaviorJobQueueUtils_registerWithJobQueue {
// src: PC_PDB_2019 0x141e1a810
// hkbBehaviorJobQueueUtils::registerWithJobQueue: fills the behaviour job's process
// function table and registers the behaviour job handlers with the job queue.

enum hkJobType
{
    HK_JOB_TYPE_BEHAVIOR = 7
};

class hkJobQueue
{
public:
    enum JobPopFuncResult
    {
        JOB_POP_RESULT_DONE = 0
    };

    enum JobStatus
    {
        JOB_STATUS_DONE = 0
    };

    struct DynamicData
    {
    };

    struct JobQueueEntry
    {
    };

    struct hkJobHandlerFuncs
    {
        void** m_processFuncs;      // 0x00
        int m_numProcessFuncs;      // 0x08
        void* m_popJobFunc;         // 0x10
        void* m_finishJobFunc;      // 0x18
    };

    void registerJobHandler(hkJobType eType, hkJobHandlerFuncs funcs);
};

struct hkbBehaviorJobQueueUtils
{
    static hkJobQueue::JobPopFuncResult popBehaviorJob(hkJobQueue& arQueue, hkJobQueue::DynamicData* apData,
                                                       hkJobQueue::JobQueueEntry& arEntry,
                                                       hkJobQueue::JobQueueEntry& arOther);
    static void registerWithJobQueue(hkJobQueue* jobQueue);
};

struct hkbCpuBehaviorJob
{
    static hkJobQueue::JobStatus processGenerateBehaviorGraphJob(hkJobQueue& arQueue,
                                                                 hkJobQueue::JobQueueEntry& arEntry);
    static hkJobQueue::JobStatus processUpdateCharacterJob(hkJobQueue& arQueue,
                                                           hkJobQueue::JobQueueEntry& arEntry);
};

extern void* s_behaviorProcessFuncs[3];      // the behaviour process function table
extern char hkbBehaviorJobQueueUtils_finishBehaviorJob_address[];        // the behaviour job's finish function
extern char hkbCpuBehaviorJob_processGenerateNodesJob[];        // the second behaviour process function

void hkbBehaviorJobQueueUtils::registerWithJobQueue(hkJobQueue* jobQueue)
{
    hkJobQueue::hkJobHandlerFuncs jobHandlerFuncs;
    jobHandlerFuncs.m_numProcessFuncs = 3;
    jobHandlerFuncs.m_popJobFunc = (void*)&hkbBehaviorJobQueueUtils::popBehaviorJob;
    jobHandlerFuncs.m_finishJobFunc = hkbBehaviorJobQueueUtils_finishBehaviorJob_address;
    jobHandlerFuncs.m_processFuncs = s_behaviorProcessFuncs;

    s_behaviorProcessFuncs[0] = (void*)&hkbCpuBehaviorJob::processGenerateBehaviorGraphJob;
    s_behaviorProcessFuncs[1] = hkbCpuBehaviorJob_processGenerateNodesJob;
    s_behaviorProcessFuncs[2] = (void*)&hkbCpuBehaviorJob::processUpdateCharacterJob;

    jobQueue->registerJobHandler(HK_JOB_TYPE_BEHAVIOR, jobHandlerFuncs);
}
}   // namespace ns_hkbBehaviorJobQueueUtils_registerWithJobQueue

// @f4 0x141e1a8a0  Havok/behavior/behavior/multithreaded/hkbBehaviorJobQueueUtils.cpp:21
namespace ns_hkbBehaviorJobQueueUtils_popBehaviorJob {
struct hkJobQueue
{
    struct DynamicData;
    struct JobQueueEntry;
    enum JobPopFuncResult
    {
        JOB_QUEUE_RESULT_OK = 0
    };
};

struct hkJobQueue::JobQueueEntry
{
    char data[0x100];
};


struct hkbBehaviorJobQueueUtils
{
    static hkJobQueue::JobPopFuncResult popBehaviorJob(hkJobQueue& queue, hkJobQueue::DynamicData* data, hkJobQueue::JobQueueEntry& jobIn, hkJobQueue::JobQueueEntry& jobOut);
};

// src: PC_PDB_2019 0x141e1a8a0
hkJobQueue::JobPopFuncResult hkbBehaviorJobQueueUtils::popBehaviorJob(hkJobQueue& queue, hkJobQueue::DynamicData* data, hkJobQueue::JobQueueEntry& jobIn, hkJobQueue::JobQueueEntry& jobOut)
{
    memcpy(&jobOut, &jobIn, sizeof(hkJobQueue::JobQueueEntry));
    return hkJobQueue::JOB_QUEUE_RESULT_OK;
}
}   // namespace ns_hkbBehaviorJobQueueUtils_popBehaviorJob

// @f4 0x141e1a940  Havok/behavior/behavior/multithreaded/hkbBehaviorJobQueueUtils.cpp:33
// Same code as 0x142302720 (matched). Original name unknown.
int hkbBehaviorJobQueueUtils_finishBehaviorJob(void* self) { return 1; }
