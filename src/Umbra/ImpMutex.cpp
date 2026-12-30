// Functions of Umbra/ImpMutex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>
#include <process.h>

// @f4 0x14291bf40
namespace ns_Umbra_ImpMutex_ctor {
extern "C" {
    __declspec(dllimport) void* __stdcall CreateMutexA(void* lpThreadSecurityAttributes, int bInitialOwner, const char* lpName);
}

struct MutexContainer {
    void* mutexHandle;
};

MutexContainer* Umbra_ImpMutex_ctor(MutexContainer* self) {
    self->mutexHandle = CreateMutexA(nullptr, 0, nullptr);
    return self;
}
}   // namespace ns_Umbra_ImpMutex_ctor

// @f4 0x14291cca0
// True when the event the holder points to is signalled (waits for it).
bool Umbra_ImpMutex_tryLock(HANDLE* handle, DWORD timeout)
{
    return WaitForSingleObject(*handle, timeout) == WAIT_OBJECT_0;
}
