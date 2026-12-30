// Functions of bnet/IDownloader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <utility>
#include <atomic>
#include <intrin.h>
#include <new>

// @f4 0x14261bc30
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_IDownloader_vftable[];
}

void bnet_IDownloader_dtor(void* self)
{
    *(void**)self = bnet_IDownloader_vftable;
}
