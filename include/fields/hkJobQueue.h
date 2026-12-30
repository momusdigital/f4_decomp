#pragma once
// The members of hkJobQueue by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkJobQueue
{
    void *m_criticalSection_m_section_DebugInfo;   // 0x00
    long m_criticalSection_m_section_LockCount;   // 0x08
    long m_criticalSection_m_section_RecursionCount;   // 0x0c
    void *m_criticalSection_m_section_OwningThread;   // 0x10
    void *m_criticalSection_m_section_LockSemaphore;   // 0x18
    unsigned __int64 m_criticalSection_m_section_SpinCount;   // 0x20
    void *m_data;   // 0x28
    void *m_popJobFunc;   // 0x30
    void *m_finishJobFunc;   // 0x38
    int m_numJobTypes;   // 0x40
    int m_cpuCacheQueuesBegin;   // 0x44
    int m_cpuCustomQueuesBegin;   // 0x48
    int m_cpuTypesQueuesBegin;   // 0x4c
    int m_numJobQueues;   // 0x50
    char pad54[0x10];
    int m_numCustomJobs;   // 0x64
    int m_cpuSemaphoreBegin;   // 0x68
    int m_directMapSemaphoreEnd;   // 0x6c
    int m_masterThreadQueue;   // 0x70
    char pad74[0x4];
    int m_hwSetup_m_cellRules;   // 0x78
    char m_hwSetup_m_noSpu_m_bool;   // 0x7c
    char pad7d[0x3];
    int m_hwSetup_m_spuSchedulePolicy;   // 0x80
    int m_hwSetup_m_numCpuThreads;   // 0x84
    void *m_hwSetup_m_threadIdsSharingCaches_m_data;   // 0x88
    int m_hwSetup_m_threadIdsSharingCaches_m_size;   // 0x90
    int m_hwSetup_m_threadIdsSharingCaches_m_capacityAndFlags;   // 0x94
    char m_queryRulesAreUpdated_m_bool;   // 0x98
    char pad99[0x2f];
    int m_numQueueSemaphores;   // 0xc8
    char padcc[0x25c];
    void *m_threadPool;   // 0x328
    void *m_customJobSetup_m_data;   // 0x330
    int m_customJobSetup_m_size;   // 0x338
    int m_customJobSetup_m_capacityAndFlags;   // 0x33c
    void *m_externalJobProfiler;   // 0x340
    char pad348[0x8];
};
}
