// Functions of shared/havok/HeightFieldCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1400678c0  shared/fileio/TES.h:126
extern float real_3f800000;

int WorldToCellCoord(float afVal)
{
  float value1;

  value1 = (float)(int)afVal;
  if (afVal - value1 < 0.0) {
    value1 = value1 - real_3f800000;
  }
  return (int)value1 >> 0xc;
}
