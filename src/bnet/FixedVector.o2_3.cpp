// Functions of bnet/FixedVector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <cstdint>
#include <vector>
#include <string.h>
#include <new>
#include <cstdarg>
#include <stdint.h>

// @f4 0x1426b90d0
struct DynArray_1426b7280
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t pad10[8];
    uint64_t count;
};

extern "C" void bnet_impl_FixedVector_CopyStaticToDynamic_char_4000(DynArray_1426b7280* array, uint64_t newCount);
extern "C" void std_vector_char_bnet_impl_StdAllocator_char_push_back_2(DynArray_1426b7280* array, uint8_t* value);

// src: PC_PDB_2019 0x1426b90d0
void bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_push_back(DynArray_1426b7280* array, uint8_t* value)
{
    uint8_t* end = array->end;
    uint8_t* current = value;

    if (array->begin != end) {
        std_vector_char_bnet_impl_StdAllocator_char_push_back_2(array, current);
        array->count = (uint64_t)(array->end - array->begin);
        return;
    }

    uint64_t newCount = array->count + 1;
    if (newCount > 0xfa0) {
        bnet_impl_FixedVector_CopyStaticToDynamic_char_4000(array, newCount);
        std_vector_char_bnet_impl_StdAllocator_char_push_back_2(array, current);
        array->count = (uint64_t)(array->end - array->begin);
        return;
    }

    uint8_t* target = (uint8_t*)array + 0x1f + newCount;
    if (target) {
        *target = *current;
    }
    ++array->count;
}
