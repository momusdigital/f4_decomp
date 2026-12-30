// Functions of bnet/IHttpConnectionProvider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <winsock2.h>
#include <new>
#include <memory>
#include <vector>
#include <string.h>

// @f4 0x1425f22a0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_IHttpConnectionProvider_vftable[];
}

void bnet_IHttpConnectionProvider_dtor(void* self)
{
    *(void**)self = bnet_IHttpConnectionProvider_vftable;
}
