// Functions of Umbra/ImpSemaphore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>
#include <process.h>

// @f4 0x14291bf70
namespace ns_Umbra_ImpSemaphore_ctor_String {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attributes, int32_t initialCount, int32_t maximumCount, const char* name);

struct SemaphoreName {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void** Umbra_ImpSemaphore_ctor_String(void** out, SemaphoreName* name, int32_t initialCount, int32_t maximumCount)
{
    const char* namePtr = nullptr;
    if (name->unk10 != reinterpret_cast<uint64_t>(&name->unk08)) {
        namePtr = reinterpret_cast<const char*>(name->unk10);
    }
    *out = CreateSemaphoreA(nullptr, initialCount, maximumCount, namePtr);
    return out;
}
}   // namespace ns_Umbra_ImpSemaphore_ctor_String

// @f4 0x14291bfc0
// Creates the semaphore with the given counts.
HANDLE* Umbra_ImpSemaphore_ctor(HANDLE* semaphore, LONG initial, LONG maximum)
{
    *semaphore = CreateSemaphoreA(0, initial, maximum, 0);
    return semaphore;
}

// @f4 0x14291c2a0
// Closes the handle and clears it.
void Umbra_ImpSemaphore_dtor(HANDLE* handle)
{
    CloseHandle(*handle);
    *handle = 0;
}

// @f4 0x14291c630
extern "C" {
    typedef uint32_t (__stdcall *PFN_WaitForSingleObject)(void* hHandle, uint32_t dwMilliseconds);
    extern PFN_WaitForSingleObject imp_WaitForSingleObject;
}

bool Umbra_ImpSemaphore_checkDown(void* param_rcx)
{
    void* handle = *reinterpret_cast<void**>(param_rcx);
    uint32_t result = imp_WaitForSingleObject(handle, 0);

    return (result == 0);
}

// @f4 0x14291cc60
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct Event
{
    void* handle;

    bool Umbra_ImpSemaphore_tryDown(unsigned long milliseconds);
};

bool Event::Umbra_ImpSemaphore_tryDown(unsigned long milliseconds)
{
    return WaitForSingleObject(handle, milliseconds) == 0;
}
