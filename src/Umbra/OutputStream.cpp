// Functions of Umbra/OutputStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x1428f6c80
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char Umbra_OutputStream_vftable[];
}

void Umbra_OutputStream_dtor(void* self)
{
    *(void**)self = Umbra_OutputStream_vftable;
}
