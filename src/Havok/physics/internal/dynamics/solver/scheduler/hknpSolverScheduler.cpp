// Functions of Havok/physics/internal/dynamics/solver/scheduler/hknpSolverScheduler in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>
#include "havok_base.h"
#include "BSTArray.h"
#include "shared/HashSlot.h"
#include "shared/StackAlloc.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "shared/HeapAllocator.h"
#include "fields/hknpSolverSchedulerTask.h"
#include "types/hkTask.h"
#include "types/hkTaskGraph.h"
#include "types/hknpDeactivationStepInfo.h"
#include "types/hknpIdxRange.h"

// @f4 0x1419e0750  Havok/physics/internal/dynamics/solver/scheduler/hknpSolverScheduler.cpp:491
namespace ns_hknpSolverSchedulerTask_process {
typedef __int64 (*Callback)(int);
extern __int64 imp_TlsGetValue;
extern unsigned char str_Et[];
extern unsigned char str_TtPhysics[];
extern unsigned char str_TtSolve[];
extern int hkMonitorStream_m_instance;
extern int hkThreadNumber;
void hknpSolverScheduler_executeTask(__int64, __int64, int, int, int, __int64);

__int64 hknpSolverSchedulerTask_process(__int64 obj)
{
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr7;
    __int64 ptr8;
    __int64 value = ((Callback)imp_TlsGetValue)((int)(unsigned int)hkThreadNumber);
    unsigned int value2 = hkMonitorStream_m_instance;
    __int64 value3 = value;
    __int64 ptr = ((Callback)imp_TlsGetValue)((int)value2);
    __int64 ptr2 = ptr;
    if ((int)(unsigned int)value3 > 0) {
        ptr3 = *(__int64*)(ptr + 8);
        if ((unsigned __int64)ptr3 < (unsigned __int64)*(__int64*)(ptr + 0x18)) {
            *(__int64*)ptr3 = (__int64)str_TtPhysics;
            *(int*)(ptr3 + 8) = (unsigned int)__rdtsc();
            *(__int64*)(ptr2 + 8) = ptr3 + 16;
        }
        ptr4 = *(__int64*)(ptr2 + 8);
        if ((unsigned __int64)ptr4 < (unsigned __int64)*(__int64*)(ptr2 + 0x18)) {
            *(__int64*)ptr4 = (__int64)str_TtSolve;
            *(int*)(ptr4 + 8) = (unsigned int)__rdtsc();
            *(__int64*)(ptr2 + 8) = ptr4 + 16;
        }
    }
    __int64 ptr5 = *(__int64 *)&((fields::hknpSolverSchedulerTask *)obj)->m_solverStepInfo;
    hknpSolverScheduler_executeTask((__int64)(int)value3 * 992 + (*(__int64*)(ptr5 + 0x10) + 16), ptr5, (unsigned int)((fields::hknpSolverSchedulerTask *)obj)->m_subStep, (unsigned int)((fields::hknpSolverSchedulerTask *)obj)->m_microStep, (int)value3, obj + 24);
    __int64 ptr6 = *(__int64 *)&((fields::hknpSolverSchedulerTask *)obj)->m_solverStepInfo;
    unsigned int value4 = ((fields::hknpSolverSchedulerTask *)obj)->m_microStep;
    __int64 result = (unsigned int)*(int*)((char*)*(__int64*)(ptr6 + 0x28) + 0xbc) - 1;
    if (value4 == (unsigned int)result) {
        ((fields::hknpSolverSchedulerTask *)obj)->m_subStep += (unsigned char)1;
        ((fields::hknpSolverSchedulerTask *)obj)->m_microStep = 0;
    } else {
        ((fields::hknpSolverSchedulerTask *)obj)->m_microStep = (unsigned char)((unsigned char)value4 + 1);
    }
    if ((int)(unsigned int)value3 > 0) {
        ptr7 = *(__int64*)(ptr2 + 8);
        if ((unsigned __int64)ptr7 < (unsigned __int64)*(__int64*)(ptr2 + 0x18)) {
            *(__int64*)ptr7 = (__int64)str_Et;
            *(int*)(ptr7 + 8) = (unsigned int)__rdtsc();
            result = ptr7 + 16;
            *(__int64*)(ptr2 + 8) = result;
        }
        ptr8 = *(__int64*)(ptr2 + 8);
        if ((unsigned __int64)ptr8 < (unsigned __int64)*(__int64*)(ptr2 + 0x18)) {
            *(__int64*)ptr8 = (__int64)str_Et;
            *(int*)(ptr8 + 8) = (unsigned int)__rdtsc();
            result = ptr8 + 16;
            *(__int64*)(ptr2 + 8) = result;
        }
    }
    return result;
}
}   // namespace ns_hknpSolverSchedulerTask_process

// @f4 0x1419e08a0  Havok/physics/internal/dynamics/solver/scheduler/hknpSolverScheduler.cpp:511
namespace ns_hknpSolverSchedulerTask_getName {
// src: PC_PDB_2019 0x1419e08a0
// virtual void hknpSolverSchedulerTask::getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const
// (Havok/Physics/Internal/Dynamics/Solver/Scheduler/hknpSolverScheduler.cpp): names the task for a dependency graph
// dump as "<code>(<a>,<b>)" from its task data, and gives the graph node's shape attributes.



struct hknpSolverStepInfo;

// src: PC_PDB_2019 (hknpSolverSchedulerTaskData; field names reasoned from their use in the task name)
struct hknpSolverSchedulerTaskData
{
    unsigned char m_stage;          // 00
    unsigned char m_stageType;      // 01
    unsigned char m_unk02;          // 02
    unsigned char m_firstIndex;     // 03
    unsigned char m_secondIndex;    // 04
};

// src: PC_PDB_2019 (hknpSolverSchedulerTask)
struct hknpSolverSchedulerTask : public hkTask
{
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const;

    hknpSolverStepInfo* m_solverStepInfo;       // 10
    hknpSolverSchedulerTaskData m_data;         // 18
};

void hknpSolverSchedulerTask::getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const
{
    const char* attributes = "shape=box";
    const char* type;
    switch (m_data.m_stage) {
    case 0:
        switch (m_data.m_stageType) {
        case 0:
            type = "JC";
            attributes = "shape=diamond,style=rounded";
            break;
        case 1:
            type = "MC";
            attributes = "shape=ellipse";
            break;
        case 2:
            type = "FC";
            attributes = "shape=ellipse";
            break;
        default:
            type = "?C";
            break;
        }
        break;
    case 1:
        type = "IN";
        break;
    case 2:
        type = "GC";
        break;
    case 3:
        type = "AB";
        break;
    default:
        type = "??";
        break;
    }
    nameOut.printf("%s(%d,%d)", type, m_data.m_firstIndex, m_data.m_secondIndex);
    if (nodeAttributesOut)
        *nodeAttributesOut = attributes;
}
}   // namespace ns_hknpSolverSchedulerTask_getName

// @f4 0x1419e1720  Havok/physics/internal/dynamics/solver/scheduler/hknpSolverScheduler.cpp:479
namespace ns_hknpSolverScheduler_addNonSolverTasks {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpSolverStepInfo;


struct hknpSolverSchedulerTaskData {
    enum ProcessType { SOLVE, SUB_INTEGRATE, GARBAGE_COLLECT_INACTIVE_CACHES, ADD_ACTIVE_BODY_PAIRS };

    hknpSolverSchedulerTaskData() {}
    explicit hknpSolverSchedulerTaskData(ProcessType type)
        : m_processType(type), m_gridType(0), m_linkIndex(0), m_cellIndex(0xff), m_otherCellIndex(0xff),
          m_subIntegrateFlags(0) {}

    hkEnum<ProcessType, hkUint8> m_processType;
    hkUint8 m_gridType;
    hkUint8 m_linkIndex;
    hkUint8 m_cellIndex;
    hkUint8 m_otherCellIndex;
    hkUint8 m_subIntegrateFlags;
};

__declspec(align(16)) struct hknpSolverSchedulerTask : hkTask {
    hknpSolverSchedulerTask() {}
    hknpSolverSchedulerTask(hknpSolverSchedulerTaskData::ProcessType type, hknpSolverStepInfo* stepInfo)
        : m_stepInfo(stepInfo), m_iteration(0), m_subStep(0)
    {
        ::new (&m_data) hknpSolverSchedulerTaskData(type);
    }

    virtual void process();
    virtual void getName(hkStringBuf& name, hkStringBuf* attributes) const;

    hknpSolverStepInfo* m_stepInfo;
    hknpSolverSchedulerTaskData m_data;
    hkUint16 m_taskDataPadding;
    hkUint8 m_iteration;
    hkUint8 m_subStep;
};

class hknpSolverScheduler {
public:
    static void addNonSolverTasks(hkTaskGraph* graph, hkArray<hknpSolverSchedulerTask>& tasks, int numTypes,
                                  const hknpSolverSchedulerTaskData::ProcessType* types, hknpSolverStepInfo* stepInfo);
};

// src: PC_PDB_2019 0x1419e1720
void hknpSolverScheduler::addNonSolverTasks(hkTaskGraph*, hkArray<hknpSolverSchedulerTask>& tasks, int numTaskTypes,
                                           const hknpSolverSchedulerTaskData::ProcessType* taskTypes,
                                           hknpSolverStepInfo* solverStepInfo)
{
    for (int i = 0; i < numTaskTypes; ++i) {
        const hknpSolverSchedulerTaskData::ProcessType taskType = taskTypes[i];
        new (&tasks._expandOne(hkContainerHeapAllocator_s_alloc)) hknpSolverSchedulerTask(taskType, solverStepInfo);
    }
}
}   // namespace ns_hknpSolverScheduler_addNonSolverTasks

// @f4 0x1419e1820  Havok/physics/internal/dynamics/solver/scheduler/hknpSolverScheduler.cpp:586
namespace ns_hknpSolverScheduler_executeTask {
// src: PC_PDB_2019 0x1419e1820
class hknpSolverData;
template <typename T> class hknpGrid {};

class hknpSimulationThreadContext {
public:
    unsigned char m_f00[0x250];
    hknpDeactivationStepInfo* m_deactivationStepInfo_m_storage;
    hknpGrid<hknpIdxRange>* m_cellIdxToGlobalSolverId_m_storage;
};

class hknpSolverStepInfo {
public:
    unsigned char m_f00[0x18];
    const hknpSolverData* m_solverData;
    unsigned char m_f20[8];
    struct {
        unsigned char m_f00[0xbc];
        int m_f0bc;
    }* m_f28;
};

struct hknpSolverSchedulerTaskData {
    unsigned char m_type;
    unsigned char m_grid;
    unsigned char m_gridEntryIndex;
    unsigned char m_cellA;
    unsigned char m_cellB;
    unsigned char m_flags;
};

void hknpAddActiveBodyPairsProcess(const hknpSolverData* a, hknpDeactivationStepInfo* b, hknpGrid<hknpIdxRange>* c);
void hknpGarbageCollectInactiveCachesProcess(const hknpSimulationThreadContext& a, unsigned char b);
void hknpSubIntegrateProcess(const hknpSimulationThreadContext& a, int b, int c, int d, unsigned char e, hknpSolverStepInfo* f);
void hknpStepConstraintJacobianProcess(const hknpSimulationThreadContext& a, int b, int c, int d, unsigned char e, unsigned char f, unsigned char g, unsigned char h, hknpSolverStepInfo* i);

class hknpSolverScheduler {
public:
    static bool executeTask(const hknpSimulationThreadContext& threadCtx, hknpSolverStepInfo* __restrict stepInfo, int a, int b, int c, const hknpSolverSchedulerTaskData& taskData);
};

bool hknpSolverScheduler::executeTask(const hknpSimulationThreadContext& tl, hknpSolverStepInfo* __restrict solverInfo, int iStep, int microStep, int threadIdx, const hknpSolverSchedulerTaskData& taskData) {
    bool doNonSolver = (iStep == 0 && microStep == 0);
    bool doSubIntegrate = (microStep == solverInfo->m_f28->m_f0bc - 1);
    unsigned char cellB = taskData.m_cellB;
    unsigned char cellA = taskData.m_cellA;
    switch (taskData.m_type) {
    case 0:
        hknpStepConstraintJacobianProcess(tl, iStep, microStep, threadIdx, taskData.m_grid, taskData.m_gridEntryIndex, cellA, cellB, solverInfo);
        break;
    case 1:
        if (doSubIntegrate) {
            hknpSubIntegrateProcess(tl, iStep, microStep, threadIdx, cellA, solverInfo);
        }
        break;
    case 2:
        if (doNonSolver) {
            hknpGarbageCollectInactiveCachesProcess(tl, cellA);
        }
        break;
    case 3:
        if (doNonSolver) {
            hknpAddActiveBodyPairsProcess(solverInfo->m_solverData, tl.m_deactivationStepInfo_m_storage, tl.m_cellIdxToGlobalSolverId_m_storage);
        }
        break;
    }
    if (doSubIntegrate) {
        if (taskData.m_flags & 1) {
            hknpSubIntegrateProcess(tl, iStep, microStep, threadIdx, cellA, solverInfo);
        }
        if (taskData.m_flags & 2) {
            hknpSubIntegrateProcess(tl, iStep, microStep, threadIdx, cellB, solverInfo);
        }
    }
    return false;
}
}   // namespace ns_hknpSolverScheduler_executeTask

// @f4 0x1419e19b0  Havok/physics/internal/dynamics/solver/scheduler/hknpSolverScheduler.cpp:43
bool hasMoreElements(const int* left, const int* right)
{
    return *left > *right;
}

// @f4 0x1419e19c0  Havok/physics/internal/dynamics/solver/scheduler/hknpSolverScheduler.cpp:283
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_createTask {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpSolverStepInfo;


// src: Havok 2014.1.0 SDK, Common/Base/Thread/Task/hkTaskGraph.h (nested handle discriminant and Dependency)
struct hkTaskGraph
{
    struct TaskIdDiscriminant {};
    typedef hkHandle<unsigned short, 65535, TaskIdDiscriminant> TaskId;

    struct Dependency
    {
        TaskId m_parentId;
        TaskId m_childId;
    };
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h (class, members)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PDB 1.10.155 (class, the enumeration and its enumerators, members, the constructors)
struct hknpSolverSchedulerTaskData
{
    enum ProcessType
    {
        PROCESS_STEP_JACOBIAN_CONSTRAINT = 0,
        PROCESS_STEP_SUBINTEGRATE = 1,
        PROCESS_GC_INACTIVE_CACHES = 2,
        PROCESS_ADD_ACTIVE_BODY_PAIRS = 3
    };

    hknpSolverSchedulerTaskData();
    hknpSolverSchedulerTaskData(ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB);

    hkEnum<ProcessType, unsigned char> m_processType;
    unsigned char m_grid;
    unsigned char m_gridEntryIndex;
    unsigned char m_cellA;
    unsigned char m_cellB;
    unsigned char m_launchAB;
    unsigned short m_pad;
};

// src: PDB 1.10.155 0x1419e2280
inline hknpSolverSchedulerTaskData::hknpSolverSchedulerTaskData() {}

// src: PDB 1.10.155 0x1419e2250
inline hknpSolverSchedulerTaskData::hknpSolverSchedulerTaskData(ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB)
    : m_processType(processType), m_grid(grid), m_gridEntryIndex(gridEntryIndex), m_cellA(cellA), m_cellB(cellB), m_launchAB(0)
{
}

// src: PDB 1.10.155 (class, base, members, the constructors, virtual functions)
struct hknpSolverSchedulerTask : public hkTask
{
    hknpSolverSchedulerTask() {}
    hknpSolverSchedulerTask(hknpSolverStepInfo* solverStepInfo, hknpSolverSchedulerTaskData::ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB);

    virtual void process();
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut = 0) const;

    hknpSolverStepInfo* m_solverStepInfo;
    hknpSolverSchedulerTaskData m_data;
    unsigned char m_subStep;
    unsigned char m_microStep;
    unsigned char unknown022[0xe];
};

// src: PDB 1.10.155 0x1419e21e0
inline hknpSolverSchedulerTask::hknpSolverSchedulerTask(hknpSolverStepInfo* solverStepInfo, hknpSolverSchedulerTaskData::ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB)
    : m_solverStepInfo(solverStepInfo), m_subStep(0), m_microStep(0)
{
    new (&m_data) hknpSolverSchedulerTaskData(processType, grid, gridEntryIndex, cellA, cellB);
}

// src: PDB 1.10.155 0x1419e19c0
void createTask(hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>& lastTaskInCell, hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator>& tasks, hkLocalArray<hkTaskGraph::Dependency>& dependencies, hknpSolverStepInfo* solverStepInfo, hknpSolverSchedulerTaskData::ProcessType processType, unsigned char gridIndex, unsigned char linkIndex, unsigned char cellA, unsigned char cellB)
{
    hkTaskGraph::TaskId taskId(tasks.getSize());
    hkTask* task = ::new (&tasks.expandOne()) hknpSolverSchedulerTask(solverStepInfo, processType, gridIndex, linkIndex, cellA, cellB);

    if (lastTaskInCell[cellA].isValid())
    {
        hkTaskGraph::Dependency& dependency = dependencies.expandOne();
        dependency.m_parentId = lastTaskInCell[cellA];
        dependency.m_childId = taskId;
    }
    lastTaskInCell[cellA] = taskId;

    if (cellA != cellB)
    {
        if (lastTaskInCell[cellB].isValid())
        {
            hkTaskGraph::Dependency& dependency = dependencies.expandOne();
            dependency.m_parentId = lastTaskInCell[cellB];
            dependency.m_childId = taskId;
        }
    }
    lastTaskInCell[cellB] = taskId;
}
}   // namespace ns_createTask
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419e1bf0  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_hkTaskGraph_Dependency {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1419e1bf0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkTaskGraph_Dependency(int n, const char*) {
    StackAlloc* mem = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = mem->cur;
    char* next = p + sz;
    if (sz <= mem->maxSize && next <= mem->end) {
        mem->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(mem, sz);
}
}   // namespace ns_hkAllocateStack_hkTaskGraph_Dependency

// @f4 0x1419e1c40  Havok/common/base/memory/router/hkMemoryRouter.h:383
namespace ns_hkDeallocateStack_hkTaskGraph_Dependency {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1419e1c40)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    uint64_t f0[2];
    int m_slabSize;
    int f14;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* ptr, int size);

void hkDeallocateStack_hkTaskGraph_Dependency(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkTaskGraph_Dependency

// @f4 0x1419e1cb0  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler {
struct JacGridPrioritySorter
{
    void* m_pContext;
};

void hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler(void* pArr, int iLow, int iHigh, JacGridPrioritySorter cmpLess);

void hkAlgorithm_quickSort_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler(void* pArr, int iSize, JacGridPrioritySorter cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler

// @f4 0x1419e1cf0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler {
namespace
{
// Orders jacobian grid cells by their priority byte.  src: PDB name; layout from the code (8-byte entries, priority at +4)
struct JacGridPrioritySorter
{
    struct Cell
    {
        uint32_t uiData;
        uint8_t ucPriority;
        uint8_t pad05[3];
    };

    bool operator()(unsigned char a, unsigned char b) const { return m_cells[a].ucPriority < m_cells[b].ucPriority; }

    const Cell* m_cells;
};
}

// hkAlgorithm::quickSortRecursive<unsigned char, JacGridPrioritySorter> (Havok's hkSort.inl).
// src: PC_PDB_2019 0x1419e1cf0
void hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler(unsigned char* pArr, int d, int h, JacGridPrioritySorter cmpLess)
{
    int i, j;
    unsigned char zal;
begin:
    i = h;
    j = d;
    zal = pArr[(d + h) >> 1];
    do
    {
        while (cmpLess(pArr[j], zal)) j++;
        while (cmpLess(zal, pArr[i])) i--;
        if (i >= j)
        {
            if (i != j)
            {
                unsigned char t = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = t;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler(pArr, d, i, cmpLess);
    if (j < h)
    {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler

// @f4 0x1419e1dd0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_CellInfo {
// src: PDB 1.10.155
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Elem { uint64_t raw; };

void quickSortRecursive(
    Elem* pArr,
    int d,
    int h,
    bool (*cmpLess)(const Elem&, const Elem&))
{
    int i, j;
    __declspec(align(16)) Elem str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Elem zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_CellInfo

// @f4 0x1419e1f90  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_ctor_hknpSolverScheduler {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void* bufAlloc(int& reqNumBytesInOut);  // 18

	template <class T> T* _bufAlloc(int& reqNumInOut)
	{
		const int SIZE_ELEM = sizeof(T);
		int n = reqNumInOut * SIZE_ELEM;
		void* p = bufAlloc(n);
		reqNumInOut = n / SIZE_ELEM;
		return static_cast<T*>(p);
	}
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
	hkArray(int n);
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419e1f90
template <>
hkArray<unsigned char, hkContainerHeapAllocator>::hkArray(int n)
{
	m_data = 0;
	m_size = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	const int size = n;
	unsigned char* p = 0;
	if (n)
		p = hkContainerHeapAllocator::get()._bufAlloc<unsigned char>(n);
	m_data = p;
	m_size = size;
	m_capacityAndFlags = n ? n : DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_ctor_hknpSolverScheduler

// @f4 0x1419e2140  Havok/physics/physics/dynamics/simulation/multithreaded/hknpsimulationtaskcontext.h:58
namespace ns_hknpSolveTaskContext_ctor {
extern unsigned long hkThreadNumber, hkMonitorStream_m_instance;
class hkMonitorStream
{
    struct TimerCommand {const char* command;unsigned int time0,time1;};
public:
    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
    bool memoryAvailable() const {return m_end.val()<m_capacityMinus16.val();}
    char* getEnd() const {return m_end.val();}
    void setEnd(char* end) {m_end=end;}
    void TimerBegin(const char* name)
    {
        {
            TimerCommand* timer=reinterpret_cast<TimerCommand*>(getEnd());
            timer->command=name;
            timer->time0=static_cast<unsigned int>(__rdtsc());
            setEnd(reinterpret_cast<char*>(timer+1));
        }
    }
};
struct hknpSolveTaskContext
{
    const int m_threadIndex;
    hkMonitorStream& m_monitorStream;
    hknpSolveTaskContext();
};
// src: PC_PDB_2019 0x1419e2140
hknpSolveTaskContext::hknpSolveTaskContext() : m_threadIndex(static_cast<int>(reinterpret_cast<intptr_t>(TlsGetValue(hkThreadNumber)))), m_monitorStream(*static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)))
{
    if(m_threadIndex>0) {
        if(m_monitorStream.memoryAvailable()) m_monitorStream.TimerBegin("TtPhysics");
        if(m_monitorStream.memoryAvailable()) m_monitorStream.TimerBegin("TtSolve");
    }
}
}   // namespace ns_hknpSolveTaskContext_ctor

// @f4 0x1419e2290  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_CellInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419e2290)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_CellInfo_hkContainerHeapAllocator_dtor

// @f4 0x1419e2300  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_CellInfo_32_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419e2300)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_CellInfo_32_hkContainerHeapAllocator_dtor

// @f4 0x1419e2540
namespace ns_hknpSolverSchedulerTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpSolverSchedulerTask_scalar_deleting_dtor

// @f4 0x1419e25a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_CellInfo_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_CellInfo_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t numBytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, numBytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_CellInfo_clearAndDeallocate

// @f4 0x1419e2600  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpSolverSchedulerTask_expandOne {
struct hknpSolverSchedulerTask
{
    void* vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
    uint64_t m_solverStepInfo;
    uint64_t m_data;
    uint64_t unk20;
    uint64_t unk28;
};

struct TaskEntryArray
{
    hknpSolverSchedulerTask* data;
    int32_t size;
    uint32_t capacityBits;
};

extern void* hkContainerHeapAllocator_s_alloc;
extern uint8_t hknpSolverSchedulerTask_vftable;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

hknpSolverSchedulerTask* hkArrayBase_hknpSolverSchedulerTask_expandOne(TaskEntryArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x30);

    hknpSolverSchedulerTask* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->vtable = &hknpSolverSchedulerTask_vftable;
        slot->m_memSizeAndRefCount = 0xffff0001;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hknpSolverSchedulerTask_expandOne

// @f4 0x1419e2670  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_CellInfo_reserve {
struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(LocalHashSlot* slot, void* key, LocalHashTable* table, int capacity, int mode);

LocalHashSlot* hkArrayBase_CellInfo_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int capacity = table->count & 0x3FFFFFFF;
    if (capacity < n)
    {
        const int cap2 = capacity * 2;
        if (n < cap2)
            n = cap2;
        hkArrayUtil_reserve(slot, alloc, table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_CellInfo_reserve

// @f4 0x1419e26f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_CellInfo_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1419e26f0

extern char hkContainerHeapAllocator_s_alloc[];


class CellInfo {
public:
    char m_pad[8];
};

class CellInfoArray {
public:
    CellInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_CellInfo_hkContainerHeapAllocator_clearAndDeallocate(CellInfoArray* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        HeapAllocator* allocator = reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(self->m_data,
            (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(CellInfo)));
        self->m_data = 0;
        self->m_capacityAndFlags = 0x80000000;
        return;
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_CellInfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419e2750  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hknpSolverSchedulerTask_hkContainerHeapAllocator_expandOne {
struct hknpSolverSchedulerTask
{
    void* vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
    uint64_t m_solverStepInfo;
    uint64_t m_data;
    uint64_t unk20;
    uint64_t unk28;
};

struct TaskEntryArray
{
    hknpSolverSchedulerTask* data;
    int32_t size;
    uint32_t capacityBits;
};

extern void* hkContainerHeapAllocator_s_alloc;
extern uint8_t hknpSolverSchedulerTask_vftable;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

hknpSolverSchedulerTask* hkArray_hknpSolverSchedulerTask_hkContainerHeapAllocator_expandOne(TaskEntryArray* array)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x30);

    hknpSolverSchedulerTask* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->m_memSizeAndRefCount = 0xffff0001;
        slot->vtable = &hknpSolverSchedulerTask_vftable;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hknpSolverSchedulerTask_hkContainerHeapAllocator_expandOne

// @f4 0x1419e2840  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_CellInfo_hkContainerHeapAllocator_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern void* hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArray_CellInfo_hkContainerHeapAllocator_reserve(HashTable* table, HashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, &hkContainerHeapAllocator_s_alloc, (LocalHashTable*)table, size, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_CellInfo_hkContainerHeapAllocator_reserve
