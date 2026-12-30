// Functions of shared/misc/Defines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1429afa40  shared/misc/Defines.cpp:16
extern uint32_t NiTAbstractPoolAllocator_unsigned_int_ms_kSpinLock_uiLockCount;

void init_NiTAbstractPoolAllocator_unsigned_int_ms_kSpinLock()
{
    NiTAbstractPoolAllocator_unsigned_int_ms_kSpinLock_uiLockCount = 0;
}
