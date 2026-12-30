// Functions of bnet/BNetErrorResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>
#include <new>
#include <utility>
#include <memory>
#include <type_traits>

// @f4 0x1425f1220
extern "C" void bnet_impl_detail_FixedString_Append_char_256_0_uint64(void* self, void* src, void* arg);

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

extern "C" Dst* bnet_BNetErrorResult_ctor(Dst* self, Src* src)
{
    self->unk00 = src->unk00;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    *reinterpret_cast<uint64_t*>(p + 8) = 0;
    *(p + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_256_0_uint64(p, reinterpret_cast<uint8_t*>(src) + 0x18, reinterpret_cast<void*>(src->unk10));
    return self;
}

// @f4 0x1425f1260
extern "C" void bnet_impl_detail_FixedString_Append_char_256_0(void* self, void* arg);

struct Cls {
    void* unk00;
    uint8_t unk08[8];
    void* unk10;
    uint8_t unk18;
};

extern "C" Cls* bnet_BNetErrorResult_ctor_BNetError(Cls* self, void* a, void* b)
{
    self->unk00 = a;
    void* p = &self->unk08;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8) = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *(reinterpret_cast<uint8_t*>(p) + 0x10) = 0;
    void* arg = b;
    bnet_impl_detail_FixedString_Append_char_256_0(p, arg);
    return self;
}

// @f4 0x1425f4490
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_BNetErrorResult_GetError(const Object* object)
{
    return object->value;
}
