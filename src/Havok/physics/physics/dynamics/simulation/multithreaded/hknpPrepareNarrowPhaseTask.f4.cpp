// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpPrepareNarrowPhaseTask in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "hknpSolverInfo.h"
#include <intrin.h>
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hknpCollisionCacheManager.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hkTaskGraph.h"
#include "types/hknpPrepare2ndRoundNarrowPhaseTask.h"

// @f4 0x1418f9660  Havok/physics/physics/dynamics/simulation/multithreaded/hknpPrepareNarrowPhaseTask.cpp:31
extern unsigned long hkThreadNumber;
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

struct TimerRecord
{
    const char *name;
    unsigned ticks;
};
struct Monitor
{
    void *start;
    char *end;
    void *capacity;
    char *limit;
    void timer(const char *name)
    {
        timerAt(name, end, limit);
    }
    void timerAt(const char *name, char *cursor, char *cap)
    {
        TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
        if (cursor < cap)
        {
            command->name = name;
            command->ticks = static_cast<unsigned>(__rdtsc());
            end = reinterpret_cast<char *>(command + 1);
        }
    }
};

struct BlockStream
{
    void *allocator;
    int count;
};
struct Block
{
    char header[32];
    unsigned char m_data[4064];
};
struct StreamWriter
{
    BlockStream *stream;
    Block *block;
    int offset, count;
};
extern void *hkBlockStreamBase_Writer_allocateAndAccessNewBlock(StreamWriter *);
struct RangeStart
{
    Block *block;
    unsigned short offset, index;
    int count;
    void begin(const StreamWriter &w)
    {
        unsigned short byteOffset = static_cast<unsigned short>(w.offset);
        unsigned short elementIndex = static_cast<unsigned short>(w.count);
        int total = -(w.stream->count + w.count);
        block = w.block;
        offset = byteOffset;
        index = elementIndex;
        count = total;
    }
};
struct __declspec(align(16)) LinkedRange : RangeStart
{
    LinkedRange *m_next;
};
extern void hkBlockStreamBase_Range_setEndPoint(LinkedRange *, const StreamWriter *);
struct CommandWriter
{
    char state[16];
    StreamWriter writer;
};
struct hknpSpaceSplitter
{
    char config[0x1c];
    int cells, links;
};
struct hknpWorld
{
    char config[0x170];
    hknpSpaceSplitter *m_spaceSplitter;
    char simulation[0x78];
    hknpCollisionCacheManager *m_collisionCacheManager;
    char state[0x498];
    hknpThreadSafetyCheck access;
};
class hknpSimulationThreadContext
{
  public:
    hknpWorld *world;
    char data[0x268];
    hkThreadLocalBlockStreamAllocator *temp;
    hkThreadLocalBlockStreamAllocator* localHeap;
    hkThreadLocalBlockStreamAllocator *persistent;
    char commandState[0x118];
    hkPadSpu<CommandWriter *> commands;
    LinkedRange **ranges;
    LinkedRange range;
    int currentGridEntryDebug;
};
class hknpSimulationContext
{
  public:
    hkTaskGraph* taskGraph;
    int cpuThreads, spuThreads;
    hknpSimulationThreadContext threads[12];
    hknpSimulationThreadContext &thread(int index)
    {
        return threads[index];
    }
};
class hknpSolverData
{
  public:
    hknpSolverData(const hknpSimulationThreadContext &, hkThreadLocalBlockStreamAllocator *,
                   hkThreadLocalBlockStreamAllocator *, int, int, int);
};
class hknpNarrowPhaseTask;
extern void hknpCollisionCacheManager_sortNewCaches(hknpCollisionCacheManager *, const hknpSimulationThreadContext &);
extern void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck *);
extern void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck *);
extern void hknpNarrowPhaseTask_init(hknpNarrowPhaseTask *, hknpSimulationContext &, hknpSolverData *, hknpCollisionCacheManager &,
                          bool);
struct hknpMultithreadedSimulation
{
    char state[0x150];
    hknpSolverData *m_solverData;
    void *m_prepareNarrowPhaseTask;
    hknpNarrowPhaseTask *m_narrowPhaseTask;
    hknpPrepare2ndRoundNarrowPhaseTask* m_prepare2ndRoundNarrowPhaseTask;
    hknpNarrowPhaseTask *m_2ndRoundNarrowPhaseTask;
};
class hknpPrepareNarrowPhaseTask
{
  public:
    virtual void process();
    void *taskState;
    hknpSimulationContext *context;
    hknpMultithreadedSimulation *simulation;
};

// src: PC_PDB_2019 0x1418f9660
void hknpPrepareNarrowPhaseTask::process()
{
    int id = static_cast<int>(reinterpret_cast<hkLong>(TlsGetValue(hkThreadNumber)));
    Monitor *monitor = static_cast<Monitor *>(TlsGetValue(hkMonitorStream_m_instance));
    if (id > 0)
    {
        monitor->timer("TtPhysics");
        monitor->timer("TtCollide");
    }
    char *cursor = monitor->end;
    char *cap = monitor->limit;
    monitor->timerAt("TtPrepareNarrowPhase", cursor, cap);
    hknpSimulationThreadContext &thread = context->thread(id);
    hknpWorld *world = thread.world;
    monitor->timerAt("TtAllocateSolverData", monitor->end, cap);
    int numThreads = context->cpuThreads + context->spuThreads;
    int links = world->m_spaceSplitter->links;
    int cells = world->m_spaceSplitter->cells;
    void *memory = hkMemoryRouter::getInstance().heap().blockAlloc(0x160);
    simulation->m_solverData =
        memory ? new (memory) hknpSolverData(thread, thread.persistent, thread.temp, numThreads, cells, links) : 0;
    monitor->timer(str_Et);
    thread.range.begin(thread.commands->writer);
    monitor->timer("TtSortNewCaches");
    hknpCollisionCacheManager *manager = world->m_collisionCacheManager;
    hknpCollisionCacheManager_sortNewCaches(manager, thread);
    hknpThreadSafetyCheck_acquireReadAccess(&world->access);
    hknpThreadSafetyCheck_releaseReadAccess(&world->access);
    monitor->timer(str_Et);
    LinkedRange &range = thread.range;
    hkBlockStreamBase_Range_setEndPoint(&range, &thread.commands->writer);
    StreamWriter &writer = thread.commands->writer;
    if (range.count)
    {
        LinkedRange *head = *thread.ranges;
        if (!head->count)
            *head = range;
        else
        {
            LinkedRange *entry = static_cast<LinkedRange *>(writer.offset + 32 <= 4064 ? writer.block->m_data + writer.offset
                                                                           : hkBlockStreamBase_Writer_allocateAndAccessNewBlock(&writer));
            *entry = range;
            if (!head->count)
                *head = *entry;
            else
            {
                entry->m_next = head->m_next;
                head->m_next = entry;
            }
            writer.offset += 32;
            ++writer.count;
        }
    }
    thread.range.begin(thread.commands->writer);
    hknpNarrowPhaseTask_init(simulation->m_narrowPhaseTask, *context, simulation->m_solverData, *manager, false);
    hknpNarrowPhaseTask_init(simulation->m_2ndRoundNarrowPhaseTask, *context, simulation->m_solverData, *manager, false);
    cursor = monitor->end;
    cap = monitor->limit;
    monitor->timerAt(str_Et, cursor, cap);
    if (id > 0)
    {
        monitor->timerAt(str_Et, monitor->end, cap);
        monitor->timer(str_Et);
    }
}
