// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "hknpSolverInfo.h"
#include "havok_base.h"
#include "shared/hknpSimulation.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hkTask.h"
#include "types/hkTaskGraph.h"
#include "types/hknpPrepareNarrowPhaseTask.h"
#include "types/hknpPrepare2ndRoundNarrowPhaseTask.h"
#include "types/hknpBuildConstraintJacobiansTask.h"

// @f4 0x1417790d0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.cpp:422
namespace ns_hknpMultithreadedSimulation_collideStage1 {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream thread-local slot
extern const char str_Et[];    // timer end command

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;

        __forceinline void setTime() { m_time0 = hkUint32(__rdtsc()); }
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


class hkBlockStreamBase
{
public:
    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks);

        hkUint8 m_data[0x100];
    };
};

struct hknpBodyIdPair
{
    hkUint32 m_bodyA;
    hkUint32 m_bodyB;
};

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
};


class hkTaskGraph
{
public:
    struct NodeIdTag;
    typedef hkHandle<hkUint16, 0xffff, NodeIdTag> NodeId;

    enum
    {
        INVALID_NODE_ID = 0xffff
    };

    struct Node
    {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    struct Dependency
    {
        NodeId m_parent;
        NodeId m_child;
    };

    __forceinline NodeId addNode(hkTask* task, int multiplicity = 1)
    {
        const NodeId id = NodeId(m_nodes.getSize());
        Node& node = m_nodes.expandOne();
        node.m_task = task;
        node.m_multiplicity = multiplicity;
        return id;
    }

    __forceinline void addDependency(NodeId parent, NodeId child)
    {
        Dependency& dependency = m_dependencies.expandOne();
        dependency.m_parent = parent;
        dependency.m_child = child;
    }

    hkArray<Node> m_nodes;
    hkArray<Dependency> m_dependencies;
};

class hknpSimulationContext;
class hknpMultithreadedSimulation;
class hknpSolverData;
class hknpWorld;

class hknpConstraintAtomSolverSetup
{
public:
    struct ConstraintStates
    {
        hkUint8 m_data[0x18];
    };

    struct ConstraintGroups
    {
        hkUint8 m_data[0x10];
    };
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint64 m_data;
};

class hknpThreadSafetyReadScope
{
public:
    __forceinline hknpThreadSafetyReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    __forceinline ~hknpThreadSafetyReadScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpBroadPhase
{
public:
    struct BuildResult
    {
        hkTaskGraph::NodeId m_pairsNodeId;
    };

    virtual void v0();
    virtual void addBodies();
    virtual void removeBodies();
    virtual void markBodiesDirty();
    virtual void update();
    virtual void optimize();
    virtual BuildResult buildTaskGraph(hknpWorld* world, hknpSimulationContext& simulationContext,
        hkBlockStream<hknpBodyIdPair>* newPairs, hkTaskGraph* taskGraph);
};

class hknpWorld
{
public:
    __forceinline int getNumConstraints()
    {
        hknpThreadSafetyReadScope scope(m_threadSafetyCheck);
        return m_numConstraints;
    }

    hkUint8 m_data0[0x140];
    int m_numConstraints;
    hkUint8 m_data1[0x178 - 0x144];
    hknpBroadPhase* m_broadPhase;
    hkUint8 m_data2[0x690 - 0x180];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    hkUint8 m_data0[0x270 - 0x8];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
};

class hknpSimulationContext
{
public:
    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
};

class hknpPrepareNarrowPhaseTask : public hkTask
{
public:
    hknpPrepareNarrowPhaseTask(hknpSimulationContext& simulationContext, hknpMultithreadedSimulation* simulation);
    virtual void process();

    hkUint8 m_data[0x20 - 0x10];
};

class hknpNarrowPhaseTask : public hkTask
{
public:
    enum InputType
    {
        INPUT_NEW_PAIRS,
        INPUT_EXISTING_PAIRS,
    };

    struct SubTask
    {
        hkUint8 m_data[0x10];
    };

    struct GridEntries
    {
        __forceinline GridEntries() : m_entries(0) {}

        void* m_entries;
    };

    __forceinline hknpNarrowPhaseTask(InputType inputType) : m_inputType(inputType), m_runOnPpu(true) {}
    virtual void process();

    hkUint8 m_sharedData[0xc0 - 0x10];
    InputType m_inputType;
    hkArray<SubTask> m_existingPairsSubTasks;
    hkArray<SubTask> m_newPairSubTasks;
    hkUint8 m_data0[0xf8 - 0xe8];
    hkArray<SubTask> m_threadOutputs;
    hkUint8 m_data1[0x121 - 0x108];
    hkBool m_runOnPpu;
    hkUint8 m_data2[0x128 - 0x122];
    GridEntries m_cacheGridIn;
    GridEntries m_cacheGridIn2;
    hkUint8 m_data3[0x148 - 0x138];
    GridEntries m_cacheGridOut;
    GridEntries m_inactiveCacheGridOut;
    hkUint8 m_data4[0x160 - 0x158];
};

class hknpPrepareConstraintsTask : public hkTask
{
public:
    hknpPrepareConstraintsTask(hknpSimulationContext& simulationContext, hknpConstraintAtomSolverSetup::ConstraintStates* states,
        hknpConstraintAtomSolverSetup::ConstraintGroups* groups);
    virtual void process();

    hkUint8 m_data[0x30 - 0x10];
};

class hknpPrepare2ndRoundNarrowPhaseTask : public hkTask
{
public:
    hknpPrepare2ndRoundNarrowPhaseTask(hknpSimulationContext& simulationContext, hkBlockStream<hknpBodyIdPair>& newPairs,
        hknpConstraintAtomSolverSetup::ConstraintStates* states, hknpConstraintAtomSolverSetup::ConstraintGroups* groups);
    void setOutputTasks(hknpNarrowPhaseTask* narrowPhaseTask, hknpNarrowPhaseTask* secondRoundNarrowPhaseTask);
    virtual void process();

    hkUint8 m_data[0x60 - 0x10];
};

class hknpBuildConstraintJacobiansTask : public hkTask
{
public:
    enum InputType
    {
        INPUT_ACTIVE,
        INPUT_REACTIVATED,
    };

    hknpBuildConstraintJacobiansTask(InputType inputType, hknpSimulationContext& simulationContext,
        const hknpConstraintAtomSolverSetup::ConstraintStates* states, const hknpConstraintAtomSolverSetup::ConstraintGroups* groups,
        hknpSolverData** solverData);
    virtual void process();

    hkUint8 m_data[0x40 - 0x10];
};

class hknpMultithreadedSimulation
{
public:
    enum Stage
    {
        STAGE_COLLIDE_1,
        STAGE_COLLIDE_2,
    };

protected:
    hknpSolverData* collideStage1(const hknpSimulationThreadContext& threadContext, hknpSimulationContext& simulationContext);

public:
    hkUint8 m_data0[8];
    Stage m_nextStage;
    hkUint32 m_padding;
    hkBlockStream<hknpBodyIdPair> m_newBroadPhasePairs;
    hknpConstraintAtomSolverSetup::ConstraintStates m_constraintStates;
    hknpConstraintAtomSolverSetup::ConstraintGroups m_activeConstraintGroups;
    hknpConstraintAtomSolverSetup::ConstraintGroups m_reactivatedConstraintGroups;
    hkUint8 m_data1[0x150 - 0x148];
    hknpSolverData* m_solverData;
    hkRefPtr<hknpPrepareNarrowPhaseTask> m_prepareNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_narrowPhaseTask;
    hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask> m_prepare2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpPrepareConstraintsTask> m_prepareConstraintsTask;
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_buildConstraintsTask;
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_2ndRoundBuildConstraintsTask;
};

// src: PC_PDB_2019 0x1417790d0
hknpSolverData* hknpMultithreadedSimulation::collideStage1(const hknpSimulationThreadContext& threadContext, hknpSimulationContext& simulationContext)
{
    hkMonitorStream& timerStream = hkMonitorStream::getInstance();
    hknpWorld* world = threadContext.m_world;
    timerStream.timerCommand("TtBuildTaskGraph");

    m_prepareNarrowPhaseTask.setAndDontIncrementRefCount(new hknpPrepareNarrowPhaseTask(simulationContext, this));
    const hkTaskGraph::NodeId prepareNarrowPhaseId = simulationContext.m_taskGraph->addNode(m_prepareNarrowPhaseTask);

    m_newBroadPhasePairs.initBlockStream(threadContext.m_tempAllocator, false);

    const hkTaskGraph::NodeId broadPhaseId = world->m_broadPhase->buildTaskGraph(world, simulationContext,
        &m_newBroadPhasePairs, simulationContext.m_taskGraph).m_pairsNodeId;

    hkTaskGraph::NodeId prepareConstraintsId = hkTaskGraph::NodeId::invalid();
    if (world->getNumConstraints())
    {
        m_prepareConstraintsTask.setAndDontIncrementRefCount(
            new hknpPrepareConstraintsTask(simulationContext, &m_constraintStates, &m_activeConstraintGroups));
        prepareConstraintsId = simulationContext.m_taskGraph->addNode(m_prepareConstraintsTask);
    }

    m_prepare2ndRoundNarrowPhaseTask.setAndDontIncrementRefCount(new hknpPrepare2ndRoundNarrowPhaseTask(simulationContext,
        m_newBroadPhasePairs, &m_constraintStates, &m_reactivatedConstraintGroups));
    const hkTaskGraph::NodeId prepare2ndRoundId = simulationContext.m_taskGraph->addNode(m_prepare2ndRoundNarrowPhaseTask);

    simulationContext.m_taskGraph->addDependency(broadPhaseId, prepare2ndRoundId);
    simulationContext.m_taskGraph->addDependency(prepareNarrowPhaseId, prepare2ndRoundId);
    if (prepareConstraintsId.isValid())
    {
        simulationContext.m_taskGraph->addDependency(prepareConstraintsId, prepare2ndRoundId);
    }

    const int numThreads = simulationContext.m_numCpuThreads;

    m_narrowPhaseTask.setAndDontIncrementRefCount(new hknpNarrowPhaseTask(hknpNarrowPhaseTask::INPUT_EXISTING_PAIRS));
    const hkTaskGraph::NodeId narrowPhaseId = simulationContext.m_taskGraph->addNode(m_narrowPhaseTask, numThreads);
    simulationContext.m_taskGraph->addDependency(prepareNarrowPhaseId, narrowPhaseId);

    m_2ndRoundNarrowPhaseTask.setAndDontIncrementRefCount(new hknpNarrowPhaseTask(hknpNarrowPhaseTask::INPUT_NEW_PAIRS));
    const hkTaskGraph::NodeId narrowPhase2Id = simulationContext.m_taskGraph->addNode(m_2ndRoundNarrowPhaseTask, numThreads);
    simulationContext.m_taskGraph->addDependency(prepare2ndRoundId, narrowPhase2Id);

    m_prepare2ndRoundNarrowPhaseTask->setOutputTasks(m_2ndRoundNarrowPhaseTask, 0);

    if (world->getNumConstraints())
    {
        const int numBuildThreads = hkMath::min2(simulationContext.m_numCpuThreads, world->getNumConstraints());

        m_buildConstraintsTask.setAndDontIncrementRefCount(new hknpBuildConstraintJacobiansTask(
            hknpBuildConstraintJacobiansTask::INPUT_ACTIVE, simulationContext, &m_constraintStates, &m_activeConstraintGroups, &m_solverData));
        const hkTaskGraph::NodeId buildId = simulationContext.m_taskGraph->addNode(m_buildConstraintsTask, numBuildThreads);
        simulationContext.m_taskGraph->addDependency(prepareConstraintsId, buildId);
        simulationContext.m_taskGraph->addDependency(prepareNarrowPhaseId, buildId);

        m_2ndRoundBuildConstraintsTask.setAndDontIncrementRefCount(new hknpBuildConstraintJacobiansTask(
            hknpBuildConstraintJacobiansTask::INPUT_REACTIVATED, simulationContext, &m_constraintStates, &m_reactivatedConstraintGroups, &m_solverData));
        const hkTaskGraph::NodeId build2Id = simulationContext.m_taskGraph->addNode(m_2ndRoundBuildConstraintsTask, numBuildThreads);
        simulationContext.m_taskGraph->addDependency(prepare2ndRoundId, build2Id);
    }

    timerStream.timerCommand(str_Et);
    m_nextStage = STAGE_COLLIDE_2;
    return 0;
}
}   // namespace ns_hknpMultithreadedSimulation_collideStage1

// @f4 0x14177a400  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.cpp:96
namespace ns_hknpMultithreadedSimulation_processNarrowPhaseResults {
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

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};


class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        __forceinline void setEmpty() { m_startBlock = 0; m_numElements = 0; }
        __forceinline bool isEmpty() const { return m_numElements == 0; }

        Block* m_startBlock;
        hkUint16 m_startBlockNumElements;
        hkUint16 m_startByteOffset;
        int m_numElements;
    };

    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks = false);
        void reset(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void clear(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void append(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Stream* inStream);
        __forceinline int getTotalNumElems() const { return m_numTotalElements; }

        hkThreadLocalBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        void* m_consumedBlocks;
        void* m_lastBlock;
        hkInplaceArrayAligned16<Block*, 24> m_blocks;
    };

    class Writer
    {
    public:
        __forceinline Writer() : m_blockStream(0), m_finalizedBlock(0) {}

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
        void finalize();

        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        hkBool m_finalized;
        Block* m_finalizedBlock;
    };
};

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };
};

template <typename T>
class hknpGrid
{
public:
    hkArray<T> m_entries;
};

template <typename T>
struct hknpGridEntries
{
    const T* m_entries;
};

class hknpCollisionCache;
class hknpCsContactJac;

class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};

class hknpCsContactJacWriter : public hkBlockStream<hknpCsContactJac>::Writer
{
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

class hknpDeactivatedIsland;

class hknpDeactivationManager
{
public:
    hkUint8 m_deactivationData[0x68];
    hkArray<hknpDeactivatedIsland*> m_newlyDeactivatedIslands;
};

class hknpWorld
{
public:
    hkUint8 m_worldData[0x4a0];
    hknpDeactivationManager* m_deactivationManager;
};

class hknpCsContactJacGrid
{
public:
    hkArray<hkBlockStreamBase::Range> m_entries;
};

class hknpSimulationThreadContext;
class hknpSimulationContext;

class hknpModifierSharedData
{
public:
    hkUint8 m_sharedData[0x70];
};

class hknpNarrowPhaseTask;

class hknpConstraintSolver
{
public:
    virtual ~hknpConstraintSolver();
    virtual void virtualFunction01();
    virtual void virtualFunction02();
    virtual void virtualFunction03();
    virtual void virtualFunction04();
    virtual void virtualFunction05();
    virtual void virtualFunction06();
    virtual void virtualFunction07();
    virtual void virtualFunction08();
    virtual void virtualFunction09();
    virtual void virtualFunction10();
    virtual void virtualFunction11();
    virtual void virtualFunction12();
    virtual void virtualFunction13();
    virtual void virtualFunction14();
    virtual void virtualFunction15();
    virtual void virtualFunction16();
    virtual void virtualFunction17();
    virtual void buildCrossGridJacobians(const hknpSimulationThreadContext& tl, hkArray<const hkBlockStreamBase::Range*>& ranges,
        hknpCsContactJacWriter* jacFixedWriter, hknpCsContactJacGrid* jacFixedGrid,
        hknpCsContactJacWriter* jacMovingWriter, hknpCsContactJacGrid* jacMovingGrid) = 0;
};

class hknpModifierManager
{
public:
    hkUint8 m_modifierData[0x568];
    hknpConstraintSolver* m_crossGridJacobianBuilder;
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    hkUint8 m_threadData0[0x30 - 0x8];
    hknpModifierManager* m_modifierManager;
    hkUint8 m_threadData1[0x270 - 0x38];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
};

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();

    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
};

class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData
    {
        hkBlockStream<hkUint8> m_solverTempsStream;
        hkBlockStream<hknpCsContactJac> m_jacMovingStream;
        hkBlockStream<hknpCsContactJac> m_jacFixedStream;
    };

    hkUint64 m_solverDataFlags;
    hknpCsContactJacGrid m_jacMovingGrid;
    hknpCsContactJacGrid m_jacFixedGrid;
    hknpCsContactJacGrid m_jacConstraintsGrid;
    hkBlockStream<hkUint8> m_contactSolverTempsStream;
    hkArray<ThreadData> m_threadData;
    hknpSimulationContext* m_simulationContext;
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
        hkUint8 m_padding[10];
    };

    struct NewPairSubTask
    {
        hkUint8 m_data[0x10];
    };

    struct ThreadOutput
    {
        void clear(const hknpSimulationThreadContext& tl, InputType inputType);

        hknpCollisionCacheStream m_cacheStream;
        hknpCollisionCacheStream m_childCacheStream;
        hknpCollisionCacheStream m_inactiveCacheStream;
        hknpCollisionCacheStream m_inactiveChildCacheStream;
        hknpCollisionCacheStream m_crossGridCacheStream;
        hknpCollisionCacheStream m_crossGridChildCacheStream;
        hknpCollisionCacheStream m_newUserCacheStream;
        hkBool m_isInitialized;
    };

    hknpModifierSharedData m_sharedData;
    hkUint8 m_sharedDataTail[0xc0 - 0x10 - sizeof(hknpModifierSharedData)];
    InputType m_inputType;
    hkArray<ExistingPairsSubTask> m_existingPairsSubTasks;
    hkArray<NewPairSubTask> m_newPairSubTasks;
    hkUint32 m_currentSubTaskIndex;
    hkUint32* m_currentSubTaskIndexPpu;
    hkArray<ThreadOutput> m_threadOutputs;
};

class hknpCollisionCacheSorter
{
public:
    static void deactivateCache(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        hknpGrid<hkBlockStreamBase::Range>** inactiveCdCacheGrids, int numGrids,
        hknpDeactivatedIsland** islands, int numIslands,
        hknpCollisionCacheStream& mergedInactiveChildCdCacheStream,
        hknpCollisionCacheStream& inactiveCdCacheStream, hknpCollisionCacheStream& inactiveChildCdCacheStream);
};

class hknpMultithreadedSimulation : public hknpSimulation
{
public:
    void processNarrowPhaseResults(hknpSimulationContext& simulationContext, hknpCollisionCacheManager& cdCacheManager, hknpSolverData& solverData);

    int m_nextStage;
    hkBlockStream<hkUint64> m_newBroadPhasePairs;
    hkUint8 m_constraintStates[0x18];
    hkUint8 m_activeConstraintGroups[0x10];
    hkUint8 m_reactivatedConstraintGroups[0x18];
    hknpSolverData* m_solverData;
    hkRefPtr<hkReferencedObject> m_prepareNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_narrowPhaseTask;
};

// src: PC_PDB_2019 0x14177a400
void hknpMultithreadedSimulation::processNarrowPhaseResults(hknpSimulationContext& simulationContext, hknpCollisionCacheManager& cdCacheManager, hknpSolverData& solverData)
{
    if (!m_narrowPhaseTask)
    {
        return;
    }

    hkMonitorStream& timerStream = hkMonitorStream::getInstance();
    if (timerStream.memoryAvailable())
    {
        hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = "LtProcessNarrowPhaseResults";
        h->m_nameOfFirstSplit = "StMergeCacheStreams";
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    const hknpSimulationThreadContext& tl = *simulationContext.getThreadContext();
    hkThreadLocalBlockStreamAllocator* heapAllocator = tl.m_heapAllocator;

    if (cdCacheManager.m_mergeCacheStream.getTotalNumElems())
    {
        hkArray<hkBlockStreamBase::Range>& entries = cdCacheManager.m_mergeCacheGrid.m_entries;
        for (int i = 0; i < entries.getSize(); i++)
        {
            entries[i].setEmpty();
        }
    }
    cdCacheManager.m_cacheStream.reset(heapAllocator);
    cdCacheManager.m_childCacheStream.reset(heapAllocator);
    cdCacheManager.m_mergeCacheStream.reset(heapAllocator);
    cdCacheManager.m_mergeChildCacheStream.reset(heapAllocator);

    hknpWorld* world = tl.m_world;
    hknpGrid<hkBlockStreamBase::Range>* inactiveCdCacheGrids[1];
    hknpNarrowPhaseTask* tasks[] = { m_narrowPhaseTask };
    const int numTasks = sizeof(tasks) / sizeof(tasks[0]);

    if (world->m_deactivationManager->m_newlyDeactivatedIslands.getSize())
    {
        hknpCollisionCacheStream mergedInactiveChildCdCacheStream;
        mergedInactiveChildCdCacheStream.initBlockStream(heapAllocator);
        {
            hknpNarrowPhaseTask* __restrict task = tasks[0];
            const int numOutputs = task->m_threadOutputs.getSize();
            for (int i = 0; i < numOutputs; i++)
            {
                hknpNarrowPhaseTask::ThreadOutput& output = task->m_threadOutputs[i];
                if (output.m_isInitialized)
                {
                    mergedInactiveChildCdCacheStream.append(heapAllocator, &output.m_inactiveChildCacheStream);
                }
            }
        }

        inactiveCdCacheGrids[0] = &cdCacheManager.m_inactiveCacheGrid;
        hknpDeactivationManager* deactivationManager = world->m_deactivationManager;
        hknpCollisionCacheSorter::deactivateCache(tl, m_narrowPhaseTask->m_sharedData, inactiveCdCacheGrids, 1,
            deactivationManager->m_newlyDeactivatedIslands.begin(), deactivationManager->m_newlyDeactivatedIslands.getSize(),
            mergedInactiveChildCdCacheStream, cdCacheManager.m_inactiveCacheStream, cdCacheManager.m_inactiveChildCacheStream);
        mergedInactiveChildCdCacheStream.clear(heapAllocator);
        inactiveCdCacheGrids[0]->m_entries.clear();
    }

    {
        hknpNarrowPhaseTask* __restrict task = tasks[0];
        const int numOutputs = task->m_threadOutputs.getSize();
        for (int i = 0; i < numOutputs; i++)
        {
            hknpNarrowPhaseTask::ThreadOutput& output = task->m_threadOutputs[i];
            if (output.m_isInitialized)
            {
                cdCacheManager.m_cacheStream.append(heapAllocator, &output.m_cacheStream);
                cdCacheManager.m_childCacheStream.append(heapAllocator, &output.m_childCacheStream);
                cdCacheManager.m_crossGridCacheStream.append(heapAllocator, &output.m_crossGridCacheStream);
                cdCacheManager.m_crossGridChildCacheStream.append(heapAllocator, &output.m_crossGridChildCacheStream);
            }
        }
    }

    {
        hknpNarrowPhaseTask* __restrict task = tasks[0];
        const int numSubTasks = task->m_existingPairsSubTasks.getSize();
        hkLocalArray<const hkBlockStreamBase::Range*> crossGridJacobianRanges(numSubTasks);
        for (int i = 0; i < numSubTasks; i++)
        {
            const hkBlockStreamBase::Range& range = task->m_existingPairsSubTasks[i].m_range;
            if (!range.isEmpty())
            {
                crossGridJacobianRanges.pushBackUnchecked(&range);
            }
        }

        if (crossGridJacobianRanges.getSize())
        {
            hkThreadLocalBlockStreamAllocator* jacobianAllocator = tl.m_jacobianAllocator;
            hknpCsContactJacWriter jacMovingWriter;
            hknpCsContactJacWriter jacFixedWriter;
            jacMovingWriter.setToEndOfStream(jacobianAllocator, &solverData.m_threadData[0].m_jacMovingStream);
            jacFixedWriter.setToEndOfStream(jacobianAllocator, &solverData.m_threadData[0].m_jacFixedStream);
            tl.m_modifierManager->m_crossGridJacobianBuilder->buildCrossGridJacobians(tl, crossGridJacobianRanges,
                &jacFixedWriter, &solverData.m_jacFixedGrid, &jacMovingWriter, &solverData.m_jacMovingGrid);
            jacMovingWriter.finalize();
            jacFixedWriter.finalize();
        }

        const int numOutputs = task->m_threadOutputs.getSize();
        for (int i = 0; i < numOutputs; i++)
        {
            hknpNarrowPhaseTask::ThreadOutput& output = task->m_threadOutputs[i];
            if (output.m_isInitialized)
            {
                output.clear(tl, hknpNarrowPhaseTask::INPUT_EXISTING_PAIRS);
            }
        }
    }

    m_narrowPhaseTask = 0;

    if (timerStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = str_lt;
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}
}   // namespace ns_hknpMultithreadedSimulation_processNarrowPhaseResults

// @f4 0x14177a9d0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.cpp:308
namespace ns_hknpMultithreadedSimulation_process2ndRoundNarrowPhaseResults {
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

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};


class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        __forceinline void setEmpty() { m_startBlock = 0; m_numElements = 0; }
        __forceinline bool isEmpty() const { return m_numElements == 0; }

        Block* m_startBlock;
        hkUint16 m_startBlockNumElements;
        hkUint16 m_startByteOffset;
        int m_numElements;
    };

    class __declspec(align(16)) LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
    };

    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks = false);
        void reset(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void clear(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void append(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Stream* inStream);
        __forceinline int getTotalNumElems() const { return m_numTotalElements; }

        hkThreadLocalBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        void* m_consumedBlocks;
        void* m_lastBlock;
        hkInplaceArrayAligned16<Block*, 24> m_blocks;
    };

    class Writer
    {
    public:
        __forceinline Writer() : m_blockStream(0) { m_finalizedWords[0] = 0; m_finalizedWords[1] = 0; }

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
        void finalize();

        __forceinline void* reserve(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= BLOCK_DATA_SIZE)
            {
                return reinterpret_cast<hkUint8*>(m_currentBlock) + BLOCK_HEADER_SIZE + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

        __forceinline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:
        enum { BLOCK_HEADER_SIZE = 0x20, BLOCK_DATA_SIZE = 0xfe0 };

        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        hkBool m_finalized;
        union { Block* m_finalizedBlock; int m_finalizedWords[2]; };
    };
};

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };
};

template <typename T>
class hknpGrid
{
public:
    hkArray<T> m_entries;
};

template <typename T>
struct hknpGridEntries
{
    const T* m_entries;
};

class hknpCollisionCache;
class hknpCsContactJac;

class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};

class hknpCsContactJacWriter : public hkBlockStream<hknpCsContactJac>::Writer
{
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

class hknpDeactivatedIsland;

class hknpDeactivationManager
{
public:
    hkUint8 m_deactivationData[0x68];
    hkArray<hknpDeactivatedIsland*> m_newlyDeactivatedIslands;
};

class hknpWorld
{
public:
    hkUint8 m_worldData[0x4a0];
    hknpDeactivationManager* m_deactivationManager;
};

class hknpCsContactJacGrid
{
public:
    hkArray<hkBlockStreamBase::Range> m_entries;
};

class hknpSimulationThreadContext;
class hknpSimulationContext;

class hknpModifierSharedData
{
public:
    hkUint8 m_sharedData[0x70];
};

class hknpNarrowPhaseTask;

class hknpConstraintSolver
{
public:
    virtual ~hknpConstraintSolver();
    virtual void virtualFunction01();
    virtual void virtualFunction02();
    virtual void virtualFunction03();
    virtual void virtualFunction04();
    virtual void virtualFunction05();
    virtual void virtualFunction06();
    virtual void virtualFunction07();
    virtual void virtualFunction08();
    virtual void virtualFunction09();
    virtual void virtualFunction10();
    virtual void virtualFunction11();
    virtual void virtualFunction12();
    virtual void virtualFunction13();
    virtual void virtualFunction14();
    virtual void virtualFunction15();
    virtual void virtualFunction16();
    virtual void buildNewCrossGridJacobians(const hknpSimulationThreadContext& tl, hkArray<const hkBlockStreamBase::Range*>& ranges,
        hknpCsContactJacWriter* jacFixedWriter, hknpCsContactJacGrid* jacFixedGrid,
        hknpCsContactJacWriter* jacMovingWriter, hknpCsContactJacGrid* jacMovingGrid) = 0;
    virtual void buildCrossGridJacobians(const hknpSimulationThreadContext& tl, hkArray<const hkBlockStreamBase::Range*>& ranges,
        hknpCsContactJacWriter* jacFixedWriter, hknpCsContactJacGrid* jacFixedGrid,
        hknpCsContactJacWriter* jacMovingWriter, hknpCsContactJacGrid* jacMovingGrid) = 0;
};

class hknpModifierManager
{
public:
    hkUint8 m_modifierData[0x568];
    hknpConstraintSolver* m_crossGridJacobianBuilder;
};

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;
};

class hknpSimulationThreadContext
{
public:
    __forceinline void addCacheRange(const hkBlockStreamBase::LinkedRange& range) const
    {
        hkBlockStreamBase::Writer& writer = m_cacheRangeWriter->m_writer;
        if (!range.isEmpty())
        {
            hkBlockStreamBase::LinkedRange& head = m_cacheRangeGrid->m_entries[0];
            if (head.isEmpty())
            {
                head = range;
            }
            else
            {
                hkBlockStreamBase::LinkedRange* entry = static_cast<hkBlockStreamBase::LinkedRange*>(writer.reserve(sizeof(hkBlockStreamBase::LinkedRange)));
                *entry = range;
                if (head.isEmpty())
                {
                    head = *entry;
                }
                else
                {
                    entry->m_next = head.m_next;
                    head.m_next = entry;
                }
                writer.advance(sizeof(hkBlockStreamBase::LinkedRange));
            }
        }
    }

    hknpWorld* m_world;
    hkUint8 m_threadData0[0x30 - 0x8];
    hknpModifierManager* m_modifierManager;
    hkUint8 m_threadData1[0x270 - 0x38];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    hkUint8 m_threadData2[0x3a0 - 0x288];
    hkBlockStreamCommandWriter* m_cacheRangeWriter;
    hknpGrid<hkBlockStreamBase::LinkedRange>* m_cacheRangeGrid;
};

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();

    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
};

class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData
    {
        hkBlockStream<hkUint8> m_solverTempsStream;
        hkBlockStream<hknpCsContactJac> m_jacMovingStream;
        hkBlockStream<hknpCsContactJac> m_jacFixedStream;
    };

    hkUint64 m_solverDataFlags;
    hknpCsContactJacGrid m_jacMovingGrid;
    hknpCsContactJacGrid m_jacFixedGrid;
    hknpCsContactJacGrid m_jacConstraintsGrid;
    hkBlockStream<hkUint8> m_contactSolverTempsStream;
    hkArray<ThreadData> m_threadData;
    hknpSimulationContext* m_simulationContext;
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
        hkUint8 m_padding[10];
    };

    struct NewPairSubTask
    {
        hkUint8 m_data0[0x10];
        hkBlockStreamBase::Range m_range;
        hkUint8 m_data1[0x40];
        hkBlockStreamBase::LinkedRange m_cacheRange;
    };

    struct ThreadOutput
    {
        void clear(const hknpSimulationThreadContext& tl, InputType inputType);

        hknpCollisionCacheStream m_cacheStream;
        hknpCollisionCacheStream m_childCacheStream;
        hknpCollisionCacheStream m_inactiveCacheStream;
        hknpCollisionCacheStream m_inactiveChildCacheStream;
        hknpCollisionCacheStream m_crossGridCacheStream;
        hknpCollisionCacheStream m_crossGridChildCacheStream;
        hknpCollisionCacheStream m_newUserCacheStream;
        hkBool m_isInitialized;
    };

    hknpModifierSharedData m_sharedData;
    hkUint8 m_sharedDataTail[0xc0 - 0x10 - sizeof(hknpModifierSharedData)];
    InputType m_inputType;
    hkArray<ExistingPairsSubTask> m_existingPairsSubTasks;
    hkArray<NewPairSubTask> m_newPairSubTasks;
    hkUint32 m_currentSubTaskIndex;
    hkUint32* m_currentSubTaskIndexPpu;
    hkArray<ThreadOutput> m_threadOutputs;
};

class hknpCollisionCacheSorter
{
public:
    static void deactivateCache(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        hknpGrid<hkBlockStreamBase::Range>** inactiveCdCacheGrids, int numGrids,
        hknpDeactivatedIsland** islands, int numIslands,
        hknpCollisionCacheStream& mergedInactiveChildCdCacheStream,
        hknpCollisionCacheStream& inactiveCdCacheStream, hknpCollisionCacheStream& inactiveChildCdCacheStream);
};

class hknpPrepare2ndRoundNarrowPhaseTask : public hkTask
{
public:
    hkUint8 m_taskData[0x20];
    hkBlockStreamBase::LinkedRange m_cacheRange;
};

class hknpMultithreadedSimulation : public hknpSimulation
{
public:
    void process2ndRoundNarrowPhaseResults(hknpSimulationContext& simulationContext, hknpCollisionCacheManager& cdCacheManager, hknpSolverData& solverData);

    int m_nextStage;
    hkBlockStream<hkUint64> m_newBroadPhasePairs;
    hkUint8 m_constraintStates[0x18];
    hkUint8 m_activeConstraintGroups[0x10];
    hkUint8 m_reactivatedConstraintGroups[0x18];
    hknpSolverData* m_solverData;
    hkRefPtr<hkReferencedObject> m_prepareNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_narrowPhaseTask;
    hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask> m_prepare2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_2ndRoundNarrowPhaseTask;
};

// src: PC_PDB_2019 0x14177a9d0
void hknpMultithreadedSimulation::process2ndRoundNarrowPhaseResults(hknpSimulationContext& simulationContext, hknpCollisionCacheManager& cdCacheManager, hknpSolverData& solverData)
{
    hkMonitorStream& timerStream = hkMonitorStream::getInstance();
    if (timerStream.memoryAvailable())
    {
        hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = "LtProcess2ndRoundNarrowPhaseResults";
        h->m_nameOfFirstSplit = "StMergeCacheStreams";
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    const hknpSimulationThreadContext* __restrict context = simulationContext.getThreadContext();
    const hknpSimulationThreadContext& tl = *context;
    hkThreadLocalBlockStreamAllocator* heapAllocator = tl.m_heapAllocator;

    cdCacheManager.m_newCacheStream.reset(heapAllocator);
    cdCacheManager.m_newChildCacheStream.reset(heapAllocator);

    hknpNarrowPhaseTask* tasks[] = { m_2ndRoundNarrowPhaseTask };
    const int numTasks = sizeof(tasks) / sizeof(tasks[0]);

    hknpNarrowPhaseTask* __restrict task = tasks[0];
    const int numOutputs = task->m_threadOutputs.getSize();
    for (int i = 0; i < numOutputs; i++)
    {
        hknpNarrowPhaseTask::ThreadOutput& output = task->m_threadOutputs[i];
        if (output.m_isInitialized)
        {
            cdCacheManager.m_newCacheStream.append(heapAllocator, &output.m_cacheStream);
            cdCacheManager.m_newChildCacheStream.append(heapAllocator, &output.m_childCacheStream);
        }
    }
    {
        hknpNarrowPhaseTask* __restrict task = tasks[0];
        const int numSubTasks = task->m_newPairSubTasks.getSize();
        hkLocalArray<const hkBlockStreamBase::Range*> jacobianRanges(numSubTasks);
        for (int i = 0; i < numSubTasks; i++)
        {
            const hknpNarrowPhaseTask::NewPairSubTask& subTask = task->m_newPairSubTasks[i];
            if (!subTask.m_range.isEmpty())
            {
                jacobianRanges.pushBackUnchecked(&subTask.m_range);
            }
            if (!subTask.m_cacheRange.isEmpty())
            {
                tl.addCacheRange(subTask.m_cacheRange);
            }
        }
        if (jacobianRanges.getSize())
        {
            hknpCsContactJacWriter jacMovingWriter;
            hknpCsContactJacWriter jacFixedWriter;
            jacMovingWriter.setToEndOfStream(tl.m_jacobianAllocator, &solverData.m_threadData[0].m_jacMovingStream);
            jacFixedWriter.setToEndOfStream(tl.m_jacobianAllocator, &solverData.m_threadData[0].m_jacFixedStream);
            tl.m_modifierManager->m_crossGridJacobianBuilder->buildNewCrossGridJacobians(tl, jacobianRanges,
                &jacFixedWriter, &solverData.m_jacFixedGrid, &jacMovingWriter, &solverData.m_jacMovingGrid);
            jacMovingWriter.finalize();
            jacFixedWriter.finalize();
        }
        for (int i = 0; i < numOutputs; i++)
        {
            hknpNarrowPhaseTask::ThreadOutput& output = task->m_threadOutputs[i];
            if (output.m_isInitialized)
            {
                output.clear(tl, hknpNarrowPhaseTask::INPUT_NEW_PAIRS);
            }
        }
    }

    tl.addCacheRange(m_prepare2ndRoundNarrowPhaseTask->m_cacheRange);

    m_prepare2ndRoundNarrowPhaseTask = 0;
    m_2ndRoundNarrowPhaseTask = 0;

    if (timerStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = str_lt;
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}
}   // namespace ns_hknpMultithreadedSimulation_process2ndRoundNarrowPhaseResults

// @f4 0x14177b070  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.cpp:741
#pragma push_macro("HK_MONITOR_ADD_VALUE")
#pragma push_macro("HK_TIMER_CMD")
#pragma push_macro("HK_TIMER_STREAM_CMD")
#pragma push_macro("HK_TIMER_STREAM_LIST")
namespace ns_hknpMultithreadedSimulation_solveStage2 {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream thread-local slot
extern const char str_lt[];    // end-of-list timer command
extern const char str_Et[];    // end-of-timer command

class hkMonitorStream
{
public:
    struct AddValueCommand
    {
        const char* m_commandAndMonitor;
        float m_value;
    };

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

#define HK_TIMER_STREAM_CMD(STREAM, NAME) { if (STREAM.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(STREAM.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); STREAM.setEnd(reinterpret_cast<char*>(h + 1)); } }
#define HK_TIMER_STREAM_LIST(STREAM, NAME, SPLIT) { if (STREAM.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(STREAM.getEnd()); h->m_commandAndMonitor = NAME; h->m_nameOfFirstSplit = SPLIT; h->setTime(); STREAM.setEnd(reinterpret_cast<char*>(h + 1)); } }
#define HK_MONITOR_ADD_VALUE(NAME, VALUE) { hkMonitorStream& stream = hkMonitorStream::getInstance(); if (stream.memoryAvailable()) { hkMonitorStream::AddValueCommand* __restrict h = reinterpret_cast<hkMonitorStream::AddValueCommand*>(stream.getEnd()); h->m_commandAndMonitor = NAME; h->m_value = float(VALUE); stream.setEnd(reinterpret_cast<char*>(h + 1)); } }
#define HK_TIMER_CMD(NAME) { hkMonitorStream& stream = hkMonitorStream::getInstance(); HK_TIMER_STREAM_CMD(stream, NAME); }

class hkBlockStreamAllocator : public hkReferencedObject
{
public:
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual int getBytesUsed() const = 0;
    virtual int getPeakBytesUsed() const = 0;
    virtual int getCapacity() const = 0;
};

class hkThreadLocalBlockStreamAllocator
{
public:
    void clear();

    void* m_header;
    hkBlockStreamAllocator* m_blockStreamAllocator;
};

class hkBlockStreamBase
{
public:
    struct Block
    {
        hkUint16 m_numElements;
    };

    class Stream;
    class Writer;

    class Range
    {
    public:
        __forceinline Range() : m_numElements(0) {}
        __forceinline bool isEmpty() const { return m_numElements == 0; }
        __forceinline void setStartPoint(const Writer* __restrict writer);
        void setEndPoint(const Writer* __restrict writer);
        __forceinline void setEntireStream(const Stream* stream);

        Block* m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockNumElements;
        int m_numElements;
    };

    class __declspec(align(16)) LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
    };

    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks = false);
        void reset(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void clear(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void append(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Stream* inStream);
        __forceinline int getTotalNumElems() const { return m_numTotalElements; }
        __forceinline bool isEmpty() const { return m_numTotalElements == 0; }

        hkThreadLocalBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        void* m_consumedBlocks;
        void* m_lastBlock;
        hkInplaceArrayAligned16<Block*, 24> m_blocks;
    };

    class Writer
    {
    public:
        __forceinline Writer() : m_blockStream(0) {}

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
        void finalize();

        __forceinline void* reserve(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= BLOCK_DATA_SIZE)
            {
                return reinterpret_cast<hkUint8*>(m_currentBlock) + BLOCK_HEADER_SIZE + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

        __forceinline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:
        enum { BLOCK_HEADER_SIZE = 0x20, BLOCK_DATA_SIZE = 0xfe0 };

        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        hkBool m_finalized;
    };

    class Reader
    {
    public:
        void setToStartOfStream(const Stream* stream);

        hkUint8 m_readerData[0x30];
    };
};

__forceinline void hkBlockStreamBase::Range::setStartPoint(const Writer* __restrict writer)
{
    Block* block = writer->m_currentBlock;
    const hkUint16 byteLocation = hkUint16(writer->m_currentByteLocation);
    const hkUint16 blockNumElems = hkUint16(writer->m_currentBlockNumElems);
    const int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
    m_startBlock = block;
    m_startByteLocation = byteLocation;
    m_startBlockNumElements = blockNumElems;
    m_numElements = numElements;
}

__forceinline void hkBlockStreamBase::Range::setEntireStream(const Stream* stream)
{
    const bool isEmpty = stream->isEmpty();
    m_startBlock = !isEmpty ? stream->m_blocks[0] : 0;
    m_startByteLocation = 0;
    m_startBlockNumElements = !isEmpty ? m_startBlock->m_numElements : 0;
    m_numElements = stream->getTotalNumElems();
}

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };

    class Reader : public hkBlockStreamBase::Reader
    {
    };
};

template <typename T>
class hknpGrid
{
public:
    hkArray<T> m_entries;
};

struct hknpBodyIdPair
{
    hkUint32 m_bodyIdA;
    hkUint32 m_bodyIdB;
};
class hknpCollisionCache;
class hknpCollisionCacheRange;
class hknpWorld;
class hknpSimulationThreadContext;
class hknpSimulationContext;

class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};

struct hknpBodyId
{
    hkUint32 m_value;
};

struct hknpMotionId
{
    hkUint32 m_value;
};

struct hknpIdxRange;
class hknpBody;
class hknpMotion;
class hknpBodyQuality;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hkIntSpaceUtil;
class hknpCsContactJac;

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
};

class hknpCdPairStream : public hkBlockStream<hkUint64>
{
};

class hknpCdPairWriter : public hkBlockStream<hkUint64>::Writer
{
};

class hknpCsAtomJacWriter : public hkBlockStream<hkUint32>::Writer
{
};

class hknpCsUint8Writer : public hkBlockStream<hkUint8>::Writer
{
};

class __declspec(align(16)) hknpCsAtomJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    __forceinline hknpCsAtomJacRange() { m_next = 0; m_isFirst = true; }

    __declspec(align(16)) hkBool m_isFirst;
    __declspec(align(16)) hkBlockStreamBase::Range m_temps;
};

class hknpCsAtomJacGrid
{
public:
    hkArray<hknpCsAtomJacRange> m_entries;
};

class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData
    {
        hknpCdPairStream m_activePairStream;
        hkBlockStream<hkUint8> m_jacMovingStream;
        hkBlockStream<hkUint8> m_jacFixedStream;
        hkBlockStream<hkUint32> m_constraintSchemaStream;
        hkBlockStream<hkUint8> m_solverTempsStream;
    };

    hkUint64 m_solverDataFlags;
    hkUint8 m_jacMovingGrid[0x10];
    hkUint8 m_jacFixedGrid[0x10];
    hknpCsAtomJacGrid m_jacConstraintsGrid;
    hkBlockStream<hkUint8> m_contactSolverTempsStream;
    hkArray<ThreadData> m_threadData;
    hknpSimulationContext* m_simulationContext;
};

template <typename Words>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage() : m_numBitsAndFlags(0) {}

    Words m_words;
    int m_numBitsAndFlags;
};

template <typename Storage>
class hkBitFieldBase
{
public:
    void setSizeAndFill(int bitStart, int numBits, int fillValue);

    Storage m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > >
{
};

struct hknpDeactivationThreadData
{
    hkBitField m_solverVelOkToDeactivate;
};

class hknpDeactivationStepInfo
{
public:
    __forceinline void* operator new(hk_size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(numBytes)); }
    __forceinline void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpDeactivationStepInfo)); }

    hknpDeactivationStepInfo(int numMotions, int numThreads);
    ~hknpDeactivationStepInfo();
    void addAllBodyLinksSt(const hknpWorld& world, const hkPointerMap<hkUint64, int>& links);
    hknpDeactivationThreadData& getThreadData(int threadIndex);
    void addActiveBodyPairsBegin();
    void addActiveBodyPairs(const hknpCdPairStream& pairStream);
    void addActiveBodyPairsEnd();
    void combineActivityBitFields(hkBitField& bitFieldOut);
    void createDeactivatedIslands(const hknpSimulationThreadContext& tl, const hknpWorld& world, const hkBitField& okToDeactivate,
        hknpGrid<hknpIdxRange>* solverIdRanges, bool deactivateAll);

    hkUint8 m_stepData[0x1a0];
};

class hknpDeactivationManager
{
public:
    void clearAndTrackIslandForDeactivatingCaches();
    void garbageCollectInactiveCaches(const hknpSimulationThreadContext& tl, hknpCollisionCacheStream* inactiveCacheStream,
        hknpCollisionCacheStream* inactiveChildCacheStream, bool force);

    hkUint8 m_deactivationData[0x38];
    hkPointerMap<hkUint64, int> m_constraintLinks;
};

class hknpBodyManager
{
public:
    __forceinline int getNumActiveBodies() const { return m_numActiveBodies; }

    const hkArray<hknpBodyId>& getActiveBodies();
    void resetPreviousAabbsAndFlagsOfStaticBodies();

    hkUint8 m_bodyManagerData0[0x10];
    hknpBody* m_bodies;
    hkUint8 m_bodyManagerData1[0x70 - 0x18];
    int m_numActiveBodies;
    hkUint8 m_bodyManagerData2[0xc8 - 0x74];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct hknpReadAccess
{
    __forceinline hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    __forceinline ~hknpReadAccess() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

struct hknpWriteAccess
{
    __forceinline hknpWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    __forceinline ~hknpWriteAccess() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpConstraintAtomSolver
{
public:
    void setupConstraints(hknpSimulationThreadContext* tl, hknpCsAtomJacWriter& schemaWriter, hknpCsUint8Writer& solverTempsWriter,
        hknpCdPairWriter* activePairWriter);
};

class hknpBodyQualityLibrary
{
public:
    __forceinline const hknpBodyQuality* getBuffer() const { return reinterpret_cast<const hknpBodyQuality*>(m_qualities); }

    hkUint8 m_header[0x20];
    hkUint8 m_qualities[1];
};

class hknpWorld
{
public:
    __forceinline int isDeactivationEnabled()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_deactivationEnabled ? 1 : 0;
    }

    __forceinline hkUint32 getStepSolveCount()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_solverInfo.m_stepSolveCount;
    }

    __forceinline int getNumConstraints()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_numConstraints;
    }

    __forceinline const hknpBodyQualityLibrary* getBodyQualityLibrary()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_qualityLibrary;
    }

    __forceinline const hkArray<hknpBodyId>& getActiveBodies()
    {
        hknpWriteAccess access(m_threadSafetyCheck);
        return m_bodyManager.getActiveBodies();
    }

    hkUint8 m_worldData0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_worldData1[0xe0 - 0xd8];
    hknpMotion* m_motions;
    hkUint8 m_worldData2[0x108 - 0xe8];
    hkArray<hknpMotionId>* m_activeMotions;
    hkUint8 m_worldData3[0x140 - 0x110];
    int m_numConstraints;
    hkUint8 m_worldData4[0x170 - 0x144];
    class hknpSpaceSplitter* m_spaceSplitter;
    hkUint8 m_worldData4b[0x180 - 0x178];
    hkUint8 m_intSpaceUtil[0x1f0 - 0x180];
    hknpCollisionCacheManager* m_collisionCacheManager;
    hkUint8 m_worldData5[0x320 - 0x1f8];
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hkUint8 m_worldData6[0x330 - 0x328];
    hknpSolverInfo m_solverInfo;
    hkUint8 m_worldData7[0x478 - 0x330 - sizeof(hknpSolverInfo)];
    hkArray<hknpSolverVelocity*> m_solverVelocities;
    hkArray<hknpSolverSumVelocity*> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hkUint8 m_worldData8[7];
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 m_worldData9[0x5d8 - 0x4a8];
    hknpBodyQualityLibrary* m_qualityLibrary;
    hkUint8 m_worldData10[0x690 - 0x5e0];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;
};

class hknpSimulationThreadContext
{
public:
    __forceinline void addCacheRange(const hkBlockStreamBase::LinkedRange& range) const
    {
        hkBlockStreamBase::Writer& writer = m_cacheRangeWriter->m_writer;
        if (!range.isEmpty())
        {
            hkBlockStreamBase::LinkedRange& head = m_cacheRangeGrid->m_entries[0];
            if (head.isEmpty())
            {
                head = range;
            }
            else
            {
                hkBlockStreamBase::LinkedRange* entry = static_cast<hkBlockStreamBase::LinkedRange*>(writer.reserve(sizeof(hkBlockStreamBase::LinkedRange)));
                *entry = range;
                if (head.isEmpty())
                {
                    head = *entry;
                }
                else
                {
                    entry->m_next = head.m_next;
                    head.m_next = entry;
                }
                writer.advance(sizeof(hkBlockStreamBase::LinkedRange));
            }
        }
    }

    __forceinline void beginCacheRange()
    {
        m_cacheRange.setStartPoint(&m_cacheRangeWriter->m_writer);
    }

    __forceinline void endCacheRange()
    {
        m_cacheRange.setEndPoint(&m_cacheRangeWriter->m_writer);
        addCacheRange(m_cacheRange);
    }

    hknpWorld* m_world;
    hkUint8 m_threadData0[0x240 - 0x8];
    hknpDeactivationThreadData* m_deactivationData;
    hkUint8 m_threadData1[0x270 - 0x248];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    hkUint8 m_threadData2[0x3a0 - 0x288];
    hkBlockStreamCommandWriter* m_cacheRangeWriter;
    hknpGrid<hkBlockStreamBase::LinkedRange>* m_cacheRangeGrid;
    hkBlockStreamBase::LinkedRange m_cacheRange;
};

class hkTaskGraph;
class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();
    __forceinline int getNumThreads() const { return m_numCpuThreads + m_numSpuThreads; }

    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
};

class hkIntSpaceUtil;
struct hknpSpaceSplitterData;

class hknpSpaceSplitter : public hkReferencedObject
{
public:
    hkUint8 m_splitterData[0x8];
    int m_type;
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
    void applyThreadDataImpl(const hknpSpaceSplitterData* data, int numThreads, const hkIntSpaceUtil* intSpaceUtil);
};

class hknpSolverTask : public hkReferencedObject
{
public:
    hkUint8 m_taskData[0x20];
    hknpGrid<hknpIdxRange> m_solverIdRanges;
    hknpDeactivationStepInfo* m_deactivationStepInfo;
    hknpSpaceSplitterData* m_spaceSplitterData;
};

class hknpMultithreadedSimulation
{
public:
    virtual ~hknpMultithreadedSimulation();

protected:
    void solveStage2(hknpSimulationThreadContext* threadContext, hknpSimulationContext& simulationContext, hknpSolverData* solverDataIn);

    int m_nextStage;
    hkUint8 m_simulationData[0x190 - 0xc];
    hkRefPtr<hknpSolverTask> m_solverTask;
};

// src: PC_PDB_2019 0x14177b070
void hknpMultithreadedSimulation::solveStage2(hknpSimulationThreadContext* threadContext, hknpSimulationContext& simulationContext, hknpSolverData* solverDataIn)
{
    hkMonitorStream& timerStream = hkMonitorStream::getInstance();
    hknpWorld* world = threadContext->m_world;
    world->m_bodyManager.resetPreviousAabbsAndFlagsOfStaticBodies();

    HK_TIMER_STREAM_CMD(timerStream, "TtStatistics");
    {
        int numConstraints = 0;
        int numMovingContacts = 0;
        int numFixedContacts = 0;
        for (int i = 0; i < solverDataIn->m_threadData.getSize(); i++)
        {
            const hknpSolverData::ThreadData& data = solverDataIn->m_threadData[i];
            numConstraints += data.m_constraintSchemaStream.getTotalNumElems();
            numMovingContacts += data.m_jacMovingStream.getTotalNumElems();
            numFixedContacts += data.m_jacFixedStream.getTotalNumElems();
        }

        const int numActiveBodies = world->m_bodyManager.getNumActiveBodies();
        hkBlockStreamAllocator* stepAllocator = threadContext->m_tempAllocator->m_blockStreamAllocator;
        hkBlockStreamAllocator* heapAllocator = threadContext->m_heapAllocator->m_blockStreamAllocator;

        HK_MONITOR_ADD_VALUE("MiFrame", world->getStepSolveCount());
        HK_MONITOR_ADD_VALUE("MiNumActiveBodies", numActiveBodies);
        HK_MONITOR_ADD_VALUE("MiNumActiveConstraints", numConstraints);
        HK_MONITOR_ADD_VALUE("MiNumActiveMovingContacts", numMovingContacts);
        HK_MONITOR_ADD_VALUE("MiNumActiveFixedContacts", numFixedContacts);
        HK_MONITOR_ADD_VALUE("MiStepLocalBytesUsed", stepAllocator->getBytesUsed());
        HK_MONITOR_ADD_VALUE("MiStepLocalBytesUnused", stepAllocator->getCapacity() - stepAllocator->getBytesUsed());
        HK_MONITOR_ADD_VALUE("MiHeapBytesUsed", heapAllocator->getBytesUsed());
        HK_MONITOR_ADD_VALUE("MiHeapBytesPeakUsed", heapAllocator->getPeakBytesUsed());
        HK_MONITOR_ADD_VALUE("MiHeapBytesPeakUnused", heapAllocator->getCapacity() - heapAllocator->getPeakBytesUsed());
        HK_MONITOR_ADD_VALUE("MiInactiveCdCacheBytesUsed", world->m_collisionCacheManager->m_inactiveCacheStream.m_blocks.getSize() * 0x1000);
        HK_MONITOR_ADD_VALUE("MiInactiveChildCdCacheBytesUsed", world->m_collisionCacheManager->m_inactiveChildCacheStream.m_blocks.getSize() * 0x1000);
    }
    HK_TIMER_STREAM_CMD(timerStream, str_Et);

    HK_TIMER_STREAM_CMD(timerStream, "TtPostSolve");
    if (world->isDeactivationEnabled())
    {
        hknpDeactivationStepInfo* deactivationStepInfo = m_solverTask->m_deactivationStepInfo;
        hknpGrid<hknpIdxRange>* solverIdRanges = &m_solverTask->m_solverIdRanges;

        threadContext->beginCacheRange();

        HK_TIMER_STREAM_LIST(timerStream, "LtDeactivation", "StMergeBitFields");
        hkBitField solverVelOkToDeactivate;
        deactivationStepInfo->combineActivityBitFields(solverVelOkToDeactivate);
        HK_TIMER_STREAM_CMD(timerStream, "StFindIsland");
        deactivationStepInfo->createDeactivatedIslands(*threadContext, *world, solverVelOkToDeactivate, solverIdRanges, true);
        HK_TIMER_STREAM_CMD(timerStream, str_lt);

        threadContext->endCacheRange();
        threadContext->beginCacheRange();
    }

    HK_TIMER_STREAM_CMD(timerStream, "TtUpdateSpaceSplitter");
    if (world->m_spaceSplitter->m_type == 1)
    {
        static_cast<hknpDynamicSpaceSplitter*>(world->m_spaceSplitter)->applyThreadDataImpl(m_solverTask->m_spaceSplitterData,
            simulationContext.getNumThreads(), reinterpret_cast<const hkIntSpaceUtil*>(world->m_intSpaceUtil));
    }
    HK_TIMER_STREAM_CMD(timerStream, str_Et);

    m_solverTask = 0;
    m_nextStage = 0;
    HK_TIMER_STREAM_CMD(timerStream, str_Et);
}
}   // namespace ns_hknpMultithreadedSimulation_solveStage2
#pragma pop_macro("HK_MONITOR_ADD_VALUE")
#pragma pop_macro("HK_TIMER_CMD")
#pragma pop_macro("HK_TIMER_STREAM_CMD")
#pragma pop_macro("HK_TIMER_STREAM_LIST")

// @f4 0x14177b830  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.cpp:34
#pragma push_macro("s_alloc")
namespace ns_hknpMultithreadedSimulation_printGridSizes {
#define s_alloc hkContainerTempAllocator_s_alloc

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) {
    TimerCommand *entry = m_end;
    if (entry < m_capacityMinus16) {
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
};
extern const unsigned char hknpSpaceSplitter_s_cellPairToLinkIdlookup[17][17];
extern const char str_Dynamics_Simulation_Multithreaded_hknpMu[], str_empty_55[];
extern int hkError_messageReport(int, const char *, const char *, int);
class hkBlockStreamBase {
public:
  class Range {
  public:
    void *m_block;
    int m_start;
    int m_numElements;
  };
};
template <class T> class hknpGrid : public hkArray<T> {};
class hknpSpaceSplitter {
public:
  char linksAndType[28];
  int m_numGridCells;
};
class hknpWorld {
public:
  char managers[0x170];
  hknpSpaceSplitter *m_spaceSplitter;
};
class hknpSimulationThreadContext {
public:
  hknpWorld *m_world;
};
class hknpMultithreadedSimulation {
protected:
  static void printGridSizes(const hknpSimulationThreadContext &,
                             hknpGrid<hkBlockStreamBase::Range> *);
};
// src: PC_PDB_2019 0x14177b830
void hknpMultithreadedSimulation::printGridSizes(
    const hknpSimulationThreadContext &tl,
    hknpGrid<hkBlockStreamBase::Range> *grid) {
  hkMonitorStream::getInstance().timer("TtDebugPringGridSizes");
  const hknpSpaceSplitter *splitter = tl.m_world->m_spaceSplitter;
  for (int i = 0; i < splitter->m_numGridCells; ++i) {
    hkStringBuf s;
    for (int j = 0; j < splitter->m_numGridCells; ++j) {
      const unsigned cellA = (static_cast<unsigned>(i) + 1u) & 0xffu;
      const unsigned cellB = (static_cast<unsigned>(j) + 1u) & 0xffu;
      const int link = hknpSpaceSplitter_s_cellPairToLinkIdlookup[cellB][cellA];
      char buf[512];
      const int n = (*grid)[link].m_numElements;
      hkString::sprintf(buf, "% 4i ", (unsigned(j - i) >> 31) ? 0 : n);
      s.append(buf, -1);
    }
    {
      char reportBuf[512];
      hkErrStream ostr(reportBuf, sizeof(reportBuf));
      ostr << s.cString();
      hkError_messageReport(-1, reportBuf, str_Dynamics_Simulation_Multithreaded_hknpMu, 52);
    }
  }
  {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << str_empty_55;
    hkError_messageReport(-1, reportBuf, str_Dynamics_Simulation_Multithreaded_hknpMu, 54);
  }
  hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hknpMultithreadedSimulation_printGridSizes
#pragma pop_macro("s_alloc")

// @f4 0x14177c010  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkBlockStreamBase_Range_ctor {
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

class hkBlockStreamBase
{
public:
    class Range;
};

// src: PC_PDB_2019 0x14177c010
template <>
hkLocalArray<const hkBlockStreamBase::Range*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<const hkBlockStreamBase::Range*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkBlockStreamBase_Range_ctor

// @f4 0x14177c6f0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkBlockStreamBase_Range_dtor {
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


// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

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

class hkBlockStreamBase
{
public:
    class Range;
};

// src: PC_PDB_2019 0x14177c6f0
template <>
hkLocalArray<const hkBlockStreamBase::Range*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkBlockStreamBase_Range_dtor

// @f4 0x14177c7b0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hknpCsContactJacRange_dtor {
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


// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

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

class hknpCsContactJacRange;

// src: PC_PDB_2019 0x14177c7b0
template <>
hkLocalArray<const hknpCsContactJacRange*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hknpCsContactJacRange_dtor

// @f4 0x14177cb70
namespace ns_hknpNarrowPhaseTask_ThreadOutput_dtor {
// Destroys the per-thread output of the narrow phase: its seven in-place arrays, last one first.

// src: Havok SDK (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The heap allocator behind hkContainerHeapAllocator.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;





// src: PC_PDB_2019 (class name)
class hknpNarrowPhaseTask {
public:
    // src: PC_PDB_2019 (struct name)
    struct ThreadOutput {
        ~ThreadOutput();

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    hkInplaceArrayAligned16<void*, 24> unk020;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    hkInplaceArrayAligned16<void*, 24> unk120;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    hkInplaceArrayAligned16<void*, 24> unk220;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    hkInplaceArrayAligned16<void*, 24> unk320;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    hkInplaceArrayAligned16<void*, 24> unk420;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    hkInplaceArrayAligned16<void*, 24> unk520;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    hkInplaceArrayAligned16<void*, 24> unk620;
    bool unk700;
    };
};

// src: PC_PDB_2019 0x14177cb70
hknpNarrowPhaseTask::ThreadOutput::~ThreadOutput()
{
}
}   // namespace ns_hknpNarrowPhaseTask_ThreadOutput_dtor

// @f4 0x14177cd70
namespace ns_hknpMultithreadedSimulation_dtor {
extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}


struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};




template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hknpSimulation {
public:
    virtual ~hknpSimulation() {}
};

struct hkBlockStreamBase {
    uint8_t m_header[0x20];
    hkPodArray<void*> m_blocks;
    uint8_t m_storage[0xd0];
};

struct ConstraintStates {
    hkPodArray<uint64_t> m_states;
    uint64_t m_meta;
};

struct ConstraintGroupEntry {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
};

struct ConstraintGroups {
    hkPodArray<ConstraintGroupEntry> m_groups;
};

class hknpSolverData;
class hknpNarrowPhaseTask : public hkReferencedObject {};
class hknpPrepareConstraintsTask : public hkReferencedObject {};
class hknpSolverTask : public hkReferencedObject {};

// src: PC_PDB_2019 0x14177cd70
class __declspec(novtable) hknpMultithreadedSimulation : public hknpSimulation {
public:
    virtual ~hknpMultithreadedSimulation();

    uint32_t m_nextStage;
    hkBlockStreamBase m_newBroadPhasePairs;
    ConstraintStates m_constraintStates;
    ConstraintGroups m_activeConstraintGroups;
    ConstraintGroups m_reactivatedConstraintGroups;
    uint64_t m_reserved;
    hknpSolverData* m_solverData;
    hkRefPtr<hknpPrepareNarrowPhaseTask> m_prepareNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_narrowPhaseTask;
    hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask> m_prepare2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpPrepareConstraintsTask> m_prepareConstraintsTask;
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_buildConstraintsTask;
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_2ndRoundBuildConstraintsTask;
    hkRefPtr<hknpSolverTask> m_solverTask;
};

// src: PC_PDB_2019 0x14177cd70
hknpMultithreadedSimulation::~hknpMultithreadedSimulation() {
}
}   // namespace ns_hknpMultithreadedSimulation_dtor

// @f4 0x14177d120
namespace ns_hknpNarrowPhaseTask_dtor {
// src: PC_PDB_2019 0x14177d120


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};



template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct Elem32 {
    uint8_t b[32];
};

struct Elem128 {
    uint8_t b[128];
};

class __declspec(novtable) hknpNarrowPhaseTask : public hkReferencedObject {
public:
    struct ThreadOutput {
        uint8_t b[0x710];
        ~ThreadOutput();
    };

    virtual ~hknpNarrowPhaseTask();
    uint8_t unk10[0xb8];                  // +0x10
    hkPodArray<Elem32> m_unkC8;           // +0xc8
    hkPodArray<Elem128> m_unkD8;          // +0xd8
    uint8_t unkE8[0x10];                  // +0xe8
    hkObjArray<ThreadOutput> m_unkF8;     // +0xf8
};

hknpNarrowPhaseTask::~hknpNarrowPhaseTask() {
}
}   // namespace ns_hknpNarrowPhaseTask_dtor
