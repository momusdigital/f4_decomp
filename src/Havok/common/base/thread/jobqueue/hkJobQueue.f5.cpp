// Functions of Havok/common/base/thread/jobqueue/hkJobQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/hkSemaphore.h"

// @f4 0x1418ef9b0  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:921
namespace ns_hkJobQueue_setMasterThreadFinishingFlags {
// Windows critical section (the kit has no windows.h)

// Windows kernel32 (winbase.h)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
public:
	inline void enter();
	inline void leave();

protected:
	_RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkWin32CriticalSection.inl
inline void hkCriticalSection::enter()
{
	EnterCriticalSection(&m_section );
}

inline void hkCriticalSection::leave()
{
	LeaveCriticalSection(&m_section );
}

// Havok 2014.1 hkSemaphore.h, hkSemaphoreBusyWait.h
typedef hkSemaphore hkSemaphoreBusyWait;
void hkSemaphore_release_hkWin32Semaphore_2(hkSemaphoreBusyWait* semaphore, int count);   // hkSemaphore::release

// Havok 2014.1 hkQueue.h
template <typename T>
class hkQueue
{
protected:
	T* m_data;
	int m_capacity;
	int m_head;
	int m_tail;
	int m_elementsInUse;
};

// Havok 2014.1 hkJobQueue.h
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

class hkJobQueue
{
public:
	enum
	{
		CUSTOM_JOB_TYPE_MAX = 2,
		MAX_NUM_THREAD_TYPES = CUSTOM_JOB_TYPE_MAX + 2 + 1,
		MAX_NUM_CPU_THREADS = 12,
		MAX_NUM_QUEUES = MAX_NUM_THREAD_TYPES + HK_JOB_TYPE_MAX
	};

	struct JobQueueEntry;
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

	typedef void* JobPopFunc;
	typedef void* FinishJobFunc;

	void setMasterThreadFinishingFlags(int flags);
	DynamicData* lockQueue(char* dynamicDataStorage);
	void unlockQueue(DynamicData* dynamicDataStorage);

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
};

// src: PC_PDB_2019 0x1418ef9b0
void hkJobQueue::setMasterThreadFinishingFlags(int flags)
{
	__declspec(align(16)) char dynamicDataStorage[sizeof(DynamicData)];
	DynamicData* data = lockQueue(dynamicDataStorage);
	m_data->m_masterThreadFinishingFlags = flags;
	if (data->m_numThreadsWaiting[m_cpuThreadIndexToSemaphoreIndex[0]])
	{
		data->m_numThreadsWaiting[m_cpuThreadIndexToSemaphoreIndex[0]]--;
		hkSemaphore_release_hkWin32Semaphore_2(m_queueSemaphores[m_cpuThreadIndexToSemaphoreIndex[0]], 1);
	}
	unlockQueue(data);
}

// hkJobQueue.cpp
hkJobQueue::DynamicData* hkJobQueue::lockQueue(char* dynamicDataStorage)
{
	m_criticalSection.enter();
	return m_data;
}

void hkJobQueue::unlockQueue(DynamicData* dynamicDataStorage)
{
	m_criticalSection.leave();
}
}   // namespace ns_hkJobQueue_setMasterThreadFinishingFlags

// @f4 0x1418efa40  Havok/common/base/thread/jobqueue/hkJobQueue.cpp:462
namespace ns_hkJobQueue_setQueueCapacityForJobType {
// Windows critical section (the kit has no windows.h)

// Windows kernel32 (winbase.h)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
public:
	inline void enter();
	inline void leave();

protected:
	_RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkWin32CriticalSection.inl
inline void hkCriticalSection::enter()
{
	EnterCriticalSection(&m_section );
}

inline void hkCriticalSection::leave()
{
	LeaveCriticalSection(&m_section );
}

// Havok 2014.1 hkSemaphore.h, hkSemaphoreBusyWait.h
typedef hkSemaphore hkSemaphoreBusyWait;

// hkString::memCpy (8-byte jump to memcpy; the shared map names this address memSet)
void hkString_memCpy(void* dst, const void* src, int nbytes);

// Havok 2014.1 hkQueue.h
template <typename T>
class hkQueue
{
public:
	inline void setCapacity(int n);
	inline void releaseMemory();

protected:
	T* m_data;
	int m_capacity;
	int m_head;
	int m_tail;
	int m_elementsInUse;
};

// Havok 2014.1 hkQueue.inl
template <typename T>
inline void hkQueue<T>::releaseMemory()
{
	if( m_capacity )
	{
		hkDeallocateChunk<T>( m_data, m_capacity, HK_MEMORY_CLASS_ARRAY );
	}
}

template <typename T>
inline void hkQueue<T>::setCapacity( int n )
{
	if( m_capacity < n)
	{
		// allocate a new buffer and copy existing data over
		if ( m_capacity * 2 >= n)
		{
			n = m_capacity * 2;
		}

		T* p = hkAllocateChunk<T>( n , HK_MEMORY_CLASS_ARRAY );

		if( p != 0 && m_data != 0 )
		{
			if ( m_elementsInUse)
			{
				if ( m_tail <= m_head )
				{
					// split
					int numHead = m_capacity - m_head;
					int numTail = m_tail;
					hkString_memCpy( p, m_data+m_head, ( sizeof(T) * numHead ) );
					hkString_memCpy( p + numHead, m_data, ( sizeof(T) * numTail ) );
				}
				else
				{
					// one block
					hkString_memCpy( p, m_data+m_head, ( sizeof(T) * m_elementsInUse ) );
				}
			}
			m_head = 0;
			m_tail = m_elementsInUse;
		}

		// release the old buffer
		releaseMemory();

		// assign to new buffer and set capacity
		m_data = p;
		m_capacity = n;
	}
}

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

class hkJobQueue
{
public:
	enum
	{
		CUSTOM_JOB_TYPE_MAX = 2,
		MAX_NUM_THREAD_TYPES = CUSTOM_JOB_TYPE_MAX + 2 + 1,
		MAX_NUM_CPU_THREADS = 12,
		MAX_NUM_QUEUES = MAX_NUM_THREAD_TYPES + HK_JOB_TYPE_MAX
	};

	enum { JOB_QUEUE_ENTRY_SIZE = 256 };

	struct JobQueueEntry : public hkJob
	{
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
		__declspec(align(16)) hkInt16 m_numActiveJobs[HK_JOB_TYPE_MAX];
		int m_masterThreadFinishingFlags;
		WaitPolicy m_waitPolicy;
		hkBool m_outOfMemory;
		hkUint16 m_numThreadsWaiting[MAX_NUM_THREAD_TYPES];
		Queue m_jobQueue[MAX_NUM_QUEUES];
	};

	typedef void* JobPopFunc;
	typedef void* FinishJobFunc;

	void setQueueCapacityForJobType( hkJobType type, int queueCapacity );
	DynamicData* lockQueue(char* dynamicDataStorage);
	void unlockQueue(DynamicData* dynamicDataStorage);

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
};

// src: PC_PDB_2019 0x1418efa40
void hkJobQueue::setQueueCapacityForJobType( hkJobType jobType, int queueCapacity )
{
	__declspec(align(16)) char dynamicDataStorage[sizeof(DynamicData)];
	DynamicData* data = lockQueue( dynamicDataStorage );

	data->m_jobQueue[ m_cpuTypesQueuesBegin + jobType ].setCapacity( queueCapacity );

	for (int i = 0; i < m_numCustomJobs; i++)
	{
		data->m_jobQueue[ m_customJobs[i].m_queueId ].setCapacity( queueCapacity );
	}

	for (int i = m_cpuCacheQueuesBegin; i < m_cpuCustomQueuesBegin; i++)
	{
		data->m_jobQueue[i].setCapacity( queueCapacity );
	}

	unlockQueue( data );
}

// hkJobQueue.cpp
hkJobQueue::DynamicData* hkJobQueue::lockQueue(char* dynamicDataStorage)
{
	m_criticalSection.enter();
	return m_data;
}

void hkJobQueue::unlockQueue(DynamicData* dynamicDataStorage)
{
	m_criticalSection.leave();
}
}   // namespace ns_hkJobQueue_setQueueCapacityForJobType
