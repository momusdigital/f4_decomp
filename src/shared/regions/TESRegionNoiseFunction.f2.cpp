// Functions of shared/regions/TESRegionNoiseFunction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "types/TESRegionNoiseFunction.h"

// @f4 0x140293340  shared/regions/TESRegionNoiseFunction.cpp:237

// src: PC_PDB_2019 0x140293340
float TESRegionNoiseFunction::CosineInterpolate(float afVal1, float afVal2, float afFrac)
{
    if (afFrac <= 0.0f)
        return afVal1;
    if (afFrac >= 1.0f)
        return afVal2;
    float fFactor = (1.0f - cosf(afFrac * 3.1415927f)) * 0.5f;
    return afVal1 * (1.0f - fFactor) + afVal2 * fFactor;
}

// @f4 0x1402937a0  shared/regions/TESRegionNoiseFunction.cpp:52
extern const float real_3f800000;
struct HomogeneousPoint {
  float x;
  float y;
  float z;
};
extern void TESRegionNoiseFunction_GetValue_float(void *owner, float x, float y, bool first,
                          bool second);
// src: reasoned — normalizes a homogeneous point before forwarding its planar
// coordinates.
void ForwardNormalizedPoint(void *owner, const HomogeneousPoint *arCheck,
                            bool abInterp, bool abSmooth) {
  if (arCheck->z != 0.0f) {
    float inverse = real_3f800000 / arCheck->z;
    TESRegionNoiseFunction_GetValue_float(owner, inverse * arCheck->x, inverse * arCheck->y, abInterp, abSmooth);
  } else {
    TESRegionNoiseFunction_GetValue_float(owner, arCheck->x, arCheck->y, abInterp, abSmooth);
  }
}
