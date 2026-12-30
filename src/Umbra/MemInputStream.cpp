// Functions of Umbra/MemInputStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <string.h>

// @f4 0x1428a3190
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char Umbra_InputStream_vftable[];
}

void Umbra_MemInputStream_dtor(void* self)
{
    *(void**)self = Umbra_InputStream_vftable;
}

// @f4 0x1428f6f30
extern "C" void* memcpy_2(void* dst, const void* src, size_t count);

struct Cls {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t size;
};

extern "C" uint32_t Umbra_MemInputStream_read(Cls* self, void* dst, uint32_t count)
{
    uint32_t avail = count;
    uint32_t* p = &count;
    if (count > self->size) {
        p = &self->size;
    }
    uint32_t n = *p;
    if (dst != nullptr) {
        memcpy_2(dst, self->data, n);
    }
    self->data += n;
    self->size -= n;
    return n;
}
