#include "f4_common.h"
#include "havok_base.h"

// src: PC_PDB_2019 0x14174c9b0
void hkMemoryAllocator::bufFree(void* p, int numBytes)
{
    blockFree(p, numBytes);
}
