// Functions of bnet/VCCS/Currency in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <algorithm>
#include <cstring>
#include <memory>

// @f4 0x1426123b0
void bnet_VCCS_Currency_Info_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_VCCS_Currency_Info_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_VCCS_Currency_Info_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
