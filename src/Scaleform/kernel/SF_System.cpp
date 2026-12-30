// Functions of Scaleform/kernel/SF_System in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>

// @f4 0x142040910  Scaleform/kernel/SF_System.cpp:81
namespace ns_Scaleform_System_Destroy {
struct SysAllocBase {
    virtual void unk00();
    virtual void initHeapEngine();
    virtual bool shutdownHeapEngine();
};

extern SysAllocBase* System_pSysAlloc;
extern bool Scaleform_System_HasMemoryLeaks;

void Scaleform_Thread_FinishAllThreads();
void Scaleform_Timer_shutdownTimerSystem();

void Scaleform_System_Destroy()
{
    if (System_pSysAlloc != 0) {
        Scaleform_Thread_FinishAllThreads();
        SysAllocBase* manager = System_pSysAlloc;
        bool result = manager->shutdownHeapEngine();
        System_pSysAlloc = 0;
        Scaleform_System_HasMemoryLeaks = !result;
        Scaleform_Timer_shutdownTimerSystem();
    }
}
}   // namespace ns_Scaleform_System_Destroy

// @f4 0x142040960  Scaleform/kernel/SF_System.cpp:55
namespace ns_Scaleform_System_Init_MemoryHeap {
struct SysAllocBase;

struct SysAllocBase
{
    virtual void vf0();
    virtual void initHeapEngine(void*);
};

extern void* System_pSysAlloc;
void Scaleform_Timer_initializeTimerSystem(void*, void*);

void Scaleform_System_Init_MemoryHeap(void* rootHeapDesc, SysAllocBase* psysAlloc)
{
    if (System_pSysAlloc == 0)
    {
        Scaleform_Timer_initializeTimerSystem(rootHeapDesc, psysAlloc);
        psysAlloc->initHeapEngine(rootHeapDesc);
        System_pSysAlloc = psysAlloc;
    }
}
}   // namespace ns_Scaleform_System_Init_MemoryHeap
