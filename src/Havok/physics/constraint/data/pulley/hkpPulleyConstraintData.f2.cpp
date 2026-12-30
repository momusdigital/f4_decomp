// Functions of Havok/physics/constraint/data/pulley/hkpPulleyConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141930e20  Havok/physics/constraint/data/pulley/hkpPulleyConstraintData.cpp:43
uint8_t * hkpPulleyConstraintData_isValid(int64_t argument1,uint8_t *argument2)
{
  if ((0.0 < *(float *)(argument1 + 0x80)) && (0.0 < *(float *)(argument1 + 0x84))) {
    *argument2 = 1;
    return argument2;
  }
  *argument2 = 0;
  return argument2;
}
