// Functions of bnet/VCCS/Fulfillment/Item in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <cstdint>
#include <string.h>
#include <new>
#include <type_traits>

// @f4 0x14268c140
extern "C" void bnet_VCCS_Fulfillment_Details_dtor(void*) throw(...);
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Buf {
    void* begin;
    void* end;
    void* cap;

    ~Buf() {
        if (begin) {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct Sub {
    ~Sub() {
        bnet_VCCS_Fulfillment_Details_dtor(this);
    }
};

struct LocalS {
    uint64_t pad0;
    Buf buf;
    uint8_t pad20[0x18];
    Sub sub;
    uint8_t pad39[0x257];
    uint8_t flag;

    ~LocalS();
};

LocalS::~LocalS() {
    if (flag) {
        flag = 0;
    }
}

// @f4 0x14268f020
namespace ns_bnet_VCCS_Fulfillment_Item_ctor {
// The heap block of a string, freed when anything after it fails.
struct CharBlock
{
    char* pFirst;
    char* pLast;
    char* pEnd;

    CharBlock() : pFirst(0), pLast(0), pEnd(0) {}
    ~CharBlock();
};

struct DynFixedString;

void bnet_impl_detail_FixedString_Append_16_0(DynFixedString* str, const char* text, size_t length);

struct DynFixedString {
    CharBlock m_data;
    size_t m_length;
    char m_inline[16];

    DynFixedString(const DynFixedString& other) : m_length(0) {
        m_inline[0] = 0;
        m_data.pLast = m_data.pFirst;
        const char* src = (other.m_data.pEnd == other.m_data.pFirst)
            ? other.m_inline
            : other.m_data.pFirst;
        bnet_impl_detail_FixedString_Append_16_0(this, src, other.m_length);
    }
    ~DynFixedString();
};

struct SubObject {
    uint8_t m_data[0x240];

    void bnet_VCCS_Fulfillment_Details_ctor_2(const SubObject& other);
};

struct bnet_VCCS_Fulfillment_Item_ctor {
    uint64_t m_header;
    DynFixedString m_name;
    SubObject m_sub;
    uint64_t m_value278;
    uint8_t m_flag280;
    uint8_t m_pad281[7];
    uint64_t m_optionalValue;
    uint8_t m_hasOptional;

    bnet_VCCS_Fulfillment_Item_ctor(const bnet_VCCS_Fulfillment_Item_ctor& other);
};

bnet_VCCS_Fulfillment_Item_ctor::bnet_VCCS_Fulfillment_Item_ctor(const bnet_VCCS_Fulfillment_Item_ctor& other)
    : m_header(other.m_header),
      m_name(other.m_name) {
    m_sub.bnet_VCCS_Fulfillment_Details_ctor_2(other.m_sub);
    m_value278 = other.m_value278;
    m_flag280 = other.m_flag280;
    m_hasOptional = other.m_hasOptional;
    if (other.m_hasOptional) {
        m_optionalValue = other.m_optionalValue;
    }
}
}   // namespace ns_bnet_VCCS_Fulfillment_Item_ctor

// @f4 0x142690960
namespace ns_bnet_VCCS_Fulfillment_Item_operator_assign {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned char m28; // +0x28
    uint8_t pad29[0xf];
    unsigned char m38; // +0x38
    uint8_t pad39[0x23f];
    void* m278; // +0x278
    unsigned char m280; // +0x280
    uint8_t pad281[0x7];
    void* m288; // +0x288
    unsigned char m290; // +0x290
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x2f];
    unsigned char m38; // +0x38
    uint8_t pad39[0x23f];
    void* m278; // +0x278
    unsigned char m280; // +0x280
    uint8_t pad281[0x7];
    void* m288; // +0x288
    unsigned char m290; // +0x290
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

void bnet_VCCS_Fulfillment_Details_operator_assign_2(void*, void*);
void bnet_impl_detail_FixedString_Append_16_0(Object3*, void*, void*);

void* bnet_VCCS_Fulfillment_Item_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    Object3* sub = (Object3*)&apArg1->m8;
    sub->m18 = 0;
    (&sub->m20)[0] = 0;
    sub->m8 = sub->m0;
    void* value3 = apArg2->m8;
    if (apArg2->m18 == apArg2->m8)
    {
        value3 = &apArg2->m28;
    }
    bnet_impl_detail_FixedString_Append_16_0(sub, value3, apArg2->m20);
    bnet_VCCS_Fulfillment_Details_operator_assign_2(&apArg1->m38, &apArg2->m38);
    apArg1->m278 = apArg2->m278;
    (&apArg1->m280)[0] = apArg2->m280;
    if (apArg1->m290 != 0)
    {
        if (apArg2->m290 != 0)
        {
            apArg1->m288 = apArg2->m288;
            return apArg1;
        }
        apArg1->m290 = 0;
        return apArg1;
    }
    if (apArg2->m290 != 0)
    {
        (&apArg1->m288)[0] = apArg2->m288;
        apArg1->m290 = 1;
    }
    return apArg1;
}
}   // namespace ns_bnet_VCCS_Fulfillment_Item_operator_assign
