// Functions of bnet/IProducerConsumerQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>

// @f4 0x1425af810
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable[];
}

void bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_dtor(void* self)
{
    *(void**)self = bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable;
}

// @f4 0x1425f1ef0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_BaseCallback_vftable[];
}

void bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_BaseCallback_dtor(void* self)
{
    *(void**)self = bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_BaseCallback_vftable;
}
