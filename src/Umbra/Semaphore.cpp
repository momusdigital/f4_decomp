// Functions of Umbra/Semaphore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <stdint.h>
#include <process.h>

// @f4 0x14291c0a0
void* AllocateDefaultAlignedBytes(size_t size);

namespace Umbra
{
class String
{
 public:
    const char* toCharPtr() const
    {
        return m_data != m_inline ? m_data : 0;
    }

    void* m_allocator;
    char m_inline[8];
    const char* m_data;
};

class SemaphoreImp
{
 public:
    SemaphoreImp(const String& name, int initialCount, int maxCount)
    {
        m_handle = CreateSemaphoreA(0, initialCount, maxCount, name.toCharPtr());
    }

    static void* operator new(size_t size)
    {
        return AllocateDefaultAlignedBytes(size);
    }

    HANDLE m_handle;
};

class Semaphore
{
 public:
    Semaphore(const String& name, int initialCount, int maxCount);

 private:
    SemaphoreImp* m_imp;
};

// src: PDB 1.10.155 0x14291c0a0 (Umbra::Semaphore::Semaphore)
Semaphore::Semaphore(const String& name, int initialCount, int maxCount)
{
    m_imp = new SemaphoreImp(name, initialCount, maxCount);
}
}

// @f4 0x14291c130
namespace ns_Umbra_Semaphore_ctor {
extern "C" void* operator_new(uint64_t size);
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attrs, long initial, long max, const char* name);

struct SemaphoreHolder {
    void* handle;
};

extern "C" SemaphoreHolder** Umbra_Semaphore_ctor(SemaphoreHolder** out, long initial, long max)
{
    SemaphoreHolder* mem = static_cast<SemaphoreHolder*>(operator_new(8));
    if (mem != nullptr) {
        mem->handle = CreateSemaphoreA(nullptr, initial, max, nullptr);
        *out = mem;
    } else {
        *out = nullptr;
    }
    return out;
}
}   // namespace ns_Umbra_Semaphore_ctor

// @f4 0x14291c350
void operator_delete_BGSAIWorldLocation(void* memory);

// Closes and frees the held handle block, then clears the holder.
void Umbra_Semaphore_dtor(HANDLE** holder)
{
    HANDLE* handle = *holder;
    if (handle) {
        CloseHandle(*handle);
        *handle = 0;
        operator_delete_BGSAIWorldLocation(handle);
    }
    *holder = 0;
}

// @f4 0x14291c650
// True when the event behind the holder is already signalled (does not wait).
bool Umbra_Semaphore_checkDown(HANDLE** holder)
{
    return WaitForSingleObject(**holder, 0) == WAIT_OBJECT_0;
}

// @f4 0x14291cc80
// True when the event behind the holder is signalled (waits for it).
bool Umbra_Semaphore_tryDown(HANDLE** holder, DWORD timeout)
{
    return WaitForSingleObject(**holder, timeout) == WAIT_OBJECT_0;
}
