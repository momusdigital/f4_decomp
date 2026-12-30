// Functions of Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <windows.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <emmintrin.h>
#include "shared/AllocatorVtable.h"
#include "shared/ByteBuffer.h"
#include "shared/HashSlot.h"
#include "shared/StackAlloc.h"
#include "shared/ValueBuffer.h"
#include "shared/hkCachedHashMap.h"
#include "shared/hkStringMapOperations.h"
#include "hknpCollisionTypes.h"
#include "havok_base.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "fields/hkMonitorStreamFrameInfo.h"
#include "fields/hkMonitorStreamColorTable.h"
#include "types/hkMonitorStreamAnalyzerPrintByTypeInfo.h"
#include "types/hkbEventPayload.h"
#include "types/hkMonitorStreamAnalyzer.h"

// @f4 0x141a9e400  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:24
struct hkMonitorStreamStringMap;

struct hkMonitorStreamStringMap
{
    void* m_map_m_data; // +0x0
    int m_map_m_size; // +0x8
    unsigned int m_map_m_capacityAndFlags; // +0xc
};


hkMonitorStreamStringMap* hkMonitorStreamStringMap_ctor_hkMonitorStreamAnalyzer(hkMonitorStreamStringMap* apArg1)
{
    apArg1->m_map_m_capacityAndFlags = 0x80000000;
    apArg1->m_map_m_data = 0;
    apArg1->m_map_m_size = 0;
    return apArg1;
}

// @f4 0x141a9e420  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:28
// src: PC_PDB_2019 0x141a9e420  hkMonitorStreamStringMap::hkMonitorStreamStringMap(hkFinishLoadedObjectFlag f)
struct hkMonitorStreamStringMap_ctor_hkFinishLoadedObjectFlag
{
    hkMonitorStreamStringMap_ctor_hkFinishLoadedObjectFlag();
};

hkMonitorStreamStringMap_ctor_hkFinishLoadedObjectFlag::hkMonitorStreamStringMap_ctor_hkFinishLoadedObjectFlag()
{
}

// @f4 0x141a9e430  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:32
namespace ns_hkMonitorStreamStringMap_StringMap_ctor_hkMonitorStreamAnalyzer {
struct StringMap;

struct StringMap
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkMonitorStreamStringMap_StringMap_ctor_hkMonitorStreamAnalyzer(StringMap* apArg1)
{
    hkStringPtr_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkMonitorStreamStringMap_StringMap_ctor_hkMonitorStreamAnalyzer

// @f4 0x141a9e460  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:36
namespace ns_hkMonitorStreamStringMap_StringMap_ctor_hkFinishLoadedObjectFlag {
struct StringMap;

struct StringMap
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkMonitorStreamStringMap_StringMap_ctor_hkFinishLoadedObjectFlag(StringMap* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkMonitorStreamStringMap_StringMap_ctor_hkFinishLoadedObjectFlag

// @f4 0x141a9e490  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:124
namespace ns_hkMonitorStreamFrameInfo_ctor_hkMonitorStreamAnalyzer {
extern void hkStringPtr_ctor_char(uint64_t, uint64_t);

int64_t hkMonitorStreamFrameInfo_ctor_hkMonitorStreamAnalyzer(int64_t self)
{
  hkStringPtr_ctor_char((uint64_t)(self), (uint64_t)("Unknown Heading"));
  *(uint64_t *)(self + 0xc) = 1;
  *(uint32_t *)&((fields::hkMonitorStreamFrameInfo *)self)->m_indexOfTimer0 = 0;
  *(uint64_t *)(self + 0x20) = 0;
  *(uint32_t *)&((fields::hkMonitorStreamFrameInfo *)self)->m_timerFactor0 = 0x3f800000;
  *(uint64_t *)(self + 0x18) = 0x3f800000;
  return self;
}
}   // namespace ns_hkMonitorStreamFrameInfo_ctor_hkMonitorStreamAnalyzer

// @f4 0x141a9e4e0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2326
extern uint64_t hkString_strCasecmp(uint64_t, uint64_t);

uint32_t hkMonitorStreamColorTable_findColor(int64_t self,uint64_t color)
{
  int strCasecmp;
  int index;
  int64_t index2;

  index = 0;
  if (0 < ((fields::hkMonitorStreamColorTable *)self)->m_colorPairs_m_size) {
    index2 = 0;
    do {
      strCasecmp = (int)hkString_strCasecmp((uint64_t)(*(uint64_t *)(index2 + *(int64_t *)&((fields::hkMonitorStreamColorTable *)self)->m_colorPairs_m_data) &
                            0xfffffffffffffffe), (uint64_t)(color));
      if (strCasecmp == 0) {
        return *(uint32_t *)(*(int64_t *)&((fields::hkMonitorStreamColorTable *)self)->m_colorPairs_m_data + 8 + (int64_t)index * 0x10);
      }
      index = index + 1;
      index2 = index2 + 0x10;
    } while (index < ((fields::hkMonitorStreamColorTable *)self)->m_colorPairs_m_size);
  }
  return ((fields::hkMonitorStreamColorTable *)self)->m_defaultColor;
}

// @f4 0x141a9e600  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2194
namespace ns_hkMonitorStreamColorTable_setupDefaultColorTable {
extern "C" unsigned int hkColor_MAROON;
extern "C" unsigned int hkColor_DARKRED;
extern "C" unsigned int hkColor_RED;
extern "C" unsigned int hkColor_CRIMSON;
extern "C" unsigned int hkColor_ORCHID;
extern "C" unsigned int hkColor_MEDIUMPURPLE;
extern "C" unsigned int hkColor_BLUE;
extern "C" unsigned int hkColor_MIDNIGHTBLUE;
extern "C" unsigned int hkColor_DARKSLATEBLUE;
extern "C" unsigned int hkColor_CORNFLOWERBLUE;
extern "C" unsigned int hkColor_LIGHTBLUE;
extern "C" unsigned int hkColor_SPRINGGREEN;
extern "C" unsigned int hkColor_SEAGREEN;
extern "C" unsigned int hkColor_LIMEGREEN;
extern "C" unsigned int hkColor_DARKGREEN;
extern "C" unsigned int hkColor_GREEN;
extern "C" unsigned int hkColor_FORESTGREEN;
extern "C" unsigned int hkColor_DARKSEAGREEN;
extern "C" unsigned int hkColor_LIGHTGREEN;
extern "C" unsigned int hkColor_PALEGREEN;
extern "C" unsigned int hkColor_BEIGE;
extern "C" unsigned int hkColor_OLIVE;
extern "C" unsigned int hkColor_YELLOW;
extern "C" unsigned int hkColor_DARKKHAKI;
extern "C" unsigned int hkColor_KHAKI;
extern "C" unsigned int hkColor_PALEGOLDENROD;
extern "C" unsigned int hkColor_WHEAT;
extern "C" unsigned int hkColor_GOLD;
extern "C" unsigned int hkColor_ORANGE;
extern "C" unsigned int hkColor_TAN;
extern "C" unsigned int hkColor_DARKORANGE;
extern "C" unsigned int hkColor_PINK;
extern "C" unsigned int hkColor_BROWN;
extern "C" unsigned int hkColor_GREY25;

struct hkMonitorStreamColorTable {
    void addColor(const char* name, unsigned int color);
    void setupDefaultColorTable();
};

// src: PC_PDB_2019 0x141a9e600
void hkMonitorStreamColorTable::setupDefaultColorTable() {
    addColor("Physics 2012", hkColor_GREY25);
    addColor("NarrowPhase", hkColor_CORNFLOWERBLUE);
    addColor("Broadphase", hkColor_BLUE);
    addColor("3AxisSweep", hkColor_MIDNIGHTBLUE);
    addColor("WaitForExport", hkColor_DARKSLATEBLUE);
    addColor("SplitIsle", hkColor_BROWN);
    addColor("PostCollide", hkColor_BEIGE);
    addColor("Maintenance", hkColor_YELLOW);
    addColor("InterIsland", hkColor_YELLOW);
    addColor("PendingOps", hkColor_YELLOW);
    addColor("ConstraintCallbacks", hkColor_YELLOW);
    addColor("SingleObj", hkColor_TAN);
    addColor("TOIs", hkColor_GOLD);
    addColor("PostSimCB", hkColor_WHEAT);
    addColor("Integrate", hkColor_GREEN);
    addColor("Actions", hkColor_SPRINGGREEN);
    addColor("SetupJobs", hkColor_LIMEGREEN);
    addColor("BuildJacTask", hkColor_SEAGREEN);
    addColor("BuildAccumulators", hkColor_OLIVE);
    addColor("BuildJacobians", hkColor_FORESTGREEN);
    addColor("Solver", hkColor_PALEGREEN);
    addColor("Solve", hkColor_PALEGREEN);
    addColor("IntegrateMotions", hkColor_LIGHTGREEN);
    addColor("SolverExport", hkColor_DARKSEAGREEN);
    addColor("GetNextJob", hkColor_DARKRED);
    addColor("GetNextTask", hkColor_DARKRED);
    addColor("FinishJob", hkColor_DARKRED);
    addColor("FinishTask", hkColor_DARKRED);
    addColor("FinishJobAndGetNext", hkColor_DARKRED);
    addColor("FinishTaskAndGetNext", hkColor_DARKRED);
    addColor("WaitForSignal", hkColor_MAROON);
    addColor("WaitForTasks", hkColor_MAROON);
    addColor("LockQueue", hkColor_RED);
    addColor("CriticalLock", hkColor_CRIMSON);
    addColor("hkSpuMoppRaycastQuery", hkColor_MEDIUMPURPLE);
    addColor("VehicleManager", hkColor_PALEGOLDENROD);
    addColor("Vehicle", hkColor_WHEAT);
    addColor("VehicleJob", hkColor_DARKKHAKI);
    addColor("ApplyVehicleForces", hkColor_KHAKI);
    addColor("Physics", 0xffffb300);
    addColor("PreCollide", hkColor_BEIGE);
    addColor("DispatchCommands", hkColor_GOLD);
    addColor("PostCollideEvent", hkColor_WHEAT);
    addColor("BroadPhase", hkColor_BLUE);
    addColor("NarrowPhase", hkColor_CORNFLOWERBLUE);
    addColor("2ndRoundNarrowPhase", hkColor_CORNFLOWERBLUE);
    addColor("PrepareConstraints", hkColor_LIMEGREEN);
    addColor("BuildConstraintJacobians", hkColor_LIMEGREEN);
    addColor("PreSolve", hkColor_OLIVE);
    addColor("Solve", hkColor_PALEGREEN);
    addColor("SolveConstraints", hkColor_LIGHTGREEN);
    addColor("SubIntegrate", hkColor_LIMEGREEN);
    addColor("UpdateBodies", hkColor_DARKSEAGREEN);
    addColor("PostSolve", hkColor_OLIVE);
    addColor("PostSimulateEvent", hkColor_WHEAT);
    addColor("WaitForMainThread", hkColor_DARKRED);
    addColor("WaitForWorkerThreads", hkColor_DARKRED);
    addColor("WaitForOtherTasks", hkColor_DARKRED);
    addColor("ReleaseSemaphore", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_1", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_2", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_3", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_4", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_5+", hkColor_MEDIUMPURPLE);
    addColor("hkaQuantizedSampleAndCombineJob", hkColor_ORCHID);
    addColor("SampleAndBlend", hkColor_MEDIUMPURPLE);
    addColor("hkaCpuSampleAnimationJob", hkColor_YELLOW);
    addColor("hkaCpuSampleAndCombineJob", hkColor_PALEGREEN);
    addColor("SpuAnim", hkColor_LIGHTBLUE);
    addColor("Cloth", hkColor_MEDIUMPURPLE);
    addColor("Simulate", hkColor_LIGHTGREEN);
    addColor("Accumulate Actions", hkColor_SPRINGGREEN);
    addColor("Collide", hkColor_DARKGREEN);
    addColor("Collide And Solve", hkColor_DARKGREEN);
    addColor("Input Conversion", hkColor_PINK);
    addColor("Output Conversion", hkColor_PINK);
    addColor("Mesh Mesh Deform", hkColor_LIGHTBLUE);
    addColor("Mesh Bone Deform", hkColor_LIGHTBLUE);
    addColor("Skin", hkColor_BLUE);
    addColor("Gather All Vertices", hkColor_YELLOW);
    addColor("Gather Some Vertices", hkColor_YELLOW);
    addColor("Copy Vertices", hkColor_YELLOW);
    addColor("Recalculate Some Normals", hkColor_ORANGE);
    addColor("Recalculate All Normals", hkColor_ORANGE);
    addColor("Update Some Vertex Frames (N)", hkColor_ORANGE);
    addColor("Update Some Vertex Frames (T)", hkColor_DARKORANGE);
    addColor("Update Some Vertex Frames (TB)", hkColor_DARKORANGE);
    addColor("Update All Vertex Frames (N)", hkColor_ORANGE);
    addColor("Update All Vertex Frames (T)", hkColor_DARKORANGE);
    addColor("Update All Vertex Frames (TB)", hkColor_DARKORANGE);
}
}   // namespace ns_hkMonitorStreamColorTable_setupDefaultColorTable

// @f4 0x141a9edd0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:86
namespace ns_hkMonitorStreamAnalyzer_ctor {
// src: PC_PDB_2019 0x141a9edd0
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerDebugAllocator_s_alloc; // hkContainerDebugAllocator::s_alloc
extern float hkMonitorStreamAnalyzer_g_lastFrameTime;             // last frame time (microseconds)

struct hkResult
{
    hkResult(int e) : m_enum(e) {}
    int m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

template <class T> class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkResult reserve(int n, hkMemoryAllocator& alloc)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return hkResult(0);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMonitorStreamFrameInfo;

class hkMonitorStreamAnalyzer
{
public:
    hkMonitorStreamAnalyzer(int memorySize, int numThreads, int numSpus);
    void resetNumThreads(int numThreads, int numSpus);
    hkArray<hkArray<hkMonitorStreamFrameInfo> > m_frameInfos; // +0x00
    hkArray<char> m_data;                                     // +0x10
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;                     // +0x28
};

hkMonitorStreamAnalyzer::hkMonitorStreamAnalyzer(int memorySize, int numThreads, int numSpus)
{
    hkMonitorStreamAnalyzer_g_lastFrameTime = 16666.6f;
    m_data.reserve(memorySize, hkContainerDebugAllocator_s_alloc);
    m_nodeIdForFrameOverview = "Physics 2012";
    resetNumThreads(numThreads, numSpus);
}
}   // namespace ns_hkMonitorStreamAnalyzer_ctor

// @f4 0x141a9ee80  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:427
namespace ns_hkMonitorStreamAnalyzer_captureFrameDetails {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkStringPtr_operator_assign(__int64, __int64);
void hkArrayUtil_reserveMore(__int64, __int64, int);
void hkString_memCpy(__int64, __int64, int);
void hkMonitorStreamFrameInfo_ctor_hkMonitorStreamAnalyzer(__int64);

__int64 hkMonitorStreamAnalyzer_captureFrameDetails(__int64 obj, __int64 obj2, __int64 monitorStreamBegin, __int64 monitorStreamEnd, __int64 info)
{
    unsigned int value3 = (unsigned int)*(int*)(obj + 0x1c) & 1073741823;
    unsigned int value4 = (unsigned int)monitorStreamEnd - (unsigned int)monitorStreamBegin;
    if ((int)(value3 - *(int*)(obj + 0x18)) < (int)value4) {
        *(unsigned char*)obj2 = 0;
        return obj2;
    }
    __int64 ptr = ((__int64)*(int*)(info + 0x1c) << 4) + *(__int64*)obj;
    if (*(int*)(ptr + 8) == (int)((unsigned int)*(int*)(ptr + 0xc) & 1073741823)) {
        hkArrayUtil_reserveMore((__int64)hkContainerHeapAllocator_s_alloc, ptr, 40);
    }
    __int64 value5 = *(int*)(ptr + 8);
    __int64 value6 = *(__int64*)ptr + ((value5 + (value5 << 2)) << 3);
    if (value6 != 0) {
        hkMonitorStreamFrameInfo_ctor_hkMonitorStreamAnalyzer(value6);
    }
    __int64 value7 = *(int*)(ptr + 8);
    __int64 ptr2 = *(__int64*)ptr + ((value7 + (value7 << 2)) << 3);
    unsigned int value8 = (unsigned int)value7 + 1;
    __int64 value9 = ptr2;
    *(int*)(ptr + 8) = value8;
    hkStringPtr_operator_assign(value9, info);
    unsigned int value10 = *(int*)(info + 8);
    unsigned int value11 = value4;
    *(int*)(ptr2 + 8) = value10;
    *(int*)(ptr2 + 0xc) = (unsigned int)*(int*)(info + 0xc);
    *(int*)(ptr2 + 0x10) = (unsigned int)*(int*)(info + 0x10);
    *(int*)(ptr2 + 0x14) = (unsigned int)*(int*)(info + 0x14);
    *(int*)(ptr2 + 0x18) = (unsigned int)*(int*)(info + 0x18);
    *(int*)(ptr2 + 0x1c) = (unsigned int)*(int*)(info + 0x1c);
    *(int*)(ptr2 + 0x20) = (unsigned int)*(int*)(info + 0x20);
    *(int*)(ptr2 + 0x24) = (unsigned int)*(int*)(info + 0x24);
    unsigned int value12 = *(int*)(obj + 0x18);
    *(int*)(ptr2 + 0x20) = value12;
    *(int*)(ptr2 + 0x24) = value12 + value4;
    __int64 value13 = *(int*)(obj + 0x18);
    unsigned int value14 = (unsigned int)value13 + value4;
    __int64 value15 = value13 + *(__int64*)(obj + 0x10);
    *(int*)(obj + 0x18) = value14;
    hkString_memCpy(value15, monitorStreamBegin, value11);
    *(unsigned char*)obj2 = 1;
    return obj2;
}
}   // namespace ns_hkMonitorStreamAnalyzer_captureFrameDetails

// @f4 0x141a9efd0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:95
namespace ns_hkMonitorStreamAnalyzer_resetNumThreads {
// Changing the number of monitored threads: resize the per-thread frame info lists, store the thread and SPU counts
// and reset the analyzer.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkMonitorStreamFrameInfo
{
    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    int m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

class hkMonitorStreamAnalyzer
{
public:
    void resetNumThreads(int numThreads, int numSpus);
    void reset();

    hkArray<hkArray<hkMonitorStreamFrameInfo, ContainerHeap>, ContainerHeap> m_frameInfos;
    hkArray<char, ContainerHeap> m_data;
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;
};

// src: PC_PDB_2019 0x141a9efd0
void hkMonitorStreamAnalyzer::resetNumThreads(int numThreads, int numSpus)
{
    m_frameInfos.setSize(numThreads + numSpus);
    m_numSpus = numSpus;
    m_numThreads = numThreads;
    reset();
}
}   // namespace ns_hkMonitorStreamAnalyzer_resetNumThreads

// @f4 0x141a9f140  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:104
namespace ns_hkMonitorStreamAnalyzer_reset {
template <class T>
class hkArray {
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    static void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void clear() {
        destruct(m_data, m_size);
        m_size = 0;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
struct hkMonitorStreamFrameInfo {
    hkStringPtr m_heading;
    uint64_t m_rest[4];
};
class hkMonitorStreamAnalyzer {
public:
    void reset();
    hkArray<hkArray<hkMonitorStreamFrameInfo> > m_frameInfos;   // 00
    hkArray<char> m_data;                                       // 10
    uint64_t m_nodeIdForFrameOverview;                          // 20
};

// src: PC_PDB_2019 0x141a9f140
void hkMonitorStreamAnalyzer::reset() {
    m_data.m_size = 0;
    for (int i = 0; i < m_frameInfos.getSize(); i++)
        m_frameInfos[i].clear();
}
}   // namespace ns_hkMonitorStreamAnalyzer_reset

// @f4 0x141aa0580  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:636
namespace ns_hkMonitorStreamAnalyzer_mergeTreesForCombinedThreadSummary {
class hkMonitorStreamAnalyzer {
public:
    struct Node;
    static void mergeTreesForCombinedThreadSummary(Node* mainTree, Node* subTree,
                                                   int destTimerId, int sourceTimerId,
                                                   float smoothingFactor);
};

struct hkMonitorStreamAnalyzer::Node {
    float m_value[12];
    unsigned int m_count[12];
    struct {
        Node** data;
        int size;
        int capacityAndFlags;
    } m_children;
};

// reduceMainTree (0x141aa3720)
static void reduceMainTree(hkMonitorStreamAnalyzer::Node* node, int timerId, float smoothingFactor) {
    node->m_count[timerId] = 0;
    node->m_value[timerId] *= smoothingFactor;
    for (int i = 0; i < node->m_children.size; ++i) {
        reduceMainTree(node->m_children.data[i], timerId, smoothingFactor);
    }
}

void mergeSubTree(hkMonitorStreamAnalyzer::Node* mainTree, hkMonitorStreamAnalyzer::Node* subTree,
                   int destTimerId, int sourceTimerId, float smoothingFactor);

// src: PC_PDB_2019 0x141aa0580
void hkMonitorStreamAnalyzer::mergeTreesForCombinedThreadSummary(
    Node* mainTree, Node* subTree, int destTimerId, int sourceTimerId, float smoothingFactor) {
    reduceMainTree(mainTree, destTimerId, smoothingFactor);
    mergeSubTree(mainTree, subTree, destTimerId, sourceTimerId, smoothingFactor);
}
}   // namespace ns_hkMonitorStreamAnalyzer_mergeTreesForCombinedThreadSummary

// @f4 0x141aa05b0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:643
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMonitorStreamAnalyzer_navigateMonitors {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkMonitorStreamAnalyzer::navigateMonitors (0x141aa05b0, 367 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?navigateMonitors@hkMonitorStreamAnalyzer@@SAPEAUNode@1@AEBUCursorKeys@1@PEAU21@@Z
// signature:  public: static struct hkMonitorStreamAnalyzer::Node * __cdecl hkMonitorStreamAnalyzer::navigateMonitors(struct hkMonitorStreamAnalyzer::CursorKeys const &,struct hkMonitorStreamAnalyzer::Node *)
// params:     hkMonitorStreamAnalyzer::CursorKeys const & keys, hkMonitorStreamAnalyzer::Node * activeNodeIn
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// lines:      40 statement groups from the dev PDB line table (1.10.155 rva 0x1aa05a0, identical)
//   +0x00..+0x07 hkmonitorstreamanalyzer.cpp:643  3 ins
//   +0x08..+0x0c hkmonitorstreamanalyzer.cpp:646  2 ins
//   +0x0d..+0x0e hkmonitorstreamanalyzer.cpp:648  1 ins
//   +0x0f..+0x10 hkmonitorstreamanalyzer.cpp:751  2 ins
//   +0x11..+0x15 hkmonitorstreamanalyzer.cpp:651  1 ins
//   +0x16..+0x20 hkmonitorstreamanalyzer.cpp:653  3 ins
//   +0x21..+0x25 hkmonitorstreamanalyzer.cpp:655  2 ins
//   +0x26..+0x36 hkmonitorstreamanalyzer.cpp:658  6 ins
//   +0x37..+0x3b hkmonitorstreamanalyzer.cpp:660  2 ins
//   +0x3c..+0x4a hkmonitorstreamanalyzer.cpp:658  5 ins
//   +0x4b..+0x4c hkmonitorstreamanalyzer.cpp:703  1 ins
//   +0x4d..+0x54 hkmonitorstreamanalyzer.cpp:662  2 ins
//   +0x55..+0x68 hkmonitorstreamanalyzer.cpp:670  6 ins
//   +0x69..+0x7b hkmonitorstreamanalyzer.cpp:672  6 ins
//   +0x7c..+0x7e hkmonitorstreamanalyzer.cpp:677  1 ins
//   +0x7f..+0x80 hkmonitorstreamanalyzer.cpp:679  1 ins
//   +0x81..+0x89 hkmonitorstreamanalyzer.cpp:681  2 ins
//   +0x8a..+0x93 hkmonitorstreamanalyzer.cpp:689  2 ins
//   +0x94..+0xa7 hkmonitorstreamanalyzer.cpp:692  5 ins
//   +0xa8..+0xae hkmonitorstreamanalyzer.cpp:694  2 ins
//   +0xaf..+0xbf hkmonitorstreamanalyzer.cpp:696  4 ins
//   +0xc0..+0xd4 hkmonitorstreamanalyzer.cpp:701  7 ins
//   +0xd5..+0xe1 hkmonitorstreamanalyzer.cpp:703  5 ins
//   +0xe2..+0xf0 hkmonitorstreamanalyzer.cpp:701  5 ins
//   +0xf1..+0xf7 hkmonitorstreamanalyzer.cpp:710  2 ins
//   +0xf8..+0xfa hkmonitorstreamanalyzer.cpp:712  1 ins
//   +0xfb..+0xfc hkmonitorstreamanalyzer.cpp:699  1 ins
//   +0xfd..+0x10f hkmonitorstreamanalyzer.cpp:705  4 ins
//   +0x110..+0x115 hkmonitorstreamanalyzer.cpp:721  2 ins
//   +0x116..+0x120 hkmonitorstreamanalyzer.cpp:723  3 ins
//   +0x121..+0x12a hkmonitorstreamanalyzer.cpp:725  2 ins
//   +0x12b..+0x12c hkmonitorstreamanalyzer.cpp:727  1 ins
//   +0x12d..+0x137 hkmonitorstreamanalyzer.cpp:729  3 ins
//   +0x138..+0x141 hkmonitorstreamanalyzer.cpp:732  2 ins
//   +0x142..+0x147 hkmonitorstreamanalyzer.cpp:738  2 ins
//   +0x148..+0x157 hkmonitorstreamanalyzer.cpp:740  5 ins
//   +0x158..+0x161 hkmonitorstreamanalyzer.cpp:742  2 ins
//   +0x162..+0x169 hkmonitorstreamanalyzer.cpp:746  1 ins
//   +0x16a..+0x16c hkmonitorstreamanalyzer.cpp:750  1 ins
//   +0x16d..+0x16e hkmonitorstreamanalyzer.cpp:751  2 ins
//   statement order: 643 646 648 751 651 653 655 658 660 658 703 662 670 672 677 679 681 689 692 694 696 701 703 701 710 712 699 705 721 723 725 727 729 732 738 740 742 746 750 751
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkMonitorStreamAnalyzer.obj  (module hkMonitorStreamAnalyzer.obj, compiler 17.0.61030.0, build_diff identical, tier high)
// source:     Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Base/hkBase.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175
// types:      4 defined here, 0 forward-declared, 3 enums
// enums:      hkMonitorStreamAnalyzer::Node::NodeFlags, hkMonitorStreamAnalyzer::Node::NodeType, hkMonitorStreamFrameInfo::AbsoluteTimeCounter (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkMonitorStreamAnalyzer;
struct hkMonitorStreamFrameInfo;
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175  (size 0x30)
class hkMonitorStreamAnalyzer
{
public:
    struct CursorKeys;
    struct Node;
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:373  (size 0x98)
    struct Node
    {
        enum NodeFlags {};   // enumerators are not in the PDB facts
        enum NodeType {};   // enumerators are not in the PDB facts
        float m_value[12];   // 0x0
        unsigned int m_count[12];   // 0x30
        hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator> m_children;   // 0x60
        double m_absoluteStartTime;   // 0x70
        hkMonitorStreamAnalyzer::Node* m_parent;   // 0x78
        const char* m_name;   // 0x80
        unsigned int m_userFlags;   // 0x88
        unsigned int m_totalCallCountForChildren;   // 0x8c
        hkEnum<hkMonitorStreamAnalyzer::Node::NodeType,unsigned short> m_type;   // 0x90
        hkFlags<hkMonitorStreamAnalyzer::Node::NodeFlags,unsigned short> m_flags;   // 0x92
    };
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:296  (size 0x4)
    struct CursorKeys
    {
        hkBool m_upPressed;   // 0x0
        hkBool m_downPressed;   // 0x1
        hkBool m_leftPressed;   // 0x2
        hkBool m_rightPressed;   // 0x3
    };
    static hkMonitorStreamAnalyzer::Node * navigateMonitors(hkMonitorStreamAnalyzer::CursorKeys const & keys, hkMonitorStreamAnalyzer::Node * activeNodeIn);   // the target
    hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator> m_frameInfos;   // 0x0
    hkArray<char,hkContainerDebugAllocator> m_data;   // 0x10
    int m_numThreads;   // 0x20
    int m_numSpus;   // 0x24
    const char* m_nodeIdForFrameOverview;   // 0x28
};
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:55  (size 0x28)
struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};   // enumerators are not in the PDB facts
    hkStringPtr m_heading;   // 0x0
    int m_indexOfTimer0;   // 0x8
    int m_indexOfTimer1;   // 0xc
    hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter,unsigned int> m_absoluteTimeCounter;   // 0x10
    float m_timerFactor0;   // 0x14
    float m_timerFactor1;   // 0x18
    int m_threadId;   // 0x1c
    int m_frameStreamStart;   // 0x20
    int m_frameStreamEnd;   // 0x24
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkMonitorStreamAnalyzer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 48 ? 1 : -1];
typedef char hkl_off0_m_frameInfos[offsetof(hkl_t0, m_frameInfos) == 0 ? 1 : -1];
typedef char hkl_off0_m_data[offsetof(hkl_t0, m_data) == 16 ? 1 : -1];
typedef char hkl_off0_m_numThreads[offsetof(hkl_t0, m_numThreads) == 32 ? 1 : -1];
typedef char hkl_off0_m_numSpus[offsetof(hkl_t0, m_numSpus) == 36 ? 1 : -1];
typedef char hkl_off0_m_nodeIdForFrameOverview[offsetof(hkl_t0, m_nodeIdForFrameOverview) == 40 ? 1 : -1];
typedef hkMonitorStreamFrameInfo hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 40 ? 1 : -1];
typedef char hkl_off1_m_heading[offsetof(hkl_t1, m_heading) == 0 ? 1 : -1];
typedef char hkl_off1_m_indexOfTimer0[offsetof(hkl_t1, m_indexOfTimer0) == 8 ? 1 : -1];
typedef char hkl_off1_m_indexOfTimer1[offsetof(hkl_t1, m_indexOfTimer1) == 12 ? 1 : -1];
typedef char hkl_off1_m_absoluteTimeCounter[offsetof(hkl_t1, m_absoluteTimeCounter) == 16 ? 1 : -1];
typedef char hkl_off1_m_timerFactor0[offsetof(hkl_t1, m_timerFactor0) == 20 ? 1 : -1];
typedef char hkl_off1_m_timerFactor1[offsetof(hkl_t1, m_timerFactor1) == 24 ? 1 : -1];
typedef char hkl_off1_m_threadId[offsetof(hkl_t1, m_threadId) == 28 ? 1 : -1];
typedef char hkl_off1_m_frameStreamStart[offsetof(hkl_t1, m_frameStreamStart) == 32 ? 1 : -1];
typedef char hkl_off1_m_frameStreamEnd[offsetof(hkl_t1, m_frameStreamEnd) == 36 ? 1 : -1];
typedef hkMonitorStreamAnalyzer::Node hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 152 ? 1 : -1];
typedef char hkl_off2_m_value[offsetof(hkl_t2, m_value) == 0 ? 1 : -1];
typedef char hkl_off2_m_count[offsetof(hkl_t2, m_count) == 48 ? 1 : -1];
typedef char hkl_off2_m_children[offsetof(hkl_t2, m_children) == 96 ? 1 : -1];
typedef char hkl_off2_m_absoluteStartTime[offsetof(hkl_t2, m_absoluteStartTime) == 112 ? 1 : -1];
typedef char hkl_off2_m_parent[offsetof(hkl_t2, m_parent) == 120 ? 1 : -1];
typedef char hkl_off2_m_name[offsetof(hkl_t2, m_name) == 128 ? 1 : -1];
typedef char hkl_off2_m_userFlags[offsetof(hkl_t2, m_userFlags) == 136 ? 1 : -1];
typedef char hkl_off2_m_totalCallCountForChildren[offsetof(hkl_t2, m_totalCallCountForChildren) == 140 ? 1 : -1];
typedef char hkl_off2_m_type[offsetof(hkl_t2, m_type) == 144 ? 1 : -1];
typedef char hkl_off2_m_flags[offsetof(hkl_t2, m_flags) == 146 ? 1 : -1];
typedef hkMonitorStreamAnalyzer::CursorKeys hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 4 ? 1 : -1];
typedef char hkl_off3_m_upPressed[offsetof(hkl_t3, m_upPressed) == 0 ? 1 : -1];
typedef char hkl_off3_m_downPressed[offsetof(hkl_t3, m_downPressed) == 1 ? 1 : -1];
typedef char hkl_off3_m_leftPressed[offsetof(hkl_t3, m_leftPressed) == 2 ? 1 : -1];
typedef char hkl_off3_m_rightPressed[offsetof(hkl_t3, m_rightPressed) == 3 ? 1 : -1];

// src: PDB 0x141aa05b0 hkMonitorStreamAnalyzer::navigateMonitors (hkMonitorStreamAnalyzer.cpp line map); declared in 2014 SDK hkMonitorStreamAnalyzer.h (navigateMonitors, CursorKeys)
hkMonitorStreamAnalyzer::Node* hkMonitorStreamAnalyzer_navigateMonitors(const hkMonitorStreamAnalyzer::CursorKeys& keys, hkMonitorStreamAnalyzer::Node* activeNodeIn)
{
    hkMonitorStreamAnalyzer::Node* activeNode = activeNodeIn;

    if (activeNode == 0)
    {
        return 0;
    }

    if (keys.m_upPressed)
    {
        hkMonitorStreamAnalyzer::Node* f = activeNode->m_parent->m_children[0];
        if (f != activeNode)
        {
            for (int i = 0; i < activeNode->m_parent->m_children.getSize(); ++i)
            {
                if (activeNode->m_parent->m_children[i] == activeNode)
                {
                    f = activeNode->m_parent->m_children[i - 1];
                    break;
                }
            }
            while (true)
            {
                if ((f->m_children.getSize() > 0) && f->m_userFlags & 1)
                {
                    f = f->m_children[f->m_children.getSize() - 1];
                    continue;
                }
                break;
            }
            activeNode = f;
        }
        else
        {
            if (activeNode->m_parent->m_parent)
            {
                activeNode = activeNode->m_parent;
            }
        }
    }

    if (keys.m_downPressed)
    {
        hkMonitorStreamAnalyzer::Node* f = activeNode;
        if ((f->m_children.getSize() > 0) && f->m_userFlags & 1)
        {
            activeNode = f->m_children[0];
        }
        else
        {
            bool foundChild = false;
            while (!foundChild)
            {
                for (int i = 0; i < f->m_parent->m_children.getSize(); ++i)
                {
                    if ((f->m_parent->m_children[i] == f) && i < (f->m_parent->m_children.getSize() - 1))
                    {
                        activeNode = f->m_parent->m_children[i + 1];
                        foundChild = true;
                        break;
                    }
                }
                if (!foundChild && f->m_parent->m_parent)
                {
                    f = f->m_parent;
                    continue;
                }
                break;
            }
        }
    }

    if (keys.m_leftPressed)
    {
        if (activeNode->m_userFlags & 1)
        {
            activeNode->m_userFlags &= ~1;
        }
        else
        {
            if (activeNode->m_parent->m_parent)
            {
                activeNode = activeNode->m_parent;
                activeNode->m_userFlags &= ~1;
            }
        }
    }

    if (keys.m_rightPressed)
    {
        if (0 == (activeNode->m_userFlags & 1))
        {
            activeNode->m_userFlags |= 1;
        }
        {
            activeNode->m_userFlags |= 1;
        }
    }

    return activeNode;
}
}   // namespace ns_hkMonitorStreamAnalyzer_navigateMonitors
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aa09f0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:485
namespace ns_hkMonitorStreamAnalyzer_Node_setTimers_TimerCommand {
struct hkMonitorStreamFrameInfo {
    enum AbsoluteTimeCounter { ABSOLUTE_TIME_TIMER_0 = 0, ABSOLUTE_TIME_TIMER_1 = 1, ABSOLUTE_TIME_NOT_TIMED = 0xffffffff };
    hkStringPtr m_heading;            // 00
    int m_indexOfTimer0;              // 08
    int m_indexOfTimer1;              // 0c
    unsigned m_absoluteTimeCounter;   // 10
    float m_timerFactor0;             // 14
    float m_timerFactor1;             // 18
};
class hkMonitorStreamAnalyzer {
public:
    struct Node {
        enum { NUM_VALUES = 12 };
        void setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::TimerCommand& start, const hkMonitorStream::TimerCommand& end);
        float m_value[NUM_VALUES];     // 00
        int m_count[NUM_VALUES];       // 30
        uint64_t m_unk60, m_unk68;
        double m_absoluteStartTime;    // 70
    };
};

// src: PC_PDB_2019 0x141aa09f0
void hkMonitorStreamAnalyzer::Node::setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::TimerCommand& start, const hkMonitorStream::TimerCommand& end) {
    int index0 = frameInfo.m_indexOfTimer0;
    if (index0 >= 0 && index0 < NUM_VALUES) {
        unsigned ticks = end.m_time0 - start.m_time0;
        m_value[index0] += float(ticks) * frameInfo.m_timerFactor0;
        m_count[index0]++;
    }
    int index1 = frameInfo.m_indexOfTimer1;
    if (index1 >= 0 && index1 < NUM_VALUES) {
        unsigned ticks = end.m_time1 - start.m_time1;
        m_value[index1] += float(ticks) * frameInfo.m_timerFactor1;
        m_count[index1]++;
    }
    if (frameInfo.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0)
        m_absoluteStartTime = frameInfo.m_timerFactor0 * double(start.m_time0);
    else if (frameInfo.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_1)
        m_absoluteStartTime = frameInfo.m_timerFactor1 * double(start.m_time1);
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_setTimers_TimerCommand

// @f4 0x141aa0aa0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:518
namespace ns_hkMonitorStreamAnalyzer_Node_setTimers_MultiTimerCommand {
typedef uint32_t hkUint32;
typedef uint16_t hkUint16;






struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};

    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    hkEnum<AbsoluteTimeCounter, hkUint32> m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

namespace hkMonitorStream
{
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    struct MultiTimerCommand
    {
        TimerCommand m_timerCommand;
        hkUint32 m_callCount;
    };
}

class hkMonitorStreamAnalyzer
{
public:
    enum { NUM_VALUES = 12 };

    struct Node
    {
        enum NodeType {};
        enum NodeFlags {};

        void setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::MultiTimerCommand& multiTimer);

        float m_value[NUM_VALUES];
        hkUint32 m_count[NUM_VALUES];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

// Adds the command's two timer readings (scaled to the frame's units) and its call count to this node's slots.
// src: PC_PDB_2019 0x141aa0aa0
void hkMonitorStreamAnalyzer::Node::setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::MultiTimerCommand& multiTimer)
{
    const int id0 = frameInfo.m_indexOfTimer0;
    if (id0 >= 0 && id0 < NUM_VALUES)
    {
        m_value[id0] += float(multiTimer.m_timerCommand.m_time0) * frameInfo.m_timerFactor0;
        m_count[id0] += multiTimer.m_callCount;
    }
    const int id1 = frameInfo.m_indexOfTimer1;
    if (id1 >= 0 && id1 < NUM_VALUES)
    {
        m_value[id1] += float(multiTimer.m_timerCommand.m_time1) * frameInfo.m_timerFactor1;
        m_count[id1] += multiTimer.m_callCount;
    }
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_setTimers_MultiTimerCommand

// @f4 0x141aa0d40  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:754
namespace ns_hkMonitorStreamAnalyzer_findMaxTimerNameIndent {
namespace hkString
{
	// src: PC_PDB_2019 0x1416549e0
	int strLen(const char* str);
}


class hkMonitorStreamAnalyzer
{
public:
	struct Node
	{
		uint64_t unk00;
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
		hkArray<Node*> children; // 60
		uint64_t unk70;
		uint64_t unk78;
		const char* name;      // 80
		uint32_t userFlags;    // 88
	};

	static int findMaxTimerNameIndent(Node* node, int recursionDepth, int spacing, bool displayPartialTree);
};

// src: PC_PDB_2019 0x141aa0d40
int hkMonitorStreamAnalyzer::findMaxTimerNameIndent(Node* node, int recursionDepth, int spacing, bool displayPartialTree)
{
	int ret = hkString::strLen(node->name) + recursionDepth * spacing + 8;
	if (!displayPartialTree || (node->userFlags & 1))
	{
		for (int i = 0; i < node->children.getSize(); i++)
		{
			int indent = findMaxTimerNameIndent(node->children[i], recursionDepth + 1, spacing, displayPartialTree);
			if (indent > ret)
			{
				ret = indent;
			}
		}
	}
	return ret;
}
}   // namespace ns_hkMonitorStreamAnalyzer_findMaxTimerNameIndent

// @f4 0x141aa0df0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1170
namespace ns_hkMonitorStreamAnalyzer_traverseCompleteTreeToFindTotalCallCounts {
typedef uint32_t hkUint32;
typedef uint16_t hkUint16;






struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};

    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    hkEnum<AbsoluteTimeCounter, hkUint32> m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

namespace hkMonitorStream
{
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    struct MultiTimerCommand
    {
        TimerCommand m_timerCommand;
        hkUint32 m_callCount;
    };
}

class hkMonitorStreamAnalyzer
{
public:
    enum { NUM_VALUES = 12 };

    struct Node;
    static void traverseCompleteTreeToFindTotalCallCounts(Node* node, hkUint32 numFields);

    struct Node
    {
        enum NodeType {};
        enum NodeFlags {};


        float m_value[NUM_VALUES];
        hkUint32 m_count[NUM_VALUES];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

// Sums the call counts of the leaves below each node into m_totalCallCountForChildren.
// src: PC_PDB_2019 0x141aa0df0
void hkMonitorStreamAnalyzer::traverseCompleteTreeToFindTotalCallCounts(Node* node, hkUint32 numFields)
{
    node->m_totalCallCountForChildren = 0;
    if (node->m_children.getSize() == 0)
    {
        for (hkUint32 i = 0; i < numFields; i++)
            node->m_totalCallCountForChildren += node->m_count[i];
    }
    else
    {
        for (int i = 0; i < node->m_children.getSize(); i++)
        {
            traverseCompleteTreeToFindTotalCallCounts(node->m_children[i], numFields);
            node->m_totalCallCountForChildren += node->m_children[i]->m_totalCallCountForChildren;
        }
    }
}
}   // namespace ns_hkMonitorStreamAnalyzer_traverseCompleteTreeToFindTotalCallCounts

// @f4 0x141aa1ca0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:347
namespace ns_hkMonitorStreamAnalyzer_extractStringMap {
// Havok 2014.1 hkMonitorStream.h
class hkMonitorStream
{
	public:
		typedef hkUint32 TimerValue;

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;
		};

		struct TimerBeginListCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_nameOfFirstSplit;
		};

		struct TimerBeginObjectNameCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_objectName;
		};

		struct MemoryCommand : public hkMonitorStream::Command
		{
			void* m_ptr;
			int m_sizeAndFlags;
		};
};

// Havok 2014.1 hkMonitorStreamAnalyzer.h
class hkMonitorStreamAnalyzer
{
	public:
		static void __cdecl extractStringMap( const char* frameStart, const char* frameEnd, hkPointerMap<const void*, const char*>& map );
};

// src: PC_PDB_2019 0x141aa1ca0
void hkMonitorStreamAnalyzer::extractStringMap( const char* frameStart, const char* frameEnd, hkPointerMap<const void*, const char*>& map )
{
	const char* current = frameStart;
	while ( current < frameEnd )
	{
		const hkMonitorStream::Command* command = reinterpret_cast<const hkMonitorStream::Command*>( current );
		if ( hkUlong( command->m_commandAndMonitor ) <= 0xff )
		{
			current += sizeof(hkUint32);
			continue;
		}

		map.insert( command->m_commandAndMonitor, command->m_commandAndMonitor );

		switch ( command->m_commandAndMonitor[0] )
		{
			case 'T':
			case 'E':
			case 'S':
			case 'M':
			case 'R':
			case 'l':
			{
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'L':
			case 'O':
			{
				const hkMonitorStream::TimerBeginListCommand* com = reinterpret_cast<const hkMonitorStream::TimerBeginListCommand*>( current );
				map.insert( com->m_nameOfFirstSplit, com->m_nameOfFirstSplit );
				current += sizeof(hkMonitorStream::TimerBeginListCommand);
				break;
			}
			case 'W':
			{
				current += sizeof(hkMonitorStream::MemoryCommand);
				break;
			}
			case 'N':
			case 'P':
			case 'p':
			case 'Y':
			{
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			default:
			{
				return;
			}
		}
	}
}
}   // namespace ns_hkMonitorStreamAnalyzer_extractStringMap

// @f4 0x141aa1db0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:195
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("_byteSwapTimerValue")
namespace ns_hkMonitorStreamAnalyzer_applyStringMap {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkMonitorStreamAnalyzer::applyStringMap (0x141aa1db0, 844 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?applyStringMap@hkMonitorStreamAnalyzer@@SAXPEBD0AEBV?$hkPointerMap@PEBXPEBDUhkContainerHeapAllocator@@@@VhkBool@@@Z
// signature:  public: static void __cdecl hkMonitorStreamAnalyzer::applyStringMap(char const *,char const *,class hkPointerMap<void const *,char const *,struct hkContainerHeapAllocator> const &,class hkBool)
// params:     char const * frameStart, char const * frameEnd, hkPointerMap<void const *,char const *,hkContainerHeapAllocator> const & map, hkBool endianSwap
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1416dc8b0 hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::get
// callee:     0x1416dc990 hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::getWithDefault
//   note:     hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::get is a member of the shared hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >: public: struct hkResult __cdecl hkMapBase<unsigned __int64,unsigned __int64,struct hkMapOperations<unsigned __int64> >::get(unsigned __int64,unsigned __int64 *)const
//   note:     hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::getWithDefault is a member of the shared hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >: public: unsigned __int64 __cdecl hkMapBase<unsigned __int64,unsigned __int64,struct hkMapOperations<unsigned __int64> >::getWithDefault(unsigned __int64,unsigned __int64)const
// lines:      53 statement groups from the dev PDB line table (1.10.155 rva 0x1aa1da0, relocations only)
//   +0x00..+0x00 hkmonitorstreamanalyzer.cpp:195  0 ins
//   +0x00..+0x08 hkmonitorstreamanalyzer.cpp:208  2 ins
//   +0x09..+0x24 hkmonitorstreamanalyzer.cpp:195  10 ins
//   +0x25..+0x36 hkmonitorstreamanalyzer.cpp:208  3 ins
//   +0x37..+0x45 hkmonitorstreamanalyzer.cpp:213  4 ins
//   +0x46..+0x49 hkmonitorstreamanalyzer.cpp:216  1 ins
//   +0x4a..+0x4e hkmonitorstreamanalyzer.cpp:217  1 ins
//   +0x4f..+0x6b hkmonitorstreamanalyzer.cpp:223  11 ins
//   +0x6c..+0x75 hkmonitorstreamanalyzer.cpp:224  3 ins
//   +0x76..+0x77 hkmonitorstreamanalyzer.cpp:226  1 ins
//   +0x78..+0x7b hkmonitorstreamanalyzer.cpp:227  1 ins
//   +0x7c..+0x80 hkmonitorstreamanalyzer.cpp:228  1 ins
//   +0x81..+0xa3 hkmonitorstreamanalyzer.cpp:233  9 ins  calls ?get@?$hkMapBase@_K_KU?$hkMapOperations@_K@@@@QEBA?AUhkResul
//   +0xa4..+0xca hkmonitorstreamanalyzer.cpp:240  8 ins
//   +0xcb..+0xcd hkmonitorstreamanalyzer.cpp:248  1 ins
//   +0xce..+0xd1 hkmonitorstreamanalyzer.cpp:249  1 ins
//   +0xd2..+0xdb hkmonitorstreamanalyzer.cpp:250  2 ins
//   +0xdc..+0xff hkmonitorstreamanalyzer.cpp:252  13 ins
//   +0x100..+0x123 hkmonitorstreamanalyzer.cpp:254  13 ins
//   +0x124..+0x128 hkmonitorstreamanalyzer.cpp:257  1 ins
//   +0x129..+0x12b hkmonitorstreamanalyzer.cpp:262  1 ins
//   +0x12c..+0x139 hkmonitorstreamanalyzer.cpp:265  3 ins
//   +0x13a..+0x13d hkmonitorstreamanalyzer.cpp:263  1 ins
//   +0x13e..+0x142 hkmonitorstreamanalyzer.cpp:265  1 ins  calls ?getWithDefault@?$hkMapBase@_K_KU?$hkMapOperations@_K@@@@QEB
//   +0x143..+0x146 hkmonitorstreamanalyzer.cpp:267  1 ins
//   +0x147..+0x14a hkmonitorstreamanalyzer.cpp:265  1 ins
//   +0x14b..+0x150 hkmonitorstreamanalyzer.cpp:267  1 ins
//   +0x151..+0x174 hkmonitorstreamanalyzer.cpp:269  13 ins
//   +0x175..+0x198 hkmonitorstreamanalyzer.cpp:271  13 ins
//   +0x199..+0x19d hkmonitorstreamanalyzer.cpp:274  1 ins
//   +0x19e..+0x1a0 hkmonitorstreamanalyzer.cpp:279  1 ins
//   +0x1a1..+0x1af hkmonitorstreamanalyzer.cpp:282  4 ins
//   +0x1b0..+0x1b3 hkmonitorstreamanalyzer.cpp:280  1 ins
//   +0x1b4..+0x1c5 hkmonitorstreamanalyzer.cpp:282  5 ins  calls ?get@?$hkMapBase@_K_KU?$hkMapOperations@_K@@@@QEBA?AUhkResul
//   +0x1c6..+0x1cf hkmonitorstreamanalyzer.cpp:285  2 ins
//   +0x1d0..+0x1f3 hkmonitorstreamanalyzer.cpp:287  13 ins
//   +0x1f4..+0x217 hkmonitorstreamanalyzer.cpp:289  13 ins
//   +0x218..+0x21c hkmonitorstreamanalyzer.cpp:292  1 ins
//   +0x21d..+0x21f hkmonitorstreamanalyzer.cpp:297  1 ins
//   +0x220..+0x223 hkmonitorstreamanalyzer.cpp:298  1 ins
//   +0x224..+0x22d hkmonitorstreamanalyzer.cpp:299  2 ins
//   +0x22e..+0x251 hkmonitorstreamanalyzer.cpp:301  13 ins
//   +0x252..+0x275 hkmonitorstreamanalyzer.cpp:303  13 ins
//   +0x276..+0x299 hkmonitorstreamanalyzer.cpp:305  13 ins
//   +0x29a..+0x29b hkmonitorstreamanalyzer.cpp:308  1 ins
//   +0x29c..+0x29e hkmonitorstreamanalyzer.cpp:313  1 ins
//   +0x29f..+0x2a2 hkmonitorstreamanalyzer.cpp:314  1 ins
//   +0x2a3..+0x2a8 hkmonitorstreamanalyzer.cpp:315  2 ins
//   +0x2a9..+0x2da hkmonitorstreamanalyzer.cpp:317  15 ins
//   +0x2db..+0x2dc hkmonitorstreamanalyzer.cpp:319  1 ins
//   +0x2dd..+0x2e0 hkmonitorstreamanalyzer.cpp:334  1 ins
//   +0x2e1..+0x2f6 hkmonitorstreamanalyzer.cpp:208  4 ins
//   +0x2f7..+0x34b hkmonitorstreamanalyzer.cpp:342  9 ins
//   statement order: 195 208 195 208 213 216 217 223 224 226 227 228 233 240 248 249 250 252 254 257 262 265 263 265 267 265 267 269 271 274 279 282 280 282 285 287 289 292 297 298 299 301 303 305 308 313 314 315 317 319 334 208 342
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkMonitorStreamAnalyzer.obj  (module hkMonitorStreamAnalyzer.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Base/hkBase.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175
// types:      2 defined here, 0 forward-declared, 1 enums
// enums:      hkMonitorStreamFrameInfo::AbsoluteTimeCounter (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkMonitorStreamFrameInfo;
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:55  (size 0x28)
struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};   // enumerators are not in the PDB facts
    hkStringPtr m_heading;   // 0x0
    int m_indexOfTimer0;   // 0x8
    int m_indexOfTimer1;   // 0xc
    hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter,unsigned int> m_absoluteTimeCounter;   // 0x10
    float m_timerFactor0;   // 0x14
    float m_timerFactor1;   // 0x18
    int m_threadId;   // 0x1c
    int m_frameStreamStart;   // 0x20
    int m_frameStreamEnd;   // 0x24
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkMonitorStreamAnalyzer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 48 ? 1 : -1];
typedef char hkl_off0_m_frameInfos[offsetof(hkl_t0, m_frameInfos) == 0 ? 1 : -1];
typedef char hkl_off0_m_data[offsetof(hkl_t0, m_data) == 16 ? 1 : -1];
typedef char hkl_off0_m_numThreads[offsetof(hkl_t0, m_numThreads) == 32 ? 1 : -1];
typedef char hkl_off0_m_numSpus[offsetof(hkl_t0, m_numSpus) == 36 ? 1 : -1];
typedef char hkl_off0_m_nodeIdForFrameOverview[offsetof(hkl_t0, m_nodeIdForFrameOverview) == 40 ? 1 : -1];
typedef hkMonitorStreamFrameInfo hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 40 ? 1 : -1];
typedef char hkl_off1_m_heading[offsetof(hkl_t1, m_heading) == 0 ? 1 : -1];
typedef char hkl_off1_m_indexOfTimer0[offsetof(hkl_t1, m_indexOfTimer0) == 8 ? 1 : -1];
typedef char hkl_off1_m_indexOfTimer1[offsetof(hkl_t1, m_indexOfTimer1) == 12 ? 1 : -1];
typedef char hkl_off1_m_absoluteTimeCounter[offsetof(hkl_t1, m_absoluteTimeCounter) == 16 ? 1 : -1];
typedef char hkl_off1_m_timerFactor0[offsetof(hkl_t1, m_timerFactor0) == 20 ? 1 : -1];
typedef char hkl_off1_m_timerFactor1[offsetof(hkl_t1, m_timerFactor1) == 24 ? 1 : -1];
typedef char hkl_off1_m_threadId[offsetof(hkl_t1, m_threadId) == 28 ? 1 : -1];
typedef char hkl_off1_m_frameStreamStart[offsetof(hkl_t1, m_frameStreamStart) == 32 ? 1 : -1];
typedef char hkl_off1_m_frameStreamEnd[offsetof(hkl_t1, m_frameStreamEnd) == 36 ? 1 : -1];

// src: Havok 2014 SDK Common/Base/Monitor/hkMonitorStream.h:147-218 (MultiTimerCommand 194-207; command chars hkMonitorStream.inl:128-146) (Command structs, 32-bit TimerValue; allocator macros omitted)
struct hkMonitorStream
{
    typedef hkUint32 TimerValue;
    struct Command
    {
        const char* m_commandAndMonitor;
    };
    struct AddValueCommand : public hkMonitorStream::Command
    {
        float m_value;
    };
    struct TimerCommand : public hkMonitorStream::Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
    };
    struct MultiTimerCommand
    {
        hkMonitorStream::TimerCommand m_timerCommand;
        hkUint32 m_callCount;
    };
    struct TimerBeginListCommand : public hkMonitorStream::TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };
    struct TimerBeginObjectNameCommand : public hkMonitorStream::TimerCommand
    {
        const char* m_objectName;
    };
};

union b4Uint32
{
    hkUint8 b[4];
    hkUint32 d;
};

union b4Float
{
    hkUint8 b[4];
    hkReal d;
};

inline void _byteSwapUint32(hkUint32& v)
{
    union b4Uint32 dataIn, dataOut;
    dataIn.d = v;
    dataOut.b[0] = dataIn.b[3];
    dataOut.b[1] = dataIn.b[2];
    dataOut.b[2] = dataIn.b[1];
    dataOut.b[3] = dataIn.b[0];
    v = dataOut.d;
}

inline void _byteSwapFloat(float& v)
{
    union b4Float dataIn, dataOut;
    dataIn.d = v;
    dataOut.b[0] = dataIn.b[3];
    dataOut.b[1] = dataIn.b[2];
    dataOut.b[2] = dataIn.b[1];
    dataOut.b[3] = dataIn.b[0];
    v = float(dataOut.d);
}

#define _byteSwapTimerValue _byteSwapUint32

// src: PDB 0x141aa1db0 hkMonitorStreamAnalyzer::applyStringMap; 2014 SDK hkMonitorStreamAnalyzer.h applyStringMap declaration (hkMonitorStreamStringMap section)
void hkMonitorStreamAnalyzer_applyStringMap(const char* frameStart, const char* frameEnd, const hkPointerMap<const void*, const char*>& map, hkBool endianSwap)
{
    char* current = const_cast<char*>(frameStart);
    char* end = const_cast<char*>(frameEnd);
    while (current < end)
    {
        hkMonitorStream::Command* command = reinterpret_cast<hkMonitorStream::Command*>(current);

        if (!endianSwap && (hkUlong(command->m_commandAndMonitor) <= 255))
        {
            int* elfId = (int*)command;
            current = (char*)(elfId + 1);
            continue;
        }
        else if (endianSwap)
        {
            int* elfId = (int*)command;
            hkUint32 elfIdVal = (hkUint32)*elfId;
            _byteSwapUint32(elfIdVal);
            if (elfIdVal <= 255)
            {
                *elfId = (int)elfIdVal;
                current = (char*)(elfId + 1);
                continue;
            }
        }

        hkResult res = map.get(command->m_commandAndMonitor, &command->m_commandAndMonitor);
        if (res == HK_FAILURE)
        {
            return;
        }

        switch (command->m_commandAndMonitor[0])
        {
        case 'T':
        case 'E':
        case 'S':
        case 'l':
        case 'R':
            {
                hkMonitorStream::TimerCommand* timerCommand = reinterpret_cast<hkMonitorStream::TimerCommand*>(current);
                current = (char*)(timerCommand + 1);
                if (endianSwap)
                {
                    _byteSwapTimerValue(timerCommand->m_time0);
                    _byteSwapTimerValue(timerCommand->m_time1);
                }
                break;
            }

        case 'O':
            {
                hkMonitorStream::TimerBeginObjectNameCommand* com = reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand*>(current);
                current = (char*)(com + 1);

                com->m_objectName = map.getWithDefault(com->m_objectName, "Unknown object name");

                if (endianSwap)
                {
                    _byteSwapTimerValue(com->m_time0);
                    _byteSwapTimerValue(com->m_time1);
                }
                break;
            }

        case 'L':
            {
                hkMonitorStream::TimerBeginListCommand* timerCommand = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(current);
                current = (char*)(timerCommand + 1);

                map.get(timerCommand->m_nameOfFirstSplit, &timerCommand->m_nameOfFirstSplit);

                if (endianSwap)
                {
                    _byteSwapTimerValue(timerCommand->m_time0);
                    _byteSwapTimerValue(timerCommand->m_time1);
                }
                break;
            }

        case 'W':
            {
                hkMonitorStream::MultiTimerCommand* multiTimerCommand = reinterpret_cast<hkMonitorStream::MultiTimerCommand*>(current);
                current = (char*)(multiTimerCommand + 1);
                if (endianSwap)
                {
                    _byteSwapUint32(multiTimerCommand->m_callCount);
                    _byteSwapTimerValue(multiTimerCommand->m_timerCommand.m_time0);
                    _byteSwapTimerValue(multiTimerCommand->m_timerCommand.m_time1);
                }
                break;
            }

        case 'M':
            {
                hkMonitorStream::AddValueCommand* serializedCommand = reinterpret_cast<hkMonitorStream::AddValueCommand*>(current);
                current = (char*)(serializedCommand + 1);
                if (endianSwap)
                {
                    _byteSwapFloat(serializedCommand->m_value);
                }
                break;
            }
        case 'P':
        case 'p':
            {
                hkMonitorStream::Command* serializedCommand = reinterpret_cast<hkMonitorStream::Command*>(current);
                current = (char*)(serializedCommand + 1);
                break;
            }

        case 'Y':
        case 'F':
        case 'N':
            {
                hkMonitorStream::Command* com = reinterpret_cast<hkMonitorStream::Command*>(current);
                current = (char*)(com + 1);
                break;
            }

        default:
            return;
        }
    }
}

}   // namespace ns_hkMonitorStreamAnalyzer_applyStringMap
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("_byteSwapTimerValue")

// @f4 0x141aa2600  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:3013
namespace ns_hkMonitorStreamAnalyzer_writeStatisticsDetailsToTga {
// Source: disassembly of 0x141aa2600 and 0x141aa2110 + Havok 2014.1 SDK header hkMonitorStreamAnalyzer.h (class layouts)
// and hkPlanarPrelude.h (hkArray, hkPointerMap, hkAllocate, hkMemoryRouter).

struct hkMonitorStreamFrameInfo;
struct hkMonitorStreamColorTable;

// hkString::memSet (hkString.h); the shared map has no name for its address.
void hkString_memSet(void* dst, const int c, int nBytes);

// File-local helper of the analyzer's object file: writes the picture as an uncompressed 32-bit TGA.
bool saveToTGA(int* textureData, hkOstream& s, int width, int height);

// Havok 2014.1 hkMonitorStreamAnalyzer.h
class hkMonitorStreamAnalyzer
{
	public:
		struct ThreadDrawInput
		{
			hkInt32 m_frameStart;
			hkInt32 m_numFrames;
			hkInt32 m_heightPerThread;
			hkInt32 m_gapBetweenThreads;
			hkInt32 m_gapBetweenFrames;
			hkInt32 m_outputPixelWidth;
			hkReal m_limitFrameTime;
			hkReal m_limitStartTime;
			hkBool m_warnAboutMissingTimers;
			struct hkMonitorStreamColorTable* m_colorTable;
		};

		// HK_MAX_NUM_THREADS in this build: m_children sits at +0x60 in the disassembly.
		enum { NUM_VALUES = 12 };

		struct Node
		{
			hkReal						m_value[NUM_VALUES];
			hkUint32					m_count[NUM_VALUES];
			hkArray<struct Node*>		m_children;
		};

		struct SampleInfo
		{
			hkReal m_maxSampleTime;
		};

		static void __cdecl getTimerLimits( const hkArrayBase<Node*>& nodeList, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, hkReal& maxFrameTime, hkArray<hkReal>& startTimes);
		static void __cdecl writeStatisticsDetailsToTexture( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, int*& textureData, int& height, SampleInfo* sampleInfo = 0 );
		static void __cdecl writeStatisticsDetailsToTga( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, hkOstream& outStream, SampleInfo* sampleInfo = 0 );
};

// File-local helpers of the analyzer's object file; the shared map has no names for them.
// Draws the frame number at the left edge of a frame row.
extern "C" void drawNumber(int frameIndex, int y, int pixelWidth, int* pixels);  // src: reasoned (signature from the call site)
// Draws one thread's timers for one frame.  // src: reasoned (signature from the call site; map key/value types not known)
extern "C" void drawStatistics(const hkMonitorStreamFrameInfo* frameInfo, int frameIndex, const hkArray<hkMonitorStreamAnalyzer::Node*>& frames,
	int* pixels, int heightPerThread, hkMonitorStreamColorTable* colorTable, int pixelWidth, int drawWidth,
	hkReal maxFrameTime, hkReal startTime, hkPointerMap<const char*, int>& unknownTimers);

// Builds the timer picture: one row per thread per frame, a frame number column when there is more than one
// frame, red millisecond lines and green 60 Hz lines.
// @f4-second-body 0x141aa2110
void __cdecl hkMonitorStreamAnalyzer::writeStatisticsDetailsToTexture( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, int*& textureData, int& height, SampleInfo* sampleInfo )
{
	const int numThreads = nodes.getSize();
	if ( numThreads < 1 )
	{
		return;
	}

	hkArray<hkReal> startTimes;
	// Q14: the limit is read in its own scope and copied out; this gives the game's stack slots and keeps the copy in a register.
	hkReal frameTime;
	{
		hkReal maxFrameTime = -1.0f;
		getTimerLimits( nodes, input, frameInfos, maxFrameTime, startTimes );
		frameTime = maxFrameTime;
	}

	int numFrames = input.m_numFrames;
	if ( numFrames > frameInfos[0].getSize() - input.m_frameStart )
	{
		numFrames = frameInfos[0].getSize() - input.m_frameStart;
	}
	const int endFrame = input.m_frameStart + numFrames;
	const int threadHeight = input.m_heightPerThread + input.m_gapBetweenThreads;
	const int totalHeight = ( threadHeight * numThreads + input.m_gapBetweenFrames ) * numFrames;
	int y = totalHeight;
	const int labelWidth = ( numFrames > 1 ) ? 32 : 0;
	const int drawWidth = input.m_outputPixelWidth - labelWidth;

	const int numPixels = ( input.m_outputPixelWidth + 1 ) * totalHeight;
	textureData = hkAllocate<int>( numPixels, HK_MEMORY_CLASS_MONITOR );
	height = totalHeight;
	hkString_memSet( textureData, 0, numPixels * sizeof(int) );

	if ( sampleInfo )
	{
		sampleInfo->m_maxSampleTime = frameTime;
	}

	hkPointerMap<const char*, int> unknownTimers;

	for ( int f = input.m_frameStart; f < endFrame; f++ )
	{
		y -= input.m_gapBetweenFrames;
		if ( numFrames > 1 )
		{
			drawNumber( f, y, input.m_outputPixelWidth, textureData + ( y - threadHeight ) * input.m_outputPixelWidth );
		}

		for ( int t = 0; t < numThreads; t++ )
		{
			y -= threadHeight;
			int* pixels = textureData + ( input.m_outputPixelWidth * y + labelWidth );
			drawStatistics( frameInfos[t].begin(), f, nodes[t]->m_children, pixels, input.m_heightPerThread, input.m_colorTable,
				input.m_outputPixelWidth, drawWidth, frameTime, startTimes[f - input.m_frameStart], unknownTimers );
		}
	}

	const int startTimeMs = (int)input.m_limitStartTime;
	const hkReal invFrameTime = 1.0f / frameTime;
	const hkReal pixelsPerMs = hkReal( drawWidth * 1000 ) * invFrameTime;
	const int offset = (int)( hkReal( startTimeMs % 1000 ) * 0.001f * pixelsPerMs );

	if ( pixelsPerMs > 5.0f )
	{
		int ms = 0;
		for ( int x = labelWidth - offset; x < input.m_outputPixelWidth; x = (int)( ms * pixelsPerMs ) - offset + labelWidth )
		{
			if ( x >= 0 )
			{
				for ( int py = 0; py < totalHeight; py++ )
				{
					textureData[ py * input.m_outputPixelWidth + x ] = 0xff0000ff;
				}
			}
			ms++;
		}
	}

	const int pixelsPer60Hz = (int)( hkReal( drawWidth * 16666 ) * invFrameTime );
	if ( pixelsPer60Hz > 0 )
	{
		for ( int x = labelWidth - offset; x < input.m_outputPixelWidth; x += pixelsPer60Hz )
		{
			if ( x >= 0 )
			{
				for ( int py = 0; py < totalHeight; py++ )
				{
					textureData[ py * input.m_outputPixelWidth + x ] = 0xff00ff00;
					textureData[ py * input.m_outputPixelWidth + x + 1 ] = 0xff00ff00;
				}
			}
		}
	}

	if ( input.m_warnAboutMissingTimers )
	{
		for ( hkPointerMap<const char*, int>::Iterator it = unknownTimers.getIterator(); unknownTimers.isValid( it ); it = unknownTimers.getNext( it ) )
		{
		}
	}
}

// src: PC_PDB_2019 0x141aa2600
void __cdecl hkMonitorStreamAnalyzer::writeStatisticsDetailsToTga( const hkArrayBase<Node*>& nodeList, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, hkOstream& outStream, SampleInfo* sampleInfo )
{
	int* texture = 0;
	int height = 0;
	writeStatisticsDetailsToTexture( nodeList, input, frameInfos, texture, height, sampleInfo );
	if ( texture )
	{
		saveToTGA( texture, outStream, input.m_outputPixelWidth, height );
		hkMemoryRouter::easyFree( hkMemoryRouter::getInstance().heap(), texture );
	}
}
}   // namespace ns_hkMonitorStreamAnalyzer_writeStatisticsDetailsToTga

// @f4 0x141aa3660  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:570
namespace ns_findChildWithHint {
struct Node {
    uint8_t unk00[0x80];
    void* key;
};

struct Container {
    uint8_t unk00[0x60];
    Node** items;
    int32_t count;
};

int hkString_strCmp(void* key, void* context);

bool findChildWithHint(Container* mainNode, void* childName, int32_t* childId)
{
    int32_t start = *childId;
    if (mainNode->count > start)
    {
        if (hkString_strCmp(mainNode->items[start]->key, childName) == 0)
            return true;
    }

    int32_t i = 0;
    if (mainNode->count > 0)
    {
        do
        {
            if (hkString_strCmp(mainNode->items[i]->key, childName) == 0)
            {
                *childId = i;
                return true;
            }
            ++i;
        } while (i < mainNode->count);
    }
    return false;
}
}   // namespace ns_findChildWithHint

// @f4 0x141aa3720  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:588
namespace ns_reduceMainTree {
class reduceMainTree_Listener
{
public:
    void unknown000(uint32_t index, float value);
};

class reduceMainTree_Object
{
public:
    void reduceMainTree(int32_t index, float value);

    float values[12];
    uint32_t states[12];
    reduceMainTree_Listener** listeners;
    int32_t listenerCount;
};

void reduceMainTree_Object::reduceMainTree(int32_t destTimerId, float smoothingFactor)
{
    int64_t slot = destTimerId;
    int32_t pos = 0;
    float scaled = smoothingFactor;
    states[slot] = pos;
    scaled *= values[slot];
    values[slot] = scaled;
    for (; pos < listenerCount; ++pos)
        listeners[pos]->unknown000(destTimerId, smoothingFactor);
}
}   // namespace ns_reduceMainTree

// @f4 0x141aa3dd0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1786
namespace ns_hkFindChildByName {
// src: PC_PDB_2019 0x141aa3dd0
namespace hkString { int strCmp(const char* string1, const char* string2); }


class Node
{
public:
    char pad[0x60];
    Node** m_childrenData;  // +0x60 (hkArray<hkRefPtr<hkxNode> >)
    int m_childrenSize;        // +0x68
    int m_childrenCapacity;
    char pad70[0x10];
    const char* m_name;        // +0x80
};

Node* hkFindChildByName(Node* node, const char* childName, hkBool searchAnyChild)
{
    for (int i = 0; i < node->m_childrenSize; ++i)
    {
        Node* child = node->m_childrenData[i];
        if (hkString::strCmp(childName, child->m_name) == 0)
            return node->m_childrenData[i];
    }
    if (searchAnyChild && node->m_childrenSize > 0)
        return node->m_childrenData[0];
    return 0;
}
}   // namespace ns_hkFindChildByName

// @f4 0x141aa3e70  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1804
namespace ns_hkFindNextChildByName {
namespace hkString { int strCmp(const char*, const char*); }
struct Node { char objectState[0x80]; const char* name; };
struct ObjectCollection { char collectionState[0x60]; hkArray<Node*> objects; Node* hkFindNextChildByName(const char*, Node*) const; };
Node* ObjectCollection::hkFindNextChildByName(const char* childName, Node* oldChild) const {
    const int initialCount = objects.getSize();
    int index = 0;
    for (; index < initialCount; ++index) {
        if (objects[index] == oldChild) break;
    }
    for (++index; index < objects.getSize(); ++index) {
        if (hkString::strCmp(childName, objects[index]->name) == 0)
            return objects[index];
    }
    return 0;
}
}   // namespace ns_hkFindNextChildByName

// @f4 0x141aa4460  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1364
namespace ns_printSingleNodeValues {
// src: PC_PDB_2019 0x141aa4460
// Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp


namespace hkString {
int snprintf(char* buffer, int count, const char* fmt, ...);
}

struct Node {
    float m_samples[12];
    unsigned int m_counts[12];
    char m_reserved[0x20];
    const char* m_name;
};

extern "C" {
extern const char str_empty_67[];
extern const char str_s_i_4_1f[];
extern const char str_s_i[];
extern const char str_34s_s[];
extern const char str_12_3f[];
extern const char str_empty_12[];
}

void printSingleNodeValues(hkOstream* outstream, float maxMem, const Node* node)
{
    char buffer[248];
    unsigned int maxCount = 0;
    for (int k = 12; k != 0; --k) {
        unsigned int count = node->m_counts[12 - k];
        if (count != 0 && count > maxCount) {
            maxCount = count;
        }
    }

    if (maxMem > 0.0f) {
        hkString::snprintf(buffer, 200, str_s_i_4_1f, node->m_name, maxCount,
                           node->m_samples[1] * 100.0f / maxMem);
    } else {
        hkString::snprintf(buffer, 200, str_s_i, node->m_name, maxCount);
    }
    outstream->printf(str_34s_s, buffer, str_empty_67);

    for (int i = 0; i < 12; ++i) {
        if (node->m_counts[i] != 0) {
            outstream->printf(str_12_3f, node->m_samples[i]);
        }
    }
    outstream->printf(str_empty_12);
}
}   // namespace ns_printSingleNodeValues

// @f4 0x141aa4880  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2102
namespace ns_getNodeAtSample {
struct hkMonitorStreamAnalyzer
{
    struct Node
    {
        float m_value[12];                  // 0x00
        unsigned int m_count[12];           // 0x30
        char m_children[0x10];              // 0x60
        double m_absoluteStartTime;         // 0x70
    };
};

hkMonitorStreamAnalyzer::Node* findChildNode(hkMonitorStreamAnalyzer::Node* node, double sampleTime, int absoluteTimeIndex);

// src: PC_PDB_2019 0x141aa4880
hkMonitorStreamAnalyzer::Node* getNodeAtSample(hkMonitorStreamAnalyzer::Node* currentNode, hkMonitorStreamAnalyzer::Node* lastHit, double sampleTime, int absoluteTimeIndex)
{
    if (lastHit)
    {
        if ((double)lastHit->m_value[absoluteTimeIndex] + lastHit->m_absoluteStartTime >= sampleTime)
            currentNode = lastHit;
    }
    while (currentNode)
    {
        hkMonitorStreamAnalyzer::Node* child = findChildNode(currentNode, sampleTime, absoluteTimeIndex);
        if (!child)
            break;
        currentNode = child;
    }
    return currentNode;
}
}   // namespace ns_getNodeAtSample

// @f4 0x141aa4900  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2134
namespace ns_outputStatsForFrame {
struct Node;

struct NodeArray {
  Node** m_data;
  int m_size;
  int m_capacityAndFlags;

  int getSize() const { return m_size; }
  Node*& operator[](int i) { return m_data[i]; }
  Node*& back() { return m_data[m_size - 1]; }
  void pushBack(Node* node);
};

struct Node {
  float m_value[24];
  NodeArray m_children;
  double m_absoluteStartTime;
  uint8_t m_pad78[0x18];
  uint16_t m_type;
};

extern double real_3ff0000000000000;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(void*, void*, int);
extern Node* getNodeAtSample_hkMonitorStreamAnalyzer_Node(Node*, Node*, double, int);

inline void NodeArray::pushBack(Node* node) {
  if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
    hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(Node*));
  }
  m_data[m_size++] = node;
}

void outputStatsForFrame(Node* root, float frameStartTime, float timeInc, int maxFrames, NodeArray& timerNodesAtTicks, int absoluteTimeIndex) {
  Node* firstNode = root->m_children[0];
  int i = 0;
  while (firstNode && firstNode->m_type == 2) {
    i++;
    if (i >= root->m_children.getSize()) {
      firstNode = 0;
      break;
    }
    firstNode = root->m_children[i];
  }

  Node* lastNode = root->m_children.back();
  int j = root->m_children.getSize() - 1;
  while (lastNode && lastNode->m_type == 2) {
    j--;
    if (j < 0) {
      return;
    }
    lastNode = root->m_children[j];
  }

  if (!lastNode || !firstNode) {
    return;
  }

  double startTime = firstNode->m_absoluteStartTime - (double)frameStartTime;
  double currentTime = 0.0;
  while (maxFrames != 0 && currentTime < startTime) {
    currentTime += (double)timeInc;
    timerNodesAtTicks.pushBack(0);
    maxFrames--;
  }

  double endTime = ((double)lastNode->m_value[absoluteTimeIndex] + lastNode->m_absoluteStartTime) - (double)frameStartTime;
  root->m_absoluteStartTime = firstNode->m_absoluteStartTime;
  root->m_value[absoluteTimeIndex] = (float)(((double)frameStartTime + endTime - root->m_absoluteStartTime) + real_3ff0000000000000);

  Node* lastFound = 0;
  while (maxFrames != 0 && currentTime < endTime) {
    lastFound = getNodeAtSample_hkMonitorStreamAnalyzer_Node(root, lastFound, (double)frameStartTime + currentTime, absoluteTimeIndex);
    if (lastFound) {
      timerNodesAtTicks.pushBack(lastFound);
    }
    currentTime += (double)timeInc;
    maxFrames--;
  }
}
}   // namespace ns_outputStatsForFrame

// @f4 0x141aa4b30  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2360
namespace ns_saveToTGA {
extern "C" void hkString_memSet(void* buffer, uint32_t value, uint32_t size);
extern "C" void hkOstream_write(void* destination, void* source, uint32_t count);

bool saveToTGA(void* data, void* s, int width, int height)
{
    char tga[0x12];
    hkString_memSet(tga, 0, 0x12);
    tga[2] = 2;
    *(uint16_t*)(tga + 0xe) = (uint16_t)height;
    *(uint16_t*)(tga + 0xc) = (uint16_t)width;
    tga[0x10] = 0x20;
    hkOstream_write(s, tga, 0x12);
    uint32_t count = width * height;
    count <<= 2;
    hkOstream_write(s, data, count);
    return true;
}
}   // namespace ns_saveToTGA

// @f4 0x141aa4bc0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2504
struct Glyph { uint32_t rows[7]; };
extern const Glyph* numbers[];

void drawDigit(int glyphIndex, int height, int stride, uint32_t* pixels) {
    const Glyph* glyph = numbers[glyphIndex];
    for (int column = 0; column < 8; ++column) {
        for (int row = 0; row < 7; ++row) {
            if ((glyph->rows[6 - row] << (4 * column)) & 0xf0000000u)
                pixels[column + ptrdiff_t(row) * stride] = 0xff000000u;
        }
    }
}

// @f4 0x141aa4d60  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2535
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_getNodeSampledAtTick {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometryPredicates

// src: PC_PDB_2019 0x141aa4d60

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct Node
{
    char m_pad[0x68];
    int m_sampleCount;
};

struct hkMonitorStreamFrameInfo
{
    char m_pad[8];
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    int m_absoluteTimeCounter;
};

struct NodeArray
{
    Node** m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct PtrArray
{
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    PtrArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000u) {}

};

static void clearAndDeallocate(hkMemoryAllocator& alloc, PtrArray& arr)
{
    int cap = arr.m_capacityAndFlags;
    arr.m_size = 0;
    if (cap >= 0)
        alloc.bufFree(arr.m_data, (cap & 0x3fffffff) * 8);
}

extern "C" void outputStatsForFrame(Node* node, float absoluteFrameStartTimes, float ratio,
                              int count, void* outNodes, int mode);

void* getNodeSampledAtTick(hkMonitorStreamFrameInfo& info, int frameIndex, int tick,
                           NodeArray* nodes, int maxX, float frameTime,
                           float absoluteFrameStartTimes)
{
    PtrArray timerNodesAtTicks;
    float ratio = frameTime / (float)maxX;

    if (maxX > 0)
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &timerNodesAtTicks, maxX, 8);

    void* found = 0;
    if (nodes->m_data[frameIndex]->m_sampleCount > 0)
    {
        timerNodesAtTicks.m_size = 0;
        int mode = (info.m_absoluteTimeCounter == 0) ? info.m_indexOfTimer0 : info.m_indexOfTimer1;
        outputStatsForFrame(nodes->m_data[frameIndex], absoluteFrameStartTimes, ratio, maxX,
                      &timerNodesAtTicks, mode);
        if (tick < timerNodesAtTicks.m_size)
            found = timerNodesAtTicks.m_data[tick];
    }

    clearAndDeallocate(hkContainerHeapAllocator_s_alloc, timerNodesAtTicks);
    return found;
}
}   // namespace ns_getNodeSampledAtTick
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141aa5240  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2736
struct MonitorStreamNode {
    char pad00[0x60];
    void* rebaseTarget;
    char pad68[8];
    double time;
    char pad78[0x18];
    uint16_t kind;
};

struct MonitorStreamNodeList {
    MonitorStreamNode** nodes;
    int32_t count;
};

struct MonitorRebaseTarget {
    char pad00[0x60];
};

void rebase(MonitorRebaseTarget* obj, double hdt, double dt);

// src: PC_PDB_2019 0x141aa5240
void _rebase(MonitorStreamNodeList* rootNodes, double hdt, double dt)
{
    int32_t index = 0;
    if (rootNodes->count > 0) {
        int64_t byteOffset = 0;
        do {
            MonitorStreamNode* node = *((MonitorStreamNode**)((uint8_t*)*((void**)rootNodes) + byteOffset));
            if (node->kind != 2) {
                double value = node->time;
                if (!(value >= hdt))
                    node->time = value + dt;
            }
            MonitorRebaseTarget* target = (MonitorRebaseTarget*)*((MonitorStreamNode**)((uint8_t*)*((void**)rootNodes) + byteOffset));
            rebase((MonitorRebaseTarget*)((uint8_t*)target + 0x60), hdt, dt);
            ++index;
            byteOffset += 8;
        } while (index < rootNodes->count);
    }
}

// @f4 0x141aa52e0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2749
inline int64_t item_at(int64_t *arr, int i) { return ((int64_t *)*arr)[i]; }

bool needsRebase(int64_t *a1,double a2,double *a3)
{
    double v1;
    char v2;
    int index;
    double v5;

    index = 0;
    if (0 < (int)a1[1]) {
        do {
            if (*(short *)(item_at(a1,index) + 0x90) != 2) {
                v1 = *(double *)(item_at(a1,index) + 0x70);
                if (!(v1 >= a2) && (a2 < *a3 - v1)) {
                    return true;
                }
                v5 = *a3;
                if (!(v1 < *a3)) {
                    v5 = v1;
                }
                *a3 = v5;
            }
            v2 = needsRebase((int64_t *)(item_at(a1,index) + 0x60),a2,a3);
            if (v2 != '\0') {
                return true;
            }
            index = index + 1;
        } while (index < (int)a1[1]);
    }
    return false;
}

// @f4 0x141aa53d0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_double {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_double(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->allocate(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_double

// @f4 0x141aa5410  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkMonitorStreamAnalyzer_Node {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkMonitorStreamAnalyzer_Node(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->allocate(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkMonitorStreamAnalyzer_Node

// @f4 0x141aa5450  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkMonitorStreamAnalyzer_TimerCollector {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkMonitorStreamAnalyzer_TimerCollector
{
    uint8_t unknown000[0xb0];
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& size);
};

hkMonitorStreamAnalyzer_TimerCollector* hkMemoryAllocator_bufAlloc_hkMonitorStreamAnalyzer_TimerCollector(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut * 0xb0;
    void* memory = object->bufAlloc(n);
    reqNumInOut = n / 0xb0;
    return static_cast<hkMonitorStreamAnalyzer_TimerCollector*>(memory);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkMonitorStreamAnalyzer_TimerCollector

// @f4 0x141aa5580  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hkMonitorStreamFrameInfo {
extern void hkMonitorStreamFrameInfo_ctor_hkMonitorStreamAnalyzer(uint64_t);

void hkArrayUtil_construct_hkMonitorStreamFrameInfo(int64_t t,uint32_t n)
{
  uint64_t value1;

  if (0 < (int)n) {
    value1 = (uint64_t)n;
    do {
      if (t != 0) {
        hkMonitorStreamFrameInfo_ctor_hkMonitorStreamAnalyzer((uint64_t)(t));
      }
      t = t + 0x28;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace ns_hkArrayUtil_construct_hkMonitorStreamFrameInfo

// @f4 0x141aa57a0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkMonitorStreamAnalyzer_Node {


class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        ~Node();

        float m_value[12];
        unsigned int m_count[12];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        unsigned int m_userFlags;
        unsigned int m_totalCallCountForChildren;
        unsigned short m_type;
        unsigned short m_flags;
    };
};
namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x141aa57a0
template <>
void hkArrayUtil::destruct<hkMonitorStreamAnalyzer::Node>(
    hkMonitorStreamAnalyzer::Node* elements, int count, hkTrait::TraitBool<0>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~Node();
}
}   // namespace ns_hkArrayUtil_destruct_hkMonitorStreamAnalyzer_Node

// @f4 0x141aa57f0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkMonitorStreamAnalyzer_TimerCollector {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkMonitorStreamAnalyzer
{
    class Node
    {
    public:
        ~Node();
        uint8_t unknown000[0xb0];
    };
}

void hkArrayUtil_destruct_hkMonitorStreamAnalyzer_TimerCollector(hkMonitorStreamAnalyzer::Node* t, uint32_t n)
{
    for (int index = (int)(n - 1); index >= 0; --index)
        t[index].~Node();
}
}   // namespace ns_hkArrayUtil_destruct_hkMonitorStreamAnalyzer_TimerCollector

// @f4 0x141aa5830  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkMonitorStreamFrameInfo {

struct hkMonitorStreamFrameInfo
{
    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    unsigned int m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

namespace hkTrait
{
template <bool Value>
struct TraitBool
{
};
}

class hkArrayUtil
{
public:
    template <class Element>
    static void destruct(Element* elements, int count, hkTrait::TraitBool<false>);
};

// src: PC_PDB_2019 0x141aa5830
template <>
void hkArrayUtil::destruct<hkMonitorStreamFrameInfo>(
    hkMonitorStreamFrameInfo* elements, int count, hkTrait::TraitBool<false>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~hkMonitorStreamFrameInfo();
}
}   // namespace ns_hkArrayUtil_destruct_hkMonitorStreamFrameInfo

// @f4 0x141aa5870  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkArray_hkMonitorStreamFrameInfo {
// src: PC_PDB_2019 0x141aa5870
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141aa5870
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

class FrameInfo
{
public:
	hkStringPtr m_str;
	char m_pad[32];

	~FrameInfo() {}
};

class ArrFrame
{
public:
	FrameInfo* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrFrame() throw()
	{
		FrameInfo* pData = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			pData[i].~FrameInfo();
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(FrameInfo));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem
{
	ArrFrame m_items;
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkArray_hkMonitorStreamFrameInfo

// @f4 0x141aa5950  Havok/common/base/memory/router/hkMemoryRouter.h:288
namespace ns_hkAllocate_int {
// src: PC_PDB_2019 0x141aa5950

// The per-thread allocator index, the router and the allocator it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];      // 0x00
    hkMemoryAllocator* m_allocator;    // 0x58
};

template <typename T>
T* hkAllocate(int numberOfObjects, int cl)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)hkMemoryRouter::easyAlloc(*tls->m_allocator, numberOfObjects * (int)sizeof(T));
}

template int* hkAllocate<int>(int numberOfObjects, int alignment);
}   // namespace ns_hkAllocate_int

// @f4 0x141aa5980  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkMonitorStreamAnalyzer_Node {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141aa5980)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkMonitorStreamAnalyzer_Node(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkMonitorStreamAnalyzer_Node

// @f4 0x141aa59d0  Havok/common/base/memory/router/hkMemoryRouter.h:296
namespace ns_hkDeallocate_int {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_easyFree(uint64_t, uint64_t);

void hkDeallocate_int(uint64_t ptr)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_easyFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(ptr));
  return;
}
}   // namespace ns_hkDeallocate_int

// @f4 0x141aa5a00  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkMonitorStreamAnalyzer_Node {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141aa5a00)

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

void hkDeallocateStack_hkMonitorStreamAnalyzer_Node(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkMonitorStreamAnalyzer_Node

// @f4 0x141aa5a90  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkMonitorStreamAnalyzerPrintByTypeInfo {
// src: PDB 1.10.155

void quickSortRecursive(
    const void** pArr,
    int d,
    int h,
    bool (*cmpLess)(const void*, const void*))
{
    int i, j;
    __declspec(align(16)) const void* str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                const void* zal = pArr[i];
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
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkMonitorStreamAnalyzerPrintByTypeInfo

// @f4 0x141aa61b0  Havok/common/base/container/stringmap/hkstringmap.h:48
// src: PC_PDB_2019 0x141aa61b0



template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerHeapAllocator>;

// @f4 0x141aa61d0
namespace ns_hkMonitorStreamColorTable_ColorPair_ctor_hkMonitorStreamAnalyzer {
struct ColorPair;
struct Object2;

struct ColorPair
{
    uint8_t pad0[0x8];
    int m_color; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void hkStringPtr_ctor_2(void*, void*);

void* hkMonitorStreamColorTable_ColorPair_ctor_hkMonitorStreamAnalyzer(Object2* apArg1, ColorPair* apArg2)
{
    hkStringPtr_ctor_2(apArg1, apArg2);
    apArg1->m8 = apArg2->m_color;
    return apArg1;
}
}   // namespace ns_hkMonitorStreamColorTable_ColorPair_ctor_hkMonitorStreamAnalyzer

// @f4 0x141aa6200  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.h:153
namespace ns_hkMonitorStreamColorTable_ColorPair_ctor_char {
struct ColorPair;

struct ColorPair
{
    uint8_t pad0[0x8];
    int m_color; // +0x8
};

void hkStringPtr_ctor_char(void*, void*, int);

void* hkMonitorStreamColorTable_ColorPair_ctor_char(ColorPair* apArg1, void* name, unsigned int color)
{
    hkStringPtr_ctor_char(apArg1, name, color);
    apArg1->m_color = color;
    return apArg1;
}
}   // namespace ns_hkMonitorStreamColorTable_ColorPair_ctor_char

// @f4 0x141aa62f0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1290
namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_ctor {
// src: PC_PDB_2019 0x141aa62f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace hkMonitorStreamAnalyzer {
struct Node
{
public:
    enum NodeType {};
    Node(hkMonitorStreamAnalyzer::Node*, char const*, hkMonitorStreamAnalyzer::Node::NodeType);
    ~Node();

    uint8_t data[0x98];
};
}


struct hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57
{
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57_A8
{
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57_A8() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkMonitorStreamAnalyzerPrintByTypeInfo
{
public:
    hkMonitorStreamAnalyzerPrintByTypeInfo();

    hkMonitorStreamAnalyzer::Node m_this;   // 00
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57 m_parents;   // 98 hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator>
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57_A8 m_children;   // A8 hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator>
};

hkMonitorStreamAnalyzerPrintByTypeInfo::hkMonitorStreamAnalyzerPrintByTypeInfo()
    : m_this(0, 0, (hkMonitorStreamAnalyzer::Node::NodeType)0), m_parents(), m_children()
{
}
}   // namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_ctor

// @f4 0x141aa6360  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_double_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6360)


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
}   // namespace ns_hkArray_double_hkContainerHeapAllocator_dtor

// @f4 0x141aa63c0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkMonitorStreamAnalyzer_Node_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa63c0)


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
}   // namespace ns_hkArray_hkMonitorStreamAnalyzer_Node_hkContainerHeapAllocator_dtor

// @f4 0x141aa6420  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkMonitorStreamAnalyzerPrintByTypeInfo {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6420)


extern "C" void* hkContainerTempAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkMonitorStreamAnalyzerPrintByTypeInfo

// @f4 0x141aa6480  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkMonitorStreamAnalyzer_Node_hkContainerDebugAllocator_dtor {
// src: PC_PDB_2019 0x141aa6480
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerDebugAllocator_s_alloc;

namespace hkMonitorStreamAnalyzer
{
	class Node
	{
	public:
		~Node();

		char m_pad[152];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141aa6480
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerDebugAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hkMonitorStreamAnalyzer::Node, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_hkMonitorStreamAnalyzer_Node_hkContainerDebugAllocator_dtor

// @f4 0x141aa6510  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkMonitorStream_TimerCommand_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6510)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_hkMonitorStream_TimerCommand_hkContainerHeapAllocator_dtor

// @f4 0x141aa6570  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkMonitorStreamAnalyzer_TimerCollector {
namespace hkMonitorStreamAnalyzer
{
    struct Node
    {
        ~Node();
    };
}

namespace
{
    struct hkMonitorStreamAnalyzer_TimerCollector
    {
        hkMonitorStreamAnalyzer::Node m_node;
        int64_t m_data08;
        int64_t m_data10;
        int64_t m_data18;
        int64_t m_data20;
        int64_t m_data28;
        int64_t m_data30;
        int64_t m_data38;
        int64_t m_data40;
        int64_t m_data48;
        int64_t m_data50;
        int64_t m_data58;
        int64_t m_data60;
        int64_t m_data68;
        int64_t m_data70;
        int64_t m_data78;
        int64_t m_data80;
        int64_t m_data88;
        int64_t m_data90;
        int64_t m_data98;
        int64_t m_dataA0;
        int64_t m_dataA8;
    };
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get(const void*)
    {
        return hkContainerTempAllocator_s_alloc;
    }
};


template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x141aa6570
template <>
hkArray<hkMonitorStreamAnalyzer_TimerCollector, hkContainerTempAllocator>::~hkArray()
{
    int n = this->m_size;
    hkMonitorStreamAnalyzer_TimerCollector* p = this->m_data;
    while (--n >= 0)
    {
        p[n].m_node.~Node();
    }
    this->m_size = 0;
    if ((this->m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& a = hkContainerTempAllocator::get(this);
        a.bufFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkMonitorStreamAnalyzer_TimerCollector));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_dtor_hkMonitorStreamAnalyzer_TimerCollector

// @f4 0x141aa6600  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkMonitorStreamFrameInfo_hkContainerHeapAllocator_dtor {

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkMonitorStreamFrameInfo
{
public:
	hkStringPtr m_name;
	char m_pad[32];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141aa6600
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141aa6600
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkMonitorStreamFrameInfo_hkContainerHeapAllocator_dtor

// @f4 0x141aa6680  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkMonitorStreamFrameInfo {
// src: PC_PDB_2019 0x141aa6680
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct FrameInfo
{
	hkStringPtr m_str;
	char m_pad[32];

	~FrameInfo() {}
};

template <typename T, typename A>
class hkArrayIn
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayIn()
	{
		T* pData = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			pData[i].~T();
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141aa6680
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hkArrayIn<FrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_dtor_hkMonitorStreamFrameInfo

// @f4 0x141aa6800  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_hkMonitorStreamAnalyzer_6 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6800)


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
}   // namespace ns_hkInplaceArray_dtor_hkMonitorStreamAnalyzer_6

// @f4 0x141aa6860  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_hkMonitorStreamAnalyzer_16 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6860)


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
}   // namespace ns_hkInplaceArray_dtor_hkMonitorStreamAnalyzer_16

// @f4 0x141aa68c0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_hkMonitorStream {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa68c0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkInplaceArray_dtor_hkMonitorStream

// @f4 0x141aa69e0  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_char_unsigned_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_char_unsigned_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_char_unsigned_int_hkContainerHeapAllocator_dtor

// @f4 0x141aa6a30
namespace ns_Indenter_dtor_hkMonitorStreamAnalyzer {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerDebugAllocator_s_alloc;

void Indenter_dtor_hkMonitorStreamAnalyzer(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerDebugAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_Indenter_dtor_hkMonitorStreamAnalyzer

// @f4 0x141aa6bd0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.h:374
namespace ns_hkMonitorStreamAnalyzer_Node_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMonitorStreamAnalyzer_Node_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x98));
  return;
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_operator_new

// @f4 0x141aa6c10  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1288
namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMonitorStreamAnalyzerPrintByTypeInfo_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(0xb8));
  return;
}
}   // namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_operator_new

// @f4 0x141aa6c40  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_hkMonitorStreamFrameInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_hkMonitorStreamFrameInfo_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_hkMonitorStreamFrameInfo_operator_delete

// @f4 0x141aa6c80  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.h:374
namespace ns_hkMonitorStreamAnalyzer_Node_operator_delete {
// addr: 0x141aa6c80
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

void hkMonitorStreamAnalyzer_Node_operator_delete(void* p)
{
    if (p != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)threadData->unk58;
        allocator->blockFree(p, 0x98);
    }
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_operator_delete

// @f4 0x141aa6cc0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1288
namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct ThreadContext
{
    uint8_t unk00[0x60];
    hkMemoryAllocator* manager;
};

void hkMonitorStreamAnalyzerPrintByTypeInfo_operator_delete(void* p)
{
    if (p != 0)
    {
        ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* manager = context->manager;
        manager->blockFree(p, 0xb8);
    }
}
}   // namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_operator_delete

// @f4 0x141aa6d00  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.h:57
namespace ns_hkMonitorStreamFrameInfo_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

void hkMonitorStreamFrameInfo_operator_delete(void* p)
{
    if (p != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, p, 0x28);
    }
}
}   // namespace ns_hkMonitorStreamFrameInfo_operator_delete

// @f4 0x141aa6d40  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_hkMonitorStreamAnalyzer {

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141aa6d40
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_operator_assign_hkMonitorStreamAnalyzer

// @f4 0x141aa6e00
namespace ns_hkMonitorStreamAnalyzer_Node_operator_assign {
// A node of the monitor stream analyzer's timer tree: per-timer values and counts, the children, start time,
// parent, name, flags and type. Assignment copies every member, the fixed arrays element by element.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_TIMER,
            NODE_TYPE_DIRECTORY,
            NODE_TYPE_SINGLE
        };

        enum NodeFlags
        {
            NODE_FLAGS_NONE = 0
        };

        enum
        {
            NUM_VALUES = 12
        };

        Node& operator=(const Node& other);

        hkReal m_value[NUM_VALUES];
        hkUint32 m_count[NUM_VALUES];
        hkArray<Node*, ContainerHeap> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

// src: PC_PDB_2019 0x141aa6e00
hkMonitorStreamAnalyzer::Node& hkMonitorStreamAnalyzer::Node::operator=(const Node& other)
{
    for (unsigned i = 0; i < NUM_VALUES; i++)
        m_value[i] = other.m_value[i];
    for (unsigned i = 0; i < NUM_VALUES; i++)
        m_count[i] = other.m_count[i];
    m_children = other.m_children;
    m_absoluteStartTime = other.m_absoluteStartTime;
    m_parent = other.m_parent;
    m_name = other.m_name;
    m_userFlags = other.m_userFlags;
    m_totalCallCountForChildren = other.m_totalCallCountForChildren;
    m_type = other.m_type;
    m_flags = other.m_flags;
    return *this;
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_operator_assign

// @f4 0x141aa6f80
namespace ns_hkMonitorStreamFrameInfo_operator_assign {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
};

void hkStringPtr_operator_assign(void*, void*);

void* hkMonitorStreamFrameInfo_operator_assign(Object2* apArg1, Object* apArg2)
{
    hkStringPtr_operator_assign(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m20 = apArg2->m20;
    apArg1->m24 = apArg2->m24;
    return apArg1;
}
}   // namespace ns_hkMonitorStreamFrameInfo_operator_assign

// @f4 0x141aa7110
namespace ns_hkArray_scalar_deleting_dtor_hkMonitorStreamFrameInfo {
class Object;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

class FreeList {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* block, uint32_t size);
};

struct hkMonitorStreamFrameInfo {
    uint64_t m_heading;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ItemArray {
    hkMonitorStreamFrameInfo* data;
    uint32_t size;
    uint32_t capacity;
};

extern Object hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

void hkStringPtr_dtor(hkMonitorStreamFrameInfo* item);

ItemArray* hkArray_scalar_deleting_dtor_hkMonitorStreamFrameInfo(ItemArray* array, int flags)
{
    hkMonitorStreamFrameInfo* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index)
        hkStringPtr_dtor(&items[index]);

    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0) {
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->bufFree(array->data, (capacity & 0x3fffffff) * 40);
    }
    array->data = 0;
    array->capacity = 0x80000000;

    if (flags & 1) {
        void* tls = reinterpret_cast<void*(__stdcall*)(DWORD)>(imp_TlsGetValue)((*&hkMemoryRouter_s_memoryRouter));
        FreeList* freeList = *reinterpret_cast<FreeList**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        freeList->blockFree(array, 16);
    }

    return array;
}
}   // namespace ns_hkArray_scalar_deleting_dtor_hkMonitorStreamFrameInfo

// @f4 0x141aa71d0
namespace ns_hkMonitorStreamAnalyzer_Node_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMonitorStreamAnalyzer_Node_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkMonitorStreamAnalyzer_Node_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x98);
    }
    return self;
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_scalar_deleting_dtor

// @f4 0x141aa7220
namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141aa7220
// hkMonitorStreamAnalyzerPrintByTypeInfo's scalar deleting destructor: runs the destructor, then (when asked) returns
// the object to the thread's Havok debug heap.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& debug() { return *m_debug; }

    uint8_t unk00[0x60];
    hkMemoryAllocator* m_debug;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

struct hkMonitorStreamAnalyzerPrintByTypeInfo
{
    ~hkMonitorStreamAnalyzerPrintByTypeInfo();

    void operator delete(void* p)
    {
        if (p)
            hkMemoryRouter::getInstance().debug().blockFree(p, sizeof(hkMonitorStreamAnalyzerPrintByTypeInfo));
    }

    void* hkMonitorStreamAnalyzerPrintByTypeInfo_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk00[0xb8];
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkMonitorStreamAnalyzerPrintByTypeInfo::hkMonitorStreamAnalyzerPrintByTypeInfo_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->~hkMonitorStreamAnalyzerPrintByTypeInfo();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_scalar_deleting_dtor

// @f4 0x141aa7270
namespace ns_hkMonitorStreamAnalyzer_TimerCollector_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void*);
void hkMonitorStreamAnalyzer_Node_dtor(void*, int);

void* hkMonitorStreamAnalyzer_TimerCollector_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkMonitorStreamAnalyzer_Node_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkMonitorStreamAnalyzer_TimerCollector_scalar_deleting_dtor

// @f4 0x141aa72a0
namespace ns_hkMonitorStreamFrameInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkStringPtr_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace ns_hkMonitorStreamFrameInfo_scalar_deleting_dtor

// @f4 0x141aa7360  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_double_clearAndDeallocate {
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

void hkArrayBase_double_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_double_clearAndDeallocate

// @f4 0x141aa73c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_clearAndDeallocate {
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

void hkArrayBase_hkMonitorStreamAnalyzer_Node_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_clearAndDeallocate

// @f4 0x141aa7420  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMonitorStreamAnalyzerPrintByTypeInfo_clearAndDeallocate {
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

void hkArrayBase_hkMonitorStreamAnalyzerPrintByTypeInfo_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzerPrintByTypeInfo_clearAndDeallocate

// @f4 0x141aa7480  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_clearAndDeallocate_2 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
    public:
        ~Node();

        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
        void* unk40;
        void* unk48;
        void* unk50;
        void* unk58;
        void* unk60;
        void* unk68;
        void* unk70;
        void* unk78;
        void* unk80;
        void* unk88;
        void* unk90;
    };
};

// src: PC_PDB_2019 0x141aa7480
template <>
void hkArrayBase<hkMonitorStreamAnalyzer::Node>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkMonitorStreamAnalyzer::Node>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_clearAndDeallocate_2

// @f4 0x141aa7510  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMonitorStream_TimerCommand_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141aa7510)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkMonitorStream_TimerCommand_clearAndDeallocate

// @f4 0x141aa7600  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMonitorStreamFrameInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x141aa7600
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


struct hkMonitorStreamFrameInfo
{
	hkStringPtr m_name;
	char m_pad[32];

	~hkMonitorStreamFrameInfo() {}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141aa7600
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkMonitorStreamFrameInfo>;
}   // namespace ns_hkArrayBase_hkMonitorStreamFrameInfo_clearAndDeallocate

// @f4 0x141aa7690  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkMonitorStreamFrameInfo {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141aa7690
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};







struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter
    {
        ABSOLUTE_TIME_TIMER_0 = 0,
        ABSOLUTE_TIME_TIMER_1 = 1,
        ABSOLUTE_TIME_NOT_TIMED = -1
    };

    hkStringPtr         m_heading;
    int                 m_indexOfTimer0;
    int                 m_indexOfTimer1;
    AbsoluteTimeCounter m_absoluteTimeCounter;
    float               m_timerFactor0;
    float               m_timerFactor1;
    int                 m_threadId;
    int                 m_frameStreamStart;
    int                 m_frameStreamEnd;
};

template void hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator> >::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkMonitorStreamFrameInfo

// @f4 0x141aa7790  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_expandBy {



// src: reasoned name
template <class T>
class hkArrayBase
{
public:
    // src: reasoned name
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: reasoned name
    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n)
        {
            int cap2 = 2 * getCapacity();
            int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;              // src: reasoned name
    int m_size;             // src: reasoned name
    int m_capacityAndFlags; // src: reasoned name
};

class hkMonitorStreamAnalyzer
{
public:
    // src: reasoned name
    struct Node
    {
        uint64_t unk00; // src: reasoned name
        uint64_t unk08; // src: reasoned name
        uint64_t unk10; // src: reasoned name
        uint64_t unk18; // src: reasoned name
        uint64_t unk20; // src: reasoned name
        uint64_t unk28; // src: reasoned name
        uint64_t unk30; // src: reasoned name
        uint64_t unk38; // src: reasoned name
        uint64_t unk40; // src: reasoned name
        uint64_t unk48; // src: reasoned name
        uint64_t unk50; // src: reasoned name
        uint64_t unk58; // src: reasoned name
        hkArrayBase<Node*> m_children; // src: reasoned name
        uint64_t unk70; // src: reasoned name
        uint64_t unk78; // src: reasoned name
        uint64_t unk80; // src: reasoned name
        uint64_t unk88; // src: reasoned name
        uint64_t unk90; // src: reasoned name
    };
};

// src: PC_PDB_2019 0x141aa7790
template <class T>
T* hkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    _reserve(alloc, oldSize + n);
    T* p = m_data + m_size;
    for (int i = 0; i < n; i++)
    {
        new (p + i) T;
    }
    m_size += n;
    return m_data + oldSize;
}

template hkMonitorStreamAnalyzer::Node* hkArrayBase<hkMonitorStreamAnalyzer::Node>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_expandBy

// @f4 0x141aa78a0  Havok/common/base/container/array/hkarray.inl:436
namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_insertAt {
// src: PC_PDB_2019 0x141aa78a0
// hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_insertAt
// Inserts one element at the given index by forwarding to the counted overload.


class hkMonitorStreamAnalyzer
{
public:
	struct Node
	{
	};
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const& t);
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const& t)
{
	_insertAt(alloc, i, &t, 1);
}

template void hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_insertAt(hkMemoryAllocator& alloc, int i, hkMonitorStreamAnalyzer::Node* const& t);
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_insertAt

// @f4 0x141aa78c0  Havok/common/base/container/array/hkarray.inl:400
namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_insertAt_2 {
// src: PC_PDB_2019 0x141aa78c0
// hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

class hkMonitorStreamAnalyzer
{
public:
	struct Node
	{
	};
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int index, T const* p, int numtoinsert)
{
	_spliceInto(alloc, index, 0, p, numtoinsert);
}

template void hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_insertAt(hkMemoryAllocator& alloc, int i, hkMonitorStreamAnalyzer::Node* const* t, int count);
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_insertAt_2

// @f4 0x141aa78e0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_pushBack {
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
namespace hkArrayUtilC {
template <class T> inline void construct(T* t, int n, const T& tcopy) {
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkMonitorStreamAnalyzer { public: struct Node; };

// src: PC_PDB_2019 0x141aa78e0
template <>
void hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_pushBack(hkMemoryAllocator& alloc, hkMonitorStreamAnalyzer::Node* const& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkMonitorStreamAnalyzer::Node*));
    hkArrayUtilC::construct(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_pushBack

// @f4 0x141aa7930  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkMonitorStreamColorTable_ColorPair_pushBack {
struct SourceEntry
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct ColorPair
{
    uint64_t m_colorName;
    uint32_t m_color;
    uint32_t unk0c;
};

struct EntryArray
{
    ColorPair* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);
void hkStringPtr_ctor_2(ColorPair* dest, const SourceEntry* source);

void hkArrayBase_hkMonitorStreamColorTable_ColorPair_pushBack(EntryArray* array, void* alloc, const SourceEntry* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x10);

    ColorPair* slot = array->data + array->size;
    if (slot != 0)
    {
        hkStringPtr_ctor_2(slot, t);
        slot->m_color = t->unk08;
    }

    array->size++;
}
}   // namespace ns_hkArrayBase_hkMonitorStreamColorTable_ColorPair_pushBack

// @f4 0x141aa79a0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkMonitorStream_TimerCommand_pushBack {
struct TimerCommand
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray
{
    TimerCommand* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_hkMonitorStream_TimerCommand_pushBack(TwoQwordEntryArray* array, void* alloc, const TimerCommand* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x10);

    TimerCommand* slot = array->data + array->size;
    if (slot != 0)
        *slot = *t;

    array->size++;
}
}   // namespace ns_hkArrayBase_hkMonitorStream_TimerCommand_pushBack

// @f4 0x141aa7a00  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_reserve {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkMonitorStreamAnalyzer_Node_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_reserve

// @f4 0x141aa7a50  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkMonitorStreamAnalyzerPrintByTypeInfo_reserve {
struct HashSlot;
struct HashTable;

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
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkMonitorStreamAnalyzerPrintByTypeInfo_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzerPrintByTypeInfo_reserve

// @f4 0x141aa7aa0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_reserve_2 {
struct HashSlot;
struct HashTable;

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
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkMonitorStreamAnalyzer_Node_reserve_2(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x98);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_reserve_2

// @f4 0x141aa7af0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkMonitorStream_TimerCommand_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141aa7af0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkMonitorStream_TimerCommand_reserve

// @f4 0x141aa7b40  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hkMonitorStreamFrameInfo {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141aa7b40
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_reserve_hkMonitorStreamFrameInfo

// @f4 0x141aa7b90  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_reserveExactly {
// src: placeholder name hkArrayBase_hkMonitorStreamAnalyzer_Node_reserveExactly (the real member is an hkArray method; shape and callee from local disassembly)
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_hkMonitorStreamAnalyzer_Node_reserveExactly(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub::hkArrayBase_hkMonitorStreamAnalyzer_Node_reserveExactly(hkMemoryAllocator &alloc, int n)
{
    if ((capacityAndFlags & 0x3fffffff) < n)
        return hkArrayUtil::_reserve(alloc, this, n, 8);
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_reserveExactly

// @f4 0x141aa7c00  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141aa7c00
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_setSize

// @f4 0x141aa7c60  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkMonitorStream_TimerCommand_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141aa7c60
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkMonitorStream_TimerCommand_setSize

// @f4 0x141aa7cc0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_hkMonitorStreamFrameInfo {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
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

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141aa7cc0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};


struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter
    {
        ABSOLUTE_TIME_TIMER_0 = 0,
        ABSOLUTE_TIME_TIMER_1 = 1,
        ABSOLUTE_TIME_NOT_TIMED = -1
    };

    hkStringPtr         m_heading;
    int                 m_indexOfTimer0;
    int                 m_indexOfTimer1;
    AbsoluteTimeCounter m_absoluteTimeCounter;
    float               m_timerFactor0;
    float               m_timerFactor1;
    int                 m_threadId;
    int                 m_frameStreamStart;
    int                 m_frameStreamEnd;
};

template void hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_setSize_hkMonitorStreamFrameInfo

// @f4 0x141aa7e00  Havok/common/base/container/array/hkarray.inl:382
namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_spliceInto {


namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x141aa7e00
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkMonitorStreamAnalyzer {
struct Node;
}

template void hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkMonitorStreamAnalyzer::Node* const* p, int numtoinsert);
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_spliceInto

// @f4 0x141aa7f40  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_clear {
class hkMonitorStreamAnalyzer
{
public:
	struct Node
	{
		~Node();

		uint64_t unk00;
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
	};
};

template <class T>
class hkArrayBase
{
public:
	void clear();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141aa7f40
template <>
void hkArrayBase<hkMonitorStreamAnalyzer::Node>::clear()
{
	hkMonitorStreamAnalyzer::Node* data = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		data[i].~Node();
	m_size = 0;
}
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_clear

// @f4 0x141aa7fb0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_TimerCollector_clear {
struct hkMonitorStreamAnalyzer { struct Node { char unk00[0xb0]; ~Node() throw(); }; };
struct hkMonitorStreamAnalyzer_TimerCollector { hkMonitorStreamAnalyzer::Node node; };
struct hkArrayBaseTimerCollector
{
    hkMonitorStreamAnalyzer_TimerCollector* m_data;
    int m_size;
    int m_capacityAndFlags;
    void hkArrayBase_hkMonitorStreamAnalyzer_TimerCollector_clear();
};
// src: PC_PDB_2019 0x141aa7fb0
void hkArrayBaseTimerCollector::hkArrayBase_hkMonitorStreamAnalyzer_TimerCollector_clear()
{
    hkMonitorStreamAnalyzer_TimerCollector* d = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        d[i].~hkMonitorStreamAnalyzer_TimerCollector();
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_TimerCollector_clear

// @f4 0x141aa8010  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkMonitorStreamFrameInfo_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141aa8010
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMonitorStreamFrameInfo
{
    hkStringPtr m_name;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};


template void hkArrayBase<hkMonitorStreamFrameInfo>::clear();
}   // namespace ns_hkArrayBase_hkMonitorStreamFrameInfo_clear

// @f4 0x141aa8060  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_clear_hkMonitorStreamFrameInfo {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141aa8060
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};







struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter
    {
        ABSOLUTE_TIME_TIMER_0 = 0,
        ABSOLUTE_TIME_TIMER_1 = 1,
        ABSOLUTE_TIME_NOT_TIMED = -1
    };

    hkStringPtr         m_heading;
    int                 m_indexOfTimer0;
    int                 m_indexOfTimer1;
    AbsoluteTimeCounter m_absoluteTimeCounter;
    float               m_timerFactor0;
    float               m_timerFactor1;
    int                 m_threadId;
    int                 m_frameStreamStart;
    int                 m_frameStreamEnd;
};

template void hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator> >::clear();
}   // namespace ns_hkArrayBase_clear_hkMonitorStreamFrameInfo

// @f4 0x141aa8150  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1895
namespace ns_Indenter_clear {
struct Indenter;
struct Object2;

struct Indenter
{
    Object2* m_indent_m_data;
    int m_indent_m_size;
    int m_indent_m_capacityAndFlags;
    void clear();
};

struct Object2
{
    unsigned char m0;
};

extern unsigned char hkContainerDebugAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, Indenter*, int, int);

void Indenter::clear()
{
    __int64 tmp;
    if (((int)(m_indent_m_capacityAndFlags & 0x3fffffff)) < 1)
    {
        hkArrayUtil_reserve(&tmp, hkContainerDebugAllocator_s_alloc, this, (((int)((m_indent_m_capacityAndFlags & 0x3fffffff) + (m_indent_m_capacityAndFlags & 0x3fffffff))) > 1 ? (m_indent_m_capacityAndFlags & 0x3fffffff) + (m_indent_m_capacityAndFlags & 0x3fffffff) : 1), 1);
    }
    (&m_indent_m_size)[0] = 1;
    m_indent_m_data->m0 = 0;
}
}   // namespace ns_Indenter_clear

// @f4 0x141aa81b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_double_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa81b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_double_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141aa8210  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkMonitorStreamAnalyzer_Node {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa8210)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_clearAndDeallocate_hkMonitorStreamAnalyzer_Node

// @f4 0x141aa8270  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkMonitorStreamAnalyzerPrintByTypeInfo {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa8270)


extern "C" void* hkContainerTempAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkMonitorStreamAnalyzerPrintByTypeInfo

// @f4 0x141aa82d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkContainerDebugAllocator {
// src: PC_PDB_2019 0x141aa82d0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerDebugAllocator_s_alloc;

namespace hkMonitorStreamAnalyzer
{
	class Node
	{
	public:
		~Node();

		char m_pad[152];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141aa82d0
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerDebugAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hkMonitorStreamAnalyzer::Node, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_clearAndDeallocate_hkContainerDebugAllocator

// @f4 0x141aa8360  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkMonitorStream {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa8360)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkMonitorStream

// @f4 0x141aa83c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkMonitorStreamAnalyzer_TimerCollector {
// src: PC_PDB_2019 0x141aa83c0
// hkArray<TimerCollector, hkContainerTempAllocator>::clearAndDeallocate

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        ~Node();
        void* m_children[22];    // 00 child array and timing fields; 0xb0 bytes in all
    };
};

// hkContainerTempAllocator::s_alloc, the temp allocator instance.
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

struct TimerCollectorArray
{
    hkMonitorStreamAnalyzer::Node* m_data;    // 00
    int m_size;                               // 08
    int m_capacityAndFlags;                   // 0c

    void hkArray_clearAndDeallocate_hkMonitorStreamAnalyzer_TimerCollector();
};

void TimerCollectorArray::hkArray_clearAndDeallocate_hkMonitorStreamAnalyzer_TimerCollector()
{
    hkMonitorStreamAnalyzer::Node* elements = m_data;
    for (int index = m_size - 1; index >= 0; --index)
    {
        elements[index].~Node();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerTempAllocator_s_alloc;
        allocator.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkMonitorStreamAnalyzer::Node));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkMonitorStreamAnalyzer_TimerCollector

// @f4 0x141aa8450  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkMonitorStreamFrameInfo_hkContainerHeapAllocator_hkMonitorStreamAnalyzer {

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkMonitorStreamFrameInfo
{
public:
	hkStringPtr m_name;
	char m_pad[32];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141aa8450
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141aa8450
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkMonitorStreamFrameInfo_hkContainerHeapAllocator_hkMonitorStreamAnalyzer

// @f4 0x141aa84d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkMonitorStreamFrameInfo_hkContainerHeapAllocator_hkMonitorStreamAnalyzer_2 {
// src: PC_PDB_2019 0x141aa84d0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct FrameInfoB
{
	hkStringPtr m_str;
	char m_pad[32];

	~FrameInfoB() {}
};

template <typename T, typename A>
class hkArrayInB
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayInB()
	{
		T* pData = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			pData[i].~T();
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

template <typename T, typename A>
class hkArrayOutB
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOutB();
};

// src: PC_PDB_2019 0x141aa84d0
template <typename T, typename A>
hkArrayOutB<T, A>::~hkArrayOutB()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOutB<hkArrayInB<FrameInfoB, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArrayOutB();
}   // namespace ns_hkArray_clearAndDeallocate_hkMonitorStreamFrameInfo_hkContainerHeapAllocator_hkMonitorStreamAnalyzer_2

// @f4 0x141aa8600  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_copyFromArray {
// src: PC_PDB_2019 0x141aa8600

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase* target(hkArrayBase* self, hkMemoryAllocator& alloc, const hkArrayBase& a) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < a.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = a.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = a.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = a.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace ns_hkArrayBase_hkMonitorStreamAnalyzer_Node_copyFromArray

// @f4 0x141aa86f0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkMonitorStreamAnalyzer_Node_hkContainerDebugAllocator_expandBy {
class hkMemoryAllocator;


struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerDebugAllocator_s_alloc;     // hkContainerDebugAllocator singleton


template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray() throw() { this->m_data = 0; this->m_size = 0; this->m_capacityAndFlags = 0x80000000; }
    T* expandBy(int n);
};

namespace hkMonitorStreamAnalyzer
{
    struct Node
    {
        Node() throw() {}
        float m_value[12];                                  // 0x00
        unsigned int m_count[12];                           // 0x30
        hkArray<Node*, hkContainerHeapAllocator> m_children; // 0x60
        double m_absoluteStartTime;                         // 0x70
        Node* m_parent;                                     // 0x78
        const char* m_name;                                 // 0x80
        unsigned int m_userFlags;                           // 0x88
        unsigned int m_totalCallCountForChildren;           // 0x8c
        unsigned short m_type;                              // 0x90
        unsigned short m_flags;                             // 0x92
    };
}

// src: PC_PDB_2019 0x141aa86f0
template <>
hkMonitorStreamAnalyzer::Node* hkArray<hkMonitorStreamAnalyzer::Node, hkContainerDebugAllocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    this->_reserve(hkContainerDebugAllocator_s_alloc, oldSize + n);
    hkMonitorStreamAnalyzer::Node* p = this->m_data + this->m_size;
    for (int i = 0; i < n; ++i)
        new (p + i) hkMonitorStreamAnalyzer::Node();
    this->m_size += n;
    return this->m_data + oldSize;
}
}   // namespace ns_hkArray_hkMonitorStreamAnalyzer_Node_hkContainerDebugAllocator_expandBy

// @f4 0x141aa88b0  Havok/common/base/container/pointermap/hkpointermap.h:191
namespace ns_hkPointerMap_char_unsigned_int_hkContainerHeapAllocator_get {
typedef unsigned __int64 hkUlong;







template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x141aa88b0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

typedef const char* ConstCharPtr;

template hkResult hkPointerMap<ConstCharPtr, unsigned int, hkContainerHeapAllocator>::get(ConstCharPtr key, unsigned int* out) const;
}   // namespace ns_hkPointerMap_char_unsigned_int_hkContainerHeapAllocator_get

// @f4 0x141aa8910  Havok/common/base/container/pointermap/hkpointermap.h:191
namespace ns_hkPointerMap_void_char_hkContainerHeapAllocator_get {
typedef unsigned __int64 hkUlong;







template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x141aa8910
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

typedef const void* ConstVoidPtr;
typedef const char* ConstCharPtr;

template hkResult hkPointerMap<ConstVoidPtr, ConstCharPtr, hkContainerHeapAllocator>::get(ConstVoidPtr key, ConstCharPtr* out) const;
}   // namespace ns_hkPointerMap_void_char_hkContainerHeapAllocator_get

// @f4 0x141aa8b40  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1299
struct Record { unsigned char unknown[4]; float key; };

bool hkCompareInfosBySize(const Record* left, const Record* right)
{
    return !(left->key >= right->key);
}

// @f4 0x141aa8b50  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:3091
namespace ns_hkMonitorStreamAnalyzer_TimerCollector_init {
extern uint64_t hkString_strLen(uint64_t);
extern uint64_t hkMonitorStreamAnalyzer_Node_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkMonitorStreamAnalyzer_Node_dtor(uint64_t);
extern void hkMonitorStreamAnalyzer_Node_operator_assign(uint64_t, uint64_t);

void hkMonitorStreamAnalyzer_TimerCollector_init(int64_t self,uint64_t timerName)
{
  int strLen;
  uint64_t value2;
  uint8_t buffera8 [160];

  value2 = hkMonitorStreamAnalyzer_Node_ctor((uint64_t)(buffera8), (uint64_t)(0), (uint64_t)(timerName), (uint64_t)(0));
  hkMonitorStreamAnalyzer_Node_operator_assign((uint64_t)(self), (uint64_t)(value2));
  hkMonitorStreamAnalyzer_Node_dtor((uint64_t)(buffera8));
  strLen = (int)hkString_strLen((uint64_t)(timerName));
  *(int *)(self + 0x98) = strLen + 1;
  *(uint64_t *)(self + 0xa0) = 0;
  *(uint32_t *)(self + 0xa8) = 0;
  return;
}
}   // namespace ns_hkMonitorStreamAnalyzer_TimerCollector_init

// @f4 0x141aa8c30  Havok/common/base/container/stringmap/hkstringmap.h:161
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_isValid_hkMonitorStreamAnalyzerPrintByTypeInfo(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141aa8ca0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_char_hkContainerDebugAllocator_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkContainerDebugAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerDebugAllocator::s_alloc
extern hkContainerDebugAllocator::Allocator hkContainerDebugAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerDebugAllocator::get(const void*)
{
    return hkContainerDebugAllocator_s_alloc;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141aa8ca0
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<char, hkContainerDebugAllocator>::pushBack(char const& e);
}   // namespace ns_hkArray_char_hkContainerDebugAllocator_pushBack

// @f4 0x141aa8cf0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkMonitorStreamAnalyzer_Node_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkMonitorStreamAnalyzer_Node_hkContainerHeapAllocator_pushBack

// @f4 0x141aa8d50  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkMonitorStreamColorTable {
struct DestEntry;
class LocalObject;
struct SourceEntry;

struct ColorPair
{
    uint64_t m_colorName;
    uint32_t m_color;
    uint32_t unk0c;
};

struct EntryArray
{
    ColorPair* data;
    int32_t size;
    uint32_t capacityBits;
};

extern LocalObject hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);
void hkStringPtr_ctor_2(DestEntry*,const SourceEntry*);

void hkArray_pushBack_hkMonitorStreamColorTable(EntryArray* array, const ColorPair* e)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x10);

    ColorPair* slot = &array->data[array->size];
    if (slot != 0)
    {
        hkStringPtr_ctor_2((DestEntry*)slot, (const SourceEntry*)e);
        slot->m_color = e->m_color;
    }

    ++array->size;
}
}   // namespace ns_hkArray_pushBack_hkMonitorStreamColorTable

// @f4 0x141aa8dc0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkMonitorStream_TimerCommand_hkContainerHeapAllocator_pushBack {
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
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
    void pushBackImpl(const T& e) {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        ::new ((this->m_data + this->m_size)) T(e);
        this->m_size++;
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkMonitorStream { public: struct TimerCommand { const char* m_commandAndMonitor; uint64_t m_time; }; };

// src: PC_PDB_2019 0x141aa8dc0
template <>
void hkArray<hkMonitorStream::TimerCommand, hkContainerHeapAllocator>::pushBack(const hkMonitorStream::TimerCommand& e) {
    pushBackImpl(e);
}
}   // namespace ns_hkArray_hkMonitorStream_TimerCommand_hkContainerHeapAllocator_pushBack

// @f4 0x141aa8e40  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_char_hkContainerDebugAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerDebugAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerDebugAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141aa8e40
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_char_hkContainerDebugAllocator_reserve

// @f4 0x141aa8ea0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_hkMonitorStreamAnalyzerPrintByTypeInfo {
class hkMemoryAllocator;
extern char hkContainerTempAllocator_s_alloc[];   // hkContainerTempAllocator::s_alloc
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return *reinterpret_cast<hkMemoryAllocator*>(hkContainerTempAllocator_s_alloc); }
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int size);
};
struct hkMonitorStreamAnalyzerPrintByTypeInfo;

// src: PC_PDB_2019 0x141aa8ea0
template <>
hkResult hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo*, hkContainerTempAllocator>::reserve(int size) {
    const int capacity = this->getCapacity();
    if (capacity < size) {
        int cap2 = 2 * capacity;
        int newSize = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(hkContainerTempAllocator::get(), this, newSize, sizeof(hkMonitorStreamAnalyzerPrintByTypeInfo*));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_reserve_hkMonitorStreamAnalyzerPrintByTypeInfo

// @f4 0x141aa8f00  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_reserveExactly_hkMonitorStreamAnalyzer {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkMonitorStreamAnalyzer { public: struct Node; };

// src: PC_PDB_2019 0x141aa8f00
template <>
hkResult hkArray<hkMonitorStreamAnalyzer::Node*, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(hkMonitorStreamAnalyzer::Node*));
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_reserveExactly_hkMonitorStreamAnalyzer

// @f4 0x141aa8f50  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1889
namespace ns_Indenter_right {
extern unsigned char hkContainerDebugAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(__int64, __int64, int);

static __forceinline void Help_1(__int64& v1043, __int64 v1004, __int64& v1044)
{
    auto t3 = *(int*)((char*)(v1004) + 8);
    v1043 = (__int64)(t3);
    v1044 = (__int64)(v1043 + (__int64)(*(__int64*)((char*)(v1004))));
    *(unsigned char*)((char*)(v1044)) = (unsigned char)((unsigned char)0);
}

static __forceinline void Help_2(__int64 v1004, __int64& v1024)
{
    __int64 v1023;
    auto t2 = *(__int64*)((char*)(v1004));
    v1023 = (__int64)(*(int*)((char*)(v1004) + 8));
    v1024 = (__int64)(v1023 + (__int64)(t2));
}

__int64 Indenter_right(__int64 self)
{
    unsigned int v1006;
    unsigned int v1005;

    __int64 v1008;
    unsigned int v1009;

    __int64 v1024;
    unsigned int v1026;
    unsigned int v1025;
    __int64 v1027;
    unsigned int v1028;

    __int64 v1044;
    __int64 v1004;
    {
        __int64 a0_in1 = self;
        __int64& v1004_in1 = v1004;
        unsigned int& v1005_in1 = v1005;
        v1004_in1 = (__int64)((__int64)(a0_in1));
        *(unsigned char*)((char*)(*(__int64*)((char*)((__int64)(a0_in1)))) + (__int64)(*(int*)((char*)((__int64)(a0_in1)) + 8)) - 1) = (unsigned char)((unsigned char)32);
        v1005_in1 = (unsigned int)(*(int*)((char*)((__int64)(a0_in1)) + 12));
    }
    v1006 = (unsigned int)(v1005 & (int)1073741823);
    if ((int)*(int*)((signed char*)((__int64)(self)) + 8) == (int)(v1006)) {
        __int64 v1007;
        v1007 = (__int64)((__int64)(self));
        v1008 = (__int64)((__int64)hkContainerDebugAllocator_s_alloc);
        v1009 = (unsigned int)((int)1);
        hkArrayUtil_reserveMore((__int64)(v1008), (__int64)(v1007), (int)((int)(v1009)));
    }
    {
        __int64 v1004_in1 = v1004;
        __int64& v1024_in1 = v1024;
        __int64 v1023;
        v1023 = (__int64)(*(int*)((char*)(v1004_in1) + 8));
        auto t2 = *(__int64*)((char*)(v1004_in1));
        v1024_in1 = (__int64)(v1023 + (__int64)(t2));
        *(unsigned char*)((char*)(v1024)) = (unsigned char)((unsigned char)32);
    }
    *(int*)((char*)(v1004) + 8) += (unsigned int)1;
    auto t1 = *(int*)((char*)(v1004) + 12);
    v1025 = (unsigned int)(t1);
    v1026 = (unsigned int)(v1025 & (unsigned int)1073741823);
    if ((int)*(int*)((char*)(v1004) + 8) == (int)(v1026)) {
        __int64 v1029;
        v1027 = (__int64)((__int64)hkContainerDebugAllocator_s_alloc);
        v1028 = (unsigned int)((int)1);
        v1029 = (__int64)(v1004);
        hkArrayUtil_reserveMore((__int64)(v1027), (__int64)(v1029), (int)((int)(v1028)));
    }
    __int64 v1043;
    Help_1(v1043, v1004, v1044);
    *(int*)(8 + (char*)(v1004)) += (int)1;
    return (__int64)(v1044);
}
}   // namespace ns_Indenter_right

// @f4 0x141aa8fd0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_char_hkContainerDebugAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerDebugAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerDebugAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141aa8fd0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_char_hkContainerDebugAllocator_setSize

// @f4 0x141aa9030  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkMonitorStreamAnalyzer_Node_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141aa9030
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkMonitorStreamAnalyzer_Node_hkContainerHeapAllocator_setSize

// @f4 0x141aa9090  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkMonitorStream_TimerCommand_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141aa9090
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkMonitorStream_TimerCommand_hkContainerHeapAllocator_setSize
