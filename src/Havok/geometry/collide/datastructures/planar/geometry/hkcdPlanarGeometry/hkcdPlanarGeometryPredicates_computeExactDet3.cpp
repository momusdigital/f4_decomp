// src: PC_PDB_2019 0x141f1a790
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdPlanarGeometryPredicates[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#include "hkPlanarPrelude.h"

void (*force_computeExactDet3)(const hkcdPlanarGeometryPredicates::Plane&, const hkcdPlanarGeometryPredicates::Plane&, const hkcdPlanarGeometryPredicates::Plane&, hkVector4dComparison&, hkVector4dComparison&) = &hkcdPlanarGeometryPredicates::computeExactDet3;
