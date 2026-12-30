// Functions of bnet/LockedPtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x1425ad920
void bnet_impl_Mutex_lock(void* counter); // adds a reference

struct Shared
{
    uint8_t unk00[0x10];
    uint8_t counter[1]; // 0x10
};

struct Handle
{
    Handle* bnet_impl_LockedPtr_bnet_impl_AsyncOperation_bnet_impl_SharedMutex_ctor(void* object, Shared* shared);

    void*             object; // 0x00
    Shared* shared; // 0x08
};

// Constructor, written out by hand: stores the pair and takes a reference on the shared part.
Handle* Handle::bnet_impl_LockedPtr_bnet_impl_AsyncOperation_bnet_impl_SharedMutex_ctor(void* object, Shared* shared)
{
    this->object = object;
    this->shared = shared;
    if (shared)
    {
        bnet_impl_Mutex_lock(shared->counter);
    }
    return this;
}

// @f4 0x1425adb20
extern "C" {
    extern void bnet_impl_Mutex_unlock(void* rcx);
}

extern "C" void bnet_impl_LockedPtr_bnet_impl_AsyncOperation_bnet_impl_SharedMutex_dtor(void* rcx)
{
    void* unk8 = *(void**)((uint8_t*)rcx + 8);

    if (unk8 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk8 + 0x10;
        bnet_impl_Mutex_unlock(adjusted_ptr);
    }
}
