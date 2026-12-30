// Functions of bnet/IPool in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <cstring>

// @f4 0x1425e9710
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_impl_IPool_vftable[];
}

void bnet_impl_IPool_dtor(void* self)
{
    *(void**)self = bnet_impl_IPool_vftable;
}
