// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <emmintrin.h>
#include <cstddef>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/StackAlloc.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hknpSimulation.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hkTask.h"
#include "types/hknpPrepareNarrowPhaseTask.h"
#include "types/hknpPrepare2ndRoundNarrowPhaseTask.h"
#include "types/hknpBuildConstraintJacobiansTask.h"
#include "types/hknpBodyIdPair.h"
#include "hknpCollisionTypes.h"
#include "types/hknpSimulationContext.h"
#include "types/hknpCollisionCacheManager.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"

// @f4 0x141778ef0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.cpp:29
namespace ns_hknpMultithreadedSimulation_ctor {
class hknpConstraintAtomSolverSetup
{
public:
    struct ConstraintStates
    {
        ConstraintStates() throw();
        char data[24];
    };
    struct ConstraintGroups
    {
        ConstraintGroups() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
        void* m_data;
        int m_size;
        int m_capacityAndFlags;
    };
};

template <class T>
struct hkBlockStream
{
    hkBlockStream() throw() : m_blocks(m_inplace), m_numBlocks(0), m_capacityAndFlags(0x80000018) {}
    char m_pad[0x20];
    void** m_blocks;                    // +0x20
    int m_numBlocks;                    // +0x28
    int m_capacityAndFlags;             // +0x2c
    char m_pad30[0x10];
    void* m_inplace[24];                // +0x40
};

class hknpSolverData;
class hknpNarrowPhaseTask;
class hknpPrepareConstraintsTask;
class hknpSolverTask;

template <class T>
struct hkRefPtr
{
    hkRefPtr() : m_pntr(0) {}
    T* m_pntr;
};

class hknpMultithreadedSimulation : public hknpSimulation
{
public:
    hknpMultithreadedSimulation() throw();

    int m_nextStage;                                                        // 0x08
    hkBlockStream<hknpBodyIdPair> m_newBroadPhasePairs;                     // 0x10
    hknpConstraintAtomSolverSetup::ConstraintStates m_constraintStates;     // 0x110
    hknpConstraintAtomSolverSetup::ConstraintGroups m_activeConstraintGroups;       // 0x128
    hknpConstraintAtomSolverSetup::ConstraintGroups m_reactivatedConstraintGroups;  // 0x138
    char pad148[8];
    hknpSolverData* m_solverData;                                           // 0x150
    hkRefPtr<hknpPrepareNarrowPhaseTask> m_prepareNarrowPhaseTask;          // 0x158
    hkRefPtr<hknpNarrowPhaseTask> m_narrowPhaseTask;
    hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask> m_prepare2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpPrepareConstraintsTask> m_prepareConstraintsTask;
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_buildConstraintsTask;
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_2ndRoundBuildConstraintsTask;
    hkRefPtr<hknpSolverTask> m_solverTask;                                  // 0x190
};

// src: PC_PDB_2019 0x141778ef0
hknpMultithreadedSimulation::hknpMultithreadedSimulation() throw()
    : m_nextStage(0)
{
}
}   // namespace ns_hknpMultithreadedSimulation_ctor

// @f4 0x141778fb0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.cpp:680
namespace ns_hknpMultithreadedSimulation_collide {
// src: PC_PDB_2019 0x141778fb0

class hknpSolverData;


class hknpMultithreadedSimulation
{
public:
    virtual void collide(hknpSimulationContext& simulationContext, hknpSolverData*& solverDataOut);

protected:
    hknpSolverData* collideStage1(hknpSimulationThreadContext const& threadContext, hknpSimulationContext& simulationContext);
    hknpSolverData* collideStage2(hknpSimulationThreadContext const& threadContext, hknpSimulationContext& simulationContext);
    hknpSolverData* collideStage3(hknpSimulationThreadContext const& threadContext, hknpSimulationContext& simulationContext);

    int m_collideStage;
};

void hknpMultithreadedSimulation::collide(hknpSimulationContext& simulationContext, hknpSolverData*& solverDataOut)
{
    hknpSimulationThreadContext* pThreadContext = simulationContext.getThreadContext();

    hknpSolverData* pSolverData = nullptr;

    switch (m_collideStage)
    {
    case 0:
        pSolverData = collideStage1(*pThreadContext, simulationContext);
        break;

    case 1:
        pSolverData = collideStage2(*pThreadContext, simulationContext);
        break;

    case 2:
        pSolverData = collideStage3(*pThreadContext, simulationContext);
        break;

    default:
        return;
    }

    if (pSolverData)
        solverDataOut = pSolverData;
}
}   // namespace ns_hknpMultithreadedSimulation_collide

// @f4 0x141779030  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.cpp:857
namespace ns_hknpMultithreadedSimulation_solve {
class hknpSolverData;

class hknpSimulationContext
{
public:
	hknpSimulationThreadContext* getThreadContext();
	struct Shared { uint64_t unk00; int m_numThreads; }* m_shared;  // 00
};

class hknpMultithreadedSimulation
{
public:
	virtual void solve(hknpSimulationContext& simulationContext, hknpSolverData* solverData);
protected:
	void solveStage1(hknpSimulationThreadContext* tl, hknpSimulationContext& simulationContext, hknpSolverData* solverData);
	void solveStage2(hknpSimulationThreadContext* tl, hknpSimulationContext& simulationContext, hknpSolverData* solverData);
	int m_stage;  // 08
};

// src: PC_PDB_2019 0x141779030
void hknpMultithreadedSimulation::solve(hknpSimulationContext& simulationContext, hknpSolverData* solverData)
{
	hknpSimulationThreadContext* tl = simulationContext.getThreadContext();
	switch (m_stage) {
	case 3:
		solveStage1(tl, simulationContext, solverData);
		if (simulationContext.m_shared->m_numThreads != 0)
			break;
	case 4:
		solveStage2(tl, simulationContext, solverData);
		break;
	}
}
}   // namespace ns_hknpMultithreadedSimulation_solve

// @f4 0x1417790b0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.cpp:89
void hknpMultithreadedSimulation_checkConsistencyOfCollisionCaches(void*, int, int);

void hknpMultithreadedSimulation_checkConsistency(void* apArg1, void* apArg2, int apArg3)
{
    hknpMultithreadedSimulation_checkConsistencyOfCollisionCaches(apArg2, apArg3, 0);
}

// @f4 0x141779f70  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.cpp:561
namespace ns_hknpMultithreadedSimulation_collideStage2 {
class hknpSolverData;
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
  struct Accessor {
    hknpThreadSafetyCheck &owner;
    Accessor(hknpThreadSafetyCheck &check) : owner(check) {
      owner.acquireReadAccess();
    }
    ~Accessor() { owner.releaseReadAccess(); }
  };
};
struct hknpWorld {
  char managers[288];
  struct ConstraintManager {
    char constraints[32];
    unsigned m_numAllocatedConstraints;
  } m_constraintManager;
  char collisionSetup[172];
  hknpCollisionCacheManager *m_collisionCacheManager;
  char dynamics[1176];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  unsigned getNumConstraints() const {
    hknpThreadSafetyCheck::Accessor read(m_threadSafetyCheck);
    unsigned count = m_constraintManager.m_numAllocatedConstraints;

    return count;
  }
};
class hknpSimulationThreadContext {
public:
  hkPadSpu<hknpWorld *> m_world;
};
struct hkTaskGraph {
  struct TaskInfo {
    hkRefPtr<hkTask> m_task;
    int m_multiplicity;
  };
  hkArray<TaskInfo> m_tasks;
  __forceinline unsigned short addTask(hkTask *task, int multiplicity) {
    unsigned short id = (unsigned short)m_tasks.getSize();
    TaskInfo &info = m_tasks.expandOne();
    info.m_task = task;
    info.m_multiplicity = multiplicity;
    return id;
  }
};
class hknpSimulationContext {
public:
  hkTaskGraph *m_taskGraph;
  int m_numCpuThreads;
};
class hknpNarrowPhaseTask : public hkTask {
public:
  char taskState[274];
  hkBool m_waitForCacheDeactivation;
};
class hknpMultithreadedSimulation {
  void *dispatch;
  int m_nextStage;
  char collisionStreams[324];
  hknpSolverData *m_solverData;
  hkRefPtr<hkTask> m_prepareNarrowPhaseTask, m_narrowPhaseTask;
  hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask> m_prepare2ndRoundNarrowPhaseTask;
  hkRefPtr<hknpNarrowPhaseTask> m_2ndRoundNarrowPhaseTask;
  hkRefPtr<hkTask> m_prepareConstraintsTask, m_buildConstraintsTask,
      m_2ndRoundBuildConstraintsTask;

protected:
  hknpSolverData *collideStage2(const hknpSimulationThreadContext &,
                                hknpSimulationContext &);
  hknpSolverData *collideStage3(const hknpSimulationThreadContext &,
                                hknpSimulationContext &);
  void processNarrowPhaseResults(hknpSimulationContext &,
                                 hknpCollisionCacheManager &, hknpSolverData &);
};

// src: PC_PDB_2019 0x141779f70
hknpSolverData *hknpMultithreadedSimulation::collideStage2(
    const hknpSimulationThreadContext &threadContext,
    hknpSimulationContext &simulationContext) {
  if (!m_2ndRoundNarrowPhaseTask->m_waitForCacheDeactivation) {
    m_nextStage = 2;
    return collideStage3(threadContext, simulationContext);
  }
  processNarrowPhaseResults(simulationContext,
                            *threadContext.m_world->m_collisionCacheManager,
                            *m_solverData);
  m_prepare2ndRoundNarrowPhaseTask->m_runningInParallelWithFirstRound = false;
  m_prepare2ndRoundNarrowPhaseTask->process();
  int numThreads = simulationContext.m_numCpuThreads;
  simulationContext.m_taskGraph->addTask(m_2ndRoundNarrowPhaseTask.val(),
                                         numThreads);
  if (m_prepareConstraintsTask) {
    int count = hkMath::min2(numThreads,
                             int(threadContext.m_world->getNumConstraints()));
    if (count)
      simulationContext.m_taskGraph->addTask(
          m_2ndRoundBuildConstraintsTask.val(), count);
  }
  m_nextStage = 2;
  return m_solverData;
}
}   // namespace ns_hknpMultithreadedSimulation_collideStage2

// @f4 0x14177a1f0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.cpp:606
namespace ns_hknpMultithreadedSimulation_collideStage3 {
struct Object;
struct Object2;
struct hknpSimulationThreadContext;
struct hknpMultithreadedSimulation;
struct hknpWorld;
struct hknpCollisionCacheManager;
struct hkMemoryAllocator;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    const char* m10; // +0x10
    unsigned char m18; // +0x18
};

struct hknpSimulationThreadContext
{
    hknpWorld* m_world; // +0x0
    uint8_t pad8[0x270];
    hkThreadLocalBlockStreamAllocator* m_heapAllocator; // +0x278
};

class hknpSolverData;
struct hknpMultithreadedSimulation
{
    uint8_t pad0[0x8];
    int m_nextStage; // +0x8
    uint8_t padc[0x104];
    unsigned char m110; // +0x110
    uint8_t pad111[0x17];
    void* m_activeConstraintGroups_m_data; // +0x128
    int m_activeConstraintGroups_m_size; // +0x130
    int m_activeConstraintGroups_m_capacityAndFlags; // +0x134
    void* m_reactivatedConstraintGroups_m_data; // +0x138
    int m_reactivatedConstraintGroups_m_size; // +0x140
    int m_reactivatedConstraintGroups_m_capacityAndFlags; // +0x144
    uint8_t pad148[0x8];
    hknpSolverData* m_solverData; // +0x150
    hknpSolverData* collideStage3(const hknpSimulationThreadContext& apArg2, void* apArg3);
};

struct hknpWorld
{
    uint8_t pad0[0x1f0];
    hknpCollisionCacheManager* m_collisionCacheManager; // +0x1f0
    uint8_t pad1f8[0x498];
    unsigned char m690; // +0x690
};

struct hknpCollisionCacheManager
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0xff];
    unsigned char m500; // +0x500
    uint8_t pad501[0x4ff];
    unsigned char ma00; // +0xa00
    uint8_t pada01[0x7];
    int m_crossGridCacheStream_m_numTotalElements; // +0xa08
    uint8_t pada0c[0xf4];
    unsigned char mb00; // +0xb00
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};


extern int hkMonitorStream_m_instance;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hknpThreadSafetyCheck_acquireReadAccess(void*);
void* hknpThreadSafetyCheck_releaseReadAccess(void*);
void* hkBlockStreamBase_Stream_reset(void*, void*);
void* hkBlockStreamBase_Stream_append(void*, void*, void*);
void* hknpMultithreadedSimulation_processNarrowPhaseResults(void*, void*, void*, void*);
void* hknpMultithreadedSimulation_process2ndRoundNarrowPhaseResults(void*, void*, void*, void*);
void* hknpConstraintAtomSolverSetup_ConstraintStates_clearAndDeallocate(void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

hknpSolverData* hknpMultithreadedSimulation::collideStage3(const hknpSimulationThreadContext& threadContext, void* simulationContext)
{
    Object* result = TlsGetValue(hkMonitorStream_m_instance);
    if (result->m8 < result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "LtPostCollide";
        value2->m10 = "StCopyCacheStreams";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m18;
    }
    hknpWorld* value3 = threadContext.m_world;
    hknpCollisionCacheManager* value4 = threadContext.m_world->m_collisionCacheManager;
    hknpMultithreadedSimulation_processNarrowPhaseResults(this, simulationContext, threadContext.m_world->m_collisionCacheManager, m_solverData);
    hknpMultithreadedSimulation_process2ndRoundNarrowPhaseResults(this, simulationContext, value4, m_solverData);
    hknpThreadSafetyCheck_acquireReadAccess(&value3->m690);
    hknpThreadSafetyCheck_releaseReadAccess(&value3->m690);
    if (value4->m_crossGridCacheStream_m_numTotalElements != 0)
    {
        hkBlockStreamBase_Stream_append(&value4->m400, threadContext.m_heapAllocator, &value4->ma00);
        hkBlockStreamBase_Stream_append(&value4->m500, threadContext.m_heapAllocator, &value4->mb00);
        hkBlockStreamBase_Stream_reset(&value4->ma00, threadContext.m_heapAllocator);
        hkBlockStreamBase_Stream_reset(&value4->mb00, threadContext.m_heapAllocator);
    }
    hknpConstraintAtomSolverSetup_ConstraintStates_clearAndDeallocate(&m110);
    int value14 = m_activeConstraintGroups_m_capacityAndFlags;
    m_activeConstraintGroups_m_size = 0;
    if (value14 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_activeConstraintGroups_m_data, ((value14 & 0x3fffffff) + (value14 & 0x3fffffff) * 2) * 4);
    }
    m_activeConstraintGroups_m_data = 0;
    m_activeConstraintGroups_m_capacityAndFlags = 0x80000000;
    int value16 = (&m_reactivatedConstraintGroups_m_capacityAndFlags)[0];
    m_reactivatedConstraintGroups_m_size = 0;
    if (value16 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_reactivatedConstraintGroups_m_data, ((value16 & 0x3fffffff) + (value16 & 0x3fffffff) * 2) * 4);
    }
    m_reactivatedConstraintGroups_m_data = 0;
    m_reactivatedConstraintGroups_m_capacityAndFlags = 0x80000000;
    m_nextStage = 3;
    if (result->m8 < result->m18)
    {
        Object2* value18 = result->m8;
        result->m8->m0 = "lt";
        value18->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value18->m10;
    }
    return m_solverData;
}
}   // namespace ns_hknpMultithreadedSimulation_collideStage3

// @f4 0x14177af40  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.cpp:726
namespace ns_hknpMultithreadedSimulation_solveStage1 {
class hknpSimulationThreadContext;
class hknpSolverData;
struct Object;
struct Object2;
struct hkMemoryAllocator;
struct hknpMultithreadedSimulation;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    uint8_t pad20[0x38];
    hkMemoryAllocator* m58; // +0x58
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* blockAlloc(int);
};

class hknpSolverTask;
struct hknpMultithreadedSimulation
{
    uint8_t pad0[0x8];
    int m_nextStage; // +0x8
    uint8_t padc[0x184];
    void* m_solverTask; // +0x190
    void solveStage1(hknpSimulationThreadContext* apArg2, void* apArg3, hknpSolverData* apArg4);
};

extern int hkMemoryRouter_s_memoryRouter;
extern int hkMonitorStream_m_instance;
void* hknpSolverTask_ctor(void*, void*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hknpMultithreadedSimulation::solveStage1(hknpSimulationThreadContext* threadContext, void* simulationContext, hknpSolverData* solverData)
{
    Object* result = TlsGetValue(hkMonitorStream_m_instance);
    if (result->m8 < result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtPreSolve";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    Object* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result3 = result2->m58->blockAlloc(0xc0);
    void* value7;
    if (result3 != 0)
    {
        void* result4 = hknpSolverTask_ctor(result3, simulationContext, solverData);
        value7 = result4;
    }
    else
    {
        value7 = 0;
    }
    if (m_solverTask != 0 && m_solverTask != value7)
    {
        HkRemoveReference(m_solverTask);
    }
    m_solverTask = value7;
    m_nextStage = 4;
    if (result->m8 < result->m18)
    {
        Object2* value8 = result->m8;
        result->m8->m0 = "Et";
        value8->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value8->m10;
    }
}
}   // namespace ns_hknpMultithreadedSimulation_solveStage1

// @f4 0x14177bab0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.cpp:59
namespace ns_hknpMultithreadedSimulation_checkConsistencyOfCollisionCaches {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1f0];
    Object2* m1f0; // +0x1f0
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
    uint8_t pad101[0xff];
    unsigned char m200; // +0x200
    uint8_t pad201[0xff];
    unsigned char m300; // +0x300
    uint8_t pad301[0xff];
    unsigned char m400; // +0x400
    uint8_t pad401[0xff];
    unsigned char m500; // +0x500
    uint8_t pad501[0x70f];
    unsigned char mc10; // +0xc10
    uint8_t padc11[0xf];
    unsigned char mc20; // +0xc20
};

void hknpSimulation_checkConsistencyOfCacheGrids(Object*, int, void*, void*, void*, __int64, unsigned char);
void hknpSimulation_checkConsistencyOfCacheStream(Object*, int, void*, void*, unsigned char);

class hknpMultithreadedSimulation
{
public:
    static void checkConsistencyOfCollisionCaches(Object* world, int checkFlags, bool allowNewGridsToBeInvalid);
};

// src: PC_PDB_2019 0x14177bab0
void hknpMultithreadedSimulation::checkConsistencyOfCollisionCaches(Object* world, int checkFlags, bool allowNewGridsToBeInvalid)
{
    hknpSimulation_checkConsistencyOfCacheGrids(world, checkFlags, world->m1f0, &world->m1f0->m100, &world->m1f0->mc10, 0, 0);
    hknpSimulation_checkConsistencyOfCacheStream(world, checkFlags, &world->m1f0->m400, &world->m1f0->m500, 0);
    if (allowNewGridsToBeInvalid != 0)
    {
        hknpSimulation_checkConsistencyOfCacheStream(world, checkFlags, &world->m1f0->m200, &world->m1f0->m300, 1);
        return;
    }
    hknpSimulation_checkConsistencyOfCacheGrids(world, checkFlags, &world->m1f0->m200, &world->m1f0->m300, &world->m1f0->mc20, 0, 1);
}
}   // namespace ns_hknpMultithreadedSimulation_checkConsistencyOfCollisionCaches

// @f4 0x14177bcc0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hknpNarrowPhaseTask_ThreadOutput {
namespace hkTrait { template <int N> struct TraitBool {}; }

struct hknpNarrowPhaseTask
{
    struct ThreadOutput
    {
        ~ThreadOutput();
        char data[0x710];
    };
};

class hkArrayUtil
{
public:
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x14177bcc0
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
    for (int i = n - 1; i >= 0; i--)
        t[i].~T();
}

template void hkArrayUtil::destruct<hknpNarrowPhaseTask::ThreadOutput>(hknpNarrowPhaseTask::ThreadOutput*, int, hkTrait::TraitBool<0>);
}   // namespace ns_hkArrayUtil_destruct_hknpNarrowPhaseTask_ThreadOutput

// @f4 0x14177bd00  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkBlockStreamBase_Range {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14177bd00)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkBlockStreamBase_Range(int n, const char*) {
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
}   // namespace ns_hkAllocateStack_hkBlockStreamBase_Range

// @f4 0x14177bd50  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpCsContactJacRange {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14177bd50)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hknpCsContactJacRange(int n, const char*) {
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
}   // namespace ns_hkAllocateStack_hknpCsContactJacRange

// @f4 0x14177bda0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkBlockStreamBase_Range {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14177bda0)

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

void hkDeallocateStack_hkBlockStreamBase_Range(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkBlockStreamBase_Range

// @f4 0x14177be10  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpCsContactJacRange {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14177be10)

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

void hkDeallocateStack_hknpCsContactJacRange(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hknpCsContactJacRange

// @f4 0x14177c0a0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hknpCsContactJacRange_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

template <class T>
class hkLocalArray;

class hknpCsContactJacRange;


template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return static_cast<T*>(lifo->fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}


template <class T, class Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x14177c0a0
template <>
hkLocalArray<const hknpCsContactJacRange*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<const hknpCsContactJacRange*>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace ns_hkLocalArray_hknpCsContactJacRange_ctor

// @f4 0x14177c260  Havok/common/base/monitor/hkMonitorStream.inl:295
namespace ns_hkTimeFunctionHelper_ctor {
extern uint32_t hkMonitorStream_m_instance;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkTimeFunctionHelper_ctor(uint64_t *self)
{
  uint64_t value1;

  value1 = (uint64_t)TlsGetValue((uint32_t)(hkMonitorStream_m_instance));
  *self = value1;
  return self;
}
}   // namespace ns_hkTimeFunctionHelper_ctor

// @f4 0x14177c340  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkBlockStreamBase_Range_hkContainerHeapAllocator_dtor_hknpMultithreadedSimulation {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c340)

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
}   // namespace ns_hkArray_hkBlockStreamBase_Range_hkContainerHeapAllocator_dtor_hknpMultithreadedSimulation

// @f4 0x14177c3a0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpCsContactJacRange_hkContainerHeapAllocator_dtor_hknpMultithreadedSimulation {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c3a0)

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
}   // namespace ns_hkArray_hknpCsContactJacRange_hkContainerHeapAllocator_dtor_hknpMultithreadedSimulation

// @f4 0x14177c400  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_ConstraintGroup {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14177c400)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_dtor_ConstraintGroup

// @f4 0x14177c460  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpConstraintAtomSolverSetup_ConstraintState_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c460)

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
}   // namespace ns_hkArray_dtor_hknpConstraintAtomSolverSetup_ConstraintState_hkContainerHeapAllocator

// @f4 0x14177c4c0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpNarrowPhaseTask {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c4c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_dtor_hknpNarrowPhaseTask

// @f4 0x14177c520  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpNarrowPhaseTask_NewPairSubTask_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c520)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[16];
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
}   // namespace ns_hkArray_hknpNarrowPhaseTask_NewPairSubTask_hkContainerHeapAllocator_dtor

// @f4 0x14177c580  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpNarrowPhaseTask_ThreadOutput_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x14177c580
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

namespace hknpNarrowPhaseTask
{
	class ThreadOutput
	{
	public:
		~ThreadOutput();

		char m_pad[1808];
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

// src: PC_PDB_2019 0x14177c580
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
template hkArrayOut<hknpNarrowPhaseTask::ThreadOutput, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_hknpNarrowPhaseTask_ThreadOutput_hkContainerHeapAllocator_dtor

// @f4 0x14177c680  Havok/common/base/container/blockstream/hkblockstream.inl:33
namespace ns_hkBlockStream_unsigned_char_dtor {
struct Object;
struct hkMemoryAllocator;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkBlockStream_unsigned_char_dtor(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m20, (value & 0x3fffffff) * 8);
        apArg1->m20 = 0;
        apArg1->m2c = 0x80000000;
        return;
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
}
}   // namespace ns_hkBlockStream_unsigned_char_dtor

// @f4 0x14177c870  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpBuildConstraintJacobiansTask_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpBuildConstraintJacobiansTask_dtor

// @f4 0x14177c8d0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpNarrowPhaseTask_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpNarrowPhaseTask_dtor

// @f4 0x14177c930  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpPrepare2ndRoundNarrowPhaseTask_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpPrepare2ndRoundNarrowPhaseTask_dtor

// @f4 0x14177c990  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpPrepareConstraintsTask_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpPrepareConstraintsTask_dtor

// @f4 0x14177c9f0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpPrepareNarrowPhaseTask_dtor {
class hknpPrepareNarrowPhaseTask {
public:
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void getClassType() {}
    // Called when the last reference is dropped.
    virtual void OnLastRelease() {}

    union {
        long refCountAndFlags;
        struct {
            uint16_t refCount;
            uint16_t flags;
        };
    };
};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    ~hkRefPtr();
};

// src: PC_PDB_2019 0x14177c9f0
template <typename T>
hkRefPtr<T>::~hkRefPtr()
{
    T* obj = m_pntr;
    if (obj && obj->flags != 0) {
        long expected;
        long desired;
        do {
            expected = obj->refCountAndFlags;
            desired = static_cast<long>(
                (static_cast<uint32_t>(expected) & 0xffff0000u) |
                (static_cast<uint32_t>(expected - 1) & 0xffffu));
        } while (_InterlockedCompareExchange(&obj->refCountAndFlags, desired, expected) != expected);
        if ((desired & 0xffff) == 0) {
            obj->OnLastRelease();
        }
    }
    m_pntr = nullptr;
}

template class hkRefPtr<hknpPrepareNarrowPhaseTask>;
}   // namespace ns_hkRefPtr_hknpPrepareNarrowPhaseTask_dtor

// @f4 0x14177ca50  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpSolverTask_dtor {


template <class T>
class hkRefPtr {
public:
    ~hkRefPtr();
    T* m_pntr;
};

class hknpSolverTask : public hkReferencedObject {};

// src: PC_PDB_2019 0x14177ca50
template <>
hkRefPtr<hknpSolverTask>::~hkRefPtr() {
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = 0;
}
}   // namespace ns_hkRefPtr_hknpSolverTask_dtor

// @f4 0x14177cab0
namespace ns_hknpConstraintAtomSolverSetup_ConstraintGroups_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14177cab0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hknpConstraintAtomSolverSetup_ConstraintGroups_dtor

// @f4 0x14177cb10
namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14177cb10)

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
}   // namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_dtor

// @f4 0x14177d260  Havok/physics/physics/dynamics/simulation/multithreaded/hknpConstraintSetupTask.h:66
namespace ns_hknpBuildConstraintJacobiansTask_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpBuildConstraintJacobiansTask_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpBuildConstraintJacobiansTask_operator_new

// @f4 0x14177d290  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.h:157
namespace ns_hknpNarrowPhaseTask_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpNarrowPhaseTask_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpNarrowPhaseTask_operator_new

// @f4 0x14177d2c0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpPrepare2ndRoundNarrowPhaseTask.h:26
namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpPrepare2ndRoundNarrowPhaseTask_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_operator_new

// @f4 0x14177d2f0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpConstraintSetupTask.h:29
namespace ns_hknpPrepareConstraintsTask_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpPrepareConstraintsTask_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpPrepareConstraintsTask_operator_new

// @f4 0x14177d320  Havok/physics/physics/dynamics/simulation/multithreaded/hknpPrepareNarrowPhaseTask.h:20
namespace ns_hknpPrepareNarrowPhaseTask_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpPrepareNarrowPhaseTask_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpPrepareNarrowPhaseTask_operator_new

// @f4 0x14177d350  Havok/physics/physics/dynamics/simulation/multithreaded/hknpSolverTask.h:44
namespace ns_hknpSolverTask_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpSolverTask_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpSolverTask_operator_new

// @f4 0x14177d380  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.h:116
namespace ns_hknpNarrowPhaseTask_ThreadOutput_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadContext
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hknpNarrowPhaseTask_ThreadOutput_operator_delete(void* p)
{
    if (p != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext* context = (ThreadContext*)tls;
        Object* allocator = (Object*)context->unk58;
        void* vtable = *(void**)allocator;
        ((void (*)(Object*, void*, uint32_t))*(void**)((char*)vtable + 0x10))(allocator, p, 0x710);
    }
}
}   // namespace ns_hknpNarrowPhaseTask_ThreadOutput_operator_delete

// @f4 0x14177d3c0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.h:32
namespace ns_hknpMultithreadedSimulation_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpMultithreadedSimulation_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x1a0));
  }
  return;
}
}   // namespace ns_hknpMultithreadedSimulation_operator_delete

// @f4 0x14177d400  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.h:157
namespace ns_hknpNarrowPhaseTask_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpNarrowPhaseTask_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpNarrowPhaseTask_operator_delete

// @f4 0x14177d470  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hknpNarrowPhaseTask_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14177d470
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpNarrowPhaseTask_operator_assign

// @f4 0x14177d500  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hknpPrepare2ndRoundNarrowPhaseTask_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14177d500
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpPrepare2ndRoundNarrowPhaseTask_operator_assign

// @f4 0x14177d590  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hknpSolverTask_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14177d590
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpSolverTask_operator_assign

// @f4 0x14177d6d0
namespace ns_hknpNarrowPhaseTask_ThreadOutput_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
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
    void* unk58;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(uint64_t* pointer, uint32_t size);
};

void hknpNarrowPhaseTask_ThreadOutput_dtor();

void* hknpNarrowPhaseTask_ThreadOutput_scalar_deleting_dtor(uint64_t* pointer, uint32_t flags)
{
    hknpNarrowPhaseTask_ThreadOutput_dtor();
    if ((flags & 1) != 0 && pointer != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)threadData->unk58;
        allocator->blockFree(pointer, 0x710);
    }
    return pointer;
}
}   // namespace ns_hknpNarrowPhaseTask_ThreadOutput_scalar_deleting_dtor

// @f4 0x14177d720
namespace ns_hknpMultithreadedSimulation_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hknpMultithreadedSimulation_dtor(void* object);

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct ThreadData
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
    hkMemoryAllocator* taskQueue;
};

void* hknpMultithreadedSimulation_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hknpMultithreadedSimulation_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        threadData->taskQueue->blockFree(object, 0x1a0);
    }

    return object;
}
}   // namespace ns_hknpMultithreadedSimulation_scalar_deleting_dtor

// @f4 0x14177d770
namespace ns_hknpNarrowPhaseTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hknpNarrowPhaseTask : public hkTask {
public:
    virtual ~hknpNarrowPhaseTask();
    void* hknpNarrowPhaseTask_scalar_deleting_dtor(unsigned int flags);
    uint64_t m_sharedData_m_lastFrameContactData_m_storage;
    uint64_t m_sharedData_m_spaceSplitter_m_storage;
    uint64_t unk20;
    uint64_t m_sharedData_m_solverInfo_m_storage;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t m_sharedData_m_bodies_m_storage;
    uint64_t m_sharedData_m_motions_m_storage;
    uint64_t m_sharedData_m_intSpaceUtil_m_storage;
    uint64_t m_sharedData_m_cacheStreamInPpu_m_storage;
    uint64_t m_sharedData_m_cacheStreamIn2Ppu_m_storage;
    uint64_t m_sharedData_m_childCacheStreamInPpu_m_storage;
    uint64_t m_sharedData_m_childCacheStreamIn2Ppu_m_storage;
    uint64_t unk78;
    uint64_t m_sharedData_m_qualities_m_storage;
    uint64_t unk88;
    uint64_t m_sharedData_m_materials_m_storage;
    uint64_t unk98;
    uint64_t m_sharedData_m_heapAllocator_m_storage;
    uint64_t m_sharedData_m_tempAllocator_m_storage;
    uint64_t m_sharedData_m_simulationContext_m_storage;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t m_existingPairsSubTasks_m_data;
    uint64_t unkd0;
    uint64_t m_newPairSubTasks_m_data;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t m_currentSubTaskIndexPpu_m_storage;
    uint64_t m_threadOutputs_m_data;
    uint64_t unk100;
    uint64_t m_solverData_m_storage;
    uint64_t m_cacheStreamIn_m_storage;
    uint64_t m_childCacheStreamIn_m_storage;
    uint64_t unk120;
    uint64_t m_cacheGridIn_m_entries_m_storage;
    uint64_t m_cacheGridIn2_m_entries_m_storage;
    uint64_t m_cacheStreamIn2_m_storage;
    uint64_t m_childCacheStreamIn2_m_storage;
    uint64_t m_cacheGridOut_m_entries_m_storage;
    uint64_t m_inactiveCacheGridOut_m_entries_m_storage;
    uint64_t unk158;
};

// src: PC_PDB_2019 0x14177d770 (hknpNarrowPhaseTask::`vector deleting destructor')
void* hknpNarrowPhaseTask::hknpNarrowPhaseTask_scalar_deleting_dtor(unsigned int flags) {
    this->hknpNarrowPhaseTask::~hknpNarrowPhaseTask();
    if (flags & 1)
        hknpNarrowPhaseTask::operator delete(this, sizeof(hknpNarrowPhaseTask));
    return this;
}
}   // namespace ns_hknpNarrowPhaseTask_scalar_deleting_dtor

// @f4 0x14177d7d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkBlockStreamBase_Range_clearAndDeallocate_hknpMultithreadedSimulation {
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

void hkArrayBase_hkBlockStreamBase_Range_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Range_clearAndDeallocate_hknpMultithreadedSimulation

// @f4 0x14177d830  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpCsContactJacRange_clearAndDeallocate_hknpMultithreadedSimulation {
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

void hkArrayBase_hknpCsContactJacRange_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hknpCsContactJacRange_clearAndDeallocate_hknpMultithreadedSimulation

// @f4 0x14177d890  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_ConstraintGroup {
// src: PC_PDB_2019 0x14177d890

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_ConstraintGroup

// @f4 0x14177d8e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_ConstraintState {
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

void hkArrayBase_clearAndDeallocate_hknpConstraintAtomSolverSetup(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_clearAndDeallocate_ConstraintState

// @f4 0x14177d940  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpNarrowPhaseTask_ExistingPairsSubTask_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14177d940)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArrayBase_hknpNarrowPhaseTask_ExistingPairsSubTask_clearAndDeallocate

// @f4 0x14177d9a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpNarrowPhaseTask_NewPairSubTask_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14177d9a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[16];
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
}   // namespace ns_hkArrayBase_hknpNarrowPhaseTask_NewPairSubTask_clearAndDeallocate

// @f4 0x14177da00  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpNarrowPhaseTask_ThreadOutput_clearAndDeallocate {
// src: PC_PDB_2019 0x14177da00
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

namespace hknpNarrowPhaseTask
{
	class ThreadOutput
	{
	public:
		~ThreadOutput();

		char m_pad[1808];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14177da00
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
template class hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>;
}   // namespace ns_hkArrayBase_hknpNarrowPhaseTask_ThreadOutput_clearAndDeallocate

// @f4 0x14177da90  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkTaskGraph_Dependency_expandOne {
struct LocalIntArray;

struct IntArray
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*,LocalIntArray*,uint32_t);

int32_t* hkArrayBase_hkTaskGraph_Dependency_expandOne(IntArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (LocalIntArray*)array, 4);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkTaskGraph_Dependency_expandOne

// @f4 0x14177dae0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpPrepare2ndRoundNarrowPhaseTask.h:40
namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_addCommands {
class hkCommand;
class hknpCommandGrid;
class hknpPrepare2ndRoundNarrowPhaseTask;

struct __declspec(align(16)) LinkedRange
{
    __m128 m_q[2];
};

class hkBlockStreamBase
{
public:
    class Writer
    {
    public:
        char pad0[8];
        char* m_buffer;
        int m_offset;
        int m_numBlocks;
        char padRest[0x28 - 0x18];
    protected:
        void* allocateAndAccessNewBlock();
        friend class hknpPrepare2ndRoundNarrowPhaseTask;
    };
};

template <class T> class hkBlockStream
{
public:
    class Writer : public hkBlockStreamBase::Writer {};
};

class hknpCommandGrid
{
public:
    LinkedRange* m_buckets;
    char padRest[16 - 8];
};

class hknpPrepare2ndRoundNarrowPhaseTask
{
public:
    char pad0[0x30];
    LinkedRange m_commandRange;
    char padRest[96 - 0x50];

    // src: PC_PDB_2019 0x14177dae0
    void addCommands(hknpCommandGrid* grid, hkBlockStream<hkCommand>::Writer& writer) const;
};

static inline void copyLinkedRange(LinkedRange& dst, const LinkedRange& src)
{
    dst.m_q[0] = src.m_q[0];
    dst.m_q[1] = src.m_q[1];
}

void hknpPrepare2ndRoundNarrowPhaseTask::addCommands(hknpCommandGrid* grid, hkBlockStream<hkCommand>::Writer& writer) const
{
    if (*(int const*)((char const*)m_commandRange.m_q + 0xc) == 0)
        return;

    LinkedRange* range = grid->m_buckets;
    if (*(int const*)((char const*)range->m_q + 0xc) == 0)
    {
        copyLinkedRange(*range, m_commandRange);
        return;
    }

    char* block;
    int offset = writer.m_offset;
    if (offset + 0x20 <= 0xfe0)
        block = writer.m_buffer + 0x20 + offset;
    else
        block = (char*)writer.allocateAndAccessNewBlock();

    _mm_store_ps((float*)&((LinkedRange*)block)->m_q[0], m_commandRange.m_q[0]);
    __m128 q1 = m_commandRange.m_q[1];
    ((LinkedRange*)block)->m_q[1] = q1;

    if (*(int const*)((char const*)range->m_q + 0xc) == 0)
        copyLinkedRange(*range, *(LinkedRange*)block);
    else
    {
        *(void**)&(((LinkedRange*)block)->m_q[1]) = *(void** const*)&range->m_q[1];
        *(void**)&range->m_q[1] = block;
    }

    writer.m_offset += 0x20;
    ++writer.m_numBlocks;
}
}   // namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_addCommands

// @f4 0x14177dba0  Havok/common/base/thread/task/hkTaskGraph.inl:32
namespace ns_hkTaskGraph_addDependency {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton




struct hkTaskGraph
{
    struct TaskIdDiscriminant {};
    typedef hkHandle<unsigned short, 65535, TaskIdDiscriminant> TaskId;
    struct TaskInfo { char pad[16]; };
    struct Dependency
    {
        TaskId m_parentId;
        TaskId m_childId;
    };

    void addDependency(TaskId parentId, TaskId childId);

    hkArray<TaskInfo> m_tasks;          // 0x00
    hkArray<Dependency> m_dependencies; // 0x10
};

// src: PC_PDB_2019 0x14177dba0
void hkTaskGraph::addDependency(TaskId parentId, TaskId childId)
{
    Dependency& d = m_dependencies.expandOne();
    d.m_parentId = parentId;
    d.m_childId = childId;
}
}   // namespace ns_hkTaskGraph_addDependency

// @f4 0x14177dca0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpNarrowPhaseTask_ThreadOutput_clear {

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
    // src: PC_PDB_2019 0x14177dca0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hknpNarrowPhaseTask { struct ThreadOutput
{
    ~ThreadOutput();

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
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
};
}

template void hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>::clear();
}   // namespace ns_hkArrayBase_hknpNarrowPhaseTask_ThreadOutput_clear

// @f4 0x14177dd00  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkBlockStreamBase_hknpMultithreadedSimulation {
// src: PC_PDB_2019 0x140060630 (twin 0x14177dd00)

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
}   // namespace ns_hkArray_clearAndDeallocate_hkBlockStreamBase_hknpMultithreadedSimulation

// @f4 0x14177dd60  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpCsContactJacRange_hknpMultithreadedSimulation {
// src: PC_PDB_2019 0x140060630 (twin 0x14177dd60)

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
}   // namespace ns_hkArray_clearAndDeallocate_hknpCsContactJacRange_hknpMultithreadedSimulation

// @f4 0x14177ddc0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ConstraintGroup {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14177ddc0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_clearAndDeallocate_ConstraintGroup

// @f4 0x14177de20  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpConstraintAtomSolverSetup_ConstraintState_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x14177de20)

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
}   // namespace ns_hkArray_clearAndDeallocate_hknpConstraintAtomSolverSetup_ConstraintState_hkContainerHeapAllocator

// @f4 0x14177de80  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ExistingPairsSubTask {
// src: PC_PDB_2019 0x140060630 (twin 0x14177de80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_clearAndDeallocate_ExistingPairsSubTask

// @f4 0x14177dee0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_NewPairSubTask {
// src: PC_PDB_2019 0x140060630 (twin 0x14177dee0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[16];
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
}   // namespace ns_hkArray_clearAndDeallocate_NewPairSubTask

// @f4 0x14177df40  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ThreadOutput {
// src: PC_PDB_2019 0x14177df40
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

namespace hknpNarrowPhaseTask
{
	class ThreadOutput
	{
	public:
		~ThreadOutput();

		char m_pad[1808];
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

// src: PC_PDB_2019 0x14177df40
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
template hkArrayOut<hknpNarrowPhaseTask::ThreadOutput, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_clearAndDeallocate_ThreadOutput

// @f4 0x14177dfd0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkTaskGraph_Dependency_hkContainerHeapAllocator_expandOne {
struct LocalIntArray
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, LocalIntArray* array, uint32_t allocatorTag);

int32_t* hkArray_hkTaskGraph_Dependency_hkContainerHeapAllocator_expandOne(LocalIntArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace ns_hkArray_hkTaskGraph_Dependency_hkContainerHeapAllocator_expandOne

// @f4 0x14177e0d0  Havok/physics/physics/dynamics/world/hknpWorld.inl:77
namespace ns_hknpWorld_getStepCount {

class hknpBodyQualityLibrary
{
public:
    unsigned char m_pad_0000[544];
};

class hknpWorld
{
public:
    unsigned int getStepCount() const;

    unsigned char m_pad_0000[0x3FC];                         // +0x000
    unsigned int m_stepCount;                                                     // +0x3FC
    unsigned char m_pad_x[0x690 - 0x400];                    // +0x400
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

// src: PC_PDB_2019 0x14177e0d0
unsigned int hknpWorld::getStepCount() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_stepCount;
}
}   // namespace ns_hknpWorld_getStepCount

// @f4 0x14177e180  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpBuildConstraintJacobiansTask_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e180
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpBuildConstraintJacobiansTask_setAndDontIncrementRefCount

// @f4 0x14177e1f0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpNarrowPhaseTask_setAndDontIncrementRefCount {


template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    void setAndDontIncrementRefCount(T* e);
    T* m_pntr;
};

class hknpNarrowPhaseTask : public hkReferencedObject {};

// src: PC_PDB_2019 0x14177e1f0
template <>
void hkRefPtr<hknpNarrowPhaseTask>::setAndDontIncrementRefCount(hknpNarrowPhaseTask* e) {
    if (m_pntr && m_pntr != e)
        m_pntr->removeReference();
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpNarrowPhaseTask_setAndDontIncrementRefCount

// @f4 0x14177e260  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpPrepare2ndRoundNarrowPhaseTask_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e260
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpPrepare2ndRoundNarrowPhaseTask_setAndDontIncrementRefCount

// @f4 0x14177e2d0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpPrepareConstraintsTask_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e2d0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpPrepareConstraintsTask_setAndDontIncrementRefCount

// @f4 0x14177e340  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpPrepareNarrowPhaseTask_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e340
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpPrepareNarrowPhaseTask_setAndDontIncrementRefCount

// @f4 0x14177e3b0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpSolverTask_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e3b0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpSolverTask_setAndDontIncrementRefCount
