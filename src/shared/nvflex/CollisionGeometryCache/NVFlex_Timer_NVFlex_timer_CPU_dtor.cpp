#include "f4_common.h"
#include <windows.h>
#include <map>
#include <list>
#include <utility>

extern "C" __declspec(dllimport) int __stdcall nvtxRangePop();

// The game heap: a static buffer that is set up on first use.
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The game routes the global delete to its own heap.
inline void __cdecl operator delete(void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

namespace NVFlex
{
    double getTimeDouble();

    namespace timer
    {
        class CPU;
    }

    template <class T>
    struct Timer
    {
        ~Timer();

        const char* name;
        double enterTime;
        bool myTimerOff;
    };
}

// Shared timer state (guessed roles from the use below).
extern CRITICAL_SECTION NVFlex_critSec;                              // timer lock
extern std::map<const char*, double> NVFlex_timings;                 // total time per timer name
extern std::map<const char*, std::pair<long, double> > NVFlex_timingsCountAndLast; // call count and last time per name
extern std::list<std::pair<double, double> > NVFlex_timeStack;         // stack of open timers: (child time, start time)

// src: PC_PDB_2019 0x14025a620
template <>
NVFlex::Timer<NVFlex::timer::CPU>::~Timer()
{
    nvtxRangePop();
    if (myTimerOff)
        return;

    EnterCriticalSection(&NVFlex_critSec);

    std::pair<double, double> top = NVFlex_timeStack.back();
    NVFlex_timeStack.pop_back();

    double now = getTimeDouble();
    double elapsed = now - top.second + top.first;
    NVFlex_timings[name] += elapsed;
    NVFlex_timingsCountAndLast[name] = std::make_pair(NVFlex_timingsCountAndLast[name].first + 1, elapsed);

    if (!NVFlex_timeStack.empty())
        NVFlex_timeStack.back().second = now;

    LeaveCriticalSection(&NVFlex_critSec);
}
