// Functions of bnet/Mutex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <utility>
#include "MemoryManager.h"
#include <xmemory>

// @f4 0x1425ddfa0
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(void* section, unsigned long spinCount);

// Initialises the critical section with a spin count of 100 and returns it.
void* bnet_impl_Mutex_ctor(void* section)
{
    InitializeCriticalSectionAndSpinCount(section, 100);
    return section;
}

// @f4 0x1425ddfc0
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* criticalSection);

// src: reasoned tail-call wrapper for DeleteCriticalSection
void __cdecl DeleteCriticalSectionThunk(void* criticalSection)
{
    DeleteCriticalSection(criticalSection);
}

// @f4 0x1425ddfd0
extern void (*imp_EnterCriticalSection)(void);

void bnet_impl_Mutex_lock(void)
{
    imp_EnterCriticalSection();
    return;
}

// @f4 0x1425ddfe0
extern void (*imp_LeaveCriticalSection)(void);

void bnet_impl_Mutex_unlock(void)
{
    imp_LeaveCriticalSection();
    return;
}
