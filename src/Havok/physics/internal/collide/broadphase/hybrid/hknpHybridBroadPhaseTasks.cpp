// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseTasks in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "havok_base.h"
#include <cstdint>
#include "shared/HashSlot.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "hkAabb16.h"
#include "fields/hknpHybridBroadPhaseTaskContext.h"
#include "fields/hknpHBPUpdateTreeTask.h"
#include "fields/hknpHBPTreeVsTreeTask.h"
#include "types/hkTask.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpSimulationContext.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hkTaskGraph.h"
#include "types/hknpBroadPhaseConfig.h"
#include "types/hknpHBPUpdateTreeTask.h"

// @f4 0x14191aa90  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseTasks.cpp:217
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpHybridBroadPhaseTaskContext_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = bufAlloc(n);
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}


template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;


class hknpHybridBroadPhaseTaskContext;
// Updates the broad phase for the bodies that moved.  src: PC_PDB_2019 (class name); fields src: reasoned
class hknpHBPUpdateDirtyBodiesTask : public hkTask {
public:
    HK_FORCE_INLINE hknpHBPUpdateDirtyBodiesTask(hknpHybridBroadPhaseTaskContext* context) : m_context(context) {}
    // src: PC_PDB_2019 (bound name)
    virtual void process();
    hknpHybridBroadPhaseTaskContext* m_context;    // +10
    unsigned char pad18[0x8];
};
// Rebuilds one tree of the broad phase.  src: PC_PDB_2019 (class name); fields src: reasoned
class hknpHBPUpdateTreeTask : public hkTask {
public:
    HK_FORCE_INLINE hknpHBPUpdateTreeTask(hknpHybridBroadPhaseTaskContext* context, int treeIndex) : m_context(context), m_treeIndex(treeIndex) {}
    // src: PC_PDB_2019 (bound name)
    virtual void process();
    hknpHybridBroadPhaseTaskContext* m_context;    // +10
    int m_treeIndex;                               // +18
    unsigned char pad1c[0x4];
};
// Finds the overlapping pairs between two trees.  src: PC_PDB_2019 (class name); fields src: reasoned
class hknpHBPTreeVsTreeTask : public hkTask {
public:
    HK_FORCE_INLINE hknpHBPTreeVsTreeTask(hknpHybridBroadPhaseTaskContext* context, int taskIndex) : m_context(context), m_taskIndex(taskIndex) {}
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpHBPTreeVsTreeTask();
    // src: PC_PDB_2019 (bound name)
    virtual void process();
    hknpHybridBroadPhaseTaskContext* m_context;    // +10
    int m_taskIndex;                               // +18
    unsigned char pad1c[0x24];
    hkInplaceArrayAligned16<hknpBodyIdPair, 24> m_newPairs;    // +40
};
// Finishes the broad phase update.  src: PC_PDB_2019 (class name); fields src: reasoned
class hknpHBPFinishUpdateTask : public hkTask {
public:
    HK_FORCE_INLINE hknpHBPFinishUpdateTask(hknpHybridBroadPhaseTaskContext* context) : m_context(context) {}
    // src: PC_PDB_2019 (bound name)
    virtual void process();
    hknpHybridBroadPhaseTaskContext* m_context;    // +10
    unsigned char pad18[0x8];
};
class hknpHybridBroadPhase;
class hknpBodyManager;
template <class T> class hkBlockStream;
// What the broad phase tasks share.  src: PC_PDB_2019 0x14191aa90 (class, fields)
class hknpHybridBroadPhaseTaskContext {
public:
    // src: PC_PDB_2019 (bound name)
    hknpHybridBroadPhaseTaskContext();
    hknpSimulationContext* m_simulationContext;              // +00
    hknpHybridBroadPhase* m_broadPhase;                      // +08
    hknpBody* m_bodies;                                      // +10
    const hkAabb16* m_previousAabbs;                         // +18
    hknpBodyManager* m_bodyManager;                          // +20
    hknpHBPUpdateDirtyBodiesTask* m_updateDirtyBodiesTask;   // +28
    hknpHBPUpdateTreeTask* m_updateTreeTaskPool[8];          // +30
    hknpHBPTreeVsTreeTask* m_treeVsTreeTaskPool[16];         // +70
    hknpHBPFinishUpdateTask* m_finishUpdateTask;             // +F0
    hkBlockStream<hknpBodyIdPair>* m_newPairsStream;         // +F8
};

// Makes the tasks once, so each step can reuse them.  src: PC_PDB_2019 0x14191aa90
hknpHybridBroadPhaseTaskContext::hknpHybridBroadPhaseTaskContext()
{
    m_updateDirtyBodiesTask = new hknpHBPUpdateDirtyBodiesTask(this);
    m_finishUpdateTask = new hknpHBPFinishUpdateTask(this);
    for (int i = 0; i < 8; i++) {
        m_updateTreeTaskPool[i] = new hknpHBPUpdateTreeTask(this, i);
    }
    for (int i = 0; i < 16; i++) {
        m_treeVsTreeTaskPool[i] = new hknpHBPTreeVsTreeTask(this, i);
    }
}
}   // namespace ns_hknpHybridBroadPhaseTaskContext_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14191ac10  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseTasks.cpp:232
typedef void (*Callback2V)(uint64_t, uint64_t);

void hknpHybridBroadPhaseTaskContext_dtor(int64_t self)
{
  uint64_t *value1;
  int64_t *value2;
  int64_t value3;

  value1 = *(uint64_t * *)&((fields::hknpHybridBroadPhaseTaskContext *)self)->m_updateDirtyBodiesTask;
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  value1 = *(uint64_t * *)&((fields::hknpHybridBroadPhaseTaskContext *)self)->m_finishUpdateTask;
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  value2 = (int64_t *)(self + 0x30);
  value3 = 8;
  do {
    value1 = (uint64_t *)*value2;
    if (value1 != (uint64_t *)0x0) {
      ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
    }
    value2 = value2 + 1;
    value3 = value3 + -1;
  } while (value3 != 0);
  value2 = (int64_t *)(self + 0x70);
  value3 = 0x10;
  do {
    value1 = (uint64_t *)*value2;
    if (value1 != (uint64_t *)0x0) {
      ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
    }
    value2 = value2 + 1;
    value3 = value3 + -1;
  } while (value3 != 0);
  return;
}

// @f4 0x14191b540  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseTasks.cpp:44
namespace ns_hknpHBPUpdateDirtyBodiesTask_process {
struct Object2;
struct Object;
struct hknpHBPUpdateDirtyBodiesTask;
struct hknpHybridBroadPhaseTaskContext;

struct Object2
{
    const char* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct hknpHBPUpdateDirtyBodiesTask
{
    uint8_t pad0[0x10];
    hknpHybridBroadPhaseTaskContext* m10;
};

class hknpHybridBroadPhase;
class hknpBodyManager;
struct hknpHybridBroadPhaseTaskContext
{
    uint8_t pad0[0x8];
    hknpHybridBroadPhase* m8;
    hknpBody* m10;
    uint8_t pad18[0x8];
    hknpBodyManager* m20;
};

extern int hkMonitorStream_m_instance;
extern int hkThreadNumber;
extern unsigned char str_Et[];
extern unsigned char str_TtPhysics[];
extern unsigned char str_TtCollide[];
extern unsigned char str_TtBroadPhase[];
extern void* imp_TlsGetValue[];
void* hknpBodyManager_prefetchActiveBodies(void*);
void* hknpHybridBroadPhase_updateDirtyBodies(void*, void*);

void hknpHBPUpdateDirtyBodiesTask_process(hknpHBPUpdateDirtyBodiesTask* apArg1)
{
    Object* result = ((Object * (*)(int))imp_TlsGetValue[0])(hkThreadNumber);
    Object* result2 = ((Object * (*)(int))imp_TlsGetValue[0])(hkMonitorStream_m_instance);
    if ((int)result > 0)
    {
        if (result2->m8 < result2->m18)
        {
            Object2* value3 = result2->m8;
            result2->m8->m0 = (const char*)str_TtPhysics;
            value3->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)&value3->m10;
        }
        if (result2->m8 < result2->m18)
        {
            Object2* value4 = result2->m8;
            result2->m8->m0 = (const char*)str_TtCollide;
            value4->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)&value4->m10;
        }
    }
    if (result2->m8 < result2->m18)
    {
        Object2* value5 = result2->m8;
        result2->m8->m0 = (const char*)str_TtBroadPhase;
        value5->m8 = (int)__rdtsc();
        result2->m8 = (Object2*)&value5->m10;
    }
    hknpBodyManager_prefetchActiveBodies(apArg1->m10->m20);
    hknpHybridBroadPhase_updateDirtyBodies(apArg1->m10->m8, apArg1->m10->m10);
    Object2* cur = result2->m8;
    void* end = result2->m18;
    if (cur < end)
    {
        Object2* value8 = cur;
        result2->m8->m0 = (const char*)str_Et;
        value8->m8 = (int)__rdtsc();
        result2->m8 = (Object2*)&value8->m10;
    }
    if ((int)result > 0)
    {
        if (result2->m8 < end)
        {
            Object2* value11 = result2->m8;
            result2->m8->m0 = (const char*)str_Et;
            value11->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)&value11->m10;
        }
        if (result2->m8 < result2->m18)
        {
            Object2* value12 = result2->m8;
            result2->m8->m0 = (const char*)str_Et;
            value12->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)&value12->m10;
        }
    }
}
}   // namespace ns_hknpHBPUpdateDirtyBodiesTask_process

// @f4 0x14191b6a0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseTasks.cpp:80


struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object2
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

extern int hkMonitorStream_m_instance;
extern int hkThreadNumber;
extern unsigned char str_Et[];
extern unsigned char str_TtPhysics[];
extern unsigned char str_TtCollide[];
extern unsigned char str_TtBroadPhase[];
extern void* (*imp_TlsGetValue)(int);
void hknpHybridBroadPhase_updateVolatileTree(void*, void*, int64_t);
void hknpHybridBroadPhase_updateNonVolatileTree(void*, void*, int64_t, int);

void hknpHBPUpdateTreeTask::process()
{
    void* tls1 = imp_TlsGetValue(hkThreadNumber);
    Object* result2 = (Object*)imp_TlsGetValue(hkMonitorStream_m_instance);
    int hasThread = (int)(intptr_t)tls1;
    Object2* cur;
    if (hasThread > 0)
    {
        cur = result2->m8;
        if (cur < result2->m18)
        {
            cur->m0 = str_TtPhysics;
            cur->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
        }
        cur = result2->m8;
        if (cur < result2->m18)
        {
            cur->m0 = str_TtCollide;
            cur->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
        }
    }
    cur = result2->m8;
    if (cur < result2->m18)
    {
        cur->m0 = str_TtBroadPhase;
        cur->m8 = (int)__rdtsc();
        result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
    }
    void* tree = *(void* *)&(this)->m_context;
    int32_t index = (this)->m_treeIndex;
    uint8_t* table = *(uint8_t**)((uint8_t*)tree + 8);
    void* body = *(void**)(table + index * 8 + 0x10);
    if (*(int*)((uint8_t*)body + 0x28) > 0)
    {
        if (*(uint8_t*)(table + index + 0x50) != 0)
        {
            hknpHybridBroadPhase_updateVolatileTree(table, *(void**)((uint8_t*)tree + 0x10), index);
        }
        else
        {
            if (*(uint8_t*)(table + index + 0x58) != 0)
            {
                hknpHybridBroadPhase_updateNonVolatileTree(table, *(void**)((uint8_t*)tree + 0x10), index, 0);
            }
        }
    }
    cur = result2->m8;
    void* limit = result2->m18;
    if (cur < limit)
    {
        cur->m0 = str_Et;
        cur->m8 = (int)__rdtsc();
        result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
    }
    if (hasThread > 0)
    {
        cur = result2->m8;
        if (cur < limit)
        {
            cur->m0 = str_Et;
            cur->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
        }
        cur = result2->m8;
        if (cur < result2->m18)
        {
            cur->m0 = str_Et;
            cur->m8 = (int)__rdtsc();
            result2->m8 = (Object2*)((uint8_t*)cur + 0x10);
        }
    }
}


// @f4 0x14191b820  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseTasks.cpp:133
namespace ns_hknpHBPTreeVsTreeTask_process {
extern const char str_Et[];  // src: STRING "Et"

struct hkMonitorStream  // src: PDB 1.10.155
{
    struct TimerCommand  // src: reasoned from the timer record
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        const char* m_commandAndMonitor;  // 0x00
        unsigned int m_time0;             // 0x08
        unsigned int m_time1;             // 0x0c
    };

    char* getEnd() { return m_end; }
    char* getCapacityMinus16() { return m_capacityMinus16; }
    bool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    void setEnd(char* ptr) { m_end = ptr; }

    char* m_start;            // 0x00
    char* m_end;              // 0x08
    char* m_capacity;         // 0x10
    char* m_capacityMinus16;  // 0x18
};

// The thread number and the monitor stream of the calling thread.
extern hkThreadLocalData<int> hkThreadNumber;                  // hkThreadNumber            // src: PDB 1.10.155
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;     // hkMonitorStream instance  // src: PDB 1.10.155

class hknpCollisionFilter;                // src: PDB 1.10.155


struct hkBlockStreamBase  // src: PDB 1.10.155
{
    class Stream
    {
    public:
        void* m_allocator;  // 0x00

        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks);
    };

    struct Writer
    {
        Writer() { m_blockStream = 0; }

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* allocator, hkBlockStreamBase::Stream* blockStreamPpu);
        void finalize();

        hkBlockStreamBase::Stream* m_blockStream;         // 0x00
        void* m_currentBlock;                             // 0x08
        int m_currentByteLocation;                        // 0x10
        int m_currentBlockNumElems;                       // 0x14
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;  // 0x18
        hkBool m_finalized;                               // 0x20
        int m_accessSize;                                 // 0x24
    };
};

// src: PC_PDB_2019 0x141919fa0
template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };
};

struct hknpModifierManager  // src: PDB 1.10.155
{
    std::aligned_storage<0x5e8, 8>::type m_modifierDispatchState;
    const hknpCollisionFilter* m_collisionFilter;
};

struct hknpWorld  // src: PDB 1.10.155
{
    std::aligned_storage<0x150, 16>::type m_worldState;
    hknpModifierManager* m_modifierManager;
};

class hknpSimulationThreadContext  // src: PDB 1.10.155
{
public:
    hknpWorld* m_world;
    std::aligned_storage<0x268, 8>::type m_simulationState;
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    std::aligned_storage<0x168, 8>::type m_threadState;
};

struct hknpSimulationContext  // src: PDB 1.10.155
{
    hkTaskGraph* m_taskGraph;                                 // 0x000
    int m_numCpuThreads;                               // 0x008
    int m_numSpuThreads;                               // 0x00c
    hknpSimulationThreadContext m_threadContexts[12];  // 0x010
};

struct hknpHybridBroadPhaseTaskContext  // src: PDB 1.10.155
{
    hknpSimulationContext* m_simulationContext;  // 0x00
    struct hknpHybridBroadPhase* m_broadPhase;   // 0x08
    hknpBody* m_bodies;                              // 0x10
    const hkAabb16* m_previousAabbs;             // 0x18
};

// src: PC_PDB_2019 0x141919fa0
template <typename TKey, typename TValue, typename TAabb>
class hknpHybridAabbTree
{
public:
    std::aligned_storage<0x20, 8>::type m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;

    static void queryTreeCollision(const hknpSimulationThreadContext& threadContext,
        const hknpCollisionFilter* filter,
        const hknpHybridAabbTree* treeA,
        const hknpHybridAabbTree* treeB,
        hkBlockStream<hknpBodyIdPair>::Writer* pairWriter,
        const hkAabb16* previousAabbs);
};

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> hknpHybridAabbTreeUI;


struct hknpHybridBroadPhase  // src: PDB 1.10.155
{
    virtual ~hknpHybridBroadPhase();

    const hknpBroadPhaseConfig* m_config;
    hknpHybridAabbTreeUI* m_trees[8];      // 0x10
    hkBool m_isTreeVolatile[8];            // 0x50
    hkBool m_isTreeDirty[8];               // 0x58
    int m_numLayers;                       // 0x60
    hkArray<int, hkContainerHeapAllocator> m_collideTreePairs;  // 0x68
};


class hknpHBPTreeVsTreeTask : public hkTask  // src: RTTI
{
public:
    virtual void process();  // src: PC_PDB_2019 0x14191b820

private:
    const hknpHybridBroadPhaseTaskContext* m_context;  // 0x10
    const int m_treePairIndex;                               // 0x18
    hkBlockStream<hknpBodyIdPair> m_bodyPairsStream;   // 0x20
};

void hknpHBPTreeVsTreeTask::process()  // src: PC_PDB_2019 0x14191b820
{
    const int threadNum = hkThreadNumber.getData();
    hkMonitorStream& mStream = *hkMonitorStream_m_instance.getData();

    if (threadNum > 0)
    {
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtPhysics";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtCollide";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    if (mStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h =
            reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
        h->m_commandAndMonitor = "TtBroadPhase";
        h->setTime();
        mStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    const hknpHybridBroadPhaseTaskContext* context = m_context;
    hknpHybridBroadPhase* bp = context->m_broadPhase;
    const hknpHybridAabbTreeUI* treeA = bp->m_trees[bp->m_collideTreePairs[2 * m_treePairIndex]];
    const hknpHybridAabbTreeUI* treeB = bp->m_trees[bp->m_collideTreePairs[2 * m_treePairIndex + 1]];
    hknpSimulationThreadContext* threadContext = &context->m_simulationContext->m_threadContexts[threadNum];

    m_bodyPairsStream.initBlockStream(threadContext->m_tempAllocator, false);

    if (treeA->m_numObjects > 0 && treeB->m_numObjects > 0)
    {
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtTreeVsTree";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }

        hkBlockStream<hknpBodyIdPair>::Writer pairWriter;
        pairWriter.setToEndOfStream(threadContext->m_tempAllocator, &m_bodyPairsStream);
        hknpHybridAabbTreeUI::queryTreeCollision(*threadContext,
            threadContext->m_world->m_modifierManager->m_collisionFilter,
            treeA, treeB, &pairWriter, m_context->m_previousAabbs);
        pairWriter.finalize();

        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = str_Et;
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    char* const end = mStream.getEnd();
    const char* const capacityMinus16 = mStream.getCapacityMinus16();
    if (end < capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h =
            reinterpret_cast<hkMonitorStream::TimerCommand*>(end);
        h->m_commandAndMonitor = str_Et;
        h->setTime();
        mStream.setEnd(reinterpret_cast<char*>(h + 1));
    }
    if (threadNum > 0)
    {
        if (mStream.getEnd() < capacityMinus16)
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = str_Et;
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = str_Et;
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}
}   // namespace ns_hknpHBPTreeVsTreeTask_process

// @f4 0x14191ba70  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseTasks.cpp:189
namespace ns_hknpHBPFinishUpdateTask_process {
extern unsigned long hkThreadNumber;
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

struct TimerRecord {
  const char *name;
  unsigned ticks;
};
struct Monitor {
  void *start;
  char *end;
  void *capacity;
  char *limit;
  void timer(const char *name) { timerAt(name, end, limit); }
  void timerAt(const char *name, char *cursor, char *cap) {
    TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
    if (cursor < cap) {
      command->name = name;
      command->ticks = static_cast<unsigned>(__rdtsc());
      end = reinterpret_cast<char *>(command + 1);
    }
  }
};

struct Stream;
extern void hkBlockStreamBase_Stream_append(Stream *, hkThreadLocalBlockStreamAllocator *,
                          Stream *);
extern void hkBlockStreamBase_Stream_clear(Stream *, hkThreadLocalBlockStreamAllocator *);
class hknpBodyManager;
extern void hknpBodyManager_updatePreviousAabbsOfActiveBodies(hknpBodyManager *);
struct Stream {
  char state[64];
};
struct hknpHBPTreeVsTreeTask {
  char taskHeader[32];
  Stream m_bodyPairsStream;
};
struct Thread {
  char simulation[0x270];
  hkThreadLocalBlockStreamAllocator *allocator;
  char commands[0x168];
};
struct hknpHybridBroadPhase {
  char trees[0x70];
  int m_collideTreePairs_m_size;
};
struct hknpHybridBroadPhaseTaskContext {
  struct SimulationContext {
    char taskGraph[16];
    Thread workers[12];
  };
  SimulationContext *m_simulationContext;
  hknpHybridBroadPhase *m_broadPhase;
  char taskData[0x10];
  hknpBodyManager *m_bodyManager;
  char updateTasks[0x48];
  hknpHBPTreeVsTreeTask *pairTasks[17];
  Stream *m_newPairsStream;
};
struct hknpHBPFinishUpdateTask {
  char taskData[16];
  hknpHybridBroadPhaseTaskContext *m_context;
};
void hknpHBPFinishUpdateTask_process(hknpHBPFinishUpdateTask *task) {
  int id =
      static_cast<int>(reinterpret_cast<hkLong>(TlsGetValue(hkThreadNumber)));
  Monitor *monitor = static_cast<Monitor *>(TlsGetValue(hkMonitorStream_m_instance));
  if (id > 0) {
    monitor->timer("TtPhysics");
    monitor->timer("TtCollide");
  }
  monitor->timer("TtBroadPhase");
  Thread &threadContext = task->m_context->m_simulationContext->workers[id];
  int count = task->m_context->m_broadPhase->m_collideTreePairs_m_size / 2;
  for (int i = 0; i < count; ++i) {
    hknpHBPTreeVsTreeTask *pair = task->m_context->pairTasks[i];
    hkBlockStreamBase_Stream_append(task->m_context->m_newPairsStream, threadContext.allocator, &pair->m_bodyPairsStream);
    hkBlockStreamBase_Stream_clear(&pair->m_bodyPairsStream, threadContext.allocator);
  }
  monitor->timer("TtUpdatePreviousAabbs");
  hknpBodyManager_updatePreviousAabbsOfActiveBodies(task->m_context->m_bodyManager);
  char *h = monitor->end;
  char *cap = monitor->limit;
  monitor->timerAt(str_Et, h, cap);
  monitor->timerAt(str_Et, monitor->end, cap);
  if (id > 0) {
    monitor->timerAt(str_Et, monitor->end, cap);
    monitor->timer(str_Et);
  }
}
}   // namespace ns_hknpHBPFinishUpdateTask_process

// @f4 0x14191bd00  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_TreePairState_hkAlgorithm_less_TreePairState {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive_TreePairState(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x14191bd00
void hkAlgorithm_quickSort_TreePairState_hkAlgorithm_less_TreePairState(void* pArr, int iSize, BSSortLess cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_TreePairState(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_TreePairState_hkAlgorithm_less_TreePairState

// @f4 0x14191bd40  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_TreeState_hkAlgorithm_less_TreeState {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive_TreeState_hkAlgorithm_less_TreeState(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x14191bd40
void hkAlgorithm_quickSort_TreeState_hkAlgorithm_less_TreeState(void* pArr, int iSize, BSSortLess cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_TreeState_hkAlgorithm_less_TreeState(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_TreeState_hkAlgorithm_less_TreeState

// @f4 0x14191bd60  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_TreePairState {
// src: PC_PDB_2019 0x14191bd60
namespace {
struct TreePairState {
    int first;
    int second;
    int third;
    int key;
};
}
namespace hkAlgorithm {
template <typename T> class less {};
template <typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <> void quickSortRecursive<TreePairState, less<TreePairState> >(TreePairState* pArr, int d, int h, less<TreePairState> cmpLess)
{
    int i, j;
    __declspec(align(16)) TreePairState str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (pArr[j].key > str.key) { j++; }
        while (str.key > pArr[i].key) { i--; }
        if (i >= j) {
            if (i != j) {
                __declspec(align(16)) TreePairState zal;
                TreePairState& pi = pArr[i];
                TreePairState& pj = pArr[j];
                zal = pi; pi = pj; pj = zal;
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
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_TreePairState

// @f4 0x14191bea0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_TreeState_hkAlgorithm_less_TreeState {
// src: PC_PDB_2019 0x14191bea0
// hkAlgorithm::quickSortRecursive<TreeState, hkAlgorithm::less<TreeState> >
// (Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridBroadPhaseTasks.cpp): Havok's in-place quicksort.

namespace
{
    // src: PC_PDB_2019 (TreeState, reduced: an id and the priority it is sorted by, highest first)
    struct TreeState
    {
        bool operator<(const TreeState& arOther) const { return m_priority > arOther.m_priority; }

        int m_id;           // 00
        int m_priority;     // 04
    };
}

namespace hkAlgorithm
{
    // src: Havok (hkAlgorithm::less)
    template <typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) const { return a < b; }
    };

    // src: Havok (hkAlgorithm::swap)
    template <typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }
}

// hkAlgorithm::quickSortRecursive<TreeState, hkAlgorithm::less<TreeState> > (Havok's algorithm), defined under its
// placeholder name: the instance's anonymous-namespace element type cannot be named from here.
void hkAlgorithm_quickSortRecursive_TreeState_hkAlgorithm_less_TreeState(TreeState* pArr, int d, int h, hkAlgorithm::less<TreeState> cmpLess)
{
    int i, j;
    TreeState str;

loop:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do
    {
        while (cmpLess(pArr[j], str))
            j++;
        while (cmpLess(str, pArr[i]))
            i--;

        if (i >= j)
        {
            if (i != j)
                hkAlgorithm::swap(pArr[i], pArr[j]);
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i)
        hkAlgorithm_quickSortRecursive_TreeState_hkAlgorithm_less_TreeState(pArr, d, i, cmpLess);
    if (j < h)
    {
        d = j;
        goto loop;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_TreeState_hkAlgorithm_less_TreeState

// @f4 0x14191c170  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkTask_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c170)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_hkTask_hkContainerTempAllocator_dtor

// @f4 0x14191c1d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkTaskGraph_Dependency_hkContainerTempAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_hkTaskGraph_Dependency_hkContainerTempAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkTaskGraph_Dependency_hkContainerTempAllocator_dtor

// @f4 0x14191c230  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_TreePairState_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c230)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_TreePairState_hkContainerTempAllocator_dtor

// @f4 0x14191c290  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_TreeState_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c290)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_TreeState_hkContainerTempAllocator_dtor

// @f4 0x14191c320  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkTask_26_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c320)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkInplaceArray_hkTask_26_hkContainerTempAllocator_dtor

// @f4 0x14191c380  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkTaskGraph_Dependency_56_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c380)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_hkTaskGraph_Dependency_56_hkContainerTempAllocator_dtor

// @f4 0x14191c3f0
namespace ns_hknpHBPTreeVsTreeTask_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct hknpHBPTreeVsTreeTask {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t m_context;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_bodyPairsStream_m_blockStreamPpu;
    uint64_t unk38;
    void* data;
    uint32_t m_bodyPairsStream_m_blocks_m_size;
    int32_t m_bodyPairsStream_m_blocks_m_capacityAndFlags;
};

void hknpHBPTreeVsTreeTask_dtor(hknpHBPTreeVsTreeTask* buffer)
{
    int32_t count = buffer->m_bodyPairsStream_m_blocks_m_capacityAndFlags;
    buffer->m_bodyPairsStream_m_blocks_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->m_bodyPairsStream_m_blocks_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hknpHBPTreeVsTreeTask_dtor

// @f4 0x14191c4d0
namespace ns_hknpHBPFinishUpdateTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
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
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpHBPFinishUpdateTask_scalar_deleting_dtor

// @f4 0x14191c5d0
namespace ns_hknpHBPUpdateDirtyBodiesTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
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
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpHBPUpdateDirtyBodiesTask_scalar_deleting_dtor

// @f4 0x14191c630
namespace ns_hknpHBPUpdateTreeTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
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
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpHBPUpdateTreeTask_scalar_deleting_dtor

// @f4 0x14191c690  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkTask_clearAndDeallocate {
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

void hkArrayBase_hkTask_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkTask_clearAndDeallocate

// @f4 0x14191c6f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_TreePairState_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14191c6f0)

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
}   // namespace ns_hkArrayBase_TreePairState_clearAndDeallocate

// @f4 0x14191c750  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_TreeState_clearAndDeallocate {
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

void hkArrayBase_TreeState_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_TreeState_clearAndDeallocate

// @f4 0x14191c7b0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_TreePairState_reserve {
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

// src: PC_PDB_2019 0x14191c7b0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int cap2 = 2 * capacity;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_TreePairState_reserve

// @f4 0x14191c800  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_TreeState_reserve {
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult {
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator;

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff
    };

    hkResult _reserve(hkMemoryAllocator& alloc, int n) {
        int capacity = m_capacityAndFlags & CAPACITY_MASK;
        if (capacity < n) {
            int cap2 = 2 * capacity;
            return hkArrayUtil::_reserve(alloc, this, n < cap2 ? cap2 : n, int(sizeof(T)));
        }
        return HK_SUCCESS;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace {
struct TreeState {
    uint8_t pad[8];
};
}

// src: PC_PDB_2019 0x14191c800
template hkResult hkArrayBase<TreeState>::_reserve(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_TreeState_reserve

// @f4 0x14191c8a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkTask_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c8a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_hkTask_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x14191c900  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkTaskGraph_Dependency_hkContainerTempAllocator {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator {
    static hkMemoryAllocator& get(const void*) {
        return hkContainerTempAllocator_s_alloc;
    }
};

class hkTaskGraph {
public:
    struct Dependency {
        uint32_t data;
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
    }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14191c900
template <>
void hkArray<hkTaskGraph::Dependency, hkContainerTempAllocator>::clearAndDeallocate() {
    this->_clearAndDeallocate(hkContainerTempAllocator::get(this));
}
}   // namespace ns_hkArray_clearAndDeallocate_hkTaskGraph_Dependency_hkContainerTempAllocator

// @f4 0x14191c960  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_TreePairState_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c960)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_TreePairState_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x14191c9c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_TreeState_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x14191c9c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_TreeState_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x14191ca90  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseTasks.cpp:179
void hkStringBuf_operator_assign_char(void*, const char*);

void hknpHBPFinishUpdateTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Broad phase: Export new pairs");
}

// @f4 0x14191caa0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseTasks.cpp:116
extern void hkStringBuf_printf(uint64_t, uint64_t, uint64_t, uint64_t);

void hknpHBPTreeVsTreeTask_getName(int64_t self,uint64_t nameOut)
{
  int64_t value1;
  int64_t value2;

  value2 = (int64_t)(((fields::hknpHBPTreeVsTreeTask *)self)->m_treePairIndex * 2);
  value1 = *(int64_t *)(*(int64_t *)(*(int64_t *)&((fields::hknpHBPTreeVsTreeTask *)self)->m_context + 8) + 0x68);
  hkStringBuf_printf((uint64_t)(nameOut), (uint64_t)("Broad phase: Collide layers %i vs %i"), (uint64_t)(*(uint32_t *)(value1 + value2 * 4)), (uint64_t)(*(uint32_t *)(value1 + 4 + value2 * 4)));
  return;
}

// @f4 0x14191cad0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseTasks.cpp:34
void hkStringBuf_operator_assign_char(void*, const char*);

void hknpHBPUpdateDirtyBodiesTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Broad phase: Update dirty bodies");
}

// @f4 0x14191cae0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseTasks.cpp:69
namespace ns_hknpHBPUpdateTreeTask_getName {


void hkStringBuf_printf(void*, const char*, int);

void hknpHBPUpdateTreeTask_getName(hknpHBPUpdateTreeTask* apArg1, void* nameOut)
{
    hkStringBuf_printf(nameOut, "Broad phase: Update layer %i", apArg1->m_treeIndex);
}
}   // namespace ns_hknpHBPUpdateTreeTask_getName

// @f4 0x14191cb00  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_TreePairState_getSize {
// src: PC_PDB_2019 0x14191cb00  int hkArrayBase<`anonymous namespace'::TreeState>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_TreePairState_getSize

// @f4 0x14191cb10  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_TreeState_getSize {
// src: PC_PDB_2019 0x14191cb10  int hkArrayBase<`anonymous namespace'::TreeState>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_TreeState_getSize

// @f4 0x14191cb20  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_TreePairState_hkContainerTempAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14191cb20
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
}   // namespace ns_hkArray_TreePairState_hkContainerTempAllocator_reserve

// @f4 0x14191cb80  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_TreeState_hkContainerTempAllocator_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern void* hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArray_TreeState_hkContainerTempAllocator_reserve(HashTable* table, HashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, &hkContainerTempAllocator_s_alloc, (LocalHashTable*)table, size, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_TreeState_hkContainerTempAllocator_reserve
