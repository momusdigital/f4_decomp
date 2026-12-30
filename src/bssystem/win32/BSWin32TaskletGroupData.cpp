// Functions of bssystem/win32/BSWin32TaskletGroupData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include "BSTArray_inst.h"

// @f4 0x141b6ccc0  bssystem/win32/BSWin32TaskletGroupData.cpp:30
namespace ns_BSWin32TaskletGroupData_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attributes, long initialCount, long maximumCount,
    const char* name);

// The Windows critical section, as the Windows SDK defines it.  src: public documentation
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION {
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);

// A critical section owned by an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSCriticalSection {
    BSCriticalSection() { InitializeCriticalSection(&section); }

    CRITICAL_SECTION section;
};

// The tasklets of one group, and their semaphore.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSWin32TaskletGroupData {
public:
    BSWin32TaskletGroupData();

    virtual ~BSWin32TaskletGroupData();
    bool enabled;
    void* semaphore;
    BSCriticalSection section;
    bool running;
    bool paused;
    bool done;
    uint8_t unknown43;
    uint32_t count;
    uint32_t started;
    uint32_t finished;
};

// src: modding community (Buffout 4 PDB)
BSWin32TaskletGroupData::BSWin32TaskletGroupData() : enabled(true), semaphore(CreateSemaphoreA(0, 0, 1, 0)), running(false), paused(false), done(false), count(0), started(0), finished(0)
{
}
}   // namespace ns_BSWin32TaskletGroupData_ctor

// @f4 0x141b6cd20  bssystem/win32/BSWin32TaskletGroupData.cpp:37
extern "C" void* BSWin32TaskletGroupData_vftable;
extern "C" void* BSWin32TaskletGroupData_dtor_data;
extern "C" void* imp_DeleteCriticalSection;
extern "C" void* imp_CloseHandle;
extern "C" void BSTaskletGroupData_dtor(void* self);

extern "C" void BSWin32TaskletGroupData_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t flag = p[8];
    *reinterpret_cast<void**>(p) = &BSWin32TaskletGroupData_vftable;
    if (flag == 0) {
        reinterpret_cast<void(*)(void*, void*)>(BSWin32TaskletGroupData_dtor_data)(p, nullptr);
    }
    reinterpret_cast<void(*)(void*)>(imp_DeleteCriticalSection)(p + 0x18);
    reinterpret_cast<void(*)(void*)>(imp_CloseHandle)(*reinterpret_cast<void**>(p + 0x10));
    BSTaskletGroupData_dtor(self);
}

// @f4 0x141b6cd70  bssystem/win32/BSWin32TaskletGroupData.cpp:47
namespace ns_BSWin32TaskletGroupData_WaitForCompletion {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

class BSWin32TaskletManager;

// src: RTTI (.?AVBSWin32TaskletGroupData@@); fields from this function
struct BSWin32TaskletGroupData {
    uint8_t unk00[8];
    bool bComplete;           // 08
    uint8_t unk09[7];
    void* CompletionSemaphore;         // 10
    uint8_t unk18[0x28];
    bool bAttached;            // 40
    uint8_t unk41[7];
    uint32_t uiAttached;      // 48
    uint32_t uiCompleted;      // 4C
};

BSWin32TaskletManager* BSWin32TaskletManager_QWin32Instance();                                                       // the tasklet manager
void BSWin32TaskletManager_ProcessTasklet(BSWin32TaskletManager* manager, BSWin32TaskletGroupData* group, void* x);  // runs one queued tasklet

// src: RTTI (slot 1 of BSWin32TaskletGroupData's vtable); the function's name is not known. Waits for the group's
// tasklets (helping to run them, or blocking on the done event), then marks the group finished and idle.
void BSWin32TaskletGroupData_WaitForCompletion(BSWin32TaskletGroupData* group, bool abPoll)
{
    if (group->uiCompleted != group->uiAttached) {
        if (abPoll) {
            do {
                BSWin32TaskletManager_ProcessTasklet(BSWin32TaskletManager_QWin32Instance(), group, 0);
            } while (group->uiCompleted != group->uiAttached);
        } else {
            WaitForSingleObject(group->CompletionSemaphore, 0xFFFFFFFF);
        }
    }
    group->bComplete = true;
    group->bAttached = false;
}
}   // namespace ns_BSWin32TaskletGroupData_WaitForCompletion

// @f4 0x141b6cde0  bssystem/win32/BSWin32TaskletGroupData.cpp:77
namespace ns_BSWin32TaskletGroupData_ForceProcess {
extern "C" void* BSPrecisionTimer_GetTimer();
extern "C" void* BSWin32TaskletManager_QWin32Instance();
extern "C" void BSWin32TaskletManager_ProcessTasklet(void* a, void* b, uint32_t c);
extern "C" float BSPrecisionTimer_fFrequencyMS;

struct BSWin32TaskletGroupData {
    uint8_t unk00[0x48];
    uint32_t uiAttached;
    uint32_t uiCompleted;
};

extern "C" void BSWin32TaskletGroupData_ForceProcess(BSWin32TaskletGroupData* self, float afTimeInMS)
{
    uint32_t eax = self->uiAttached;
    if (self->uiCompleted == eax) {
        return;
    }
    void* rdi = BSPrecisionTimer_GetTimer();
    float f = BSPrecisionTimer_fFrequencyMS * afTimeInMS;
    int64_t rsi = static_cast<int64_t>(f);
    uint32_t edx = self->uiAttached;
    while (self->uiCompleted != edx) {
        void* rax = BSPrecisionTimer_GetTimer();
        int64_t diff = static_cast<int64_t>(reinterpret_cast<uint8_t*>(rax) - reinterpret_cast<uint8_t*>(rdi));
        if (diff > rsi) {
            break;
        }
        void* r = BSWin32TaskletManager_QWin32Instance();
        BSWin32TaskletManager_ProcessTasklet(r, self, 0);
        edx = self->uiAttached;
    }
}
}   // namespace ns_BSWin32TaskletGroupData_ForceProcess

// @f4 0x141b6ceb0
namespace ns_BSWin32TaskletGroupData_scalar_deleting_dtor {
struct BSWin32TaskletGroupData;

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void* BSWin32TaskletGroupData_vftable[];
extern "C" void (*BSWin32TaskletGroupData_dtor_data)(BSWin32TaskletGroupData*, int);
extern "C" void (*imp_DeleteCriticalSection)(CRITICAL_SECTION*);
extern "C" BOOL (*imp_CloseHandle)(HANDLE);

extern "C" void MemoryManager_UpdateInitState(void* allocator, int* lockState);
extern "C" void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);
extern "C" void BSTaskletGroupData_dtor(void* object);

struct BSWin32TaskletGroupData
{
    void* vftable;
    uint8_t bComplete;
    uint8_t unk09;
    uint16_t unk0a;
    uint32_t unk0c;
    HANDLE handle;
    CRITICAL_SECTION criticalSection;
};

BSWin32TaskletGroupData* BSWin32TaskletGroupData_scalar_deleting_dtor(BSWin32TaskletGroupData* object, int flags)
{
    const bool initialized = object->bComplete != 0;
    object->vftable = BSWin32TaskletGroupData_vftable;

    if (!initialized)
        BSWin32TaskletGroupData_dtor_data(object, 0);

    imp_DeleteCriticalSection(&object->criticalSection);
    imp_CloseHandle(object->handle);
    BSTaskletGroupData_dtor(object);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_BSWin32TaskletGroupData_scalar_deleting_dtor

// @f4 0x141b6cf40  bssystem/win32/BSWin32TaskletGroupData.h:81
namespace ns_BSWin32TaskletGroupData_Cancel {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct BSWin32TaskletGroupData {
    char unk00[0x18];
    char section[0x28];  // 18
    char bAttached;          // 40
    bool bAllowTaskAttach;          // 41
    bool bCancelled;          // 42
};

// src: Windows import (Enter/LeaveCriticalSection); under the lock, clears the first flag and sets the second. Name unknown.
void BSWin32TaskletGroupData_Cancel(BSWin32TaskletGroupData* tasklet)
{
    EnterCriticalSection(tasklet->section);
    tasklet->bAllowTaskAttach = false;
    tasklet->bCancelled = true;
    LeaveCriticalSection(tasklet->section);
}
}   // namespace ns_BSWin32TaskletGroupData_Cancel
