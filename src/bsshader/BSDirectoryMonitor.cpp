// Functions of bsshader/BSDirectoryMonitor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include "shared/BSSemaphore.h"

// @f4 0x1428e0200  bsshader/BSDirectoryMonitor.cpp:194
void* BSDirectoryMonitor_ctor(void** self) { *self = NULL; return self; }

// @f4 0x1428e0220  bsshader/BSDirectoryMonitor.cpp:197
namespace ns_BSDirectoryMonitor_dtor {
// BSDirectoryMonitor_dtor: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class BSThread {
public:
    virtual ~BSThread();
};

struct BSDirectoryMonitor {
    BSThread* object;  // 00

    void BSDirectoryMonitor_dtor();
};

void BSDirectoryMonitor::BSDirectoryMonitor_dtor()
{
    delete object;
    object = 0;
}
}   // namespace ns_BSDirectoryMonitor_dtor

// @f4 0x1428e0250  bsshader/BSDirectoryMonitor.cpp:206
namespace ns_BSDirectoryMonitor_StartMonitoring {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void* BSDirectoryMonitorThread_ctor(void* self, void* a, void* b);
extern "C" void BSThread_Initialize(void* self, uint32_t a, const char* name);
extern "C" void BSThread_SetThreadPriority(void* self, uint32_t a);
extern "C" void BSThread_SetName(void* self, const char* name);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long count, long* prev);

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x50];
    void* semaphore;
    uint8_t unk58[0x19];
    uint8_t unk71;
};

extern "C" bool BSDirectoryMonitor_StartMonitoring(void** self, void* apDirectoryPath, void* arNotificationReceiver)
{
    void* rbx = *self;
    if (rbx == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, 0);
        if (mem != nullptr) {
            rbx = BSDirectoryMonitorThread_ctor(mem, apDirectoryPath, arNotificationReceiver);
        } else {
            rbx = nullptr;
        }
        BSThread_Initialize(rbx, 0x4000, "Directory Monitor");
        BSThread_SetThreadPriority(rbx, 0xFFFFFFFFU);
        BSThread_SetName(rbx, "Directory Monitor");
        *self = rbx;
    }
    Cls* obj = static_cast<Cls*>(rbx);
    if (obj->unk71 != 0) {
        ReleaseSemaphore(obj->semaphore, 1, nullptr);
    }
    return false;
}
}   // namespace ns_BSDirectoryMonitor_StartMonitoring

// @f4 0x1428e0330  bsshader/BSDirectoryMonitor.cpp:221
struct Object {
    char pad00[0x50];
    HANDLE done;     // 50
    HANDLE start;    // 58
    char pad60[0x11];
    bool running;    // 71
};

// Signals the held worker to start and waits until it is done.
void BSDirectoryMonitor_StopMonitoring(Object** holder)
{
    Object* object = *holder;
    if (object) {
        object->running = true;
        ReleaseSemaphore(object->start, 1, 0);
        WaitForSingleObject(object->done, INFINITE);
        object->running = false;
    }
}

// @f4 0x1428e0370  bsshader/BSDirectoryMonitor.cpp:60
namespace ns_BSDirectoryMonitorThread_ctor {
struct BSDirectoryMonitorThread;

struct BSDirectoryMonitorThread
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* SuspendSema; // +0x50
    void* SuspendedSema; // +0x58
    void* pReceiver; // +0x60
    void* pDirectoryPath; // +0x68
    uint8_t bExit;
    uint8_t bSuspended; // +0x70
};

extern unsigned char BSDirectoryMonitorThread_vftable[];
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(int, int, int, int);
void BSThread_ctor(void*, void*, void*);

void* BSDirectoryMonitorThread_ctor(BSDirectoryMonitorThread* apArg1, void* apDirectoryPath_, void* arNotificationReceiver)
{
    BSThread_ctor(apArg1, apDirectoryPath_, arNotificationReceiver);
    apArg1->m0 = BSDirectoryMonitorThread_vftable;
    apArg1->SuspendSema = CreateSemaphoreA(0, 0, 0 + 1, 0);
    (&apArg1->SuspendedSema)[0] = CreateSemaphoreA(0, 0, 0 + 1, 0);
    apArg1->pReceiver = arNotificationReceiver;
    apArg1->pDirectoryPath = apDirectoryPath_;
    apArg1->bExit = 0x0; apArg1->bSuspended = 0x1;
    return apArg1;
}
}   // namespace ns_BSDirectoryMonitorThread_ctor

// @f4 0x1428e03f0  bsshader/BSDirectoryMonitor.cpp:63
namespace ns_BSDirectoryMonitorThread_dtor {
extern "C" void* BSDirectoryMonitorThread_vftable;
extern "C" void BSThread_dtor(void* self);

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct BSDirectoryMonitorThread {
    void* vtable;
    uint8_t unk08[0x48];
    void* handle50;
    void* handle58;
    uint64_t pReceiver;
    uint8_t unk68[0x8];
    uint8_t flag70;
};

extern "C" void BSDirectoryMonitorThread_dtor(BSDirectoryMonitorThread* self)
{
    self->flag70 = 1;
    self->vtable = &BSDirectoryMonitorThread_vftable;
    self->pReceiver = 0;
    CloseHandle(self->handle58);
    CloseHandle(self->handle50);
    BSThread_dtor(self);
}
}   // namespace ns_BSDirectoryMonitorThread_dtor

// @f4 0x1428e0430
namespace ns_BSDirectoryMonitorThread_scalar_deleting_dtor {
// BSDirectoryMonitorThread vftable  // src: RTTI
extern const unsigned char BSDirectoryMonitorThread_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];   // MemoryManager::cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // MemoryManager::uiinitFence

// BSThread::~BSThread  // src: PDB 1.10.155
extern void BSThread_dtor(void* pThread);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* pInitFence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* pMemory, bool bZero);

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);


// src: PDB 1.10.155
struct BSDirectoryMonitorThread {
    const unsigned char* __vftable;  // 0x00
    unsigned char base[0x48];        // 0x08 BSThread state
    BSSemaphore SuspendSema;         // 0x50
    BSSemaphore SuspendedSema;       // 0x58
    void* pReceiver;                 // 0x60
    const char* pDirectoryPath;      // 0x68
    bool bExit;                      // 0x70
    bool bSuspended;                 // 0x71
};

// BSDirectoryMonitorThread::`scalar deleting destructor'  // src: PDB 1.10.155
void* BSDirectoryMonitorThread_scalar_deleting_dtor(BSDirectoryMonitorThread* self, int shouldDelete)
{
    self->bExit = true;
    self->pReceiver = nullptr;
    self->__vftable = BSDirectoryMonitorThread_vftable;
    CloseHandle(self->SuspendedSema.hSemaphore);
    CloseHandle(self->SuspendSema.hSemaphore);
    BSThread_dtor(self);
    if ((shouldDelete & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSDirectoryMonitorThread_scalar_deleting_dtor

// @f4 0x1428e04c0  bsshader/BSDirectoryMonitor.cpp:69
void BSThread_Initialize(void* thread, uint32_t stackSize, const char* name);
void BSThread_SetThreadPriority(void* thread, int32_t processor);
void BSThread_SetName(void* thread, const char* name);

// Creates the "Directory Monitor" thread (16 KB stack) and starts it.
bool BSDirectoryMonitorThread_Init(void* thread)
{
    BSThread_Initialize(thread, 0x4000, "Directory Monitor");
    BSThread_SetThreadPriority(thread, -1);
    BSThread_SetName(thread, "Directory Monitor");
    return true;
}

// @f4 0x1428e0520  bsshader/BSDirectoryMonitor.cpp:152
struct BSDirectoryMonitorThread {
    char pad00[0x50];
    HANDLE done;     // 50
    HANDLE start;    // 58
    char pad60[0x11];
    bool bSuspended;    // 71
    void Suspend();
};

// Signals the worker to start and waits until it is done.
void BSDirectoryMonitorThread::Suspend()
{
    bSuspended = true;
    ReleaseSemaphore(start, 1, 0);
    WaitForSingleObject(done, INFINITE);
    bSuspended = false;
}

// @f4 0x1428e0560  bsshader/BSDirectoryMonitor.cpp:78
namespace ns_BSDirectoryMonitorThread_ThreadProc {
// src: PC_PDB_2019 (BSDirectoryMonitor::NotificationReceiver; the virtual's name is reasoned: slot 1, called with the
// changed file's path)
class BSDirectoryMonitor
{
public:
    class NotificationReceiver
    {
    public:
        virtual ~NotificationReceiver();
        virtual void OnFileModified(const char* apPath);
    };
};

// src: PC_PDB_2019 (BSThread, 0x50 bytes; only ThreadProc's slot is used here, the rest of the layout is unknown)
class BSThread
{
public:
    virtual ~BSThread();
    virtual unsigned int ThreadProc() = 0;

    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
};

// src: PC_PDB_2019 (BSDirectoryMonitorThread layout)
class BSDirectoryMonitorThread : public BSThread
{
public:
    virtual unsigned int ThreadProc();

    BSSemaphore SuspendSema;
    BSSemaphore SuspendedSema;
    BSDirectoryMonitor::NotificationReceiver* pReceiver;
    const char* pDirectoryPath;
    bool bExit;
    bool bSuspended;
};

// The spin-then-sleep wait (as in the verified 0x1427af460 and 0x1424ac560).
// Q14: the counter in this object, not a plain local: with a plain local this, the counter, the buffer and the entry
// pointer rotate through rbp/rbx/rdi/rsi.
struct SpinWait
{
    unsigned int uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait()
    {
        if (uiSleepCount < 10000)
        {
            ++uiSleepCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019 0x1428e0560
unsigned int BSDirectoryMonitorThread::ThreadProc()
{
    if (!pReceiver)
        return 0;
    SpinWait spinWait;
    HANDLE hDirectory = CreateFileA(pDirectoryPath, FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
    if (hDirectory == INVALID_HANDLE_VALUE)
        return 0;
    FILE_NOTIFY_INFORMATION* pBuffer =
        static_cast<FILE_NOTIFY_INFORMATION*>(MemoryManager::Instance().Allocate(0x4000, 0, false));
    DWORD dwbytesReturned = 0;
    while (!bExit)
    {
        if (ReadDirectoryChangesW(hDirectory, pBuffer, 0x4000, TRUE, FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE, &dwbytesReturned, NULL, NULL))
        {
            FILE_NOTIFY_INFORMATION* pInfo;
            do
            {
                pInfo = pBuffer;
                if (pInfo->Action == FILE_ACTION_ADDED || pInfo->Action == FILE_ACTION_MODIFIED || pInfo->Action == FILE_ACTION_RENAMED_NEW_NAME)
                {
                    char mbPath[1024];
                    pInfo->FileName[pInfo->FileNameLength / sizeof(wchar_t)] = 0;
                    wcstombs(mbPath, pInfo->FileName, sizeof(mbPath));
                    pReceiver->OnFileModified(mbPath);
                }
                pBuffer = reinterpret_cast<FILE_NOTIFY_INFORMATION*>(reinterpret_cast<char*>(pBuffer) + pBuffer->NextEntryOffset);
            } while (pInfo->NextEntryOffset > 0);
        }
        spinWait.Wait();
    }
    MemoryManager::Instance().Deallocate(pBuffer, false);
    CloseHandle(hDirectory);
    return 0;
}
}   // namespace ns_BSDirectoryMonitorThread_ThreadProc
