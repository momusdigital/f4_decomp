// Functions of Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/hkbRadialSelectorGenerator.h"

// @f4 0x141f53f80  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.cpp:367
extern float real_bf800000;
extern float real_40c90fdb;

float hkbRadialSelectorGenerator::computeFractionOfInterval(float angle, float minAngle, float maxAngle)
{
    if (minAngle == maxAngle)
    {
        if (angle == minAngle)
            return 0.0f;
        return real_bf800000;
    }
    if (minAngle > maxAngle)
    {
        maxAngle += real_40c90fdb;
        if (angle < minAngle)
            angle += real_40c90fdb;
    }
    return (angle - minAngle) / (maxAngle - minAngle);
}
