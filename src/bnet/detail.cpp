// Functions of bnet/detail in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <intrin.h>
#include <type_traits>
#include <algorithm>
#include <cstring>
#include <stdint.h>
#include <atomic>
#include "BSSpinLock.h"

// @f4 0x1425ec6e0
void bnet_detail_Composite_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_detail_Composite_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_detail_Composite_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x1425fa0f0
void bnet_detail_Composite_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_detail_implComposite_bnet_ta_ThreadSafe_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_detail_Composite_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x1425fc480
void bnet_detail_Composite_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_detail_implComposite_bnet_ta_NonThreadSafe_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_detail_Composite_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
