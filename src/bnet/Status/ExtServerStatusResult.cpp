// Functions of bnet/Status/ExtServerStatusResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <type_traits>
#include <new>
#include <cstdint>
#include <utility>
#include <stdint.h>

// @f4 0x142695c40
uint64_t operator_delete_BGSAIWorldLocation(uint64_t);
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper_address)(uint64_t);

uint64_t bnet_Status_ExtServerStatusResult_StatusEntry_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    if (!(value181 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value181);
        *reinterpret_cast<uint64_t*>(arg1 + 0x60) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x68) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
    }
    const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value491 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value491);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        operator_delete_BGSAIWorldLocation(arg1);
    }
    return arg1;
}
