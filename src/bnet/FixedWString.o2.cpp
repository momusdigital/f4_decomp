// Functions of bnet/FixedWString in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <algorithm>
#include <stdarg.h>
#include <string.h>

// @f4 0x1425a7130
namespace ns_bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_ctor {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned short u10;
};

struct Member1_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x1];
	Member1_Result0 k1;
};

Result0* bnet_impl_StringUtil_CodePointLength_char(unsigned __int64);
void bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_Set_uint64(Object*, unsigned __int64, void*);

Object* bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	Result0* r0 = bnet_impl_StringUtil_CodePointLength_char(auiArg1);
	bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_Set_uint64(apThis, auiArg1, &r0->k1);
	return apThis;
}
}   // namespace ns_bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_ctor

// @f4 0x1425a7180
struct Object;

uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* source);
void bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_Set_uint64(Object* object, const char* source, uint64_t count);

Object* bnet_impl_FixedWString_operator_assign_40_0(Object* object, const char* source)
{
    uint64_t count = bnet_impl_StringUtil_CodePointLength_char(source);
    bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_Set_uint64(object, source, count + 1);
    return object;
}

// @f4 0x1425a75a0
uint64_t bnet_impl_StringUtil_CodePointLength_char(void* source);
uint64_t bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* object, void* source, uint64_t count);

uint64_t bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_Set(void* object, void* source)
{
    uint64_t count = bnet_impl_StringUtil_CodePointLength_char(source);
    return bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_Set_uint64(object, source, count + 1);
}
