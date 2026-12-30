// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseTasks in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include "shared/hknpBroadPhase.h"
#include "hknpCollisionTypes.h"
#include "types/hknpSimulationContext.h"
#include "types/hknpBroadPhaseConfig.h"
#include "types/hknpBodyIdPair.h"
#include "types/hkTask.h"
#include "types/hknpHBPUpdateTreeTask.h"
#include "types/hknpHBPTreeVsTreeTask.h"
#include "types/hkBlockStreamAllocator.h"
#include "shared/hknpSimulation.h"
#include "types/hknpSpaceSplitter.h"
#include "types/hknpHybridBroadPhaseTaskContext.h"

// @f4 0x14191acb0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseTasks.cpp:270
namespace ns_hknpHybridBroadPhaseTaskContext_buildTaskGraph {
class hknpWorld;
class hknpMotionManager;
template<class T> class hkBlockStream;

class hknpHBPUpdateDirtyBodiesTask : public hkTask {};
class hknpHBPFinishUpdateTask : public hkTask {};

struct hkTaskGraph {
  struct TaskIdDiscriminant {};
  typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;
  struct TaskInfo {
    hkRefPtr<hkTask> m_task;
    int m_multiplicity;
  };
  struct Dependency {
    TaskId m_parentId, m_childId;
  };
  hkArray<TaskInfo> m_tasks;
  hkArray<Dependency> m_dependencies;

  __forceinline TaskId addTask(hkTask* task) {
    TaskId id(m_tasks.getSize());
    TaskInfo& info = m_tasks.expandOne();
    info.m_task = task;
    info.m_multiplicity = 1;
    return id;
  }

  __forceinline void addDependency(TaskId parentId, TaskId childId) {
    Dependency& dependency = m_dependencies.expandOne();
    dependency.m_parentId = parentId;
    dependency.m_childId = childId;
  }
};

template<class Index, class Key, class Bounds> class hknpHybridAabbTree {
public:
  struct Node;
  struct NodeManager {
    hkArray<Node> m_nodes;
    hkArray<Index> m_freeList;
  } m_nodeManager;
  Index m_rootNodeIdx;
  int m_numLeaves, m_numObjects;
};

class hknpHybridBroadPhase : public hknpBroadPhase {
public:
  hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
  hknpHybridAabbTree<unsigned, unsigned, hkAabb16>* m_trees[8];
  hkBool m_isTreeVolatile[8], m_isTreeDirty[8];
  int m_numLayers;
  hkArray<int> m_collideTreePairs;
  struct {
    hkArray<hkUint32> m_words;
    int m_numBits;
  } m_dirtyBodies;
  unsigned m_minDirtyBodiesBit, m_maxDirtyBodiesBit;
};

class hknpBodyManager {
public:
  hknpWorld* m_world;
  hknpMotionManager* m_motionManager;
  hkArray<hknpBody> m_bodies;
  hkBool m_bodyBufferIsUserOwned;
  unsigned m_firstFreeBodyId;
  hkArray<hkAabb16> m_previousAabbs;
  char m_bodyPropertiesAndChanges[0xc8 - 0x38];
};
class hknpWorld : public hkReferencedObject {
public:
  hknpBodyManager m_bodyManager;
  char m_motionAndConstraintManagers[0x150 - 0xd8];
  hknpModifierManager* m_modifierManager;
  hkBlockStreamAllocator* m_persistentStreamAllocator;
  hkBlockStreamAllocator* m_stepLocalStreamAllocator;
  hknpSimulation* m_simulation;
  hknpSpaceSplitter* m_spaceSplitter;
  hknpBroadPhase* m_broadPhase;
};

namespace {
struct TreeState {
  int m_treeIndex;
  int m_numObjects;
};
struct TreePairState {
  int m_treePairIndex;
  int m_treeA, m_treeB;
  int m_numObjects;
};
}

namespace hkAlgorithm {
template<class T> class less {};
template<class T, class Compare> void quickSortRecursive(T* pArr, int d, int h, Compare cmpLess);
template<class T, class Compare> inline void quickSort(T* data, int size, Compare cmpLess) {
  if (size > 1)
    quickSortRecursive(data, 0, size - 1, cmpLess);
}
template<class T> inline void quickSort(T* data, int size) {
  quickSort(data, size, less<T>());
}
}

class hknpHybridBroadPhaseTaskContext {
public:
  hknpSimulationContext* m_simulationContext;
  hknpHybridBroadPhase* m_broadPhase;
  hknpBody* m_bodies;
  const hkAabb16* m_previousAabbs;
  hknpBodyManager* m_bodyManager;
  hknpHBPUpdateDirtyBodiesTask* m_updateDirtyBodiesTask;
  hknpHBPUpdateTreeTask* m_updateTreeTaskPool[8];
  hknpHBPTreeVsTreeTask* m_treeVsTreeTaskPool[16];
  hknpHBPFinishUpdateTask* m_finishUpdateTask;
  hkBlockStream<hknpBodyIdPair>* m_newPairsStream;

  hkTaskGraph::TaskId buildTaskGraph(hknpWorld* world, hknpSimulationContext* simulationContext,
                                    hkBlockStream<hknpBodyIdPair>* newPairsStream, hkTaskGraph* taskGraphOut);
};

// src: PC_PDB_2019 0x14191acb0
hkTaskGraph::TaskId hknpHybridBroadPhaseTaskContext::buildTaskGraph(
    hknpWorld* world, hknpSimulationContext* simulationContext,
    hkBlockStream<hknpBodyIdPair>* newPairsStream, hkTaskGraph* taskGraphOut) {
  m_simulationContext = simulationContext;
  m_broadPhase = static_cast<hknpHybridBroadPhase*>(world->m_broadPhase);
  m_bodies = world->m_bodyManager.m_bodies.begin();
  m_previousAabbs = world->m_bodyManager.m_previousAabbs.begin();
  m_bodyManager = &world->m_bodyManager;
  m_newPairsStream = newPairsStream;

  typedef hkTaskGraph::TaskId TaskId;
  TaskId treeVsTreeTaskIds[16];
  TaskId updateTreeTaskIds[8];
  // Both scratch arrays are constructed and released even when the graph receives every entry directly.
  hkInplaceArray<hkTask*, 26, hkContainerTempAllocator> tasks;
  hknpHybridBroadPhase* bp = m_broadPhase;
  hkInplaceArray<hkTaskGraph::Dependency, 56, hkContainerTempAllocator> dependencies;
  TaskId updateDirtyBodiesTaskId = TaskId::invalid();
  if (bp->m_minDirtyBodiesBit <= bp->m_maxDirtyBodiesBit)
    updateDirtyBodiesTaskId = taskGraphOut->addTask(m_updateDirtyBodiesTask);

  const int numTrees = bp->m_numLayers;
  {
    hkArray<TreeState, hkContainerTempAllocator> states;
    states.reserve(numTrees);
    for (int i = 0; i < numTrees; ++i) {
      if (updateDirtyBodiesTaskId.isValid() || bp->m_isTreeVolatile[i] || bp->m_isTreeDirty[i]) {
        TreeState& state = *states.expandByUnchecked(1);
        state.m_treeIndex = i;
        state.m_numObjects = bp->m_trees[i]->m_numObjects;
      } else {
        updateTreeTaskIds[i] = TaskId::invalid();
      }
    }
    hkAlgorithm::quickSort(states.begin(), states.getSize());
    for (int i = 0; i < states.getSize(); ++i) {
      hknpHBPUpdateTreeTask* task = m_updateTreeTaskPool[states[i].m_treeIndex];
      TaskId updateTreeTaskId = taskGraphOut->addTask(task);
      updateTreeTaskIds[states[i].m_treeIndex] = updateTreeTaskId;
      if (updateDirtyBodiesTaskId.isValid())
        taskGraphOut->addDependency(updateDirtyBodiesTaskId, updateTreeTaskId);
    }
  }

  const int numTreePairs = bp->m_collideTreePairs.getSize() / 2;
  {
    hkArray<TreePairState, hkContainerTempAllocator> states;
    states.reserve(numTreePairs);
    for (int i = 0; i < numTreePairs; ++i) {
      TreePairState& state = *states.expandByUnchecked(1);
      state.m_treePairIndex = i;
      state.m_treeA = bp->m_collideTreePairs[2 * i];
      state.m_treeB = bp->m_collideTreePairs[2 * i + 1];
      state.m_numObjects = bp->m_trees[state.m_treeA]->m_numObjects + bp->m_trees[state.m_treeB]->m_numObjects;
    }
    hkAlgorithm::quickSort(states.begin(), states.getSize());
    for (int i = 0; i < states.getSize(); ++i) {
      const TreePairState& state = states[i];
      hknpHBPTreeVsTreeTask* task = m_treeVsTreeTaskPool[state.m_treePairIndex];
      TaskId treeVsTreeTaskId = taskGraphOut->addTask(task);
      treeVsTreeTaskIds[state.m_treePairIndex] = treeVsTreeTaskId;
      TaskId updateTreeTaskId = updateTreeTaskIds[state.m_treeA];
      if (updateTreeTaskId.isValid())
        taskGraphOut->addDependency(updateTreeTaskId, treeVsTreeTaskId);
      updateTreeTaskId = updateTreeTaskIds[state.m_treeB];
      if (updateTreeTaskId.isValid() && state.m_treeA != state.m_treeB)
        taskGraphOut->addDependency(updateTreeTaskId, treeVsTreeTaskId);
    }
  }

  TaskId finishTaskId = taskGraphOut->addTask(m_finishUpdateTask);
  for (int i = 0; i < numTreePairs; ++i)
    taskGraphOut->addDependency(treeVsTreeTaskIds[i], finishTaskId);
  return finishTaskId;
}
}   // namespace ns_hknpHybridBroadPhaseTaskContext_buildTaskGraph

// @f4 0x14191c530
namespace ns_hknpHBPTreeVsTreeTask_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class LocalHkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};




class hkTask : public hkReferencedObject
{
public:
};



template <typename T>
class hkBlockStream
{
public:
    char pad00[0x20];
    hkArray<T> m_blocks;                // 0x20 in the stream
    char pad30[0x100 - 0x30 - 0x0];
};

class hknpHBPTreeVsTreeTask : public hkTask
{
public:
    void* hknpHBPTreeVsTreeTask_scalar_deleting_dtor(uint32_t flags);

    const hknpHybridBroadPhaseTaskContext* m_context;              // 0x10
    const int m_treePairIndex;          // 0x18
    int pad1c;
    hkBlockStream<hknpBodyIdPair> m_bodyPairsStream;    // 0x20
};

void* hknpHBPTreeVsTreeTask::hknpHBPTreeVsTreeTask_scalar_deleting_dtor(uint32_t flags)
{
    this->hknpHBPTreeVsTreeTask::~hknpHBPTreeVsTreeTask();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hknpHBPTreeVsTreeTask_scalar_deleting_dtor
