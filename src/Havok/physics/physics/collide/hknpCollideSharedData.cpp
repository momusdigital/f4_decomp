// Functions of Havok/physics/physics/collide/hknpCollideSharedData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1418f2290  Havok/physics/physics/collide/hknpCollideSharedData.cpp:30
struct Source
{
    uint8_t unk000[0x170];
    void* unk170;
    uint8_t unk178[0x1e0 - 0x178];
    uint8_t unk1e0[16];
    uint8_t unk1f0[0x330 - 0x1f0];
    uint8_t unk330;
};

struct Result
{
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[8];
    void* unk18;
    uint8_t unk20[16];
};

void hknpModifierSharedData_initSt(Result* result, Source* source)
{
    __m128 value = *(__m128*)source->unk1e0;
    result->unk18 = &source->unk330;
    result->unk08 = source->unk170;
    *(__m128*)result->unk20 = value;
}

// @f4 0x1418f22c0  Havok/physics/physics/collide/hknpCollideSharedData.cpp:16
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0xb8];
    void* me0; // +0xe0
    uint8_t pade8[0x88];
    void* m170; // +0x170
    uint8_t pad178[0x8];
    unsigned char m180; // +0x180
    uint8_t pad181[0x5f];
    __m128 m1e0; // +0x1e0
    uint8_t pad1f0[0x18];
    unsigned char m208; // +0x208
    uint8_t pad209[0x7];
    unsigned char m210; // +0x210
    uint8_t pad211[0x11f];
    unsigned char m330; // +0x330
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* __restrict m18; // +0x18
    __m128 m20; // +0x20
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    uint8_t pad48[0x20];
    unsigned int m68; // +0x68
    int m6c; // +0x6c
};

Object2* hknpInternalCollideSharedData_ctor(Object2* apArg1, Object* __restrict apArg2)
{
    __m128 value = apArg2->m1e0;
    apArg1->m18 = &apArg2->m330;
    void* value2 = apArg2->m170;
    apArg1->m20 = value;
    apArg1->m8 = value2;
    apArg1->m40 = &apArg2->m180;
    void* value3;
    auto t2 = apArg2->m208;
    auto t1 = t2 ? &apArg2->m210 : 0;
    value3 = t1;
    apArg1->m0 = value3;
    void* value4 = apArg2->m20;
    apArg1->m68 = 0xffffffff;
    apArg1->m30 = value4;
    void* value5 = apArg2->me0;
    apArg1->m6c = 0;
    apArg1->m38 = value5;
    return apArg1;
}

// @f4 0x1418f2330  Havok/common/base/types/hkBaseTypes.h:863
namespace ns_hkPadSpu_hkBlockStream_char_operator_assign {
// src: PC_PDB_2019 0x1418f2330  void hkPadSpu<hknpBody*>::operator=(hknpBody* e)
struct hkPadSpu_hkBlockStream_char_operator_assign
{
    void* ptr;                // 0x00
    void set(void* p);
};

void hkPadSpu_hkBlockStream_char_operator_assign::set(void* e)
{
    ptr = e;
}
}   // namespace ns_hkPadSpu_hkBlockStream_char_operator_assign

// @f4 0x1418f2340  Havok/common/base/types/hkBaseTypes.h:863
namespace ns_hkPadSpu_hkIntSpaceUtil_operator_assign {
// src: PC_PDB_2019 0x1418f2340  void hkPadSpu<hkIntSpaceUtil*>::operator=(hkIntSpaceUtil* e)
struct hkPadSpu_hkIntSpaceUtil_operator_assign
{
    void* ptr;                // 0x00
    void set(void* p);
};

void hkPadSpu_hkIntSpaceUtil_operator_assign::set(void* e)
{
    ptr = e;
}
}   // namespace ns_hkPadSpu_hkIntSpaceUtil_operator_assign

// @f4 0x1418f2350  Havok/common/base/types/hkBaseTypes.h:863
namespace ns_hkPadSpu_hknpBody_operator_assign {
// src: PC_PDB_2019 0x1418f2350  void hkPadSpu<hknpMotion*>::operator=(hknpMotion* e)
struct hkPadSpu_hknpBody_operator_assign
{
    void* ptr;                // 0x00
    void set(void* p);
};

void hkPadSpu_hknpBody_operator_assign::set(void* e)
{
    ptr = e;
}
}   // namespace ns_hkPadSpu_hknpBody_operator_assign

// @f4 0x1418f2360  Havok/common/base/types/hkBaseTypes.h:863
namespace ns_hkPadSpu_hknpMotion_operator_assign {
// src: PC_PDB_2019 0x1418f2360  void hkPadSpu<hknpMotion*>::operator=(hknpMotion* e)
struct hkPadSpu_hknpMotion_operator_assign
{
    void* ptr;                // 0x00
    void set(void* p);
};

void hkPadSpu_hknpMotion_operator_assign::set(void* e)
{
    ptr = e;
}
}   // namespace ns_hkPadSpu_hknpMotion_operator_assign
