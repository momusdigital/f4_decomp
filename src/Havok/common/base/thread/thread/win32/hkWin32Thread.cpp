// Functions of Havok/common/base/thread/thread/win32/hkWin32Thread in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "types/hkThread.h"

// @f4 0x14174e1a0  Havok/common/base/thread/thread/win32/hkWin32Thread.cpp:19
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkThread_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}

// @f4 0x14174e1c0  Havok/common/base/thread/thread/win32/hkWin32Thread.cpp:23
namespace ns_hkThread_dtor {
void hkThread_joinThread();

void hkThread_dtor(void)
{
    hkThread_joinThread();
    return;
}
}   // namespace ns_hkThread_dtor

// @f4 0x14174e1d0  Havok/common/base/thread/thread/win32/hkWin32Thread.cpp:47
struct ThreadState
{
    void* handle;
    uint64_t threadId;
};

struct ThreadStatus
{
    int32_t code;
};

ThreadStatus* hkThread_startThread(ThreadState* state, ThreadStatus* status, LPTHREAD_START_ROUTINE startAddress, void* parameter, uint32_t reserved, int32_t stackSize)
{
    HANDLE handle = CreateThread(0, (SIZE_T)stackSize, startAddress, parameter, 0, (LPDWORD)&stackSize);
    state->handle = handle;
    if (handle == 0)
    {
        status->code = 1;
    }
    else
    {
        status->code = 0;
        state->threadId = (uint32_t)stackSize;
    }
    return status;
}

// @f4 0x14174e240  Havok/common/base/thread/thread/win32/hkWin32Thread.cpp:28
namespace ns_hkThread_joinThread {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void *, uint32_t);

void hkThread_joinThread(int64_t *self)
{
  if (*self != 0) {
    WaitForSingleObject((void *)(*self), (uint32_t)(0xffffffff));
    CloseHandle((void *)(*self));
    *self = 0;
  }
  return;
}
}   // namespace ns_hkThread_joinThread

// @f4 0x14174e280  Havok/common/base/thread/thread/win32/hkWin32Thread.cpp:88
namespace ns_hkThread_getStatus {
struct hkThread
{
    void* m_thread;
    uint32_t getStatus();
};

uint32_t hkThread::getStatus()
{
    void* handle = m_thread;
    if (handle == 0)
        return (uint32_t)handle + 2;

    DWORD exitCode;
    GetExitCodeThread(handle, &exitCode);

    return exitCode == 0x103;
}
}   // namespace ns_hkThread_getStatus

// @f4 0x14174e2e0  Havok/common/base/thread/thread/win32/hkWin32Thread.cpp:104
// src: PC_PDB_2019 0x14174e2e0

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();


// src: PC_PDB_2019 0x14174e2e0
size_t hkThread::getMyThreadId()
{
    return static_cast<size_t>(GetCurrentThreadId());
}
