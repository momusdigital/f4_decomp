// Functions of bnet/SessionExternalAccountInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <vector>
#include <cstdint>
#include <atomic>

// @f4 0x1425df560
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper_address)(uint64_t);

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
    uint8_t unknown18[72];
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint8_t unknown78[40];
    uint64_t fielda0;
    uint64_t fielda8;
    uint64_t fieldb0;
    uint8_t unknownb8[48];
    uint64_t fielde8;
    uint64_t fieldf0;
    uint64_t fieldf8;
};

void bnet_SessionExternalAccountInfo_dtor(ObservedLayout1* typed1)
{
    const uint64_t value131 = typed1->fielde8;
    if (!(value131 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value131);
        typed1->fielde8 = static_cast<uint64_t>(0);
        typed1->fieldf0 = static_cast<uint64_t>(0);
        typed1->fieldf8 = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = typed1->fielda0;
    if (!(value541 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value541);
        typed1->fielda0 = static_cast<uint64_t>(0);
        typed1->fielda8 = static_cast<uint64_t>(0);
        typed1->fieldb0 = static_cast<uint64_t>(0);
    }
    const uint64_t value931 = typed1->field60;
    if (!(value931 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value931);
        typed1->field60 = static_cast<uint64_t>(0);
        typed1->field68 = static_cast<uint64_t>(0);
        typed1->field70 = static_cast<uint64_t>(0);
    }
    const uint64_t value1201 = typed1->field0;
    if (!(value1201 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value1201);
        typed1->field0 = static_cast<uint64_t>(0);
        typed1->field8 = static_cast<uint64_t>(0);
        typed1->field10 = static_cast<uint64_t>(0);
    }
}

// @f4 0x1425febf0
namespace ns_bnet_SessionExternalAccountInfo_ctor {
void bnet_impl_detail_FixedString_Append_64_uint64(void* self, const char* data, unsigned __int64 length);
void bnet_impl_detail_FixedString_Append_32_uint64(void* self, const char* data, unsigned __int64 length);
void bnet_impl_detail_FixedString_Append_40_uint64(void* self, const char* data, unsigned __int64 length);

template <int K>
struct Callee;

template <>
struct Callee<0>
{
	static void call(void* self, const char* data, unsigned __int64 length) { bnet_impl_detail_FixedString_Append_64_uint64(self, data, length); }
};

template <>
struct Callee<1>
{
	static void call(void* self, const char* data, unsigned __int64 length) { bnet_impl_detail_FixedString_Append_32_uint64(self, data, length); }
};

template <>
struct Callee<2>
{
	static void call(void* self, const char* data, unsigned __int64 length) { bnet_impl_detail_FixedString_Append_40_uint64(self, data, length); }
};

// The heap block of a string, freed when copying the text fails.
struct HeapBlock
{
	char* volatile data;
	char* volatile end;
	char* cap;

	HeapBlock() { data = 0; end = 0; cap = 0; }
	~HeapBlock();
};

template <int N, int K>
struct FS
{
	HeapBlock heap;
	unsigned __int64 len;
	char bytes[N];

	~FS();
	FS(const FS& other) : len(0)
	{
		bytes[0] = 0;
		heap.end = heap.data;
		char* source = other.heap.data;
		const char* p = (other.heap.cap == source) ? other.bytes : source;
		Callee<K>::call(this, p, other.len);
	}
	FS(const FS& other, bool) : len(0)
	{
		bytes[0] = 0;
		heap.end = heap.data;
		unsigned __int64 n = other.len;
		char* source = other.heap.data;
		const char* p = (other.heap.cap == source) ? other.bytes : source;
		Callee<K>::call(this, p, n);
	}
};

namespace bnet {

class SessionExternalAccountInfo
{
public:
	FS<64, 0> a;
	FS<32, 1> b;
	FS<40, 2> c;
	FS<40, 2> d;

	SessionExternalAccountInfo(const SessionExternalAccountInfo& other, int unused = 0);
};

// src: PC_PDB_2019 0x1425febf0
SessionExternalAccountInfo::SessionExternalAccountInfo(const SessionExternalAccountInfo& other, int)
	: a(other.a), b(other.b), c(other.c), d(other.d, false)
{
}

} // namespace bnet
}   // namespace ns_bnet_SessionExternalAccountInfo_ctor

// @f4 0x1425ff630
namespace ns_bnet_SessionExternalAccountInfo_operator_assign {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x3f];
    unsigned char m60;
    uint8_t pad61[0x17];
    void* m78;
    uint8_t pad80[0x20];
    unsigned char ma0;
    uint8_t pada1[0x47];
    unsigned char me8;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x3f];
    void* m60;
    uint8_t pad68[0x8];
    void* m70;
    void* m78;
    unsigned char m80;
    uint8_t pad81[0x1f];
    void* ma0;
    uint8_t pada8[0x8];
    void* mb0;
    void* mb8;
    unsigned char mc0;
    uint8_t padc1[0x27];
    void* me8;
    uint8_t padf0[0x8];
    void* mf8;
    void* m100;
    unsigned char m108;
};

struct Object3
{
    void* m0;
    void* m8;
    uint8_t pad10[0x10];
    unsigned char m20;
};

struct Object4
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

struct Object5
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

void bnet_impl_detail_FixedString_Append_64_uint64(Object*, void*, void*);
void bnet_impl_detail_FixedString_Append_40_uint64(void*, void*, void*);
void bnet_impl_detail_FixedString_Append_32_uint64(Object3*, void*, void*);

void* bnet_SessionExternalAccountInfo_operator_assign(Object* apArg1, Object2* apArg2)
{
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m8 = (&apArg1->m0)[0];
    void* value = (&apArg2->m0)[0];
    if (apArg2->m10 == apArg2->m0)
    {
        value = &apArg2->m20;
    }
    bnet_impl_detail_FixedString_Append_64_uint64(apArg1, value, apArg2->m18);
    apArg1->m78 = 0;
    Object3* sub = (Object3*)&apArg1->m60;
    sub->m20 = 0;
    sub->m8 = (&sub->m0)[0];
    void* value3 = apArg2->m60;
    if (apArg2->m70 == apArg2->m60)
    {
        value3 = &apArg2->m80;
    }
    bnet_impl_detail_FixedString_Append_32_uint64(sub, value3, apArg2->m78);
    Object4* sub2 = (Object4*)&apArg1->ma0;
    sub2->m18 = 0;
    sub2->m20 = 0;
    sub2->m8 = (&sub2->m0)[0];
    void* value5 = apArg2->ma0;
    if (apArg2->mb0 == apArg2->ma0)
    {
        value5 = &apArg2->mc0;
    }
    bnet_impl_detail_FixedString_Append_40_uint64(sub2, value5, apArg2->mb8);
    Object5* sub3 = (Object5*)&apArg1->me8;
    sub3->m18 = 0;
    sub3->m20 = 0;
    sub3->m8 = (&sub3->m0)[0];
    void* value7 = apArg2->me8;
    void* arg7;
    if (apArg2->mf8 == apArg2->me8)
    {
        arg7 = apArg2->m100;
        value7 = &apArg2->m108;
    }
    else
    {
        arg7 = apArg2->m100;
    }
    bnet_impl_detail_FixedString_Append_40_uint64(sub3, value7, arg7);
    return apArg1;
}
}   // namespace ns_bnet_SessionExternalAccountInfo_operator_assign
