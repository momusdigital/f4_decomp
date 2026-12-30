// Functions of bnet/Entitlements/Item in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <memory>
#include <utility>
#include <new>
#include <vector>
#include "shared/Quad.h"

// @f4 0x1426707e0
namespace ns_bnet_Entitlements_Item_ctor {
void bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(void*, const void*, void*);
void bnet_impl_detail_FixedString_Append_50_uint64(void*, const void*, void*);
void bnet_impl_detail_FixedString_Append_200_uint64(void*, const void*, void*);
void bnet_impl_detail_FixedString_Append_80_uint64(void*, const void*, void*);
void bnet_impl_detail_FixedString_Append_33_uint64(void*, const void*, void*);
void bnet_impl_detail_FixedString_Append_40_uint64(void*, const void*, void*);
void bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_operator_assign(void*, const void*);
void bnet_impl_FixedVector_operator_assign_Platform_8(void*, const void*);

struct FixedStr256
{
    void* m0;
    void* m8;
    char buf[0x100];

    FixedStr256(const FixedStr256& other)
    {
        m8 = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(this, other.buf, other.m8);
    }
};

// The heap block of a string or list, freed when copying the content fails.
template <class Owner>
struct DynBlock
{
    void* volatile m0;
    void* volatile m8;
    void* m10;

    DynBlock()
    {
        m0 = 0;
        m8 = 0;
        m10 = 0;
    }
    ~DynBlock();
};

template <int N, void (*AppendFn)(void*, const void*, void*)>
struct DynStr
{
    DynBlock<char> block;
    void* m18;
    char buf[N];
    DynStr(const DynStr& other) : m18(0)
    {
        buf[0] = 0;
        block.m8 = block.m0;
        const char* p = (const char*)other.block.m0;
        if (other.block.m10 == p)
            p = other.buf;
        AppendFn(this, p, other.m18);
    }
    ~DynStr();
};

template <int N, void (*AssignFn)(void*, const void*)>
struct DynVec
{
    DynBlock<DynVec> block;
    void* m18;
    uint8_t buf[N];
    DynVec(const DynVec& other) : m18(0)
    {
        AssignFn(this, &other);
    }
    ~DynVec();
};

struct bnet_Entitlements_Item_ctor
{
    int m0;
    int m4;
    int m8;
    int mc;
    FixedStr256 s1;
    DynStr<0x38, bnet_impl_detail_FixedString_Append_50_uint64> s2;
    DynStr<0xc8, bnet_impl_detail_FixedString_Append_200_uint64> s3;
    DynStr<0x50, bnet_impl_detail_FixedString_Append_80_uint64> s4;
    int m2d0;
    int m2d4;
    int m2d8;
    int m2dc;
    int m2e0;
    DynStr<0x28, bnet_impl_detail_FixedString_Append_33_uint64> s5;
    uint8_t m330;
    uint8_t m331;
    uint8_t m332;
    void* m338;
    DynStr<0x28, bnet_impl_detail_FixedString_Append_40_uint64> s6;
    FixedStr256 s7;
    DynVec<0x20, bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_operator_assign> v1;
    DynVec<0x20, bnet_impl_FixedVector_operator_assign_Platform_8> v2;

    bnet_Entitlements_Item_ctor(const bnet_Entitlements_Item_ctor& other);
};

bnet_Entitlements_Item_ctor::bnet_Entitlements_Item_ctor(const bnet_Entitlements_Item_ctor& other)
    : m0(other.m0)
    , m4(other.m4)
    , m8(other.m8)
    , mc(other.mc)
    , s1(other.s1)
    , s2(other.s2)
    , s3(other.s3)
    , s4(other.s4)
    , m2d0(other.m2d0)
    , m2d4(other.m2d4)
    , m2d8(other.m2d8)
    , m2dc(other.m2dc)
    , m2e0(other.m2e0)
    , s5(other.s5)
    , m330(other.m330)
    , m331(other.m331)
    , m332(other.m332)
    , m338(other.m338)
    , s6(other.s6)
    , s7(other.s7)
    , v1(other.v1)
    , v2(other.v2)
{
}
}   // namespace ns_bnet_Entitlements_Item_ctor

// @f4 0x142670aa0
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
// src: reasoned
struct Small {
    uint64_t v; uint8_t f;
    void Init() { v = 0; f = 0; }
};
struct Holder {
    char pad0[0x18];
    Small s0;
    char pad1[0x120 - 0x18 - sizeof(Small)];
    RangeBuf r0;
    char pad2[0x178 - 0x120 - sizeof(RangeBuf)];
    RangeBuf r1;
    char pad3[0x260 - 0x178 - sizeof(RangeBuf)];
    RangeBuf r2;
    char pad4[0x2e8 - 0x260 - sizeof(RangeBuf)];
    RangeBuf r3;
    char pad5[0x340 - 0x2e8 - sizeof(RangeBuf)];
    RangeBuf r4;
    char pad6[0x390 - 0x340 - sizeof(RangeBuf)];
    Small s1;
    char pad7[0x498 - 0x390 - sizeof(Small)];
    Quad q0;
    char pad8[0x4d8 - 0x498 - sizeof(Quad)];
    Quad q1;
};

Holder* bnet_Entitlements_Item_ctor_2(Holder* self) {
    self->s0.Init();
    self->r0.Init();
    self->r1.Init();
    self->r2.Init();
    self->r3.Init();
    self->r4.Init();
    self->s1.Init();
    self->q0.Init();
    self->q1.Init();
    return self;
}

// @f4 0x142670eb0
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// The heap block of a string, freed when it has one.
struct TextBlock
{
    void* first;
    void* last;
    void* limit;
    unsigned __int64 length;

    ~TextBlock()
    {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
};

template <int kBytes, int kPart>
struct FixedText
{
    TextBlock block;
    char text[kBytes];
};

template <int kPart>
struct FixedList
{
    TextBlock block;
    char items[0x20];

    ~FixedList()
    {
        if (block.first != block.last)
            block.last = block.first;
        block.length = 0;
    }
};

struct Record
{
    char unk000[0x120];
    FixedText<0x38, 0> text120;
    FixedText<0xc8, 1> text178;
    FixedText<0x50, 2> text260;
    char unk2d0[0x18];
    FixedText<0x28, 3> text2e8;
    char unk330[0x10];
    FixedText<0x28, 4> text340;
    char unk388[0x110];
    FixedList<0> list498;
    FixedList<1> list4d8;

    ~Record();
};

Record::~Record()
{
}
