// Functions of Havok/common/base/thread/task/hkTaskScheduler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkTask.h"

// @f4 0x1418e6260  Havok/common/base/thread/task/hkTaskScheduler.cpp:252
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    m_localMemory = this->m_data;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct hkTaskGraph {
  struct TaskIdDiscriminant;
};

class hkTaskScheduler {
public:
  struct TaskInfo {
    hkTask *m_task;
    int m_firstChildIndex;
    unsigned short m_numUnfinishedParents, m_numChildren;
    unsigned char m_remainingMultiplicity;
  };
  // The task swap exchanges the three protected array fields in place.
  class TaskArray : public hkArray<TaskInfo> {
  public:
    TaskArray() {}
    explicit TaskArray(int count) : hkArray<TaskInfo>(count) {}
    using hkArray<TaskInfo>::m_data;
    using hkArray<TaskInfo>::m_size;
    using hkArray<TaskInfo>::m_capacityAndFlags;
  };

  TaskArray m_taskInfos;
  typedef hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> TaskId;
  hkArray<TaskId> m_children;

protected:
  void reshuffleTasks(hkArrayBase<int> &);
};
// The first swap operates on the task records and the second on their child IDs.
typedef hkArray<hkTaskScheduler::TaskId> ChildArray;
extern void hkArray_swap_ushort(ChildArray *children, ChildArray &other);

// @f4-second-body 0x1418e7240
void hkArray_hkTaskScheduler_TaskInfo_hkContainerHeapAllocator_swap(hkTaskScheduler::TaskArray *tasks, hkTaskScheduler::TaskArray &other) {
  hkTaskScheduler::TaskInfo *data = tasks->m_data;
  tasks->m_data = other.m_data;
  other.m_data = data;
  int size = tasks->m_size;
  tasks->m_size = other.m_size;
  other.m_size = size;
  int capacity = tasks->m_capacityAndFlags;
  tasks->m_capacityAndFlags = other.m_capacityAndFlags;
  other.m_capacityAndFlags = capacity;
}

// src: PC_PDB_2019 0x1418e6260
void hkTaskScheduler::reshuffleTasks(hkArrayBase<int> &remapTable) {
  TaskArray tasksRemap(m_taskInfos.getSize());
  TaskInfo *dest = tasksRemap.begin();
  hkArray<TaskId> childrenRemap;
  childrenRemap.reserve(m_children.getSize());
  hkLocalArray<int> indirectRemapTable(remapTable.getSize());
  indirectRemapTable.setSize(remapTable.getSize());
  for (int i = 0, n = remapTable.getSize(); i < n; ++i)
    indirectRemapTable[remapTable[i]] = i;
  for (int i = 0, n = m_taskInfos.getSize(); i < n; ++i, ++dest) {
    const TaskInfo &old = m_taskInfos[indirectRemapTable[i]];
    TaskInfo &task = *dest;
    task = old;
    task.m_firstChildIndex = childrenRemap.getSize();
    const int first = old.m_firstChildIndex;
    for (int j = 0; j < old.m_numChildren; ++j)
      childrenRemap.pushBack(TaskId(static_cast<unsigned short>(remapTable[m_children[first + j].value()])));
  }
  hkArray_hkTaskScheduler_TaskInfo_hkContainerHeapAllocator_swap(&m_taskInfos, tasksRemap);
  hkArray_swap_ushort(&m_children, childrenRemap);
}
