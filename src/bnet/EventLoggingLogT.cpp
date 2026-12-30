// Functions of bnet/EventLoggingLogT in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x14260e8a0
// src: reasoned name

extern unsigned char str_EventLogging[];

void* bnet_EventLoggingLogT_GetName()
{
    return str_EventLogging;
}
