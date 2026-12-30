// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "hknpSolverInfo.h"
#include <intrin.h>
#include "hknpCollisionTypes.h"
#include "types/hkTaskGraph.h"
#include "types/hkTask.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"

// @f4 0x1418f9e00  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.cpp:37
namespace ns_hknpNarrowPhaseTask_init {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream thread-local slot
extern const char str_lt[];    // end-of-list timer command

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;

        __forceinline void setTime() { m_time0 = hkUint32(__rdtsc()); }
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static __forceinline hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    __forceinline bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

namespace hkAlgorithm
{
    template <typename T>
    struct less
    {
        __forceinline bool operator()(const T& a, const T& b) const { return a < b; }
    };

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    inline void quickSort(T* pArr, int numElements, L cmpLess)
    {
        if (numElements > 1)
        {
            quickSortRecursive(pArr, 0, numElements - 1, cmpLess);
        }
    }

    template <typename T>
    inline void quickSort(T* pArr, int numElements)
    {
        quickSort(pArr, numElements, less<T>());
    }
}

struct hkBlockStreamBase
{
    struct Range
    {
        Range() { m_numElements = 0; }
        __forceinline void setEmpty() { m_startBlock = 0; m_numElements = 0; }

        void* m_startBlock;
        hkUint16 m_startBlockNumElements;
        hkUint16 m_startByteOffset;
        int m_numElements;
    };
};

template <typename T>
struct hknpGrid
{
    hkArray<T> m_entries;
};

template <typename T>
struct hknpGridEntries
{
    __forceinline void operator=(const hknpGrid<T>* grid) { if (grid) { m_entries = grid->m_entries.begin(); } }

    const T* m_entries;
};

struct hknpCollisionCacheStream
{
    hkUint64 unk000;
    hkUint64 unk008;
    hkUint64 unk010;
    hkUint64 unk018;
    hkUint64 unk020;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0a0;
    hkUint64 unk0a8;
    hkUint64 unk0b0;
    hkUint64 unk0b8;
    hkUint64 unk0c0;
    hkUint64 unk0c8;
    hkUint64 unk0d0;
    hkUint64 unk0d8;
    hkUint64 unk0e0;
    hkUint64 unk0e8;
    hkUint64 unk0f0;
    hkUint64 unk0f8;
};

class hknpCollisionCacheManager
{
public:
    hknpCollisionCacheStream m_cacheStream;
    hknpCollisionCacheStream m_childCacheStream;
    hknpCollisionCacheStream m_mergeCacheStream;
    hknpCollisionCacheStream m_mergeChildCacheStream;
    hknpCollisionCacheStream m_newCacheStream;
    hknpCollisionCacheStream m_newChildCacheStream;
    hknpCollisionCacheStream m_inactiveCacheStream;
    hknpCollisionCacheStream m_inactiveChildCacheStream;
    hknpCollisionCacheStream m_newUserCacheStream;
    hknpCollisionCacheStream m_newUserChildCacheStream;
    hknpCollisionCacheStream m_crossGridCacheStream;
    hknpCollisionCacheStream m_crossGridChildCacheStream;
    hkArray<hkUint64> m_forcedNewBodyPairs;
    hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_inactiveCacheGrid;
};

class hknpSpaceSplitter
{
public:
    void* m_vtable;
    hkUint64 m_memSizeAndRefCount;
    int m_type;
    int m_spaceSplitterFlags;
    int m_unused;
    int m_numCells;
    int m_numLinks;
};

class hkBlockStreamAllocator;
class hknpSolverData;
struct hkIntSpaceUtil
{
    hkUint64 unk000;
    hkUint64 unk008;
    hkUint64 unk010;
    hkUint64 unk018;
    hkUint64 unk020;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
};

struct hknpLastFrameContactData
{
    hkUint64 unk000;
    hkUint64 unk008;
    hkUint64 unk010;
    hkUint64 unk018;
    hkUint64 unk020;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0a0;
    hkUint64 unk0a8;
    hkUint64 unk0b0;
    hkUint64 unk0b8;
    hkUint64 unk0c0;
    hkUint64 unk0c8;
    hkUint64 unk0d0;
    hkUint64 unk0d8;
    hkUint64 unk0e0;
    hkUint64 unk0e8;
    hkUint64 unk0f0;
    hkUint64 unk0f8;
};

class hkThreadLocalBlockStreamAllocator
{
public:
    void* m_vtable;
    hkBlockStreamAllocator* m_blockStreamAllocator;
};

struct hknpBodyManager
{
    hknpWorld* m_world;
    void* m_bodyIdToCellIndexMap;
    hkArray<hknpBody> m_bodies;
};

struct hknpMotionManager
{
    hknpBodyManager* m_world;
    hkArray<hknpMotion> m_motions;
};

class hknpBroadPhase;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpWorld
{
public:
    void* m_vtable;
    hkUint64 m_memSizeAndRefCount;
    hknpBodyManager m_bodyManager;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0a0;
    hkUint64 unk0a8;
    hkUint64 unk0b0;
    hkUint64 unk0b8;
    hkUint64 unk0c0;
    hkUint64 unk0c8;
    hkUint64 unk0d0;
    hknpMotionManager m_motionManager;
    hkUint64 unk0f0;
    hkUint64 unk0f8;
    hkUint64 unk100;
    hkUint64 unk108;
    hkUint64 unk110;
    hkUint64 unk118;
    hkUint64 unk120;
    hkUint64 unk128;
    hkUint64 unk130;
    hkUint64 unk138;
    hkUint64 unk140;
    hkUint64 unk148;
    hkUint64 unk150;
    hkUint64 unk158;
    hkUint64 unk160;
    hkUint64 unk168;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hknpLastFrameContactData m_lastFrameContactData;
    hkUint64 unk310;
    hkUint64 unk318;
    hkUint64 unk320;
    hkUint64 unk328;
    hknpSolverInfo m_solverInfo;
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    const hknpBodyQuality* m_qualities;
    hkUint32 m_numQualities;
    const hknpMaterial* m_materials;
    hkUint32 m_numMaterials;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0a0;
    hkUint64 unk0a8;
    hkUint64 unk0b0;
    hkUint64 unk0b8;
    hkUint64 unk0c0;
    hkUint64 unk0c8;
    hkUint64 unk0d0;
    hkUint64 unk0d8;
    hkUint64 unk0e0;
    hkUint64 unk0e8;
    hkUint64 unk0f0;
    hkUint64 unk0f8;
    hkUint64 unk100;
    hkUint64 unk108;
    hkUint64 unk110;
    hkUint64 unk118;
    hkUint64 unk120;
    hkUint64 unk128;
    hkUint64 unk130;
    hkUint64 unk138;
    hkUint64 unk140;
    hkUint64 unk148;
    hkUint64 unk150;
    hkUint64 unk158;
    hkUint64 unk160;
    hkUint64 unk168;
    hkUint64 unk170;
    hkUint64 unk178;
    hkUint64 unk180;
    hkUint64 unk188;
    hkUint64 unk190;
    hkUint64 unk198;
    hkUint64 unk1a0;
    hkUint64 unk1a8;
    hkUint64 unk1b0;
    hkUint64 unk1b8;
    hkUint64 unk1c0;
    hkUint64 unk1c8;
    hkUint64 unk1d0;
    hkUint64 unk1d8;
    hkUint64 unk1e0;
    hkUint64 unk1e8;
    hkUint64 unk1f0;
    hkUint64 unk1f8;
    hkUint64 unk200;
    hkUint64 unk208;
    hkUint64 unk210;
    hkUint64 unk218;
    hkUint64 unk220;
    hkUint64 unk228;
    hkUint64 unk230;
    hkUint64 unk238;
    hkUint64 unk240;
    hkUint64 unk248;
    hkUint64 unk250;
    hkUint64 unk258;
    hkUint64 unk260;
    hkUint64 unk268;
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
};

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();

    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
};

class hknpSolverInfo;
struct hknpNarrowPhaseData
{
    const void* m_lastFrameContactData;
    hknpSpaceSplitter* m_spaceSplitter;
    void* m_collisionDispatcher;
    const void* m_solverInfo;
    hkSimdFloat32 m_collisionTolerance;
    hknpBody* m_bodies;
    hknpMotion* m_motions;
    const hkIntSpaceUtil* m_intSpaceUtil;
    hknpCollisionCacheStream* m_modifierManager;
    hknpCollisionCacheStream* m_eventDispatcher;
    hknpCollisionCacheStream* m_shapeTagCodec;
    hknpCollisionCacheStream* m_collisionFilter;
    int m_cellIndexForNewCaches;
    int m_cellIndexForMergedCaches;
    const hknpBodyQuality* m_qualities;
    hkUint32 m_numQualities;
    const hknpMaterial* m_materials;
    hkUint32 m_numMaterials;
    hkBlockStreamAllocator* m_heapAllocator;
    hkBlockStreamAllocator* m_tempAllocator;
    hknpSimulationContext* m_simulationContext;
    void* m_userData;
};


class hknpNarrowPhaseTask : public hkTask
{
public:
    enum InputType
    {
        INPUT_NEW_PAIRS,
        INPUT_EXISTING_PAIRS,
    };

    struct ExistingPairsSubTask
    {
        hkBlockStreamBase::Range m_range;
        int m_cost;
        hkUint8 m_linkIndex;
        hkUint8 m_cellIndex;
        hkUint16 unk16;
        hkUint64 unk18;

        __forceinline bool operator<(const ExistingPairsSubTask& other) const { return m_cost > other.m_cost; }
    };

    struct NewPairSubTask
    {
        hkUint64 unk00;
        hkUint64 unk08;
    };

    struct ThreadOutput
    {
        ThreadOutput();
        ~ThreadOutput();

        hkUint64 unk000;
        hkUint64 unk008;
        hkUint64 unk010;
        hkUint64 unk018;
        hkUint64 unk020;
        hkUint64 unk028;
        hkUint64 unk030;
        hkUint64 unk038;
        hkUint64 unk040;
        hkUint64 unk048;
        hkUint64 unk050;
        hkUint64 unk058;
        hkUint64 unk060;
        hkUint64 unk068;
        hkUint64 unk070;
        hkUint64 unk078;
        hkUint64 unk080;
        hkUint64 unk088;
        hkUint64 unk090;
        hkUint64 unk098;
        hkUint64 unk0a0;
        hkUint64 unk0a8;
        hkUint64 unk0b0;
        hkUint64 unk0b8;
        hkUint64 unk0c0;
        hkUint64 unk0c8;
        hkUint64 unk0d0;
        hkUint64 unk0d8;
        hkUint64 unk0e0;
        hkUint64 unk0e8;
        hkUint64 unk0f0;
        hkUint64 unk0f8;
        hkUint64 unk100;
        hkUint64 unk108;
        hkUint64 unk110;
        hkUint64 unk118;
        hkUint64 unk120;
        hkUint64 unk128;
        hkUint64 unk130;
        hkUint64 unk138;
        hkUint64 unk140;
        hkUint64 unk148;
        hkUint64 unk150;
        hkUint64 unk158;
        hkUint64 unk160;
        hkUint64 unk168;
        hkUint64 unk170;
        hkUint64 unk178;
        hkUint64 unk180;
        hkUint64 unk188;
        hkUint64 unk190;
        hkUint64 unk198;
        hkUint64 unk1a0;
        hkUint64 unk1a8;
        hkUint64 unk1b0;
        hkUint64 unk1b8;
        hkUint64 unk1c0;
        hkUint64 unk1c8;
        hkUint64 unk1d0;
        hkUint64 unk1d8;
        hkUint64 unk1e0;
        hkUint64 unk1e8;
        hkUint64 unk1f0;
        hkUint64 unk1f8;
        hkUint64 unk200;
        hkUint64 unk208;
        hkUint64 unk210;
        hkUint64 unk218;
        hkUint64 unk220;
        hkUint64 unk228;
        hkUint64 unk230;
        hkUint64 unk238;
        hkUint64 unk240;
        hkUint64 unk248;
        hkUint64 unk250;
        hkUint64 unk258;
        hkUint64 unk260;
        hkUint64 unk268;
        hkUint64 unk270;
        hkUint64 unk278;
        hkUint64 unk280;
        hkUint64 unk288;
        hkUint64 unk290;
        hkUint64 unk298;
        hkUint64 unk2a0;
        hkUint64 unk2a8;
        hkUint64 unk2b0;
        hkUint64 unk2b8;
        hkUint64 unk2c0;
        hkUint64 unk2c8;
        hkUint64 unk2d0;
        hkUint64 unk2d8;
        hkUint64 unk2e0;
        hkUint64 unk2e8;
        hkUint64 unk2f0;
        hkUint64 unk2f8;
        hkUint64 unk300;
        hkUint64 unk308;
        hkUint64 unk310;
        hkUint64 unk318;
        hkUint64 unk320;
        hkUint64 unk328;
        hkUint64 unk330;
        hkUint64 unk338;
        hkUint64 unk340;
        hkUint64 unk348;
        hkUint64 unk350;
        hkUint64 unk358;
        hkUint64 unk360;
        hkUint64 unk368;
        hkUint64 unk370;
        hkUint64 unk378;
        hkUint64 unk380;
        hkUint64 unk388;
        hkUint64 unk390;
        hkUint64 unk398;
        hkUint64 unk3a0;
        hkUint64 unk3a8;
        hkUint64 unk3b0;
        hkUint64 unk3b8;
        hkUint64 unk3c0;
        hkUint64 unk3c8;
        hkUint64 unk3d0;
        hkUint64 unk3d8;
        hkUint64 unk3e0;
        hkUint64 unk3e8;
        hkUint64 unk3f0;
        hkUint64 unk3f8;
        hkUint64 unk400;
        hkUint64 unk408;
        hkUint64 unk410;
        hkUint64 unk418;
        hkUint64 unk420;
        hkUint64 unk428;
        hkUint64 unk430;
        hkUint64 unk438;
        hkUint64 unk440;
        hkUint64 unk448;
        hkUint64 unk450;
        hkUint64 unk458;
        hkUint64 unk460;
        hkUint64 unk468;
        hkUint64 unk470;
        hkUint64 unk478;
        hkUint64 unk480;
        hkUint64 unk488;
        hkUint64 unk490;
        hkUint64 unk498;
        hkUint64 unk4a0;
        hkUint64 unk4a8;
        hkUint64 unk4b0;
        hkUint64 unk4b8;
        hkUint64 unk4c0;
        hkUint64 unk4c8;
        hkUint64 unk4d0;
        hkUint64 unk4d8;
        hkUint64 unk4e0;
        hkUint64 unk4e8;
        hkUint64 unk4f0;
        hkUint64 unk4f8;
        hkUint64 unk500;
        hkUint64 unk508;
        hkUint64 unk510;
        hkUint64 unk518;
        hkUint64 unk520;
        hkUint64 unk528;
        hkUint64 unk530;
        hkUint64 unk538;
        hkUint64 unk540;
        hkUint64 unk548;
        hkUint64 unk550;
        hkUint64 unk558;
        hkUint64 unk560;
        hkUint64 unk568;
        hkUint64 unk570;
        hkUint64 unk578;
        hkUint64 unk580;
        hkUint64 unk588;
        hkUint64 unk590;
        hkUint64 unk598;
        hkUint64 unk5a0;
        hkUint64 unk5a8;
        hkUint64 unk5b0;
        hkUint64 unk5b8;
        hkUint64 unk5c0;
        hkUint64 unk5c8;
        hkUint64 unk5d0;
        hkUint64 unk5d8;
        hkUint64 unk5e0;
        hkUint64 unk5e8;
        hkUint64 unk5f0;
        hkUint64 unk5f8;
        hkUint64 unk600;
        hkUint64 unk608;
        hkUint64 unk610;
        hkUint64 unk618;
        hkUint64 unk620;
        hkUint64 unk628;
        hkUint64 unk630;
        hkUint64 unk638;
        hkUint64 unk640;
        hkUint64 unk648;
        hkUint64 unk650;
        hkUint64 unk658;
        hkUint64 unk660;
        hkUint64 unk668;
        hkUint64 unk670;
        hkUint64 unk678;
        hkUint64 unk680;
        hkUint64 unk688;
        hkUint64 unk690;
        hkUint64 unk698;
        hkUint64 unk6a0;
        hkUint64 unk6a8;
        hkUint64 unk6b0;
        hkUint64 unk6b8;
        hkUint64 unk6c0;
        hkUint64 unk6c8;
        hkUint64 unk6d0;
        hkUint64 unk6d8;
        hkUint64 unk6e0;
        hkUint64 unk6e8;
        hkUint64 unk6f0;
        hkUint64 unk6f8;
        hkUint64 unk700;
        hkUint64 unk708;
    };

    void init(hknpSimulationContext& simulationContext, hknpSolverData* solverData, hknpCollisionCacheManager& cacheManager, bool processPpuCaches);

    hknpNarrowPhaseData m_sharedData;
    InputType m_inputType;
    hkArray<ExistingPairsSubTask> m_existingPairsSubTasks;
    hkArray<NewPairSubTask> m_newPairSubTasks;
    hkPadSpu<hkUint32> m_currentSubTaskIndex;
    hkPadSpu<hkUint32*> m_currentSubTaskIndexPpu;
    hkArray<ThreadOutput> m_threadOutputs;
    hkPadSpu<hknpSolverData*> m_solverData;
    hkPadSpu<hknpCollisionCacheStream*> m_cacheStreamIn;
    hkPadSpu<hknpCollisionCacheStream*> m_childCacheStreamIn;
    hkUint8 m_firstThread;
    hkBool m_runOnPpu;
    hkBool m_waitForCacheDeactivation;
    hknpGridEntries<hkBlockStreamBase::Range> m_cacheGridIn;
    hknpGridEntries<hkBlockStreamBase::Range> m_cacheGridIn2;
    hkPadSpu<hknpCollisionCacheStream*> m_cacheStreamIn2;
    hkPadSpu<hknpCollisionCacheStream*> m_childCacheStreamIn2;
    hknpGridEntries<hkBlockStreamBase::Range> m_cacheGridOut;
    hknpGridEntries<hkBlockStreamBase::Range> m_inactiveCacheGridOut;
};

// src: PC_PDB_2019 0x1418f9e00
// hkAlgorithm::quickSortRecursive<ExistingPairsSubTask, less<ExistingPairsSubTask> >
void hkAlgorithm_quickSortRecursive_hknpNarrowPhaseTask(hknpNarrowPhaseTask::ExistingPairsSubTask* pArr, int d, int h, hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask> cmpLess);
namespace hkAlgorithm {
template <>
inline void quickSortRecursive(hknpNarrowPhaseTask::ExistingPairsSubTask* pArr, int d, int h, less<hknpNarrowPhaseTask::ExistingPairsSubTask> cmpLess)
{
    hkAlgorithm_quickSortRecursive_hknpNarrowPhaseTask(pArr, d, h, cmpLess);
}
}

void hknpNarrowPhaseTask::init(hknpSimulationContext& simulationContext, hknpSolverData* solverData, hknpCollisionCacheManager& cacheManager, bool processPpuCaches)
{
    hkMonitorStream& timerStream = hkMonitorStream::getInstance();
    if (timerStream.memoryAvailable())
    {
        hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = "LtInitNarrowPhaseTask";
        h->m_nameOfFirstSplit = "StInit";
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    m_solverData = solverData;
    m_runOnPpu = processPpuCaches;
    m_currentSubTaskIndex = 0;
    m_currentSubTaskIndexPpu = &m_currentSubTaskIndex.ref();
    m_waitForCacheDeactivation = false;

    if (m_inputType == INPUT_EXISTING_PAIRS)
    {
        m_cacheStreamIn = &cacheManager.m_cacheStream;
        m_childCacheStreamIn = &cacheManager.m_childCacheStream;
        m_cacheStreamIn2 = &cacheManager.m_mergeCacheStream;
        m_childCacheStreamIn2 = &cacheManager.m_mergeChildCacheStream;
    }
    else
    {
        m_cacheStreamIn2 = 0;
        m_childCacheStreamIn2 = 0;
        m_cacheStreamIn = &cacheManager.m_newCacheStream;
        m_childCacheStreamIn = &cacheManager.m_newChildCacheStream;
    }

    {
        const hknpSimulationThreadContext* __restrict tlp = simulationContext.getThreadContext();
        const hknpSimulationThreadContext& tl = *tlp;
        hknpWorld* world = tl.m_world;
        m_sharedData.m_spaceSplitter = world->m_spaceSplitter;
        m_sharedData.m_heapAllocator = tl.m_heapAllocator->m_blockStreamAllocator;
        m_sharedData.m_tempAllocator = tl.m_tempAllocator->m_blockStreamAllocator;
        m_sharedData.m_simulationContext = &simulationContext;
        m_sharedData.m_solverInfo = &world->m_solverInfo;
        m_sharedData.m_collisionTolerance = world->m_collisionTolerance;
        m_sharedData.m_lastFrameContactData = world->m_contactCachingEnabled ? &world->m_lastFrameContactData : 0;
        m_sharedData.m_bodies = world->m_bodyManager.m_bodies.begin();
        m_sharedData.m_motions = world->m_motionManager.m_motions.begin();
        m_sharedData.m_qualities = tl.m_qualities;
        m_sharedData.m_numQualities = tl.m_numQualities;
        m_sharedData.m_materials = tl.m_materials;
        m_sharedData.m_numMaterials = tl.m_numMaterials;
        m_sharedData.m_intSpaceUtil = &world->m_intSpaceUtil;
        const hkUint32 cellIndex = (m_inputType == INPUT_EXISTING_PAIRS) ? hkUint32(-1) : 0;
        m_sharedData.m_cellIndexForNewCaches = cellIndex;
        m_sharedData.m_cellIndexForMergedCaches = cellIndex;
    }

    const int numThreads = simulationContext.m_numCpuThreads;
    m_firstThread = 0;
    m_threadOutputs.setSize(numThreads);

    if (m_inputType == INPUT_EXISTING_PAIRS)
    {
        if (timerStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream.getEnd());
            h->m_commandAndMonitor = "StCreateSubTasks";
            h->setTime();
            timerStream.setEnd(reinterpret_cast<char*>(h + 1));
        }

        const hknpSimulationThreadContext& tl = *simulationContext.getThreadContext();
        const hknpSpaceSplitter* splitter = tl.m_world->m_spaceSplitter;
        hknpGrid<hkBlockStreamBase::Range>* mergeCacheGrid = &cacheManager.m_mergeCacheGrid;
        hknpGrid<hkBlockStreamBase::Range>* cacheGrid = &cacheManager.m_cacheGrid;
        hknpGrid<hkBlockStreamBase::Range>* inactiveCacheGrid = &cacheManager.m_inactiveCacheGrid;
        const int numLinks = splitter->m_numLinks;

        inactiveCacheGrid->m_entries.setSize(numLinks);
        for (int i = 0; i < inactiveCacheGrid->m_entries.getSize(); i++)
        {
            inactiveCacheGrid->m_entries[i].setEmpty();
        }
        // Q14: a one-pass block around the grid hand-over keeps the loop's reload order of the two input grids
        for (int pass = 0; pass < 1; pass++)
        {
        m_inactiveCacheGridOut = inactiveCacheGrid;
        m_cacheGridIn = cacheGrid;
        m_cacheGridOut = cacheGrid;
        m_cacheGridIn2 = mergeCacheGrid;

        }
        m_existingPairsSubTasks.reserve(numLinks);
        for (int cellA = 0; cellA < splitter->m_numCells; cellA++)
        {
            for (int cellB = cellA; cellB < splitter->m_numCells; cellB++)
            {
                const int linkIndex = cellA + ((hkInt16(cellB + 1) * hkInt16(cellB)) >> 1);
                const int numCaches = m_cacheGridIn.m_entries[linkIndex].m_numElements + m_cacheGridIn2.m_entries[linkIndex].m_numElements;
                if (numCaches > 0)
                {
                    ExistingPairsSubTask& subTask = *m_existingPairsSubTasks.expandByUnchecked(1);
                    hkUint8* pLink = &subTask.m_linkIndex;
                    *pLink = hkUint8(linkIndex);
                    subTask.m_cellIndex = (cellA == cellB) ? hkUint8(cellA) : hkUint8(0xff);
                    subTask.m_cost = numCaches * 10;
                }
            }
        }
        hkAlgorithm::quickSort(m_existingPairsSubTasks.begin(), m_existingPairsSubTasks.getSize());
    }

    if (timerStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = str_lt;
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}
}   // namespace ns_hknpNarrowPhaseTask_init

// @f4 0x1418fa350  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.cpp:412
#pragma push_macro("HK_TIMER_CMD")
namespace ns_hknpNarrowPhaseTask_process {
extern unsigned long hkThreadNumber;   // hkThreadNumber thread-local slot
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream thread-local slot
extern const char str_Et[];    // timer end command
extern const char str_lt[];    // timer end-of-list command
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        uint32_t m_time0;

        __forceinline void setTime() { m_time0 = static_cast<uint32_t>(__rdtsc()); }
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static __forceinline hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    __forceinline bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }

    __forceinline void timerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = name;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hknpSolverData;
class hknpCollideTimers;
class hknpCollisionCacheStream;
struct hknpCsContactJacInjector;

namespace hkBlockStreamBase {
    struct Block;

    class Stream {
    public:
        void* m_allocator;
        int m_numTotalElements;
        uint8_t pad[0xf0];
    };

    class Writer {
    public:
        __forceinline Writer() : m_blockStream(0) {}
        void finalize();

        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        uint8_t m_finalized;
        uint8_t pad[3];
        int m_accessSize;

        __forceinline void* reserve(int numBytes) {
            if (m_currentByteLocation + numBytes <= BLOCK_DATA_SIZE) {
                return reinterpret_cast<uint8_t*>(m_currentBlock) + BLOCK_HEADER_SIZE + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

        __forceinline void advance(int numBytes) {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

        enum { BLOCK_HEADER_SIZE = 0x20, BLOCK_DATA_SIZE = 0xfe0 };

    protected:
        void* allocateAndAccessNewBlock();
    };

    class __declspec(align(16)) Range {
    public:
        Range() : m_numElements(0) {}

        __forceinline void setStartPoint(const Writer* writer) {
            Block* block = writer->m_currentBlock;
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int total = writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems;
            m_numElements = -total;
            m_startBlock = block;
            m_startByteLocation = byteLoc;
            m_startBlockNumElements = blockNumElems;
        }

        __forceinline void setStartPointForCollide(const Writer* __restrict writer) {
            Block* block = writer->m_currentBlock;
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = block;
            m_startByteLocation = byteLoc;
            m_startBlockNumElements = blockNumElems;
            m_numElements = numElements;
        }

        __forceinline void setStartPointAfterCollide(const Writer* __restrict writer) {
            Block* block = writer->m_currentBlock;
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = block;
            m_startByteLocation = byteLoc;
            m_startBlockNumElements = blockNumElems;
            m_numElements = numElements;
        }

        void setEndPoint(const Writer* __restrict writer);

        Block* m_startBlock;
        uint16_t m_startByteLocation;
        uint16_t m_startBlockNumElements;
        int m_numElements;
    };

    class __declspec(align(16)) LinkedRange : public Range {
    public:
        LinkedRange() : m_next(0) {}
        LinkedRange* m_next;
        void* m_pad;
    };

    class Reader {
    public:
        uint8_t pad0[8];
        Block* m_currentBlock;
        uint8_t pad1[8];
    };

    class Consumer : public Reader {
    public:
        void setToRange(
            hkThreadLocalBlockStreamAllocator* allocator,
            Stream* blockStream,
            Stream* blockStreamPpu,
            const Range* range);

        Stream* m_blockStream;
        int m_numElementsToFreeInThisBlock;
        int pad;
        hkThreadLocalBlockStreamAllocator* m_allocator;
    };
}

class hknpCollisionCacheConsumer : public hkBlockStreamBase::Consumer {
public:
};

class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer {
public:
};

class hknpCdPairWriter : public hkBlockStreamBase::Writer {
public:
};

class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
    __forceinline hknpCsContactJacWriter() { m_solveStateInfo.clear(); }

    struct SolveStateInfo {
        int totalBytes;
        int maxNumPoints;
        void clear() {
            totalBytes = 0;
            maxNumPoints = 0;
        }
    };
    SolveStateInfo m_solveStateInfo;
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
public:
    hknpCsJacRange() : m_solverId(0) {}
    uint8_t m_solverId;
    uint8_t pad[15];
};

class hknpCsJacAndTempsRange : public hknpCsJacRange {
public:
    hkBlockStreamBase::Range m_tempsRange;
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange {
public:
    hknpCsContactJacRange() {
        m_solveStateInfo.clear();
    }

    void setStartPoint(hknpCsContactJacWriter* writer) {
        hkBlockStreamBase::Range::setStartPoint(writer);
        writer->m_solveStateInfo.clear();
    }

    void setEndPoint(const hknpCsContactJacWriter* writer) {
        hkBlockStreamBase::Range::setEndPoint(writer);
        m_solveStateInfo = writer->m_solveStateInfo;
    }

    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};

class hknpSimulationThreadContext;
class hknpSimulationContext;
struct hknpNarrowPhaseWriters;

class hknpInternalCollideSharedData {
public:
    uint8_t pad0[0x48];
    hknpCollisionCacheStream* m_cacheStreamInPpu;
    hknpCollisionCacheStream* m_cacheStreamIn2Ppu;
    hknpCollisionCacheStream* m_childCacheStreamInPpu;
    hknpCollisionCacheStream* m_childCacheStreamIn2Ppu;
    uint8_t pad1[0x70 - 0x68];
};

class hknpNarrowPhaseData : public hknpInternalCollideSharedData {
public:
    uint8_t pad2[0xa0 - 0x70];
    hknpSimulationContext* m_simulationContext;
    void* m_userData;
};

class hknpCollideTimers {
public:
    uint8_t m_data[0x420];
};

class hknpSolverData {
public:
    struct ThreadData {
        uint8_t m_data[0x500];
    };

    uint8_t pad0[0x10];
    hknpCsContactJacRange* m_jacMovingGrid;
    uint8_t pad1[0x8];
    hknpCsContactJacRange* m_jacFixedGrid;
    uint8_t pad2[0x140 - 0x28];
    ThreadData* m_threadData;
};

class hknpNarrowPhaseTask {
public:
    enum InputType {
        INPUT_NEW_PAIRS,
        INPUT_EXISTING_PAIRS,
    };

    struct ExistingPairsSubTask {
        hkBlockStreamBase::Range m_range;
        int m_cost;
        uint8_t m_linkIndex;
        uint8_t m_cellIndex;
    };

    struct NewPairSubTask {
        hkBlockStreamBase::Range m_cacheRange;
        hknpCsContactJacRange m_jacobianRange;
        hkBlockStreamBase::LinkedRange m_commandRange;
    };

    struct ThreadOutput {
        void init(hknpSimulationThreadContext const& threadContext, InputType inputType);

        uint8_t m_data0[0x700];
        bool m_initialized;
        uint8_t m_data1[0x710 - 0x701];
    };

    virtual void process();

    uint8_t pad0[0x8];
    hknpNarrowPhaseData m_sharedData;
    InputType m_inputType;
    ExistingPairsSubTask* m_existingPairsSubTasks;
    int m_numExistingPairsSubTasks;
    int m_existingPairsSubTasksCapacity;
    NewPairSubTask* m_newPairSubTasks;
    int m_numNewPairSubTasks;
    int m_newPairSubTasksCapacity;
    unsigned int m_currentSubTaskIndex;
    unsigned int* m_currentSubTaskIndexPpu;
    ThreadOutput* m_threadOutputs;
    int m_numThreadOutputs;
    int m_threadOutputsCapacity;
    hknpSolverData* m_solverData;
    hknpCollisionCacheStream* m_cacheStreamIn;
    hknpCollisionCacheStream* m_childCacheStreamIn;
    uint8_t m_firstThread;
    bool m_runOnPpu;
    bool m_waitForCacheDeactivation;
    hkBlockStreamBase::Range* m_cacheGridIn;
    hkBlockStreamBase::Range* m_cacheGridIn2;
    hknpCollisionCacheStream* m_cacheStreamIn2;
    hknpCollisionCacheStream* m_childCacheStreamIn2;
    hkBlockStreamBase::Range* m_cacheGridOut;
    hkBlockStreamBase::Range* m_inactiveCacheGridOut;

protected:
    __forceinline void processExistingPairsSubTask(
        hknpSimulationThreadContext const& threadContext,
        hknpInternalCollideSharedData const& sharedData,
        hknpSolverData* solverData,
        unsigned int taskIdx,
        hknpNarrowPhaseWriters& writers,
        hknpCollideTimers* collideTimers);

    __forceinline void processNewPairSubTask(
        hknpSimulationThreadContext const& threadContext,
        hknpInternalCollideSharedData const& sharedData,
        hknpSolverData* __restrict solverData,
        unsigned int taskIdx,
        hknpNarrowPhaseWriters& writers,
        hknpCollideTimers* collideTimers);
};

struct hknpNarrowPhaseWriters {
    hknpCollisionCacheWriter m_cacheWriter;
    hknpCollisionCacheWriter m_childCacheWriter;
    hknpCollisionCacheWriter m_inactiveCacheWriter;
    hknpCollisionCacheWriter m_inactiveChildCacheWriter;
    hknpCsContactJacWriter m_movingJacobianWriter;
    hknpCsContactJacWriter m_fixedJacobianWriter;
    hknpCdPairWriter m_activePairWriter;
    hknpCollisionCacheWriter m_crossGridCacheWriter;
    hknpCollisionCacheWriter m_crossGridChildCacheWriter;
    hknpCsContactJacWriter m_crossGridJacobianWriter;

    __forceinline void finalize() {
        if (m_crossGridCacheWriter.m_blockStream) {
            m_crossGridCacheWriter.finalize();
            m_crossGridChildCacheWriter.finalize();
            m_crossGridJacobianWriter.finalize();
        }
        m_cacheWriter.finalize();
        m_childCacheWriter.finalize();
        m_inactiveCacheWriter.finalize();
        m_inactiveChildCacheWriter.finalize();
        m_movingJacobianWriter.finalize();
        m_fixedJacobianWriter.finalize();
        m_activePairWriter.finalize();
    }

protected:
    friend class hknpNarrowPhaseTask;
    void init(hknpSimulationThreadContext const& threadContext, hknpSolverData::ThreadData* __restrict threadData,
        hknpNarrowPhaseTask::ThreadOutput& threadOutput, hknpNarrowPhaseTask::InputType inputType);
};

class hknpConstraintSolver {
public:
    virtual void pad0() = 0;
    virtual void pad1() = 0;
    virtual void pad2() = 0;
    virtual void pad3() = 0;
    virtual void pad4() = 0;
    virtual void pad5() = 0;
    virtual void pad6() = 0;
    virtual void pad7() = 0;
    virtual void pad8() = 0;
    virtual void setupJacobianInjectors(hknpCsContactJacInjector* const* injectors, hknpCsContactJacWriter* const* writers, int numWriters) = 0;
    virtual void finalizeJacobians(hknpCsContactJacInjector* const* injectors, int numInjectors) = 0;
};

class hknpModifierManager {
public:
    uint8_t pad[0x568];
    hknpConstraintSolver* m_constraintSolvers[8];
};

class hkBlockStreamCommandWriter {
public:
    uint8_t pad[0x10];
    hkBlockStreamBase::Writer m_writer;
};

template <typename T>
__forceinline void addRange(hkBlockStreamBase::Writer& writer, T& head, const T& range) {
    if (head.m_numElements == 0) {
        head = range;
    } else {
        T* entry = static_cast<T*>(writer.reserve(sizeof(T)));
        *entry = range;
        if (head.m_numElements == 0) {
            head = *entry;
        } else {
            entry->m_next = head.m_next;
            head.m_next = entry;
        }
        writer.advance(sizeof(T));
    }
}

class hknpCommandGrid {
public:
    hkBlockStreamBase::LinkedRange* m_entries;
};

class hknpSimulationThreadContext {
public:
    uint8_t pad0[0x30];
    hknpModifierManager* m_modifierManager;
    uint8_t pad1[0x240];
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    uint8_t pad2[0x8];
    mutable hknpCsContactJacInjector* m_jacInjectors[3];
    uint8_t pad3[0x100];
    hkBlockStreamCommandWriter* m_commandWriter;
    hknpCommandGrid* m_commandGrid;
    mutable hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
    uint8_t pad4[0x3e0 - 0x3d0];
};

class hknpSimulationContext {
public:
    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[12];
};

class hknpCollidePipeline {
public:
    static void mergeAndCollide2Streams(
        const hknpSimulationThreadContext& threadContext,
        const hknpInternalCollideSharedData& sharedData,
        int flags,
        hknpCollisionCacheConsumer& cacheConsumer,
        hknpCollisionCacheStream& childCacheStreamIn,
        hknpCollisionCacheStream* childCacheStreamInPpu,
        hknpCollisionCacheConsumer* cacheConsumer2,
        hknpCollisionCacheStream* cacheStream2,
        hknpCollisionCacheStream* childCacheStream2,
        hknpCollisionCacheWriter& cacheWriter,
        hknpCollisionCacheWriter& childCacheWriter,
        hknpCollisionCacheWriter* inactiveCacheWriter,
        hknpCollisionCacheWriter* inactiveChildCacheWriter,
        hknpCollisionCacheWriter* crossGridCacheWriter,
        hknpCollisionCacheWriter* crossGridChildCacheWriter,
        hknpCdPairWriter& activePairWriter,
        hknpCsContactJacInjector* __restrict movingInjector,
        hknpCsContactJacInjector* __restrict fixedInjector,
        hknpCsContactJacInjector* __restrict crossGridInjector,
        hknpCollideTimers* __restrict collideTimers);
};

__forceinline void hknpNarrowPhaseTask::processExistingPairsSubTask(
    hknpSimulationThreadContext const& threadContext,
    hknpInternalCollideSharedData const& sharedData,
    hknpSolverData* solverData,
    unsigned int taskIdx,
    hknpNarrowPhaseWriters& writers,
    hknpCollideTimers* collideTimers)
{
    ExistingPairsSubTask* __restrict subTask = &m_existingPairsSubTasks[static_cast<int>(taskIdx)];

    const int cellIndex = subTask->m_cellIndex;
    const int linkIndex = subTask->m_linkIndex;

    hknpCsContactJacRange movingJacobianRangeOut;
    movingJacobianRangeOut.setStartPoint(&writers.m_movingJacobianWriter);

    hknpCsContactJacRange fixedJacobianRangeOut;
    fixedJacobianRangeOut.setStartPoint(&writers.m_fixedJacobianWriter);

    subTask->m_range.setStartPointForCollide(&writers.m_crossGridJacobianWriter);

    hknpCollisionCacheConsumer cacheConsumer;
    cacheConsumer.setToRange(
        threadContext.m_heapAllocator,
        reinterpret_cast<hkBlockStreamBase::Stream*>(m_cacheStreamIn),
        reinterpret_cast<hkBlockStreamBase::Stream*>(sharedData.m_cacheStreamInPpu),
        &m_cacheGridIn[linkIndex]);

    hknpCollisionCacheConsumer cacheConsumer2;
    if (m_cacheGridIn2) {
        cacheConsumer2.setToRange(
            threadContext.m_heapAllocator,
            reinterpret_cast<hkBlockStreamBase::Stream*>(m_cacheStreamIn2),
            reinterpret_cast<hkBlockStreamBase::Stream*>(sharedData.m_cacheStreamIn2Ppu),
            &m_cacheGridIn2[linkIndex]);
    } else {
        cacheConsumer2.m_currentBlock = 0;
    }

    hkBlockStreamBase::Range cacheRangeOut;
    hkBlockStreamBase::Range inactiveCacheRangeOut;
    cacheRangeOut.setStartPoint(&writers.m_cacheWriter);
    inactiveCacheRangeOut.setStartPoint(&writers.m_inactiveCacheWriter);

    threadContext.m_currentGridEntryRange.setStartPointForCollide(&threadContext.m_commandWriter->m_writer);

    hknpCollidePipeline::mergeAndCollide2Streams(
        threadContext,
        sharedData,
        linkIndex,
        cacheConsumer,
        *m_childCacheStreamIn,
        sharedData.m_childCacheStreamInPpu,
        &cacheConsumer2,
        m_childCacheStreamIn2,
        sharedData.m_childCacheStreamIn2Ppu,
        writers.m_cacheWriter,
        writers.m_childCacheWriter,
        &writers.m_inactiveCacheWriter,
        &writers.m_inactiveChildCacheWriter,
        &writers.m_crossGridCacheWriter,
        &writers.m_crossGridChildCacheWriter,
        writers.m_activePairWriter,
        threadContext.m_jacInjectors[0],
        threadContext.m_jacInjectors[1],
        threadContext.m_jacInjectors[2],
        collideTimers);

    threadContext.m_currentGridEntryRange.setEndPoint(&threadContext.m_commandWriter->m_writer);
    {
        hkBlockStreamBase::LinkedRange& commandRange = threadContext.m_currentGridEntryRange;
        hkBlockStreamBase::Writer& commandWriter = threadContext.m_commandWriter->m_writer;
        if (commandRange.m_numElements != 0) {
            addRange(commandWriter, threadContext.m_commandGrid->m_entries[linkIndex], commandRange);
        }
    }
    threadContext.m_currentGridEntryRange.setStartPointAfterCollide(&threadContext.m_commandWriter->m_writer);

    cacheRangeOut.setEndPoint(&writers.m_cacheWriter);
    inactiveCacheRangeOut.setEndPoint(&writers.m_inactiveCacheWriter);
    m_cacheGridOut[linkIndex] = cacheRangeOut;
    m_inactiveCacheGridOut[linkIndex] = inactiveCacheRangeOut;

    threadContext.m_modifierManager->m_constraintSolvers[0]->finalizeJacobians(threadContext.m_jacInjectors, 3);

    movingJacobianRangeOut.setEndPoint(&writers.m_movingJacobianWriter);
    fixedJacobianRangeOut.setEndPoint(&writers.m_fixedJacobianWriter);
    subTask->m_range.setEndPoint(&writers.m_crossGridJacobianWriter);

    if (movingJacobianRangeOut.m_numElements != 0) {
        addRange(writers.m_movingJacobianWriter, solverData->m_jacMovingGrid[linkIndex], movingJacobianRangeOut);
    }
    if (cellIndex != 0xff && fixedJacobianRangeOut.m_numElements != 0) {
        addRange(writers.m_fixedJacobianWriter, solverData->m_jacFixedGrid[cellIndex], fixedJacobianRangeOut);
    }
}

__forceinline void hknpNarrowPhaseTask::processNewPairSubTask(
    hknpSimulationThreadContext const& threadContext,
    hknpInternalCollideSharedData const& sharedData,
    hknpSolverData* __restrict solverData,
    unsigned int taskIdx,
    hknpNarrowPhaseWriters& writers,
    hknpCollideTimers* collideTimers)
{
    (void)solverData;

    NewPairSubTask* __restrict subTask = &m_newPairSubTasks[static_cast<int>(taskIdx)];

    hkBlockStreamBase::Range inactiveCacheRangeOut;
    inactiveCacheRangeOut.setStartPoint(&writers.m_inactiveCacheWriter);

    hknpCsContactJacRange movingJacobianRangeOut;
    movingJacobianRangeOut.setStartPoint(&writers.m_movingJacobianWriter);

    hknpCsContactJacRange fixedJacobianRangeOut;
    fixedJacobianRangeOut.setStartPoint(&writers.m_fixedJacobianWriter);

    hknpCollisionCacheConsumer cacheConsumer;
    cacheConsumer.setToRange(
        threadContext.m_heapAllocator,
        reinterpret_cast<hkBlockStreamBase::Stream*>(m_cacheStreamIn),
        reinterpret_cast<hkBlockStreamBase::Stream*>(sharedData.m_cacheStreamInPpu),
        &subTask->m_cacheRange);

    hknpCollisionCacheConsumer cacheConsumer2;
    cacheConsumer2.m_currentBlock = 0;

    threadContext.m_currentGridEntryRange.setStartPointForCollide(&threadContext.m_commandWriter->m_writer);

    hknpCollidePipeline::mergeAndCollide2Streams(
        threadContext,
        sharedData,
        0,
        cacheConsumer,
        *m_childCacheStreamIn,
        sharedData.m_childCacheStreamInPpu,
        &cacheConsumer2,
        0,
        0,
        writers.m_cacheWriter,
        writers.m_childCacheWriter,
        &writers.m_inactiveCacheWriter,
        &writers.m_inactiveChildCacheWriter,
        0,
        0,
        writers.m_activePairWriter,
        threadContext.m_jacInjectors[0],
        threadContext.m_jacInjectors[1],
        0,
        collideTimers);

    threadContext.m_currentGridEntryRange.setEndPoint(&threadContext.m_commandWriter->m_writer);
    subTask->m_commandRange = threadContext.m_currentGridEntryRange;
    threadContext.m_currentGridEntryRange.setStartPointAfterCollide(&threadContext.m_commandWriter->m_writer);

    threadContext.m_modifierManager->m_constraintSolvers[0]->finalizeJacobians(threadContext.m_jacInjectors, 2);

    movingJacobianRangeOut.setEndPoint(&writers.m_movingJacobianWriter);
    fixedJacobianRangeOut.setEndPoint(&writers.m_fixedJacobianWriter);

    if (movingJacobianRangeOut.m_numElements != 0) {
        subTask->m_jacobianRange = movingJacobianRangeOut;
    } else if (fixedJacobianRangeOut.m_numElements != 0) {
        subTask->m_jacobianRange = fixedJacobianRangeOut;
    } else {
        subTask->m_jacobianRange.m_startBlock = 0;
        subTask->m_jacobianRange.m_numElements = 0;
        subTask->m_jacobianRange.m_next = 0;
    }

    inactiveCacheRangeOut.setEndPoint(&writers.m_inactiveCacheWriter);
}


struct hknpWorkerTimers
{
    __forceinline hknpWorkerTimers(hkMonitorStream& stream, int threadIdx) : m_stream(stream), m_threadIdx(threadIdx)
    {
        if (m_threadIdx > 0)
        {
            m_stream.timerCommand("TtPhysics");
            m_stream.timerCommand("TtCollide");
        }
    }
    __forceinline ~hknpWorkerTimers()
    {
        if (m_threadIdx > 0)
        {
            m_stream.timerCommand(str_Et);
            m_stream.timerCommand(str_Et);
        }
    }
    hkMonitorStream& m_stream;
    int m_threadIdx;
};

#define HK_TIMER_CMD(NAME) { if (timerStream.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); timerStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

__forceinline int hkAtomicExchangeAdd(unsigned int* variable, int amount) { return _InterlockedExchangeAdd(reinterpret_cast<long*>(variable), amount); }

// src: PC_PDB_2019 0x1418fa350
void hknpNarrowPhaseTask::process()
{
    if (m_numThreadOutputs == 0 || m_waitForCacheDeactivation) {
        return;
    }

    const int threadIdx = static_cast<int>(reinterpret_cast<uintptr_t>(TlsGetValue(hkThreadNumber)));
    hkMonitorStream& timerStream = hkMonitorStream::getInstance();

    hknpWorkerTimers workerTimers(timerStream, threadIdx);

    if (timerStream.memoryAvailable()) {
        hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = "LtNarrowPhase";
        h->m_nameOfFirstSplit = "StInit";
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    hknpSimulationThreadContext& threadContext = m_sharedData.m_simulationContext->m_threadContexts[threadIdx];
    hknpSolverData::ThreadData* threadData = &m_solverData->m_threadData[threadIdx];

    ThreadOutput& threadOutput = m_threadOutputs[threadIdx - m_firstThread];
    if (!threadOutput.m_initialized) {
        threadOutput.init(threadContext, m_inputType);
    }

    hknpNarrowPhaseWriters writers;
    writers.init(threadContext, threadData, threadOutput, m_inputType);

    hknpCsContactJacWriter* jacobianWriters[3] = { &writers.m_movingJacobianWriter, &writers.m_fixedJacobianWriter, &writers.m_crossGridJacobianWriter };
    threadContext.m_modifierManager->m_constraintSolvers[0]->setupJacobianInjectors(
        threadContext.m_jacInjectors, jacobianWriters, m_inputType == INPUT_EXISTING_PAIRS ? 3 : 2);

    const int numSubTasks = m_inputType == INPUT_EXISTING_PAIRS ? m_numExistingPairsSubTasks : m_numNewPairSubTasks;
    hknpCollideTimers collideTimers;

    for (;;) {
        const int taskIdx = hkAtomicExchangeAdd(m_currentSubTaskIndexPpu, 1);
        if (taskIdx >= numSubTasks) {
            break;
        }

        HK_TIMER_CMD("StSubTask");

        if (m_inputType == INPUT_EXISTING_PAIRS) {
            processExistingPairsSubTask(threadContext, m_sharedData, m_solverData, taskIdx, writers, &collideTimers);
        } else {
            processNewPairSubTask(threadContext, m_sharedData, m_solverData, taskIdx, writers, &collideTimers);
        }
    }

    HK_TIMER_CMD("StFinalizeWriters");
    writers.finalize();
    HK_TIMER_CMD(str_lt);
}
}   // namespace ns_hknpNarrowPhaseTask_process
#pragma pop_macro("HK_TIMER_CMD")

// @f4 0x1418fc820  Havok/common/base/container/array/hkarray.h:348
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkArray_setSize_hknpNarrowPhaseTask {
// hkArray_setSize_hknpNarrowPhaseTask: 209 bytes.
// Real name (PC_PDB_2019): hkArray<hknpNarrowPhaseTask::ThreadOutput,hkContainerHeapAllocator>::setSize
// Declaration: void hkArray<hknpNarrowPhaseTask::ThreadOutput,hkContainerHeapAllocator>::setSize(int size)
// Decorated: ?setSize@?$hkArray@UThreadOutput@hknpNarrowPhaseTask@@UhkContainerHeapAllocator@@@@QEAAXH@Z
// Original source file: Havok/Physics/Physics/Dynamics/Simulation/Multithreaded/hknpNarrowPhaseTask.cpp
// Tag it: // src: PC_PDB_2019 0x1418fc820   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1418fc820` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


#define HK_FORCE_INLINE __forceinline

class hkMemoryAllocator;



// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <class T>
    static void construct(T* t, int numElements)
    {
        for (int i = 0; i < numElements; ++i)
        {
            ::new ((t + i)) T();
        }
    }

    template <class T>
    static void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: PC_PDB_2019 (hknpNarrowPhaseTask)
class hknpNarrowPhaseTask
{
public:
    struct ThreadOutput
    {
        ThreadOutput();
        ~ThreadOutput();

        char m_data[0x710];
    };
};


// src: PC_PDB_2019 0x1418fc820
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size);
};

template <class T, class Allocator>
void hkArray<T, Allocator>::setSize(int size)
{
    int cap = this->getCapacity();
    if (cap < size)
    {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(Allocator().get(), this, newCap, sizeof(T));
    }
    hkArrayUtil::destruct<T>(this->m_data + size, this->m_size - size);
    hkArrayUtil::construct<T>(this->m_data + this->m_size, size - this->m_size);
    this->m_size = size;
}

template void hkArray<hknpNarrowPhaseTask::ThreadOutput, hkContainerHeapAllocator>::setSize(int);
}   // namespace ns_hkArray_setSize_hknpNarrowPhaseTask
#pragma pop_macro("HK_FORCE_INLINE")
