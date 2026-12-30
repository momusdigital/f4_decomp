// Functions of Havok/physics/constraint/data/stiffspring/hkpStiffSpringConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14192d1c0  Havok/physics/constraint/data/stiffspring/hkpStiffSpringConstraintData.cpp:44
struct Range
{
    uint8_t unk00[0x64];
    float low;
    float high;
};

bool* hkpStiffSpringConstraintData_isValid(Range* range, bool* result)
{
    float low = range->low;
    if (low > 0.0f && low <= range->high)
        *result = true;
    else
        *result = false;
    return result;
}
