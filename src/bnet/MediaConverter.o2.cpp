// Functions of bnet/MediaConverter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>

// @f4 0x1426d6460
extern uint8_t str_size;
extern uint8_t str_url;
uint64_t bnet_impl_StringUtil_CodePointLength_char(char *);
uint8_t bnet_impl_detail_FixedString_Append_char_512_0_uint64(int64_t, char *, uint64_t);
char bnet_BasicSubString_char_operator_eq_2(int64_t, char *);
int bnet_ElementNode_GetSizeType(int64_t, uint8_t *, uint64_t *);
int bnet_ElementNode_GetString(int64_t, uint8_t *, uint64_t *);
uint8_t bnet_JsonSubString_CopyTo_300_1(uint64_t *, int64_t);

void bnet_MediaConverter_ConvertImageFile(int64_t a1,int64_t a2,uint64_t *a3,int64_t a4)
{
    char v1;
    int v2;
    uint64_t v3;
    uint64_t home_8;
    struct { uint64_t f0; uint64_t f1; } m_s28;

    v1 = bnet_BasicSubString_char_operator_eq_2(a1 + 8,"small");
    if (v1 != '\0') {
        *(uint32_t *)(a2 + 0x160) = 0;
        *(uint64_t *)(a2 + 0x168) = 0x300;
        *(uint64_t *)(a2 + 0x170) = 0x1b0;
    }
    else {
        v1 = bnet_BasicSubString_char_operator_eq_2(a1 + 8,"medium");
        if (v1 != '\0') {
            *(uint32_t *)(a2 + 0x160) = 1;
            *(uint64_t *)(a2 + 0x168) = 0x400;
            *(uint64_t *)(a2 + 0x170) = 0x240;
        }
        else {
            v1 = bnet_BasicSubString_char_operator_eq_2(a1 + 8,"large");
            if (v1 != '\0') {
                *(uint32_t *)(a2 + 0x160) = 2;
                *(uint64_t *)(a2 + 0x168) = 0x523;
                *(uint64_t *)(a2 + 0x170) = 0x2e4;
            }
            else {
                *a3 = 0x7000000000067;
                return;
            }
        }
    }
    m_s28.f0 = 0;
    m_s28.f1 = 0;
    v2 = bnet_ElementNode_GetString(a1,&str_url,&m_s28.f0);
    if (v2 != 0) {
        *a3 = 0x2000000000005;
        *(uint64_t *)(a4 + 8) = 0;
        *(uint8_t *)(a4 + 0x10) = 0;
        v3 = bnet_impl_StringUtil_CodePointLength_char("Media converter: \"url\" not found in Json");
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(a4,"Media converter: \"url\" not found in Json",v3);
    }
    else {
        bnet_JsonSubString_CopyTo_300_1(&m_s28.f0,a2);
        home_8 = 0;
        v2 = bnet_ElementNode_GetSizeType(a1,&str_size,&home_8);
        if (v2 != 0) {
            *a3 = 0x2000000000005;
            *(uint64_t *)(a4 + 8) = 0;
            *(uint8_t *)(a4 + 0x10) = 0;
            v3 = bnet_impl_StringUtil_CodePointLength_char("Media converter: \"size\" not found in Json");
            bnet_impl_detail_FixedString_Append_char_512_0_uint64(a4,"Media converter: \"size\" not found in Json",v3);
        }
        else {
            *(uint64_t *)(a2 + 0x158) = home_8;
        }
    }
    return;
}

// @f4 0x1426d6620
namespace ns_bnet_MediaConverter_ConvertLink {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    void* m10;
};

struct Object2
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x4f];
    unsigned char m70;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned char m10;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* bnet_impl_StringUtil_CodePointLength_char(const char*);
void* bnet_impl_detail_FixedString_Append_char_512_0_uint64(void*, const char*, void*);
int bnet_ElementNode_GetString(Object*, const char*, void*);
void* bnet_impl_detail_FixedString_Append_70_uint64(void*, void*, void*, void*);
void* bnet_JsonSubString_CopyTo_300_1(void*, void*);

void bnet_MediaConverter_ConvertLink(Object* apArg1, Object2* apArg2, Object3* apArg3, Object4* apArg4)
{
    StackObj20 tmp;
    void* value = apArg1->m8;
    void* value2 = apArg1->m10;
    apArg2->m18 = 0;
    (&apArg2->m20)[0] = 0;
    apArg2->m8 = apArg2->m0;
    bnet_impl_detail_FixedString_Append_70_uint64(apArg2, value, value2, apArg4);
    tmp.m0 = 0;
    tmp.m8 = 0;
    int result2 = bnet_ElementNode_GetString(apArg1, "url", &tmp);
    if (result2 != 0)
    {
        apArg3->m0 = (void*)0x2000000000005;
        apArg4->m8 = 0;
        apArg4->m10 = 0;
        void* result3 = bnet_impl_StringUtil_CodePointLength_char("Media converter: \"url\" not found in Json");
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(apArg4, "Media converter: \"url\" not found in Json", result3);
    }
    else
    {
        bnet_JsonSubString_CopyTo_300_1(&tmp, &apArg2->m70);
    }
}
}   // namespace ns_bnet_MediaConverter_ConvertLink
