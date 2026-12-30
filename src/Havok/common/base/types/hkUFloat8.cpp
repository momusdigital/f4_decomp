// Functions of Havok/common/base/types/hkUFloat8 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "types/hkUFloat8.h"

// @f4 0x14174cb30  Havok/common/base/types/hkUFloat8.cpp:12
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern const uint16_t encodedFloats[];

uint16_t hkUFloat8::getEncodedFloat(uint8_t index)
{
    return encodedFloats[index];
}
