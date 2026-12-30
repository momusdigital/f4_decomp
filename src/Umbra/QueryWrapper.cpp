// Functions of Umbra/QueryWrapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <cmath>
#include <math.h>

// @f4 0x1428a8370
extern "C" void* Umbra_StackAlloc_allocate(void* self, uint32_t size, uint32_t align);

struct Cls {
    void* unk00;
    void* unk08;
    uint8_t unk10[0x18];
    void* unk28;
    uint32_t unk30;
};

extern "C" Cls* Umbra_QueryWrapper_ctor(Cls* self, uint8_t* arg)
{
    uint8_t* rdi = arg + 8;
    self->unk00 = arg;
    void* rax = Umbra_StackAlloc_allocate(rdi, 0x94, 0);
    void* r8 = rax;
    void* rdx;
    if (rax == nullptr) {
        rdx = nullptr;
    } else {
        rdx = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(rax) + 0x13) & ~static_cast<uintptr_t>(0xf));
        uint32_t eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rdx));
        eax -= static_cast<uint32_t>(reinterpret_cast<uintptr_t>(r8));
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdx) - 4) = eax;
    }
    self->unk08 = rdx;
    uint32_t edx = *reinterpret_cast<uint32_t*>(rdi + 0x10);
    edx -= *reinterpret_cast<uint32_t*>(rdi + 0x18);
    edx -= 0x10;
    edx &= 0xfffffff0U;
    self->unk30 = edx;
    void* rax2 = Umbra_StackAlloc_allocate(rdi, edx, 0);
    self->unk28 = rax2;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax2) + 0x20) = 0;
    return self;
}

// @f4 0x1428a8a80
extern "C" void Umbra_StackAlloc_deallocate(void* self, void* ptr);

struct Umbra_QueryWrapper_dtor_Struct {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void Umbra_QueryWrapper_dtor(Umbra_QueryWrapper_dtor_Struct* self)
{
    void* p28 = self->unk28;
    if (p28 != nullptr) {
        Umbra_StackAlloc_deallocate(reinterpret_cast<uint8_t*>(self->unk00) + 8, p28);
    }
    void* p08 = self->unk08;
    if (p08 != nullptr) {
        uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p08) - 4);
        void* adjusted = reinterpret_cast<uint8_t*>(p08) - offset;
        Umbra_StackAlloc_deallocate(reinterpret_cast<uint8_t*>(self->unk00) + 8, adjusted);
    }
}

// @f4 0x1428b2fb0
// One 0x28-byte list entry.  src: reasoned name
struct Entry {
    uint32_t field0;    // 0x00
    uint32_t pad04;     // 0x04
    uint64_t field8;    // 0x08
    void* field10;      // 0x10
    uint32_t field18;   // 0x18
    uint32_t pad1c;     // 0x1c
    void* field20;      // 0x20
};

// The list: a 0x20-byte header, the last used index at +0x20, then the entries.
// src: reasoned name
struct List {
    uint8_t header[0x20];  // 0x00
    int32_t count;         // 0x20
    uint32_t pad24;        // 0x24
    Entry entries[16];     // 0x28
};

// The owner holding the list pointer at +0x28.  src: reasoned name
struct Self {
    uint8_t pad00[0x28];  // 0x00
    List* list;           // 0x28
};

// The static entry value written at +0x20.  src: reasoned name
extern "C" char Umbra_ParamObjectCopy_Umbra_CameraTransform_1_copy[];

// Handles the aligned size.  src: traced callee
extern "C" void Umbra_ImpCameraTransform_update(void* aligned);

// Registers a 0x28-byte entry in the list.
// src: reasoned name
void Umbra_QueryWrapper_put(Self* self, void* arg2, uint32_t arg3)
{
    if (arg2 == NULL)
        Umbra_ImpCameraTransform_update(NULL);
    else
        Umbra_ImpCameraTransform_update((void*)(((uintptr_t)arg2 + 3) & ~(uintptr_t)3));

    List* list = self->list;
    if (list->count < 16) {
        Entry& entry = list->entries[list->count];
        entry.field0 = arg3;
        entry.field8 = 0x200;
        entry.field10 = arg2;
        entry.field18 = 0xffffffffu;
        entry.field20 = Umbra_ParamObjectCopy_Umbra_CameraTransform_1_copy;
    }

    ++self->list->count;
}
