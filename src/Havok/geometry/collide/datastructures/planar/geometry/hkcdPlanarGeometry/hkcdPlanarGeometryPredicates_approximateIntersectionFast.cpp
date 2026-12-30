// src: PC_PDB_2019 0x141f185d0
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdPlanarGeometryPredicates[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#include "hkPlanarPrelude.h"

void (__cdecl *force_approxIsectFast)(const hkcdPlanarGeometryPredicates::Plane (&)[3], hkVector4d&) = &hkcdPlanarGeometryPredicates::approximateIntersectionFast;
