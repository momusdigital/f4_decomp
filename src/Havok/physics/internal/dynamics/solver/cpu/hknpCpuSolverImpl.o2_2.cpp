// Functions of Havok/physics/internal/dynamics/solver/cpu/hknpCpuSolverImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <atomic>
#include "hkPlanarPrelude.h"
#include "types/hknpIdxRange.h"
#include "types/hkUnionFind.h"
#include "types/hknpCollisionCacheManager.h"

// @f4 0x141a7c2b0  Havok/physics/internal/dynamics/solver/cpu/hknpCpuSolverImpl.cpp:248
namespace ns_hknpAddActiveBodyPairsProcess {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}
extern unsigned long hkMonitorStream_m_instance;
extern "C" char str_Et[];

struct ProfileEvent {
    const void* m_name;      // +0x00
    unsigned int m_ticks;    // +0x08
};

struct ProfileLog {
    unsigned __int64 m_unk00;
    ProfileEvent* m_current; // +0x08
    unsigned __int64 m_unk10;
    ProfileEvent* m_end;     // +0x18
};


template <class T>
class hknpGrid {
public:
    T* m_data;
    int m_size;
    int m_capacity;
};

class hknpCdPairStream {
public:
    unsigned char m_pad00[8];
    int m_count;             // +0x08
    unsigned char m_pad0c[0x500 - 12];
};

template <class T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacity;
};

class hknpSolverData {
public:
    unsigned char m_pad00[320];
    hkArray<hknpCdPairStream> m_threadData; // +0x140
};


class hknpDeactivationStepInfo {
public:
    hkUnionFind* m_unionFind; // +0x00
    void addActiveBodyPairsBegin();
    void addActiveBodyPairs(hknpCdPairStream const& stream, hknpGrid<hknpIdxRange> const& grid);
    void addActiveBodyPairsEnd();
};

// src: PC_PDB_2019 0x141a7c2b0
void hknpAddActiveBodyPairsProcess(hknpSolverData const* solverData, hknpDeactivationStepInfo* deactivationStepInfo, hknpGrid<hknpIdxRange>* cellIdxToGlobalSolverId)
{
    ProfileLog* monitorStream = (ProfileLog*)TlsGetValue(hkMonitorStream_m_instance);
    if (monitorStream->m_current < monitorStream->m_end) {
        ProfileEvent* h = monitorStream->m_current;
        h->m_name = "TtAddActiveBodyPairs";
        h->m_ticks = (unsigned int)__rdtsc();
        monitorStream->m_current = h + 1;
    }

    deactivationStepInfo->addActiveBodyPairsBegin();

    for (int i = 0; i < solverData->m_threadData.m_size; ++i) {
        hknpCdPairStream const& td = solverData->m_threadData.m_data[i];
        if (td.m_count != 0) {
            deactivationStepInfo->addActiveBodyPairs(td, *cellIdxToGlobalSolverId);
        }
    }

    deactivationStepInfo->addActiveBodyPairsEnd();
    deactivationStepInfo->m_unionFind->collapseTree();

    if (monitorStream->m_current < monitorStream->m_end) {
        ProfileEvent* h = monitorStream->m_current;
        h->m_name = str_Et;
        h->m_ticks = (unsigned int)__rdtsc();
        monitorStream->m_current = h + 1;
    }
}
}   // namespace ns_hknpAddActiveBodyPairsProcess

// @f4 0x141a7c3c0  Havok/physics/internal/dynamics/solver/cpu/hknpCpuSolverImpl.cpp:273
namespace ns_hknpGarbageCollectInactiveCachesProcess {
// src: PC_PDB_2019 0x141a7c3c0

class hknpCollisionCacheStream;
class hknpDeactivationManager;

// The world object the thread context points at; only the two members this
// path reads are named.
struct hknpWorld
{
    unsigned char m_unknown0000[0x1f0];
    hknpCollisionCacheManager* m_collisionCacheManager;                       // 0x1f0
    unsigned char m_unknown1f8[0x2a8];
    hknpDeactivationManager* m_deactivationManager;      // 0x4a0
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;                                  // 0x00
};

// The per-thread event stream the timers append to. One event is a name and a
// low-resolution timestamp, sixteen bytes in all.
struct hkMonitorStreamEvent
{
    const char* m_name;                                  // 0x00
    unsigned int m_time;                                 // 0x08
    unsigned int m_reserved;                             // 0x0c
};

struct hkMonitorStream
{
    char* m_start;                                       // 0x00
    char* m_end;                                         // 0x08
    char* m_unknown10;                                   // 0x10
    char* m_capacity;                                    // 0x18
};

class hknpDeactivationManager
{
public:
    void garbageCollectInactiveCaches(hknpSimulationThreadContext const& tl,
                                      hknpCollisionCacheStream* streamA,
                                      hknpCollisionCacheStream* streamB,
                                      bool full);
};

extern unsigned long hkMonitorStream_m_instance;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

void hknpGarbageCollectInactiveCachesProcess(hknpSimulationThreadContext const& tl, unsigned char cellIdx)
{
    (void)cellIdx;

    hkMonitorStream* monitorStream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));

    hkMonitorStreamEvent* beginEvent = reinterpret_cast<hkMonitorStreamEvent*>(monitorStream->m_end);
    if (monitorStream->m_end < monitorStream->m_capacity)
    {
        beginEvent->m_name = "TtGarbageCollectInactive";
        beginEvent->m_time = (unsigned int)__rdtsc();
        monitorStream->m_end = reinterpret_cast<char*>(beginEvent + 1);
    }

    hknpWorld* world = tl.m_world;
    void* cacheMgr = world->m_collisionCacheManager;
    world->m_deactivationManager->garbageCollectInactiveCaches(
        tl,
        reinterpret_cast<hknpCollisionCacheStream*>(static_cast<char*>(cacheMgr) + 0x600),
        reinterpret_cast<hknpCollisionCacheStream*>(static_cast<char*>(cacheMgr) + 0x700),
        false);

    hkMonitorStreamEvent* endEvent = reinterpret_cast<hkMonitorStreamEvent*>(monitorStream->m_end);
    if (monitorStream->m_end < monitorStream->m_capacity)
    {
        endEvent->m_name = "Et";
        endEvent->m_time = (unsigned int)__rdtsc();
        monitorStream->m_end = reinterpret_cast<char*>(endEvent + 1);
    }
}
}   // namespace ns_hknpGarbageCollectInactiveCachesProcess
