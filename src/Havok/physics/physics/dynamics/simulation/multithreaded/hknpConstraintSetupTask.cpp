// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpConstraintSetupTask in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hkTask.h"
#include "types/hknpConstraint.h"
#include "types/hkTaskGraph.h"
#include "types/hknpBuildConstraintJacobiansTask.h"

// @f4 0x1418fd440  Havok/physics/physics/dynamics/simulation/multithreaded/hknpConstraintSetupTask.cpp:24
namespace ns_hknpPrepareConstraintsTask_ctor {
struct hknpPrepareConstraintsTask;

struct hknpPrepareConstraintsTask
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* m_simulationContext; // +0x10
    void* m_constraintStates; // +0x18
    void* m_activeConstraintGroups; // +0x20
};

extern unsigned char hknpPrepareConstraintsTask_vftable[];

hknpPrepareConstraintsTask* hknpPrepareConstraintsTask_ctor(hknpPrepareConstraintsTask* apArg1, void* simulationContext, void* constraintStates, void* activeConstraintGroups)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m_simulationContext = simulationContext;
    apArg1->m0 = hknpPrepareConstraintsTask_vftable;
    apArg1->m_constraintStates = constraintStates;
    apArg1->m_activeConstraintGroups = activeConstraintGroups;
    return apArg1;
}
}   // namespace ns_hknpPrepareConstraintsTask_ctor

// @f4 0x1418fd470  Havok/physics/physics/dynamics/simulation/multithreaded/hknpConstraintSetupTask.cpp:34
namespace ns_hknpPrepareConstraintsTask_process {
extern "C" uint32_t hkThreadNumber;
extern "C" uint32_t hkMonitorStream_m_instance;
extern "C" const char str_TtPhysics[];
extern "C" const char str_TtCollide[];
extern "C" const char str_LtPrepareConstraints[];
extern "C" const char str_StGather[];
extern "C" const char str_StGroup[];
extern "C" const char str_MiNumConstraints[];
extern "C" const char str_lt[];
extern "C" const char str_Et[];


class hknpConstraint;
struct hknpWorld
{
    uint8_t pad00[0x128];
    hknpConstraint* constraint;
    uint8_t pad130[0x18];
    int32_t count;
};


struct hknpSimulationThreadContext
{
    hknpWorld* world;
    uint8_t pad08[0x3d8];
};

struct hknpSimulationContext
{
    uint8_t pad00[0x10];
    hknpSimulationThreadContext threadContexts[1];
};

struct ConstraintStates
{
    uint8_t pad00[8];
    int32_t m_size;
    uint8_t pad0c[4];
    int32_t m_numActive;
};

struct hknpConstraintAtomSolverSetup_ConstraintGroups;

struct ProfileMarker
{
    const char* name;
    uint32_t stamp;
    uint32_t pad0c;
};

struct PairProfileMarker
{
    const char* first;
    uint32_t stamp;
    uint32_t pad0c;
    const char* second;
};

struct FloatProfileMarker
{
    const char* name;
    float value;
    uint32_t pad0c;
};

struct ProfileBuffer
{
    uint64_t pad00;
    uint8_t* current;
    uint64_t pad10;
    uint8_t* end;
};

void hknpConstraintAtomSolverSetup_ConstraintStates_init(ConstraintStates* states,
                   hknpWorld* world, const hknpConstraint* constraint, int32_t count);
void hknpConstraintAtomSolverSetup_ConstraintGroups_init(hknpConstraintAtomSolverSetup_ConstraintGroups* groups,
                   hknpWorld* world,
                   const ConstraintStates& states,
                   int32_t first, int32_t second, const hknpConstraint* constraint);

static inline void PushStamp(ProfileBuffer* buffer, const char* name)
{
    uint8_t* cursor = buffer->current;
    if (cursor >= buffer->end)
        return;
    ProfileMarker* marker = reinterpret_cast<ProfileMarker*>(cursor);
    marker->name = name;
    uint64_t stamp = __rdtsc();
    marker->stamp = static_cast<uint32_t>(stamp);
    buffer->current = cursor + 0x10;
}

static inline void PushPair(ProfileBuffer* buffer, const char* first, const char* second)
{
    uint8_t* cursor = buffer->current;
    if (cursor >= buffer->end)
        return;
    PairProfileMarker* marker = reinterpret_cast<PairProfileMarker*>(cursor);
    marker->first = first;
    marker->second = second;
    uint64_t stamp = __rdtsc();
    marker->stamp = static_cast<uint32_t>(stamp);
    buffer->current = cursor + 0x18;
}

class hknpPrepareConstraintsTask : public hkTask
{
public:
    hknpSimulationContext& m_simulationContext;
    ConstraintStates* m_constraintStates;
    hknpConstraintAtomSolverSetup_ConstraintGroups* m_activeConstraintGroups;

    virtual void process();
};

// src: PC_PDB_2019 0x1418fd470
void hknpPrepareConstraintsTask::process()
{
    int32_t threadIndex = static_cast<int32_t>(reinterpret_cast<uintptr_t>(TlsGetValue(hkThreadNumber)));
    ProfileBuffer* profile = static_cast<ProfileBuffer*>(TlsGetValue(hkMonitorStream_m_instance));

    if (threadIndex > 0)
    {
        PushStamp(profile, str_TtPhysics);
        PushStamp(profile, str_TtCollide);
    }
    PushPair(profile, str_LtPrepareConstraints, str_StGather);

    hknpWorld* world = m_simulationContext.threadContexts[threadIndex].world;
    const hknpConstraint* constraint = world->constraint;
    hknpConstraintAtomSolverSetup_ConstraintStates_init(m_constraintStates, world, constraint, world->count + 1);

    PushStamp(profile, str_StGroup);

    int32_t groupCount = m_constraintStates->m_numActive - 1;
    hknpConstraintAtomSolverSetup_ConstraintGroups_init(m_activeConstraintGroups, world, *m_constraintStates, 0, groupCount, constraint);

    uint8_t* cursor = profile->current;
    uint8_t* limit = profile->end;
    if (cursor < limit)
    {
        FloatProfileMarker* marker = reinterpret_cast<FloatProfileMarker*>(cursor);
        marker->name = str_MiNumConstraints;
        float fv = static_cast<float>(m_constraintStates->m_size);
        profile->current = cursor + 0x10;
        marker->value = fv;
    }

    cursor = profile->current;
    if (cursor < limit)
    {
        ProfileMarker* marker = reinterpret_cast<ProfileMarker*>(cursor);
        marker->name = str_lt;
        uint64_t stamp = __rdtsc();
        marker->stamp = static_cast<uint32_t>(stamp);
        profile->current = cursor + 0x10;
    }

    if (threadIndex > 0)
    {
        cursor = profile->current;
        if (cursor < limit)
        {
            ProfileMarker* marker = reinterpret_cast<ProfileMarker*>(cursor);
            marker->name = str_Et;
            uint64_t stamp = __rdtsc();
            marker->stamp = static_cast<uint32_t>(stamp);
            profile->current = cursor + 0x10;
        }
        cursor = profile->current;
        if (cursor < profile->end)
        {
            ProfileMarker* marker = reinterpret_cast<ProfileMarker*>(cursor);
            marker->name = str_Et;
            uint64_t stamp = __rdtsc();
            marker->stamp = static_cast<uint32_t>(stamp);
            profile->current = cursor + 0x10;
        }
    }
}
}   // namespace ns_hknpPrepareConstraintsTask_process

// @f4 0x1418fd680  Havok/physics/physics/dynamics/simulation/multithreaded/hknpConstraintSetupTask.cpp:29
void hkStringBuf_operator_assign_char(void*, const char*);

void hknpPrepareConstraintsTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Prepare Constraints");
}

// @f4 0x1418fd6a0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpConstraintSetupTask.cpp:66
namespace ns_hknpBuildConstraintJacobiansTask_ctor {
// src: PC_PDB_2019 0x1418fd6a0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace hknpConstraintAtomSolverSetup { struct ConstraintGroups; }
namespace hknpConstraintAtomSolverSetup { struct ConstraintStates; }
class hknpSolverData;


enum hknpBuildConstraintJacobiansTask_InputType {};

struct hknpSimulationContext
{
    hknpSimulationContext(void* aunk00) : unk00(aunk00) {}

    void* unk00;   // 00
};

struct hkPadSpu_hknpSolverData
{
    hkPadSpu_hknpSolverData(void* aunk00) : unk00(aunk00) {}

    void* unk00;   // 00
};

class hknpBuildConstraintJacobiansTask : public hkTask
{
public:
    enum InputType {};
    hknpBuildConstraintJacobiansTask(hknpBuildConstraintJacobiansTask::InputType, hknpSimulationContext&, hknpConstraintAtomSolverSetup::ConstraintStates const*, hknpConstraintAtomSolverSetup::ConstraintGroups const*, hknpSolverData**);

    hknpBuildConstraintJacobiansTask_InputType m_inputType;   // 10 hknpBuildConstraintJacobiansTask::InputType
    hknpSimulationContext m_simulationContext;   // 18 hknpSimulationContext&
    void* m_constraintStates;   // 20 const hknpConstraintAtomSolverSetup::ConstraintStates*
    void* m_constraintGroups;   // 28 const hknpConstraintAtomSolverSetup::ConstraintGroups*
    unsigned int m_currentGroupIndex;   // 30
    hkPadSpu_hknpSolverData m_solverData;   // 38 hkPadSpu<hknpSolverData * *>
};

hknpBuildConstraintJacobiansTask::hknpBuildConstraintJacobiansTask(hknpBuildConstraintJacobiansTask::InputType inputType, hknpSimulationContext& simulationContext, hknpConstraintAtomSolverSetup::ConstraintStates const* constraintStates, hknpConstraintAtomSolverSetup::ConstraintGroups const* constraintGroups, hknpSolverData** solverData)
    : m_inputType((hknpBuildConstraintJacobiansTask_InputType)(uint32_t)inputType), m_simulationContext((void*)&simulationContext), m_constraintStates((void*)constraintStates), m_constraintGroups((void*)constraintGroups), m_currentGroupIndex(0), m_solverData(solverData)
{
}
}   // namespace ns_hknpBuildConstraintJacobiansTask_ctor

// @f4 0x1418fd6e0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpConstraintSetupTask.cpp:77
#pragma push_macro("HK_TIMER_INTERN")
namespace ns_hknpBuildConstraintJacobiansTask_process {
extern unsigned long hkThreadNumber;
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  struct AddValueCommand {
    const char *name;
    float value;
  };
  hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
  char *getEnd() const { return m_end; }
  void setEnd(char *p) { m_end = p; }
  bool memoryAvailable() const { return getEnd() < m_capacityMinus16; }
  void timer(const char *name);
};

struct ReadAccess {
  hknpThreadSafetyCheck &check;
  explicit ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
  ~ReadAccess() { check.releaseReadAccess(); }
};
class hknpWorld : public hkReferencedObject {
public:
  char m_bodyAndMotionManagers[0x128 - sizeof(hkReferencedObject)];
  hknpConstraint *m_constraints;
  char m_worldConfig[0x498 - 0x130];
  unsigned char m_deactivationEnabled;
  char m_simulationData[0x690 - 0x499];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  hkBool32 isDeactivationEnabled() const {
    ReadAccess read(m_threadSafetyCheck);
    return m_deactivationEnabled != 0;
  }
};
class hknpSimulationThreadContext {
public:
  hknpWorld *m_world;
  char m_threadState[0x3e0 - 8];
};
class hknpSimulationContext {
public:
  hkTaskGraph* m_taskGraph;
  int m_numCpuThreads, m_numSpuThreads;
  hknpSimulationThreadContext m_threadContexts[12];
};
namespace hknpConstraintAtomSolverSetup {
struct ConstraintStates;
struct ConstraintGroup {
  int m_firstStateIndex, m_lastStateIndex;
  unsigned m_cost;
};
struct ConstraintGroups {
  ConstraintGroup *m_data;
  int m_size, m_capacityAndFlags;
};
} // namespace hknpConstraintAtomSolverSetup
using hknpConstraintAtomSolverSetup::ConstraintGroup;
using hknpConstraintAtomSolverSetup::ConstraintGroups;
using hknpConstraintAtomSolverSetup::ConstraintStates;
class hknpCdPairStream {
public:
  char streamState[256];
};
class hknpCsAtomJacGrid {
public:
  char gridState[16];
};
class hknpSolverData {
public:
  struct ThreadData {
    hknpCdPairStream m_activePairStream;
    char m_contactStreams[512];
    char m_constraintJacobiansStream[256], m_constraintSolverTempsStream[256];
  };
  char m_solverGrids[48];
  hknpCsAtomJacGrid m_jacConstraintsGrid;
  char m_contactSolverTempsStream[256];
  hkArray<ThreadData> m_threadData;
};
extern void hknpConstraintAtomSolverSetup_buildJacobiansMt(const hknpSimulationThreadContext &, hknpWorld *,
                          hknpConstraint *, const void *, int, int,
                          hknpCsAtomJacGrid &, void *, void *,
                          hknpCdPairStream *);
class hknpBuildConstraintJacobiansTask : public hkTask {
public:
  enum InputType : int;
  hknpBuildConstraintJacobiansTask(InputType, hknpSimulationContext &,
                                   const ConstraintStates *,
                                   const ConstraintGroups *, hknpSolverData **);
  virtual void process();
  InputType m_inputType;
  hknpSimulationContext &m_simulationContext;
  const ConstraintStates *m_constraintStates;
  const ConstraintGroups *m_constraintGroups;
  unsigned m_currentGroupIndex;
  hkPadSpu<hknpSolverData **> m_solverData;
};
#define HK_TIMER_INTERN(STREAM, NAME) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerCommand *>((STREAM).getEnd()); h->name = NAME; h->ticks = static_cast<unsigned>(__rdtsc()); (STREAM).setEnd(reinterpret_cast<char *>(h + 1)); } }
inline void hkMonitorStream::timer(const char *name) { HK_TIMER_INTERN(*this, name); }
// src: PC_PDB_2019 0x1418fd6e0
void hknpBuildConstraintJacobiansTask::process() {
  if (m_constraintGroups->m_size == 0)
    return;
  int id =
      static_cast<int>(reinterpret_cast<hkLong>(TlsGetValue(hkThreadNumber)));
  hkMonitorStream *monitor =
      static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  if (id > 0) {
    monitor->timer("TtPhysics");
    monitor->timer("TtCollide");
  }
  HK_TIMER_INTERN(*monitor, "TtBuildConstraintJacobians");
  hknpSimulationThreadContext &tl = m_simulationContext.m_threadContexts[id];
  hknpSolverData::ThreadData &streams = (*m_solverData)->m_threadData[id];
  hknpWorld *world = tl.m_world;
  hknpConstraint *constraints = world->m_constraints;
  for (;;) {
    int index = _InterlockedExchangeAdd(
        &m_currentGroupIndex, 1);
    if (index >= m_constraintGroups->m_size)
      break;
    HK_TIMER_INTERN(*monitor, "TtSubTask");
    const ConstraintGroup &group = m_constraintGroups->m_data[index];
    hkBool32 active = tl.m_world->isDeactivationEnabled();
    hknpConstraintAtomSolverSetup_buildJacobiansMt(tl, world, constraints, m_constraintStates,
                  group.m_firstStateIndex, group.m_lastStateIndex,
                  (*m_solverData)->m_jacConstraintsGrid,
                  streams.m_constraintJacobiansStream,
                  streams.m_constraintSolverTempsStream,
                  active ? &streams.m_activePairStream : 0);
    HK_TIMER_INTERN(*monitor, str_Et);
    if (monitor->memoryAvailable()) {
      hkMonitorStream::AddValueCommand *__restrict record =
          reinterpret_cast<hkMonitorStream::AddValueCommand *>(monitor->getEnd());
      record->name = "MiNumConstraints";
      record->value = static_cast<float>(group.m_lastStateIndex - group.m_firstStateIndex + 1);
      monitor->setEnd(reinterpret_cast<char *>(record + 1));
    }
  }
  HK_TIMER_INTERN(*monitor, str_Et);
  if (id > 0) {
    monitor->timer(str_Et);
    monitor->timer(str_Et);
  }
}
}   // namespace ns_hknpBuildConstraintJacobiansTask_process
#pragma pop_macro("HK_TIMER_INTERN")

// @f4 0x1418fda30  Havok/physics/physics/dynamics/simulation/multithreaded/hknpConstraintSetupTask.cpp:71
namespace ns_hknpBuildConstraintJacobiansTask_getName {

void hkStringBuf_operator_assign_char(void* task, const char* name);

void hknpBuildConstraintJacobiansTask_getName(hknpBuildConstraintJacobiansTask* self, void* nameOut)
{
    const char* name = self->m_inputType == 0 ? "Build Active Constraint Jacobians" : "Build Activated Constraint Jacobians";
    hkStringBuf_operator_assign_char(nameOut, name);
}
}   // namespace ns_hknpBuildConstraintJacobiansTask_getName

// @f4 0x1418fda60  Havok/common/base/types/hkBaseTypes.h:859
namespace ns_hkPadSpu_hknpSolverData_ctor {
// src: PC_PDB_2019 0x1418fda60

class hknpSolverData;

template <typename T>
class hkPadSpu
{
public:
    T m_value;

    hkPadSpu(T e);
};

template <typename T>
hkPadSpu<T>::hkPadSpu(T e) : m_value(e)
{
}

template hkPadSpu<hknpSolverData**>::hkPadSpu(hknpSolverData** e);
}   // namespace ns_hkPadSpu_hknpSolverData_ctor

// @f4 0x1418fda70
namespace ns_hknpBuildConstraintJacobiansTask_dtor {
struct hknpBuildConstraintJacobiansTask;

struct hknpBuildConstraintJacobiansTask
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpBuildConstraintJacobiansTask_dtor(hknpBuildConstraintJacobiansTask* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpBuildConstraintJacobiansTask_dtor

// @f4 0x1418fda80
namespace ns_hknpPrepareConstraintsTask_dtor {
struct hknpPrepareConstraintsTask;

struct hknpPrepareConstraintsTask
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpPrepareConstraintsTask_dtor(hknpPrepareConstraintsTask* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpPrepareConstraintsTask_dtor

// @f4 0x1418fda90  Havok/physics/physics/dynamics/simulation/multithreaded/hknpConstraintSetupTask.h:66
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpBuildConstraintJacobiansTask_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418fdae0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpConstraintSetupTask.h:29
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpPrepareConstraintsTask_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418fdb50
namespace ns_hknpBuildConstraintJacobiansTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t);

// Per-thread slot index and the vtable of the base object.
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern char hkBaseObject_vftable;

// Base object header: the vtable pointer and the packed block size (0xffff means 0x40).
struct hknpBuildConstraintJacobiansTask {
    void* vtable;
    unsigned char pad0008[2];
    uint16_t memSizeAndFlags;
};

typedef void (*BlockFreeFn)(void* allocator, void* block, unsigned int size);

void* hknpBuildConstraintJacobiansTask_scalar_deleting_dtor(hknpBuildConstraintJacobiansTask* self, unsigned int flags)
{
    self->vtable = &hkBaseObject_vftable;
    if (flags & 1) {
        unsigned int size = 0x40;
        uint16_t blockSize = self->memSizeAndFlags;
        if (blockSize != 0xffff) {
            size = blockSize;
        }
        void** context = static_cast<void**>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void** allocator = static_cast<void**>(context[11]);
        reinterpret_cast<hkMemoryAllocator*>(allocator)->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hknpBuildConstraintJacobiansTask_scalar_deleting_dtor

// @f4 0x1418fdbb0
namespace ns_hknpPrepareConstraintsTask_scalar_deleting_dtor {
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
}   // namespace ns_hknpPrepareConstraintsTask_scalar_deleting_dtor
