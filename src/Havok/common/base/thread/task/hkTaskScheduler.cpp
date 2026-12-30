// Functions of Havok/common/base/thread/task/hkTaskScheduler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <algorithm>
#include "hkPlanarPrelude.h"
#include "shared/StackAlloc.h"
#include "shared/ValueBuffer.h"
#include "havok_base.h"
#include "types/hkTask.h"

// @f4 0x1418e5900  Havok/common/base/thread/task/hkTaskScheduler.cpp:92
namespace ns_hkTaskScheduler_getNextTask {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;












class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;
};

class hkTaskScheduler
{
public:
    struct TaskInfo
    {
        hkTask* m_task;
        int m_firstChildIndex;
        hkUint16 m_numUnfinishedParents;
        hkUint16 m_numChildren;
        hkUint8 m_multiplicity;
    };

    struct TaskDepth
    {
        hkTaskGraph::TaskId m_taskId;
        int m_depth;
    };

    hkUint32 getNextTask();

protected:
    int calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths);
    void setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                   hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable);

public:

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

// Pops the next available task; returns its id with its multiplicity in the high half, or 0xffff when none is ready.
// src: PC_PDB_2019 0x1418e5900
hkUint32 hkTaskScheduler::getNextTask()
{
    if (m_numAvailableTasks)
    {
        const hkTaskGraph::TaskId taskId = m_availableTasks[m_nextTask];
        m_nextTask = (m_nextTask + 1) % m_availableTasks.getSize();
        m_numAvailableTasks--;
        return (m_taskInfos[taskId.value()].m_multiplicity << 16) | taskId.value();
    }
    return 0xffff;
}
}   // namespace ns_hkTaskScheduler_getNextTask

// @f4 0x1418e5950  Havok/common/base/thread/task/hkTaskScheduler.cpp:108
struct EntryTable {
    void** entries;
};

void hkTaskScheduler_activateTask(EntryTable* table, uint16_t index, void* value)
{
    uint64_t scaled = (uint64_t)index * 3;
    table->entries[scaled] = value;
}

// @f4 0x1418e5ae0  Havok/common/base/thread/task/hkTaskScheduler.cpp:286
namespace ns_hkTaskScheduler_calculateTaskDepths {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;











class hkTask;

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;
};

class hkTaskScheduler
{
public:
    struct TaskInfo
    {
        hkTask* m_task;
        int m_firstChildIndex;
        hkUint16 m_numUnfinishedParents;
        hkUint16 m_numChildren;
        hkUint8 m_multiplicity;
    };

    struct TaskDepth
    {
        hkTaskGraph::TaskId m_taskId;
        int m_depth;
    };

    hkUint32 getNextTask();

protected:
    void calculateTaskDepths(hkArrayBase<TaskDepth>& taskDepths);
    int calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths);
    void setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                   hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable);

public:

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

// Resets every task's depth to unknown, then computes the depths down from each root task (one with no parents).
// src: PC_PDB_2019 0x1418e5ae0
void hkTaskScheduler::calculateTaskDepths(hkArrayBase<TaskDepth>& taskDepths)
{
    for (int i = 0; i < m_taskInfos.getSize(); i++)
    {
        TaskDepth& taskDepth = taskDepths[i];
        taskDepth.m_taskId = hkTaskGraph::TaskId(i);
        taskDepth.m_depth = -1;
    }
    for (int i = 0; i < m_taskInfos.getSize(); i++)
    {
        if (m_taskInfos[i].m_numUnfinishedParents == 0)
            calculateTaskDepthsRec(taskDepths[i], taskDepths);
    }
}
}   // namespace ns_hkTaskScheduler_calculateTaskDepths

// @f4 0x1418e5b80  Havok/common/base/thread/task/hkTaskScheduler.cpp:307
namespace ns_hkTaskScheduler_calculateTaskDepthsRec {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;











class hkTask;

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;
};

class hkTaskScheduler
{
public:
    struct TaskInfo
    {
        hkTask* m_task;
        int m_firstChildIndex;
        hkUint16 m_numUnfinishedParents;
        hkUint16 m_numChildren;
        hkUint8 m_multiplicity;
    };

    struct TaskDepth
    {
        hkTaskGraph::TaskId m_taskId;
        int m_depth;
    };

    hkUint32 getNextTask();

protected:
    int calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths);
    void setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                   hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable);

public:

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

// Depth of a task = length of the longest chain of children below it (memoized; -1 = not computed yet).
// src: PC_PDB_2019 0x1418e5b80
int hkTaskScheduler::calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths)
{
    if (node.m_depth != -1)
        return node.m_depth;
    const TaskInfo& taskInfo = m_taskInfos[node.m_taskId.value()];
    const hkUint32 numChildren = taskInfo.m_numChildren;
    const int firstChild = taskInfo.m_firstChildIndex;
    node.m_depth = 0;
    for (int i = 0; i < int(numChildren); i++)
    {
        TaskDepth& child = taskDepths[m_children[firstChild + i].value()];
        calculateTaskDepthsRec(child, taskDepths);
        if (node.m_depth < child.m_depth + 1)
            node.m_depth = child.m_depth + 1;
    }
    return node.m_depth;
}
}   // namespace ns_hkTaskScheduler_calculateTaskDepthsRec

// @f4 0x1418e5c40  Havok/common/base/thread/task/hkTaskScheduler.cpp:218
namespace ns_hkTaskScheduler_setDepthFirstExecOrderRec {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;











class hkTask;

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;
};

class hkTaskScheduler
{
public:
    struct TaskInfo
    {
        hkTask* m_task;
        int m_firstChildIndex;
        hkUint16 m_numUnfinishedParents;
        hkUint16 m_numChildren;
        hkUint8 m_multiplicity;
    };

    struct TaskDepth
    {
        hkTaskGraph::TaskId m_taskId;
        int m_depth;
    };

    hkUint32 getNextTask();

protected:
    int calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths);
    void setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                   hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable);

public:

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

// Numbers the tasks depth-first, descending only into children exactly one level below.
// src: PC_PDB_2019 0x1418e5c40
void hkTaskScheduler::setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                                hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable)
{
    const hkUint16 id = taskId.value();
    if (remapTable[id] == -1)
    {
        remapTable[id] = newId;
        newId++;
        const TaskInfo& taskInfo = m_taskInfos[id];
        const int firstChild = taskInfo.m_firstChildIndex;
        const TaskDepth& taskDepth = taskDepths[taskIdToDepthId[id]];
        const hkUint32 numChildren = taskInfo.m_numChildren;
        for (int i = 0; i < int(numChildren); i++)
        {
            const hkTaskGraph::TaskId childId = m_children[firstChild + i];
            if (taskDepths[taskIdToDepthId[childId.value()]].m_depth == taskDepth.m_depth - 1)
                setDepthFirstExecOrderRec(childId, newId, taskIdToDepthId, taskDepths, remapTable);
        }
    }
}
}   // namespace ns_hkTaskScheduler_setDepthFirstExecOrderRec

// @f4 0x1418e65f0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkTaskScheduler_TaskInfo {
class hkTaskScheduler {
public:
    struct TaskInfo {
        uint8_t pad[0x18];
    };
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);

    template <typename TYPE>
    TYPE* _bufAlloc(int& reqNumInOut) {
        int n = reqNumInOut * int(sizeof(TYPE));
        void* p = bufAlloc(n);
        reqNumInOut = n / int(sizeof(TYPE));
        return static_cast<TYPE*>(p);
    }
};

// src: PC_PDB_2019 0x1418e65f0
template hkTaskScheduler::TaskInfo* hkMemoryAllocator::_bufAlloc<hkTaskScheduler::TaskInfo>(int& reqNumInOut);
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkTaskScheduler_TaskInfo

// @f4 0x1418e66b0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkTaskScheduler_TaskDepth {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1418e66b0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkTaskScheduler_TaskDepth(int n, const char*) {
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
}   // namespace ns_hkAllocateStack_hkTaskScheduler_TaskDepth

// @f4 0x1418e6700  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkTaskScheduler_TaskDepth {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418e6700)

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

void hkDeallocateStack_hkTaskScheduler_TaskDepth(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkTaskScheduler_TaskDepth

// @f4 0x1418e6790  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkTaskScheduler {
// src: PC_PDB_2019 0x1418e6790




namespace hkTaskGraph { struct TaskIdDiscriminant {}; }
class hkTaskScheduler { public: struct TaskDepth { hkHandle<uint16_t, 65535, hkTaskGraph::TaskIdDiscriminant> m_taskId; int m_depth; }; };
typedef bool (*CmpFn)(const hkTaskScheduler::TaskDepth&, const hkTaskScheduler::TaskDepth&);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkTaskScheduler::TaskDepth, CmpFn>(hkTaskScheduler::TaskDepth* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkTaskScheduler::TaskDepth str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkTaskScheduler::TaskDepth zal;
                zal = pArr[i];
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

} // namespace hkAlgorithm
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkTaskScheduler

// @f4 0x1418e6ab0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkTaskScheduler_TaskDepth_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e6ab0)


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
}   // namespace ns_hkArray_hkTaskScheduler_TaskDepth_hkContainerHeapAllocator_dtor

// @f4 0x1418e6c40  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkTaskScheduler_TaskDepth_clearAndDeallocate {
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

void hkArrayBase_hkTaskScheduler_TaskDepth_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkTaskScheduler_TaskDepth_clearAndDeallocate

// @f4 0x1418e6ca0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_hkTaskGraph {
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
        T* p = bufAlloc(numBytes);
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


class hkTaskGraph
{
public:
    struct TaskIdDiscriminant
    {
    };
};

// src: PC_PDB_2019 0x1418e6ca0
template <>
void hkArrayBase<hkHandle<unsigned short, 0xFFFFu, hkTaskGraph::TaskIdDiscriminant>>::_pushBack(hkMemoryAllocator& alloc, hkHandle<unsigned short, 0xFFFFu, hkTaskGraph::TaskIdDiscriminant> const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkHandle<unsigned short, 0xFFFFu, hkTaskGraph::TaskIdDiscriminant>)));
    hkArrayUtil::constructWithCopy<hkHandle<unsigned short, 0xFFFFu, hkTaskGraph::TaskIdDiscriminant>>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_pushBack_hkTaskGraph

// @f4 0x1418e6cf0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_ushort {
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

LocalHashSlot* hkArrayBase_reserve_ushort(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_ushort

// @f4 0x1418e6d40  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkTaskScheduler_TaskDepth_reserve {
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

LocalHashSlot* hkArrayBase_hkTaskScheduler_TaskDepth_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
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
}   // namespace ns_hkArrayBase_hkTaskScheduler_TaskDepth_reserve

// @f4 0x1418e6d90  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkTaskScheduler_TaskInfo_reserve {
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
void hkArrayUtil_reserve(HashSlot*, void*, HashTable*, int, int);

LocalHashSlot* hkArrayBase_hkTaskScheduler_TaskInfo_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot*>(slot), alloc, reinterpret_cast<HashTable*>(table), n, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkTaskScheduler_TaskInfo_reserve

// @f4 0x1418e6df0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_hkTaskScheduler {
struct Elem {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418e6df0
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
}   // namespace ns_hkArrayBase_setSize_hkTaskScheduler

// @f4 0x1418e6e50  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkTaskScheduler_TaskDepth_setSize {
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

// src: PC_PDB_2019 0x1418e6e50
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
}   // namespace ns_hkArrayBase_hkTaskScheduler_TaskDepth_setSize

// @f4 0x1418e6eb0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkTaskScheduler_TaskInfo_setSize {
struct Elem {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418e6eb0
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
}   // namespace ns_hkArrayBase_hkTaskScheduler_TaskInfo_setSize

// @f4 0x1418e6f30  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_TaskDepth {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e6f30)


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
}   // namespace ns_hkArray_clearAndDeallocate_TaskDepth

// @f4 0x1418e6ff0  Havok/common/base/thread/task/hkTaskScheduler.h:111
namespace ns_hkTaskScheduler_TaskDepth_lessBreadthFirst {
struct TaskDepth { unsigned char unknown[4]; int key; };

bool hkTaskScheduler_TaskDepth_lessBreadthFirst(const TaskDepth* a, const TaskDepth* b)
{
    return a->key < b->key;
}
}   // namespace ns_hkTaskScheduler_TaskDepth_lessBreadthFirst

// @f4 0x1418e7000  Havok/common/base/thread/task/hkTaskScheduler.h:109
namespace ns_hkTaskScheduler_TaskDepth_lessDepthFirst {
struct TaskDepth { unsigned char unknown[4]; int key; };

bool hkTaskScheduler_TaskDepth_lessDepthFirst(const TaskDepth* a, const TaskDepth* b)
{
    return b->key < a->key;
}
}   // namespace ns_hkTaskScheduler_TaskDepth_lessDepthFirst

// @f4 0x1418e7010  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkTaskGraph {
// src: PC_PDB_2019 0x1418e7010
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkTaskGraph { public: struct TaskIdDiscriminant; };



template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned short, 65535u, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned short, 65535u, hkTaskGraph::TaskIdDiscriminant>& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned short, 65535u, hkTaskGraph::TaskIdDiscriminant>));
    }
    std::copy_n(&e, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hkTaskGraph

// @f4 0x1418e7070  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_ushort {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[2];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1418e7070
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
}   // namespace ns_hkArray_reserve_ushort

// @f4 0x1418e70f0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hkTaskScheduler {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[2];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1418e70f0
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
}   // namespace ns_hkArray_setSize_hkTaskScheduler

// @f4 0x1418e7150  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkTaskScheduler_TaskDepth_hkContainerHeapAllocator_setSize {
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

// src: PC_PDB_2019 0x1418e7150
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
}   // namespace ns_hkArray_hkTaskScheduler_TaskDepth_hkContainerHeapAllocator_setSize

// @f4 0x1418e71b0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkTaskScheduler_TaskInfo_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[24];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1418e71b0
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
}   // namespace ns_hkArray_hkTaskScheduler_TaskInfo_hkContainerHeapAllocator_setSize

// @f4 0x1418e7210  Havok/common/base/container/array/hkarray.inl:590
void hkArray_swap_ushort(uint64_t *self,uint64_t *a)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *self;
  *self = *a;
  *a = value2;
  value1 = *(uint32_t *)(self + 1);
  *(uint32_t *)(self + 1) = *(uint32_t *)(a + 1);
  *(uint32_t *)(a + 1) = value1;
  value1 = *(uint32_t *)((int64_t)self + 0xc);
  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)((int64_t)a + 0xc);
  *(uint32_t *)((int64_t)a + 0xc) = value1;
  return;
}

// @f4 0x1418e7240  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkTaskScheduler_TaskInfo_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *self;
  *self = *a;
  *a = value2;
  value1 = *(uint32_t *)(self + 1);
  *(uint32_t *)(self + 1) = *(uint32_t *)(a + 1);
  *(uint32_t *)(a + 1) = value1;
  value1 = *(uint32_t *)((int64_t)self + 0xc);
  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)((int64_t)a + 0xc);
  *(uint32_t *)((int64_t)a + 0xc) = value1;
  return;
}

// @f4 0x1418e7270  Havok/common/base/types/hkrefptr.inl:127
// src: PC_PDB_2019 0x1418e7270  hkTask* hkRefPtr<hkTask>::val() const
struct hkRefPtr_hkTask_val
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkRefPtr_hkTask_val::getPtr() const
{
    return ptr;
}

// @f4 0x1418e7280  Havok/common/base/container/localarray/hklocalarray.h:48
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkLocalArray_hkTaskScheduler_TaskDepth_wasReallocated(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m10 != apArg1->m0);
    return apArg2;
}
