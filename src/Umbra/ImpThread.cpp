// Functions of Umbra/ImpThread in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>
#include <process.h>

// @f4 0x14291bfe0
namespace ns_Umbra_ImpThread_ctor {
struct Member28
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
	Member28 k28;
};
void Umbra_CriticalSection_ctor(void* apThis);

Object* Umbra_ImpThread_ctor(Object* apThis)
{
	Umbra_CriticalSection_ctor(&apThis->k28);
	apThis->u20 = 0xffffffff;
	apThis->u8 = 0;
	apThis->u18 = 0;
	apThis->u10 = 0;
	apThis->u0 = 0;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace ns_Umbra_ImpThread_ctor

// @f4 0x14291c2c0
namespace ns_Umbra_ImpThread_dtor {
extern "C" void Umbra_ImpThread_waitToFinish(void* self, int flags);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* section);
extern "C" void* imp_DeleteCriticalSection;

struct Umbra_callDestructor_Umbra_ImpThread_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    void* unk30;
};

extern "C" void Umbra_ImpThread_dtor(Umbra_callDestructor_Umbra_ImpThread_Struct* self)
{
    Umbra_ImpThread_waitToFinish(self, -1);
    void* section = self->unk30;
    if (section != nullptr) {
        DeleteCriticalSection(section);
        void* allocator = self->unk28;
        void* block = self->unk30;
        void** vtable = *reinterpret_cast<void***>(allocator);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[2]);
        func(allocator, block);
    }
}
}   // namespace ns_Umbra_ImpThread_dtor

// @f4 0x14291c7e0
namespace ns_Umbra_ImpThread_getState {
struct Object {
    char pad00[0x20];
    uint32_t value;          // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};

// The value at +0x20, read under the object's lock.
uint32_t Umbra_ImpThread_getState(Object* object)
{
    EnterCriticalSection(object->lock);
    uint32_t value = object->value;
    LeaveCriticalSection(object->lock);
    return value;
}
}   // namespace ns_Umbra_ImpThread_getState

// @f4 0x14291c830
namespace ns_Umbra_ImpThread_isFinished {
struct Object {
    char pad00[0x20];
    uint32_t state;          // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};

// True when the state at +0x20, read under the object's lock, is 2.
bool Umbra_ImpThread_isFinished(Object* object)
{
    EnterCriticalSection(object->lock);
    uint32_t state = object->state;
    LeaveCriticalSection(object->lock);
    return state == 2;
}
}   // namespace ns_Umbra_ImpThread_isFinished

// @f4 0x14291c9a0
namespace ns_Umbra_ImpThread_run {
extern "C" __declspec(dllimport) uintptr_t __cdecl _beginthreadex(void* security, uint32_t stackSize, uint32_t(__stdcall* startAddress)(void*), void* argList, uint32_t initFlag, uint32_t* thrdAddr);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* handle, int priority);
extern "C" uint32_t __stdcall Umbra_Thread_run_helper(void* arg);

struct Cls {
    void* thread;
    uint8_t unk08[0x10];
    void* unk18;
    uint32_t unk20;
    int unk24;
};

extern "C" bool Umbra_ImpThread_run(Cls* self, void* arg)
{
    self->unk18 = arg;
    self->unk20 = 0;
    uintptr_t handle = _beginthreadex(nullptr, 0, Umbra_Thread_run_helper, self, 0, nullptr);
    self->thread = reinterpret_cast<void*>(handle);
    if (handle == 0) {
        self->unk20 = 2;
        return false;
    }
    if (self->unk24 != 0) {
        SetThreadPriority(self->thread, self->unk24);
    }
    return true;
}
}   // namespace ns_Umbra_ImpThread_run

// @f4 0x14291cac0
namespace ns_Umbra_ImpThread_setState {
struct Object {
    char pad00[0x20];
    uint32_t value;               // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;       // 30
};

// Sets the value at +0x20 under the object's lock.
void Umbra_ImpThread_setState(Object* object, uint32_t value)
{
    EnterCriticalSection(object->lock);
    object->value = value;
    LeaveCriticalSection(object->lock);
}
}   // namespace ns_Umbra_ImpThread_setState

// @f4 0x14291cbe0
class Task {
public:
    virtual void Unk00();
    virtual int Run(void* argument);  // slot 1
};
struct Job {
    char pad00[8];
    int32_t result;          // 08
    char pad0c[4];
    Task* task;    // 10
    void* argument;          // 18
    int32_t state;           // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};

// Runs the job's task (slot 1) with its argument, marking it running (1) and then done (2) under its lock.
void Umbra_ImpThread_threadMain(Job* job)
{
    EnterCriticalSection(job->lock);
    job->state = 1;
    LeaveCriticalSection(job->lock);
    job->result = job->task->Run(job->argument);
    EnterCriticalSection(job->lock);
    job->state = 2;
    LeaveCriticalSection(job->lock);
}

// @f4 0x14291cd20
namespace ns_Umbra_ImpThread_waitToFinish {
struct Object;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x18];
	unsigned int u20;
	char pad24[0xc];
	unsigned __int64 u30;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);

unsigned char Umbra_ImpThread_waitToFinish(Object* apThis, unsigned int auiArg1)
{
	EnterCriticalSection((void*)apThis->u30);
	unsigned int u202 = apThis->u20;
	LeaveCriticalSection((void*)apThis->u30);
	if (u202 != 0xffffffff)
	{
	unsigned int r2 = (unsigned int)WaitForSingleObject((void*)apThis->u0, (unsigned int)auiArg1);
	if ((unsigned int)r2 == 0x102)
	{
	return 0;
	}
	CloseHandle((void*)apThis->u0);
	apThis->u0 = 0;
	}
	return 1;
}
}   // namespace ns_Umbra_ImpThread_waitToFinish
