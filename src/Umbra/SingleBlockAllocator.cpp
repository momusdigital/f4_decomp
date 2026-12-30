// Functions of Umbra/SingleBlockAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>

// @f4 0x1428a31b0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char Umbra_Allocator_vftable[];
}

void Umbra_SingleBlockAllocator_dtor(void* self)
{
    *(void**)self = Umbra_Allocator_vftable;
}

// @f4 0x1428a3480
struct Pool {
    char pad00[8];
    void* block;   // 08
    size_t size;   // 10
    bool taken;    // 18
};

// Hands out the single block once, when it is large enough.
void* Umbra_SingleBlockAllocator_allocate(Pool* pool, size_t size)
{
    if (pool->taken) {
        return 0;
    }
    if (size > pool->size) {
        return 0;
    }
    pool->taken = true;
    return pool->block;
}

// @f4 0x1428a37c0
// Umbra_SingleBlockAllocator_deallocate: clears a byte flag at offset 0x18.
// src: reasoned â€” immediate byte-zero store is a bool set to false.
struct Self {
    void* f00; void* f08; void* f10;
    bool flag18;
};

void Umbra_SingleBlockAllocator_deallocate(Self* self) {
    self->flag18 = false;
}
