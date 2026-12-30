// Functions of bscore/win32/BSThread_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/CriticalSection.h"
#include "types/BSCriticalSection.h"

// @f4 0x141b15970  bscore/win32/BSThread_Win32.cpp:56
// Does nothing (an empty override or callback).
void SetThreadName_ulong_char()
{
}

// @f4 0x141b15980  bscore/win32/BSThread_Win32.cpp:60
namespace ns_BSThread_ctor {
extern "C" void* BSThread_vftable;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* section);

struct BSThread {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t CriticalSection_CriticalSection_OwningThread;
    uint64_t CriticalSection_CriticalSection_LockSemaphore;
    uint64_t CriticalSection_CriticalSection_SpinCount;
    uint64_t m_ThreadHandle;
    uint64_t m_ParentHandle;
    uint64_t unk40;
    uint8_t bThreadIsActive;
};

extern "C" BSThread* BSThread_ctor(BSThread* self)
{
    self->vtable = &BSThread_vftable;
    InitializeCriticalSection(&self->unk08);
    self->m_ThreadHandle = 0;
    self->m_ParentHandle = 0;
    self->unk40 = 0;
    self->bThreadIsActive = 0;
    return self;
}
}   // namespace ns_BSThread_ctor

// @f4 0x141b159c0  bscore/win32/BSThread_Win32.cpp:69
namespace ns_BSThread_dtor {
extern "C" void* BSThread_vftable;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);

struct BSThread {
    void* vtable;
    uint8_t unk08[0x28];
    void* handle;
    uint8_t unk38[0x10];
    uint8_t flag48;
};

extern "C" void BSThread_dtor(BSThread* self)
{
    self->vtable = &BSThread_vftable;
    if (self->handle != nullptr) {
        self->flag48 = 0;
        EnterCriticalSection(&self->unk08);
        CloseHandle(self->handle);
        self->handle = nullptr;
        LeaveCriticalSection(&self->unk08);
    }
    DeleteCriticalSection(&self->unk08);
}
}   // namespace ns_BSThread_dtor

// @f4 0x141b15a30  bscore/win32/BSThread_Win32.cpp:92
extern "C" __declspec(dllimport) void* __stdcall GetCurrentThread(void);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* attrs, unsigned long long stackSize, unsigned long (__stdcall* start)(void*), void* param, unsigned long flags, unsigned long* threadId);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int priority);
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void* thread);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

unsigned long __stdcall cThreadProc(void* param);

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};


class BSThread
{
public:
    enum StackSize { STACK_DEFAULT = 0 };

    virtual ~BSThread();

    // src: PC_PDB_2019 0x141b15a30
    bool Initialize(StackSize aeStackSize, const char* apName);

    BSCriticalSection CriticalSection;    // 0x08
    void* m_ThreadHandle;                           // 0x30
    void* m_ParentHandle;                           // 0x38
    unsigned int m_ThreadID;                        // 0x40
    unsigned int m_ParentID;                        // 0x44
    volatile bool bThreadIsActive;                  // 0x48
};

bool BSThread::Initialize(StackSize aeStackSize, const char* apName)
{
    ScopedMemoryContext context(0);
    bool result = m_ThreadHandle == 0;
    if (result)
    {
        m_ParentHandle = GetCurrentThread();
        m_ParentID = GetCurrentThreadId();
        m_ThreadHandle = CreateThread(0, aeStackSize, cThreadProc, this, 4, (unsigned long*)&m_ThreadID);
        EnterCriticalSection(&CriticalSection);
        if (m_ThreadHandle)
            SetThreadPriority(m_ThreadHandle, -1);
        bThreadIsActive = true;
        ResumeThread(m_ThreadHandle);
        LeaveCriticalSection(&CriticalSection);
    }
    return result;
}

// @f4 0x141b15b20  bscore/win32/BSThread_Win32.cpp:124
namespace ns_BSThread_Close {

// Takes the critical section.  src: Win32
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* section);

// Releases the critical section.  src: Win32
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* section);

// Closes the handle.  src: Win32
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

// The object that owns a lock and a handle.  src: reasoned name
struct BSThread {
    uint8_t pad00[0x08];       // 0x00
    CriticalSection section;   // 0x08
    void* m_ThreadHandle;              // 0x30
    uint8_t pad38[0x10];       // 0x38
    uint8_t bThreadIsActive;           // 0x48
};

// Closes the handle under the lock when one is open.
// src: reasoned name
void LockedHandle_Close(BSThread* self)
{
    if (self->m_ThreadHandle != NULL) {
        self->bThreadIsActive = 0;

        EnterCriticalSection(&self->section);
        CloseHandle(self->m_ThreadHandle);
        self->m_ThreadHandle = NULL;
        LeaveCriticalSection(&self->section);
    }
}
}   // namespace ns_BSThread_Close

// @f4 0x141b15b70  bscore/win32/BSThread_Win32.cpp:166
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitThread(unsigned long exitCode);

// src: Windows import (ExitThread); ends the calling thread with the code. Name unknown.
void BSThread_Exit(void* unused, unsigned long exitCode)
{
    ExitThread(exitCode);
}

// @f4 0x141b15b90  bscore/win32/BSThread_Win32.cpp:149
// Does nothing (an empty override or callback).
void BSThread_SetThreadProcessor()
{
}

// @f4 0x141b15ba0  bscore/win32/BSThread_Win32.cpp:159
namespace ns_BSThread_SetThreadPriority {
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int priority);

// src: reasoned layout: the thread handle at +0x30
struct BSThread {
    char unk00[0x30];
    void* m_ThreadHandle;  // 30
};

// src: Windows import (SetThreadPriority); sets the thread priority when the thread exists. Name unknown.
void BSThread_SetThreadPriority(BSThread* thread, int aiPriority)
{
    void* handle = thread->m_ThreadHandle;
    if (handle) {
        SetThreadPriority(handle, aiPriority);
    }
}
}   // namespace ns_BSThread_SetThreadPriority

// @f4 0x141b15bc0  bscore/win32/BSThread_Win32.cpp:141
// Does nothing (an empty override or callback).
void BSThread_SetName()
{
}

// @f4 0x141b15bd0  bscore/win32/BSThread_Win32.cpp:80
void BSThread_CallThreadProc();

void cThreadProc(void)
{
    BSThread_CallThreadProc();
    return;
}

// @f4 0x141b15be0
namespace ns_BSThread_scalar_deleting_dtor {
struct BSThread;

struct BSThread
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x27];
    void* m_ThreadHandle; // +0x30
    uint8_t pad38[0x10];
    unsigned char bThreadIsActive; // +0x48
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSThread_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* MemoryManager_Deallocate(void*, BSThread*, int);
void* MemoryManager_UpdateInitState(void*, void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);

BSThread* BSThread_scalar_deleting_dtor(BSThread* apArg1, int apArg2)
{
    apArg1->m0 = BSThread_vftable;
    if (apArg1->m_ThreadHandle != 0)
    {
        apArg1->bThreadIsActive = 0;
        EnterCriticalSection(&apArg1->m8);
        CloseHandle(apArg1->m_ThreadHandle);
        apArg1->m_ThreadHandle = 0;
        LeaveCriticalSection(&apArg1->m8);
    }
    DeleteCriticalSection(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSThread_scalar_deleting_dtor
