// Functions of bnet/EntitlementsType/BaseMapping in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <new>
#include <string.h>
#include <stddef.h>
#include <algorithm>
#include <cstring>
#include <stdint.h>
#include <memory>
#include <type_traits>

// @f4 0x142672740
namespace ns_bnet_EntitlementsType_BaseMapping_ctor {
struct Pool_142672740 {
    uint64_t data;
    uint64_t cursor;
    uint64_t end;
    uint64_t limit;
    uint8_t flag;
    void Init() throw() { uint64_t* d = &data; *d = 0; cursor = 0; end = 0; limit = 0; flag = 0; cursor = *d; }
};
void bnet_EntitlementsType_Entitlement_ctor(void* self) throw();

struct Sub_142672740 {
    char d[0x538 - 0x68];
};

struct Obj_142672740 {
    char pad00[0x10];
    Pool_142672740 pool0;
    char pad[0x68 - 0x10 - sizeof(Pool_142672740)];
    Sub_142672740 sub;
    Pool_142672740 pool1;
    char padA[0x588 - 0x538 - sizeof(Pool_142672740)];
    Pool_142672740 pool2;
    char padB[0x5d0 - 0x588 - sizeof(Pool_142672740)];
    Pool_142672740 pool3;
    char padC[0x620 - 0x5d0 - sizeof(Pool_142672740)];
    uint64_t tail;
    uint8_t tailFlag;
};

extern "C" Obj_142672740* bnet_EntitlementsType_BaseMapping_ctor(Obj_142672740* self)
{
    self->pool0.Init();
    bnet_EntitlementsType_Entitlement_ctor(self->sub.d);
    self->pool1.Init();
    self->pool2.Init();
    self->pool3.Init();
    self->tail = 0;
    self->tailFlag = 0;
    return self;
}
}   // namespace ns_bnet_EntitlementsType_BaseMapping_ctor

// @f4 0x142672d70
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* memory);   // free routine

struct Buffer_142672d70
{
    Buffer_142672d70() : data(0), size(0), capacity(0) {}
    ~Buffer_142672d70()
    {
        if (data)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }

    void* data;
    uint64_t size;
    uint64_t capacity;
};

class Member_bnet_EntitlementsType_Entitlement_dtor
{
public:
    ~Member_bnet_EntitlementsType_Entitlement_dtor();
    char data[0x538 - 0x68];
};

class Object_142672d70
{
public:
    ~Object_142672d70();

    char pad00[0x10];
    Buffer_142672d70 buf10;
    char pad28[0x68 - 0x28];
    Member_bnet_EntitlementsType_Entitlement_dtor member68;
    Buffer_142672d70 buf538;
    char pad550[0x588 - 0x550];
    Buffer_142672d70 buf588;
    char pad5a0[0x5d0 - 0x5a0];
    Buffer_142672d70 buf5d0;
};

Object_142672d70::~Object_142672d70()
{
}

// @f4 0x1426733e0
namespace ns_bnet_EntitlementsType_BaseMapping_operator_assign {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    uint8_t pad18[0x8];
    void* m20; // +0x20
    void* m28; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0x37];
    unsigned char m68; // +0x68
    uint8_t pad69[0x4cf];
    void* m538; // +0x538
    uint8_t pad540[0x8];
    void* m548; // +0x548
    void* m550; // +0x550
    unsigned char m558; // +0x558
    uint8_t pad559[0x27];
    int m580; // +0x580
    uint8_t pad584[0x4];
    void* m588; // +0x588
    uint8_t pad590[0x8];
    void* m598; // +0x598
    void* m5a0; // +0x5a0
    unsigned char m5a8; // +0x5a8
    uint8_t pad5a9[0x27];
    void* m5d0; // +0x5d0
    uint8_t pad5d8[0x8];
    void* m5e0; // +0x5e0
    void* m5e8; // +0x5e8
    unsigned char m5f0; // +0x5f0
    uint8_t pad5f1[0x2f];
    void* m620; // +0x620
    unsigned char m628; // +0x628
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0x57];
    unsigned char m68; // +0x68
    uint8_t pad69[0x4cf];
    unsigned char m538; // +0x538
    uint8_t pad539[0x47];
    int m580; // +0x580
    uint8_t pad584[0x4];
    unsigned char m588; // +0x588
    uint8_t pad589[0x47];
    unsigned char m5d0; // +0x5d0
    uint8_t pad5d1[0x47];
    unsigned char m618; // +0x618
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object5
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object6
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object7
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

void bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(Object7*, void*, void*);
void bnet_impl_detail_FixedString_Append_40_uint64(Object4*, void*, void*);
void bnet_impl_detail_FixedString_Append_33_uint64(void*, void*, void*);
void bnet_EntitlementsType_Entitlement_operator_assign(void*, void*);
void bnet_impl_detail_FixedString_Append_50_0(Object3*, void*, void*);

Object2* bnet_EntitlementsType_BaseMapping_operator_assign(Object2* apArg1, Object* apArg2)
{
    (&apArg1->m0)[0] = (&apArg2->m0)[0];
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m18 = 0;
    sub->m20 = 0;
    sub->m8 = (&sub->m0)[0];
    void* value3 = apArg2->m10;
    if (apArg2->m20 == apArg2->m10)
    {
        value3 = &apArg2->m30;
    }
    bnet_impl_detail_FixedString_Append_50_0(sub, value3, apArg2->m28);
    bnet_EntitlementsType_Entitlement_operator_assign(&apArg1->m68, &apArg2->m68);
    Object4* sub2 = (Object4*)&apArg1->m538;
    sub2->m18 = 0;
    sub2->m20 = 0;
    sub2->m8 = (&sub2->m0)[0];
    void* value5 = apArg2->m538;
    if (apArg2->m548 == apArg2->m538)
    {
        value5 = &apArg2->m558;
    }
    bnet_impl_detail_FixedString_Append_40_uint64(sub2, value5, apArg2->m550);
    apArg1->m580 = apArg2->m580;
    Object5* sub3 = (Object5*)&apArg1->m588;
    sub3->m18 = 0;
    sub3->m20 = 0;
    sub3->m8 = (&sub3->m0)[0];
    void* value8 = apArg2->m588;
    if (apArg2->m598 == apArg2->m588)
    {
        value8 = &apArg2->m5a8;
    }
    bnet_impl_detail_FixedString_Append_33_uint64(sub3, value8, apArg2->m5a0);
    Object6* sub4 = (Object6*)&apArg1->m5d0;
    sub4->m18 = 0;
    sub4->m20 = 0;
    sub4->m8 = (&sub4->m0)[0];
    void* value10 = apArg2->m5d0;
    if (apArg2->m5e0 == apArg2->m5d0)
    {
        value10 = &apArg2->m5f0;
    }
    bnet_impl_detail_FixedString_Append_33_uint64(sub4, value10, apArg2->m5e8);
    Object7* sub5 = (Object7*)&apArg1->m618;
    sub5->m8 = 0;
    sub5->m10 = 0;
    bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(sub5, &apArg2->m628, apArg2->m620);
    return apArg1;
}
}   // namespace ns_bnet_EntitlementsType_BaseMapping_operator_assign

// @f4 0x1426cec80
namespace ns_bnet_EntitlementsType_BaseMapping_ctor_2 {
extern "C" void bnet_impl_detail_FixedString_Append_50_0(void*, const char*, unsigned __int64) throw(...);
extern "C" void bnet_impl_detail_FixedString_Append_40_uint64(void*, const char*, unsigned __int64) throw(...);
extern "C" void bnet_impl_detail_FixedString_Append_33_uint64(void*, const char*, unsigned __int64) throw(...);
extern "C" void bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(void*, const char*, unsigned __int64) throw(...);
extern "C" void FUN_1426cef00(void*, const void*) throw(...);

struct Entitlement
{
    struct Blob512
    {
        unsigned __int64 field00;
        unsigned __int64 field08;
        unsigned __int64 field10;
        unsigned __int64 field18;
        char m_buffer[512];
    };
    struct Blob112
    {
        unsigned __int64 field00;
        unsigned __int64 field08;
        unsigned __int64 field10;
        unsigned __int64 field18;
        char m_buffer[112];
    };

    Blob512 field000;
    Blob512 field220;
    Blob112 field440;

    Entitlement(const Entitlement& other);

    ~Entitlement();
};

struct DynStrA
{
    struct DynBufA
    {
        char* volatile first;
        char* volatile last;
        char* end;

        DynBufA() : first(0), last(0), end(0)
        {
        }

        ~DynBufA();
    } dynamicBuffer;
    unsigned __int64 length;
    char m_buffer[56];

    DynStrA(DynStrA& other) : dynamicBuffer(), length(0)
    {
        m_buffer[0] = 0;
        dynamicBuffer.last = dynamicBuffer.first;

        const char* text = other.dynamicBuffer.first;
        if (other.dynamicBuffer.end == text)
            text = other.m_buffer;
        bnet_impl_detail_FixedString_Append_50_0(this, text, other.length);
    }

    ~DynStrA();
};

struct DynStrB
{
    struct DynBufB
    {
        char* volatile first;
        char* volatile last;
        char* end;

        DynBufB() : first(0), last(0), end(0)
        {
        }

        ~DynBufB();
    } dynamicBuffer;
    unsigned __int64 length;
    char m_buffer[40];

    DynStrB(DynStrB& other) : dynamicBuffer(), length(0)
    {
        m_buffer[0] = 0;
        dynamicBuffer.last = dynamicBuffer.first;

        const char* text = other.dynamicBuffer.first;
        if (other.dynamicBuffer.end == text)
            text = other.m_buffer;
        bnet_impl_detail_FixedString_Append_40_uint64(this, text, other.length);
    }

    ~DynStrB();
};

struct DynStrC
{
    struct DynBufC
    {
        char* volatile first;
        char* volatile last;
        char* end;

        DynBufC() : first(0), last(0), end(0)
        {
        }

        ~DynBufC();
    } dynamicBuffer;
    unsigned __int64 length;
    char m_buffer[40];

    DynStrC(DynStrC& other) : dynamicBuffer(), length(0)
    {
        m_buffer[0] = 0;
        dynamicBuffer.last = dynamicBuffer.first;

        const char* text = other.dynamicBuffer.first;
        if (other.dynamicBuffer.end == text)
            text = other.m_buffer;
        bnet_impl_detail_FixedString_Append_33_uint64(this, text, other.length);
    }

    ~DynStrC();
};

struct FixedStrE
{
    unsigned __int64 unk00;
    unsigned __int64 length;
    char m_buffer[256];

    FixedStrE(FixedStrE& other) : length(0)
    {
        m_buffer[0] = 0;

        bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(this, other.m_buffer, other.length);
    }
};

// Two numbers and the name that goes with them.
struct Identifier
{
    int field00;
    int field04;
    DynStrA name;

    Identifier(Identifier& other) : field00(other.field00), field04(other.field04), name(other.name)
    {
    }
    ~Identifier();
};

struct Record
{
    int field00;
    int field04;
    Identifier id08;
    Entitlement entitlement68;
    DynStrB str538;
    int field580;
    DynStrC str588;
    DynStrC str5d0;
    FixedStrE str618;

    Record(Record& other);
};

// src: reasoned copy constructor matching FUN_1426cec80 at 0x1426cec80
Record::Record(Record& other)
    : field00(other.field00),
      id08(other.id08),
      entitlement68(other.entitlement68),
      str538(other.str538),
      field580(other.field580),
      str588(other.str588),
      str5d0(other.str5d0),
      str618(other.str618)
{
}
}   // namespace ns_bnet_EntitlementsType_BaseMapping_ctor_2
