// Functions of bnet/OperationIdProvider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <stdexcept>
#include <bitset>
#include <memory>

// @f4 0x14264b9a0
extern volatile int64_t bnet_OperationIdProvider_s_nextId; // a global counter

// Reasoned: the next value of the global counter (returns the previous one).
int64_t bnet_OperationIdProvider_GetUniqueId()
{
    return _InterlockedExchangeAdd64(&bnet_OperationIdProvider_s_nextId, 1);
}
