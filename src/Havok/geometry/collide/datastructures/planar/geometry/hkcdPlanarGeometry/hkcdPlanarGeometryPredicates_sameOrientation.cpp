// src: PC_PDB_2019 0x141f1e5d0
extern "C" {
    extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdPlanarGeometryPredicates[16 * 4];
    extern __declspec(align(16)) const long long hkVector4dComparison_maskToComparison_hkcdPlanarGeometry[4 * 2];
}
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#include "hkPlanarPrelude.h"

int (__cdecl *force_sameOrientation)(hkcdPlanarGeometryPredicates::PlaneParam, hkcdPlanarGeometryPredicates::PlaneParam) = &hkcdPlanarGeometryPredicates::sameOrientation;
