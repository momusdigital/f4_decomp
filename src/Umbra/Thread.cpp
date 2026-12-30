// Functions of Umbra/Thread in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <stdint.h>
#include <process.h>

// @f4 0x14291c1a0
namespace ns_Umbra_Thread_ctor {
namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
 public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

Allocator* Umbra_getAllocator();

class CriticalSection
{
 public:
    CriticalSection(Allocator* allocator)
    {
        Umbra_CriticalSection_ctor(allocator);
    }

    void Umbra_CriticalSection_ctor(Allocator* allocator);

 private:
    Allocator* m_allocator;
    void* m_imp;
};

class ThreadImp
{
 public:
    ThreadImp(Allocator* allocator) : m_lock(allocator)
    {
        m_id = 0;
        m_param = 0;
        m_priority = -1;
        m_func = 0;
        m_handle = 0;
        m_running = 0;
    }

    void* m_handle;
    int m_id;
    void* m_func;
    void* m_param;
    int m_priority;
    int m_running;
    CriticalSection m_lock;
};

}

namespace Umbra
{
inline void* allocateOrThrow(Allocator* allocator, size_t size)
{
    void* p = allocator->allocate(size, 0);
    if (!p)
        throw OutOfMemoryException();
    return p;
}

class Thread
{
 public:
    Thread(Allocator* allocator);

 private:
    Allocator* m_allocator;
    ThreadImp* m_imp;
};

// src: PDB 1.10.155 0x14291c1a0 (Umbra::Thread::Thread)
Thread::Thread(Allocator* allocator) : m_allocator(allocator)
{
    if (!m_allocator)
        m_allocator = Umbra_getAllocator();
    m_imp = new (allocateOrThrow(m_allocator, sizeof(ThreadImp))) ThreadImp(m_allocator);
}
}
}   // namespace ns_Umbra_Thread_ctor

// @f4 0x14291c3b0
namespace ns_Umbra_Thread_dtor {
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* section);

class Allocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* block);
};

struct Owned
{
    char pad00[0x28];
    Allocator* allocator;     // 0x28
    void* section;                      // 0x30
};

void Umbra_ImpThread_waitToFinish(Owned* owned, int mode);

class Holder
{
public:
    void Umbra_Thread_dtor();

    Allocator* allocator;     // 0x00
    Owned* owned;             // 0x08
};

void Holder::Umbra_Thread_dtor()
{
    Owned* object = owned;
    if (object)
    {
        Umbra_ImpThread_waitToFinish(object, -1);
        if (object->section)
        {
            DeleteCriticalSection(object->section);
            object->allocator->Free(object->section);
        }
        allocator->Free(owned);
    }
}
}   // namespace ns_Umbra_Thread_dtor

// @f4 0x14291c620
extern void (*imp_TlsAlloc)(void);

void Umbra_Thread_allocTls(void)
{
    imp_TlsAlloc();
    return;
}

// @f4 0x14291c6b0
namespace ns_Umbra_Thread_freeTls {
extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long index);

namespace Umbra {

// Thread: a thread and its thread-local storage slots.
class Thread {
public:
    static void freeTls(int index);  // src: modding community (Buffout 4 PDB)
};

// Frees a thread-local storage slot; -1 means none was allocated.
void Thread::freeTls(int index)
{
    if (index != -1) {
        TlsFree(index);
    }
}

}  // namespace Umbra
}   // namespace ns_Umbra_Thread_freeTls

// @f4 0x14291c7c0
// The number of processors the system reports.
DWORD Umbra_Thread_getNumProcessors()
{
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return info.dwNumberOfProcessors;
}

// @f4 0x14291c870
namespace ns_Umbra_Thread_isFinished {
struct Object {
    char pad00[0x20];
    uint32_t state;          // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};
struct Holder {
    char pad00[8];
    Object* object;  // 08
};

// True when the held object's state, read under its lock, is 2.
bool Umbra_Thread_isFinished(Holder* holder)
{
    Object* object = holder->object;
    EnterCriticalSection(object->lock);
    uint32_t state = object->state;
    LeaveCriticalSection(object->lock);
    return state == 2;
}
}   // namespace ns_Umbra_Thread_isFinished

// @f4 0x14291ca00
struct ThreadInfo
{
    uintptr_t handle;
    uint8_t unknown008[0x10];
    void* unknown018;
    uint32_t status;
    int priority;
};

struct ThreadManager
{
    uint8_t unknown000[8];
    ThreadInfo* thread;
};

unsigned __stdcall Umbra_Thread_run_helper(void* context);

bool Umbra_Thread_run(ThreadManager* manager, void* context)
{
    ThreadInfo* thread = manager->thread;
    thread->unknown018 = context;
    thread->status = 0;
    uintptr_t handle = _beginthreadex(NULL, 0, Umbra_Thread_run_helper, thread, 0, NULL);
    thread->handle = handle;
    if (handle == 0)
    {
        thread->status = 2;
        return false;
    }
    if (thread->priority != 0)
        SetThreadPriority((HANDLE)handle, thread->priority);
    return true;
}
