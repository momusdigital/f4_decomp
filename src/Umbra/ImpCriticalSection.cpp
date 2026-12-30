// Functions of Umbra/ImpCriticalSection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x14291bf20
namespace ns_Umbra_ImpCriticalSection_ctor {
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;  // 00
    long LockCount;  // 08
    long RecursionCount;  // 0C
    void* OwningThread;  // 10
    void* LockSemaphore;  // 18
    unsigned __int64 SpinCount;  // 20
};

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* section);

// A critical section with a nesting counter.
struct CriticalSectionLock
{
    _RTL_CRITICAL_SECTION section;  // 00
    uint32_t lockCount;  // 28

    CriticalSectionLock* Umbra_ImpCriticalSection_ctor();
};

// Constructs the lock: initialises the critical section and clears the counter.
CriticalSectionLock* CriticalSectionLock::Umbra_ImpCriticalSection_ctor()
{
    InitializeCriticalSection(&section);
    lockCount = 0;
    return this;
}
}   // namespace ns_Umbra_ImpCriticalSection_ctor
