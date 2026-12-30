// Functions of bnet/AccountInfoResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x142660710
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper)(uint64_t);

void bnet_AccountInfoResult_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0xa8);
    if (!(value131 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0xa8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0xb0) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0xb8) = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value541 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper(value541);
        *reinterpret_cast<uint64_t*>(arg1 + 0x48) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x50) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x58) = static_cast<uint64_t>(0);
    }
    const uint64_t value811 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value811 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper(value811);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}
