#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry
#include "hkPlanarPrelude.h"
void (hkSimdInt<128>::*force_emit)(const hkSimdInt<128>&, hkVector4fComparisonParameter) = &hkSimdInt<128>::setFlipSign;
