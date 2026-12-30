#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry
#include "hkPlanarPrelude.h"
struct Emit_0x : hkcdPlanarGeometryPredicates {
    typedef void (*Fn)(const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, hkVector4dComparison&, hkVector4dComparison&);
    static Fn get() { return &hkcdPlanarGeometryPredicates::computeExactDet4; }
};
void (* const p_0x)(const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, hkVector4dComparison&, hkVector4dComparison&) = Emit_0x::get();
