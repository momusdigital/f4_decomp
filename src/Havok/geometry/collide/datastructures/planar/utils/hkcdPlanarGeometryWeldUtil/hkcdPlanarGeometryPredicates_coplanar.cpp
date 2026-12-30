#include "hkPlanarPrelude.h"
hkcdPlanarGeometryPredicates::Coplanarity (__cdecl *force_emit)(const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&) = &hkcdPlanarGeometryPredicates::coplanar;
