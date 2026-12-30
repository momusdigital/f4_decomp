// Functions of Havok/common/base/thread/jobqueue/hkJobQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <Windows.h>
#include "types/hkSemaphore.h"

// @f4 0x1418eef60  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:120
#pragma push_macro("CUSTOM_JOB_TYPE_MAX")
#pragma push_macro("HK_MAX_NUM_THREADS")
#pragma push_macro("MAX_NUM_CPU_THREADS")
#pragma push_macro("MAX_NUM_QUEUES")
#pragma push_macro("MAX_NUM_THREAD_TYPES")
namespace ns_hkJobQueue_ctor {
// Windows critical section (the kit has no windows.h)
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
	public:

		hkCriticalSection( int spinCount = 0);
		inline ~hkCriticalSection();

	protected:

		_RTL_CRITICAL_SECTION m_section;
};

inline hkCriticalSection::~hkCriticalSection()
{
	DeleteCriticalSection(&m_section );
}

class hkSemaphoreBusyWait;
class hkSpuThreadPool;

// hkThreadNumber (HK_THREAD_LOCAL(int) in hkJobQueue.h); the symbol map has no name for it
extern hkThreadLocalData<int> hkThreadNumber;

// Havok 2014.1 hkConfigThread.h
#define HK_MAX_NUM_THREADS 12

// Havok 2014.1 hkJobQueue.h, hkQueue.h, only what this function uses.
typedef hkUint8 hkJobSubType;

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
	hkJob() {}

	__declspec(align(16)) hkJobSubType m_jobSubType;
	hkEnum<hkJobType, hkUint8> m_jobType;
	hkEnum<hkJobSpuType, hkUint8> m_jobSpuType;
	hkUint16 m_size;
	hkInt16 m_threadAffinity;
};

class hkExternalJobProfiler;

template <typename T>
class hkQueue
{
	public:

		hkQueue();
		~hkQueue();

		T* m_data;
		int m_capacity;
		int m_head;
		int m_tail;
		int m_elementsInUse;
};

struct hkJobQueueHwSetup
{
	hkJobQueueHwSetup();

	enum CellRules
	{
		PPU_CAN_TAKE_SPU_TASKS,
		PPU_CANNOT_TAKE_SPU_TASKS
	};

	CellRules m_cellRules;
	hkBool m_noSpu;

	enum SpuSchedulePolicy
	{
		SEMAPHORE_WAIT_OR_SWITCH_ELF,
		RULE_BASED_QUIT_OR_TIMEOUT
	};

	SpuSchedulePolicy m_spuSchedulePolicy;
	int m_numCpuThreads;
	hkArray< hkArray<int> > m_threadIdsSharingCaches;
};

struct hkJobQueueCinfo
{
	hkJobQueueHwSetup m_jobQueueHwSetup;
	int m_maxNumJobTypes;
};

class hkJobQueue
{
	public:

		#define	CUSTOM_JOB_TYPE_MAX 2
		#define MAX_NUM_THREAD_TYPES CUSTOM_JOB_TYPE_MAX + 2 + 1
		#define MAX_NUM_CPU_THREADS HK_MAX_NUM_THREADS
		#define MAX_NUM_QUEUES MAX_NUM_THREAD_TYPES + HK_JOB_TYPE_MAX

		typedef int QueueIndex;

		enum { JOB_QUEUE_ENTRY_SIZE = 256 };

		struct JobQueueEntry : public hkJob
		{
			JobQueueEntry() {}

			hkUchar m_data[ JOB_QUEUE_ENTRY_SIZE - sizeof(hkJob) ];
		};

		typedef hkQueue<JobQueueEntry> Queue;

		enum WaitPolicy
		{
			WAIT_UNTIL_ALL_WORK_COMPLETE,
			WAIT_INDEFINITELY
		};

		struct DynamicData
		{
			__forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(DynamicData)); return obj; }

			__declspec(align(16)) hkInt16 m_numActiveJobs[HK_JOB_TYPE_MAX];
			int m_masterThreadFinishingFlags;
			WaitPolicy m_waitPolicy;
			hkBool m_outOfMemory;
			hkUint16 m_numThreadsWaiting[MAX_NUM_THREAD_TYPES];
			Queue m_jobQueue[MAX_NUM_QUEUES];
		};

		enum JobPopFuncResult
		{
			POP_QUEUE_ENTRY,
			DO_NOT_POP_QUEUE_ENTRY
		};

		typedef JobPopFuncResult (__cdecl *JobPopFunc)( hkJobQueue& queue, hkJobQueue::DynamicData* data, JobQueueEntry& jobIn, JobQueueEntry& jobOut );

		enum JobCreationStatus
		{
			JOB_CREATED,
			NO_JOB_CREATED
		};

		struct JobQueueEntryInput
		{
			hkPadSpu<hkUint32>	m_jobPriority;
			JobQueueEntry		m_job;
		};

		typedef JobCreationStatus (__cdecl *FinishJobFunc)( hkJobQueue& queue, DynamicData* data, const JobQueueEntry& jobIn, JobQueueEntryInput& newJobCreatedOut );

		enum JobStatus
		{
			JOB_INVALID = -1,
			GOT_NEXT_JOB,
			NO_JOBS_AVAILABLE,
			ALL_JOBS_FINISHED,
			JOBS_AVAILABLE_BUT_NOT_FOR_CURRENT_ELF,
			SPU_QUIT_ELF
		};

		typedef JobStatus (__cdecl *ProcessJobFunc)( hkJobQueue& jobQueue, JobQueueEntry& jobInOut );

		struct hkJobHandlerFuncs
		{
			ProcessJobFunc* m_processJobFuncs;
			int	m_numProcessJobFuncs;
			JobPopFunc m_popJobFunc;
			FinishJobFunc m_finishJobFunc;

			__forceinline void initProcessJobFuncs( ProcessJobFunc* processJobFuncs, int numProcessJobFuncs)
			{
				m_processJobFuncs = processJobFuncs;
				m_numProcessJobFuncs = numProcessJobFuncs;
			}
		};

	public:

		hkJobQueue( const hkJobQueueCinfo& cinfo );
		~hkJobQueue();

		void updateJobQueryRules();

	public:

		__declspec(align(16)) hkCriticalSection m_criticalSection;

		DynamicData* m_data;

		JobPopFunc m_popJobFunc;
		FinishJobFunc m_finishJobFunc;

	public:

		const int m_numJobTypes;

		int m_cpuCacheQueuesBegin;
		int m_cpuCustomQueuesBegin;
		int m_cpuTypesQueuesBegin;
		int m_numJobQueues;

		struct CustomJobType
		{
			hkJobType m_jobType;
			hkUint8 m_jobSubType;
			hkUint8 m_queueId;
		};

		CustomJobType m_customJobs[CUSTOM_JOB_TYPE_MAX];

		int m_numCustomJobs;
		int m_cpuSemaphoreBegin;
		int m_directMapSemaphoreEnd;
		int m_masterThreadQueue;

		hkJobQueueHwSetup m_hwSetup;

		hkBool m_queryRulesAreUpdated;

		hkSemaphoreBusyWait* m_queueSemaphores[ MAX_NUM_THREAD_TYPES ];
		int m_numQueueSemaphores;

		hkInt8 m_nextQueueToGet  [MAX_NUM_THREAD_TYPES][MAX_NUM_QUEUES + 2];

		hkInt8 m_cpuThreadIndexToSemaphoreIndex[ MAX_NUM_CPU_THREADS ];

		hkJobHandlerFuncs m_jobFuncs[HK_JOB_TYPE_MAX];

		hkSpuThreadPool* m_threadPool;

		struct CustomJobTypeSetup
		{
			hkJobType m_jobType;
			hkUint8 m_jobSubType;
			int m_threadId;
		};

		hkArray<CustomJobTypeSetup> m_customJobSetup;
		hkExternalJobProfiler* m_externalJobProfiler;
};

// File-static callbacks of hkJobQueue.cpp (no names in the symbol map)
hkJobQueue::JobPopFuncResult __cdecl defaultPopDispatchFunc( hkJobQueue& queue, hkJobQueue::DynamicData* data, hkJobQueue::JobQueueEntry& jobIn, hkJobQueue::JobQueueEntry& jobOut );
hkJobQueue::JobCreationStatus __cdecl defaultFinishDispatchFunc( hkJobQueue& queue, hkJobQueue::DynamicData* data, const hkJobQueue::JobQueueEntry& jobIn, hkJobQueue::JobQueueEntryInput& newJobCreatedOut );
hkJobQueue::JobPopFuncResult __cdecl hkDefaultPopJobFunc( hkJobQueue& queue, hkJobQueue::DynamicData* data, hkJobQueue::JobQueueEntry& jobIn, hkJobQueue::JobQueueEntry& jobOut );
hkJobQueue::JobCreationStatus __cdecl hkDefaultFinishJobFunc( hkJobQueue& queue, hkJobQueue::DynamicData* data, const hkJobQueue::JobQueueEntry& jobIn, hkJobQueue::JobQueueEntryInput& newJobCreatedOut );

// Sets up the queue: shared data, per job type handlers and the default callbacks.
// src: PC_PDB_2019 0x1418eef60
hkJobQueue::hkJobQueue( const hkJobQueueCinfo& cinfo )
:	m_criticalSection(0)
,	m_numJobTypes(cinfo.m_maxNumJobTypes)
,	m_externalJobProfiler(0)
{
	hkThreadNumber.setData(0);

	m_data = new DynamicData;
	m_queryRulesAreUpdated = false;
	m_data->m_outOfMemory = false;
	m_data->m_waitPolicy = WAIT_UNTIL_ALL_WORK_COMPLETE;
	m_hwSetup = cinfo.m_jobQueueHwSetup;

	m_data->m_masterThreadFinishingFlags = 0;
	for (int i = 0; i < m_numJobTypes; i++)
	{
		m_jobFuncs[i].m_numProcessJobFuncs = 0;
		m_jobFuncs[i].m_processJobFuncs = 0;
		m_jobFuncs[i].m_popJobFunc = hkDefaultPopJobFunc;
		m_jobFuncs[i].m_finishJobFunc = hkDefaultFinishJobFunc;
		m_data->m_numActiveJobs[i] = 0;
		m_data->m_masterThreadFinishingFlags |= (1 << i);
	}

	m_numQueueSemaphores = 0;
	m_threadPool = 0;
	m_popJobFunc = defaultPopDispatchFunc;
	m_finishJobFunc = defaultFinishDispatchFunc;

	for (int i = 0; i < MAX_NUM_THREAD_TYPES; i++)
	{
		m_queueSemaphores[i] = 0;
	}

	updateJobQueryRules();
}
}   // namespace ns_hkJobQueue_ctor
#pragma pop_macro("CUSTOM_JOB_TYPE_MAX")
#pragma pop_macro("HK_MAX_NUM_THREADS")
#pragma pop_macro("MAX_NUM_CPU_THREADS")
#pragma pop_macro("MAX_NUM_QUEUES")
#pragma pop_macro("MAX_NUM_THREAD_TYPES")

// @f4 0x1418ef120  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:189
namespace ns_hkJobQueue_dtor {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hkCriticalSection {
public:
    __forceinline ~hkCriticalSection() { DeleteCriticalSection(&m_section); }

private:
    CRITICAL_SECTION m_section;
};

class hkSemaphore {
public:
    ~hkSemaphore();
    __forceinline void operator delete(void* semaphore, size_t size)
    {
        hkMemoryRouter& router = *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router.heap().blockFree(semaphore, static_cast<int>(size));
    }

private:
    HANDLE m_semaphore;
};

template <class T>
class hkQueue {
public:
    ~hkQueue();

private:
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_size;
};

struct hkJobQueueHwSetup {
    ~hkJobQueueHwSetup();

private:
    char m_hardwareSetup[0x20];
};

class hkJobQueue {
public:
    struct __declspec(align(16)) JobQueueEntry {
        hkUint8 m_jobData[256];
    };

    ~hkJobQueue();

private:
    struct DynamicData {
        __forceinline void operator delete(void* data, size_t size)
        {
            hkMemoryRouter& router = *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            router.heap().blockFree(data, static_cast<int>(size));
        }

        char m_dynamicState[0x38];
        hkQueue<JobQueueEntry> m_jobQueues[20];
        char m_dynamicStateTail[8];
    };

    struct JobTypeInfo {
        hkUint32 m_jobTypeData[3];
    };

    struct JobTypeArray : hkArrayBase<JobTypeInfo> {
        __forceinline ~JobTypeArray() { _clearAndDeallocate(hkContainerHeapAllocator_s_alloc); }
    };

    hkCriticalSection m_criticalSection;
    DynamicData* m_data;
    char m_queueState[0x48];
    hkJobQueueHwSetup m_hwSetup;
    bool m_ownsSemaphores;
    hkSemaphore* m_semaphores[5];
    char m_queueStateAfterSemaphores[0x268];
    JobTypeArray m_jobTypes;
};

// src: PC_PDB_2019 0x1418ef120
hkJobQueue::~hkJobQueue()
{
    delete m_data;
    if (m_ownsSemaphores) {
        for (int i = 0; i < 5; ++i)
            delete m_semaphores[i];
    }
}
}   // namespace ns_hkJobQueue_dtor

// @f4 0x1418ef4c0  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:240
#pragma push_macro("CUSTOM_JOB_TYPE_MAX")
#pragma push_macro("HK_MAX_NUM_THREADS")
#pragma push_macro("MAX_NUM_CPU_THREADS")
#pragma push_macro("MAX_NUM_QUEUES")
#pragma push_macro("MAX_NUM_THREAD_TYPES")
namespace ns_hkJobQueue_updateJobQueryRules {
// src: PC_PDB_2019 0x1418ef4c0

// Windows critical section (the kit has no windows.h)
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkSemaphore.h
class hkSemaphore
{
public:
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkSemaphore)); return obj; }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkSemaphore)); } }

    hkSemaphore(int initialCount = 0, int maxCount = 1000, int numSpinIterations = 0);
    ~hkSemaphore();

protected:
    void* m_semaphore;
};

// Havok 2014.1 hkSemaphoreBusyWait.h
typedef hkSemaphore hkSemaphoreBusyWait;

// Havok 2014.1 hkQueue.h
template <typename T>
class hkQueue
{
public:
    void setCapacity(int n);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

class hkSpuThreadPool;
class hkExternalJobProfiler;

// Havok 2014.1 hkJobQueue.h
typedef hkUint8 hkJobSubType;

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
    __declspec(align(16)) hkJobSubType m_jobSubType;
    hkEnum<hkJobType, hkUint8> m_jobType;
    hkEnum<hkJobSpuType, hkUint8> m_jobSpuType;
    hkUint16 m_size;
    hkInt16 m_threadAffinity;
};

struct hkJobQueueHwSetup
{
    enum CellRules
    {
        PPU_CAN_TAKE_SPU_TASKS,
        PPU_CANNOT_TAKE_SPU_TASKS
    };
    CellRules m_cellRules;

    hkBool m_noSpu;

    enum SpuSchedulePolicy
    {
        SEMAPHORE_WAIT_OR_SWITCH_ELF,
        RULE_BASED_QUIT_OR_TIMEOUT
    };
    SpuSchedulePolicy m_spuSchedulePolicy;

    int m_numCpuThreads;
    hkArray< hkArray<int> > m_threadIdsSharingCaches;
};

// Havok 2014.1 hkConfigThread.h
#define HK_MAX_NUM_THREADS 12

// Havok 2014.1 hkJobQueue.h
#define CUSTOM_JOB_TYPE_MAX 2
#define MAX_NUM_THREAD_TYPES CUSTOM_JOB_TYPE_MAX + 2 + 1
#define MAX_NUM_CPU_THREADS HK_MAX_NUM_THREADS
#define MAX_NUM_QUEUES MAX_NUM_THREAD_TYPES + HK_JOB_TYPE_MAX

class hkJobQueue
{
public:
    enum { JOB_QUEUE_ENTRY_SIZE = 256 };

    struct JobQueueEntry : public hkJob
    {
        hkUchar m_data[JOB_QUEUE_ENTRY_SIZE - sizeof(hkJob)];
    };

    typedef hkQueue<JobQueueEntry> Queue;

    enum WaitPolicy
    {
        WAIT_UNTIL_ALL_WORK_COMPLETE,
        WAIT_INDEFINITELY
    };

    struct DynamicData
    {
        __declspec(align(16)) hkInt16 m_numActiveJobs[HK_JOB_TYPE_MAX];
        int m_masterThreadFinishingFlags;
        WaitPolicy m_waitPolicy;
        hkBool m_outOfMemory;
        hkUint16 m_numThreadsWaiting[MAX_NUM_THREAD_TYPES];
        Queue m_jobQueue[MAX_NUM_QUEUES];
    };

    enum JobPopFuncResult
    {
        POP_QUEUE_ENTRY,
        DO_NOT_POP_QUEUE_ENTRY
    };
    typedef JobPopFuncResult (__cdecl *JobPopFunc)(hkJobQueue& queue, DynamicData* data, JobQueueEntry& jobIn, JobQueueEntry& jobOut);

    enum JobCreationStatus
    {
        JOB_CREATED,
        NO_JOB_CREATED
    };

    struct JobQueueEntryInput
    {
        hkPadSpu<hkUint32> m_jobPriority;
        JobQueueEntry m_job;
    };
    typedef JobCreationStatus (__cdecl *FinishJobFunc)(hkJobQueue& queue, DynamicData* data, const JobQueueEntry& jobIn, JobQueueEntryInput& newJobCreatedOut);

    enum JobStatus
    {
        JOB_INVALID = -1,
        GOT_NEXT_JOB,
        NO_JOBS_AVAILABLE,
        ALL_JOBS_FINISHED,
        JOBS_AVAILABLE_BUT_NOT_FOR_CURRENT_ELF,
        SPU_QUIT_ELF
    };
    typedef JobStatus (__cdecl *ProcessJobFunc)(hkJobQueue& jobQueue, JobQueueEntry& jobInOut);

    struct hkJobHandlerFuncs
    {
        ProcessJobFunc* m_processJobFuncs;
        int m_numProcessJobFuncs;
        JobPopFunc m_popJobFunc;
        FinishJobFunc m_finishJobFunc;
    };

    void updateJobQueryRules();

    __declspec(align(16)) hkCriticalSection m_criticalSection;
    DynamicData* m_data;
    JobPopFunc m_popJobFunc;
    FinishJobFunc m_finishJobFunc;

    const int m_numJobTypes;
    int m_cpuCacheQueuesBegin;
    int m_cpuCustomQueuesBegin;
    int m_cpuTypesQueuesBegin;
    int m_numJobQueues;

    struct CustomJobType
    {
        hkJobType m_jobType;
        hkUint8 m_jobSubType;
        hkUint8 m_queueId;
    };
    CustomJobType m_customJobs[CUSTOM_JOB_TYPE_MAX];
    int m_numCustomJobs;

    int m_cpuSemaphoreBegin;
    int m_directMapSemaphoreEnd;

    int m_masterThreadQueue;

    hkJobQueueHwSetup m_hwSetup;

    hkBool m_queryRulesAreUpdated;

    hkSemaphoreBusyWait* m_queueSemaphores[MAX_NUM_THREAD_TYPES];
    int m_numQueueSemaphores;

    hkInt8 m_nextQueueToGet[MAX_NUM_THREAD_TYPES][MAX_NUM_QUEUES + 2];
    hkInt8 m_cpuThreadIndexToSemaphoreIndex[MAX_NUM_CPU_THREADS];

    hkJobHandlerFuncs m_jobFuncs[HK_JOB_TYPE_MAX];

    hkSpuThreadPool* m_threadPool;

    struct CustomJobTypeSetup
    {
        hkJobType m_jobType;
        hkUint8 m_jobSubType;
        int m_threadId;
    };
    hkArray<CustomJobTypeSetup> m_customJobSetup;

    hkExternalJobProfiler* m_externalJobProfiler;
};

void hkJobQueue::updateJobQueryRules()
{
    int numSharedCaches = m_hwSetup.m_threadIdsSharingCaches.getSize();
    if (numSharedCaches == 0)
    {
        numSharedCaches = 1;
    }
    m_numCustomJobs = m_customJobSetup.getSize();

    if (!m_hwSetup.m_noSpu)
    {
        m_cpuCacheQueuesBegin = m_numJobTypes;
    }
    else
    {
        m_cpuCacheQueuesBegin = 0;
    }
    m_cpuCustomQueuesBegin = m_cpuCacheQueuesBegin + numSharedCaches;
    m_cpuTypesQueuesBegin = m_cpuCustomQueuesBegin + m_numCustomJobs;
    m_numJobQueues = m_cpuTypesQueuesBegin + m_numJobTypes;

    for (int i = m_cpuCacheQueuesBegin; i < m_cpuCustomQueuesBegin; i++)
    {
        m_data->m_jobQueue[i].setCapacity(128);
    }

    m_cpuSemaphoreBegin = m_cpuCacheQueuesBegin;
    m_directMapSemaphoreEnd = m_cpuTypesQueuesBegin;

    if (m_hwSetup.m_threadIdsSharingCaches.getSize() > 0)
    {
        for (int i = 0; i < m_hwSetup.m_numCpuThreads; i++)
        {
            m_cpuThreadIndexToSemaphoreIndex[i] = -1;
        }
        for (int i = 0; i < m_hwSetup.m_threadIdsSharingCaches.getSize(); i++)
        {
            for (int j = 0; j < m_hwSetup.m_threadIdsSharingCaches[i].getSize(); j++)
            {
                m_cpuThreadIndexToSemaphoreIndex[m_hwSetup.m_threadIdsSharingCaches[i][j]] = hkInt8(m_cpuCacheQueuesBegin + i);
            }
        }
    }
    if (m_hwSetup.m_threadIdsSharingCaches.getSize() == 0)
    {
        for (int i = 0; i < m_hwSetup.m_numCpuThreads; i++)
        {
            m_cpuThreadIndexToSemaphoreIndex[i] = hkInt8(m_cpuCacheQueuesBegin);
        }
    }

    for (int i = 0; i < numSharedCaches; i++)
    {
        hkInt8* q = &m_nextQueueToGet[m_cpuCacheQueuesBegin + i][0];
        *q++ = hkInt8(m_cpuCacheQueuesBegin + i);
        for (int j = 0; j < m_hwSetup.m_threadIdsSharingCaches.getSize(); j++)
        {
            if (i != j)
            {
                *q++ = hkInt8(m_cpuCacheQueuesBegin + j);
            }
        }
        for (int j = 0; j < m_numJobTypes; j++)
        {
            *q++ = hkInt8(j + m_cpuTypesQueuesBegin);
        }
        if (m_hwSetup.m_cellRules == hkJobQueueHwSetup::PPU_CAN_TAKE_SPU_TASKS)
        {
            for (int j = 0; j < m_numJobTypes; j++)
            {
                *q++ = hkInt8(j);
            }
        }
        for (int j = 0; j < m_numCustomJobs; j++)
        {
            *q++ = hkInt8(m_cpuCustomQueuesBegin + j);
        }
        *q = -1;
    }

    for (int i = 0; i < m_numCustomJobs; i++)
    {
        m_customJobs[i].m_jobType = m_customJobSetup[i].m_jobType;
        m_customJobs[i].m_jobSubType = m_customJobSetup[i].m_jobSubType;
        m_customJobs[i].m_queueId = hkUint8(m_cpuCustomQueuesBegin + i);

        int oldSemaphore = m_cpuThreadIndexToSemaphoreIndex[m_customJobSetup[i].m_threadId];
        m_cpuThreadIndexToSemaphoreIndex[m_customJobSetup[i].m_threadId] = m_customJobs[i].m_queueId;

        hkInt8* q = &m_nextQueueToGet[m_cpuCustomQueuesBegin + i][0];
        *q++ = hkInt8(m_cpuCustomQueuesBegin + i);
        const CustomJobType& job = m_customJobs[i];
        for (int k = 0; m_nextQueueToGet[oldSemaphore][k] != -1; k++)
        {
            if (m_nextQueueToGet[oldSemaphore][k] != job.m_queueId)
            {
                *q++ = m_nextQueueToGet[oldSemaphore][k];
            }
        }
        *q = -1;
    }

    int numSemaphores = m_cpuTypesQueuesBegin;
    m_masterThreadQueue = m_cpuThreadIndexToSemaphoreIndex[0];
    for (int i = 1; i < m_hwSetup.m_numCpuThreads; i++)
    {
        if (m_cpuThreadIndexToSemaphoreIndex[i] == m_cpuThreadIndexToSemaphoreIndex[0])
        {
            m_cpuThreadIndexToSemaphoreIndex[0] = hkInt8(numSemaphores);
            numSemaphores++;
            break;
        }
    }

    if (m_queryRulesAreUpdated)
    {
        for (int i = m_cpuCacheQueuesBegin; i < m_numQueueSemaphores; i++)
        {
            delete m_queueSemaphores[i];
            m_queueSemaphores[i] = 0;
        }
    }

    m_numQueueSemaphores = numSemaphores;
    for (int i = 0; i < m_numQueueSemaphores; i++)
    {
        m_data->m_numThreadsWaiting[i] = 0;
        if (i >= m_cpuCacheQueuesBegin)
        {
            m_queueSemaphores[i] = new hkSemaphoreBusyWait(0, 1000, 0);
        }
    }

    m_queryRulesAreUpdated = true;
}
}   // namespace ns_hkJobQueue_updateJobQueryRules
#pragma pop_macro("CUSTOM_JOB_TYPE_MAX")
#pragma pop_macro("HK_MAX_NUM_THREADS")
#pragma pop_macro("MAX_NUM_CPU_THREADS")
#pragma pop_macro("MAX_NUM_QUEUES")
#pragma pop_macro("MAX_NUM_THREAD_TYPES")

// @f4 0x1418f0030  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:1218
#pragma push_macro("CUSTOM_JOB_TYPE_MAX")
#pragma push_macro("HK_MAX_NUM_THREADS")
#pragma push_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma push_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma push_macro("HK_MONITOR_TYPE_TIMER")
#pragma push_macro("HK_TIMER_BEGIN2")
#pragma push_macro("HK_TIMER_END2")
#pragma push_macro("HK_TIMER_INTERN")
#pragma push_macro("HK_TIME_CODE_BLOCK")
#pragma push_macro("MAX_NUM_CPU_THREADS")
#pragma push_macro("MAX_NUM_QUEUES")
#pragma push_macro("MAX_NUM_THREAD_TYPES")
namespace ns_hkJobQueue_finishJob {
// Windows critical section (the kit has no windows.h)
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
protected:
	_RTL_CRITICAL_SECTION m_section;
};

class hkMonitorStream;

// hkMonitorStream::m_instance, the thread-local slot of the monitor stream (not named in the shared map)
extern "C" hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// Havok 2014.1 hkMonitorStream.h, hkMonitorStream.inl, only what this function uses
class hkMonitorStream
{
	public:

		typedef hkUint32 TimerValue;

		static hkMonitorStream* getInstancePtr()
		{
			return hkMonitorStream_m_instance.getData();
		}

		__forceinline char* __cdecl getEnd() { return m_end.val(); }
		__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
		__forceinline hkBool __cdecl memoryAvailable( ) { return getEnd() < getCapacityMinus16(); }
		__forceinline void __cdecl setEnd(char* ptr) {  m_end = ptr; }

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;

			__forceinline void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }
		};

	protected:

		hkPadSpu<char*> m_start;
		hkPadSpu<char*> m_end;
		hkPadSpu<char*> m_capacity;
		hkPadSpu<char*> m_capacityMinus16;
		hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_MONITOR_TYPE_TIMER "t"
#define HK_MONITOR_COMMAND_BEGIN_TIMER "T"
#define HK_MONITOR_COMMAND_END_TIMER "E"
#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME; h->setTime(); (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_BEGIN2( STREAM, NAME, OBJECT ) HK_TIMER_INTERN( STREAM, NAME, HK_MONITOR_COMMAND_BEGIN_TIMER, OBJECT )
#define HK_TIMER_END2( STREAM ) HK_TIMER_INTERN( STREAM, "", HK_MONITOR_COMMAND_END_TIMER, 0 )

class hkTimeFunctionHelper
{
	public:
		__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr): m_streamPtr(ptr)	{		}
		__forceinline ~hkTimeFunctionHelper() { HK_TIMER_END2((*m_streamPtr)); }
		hkMonitorStream* m_streamPtr;
};

#define HK_TIME_CODE_BLOCK( NAME, OBJECT ) hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr(); HK_TIMER_BEGIN2( (*_timerStreamPtr), NAME, OBJECT); hkTimeFunctionHelper _timerHelper(_timerStreamPtr)

// Havok 2014.1 hkQueue.h, only what this function uses
template <typename T>
class hkQueue
{
public:
	void enqueueInFront( const T& element );
	void enqueue( const T& element );

	T* m_data;
	int m_capacity;
	int m_head;
	int m_tail;
	int m_elementsInUse;
};

typedef hkSemaphore hkSemaphoreBusyWait;
class hkSpuThreadPool;
class hkExternalJobProfiler;

// Havok 2014.1 hkJobQueue.h
typedef hkUint8 hkJobSubType;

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
	__declspec(align(16)) hkJobSubType m_jobSubType;
	hkEnum<hkJobType, hkUint8> m_jobType;
	hkEnum<hkJobSpuType, hkUint8> m_jobSpuType;
	hkUint16 m_size;
	hkInt16 m_threadAffinity;
};

struct hkJobQueueHwSetup
{
	enum CellRules
	{
		PPU_CAN_TAKE_SPU_TASKS,
		PPU_CANNOT_TAKE_SPU_TASKS
	};
	CellRules m_cellRules;

	hkBool m_noSpu;

	enum SpuSchedulePolicy
	{
		SEMAPHORE_WAIT_OR_SWITCH_ELF,
		RULE_BASED_QUIT_OR_TIMEOUT
	};
	SpuSchedulePolicy m_spuSchedulePolicy;

	int m_numCpuThreads;
	hkArray< hkArray<int> > m_threadIdsSharingCaches;
};

// Havok 2014.1 hkConfigThread.h
#define HK_MAX_NUM_THREADS 12

// Havok 2014.1 hkJobQueue.h
#define CUSTOM_JOB_TYPE_MAX 2
#define MAX_NUM_THREAD_TYPES CUSTOM_JOB_TYPE_MAX + 2 + 1
#define MAX_NUM_CPU_THREADS HK_MAX_NUM_THREADS
#define MAX_NUM_QUEUES MAX_NUM_THREAD_TYPES + HK_JOB_TYPE_MAX

class hkJobQueue
{
public:
	typedef int QueueIndex;

	enum { JOB_QUEUE_ENTRY_SIZE = 256 };

	struct JobQueueEntry : public hkJob
	{
		hkUchar m_data[JOB_QUEUE_ENTRY_SIZE - sizeof(hkJob)];
	};

	typedef hkQueue<JobQueueEntry> Queue;

	enum WaitPolicy
	{
		WAIT_UNTIL_ALL_WORK_COMPLETE,
		WAIT_INDEFINITELY
	};

	struct DynamicData
	{
		__declspec(align(16)) hkInt16 m_numActiveJobs[HK_JOB_TYPE_MAX];
		int m_masterThreadFinishingFlags;
		WaitPolicy m_waitPolicy;
		hkBool m_outOfMemory;
		hkUint16 m_numThreadsWaiting[MAX_NUM_THREAD_TYPES];
		Queue m_jobQueue[MAX_NUM_QUEUES];
	};

	enum JobPriority
	{
		JOB_HIGH_PRIORITY,
		JOB_LOW_PRIORITY,
	};

	enum JobPopFuncResult
	{
		POP_QUEUE_ENTRY,
		DO_NOT_POP_QUEUE_ENTRY
	};
	typedef JobPopFuncResult (__cdecl *JobPopFunc)(hkJobQueue& queue, DynamicData* data, JobQueueEntry& jobIn, JobQueueEntry& jobOut);

	enum JobCreationStatus
	{
		JOB_CREATED,
		NO_JOB_CREATED
	};

	struct JobQueueEntryInput
	{
		hkPadSpu<hkUint32> m_jobPriority;
		JobQueueEntry m_job;
	};
	typedef JobCreationStatus (__cdecl *FinishJobFunc)(hkJobQueue& queue, DynamicData* data, const JobQueueEntry& jobIn, JobQueueEntryInput& newJobCreatedOut);

	enum FinishJobFlag
	{
		FINISH_FLAG_NORMAL,
		FINISH_FLAG_JUST_CALL_FINISH_CALLBACK
	};

	void finishJob( const JobQueueEntry* oldJob, FinishJobFlag flag = FINISH_FLAG_NORMAL );

	void checkQueueAndReleaseOneWaitingThread( QueueIndex queueIndex, DynamicData* data );
	QueueIndex getQueueIndexForJob( const hkJob& job );
	DynamicData* lockQueue( char* dynamicDataStorage );
	void unlockQueue( DynamicData* dynamicDataStorage );

	__declspec(align(16)) hkCriticalSection m_criticalSection;
	DynamicData* m_data;
	JobPopFunc m_popJobFunc;
	FinishJobFunc m_finishJobFunc;
};

// src: PC_PDB_2019 0x1418f0030
void hkJobQueue::finishJob( const JobQueueEntry* oldJob, FinishJobFlag flag )
{
	HK_TIME_CODE_BLOCK("finishJob", 0);

	__declspec(align(16)) char dynamicDataStorage[sizeof(DynamicData)];
	DynamicData* data = lockQueue( dynamicDataStorage );
	{
		JobQueueEntryInput createdJob;
		if ( m_finishJobFunc( *this, data, *oldJob, createdJob ) == JOB_CREATED )
		{
			QueueIndex queueIndex = getQueueIndexForJob( createdJob.m_job );
			if ( createdJob.m_jobPriority == JOB_HIGH_PRIORITY )
			{
				data->m_jobQueue[queueIndex].enqueueInFront( createdJob.m_job );
			}
			else
			{
				data->m_jobQueue[queueIndex].enqueue( createdJob.m_job );
			}
			checkQueueAndReleaseOneWaitingThread( queueIndex, data );
		}
	}

	if ( flag == FINISH_FLAG_NORMAL )
	{
		data->m_numActiveJobs[ oldJob->m_jobType ]--;
	}

	unlockQueue( data );
}
}   // namespace ns_hkJobQueue_finishJob
#pragma pop_macro("CUSTOM_JOB_TYPE_MAX")
#pragma pop_macro("HK_MAX_NUM_THREADS")
#pragma pop_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma pop_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma pop_macro("HK_MONITOR_TYPE_TIMER")
#pragma pop_macro("HK_TIMER_BEGIN2")
#pragma pop_macro("HK_TIMER_END2")
#pragma pop_macro("HK_TIMER_INTERN")
#pragma pop_macro("HK_TIME_CODE_BLOCK")
#pragma pop_macro("MAX_NUM_CPU_THREADS")
#pragma pop_macro("MAX_NUM_QUEUES")
#pragma pop_macro("MAX_NUM_THREAD_TYPES")

// @f4 0x1418f0fe0
namespace ns_hkJobQueueHwSetup_operator_assign {
// Hardware setup for the job queue: cell rules, the SPU switches, the CPU thread count and which threads share
// caches. Copying it copies each member; the nested arrays copy element by element.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkJobQueueHwSetup
{
    enum CellRules
    {
        PPU_CAN_TAKE_SPU_TASKS,
        PPU_CANNOT_TAKE_SPU_TASKS
    };

    enum SpuSchedulePolicy
    {
        SEMAPHORE_WAIT_OR_SWITCH_ELF,
        SPIN_WAIT,
        SPIN_WAIT_AND_SWITCH_ELF
    };

    hkJobQueueHwSetup& operator=(const hkJobQueueHwSetup& other);

    CellRules m_cellRules;
    hkBool m_noSpu;
    SpuSchedulePolicy m_spuSchedulePolicy;
    int m_numCpuThreads;
    hkArray<hkArray<int, ContainerHeap>, ContainerHeap> m_threadIdsSharingCaches;
};

// src: PC_PDB_2019 0x1418f0fe0
hkJobQueueHwSetup& hkJobQueueHwSetup::operator=(const hkJobQueueHwSetup& other)
{
    m_cellRules = other.m_cellRules;
    m_noSpu = other.m_noSpu;
    m_spuSchedulePolicy = other.m_spuSchedulePolicy;
    m_numCpuThreads = other.m_numCpuThreads;
    m_threadIdsSharingCaches = other.m_threadIdsSharingCaches;
    return *this;
}
}   // namespace ns_hkJobQueueHwSetup_operator_assign
