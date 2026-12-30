// Functions of bnet/Thread in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <xutility>
#include <intrin.h>
#include <type_traits>
#include <utility>
#include <memory>

// @f4 0x1425ed7e0
namespace ns_bnet_Thread_dtor {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    void* unk00;
    void* handle;
};

extern "C" void bnet_Thread_dtor(Cls* self)
{
    if (self->handle != nullptr) {
        WaitForSingleObject(self->handle, 0xFFFFFFFFU);
        CloseHandle(self->handle);
        self->handle = nullptr;
    }
    void* obj = self->unk00;
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, int);
        Fn fn = reinterpret_cast<Fn>(vtbl[0]);
        fn(obj, 0);
        typedef void (*Fn2)(void*);
        Fn2 fn2 = reinterpret_cast<Fn2>(bnet_impl_detail_ToValue_ctor_helper);
        fn2(obj);
    }
}
}   // namespace ns_bnet_Thread_dtor

// @f4 0x1425ed840
namespace ns_bnet_Thread_Create {
// bnet_Thread_Create: starts the worker thread (2 MB stack) running bnet_Thread_ThreadFunction on this object
// and records its handle and id; returns 0, or the last-error result when either step fails.

extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* a_attributes, unsigned long long a_stackSize,
                                                              unsigned long(__stdcall* a_start)(void*),
                                                              void* a_parameter, unsigned long a_flags,
                                                              unsigned long* a_threadId);
extern "C" __declspec(dllimport) unsigned long __stdcall GetThreadId(void* a_thread);

unsigned long __stdcall bnet_Thread_ThreadFunction(void* a_parameter);
int bnet_WindowsToSDKError_GetLastError();

struct WorkerThread
{
    int bnet_Thread_Create();

    void* unk00;
    void* handle;
    unsigned long id;
};

int WorkerThread::bnet_Thread_Create()
{
    handle = CreateThread(0, 0x200000, bnet_Thread_ThreadFunction, this, 0, 0);
    if (!handle) {
        return bnet_WindowsToSDKError_GetLastError();
    }
    id = GetThreadId(handle);
    if (!id) {
        return bnet_WindowsToSDKError_GetLastError();
    }
    return 0;
}
}   // namespace ns_bnet_Thread_Create

// @f4 0x1425ed8a0
namespace ns_bnet_Thread_Create_uint64 {
extern "C" {
typedef unsigned long (__stdcall* ThreadStartRoutine)(void*);
__declspec(dllimport) void* __stdcall CreateThread(
    void* threadAttributes,
    size_t stackSize,
    ThreadStartRoutine startAddress,
    void* parameter,
    uint32_t creationFlags,
    uint32_t* threadId);
__declspec(dllimport) uint32_t __stdcall GetThreadId(void* thread);
__declspec(dllimport) size_t __stdcall SetThreadAffinityMask(void* thread, size_t threadAffinityMask);
__declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int priority);
}

extern unsigned long __stdcall bnet_Thread_ThreadFunction(void* arg);
extern uint64_t bnet_WindowsToSDKError_GetLastError();

extern const size_t bnet_impl_ThreadType_THREAD_DEFAULT_AFFINITY;
extern const int bnet_impl_ThreadType_THREAD_DEFAULT_PRIORITY;

struct ThreadObject {
    uint64_t pad0;
    void* handle;
    uint32_t threadId;

    uint64_t bnet_Thread_Create_uint64(size_t affinityMask, int priority);
};

uint64_t ThreadObject::bnet_Thread_Create_uint64(size_t affinityMask, int priority) {
    handle = CreateThread(nullptr, 0x200000, &bnet_Thread_ThreadFunction, this, 0, nullptr);
    if (!handle || (threadId = GetThreadId(handle)) == 0) {
        uint64_t err = bnet_WindowsToSDKError_GetLastError();
        if (err != 0) {
            return err;
        }
    }
    if (handle) {
        if (affinityMask != bnet_impl_ThreadType_THREAD_DEFAULT_AFFINITY) {
            if (!SetThreadAffinityMask(handle, affinityMask)) {
                return bnet_WindowsToSDKError_GetLastError();
            }
        }
        if (priority != bnet_impl_ThreadType_THREAD_DEFAULT_PRIORITY) {
            if (!SetThreadPriority(handle, priority)) {
                return bnet_WindowsToSDKError_GetLastError();
            }
        }
    }
    return 0;
}
}   // namespace ns_bnet_Thread_Create_uint64

// @f4 0x1425ed960
namespace ns_bnet_Thread_Shutdown {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct bnet_Thread_Shutdown_Struct {
    uint64_t unk00;
    void* handle;
};

extern "C" void bnet_Thread_Shutdown(bnet_Thread_Shutdown_Struct* self)
{
    void* handle = self->handle;
    if (handle != nullptr) {
        WaitForSingleObject(handle, 0xFFFFFFFF);
        CloseHandle(self->handle);
        self->handle = nullptr;
    }
}
}   // namespace ns_bnet_Thread_Shutdown

// @f4 0x1425ed9a0
namespace ns_bnet_Thread_ThreadFunction {
struct Target {
    virtual void Unused0();
    virtual void Run();
};

// Runs the second virtual function of the object the holder points to; returns 0.
int bnet_Thread_ThreadFunction(Target** holder)
{
    (*holder)->Run();
    return 0;
}
}   // namespace ns_bnet_Thread_ThreadFunction

// @f4 0x1425ed9c0
namespace ns_bnet_Thread_join {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct bnet_Thread_Shutdown_Struct {
    uint64_t unk00;
    void* handle;
};

extern "C" void bnet_Thread_join(bnet_Thread_Shutdown_Struct* self)
{
    void* handle = self->handle;
    if (handle != nullptr) {
        WaitForSingleObject(handle, 0xFFFFFFFF);
        CloseHandle(self->handle);
        self->handle = nullptr;
    }
}
}   // namespace ns_bnet_Thread_join

// @f4 0x1425eda60
namespace ns_bnet_Thread_ctor_NetworkLoop {
extern "C" void* bnet_Thread_Create_uint64(void* self, void* a, uint32_t b);
extern "C" void* bnet_impl_Memory_s_allocator;
extern "C" void* bnet_Caller_void_cdecl_bnet_NetworkLoop_bnet_NetworkLoop_vftable;

struct Cls {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
};

extern "C" Cls* bnet_Thread_ctor_NetworkLoop(Cls* self, void* a, void* b, void* c, uint32_t d)
{
    void* rsi = a;
    void* rdi = b;
    void* rbp = c;
    void* mem = reinterpret_cast<void*(*)(uint64_t)>(bnet_impl_Memory_s_allocator)(0x18);
    void* obj;
    if (mem != nullptr) {
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mem) + 8) = rsi;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mem) + 0x10) = rdi;
        *reinterpret_cast<void**>(mem) = &bnet_Caller_void_cdecl_bnet_NetworkLoop_bnet_NetworkLoop_vftable;
        obj = mem;
    } else {
        obj = nullptr;
    }
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->unk00 = obj;
    self->unk18 = bnet_Thread_Create_uint64(self, rbp, d);
    return self;
}
}   // namespace ns_bnet_Thread_ctor_NetworkLoop

// @f4 0x1425f8a50
namespace ns_bnet_Thread_ctor_InternalBNet {
extern void* bnet_Caller_void_cdecl_bnet_InternalBNet_bnet_InternalBNet_vftable[];

struct bnet_Thread_ctor_InternalBNet_Caller {
    bnet_Thread_ctor_InternalBNet_Caller(void* callback, void* argument) : callback(callback), argument(argument) { vtable = bnet_Caller_void_cdecl_bnet_InternalBNet_bnet_InternalBNet_vftable; }

    void** vtable;
    void* callback;
    void* argument;
};

struct bnet_Thread_ctor_InternalBNet_Handler {
    bnet_Thread_ctor_InternalBNet_Caller* caller;
    uint64_t reserved;
    uint32_t state;
    void* owner;
};

void* bnet_Thread_Create(bnet_Thread_ctor_InternalBNet_Handler* handler);

extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

// Constructor: allocates a caller bound to the callback and argument, and initialises the handler state.
bnet_Thread_ctor_InternalBNet_Handler* bnet_Thread_ctor_InternalBNet(bnet_Thread_ctor_InternalBNet_Handler* handler, void* callback, void* argument)
{
    handler->caller = new (bnet_impl_Memory_s_allocator(0x18)) bnet_Thread_ctor_InternalBNet_Caller(callback, argument);
    handler->reserved = 0;
    handler->state = 0;
    handler->owner = bnet_Thread_Create(handler);
    return handler;
}
}   // namespace ns_bnet_Thread_ctor_InternalBNet
