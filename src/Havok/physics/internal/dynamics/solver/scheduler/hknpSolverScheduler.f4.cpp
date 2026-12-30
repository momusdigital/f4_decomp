// Functions of Havok/physics/internal/dynamics/solver/scheduler/hknpSolverScheduler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkBlockStreamAllocator.h"
#include "hknpCollisionTypes.h"

// @f4 0x1419e0980  Havok/physics/internal/dynamics/solver/scheduler/hknpSolverScheduler.cpp:315
namespace ns_hknpSolverScheduler_addSolverTasks {
// src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h
namespace hkBlockStreamBase
{
	class Block;

	class Range
	{
	public:
		Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;

		int getNumElements() const { return m_numElements; }
	};

	class LinkedRange : public Range
	{
	public:
		int getLinkedNumElements() const
		{
			const LinkedRange* range = this;
			int numElements = 0;
			while (range != 0)
			{
				numElements += range->getNumElements();
				range = range->m_next;
			}
			return numElements;
		}

		LinkedRange* m_next;
	};
}

struct hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Task/hkTask.h
class __declspec(align(16)) hkTask : public hkReferencedObject
{
public:
	hkTask() {}

	virtual void process() = 0;
	virtual void* getSpuElf() { return 0; }
	virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut = 0) const;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	__forceinline hkBool wasReallocated() const
	{
		return m_localMemory != this->m_data;
	}

	~hkLocalArray()
	{
		if (wasReallocated() != true)
		{
			this->clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Task/hkTaskGraph.h
struct hkTaskGraph
{
	struct TaskIdDiscriminant {};
	typedef hkHandle<unsigned short, 65535, TaskIdDiscriminant> TaskId;

	struct TaskInfo
	{
		hkRefPtr<hkTask> m_task;
		int m_multiplicity;
	};

	struct Dependency
	{
		TaskId m_parentId;
		TaskId m_childId;
	};

	__forceinline TaskId addTask(hkTask* task, int multiplicity = 1)
	{
		TaskId taskId((int)m_tasks.getSize());
		TaskInfo& taskInfo = m_tasks.expandOne();
		taskInfo.m_task = task;
		taskInfo.m_multiplicity = multiplicity;
		return taskId;
	}

	__forceinline void addDependency(TaskId parentId, TaskId childId)
	{
		Dependency& dependency = m_dependencies.expandOne();
		dependency.m_parentId = parentId;
		dependency.m_childId = childId;
	}

	hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
	hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};

class hknpSolverStepInfo;

struct hknpSolverSchedulerTaskData
{
	enum ProcessType
	{
		ProcessSolver = 0,
		ProcessMotion = 1
	};

	hknpSolverSchedulerTaskData() {}

	hknpSolverSchedulerTaskData(ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB)
		: m_processType(processType), m_gridIndex(grid), m_linkIndex(gridEntryIndex), m_cellA(cellA), m_cellB(cellB), m_flags(0)
	{
	}

	hkEnum<ProcessType, unsigned char> m_processType;
	unsigned char m_gridIndex;
	unsigned char m_linkIndex;
	unsigned char m_cellA;
	unsigned char m_cellB;
	unsigned char m_flags;
	unsigned char m_gap6;
	unsigned char m_gap7;
};

struct hknpSolverSchedulerTask : public hkTask
{
	hknpSolverSchedulerTask() {}

	hknpSolverSchedulerTask(hknpSolverStepInfo* solverStepInfo, hknpSolverSchedulerTaskData::ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB)
		: m_solverStepInfo(solverStepInfo), m_subStep(0), m_microStep(0)
	{
		::new (&m_data) hknpSolverSchedulerTaskData(processType, grid, gridEntryIndex, cellA, cellB);
	}

	virtual void process();
	virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut = 0) const;

	hknpSolverStepInfo* m_solverStepInfo;
	hknpSolverSchedulerTaskData m_data;
	unsigned char m_subStep;
	unsigned char m_microStep;
};

struct hknpIdxRange
{
	int m_start;
	int m_numElements;
};

template <typename T>
class hknpGrid
{
public:
	T& operator[](int index) { return m_entries[index]; }
	const T& operator[](int index) const { return m_entries[index]; }

	T* m_entries;
};

class hknpCsJacGridSchedulerInfo
{
public:
	enum FlagBits
	{
		FLAG_LINK_GRID = 2
	};

	bool isLinkGrid() const { return m_flags.anyIsSet(FLAG_LINK_GRID) != 0; }
	unsigned char getPriority() const { return m_priority; }

	hkFlags<FlagBits, int> m_flags;
	unsigned char m_priority;
};

class hknpCsAbstractJacGrid
{
public:
	hknpCsJacRange* at(int entryIndex)
	{
		return reinterpret_cast<hknpCsJacRange*>(m_ranges + entryIndex * m_stride);
	}

	int m_stride;
	int m_size;
	unsigned char* m_ranges;
};

class hknpSpaceSplitter : public hkBaseObject
{
public:
	struct Link
	{
		unsigned char m_cellA;
		unsigned char m_cellB;
	};

	virtual void onShiftWorld(const hkVector4f& shift) = 0;

	int getNumCells() const { return m_numGridCells; }
	int getNumLinks() const { return m_numLinks; }

	static int getLinkIdxUnchecked(int cellIdx0, int cellIdx1)
	{
		return cellIdx0 + (cellIdx1 * (cellIdx1 + 1) >> 1);
	}

	hkArray<Link, hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;
	hkPadSpu<unsigned int> m_type;
	hkPadSpu<int> m_numGridCells;
	hkPadSpu<int> m_numLinks;
};

class hknpSimulationContext;
class hknpSolverData;
class hknpSolverInfo;
class hknpIntSpaceUtil;
class hknpMotion;
class hknpBodyQuality;
class hknpSolverVelocity;
class hknpConstraint;
class hknpSolverSumVelocity;
class hknpDeactivationState;
class hknpMotionProperties;
class hknpBodyId;

class hknpSolverStepInfo
{
public:
	hkPadSpu<hkBlockStreamAllocator*> m_tempAllocator;
	hkPadSpu<hkBlockStreamAllocator*> m_heapAllocator;
	hknpSimulationContext* m_simulationContext;
	hknpSolverData* m_solverData;
	hkPadSpu<hkBool> m_updateBodiesOnLastSubIntegrationStep;
	hkPadSpu<const hknpSolverInfo*> m_solverInfo;
	hkPadSpu<const hknpSpaceSplitter*> m_spaceSplitter;
	hkPadSpu<const hknpIntSpaceUtil*> m_intSpaceUtil;
	hkPadSpu<hknpIdxRange*> m_motionGridEntriesStart;
	hkPadSpu<hknpBody*> m_bodies;
	hkPadSpu<hknpMotion*> m_motions;
	hkPadSpu<const hknpBodyQuality*> m_qualities;
	hkPadSpu<hknpSolverVelocity*> m_solverVelocities;
	hkPadSpu<const hknpConstraint*> m_constraints;
	hkPadSpu<hknpCsAbstractJacGrid*> m_jacGrids[3];
	hkPadSpu<hknpSolverSumVelocity*> m_solverSumVelocities;
	hkPadSpu<hknpDeactivationState*> m_deactivationStates;
	hkPadSpu<const hknpMotionProperties*> m_motionProperties;
	hkPadSpu<unsigned int> m_numMotionProperties;
	hkPadSpu<const hknpBodyId*> m_dynamicBodyIds;
	hkPadSpu<unsigned int> m_numDynamicBodyIds;
	hkPadSpu<unsigned int*> m_numBodyChunksUpdated;
	unsigned int m_numBodyChunksUpdatedVar;
};

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
namespace hkAlgorithm
{
	template <typename T, typename L>
	void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

	template <typename T, typename L>
	__forceinline void quickSort(T* pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
		}
	}
}

struct hknpSolverUtil;

namespace
{
	struct CellInfo
	{
		CellInfo() {}
		CellInfo(int numElements, int cell) : m_numElements(numElements), m_cell(cell) {}

		int m_numElements;
		int m_cell;
	};

	bool hasMoreElements(const CellInfo& a, const CellInfo& b); // `anonymous namespace'::hasMoreElements

	struct JacGridPrioritySorter
	{
		const hknpCsJacGridSchedulerInfo* m_jacGridInfos;

		bool operator()(unsigned char a, unsigned char b) const
		{
			return m_jacGridInfos[a].getPriority() < m_jacGridInfos[b].getPriority();
		}
	};
}

void hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler(unsigned char* pArr, int d, int h, JacGridPrioritySorter cmpLess); // hkAlgorithm::quickSortRecursive<unsigned char, JacGridPrioritySorter>

struct hknpSolverUtil
{
	static inline void sortJacGrids(hkArray<unsigned char, hkContainerHeapAllocator>& sortedJacGridIndices, const hknpCsJacGridSchedulerInfo* jacGridInfos)
	{
		JacGridPrioritySorter sorter;
		sorter.m_jacGridInfos = jacGridInfos;
		if (sortedJacGridIndices.getSize() > 1)
		{
			hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler(sortedJacGridIndices.begin(), 0, sortedJacGridIndices.getSize() - 1, sorter);
		}
	}
};

// __forceinline: not in the shipped headers, measured need (without it the function compiles to 2586 B against 3481 B); the signature is the game's own: void return, the last-task array first
static __forceinline void createTask(hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator>& lastTaskInCell, hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator>& tasks, hkLocalArray<hkTaskGraph::Dependency>& dependencies, hknpSolverStepInfo* solverStepInfo, hknpSolverSchedulerTaskData::ProcessType processType, unsigned char gridIndex, unsigned char linkIndex, unsigned char cellA, unsigned char cellB)
{
	hkTaskGraph::TaskId taskId((int)tasks.getSize());
	::new (&tasks.expandOne()) hknpSolverSchedulerTask(solverStepInfo, processType, gridIndex, linkIndex, cellA, cellB);

	if (lastTaskInCell[cellA].isValid())
	{
		hkTaskGraph::Dependency& dependency = dependencies.expandOne();
		dependency.m_parentId = lastTaskInCell[cellA];
		dependency.m_childId = taskId;
	}
	lastTaskInCell[cellA] = taskId;

	if (cellA != cellB && lastTaskInCell[cellB].isValid())
	{
		hkTaskGraph::Dependency& dependency = dependencies.expandOne();
		dependency.m_parentId = lastTaskInCell[cellB];
		dependency.m_childId = taskId;
	}
	lastTaskInCell[cellB] = taskId;
}

extern const char str_Dynamics_Solver_Scheduler_hknpSolverSche[]; // messageError file argument

class hknpSolverScheduler
{
public:
	enum ScheduleType
	{
		ScheduleDefault = 0
	};

	static void addSolverTasks(hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>& lastTaskInCell, hkTaskGraph* taskGraph, hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator>& tasks, int numSteps, int numMicroSteps, hknpSpaceSplitter* splitter, const hknpCsJacGridSchedulerInfo* jacGridInfos, hknpCsAbstractJacGrid* jacGrids, unsigned char numJacGrids, hknpGrid<hknpIdxRange>* motionGrid, ScheduleType scheduleType, hknpSolverStepInfo* solverStepInfo);
};

void hknpSolverScheduler::addSolverTasks(hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>& lastTaskInCell, hkTaskGraph* taskGraph, hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator>& tasks, int numSteps, int numMicroSteps, hknpSpaceSplitter* splitter, const hknpCsJacGridSchedulerInfo* jacGridInfos, hknpCsAbstractJacGrid* jacGrids, unsigned char numJacGrids, hknpGrid<hknpIdxRange>* motionGrid, ScheduleType scheduleType, hknpSolverStepInfo* solverStepInfo)
{
	const int numLinks = splitter->getNumLinks();
	if (numLinks > 255)
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "A maximum of 255 grid links is supported.";
		if (hkError::messageError((int)0xee2ef142, assertBuf, str_Dynamics_Solver_Scheduler_hknpSolverSche, 0x13f) != 0)
		{
			__debugbreak();
		}
	}

	hkLocalArray<hkTaskGraph::Dependency> dependencies(numLinks);

	hkArray<unsigned char, hkContainerHeapAllocator> sortedJacGridIndices(numJacGrids);
	for (unsigned char gi = 0; gi < numJacGrids; ++gi)
	{
		sortedJacGridIndices[gi] = gi;
	}
	hknpSolverUtil::sortJacGrids(sortedJacGridIndices, jacGridInfos);

	const int numNonSolverTasks = tasks.getSize();
	const int numCells = splitter->getNumCells();
	const hknpSpaceSplitter::Link* sortedLinks = splitter->m_linksSortedForMultithreadedSolving.begin();

	for (int gridLoopIndex = 0; gridLoopIndex < numJacGrids; ++gridLoopIndex)
	{
		signed char gridIndex = sortedJacGridIndices[gridLoopIndex];

		if (jacGridInfos[gridIndex].isLinkGrid())
		{
			for (int linkIndex = 0; linkIndex < numLinks; ++linkIndex)
			{
				const unsigned char cellA = sortedLinks[linkIndex].m_cellA;
				const unsigned char cellB = sortedLinks[linkIndex].m_cellB;
				const unsigned char linkIdx = (unsigned char)hknpSpaceSplitter::getLinkIdxUnchecked(cellA, cellB);

				if (jacGrids[gridIndex].at(linkIdx)->getLinkedNumElements() > 0)
				{
					createTask(lastTaskInCell, tasks, dependencies, solverStepInfo, hknpSolverSchedulerTaskData::ProcessSolver, (unsigned char)gridIndex, linkIdx, cellA, cellB);
				}
			}
		}
		else
		{
			hkInplaceArray<CellInfo, 32, hkContainerHeapAllocator> cellInfos;
			cellInfos.reserve(numCells);

			for (int cell = 0; cell < numCells; ++cell)
			{
				const int numElements = jacGrids[gridIndex].at(cell)->getLinkedNumElements();
				if (numElements != 0)
				{
					cellInfos.pushBackUnchecked(CellInfo(numElements, cell));
				}
			}

			hkAlgorithm::quickSort(cellInfos.begin(), cellInfos.getSize(), &hasMoreElements);

			for (int i = 0; i < cellInfos.getSize(); ++i)
			{
				unsigned char cell = (unsigned char)cellInfos[i].m_cell;
				createTask(lastTaskInCell, tasks, dependencies, solverStepInfo, hknpSolverSchedulerTaskData::ProcessSolver, (unsigned char)gridIndex, cell, cell, cell);
			}
		}
	}

	for (unsigned char cellIndex = 0; cellIndex < numCells; ++cellIndex)
	{
		hkTaskGraph::TaskId lastTaskUsingCell = lastTaskInCell[cellIndex];

		if (lastTaskUsingCell.isValid() && (int)lastTaskUsingCell.value() >= numNonSolverTasks)
		{
			hknpSolverSchedulerTask* task = &tasks[lastTaskUsingCell.value()];
			if (task->m_data.m_cellA == cellIndex)
			{
				task->m_data.m_flags |= 1;
			}
			if (task->m_data.m_cellB == cellIndex && task->m_data.m_cellA != task->m_data.m_cellB)
			{
				task->m_data.m_flags |= 2;
			}
		}
		else if ((*motionGrid)[cellIndex].m_numElements > 0)
		{
			createTask(lastTaskInCell, tasks, dependencies, solverStepInfo, hknpSolverSchedulerTaskData::ProcessMotion, 0, 0, cellIndex, cellIndex);
		}
	}

	for (int i = 0; i < tasks.getSize(); ++i)
	{
		taskGraph->addTask(&tasks[i]);
	}

	for (int i = 0; i < dependencies.getSize(); ++i)
	{
		taskGraph->addDependency(dependencies[i].m_parentId, dependencies[i].m_childId);
	}

	int microStep = 1;
	for (int step = 0; step < numSteps; ++step)
	{
		for (; microStep < numMicroSteps; ++microStep)
		{
			for (int taskIndex = numNonSolverTasks; taskIndex < tasks.getSize(); ++taskIndex)
			{
				hknpSolverSchedulerTask* task = &tasks[taskIndex];
				hkTaskGraph::TaskId taskId = taskGraph->addTask(task);

				const unsigned char cellA = task->m_data.m_cellA;

				hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> lastTaskUsingCell = lastTaskInCell[cellA];
				if (lastTaskUsingCell.isValid())
				{
					taskGraph->addDependency(lastTaskUsingCell, taskId);
				}

				const unsigned char cellB = task->m_data.m_cellB;
				if (cellA != cellB)
				{
					hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> lastTaskUsingCellB = lastTaskInCell[cellB];
					if (lastTaskUsingCellB.isValid())
					{
						taskGraph->addDependency(lastTaskUsingCellB, taskId);
					}
				}

				lastTaskInCell[cellA] = taskId;
				lastTaskInCell[cellB] = taskId;
			}
		}
		microStep = 0;
	}
}
}   // namespace ns_hknpSolverScheduler_addSolverTasks

// @f4 0x1419e2080  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkTaskGraph_Dependency_ctor {
// Havok array with an initial buffer taken from the thread's stack allocator: construction takes room for
// the requested capacity from the stack allocator (none for a capacity of zero).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Takes room for n elements from the thread's stack allocator.
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(stack.fastBlockAlloc((sizeof(T) * n + 127) & ~127));
}

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkTaskGraph
{
public:
    struct Dependency
    {
    public:
        int unk00;
    };
};

// src: PC_PDB_2019 0x1419e2080
template <>
hkLocalArray<hkTaskGraph::Dependency>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<hkTaskGraph::Dependency>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkTaskGraph_Dependency_ctor

// @f4 0x1419e2360  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkTaskGraph_Dependency_dtor {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkTaskGraph
{
public:
    struct Dependency
    {
    public:
        int unk00;
    };
};

// src: PC_PDB_2019 0x1419e2360
template <>
hkLocalArray<hkTaskGraph::Dependency>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkTaskGraph_Dependency_dtor
