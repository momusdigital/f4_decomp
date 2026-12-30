#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry
#include "hkPlanarPrelude.h"
void (hkcdPlanarGeometryPrimitives::Plane::*force_emit)(const hkInt64Vector4&, const hkSimdInt<128>&, bool) = &hkcdPlanarGeometryPrimitives::Plane::setExactEquation;
