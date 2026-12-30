#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry
#include "hkPlanarPrelude.h"
struct _Emit : hkcdPlanarGeometryPrimitives::Plane {
    typedef void (hkcdPlanarGeometryPrimitives::Plane::*Fn)();
    static Fn get() { return &hkcdPlanarGeometryPrimitives::Plane::simplify; }
};
_Emit::Fn force_emit = _Emit::get();
