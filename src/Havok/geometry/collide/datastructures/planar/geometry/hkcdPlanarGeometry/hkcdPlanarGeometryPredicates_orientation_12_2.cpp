// src: PC_PDB_2019 0x141f154c0
// g_vectordConstants[HK_QUADREAL_1] sits at 0x143828850; index 3 x 32 bytes puts the table base at 0x1438287f0.
#define g_vectordConstants g_vectordConstants_2
#include "hkPlanarPrelude.h"

template hkcdPlanarGeometryPredicates::Orientation __cdecl
hkcdPlanarGeometryPredicates::orientation<12>(
    hkVector4dParameter p,
    hkcdPlanarGeometryPredicates::PlaneParam ptPlaneA,
    hkcdPlanarGeometryPredicates::PlaneParam ptPlaneB,
    hkcdPlanarGeometryPredicates::PlaneParam ptPlaneC,
    hkcdPlanarGeometryPredicates::PlaneParam planeD,
    hkIntVectorParameter planeIds,
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* orientationCache);
