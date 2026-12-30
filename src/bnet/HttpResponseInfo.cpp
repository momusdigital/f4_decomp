// Functions of bnet/HttpResponseInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <atomic>
#include "BSSpinLock.h"
#include <cstdint>
#include <new>
#include <utility>

// @f4 0x1425fc200
namespace ns_bnet_HttpResponseInfo_operator_assign {
struct Inner {
    uint64_t pad0;
    uint64_t x;
    uint8_t f;
};

struct Src {
    uint32_t a;
    uint32_t b;
};

extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(void* dst, void* src, uint64_t v);

struct Thing {
    uint32_t a;
    uint32_t b;
};

static inline void MoveInner(Inner* dst, Inner* s)
{
    dst->x = 0;
    dst->f = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dst, (uint8_t*)s + 0x10, s->x);
    s->x = 0;
    s->f = 0;
}

Thing* bnet_HttpResponseInfo_operator_assign(Thing* self, Src* src)
{
    self->a = src->a;
    self->b = src->b;
    MoveInner((Inner*)((uint8_t*)self + 8), (Inner*)((uint8_t*)src + 8));
    MoveInner((Inner*)((uint8_t*)self + 0x218), (Inner*)((uint8_t*)src + 0x218));
    return self;
}
}   // namespace ns_bnet_HttpResponseInfo_operator_assign

// @f4 0x1425ff450
namespace ns_bnet_HttpResponseInfo_operator_assign_2 {
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(void* self, void* src, void* r8);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x210];
    uint8_t unk218[0x10];
};

extern "C" Cls* bnet_HttpResponseInfo_operator_assign_2(Cls* self, uint8_t* src)
{
    self->unk00 = *reinterpret_cast<uint32_t*>(src);
    self->unk04 = *reinterpret_cast<uint32_t*>(src + 4);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self) + 8;
    *reinterpret_cast<void**>(dst + 8) = nullptr;
    dst[0x10] = 0;
    void* r8 = *reinterpret_cast<void**>(src + 0x10);
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dst, src + 0x18, r8);
    uint8_t* dst2 = reinterpret_cast<uint8_t*>(self) + 0x218;
    *reinterpret_cast<void**>(dst2 + 8) = nullptr;
    dst2[0x10] = 0;
    void* r8b = *reinterpret_cast<void**>(src + 0x220);
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dst2, src + 0x228, r8b);
    return self;
}
}   // namespace ns_bnet_HttpResponseInfo_operator_assign_2

// @f4 0x14260b820
namespace ns_bnet_HttpResponseInfo_ctor_FixedString {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0;
    int m4;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
    uint8_t pad18[0x208];
    void* m220;
    unsigned char m228;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(void*, void*, void*);

Object* bnet_HttpResponseInfo_ctor_FixedString(Object* apArg1, int apArg2, int apArg3, Object2* apArg4)
{
    apArg1->m0 = apArg2;
    apArg1->m4 = apArg3;
    apArg1->m10 = 0;
    Object3* sub = (Object3*)&apArg1->m8;
    sub->m10 = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(sub, &apArg4->m10, apArg4->m8);
    apArg4->m8 = 0;
    apArg4->m10 = 0;
    (&apArg1->m220)[0] = 0;
    Object* result = apArg1;
    apArg1->m228 = 0;
    return result;
}
}   // namespace ns_bnet_HttpResponseInfo_ctor_FixedString

// @f4 0x14260e800
struct Obj { char m_pad[1]; };
Obj* bnet_HttpResponseInfo_GetAdditionalInformation(Obj* self) { return (Obj*)(self + 0x228); }

// @f4 0x14261d5b0
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* bnet_HttpResponseInfo_GetServerMessage(UnkObject* self) {
    return &self->unk18;
}

// @f4 0x142652750
namespace ns_bnet_HttpResponseInfo_ctor {
extern "C" void bnet_impl_detail_FixedString_Append_char_512(void* self, void* arg);

struct Sub {
    uint8_t unk00[8];
    void* field08;
    uint8_t field10;
};

struct Cls {
    uint32_t field0;
    uint32_t field4;
    uint8_t unk08[0x10];
    void* field18;
    uint8_t field20;
    uint8_t unk21[0x1f7];
    uint8_t unk218[0x10];
    void* field228;
    uint8_t field230;
};

extern "C" Cls* bnet_HttpResponseInfo_ctor(Cls* self, uint32_t a, uint32_t b, void* c, void* d)
{
    self->field0 = a;
    self->field4 = b;
    Sub* p = reinterpret_cast<Sub*>(&self->unk08);
    p->field08 = nullptr;
    p->field10 = 0;
    bnet_impl_detail_FixedString_Append_char_512(p, c);
    Sub* q = reinterpret_cast<Sub*>(self->unk218);
    q->field08 = nullptr;
    q->field10 = 0;
    bnet_impl_detail_FixedString_Append_char_512(q, d);
    return self;
}
}   // namespace ns_bnet_HttpResponseInfo_ctor
