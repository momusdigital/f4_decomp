// Functions of bnet/FileChunk in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <memory>
#include <new>
#include <type_traits>
#include <chrono>
#include <vector>

// @f4 0x1425de040
uint64_t bnet_FileChunk_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg5;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg6;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg3;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg4;
    *reinterpret_cast<uint8_t*>(arg1 + 0x28) = 0;
    reinterpret_cast<std::atomic<uint32_t>*>(arg6 + 0x8)->fetch_add(1);
    return arg1;
}

// @f4 0x1425de070
// src: reasoned from disassembly -- a refcounted lock object holding a CRITICAL_SECTION
// at +0x10, and an owner that locks it around a virtual call then releases its ref.
extern "C" {
    void bnet_impl_Mutex_lock(void*);       // EnterCriticalSection thunk
    void bnet_impl_Mutex_unlock(void*);       // LeaveCriticalSection thunk
    extern void* bnet_impl_detail_ToValue_ctor_helper;      // global free function pointer
}

struct LockObj {
    void* vftable;              // +0x00
    volatile long refCount;     // +0x08
    long refCountPad;           // +0x0c
    char criticalSection[0x18]; // +0x10
};

struct TargetObj {
    void* pTarget;      // +0x00
    LockObj* pLock;     // +0x08
};

// Scoped lock guard: the destructor unlocks, and MSVC emits the EH funclet for it.
struct AutoLock {
    LockObj* lock;
    AutoLock(LockObj* l) : lock(l) { if (lock) bnet_impl_Mutex_lock(&lock->criticalSection); }
    ~AutoLock() { if (lock) bnet_impl_Mutex_unlock(&lock->criticalSection); }
};

void bnet_FileChunk_dtor(TargetObj* self)
{
    {
        AutoLock guard(self->pLock);
        void* target = self->pTarget;
        if (target) {
            void** vt = *(void***)target;
            ((void (*)(void*, TargetObj*))vt[1])(target, self);
        }
    }
    LockObj* lock = self->pLock;
    if (_InterlockedDecrement(&lock->refCount) <= 0 && lock) {
        void** vt = *(void***)lock;
        ((void (*)(void*, void*))vt[0])(lock, 0);
        ((void (*)(void*))bnet_impl_detail_ToValue_ctor_helper)(lock);
    }
}

// @f4 0x1425de0f0
namespace ns_bnet_FileChunk_GetNextChunk {
struct Target {
    virtual uint64_t invoke(void* arg, void* tag) = 0;
};

struct GuardPart {
    uint64_t unk00;
};

struct Guard {
    uint64_t unk00;
    uint64_t unk08;
    GuardPart part;
};

void bnet_impl_Mutex_lock(GuardPart* part);
void bnet_impl_Mutex_unlock(GuardPart* part);

struct GuardLock {
    Guard* guard;

    GuardLock(Guard* g) : guard(g) {
        if (guard)
            bnet_impl_Mutex_lock(&guard->part);
    }
    ~GuardLock() {
        if (guard)
            bnet_impl_Mutex_unlock(&guard->part);
    }
};

struct Context {
    Target* target;
    Guard* guard;
    uint8_t unk10[0x18];
    uint8_t flag;
};

uint64_t bnet_FileChunk_GetNextChunk(Context* context, void* arg, void* tag)
{
    GuardLock lock(context->guard);

    if (context->flag)
        return 0x17000000000002ULL;
    if (!context->target)
        return 0x17000000000000ULL;

    context->flag = 1;
    return context->target->invoke(arg, tag);
}
}   // namespace ns_bnet_FileChunk_GetNextChunk
