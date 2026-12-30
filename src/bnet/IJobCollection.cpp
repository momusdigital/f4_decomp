// Functions of bnet/IJobCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <intrin.h>

// @f4 0x1425ec410
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_IJobCollection_vftable[];
}

void bnet_IJobCollection_dtor(void* self)
{
    *(void**)self = bnet_IJobCollection_vftable;
}
