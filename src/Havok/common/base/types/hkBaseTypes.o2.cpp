// Functions of Havok/common/base/types/hkBaseTypes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x1416a50c0  Havok/common/base/types/hkBaseTypes.cpp:75
extern "C" void hkUFloat8_operator_assign_float(void* self, float* value);

void hkUFloat8_operator_assign_double(void* self, double* value)
{
    float v;
    v = static_cast<float>(value[0]);
    hkUFloat8_operator_assign_float(self, &v);
}
