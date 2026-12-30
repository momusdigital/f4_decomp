// Functions of bnet/BdkTestLogT in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14261d330
// src: reasoned name

extern unsigned char str_BDK_Test[];

void* bnet_BdkTestLogT_GetName()
{
    return str_BDK_Test;
}
