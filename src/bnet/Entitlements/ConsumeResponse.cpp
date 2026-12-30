// Functions of bnet/Entitlements/ConsumeResponse in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <new>
#include <string.h>
#include <stddef.h>
#include <algorithm>
#include <cstring>

// @f4 0x142672ed0
extern "C" void bnet_EntitlementsType_BaseMapping_dtor(void* self);
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

struct Cls_142672ed0 {
    uint8_t unk00[0x730];
    void* unk730;
    void* unk738;
    void* unk740;
    uint8_t unk748[0x30];
    void* unk778;
    void* unk780;
    void* unk788;
};

extern "C" void bnet_Entitlements_ConsumeResponse_dtor(Cls_142672ed0* self)
{
    void* p = self->unk778;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(p);
        self->unk778 = nullptr;
        self->unk780 = nullptr;
        self->unk788 = nullptr;
    }
    void* q = self->unk730;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(q);
        self->unk730 = nullptr;
        self->unk738 = nullptr;
        self->unk740 = nullptr;
    }
    bnet_EntitlementsType_BaseMapping_dtor(self);
}

// @f4 0x142673580
extern "C" void bnet_EntitlementsType_BaseMapping_operator_assign(void* self, void* other);
extern "C" void bnet_impl_detail_FixedString_Append_33_uint64(void* self, void* a, void* b);
extern "C" void bnet_impl_detail_FixedString_Append_40_uint64(void* self, void* a, void* b);

struct Cls {
    uint8_t unk00[0x728];
    uint8_t unk728;
    uint8_t unk729[7];
    uint8_t unk730[0x48];
    uint8_t unk778[0x48];
};

struct Src {
    uint8_t unk00[0x728];
    uint8_t unk728;
    uint8_t unk729[7];
    uint8_t unk730[0x10];
    void* unk740;
    void* unk748;
    uint8_t unk750[0x28];
    uint8_t unk778[0x10];
    void* unk788;
    void* unk790;
    uint8_t unk798[0x28];
};

extern "C" Cls* bnet_Entitlements_ConsumeResponse_operator_assign(Cls* self, Src* other)
{
    bnet_EntitlementsType_BaseMapping_operator_assign(self, other);
    self->unk728 = other->unk728;

    uint8_t* dst1 = self->unk730;
    *reinterpret_cast<void**>(dst1 + 0x18) = nullptr;
    dst1[0x20] = 0;
    *reinterpret_cast<void**>(dst1 + 8) = *reinterpret_cast<void**>(dst1);

    void* rdx1 = *reinterpret_cast<void**>(other->unk730);
    if (other->unk740 == rdx1) {
        rdx1 = other->unk750;
    }
    bnet_impl_detail_FixedString_Append_33_uint64(dst1, rdx1, other->unk748);

    uint8_t* dst2 = self->unk778;
    *reinterpret_cast<void**>(dst2 + 0x18) = nullptr;
    dst2[0x20] = 0;
    *reinterpret_cast<void**>(dst2 + 8) = *reinterpret_cast<void**>(dst2);

    void* rdx2 = *reinterpret_cast<void**>(other->unk778);
    void* r8b = other->unk790;
    if (other->unk788 != rdx2) {
        bnet_impl_detail_FixedString_Append_40_uint64(dst2, rdx2, r8b);
    } else {
        bnet_impl_detail_FixedString_Append_40_uint64(dst2, other->unk798, r8b);
    }

    return self;
}

// @f4 0x1426729b0
// bnet::Entitlements::ConsumeResponse constructor (src: PDB 1.10.155).
// Growable string buffer: dynamic vector header followed by an inline
// character buffer.  Laid out to match the 0x48-byte stride used by the object.
struct GrowBuffer
{
    char* volatile begin;
    char* volatile end;
    char* capacityEnd;
    unsigned __int64 length;
    char inlineData[40];
};

struct ConsumeResponse
{
    unsigned char base[0x730];
    GrowBuffer date;
    GrowBuffer source;
};

extern "C" void bnet_EntitlementsType_BaseMapping_ctor(ConsumeResponse* self);

// bnet::Entitlements::ConsumeResponse::ConsumeResponse  // src: PDB 1.10.155
ConsumeResponse* bnet_Entitlements_ConsumeResponse_ctor(ConsumeResponse* self)
{
    bnet_EntitlementsType_BaseMapping_ctor(self);

    self->date.begin = nullptr;
    self->date.end = nullptr;
    self->date.capacityEnd = nullptr;
    self->date.length = 0;
    self->date.inlineData[0] = 0;
    self->date.end = self->date.begin;

    self->source.begin = nullptr;
    self->source.end = nullptr;
    self->source.capacityEnd = nullptr;
    self->source.length = 0;
    self->source.inlineData[0] = 0;
    self->source.end = self->source.begin;

    return self;
}
