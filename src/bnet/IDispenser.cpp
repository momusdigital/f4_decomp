// Functions of bnet/IDispenser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>

// @f4 0x1425f1ee0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_IDispenser_bnet_Job_vftable[];
}

void bnet_IDispenser_bnet_Job_dtor(void* self)
{
    *(void**)self = bnet_IDispenser_bnet_Job_vftable;
}
