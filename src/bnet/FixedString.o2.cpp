// Functions of bnet/FixedString in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <algorithm>
#include <stdarg.h>
#include <string.h>

// @f4 0x1425a7090
struct bnet_impl_FixedString_40_0_0_bnet_impl_StdAllocator_char_ctor;
void bnet_impl_detail_FixedString_Append_40_0(bnet_impl_FixedString_40_0_0_bnet_impl_StdAllocator_char_ctor* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_40_0_0_bnet_impl_StdAllocator_char_ctor
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_40_0_0_bnet_impl_StdAllocator_char_ctor();
};

bnet_impl_FixedString_40_0_0_bnet_impl_StdAllocator_char_ctor::bnet_impl_FixedString_40_0_0_bnet_impl_StdAllocator_char_ctor() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_40_0(this);
}
