// Functions of bnet/ConstLockedPtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x1425ad8e0
// Thunk that enters the critical section at the given address (src: shared symbol map).
void bnet_impl_Mutex_lock(void* section);

// Object whose +0x10 field is the critical section guarding it.
struct LockOwner {
    uint8_t reserved[0x10];
    void* criticalSection;
};

// Guard recording an object together with the owner that locks it.  Name unknown (Q9).
struct LockGuard {
    void* object;
    void* owner;
};

LockGuard* bnet_impl_ConstLockedPtr_ctor(LockGuard* self, void* object, LockOwner* owner)
{
    self->object = object;
    self->owner = owner;
    if (owner)
        bnet_impl_Mutex_lock(&owner->criticalSection);
    return self;
}

// @f4 0x1425adb00
extern "C" {
    extern void bnet_impl_Mutex_unlock(void* rcx);
}

extern "C" void bnet_impl_ConstLockedPtr_dtor(void* rcx)
{
    void* unk8 = *(void**)((uint8_t*)rcx + 8);

    if (unk8 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk8 + 0x10;
        bnet_impl_Mutex_unlock(adjusted_ptr);
    }
}
