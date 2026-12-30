#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry
#include "hkPlanarPrelude.h"
void (hkSimdInt<256>::*force_emit)(const hkSimdInt<128>&, const hkSimdInt<128>&) = &hkSimdInt<256>::setUnsignedMul;
