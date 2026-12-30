// Functions of Scaleform/kernel/SF_Atomic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <new>
#include <stdint.h>
#include <Windows.h>

// @f4 0x14211e2e0  Scaleform/kernel/SF_Atomic.cpp:40
namespace ns_Scaleform_Lock_ctor {
// Win32 entry points used for the one-time lookup.  src: reasoned name
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryA(const char* name);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* module, const char* name);
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* criticalSection);

// The one-time kernel32 lookup state and function pointer.  src: reasoned name
extern "C" uint8_t initTried;
extern "C" void* pInitFn;

typedef void (__stdcall *InitializeCriticalSectionAndSpinCountFn)(void* criticalSection, unsigned long spinCount);

// src: reasoned name — initialises a critical section with a spin count, using
// the kernel32 entry point when it is available.
void* Scaleform_Lock_ctor(void* criticalSection, unsigned int spinCount)
{
    InitializeCriticalSectionAndSpinCountFn initialize;

    if (initTried == 0)
    {
        void* module = LoadLibraryA("kernel32.dll");
        initialize = (InitializeCriticalSectionAndSpinCountFn)GetProcAddress(module, "InitializeCriticalSectionAndSpinCount");
        initTried = 1;
        pInitFn = initialize;
    }
    else
    {
        initialize = (InitializeCriticalSectionAndSpinCountFn)pInitFn;
    }

    if (initialize != NULL)
    {
        initialize(criticalSection, spinCount);
        return criticalSection;
    }

    InitializeCriticalSection(criticalSection);
    return criticalSection;
}
}   // namespace ns_Scaleform_Lock_ctor

// @f4 0x14211e360  Scaleform/kernel/SF_Atomic.cpp:72
namespace Scaleform
{
    // src: PC_PDB_2019 0x14211e360
    class Lock
    {
    public:
        ~Lock();

    private:
        CRITICAL_SECTION cs;
    };

    // src: PC_PDB_2019 0x14211e360
    Lock::~Lock()
    {
        DeleteCriticalSection(&cs);
    }
}
