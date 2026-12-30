extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdPlanarGeometryPredicates[16*4]; }
#include "hkPlanarPrelude.h"
int (__cdecl *force_emit)(const hkSimdInt<256>&, const hkSimdInt<256>&, const hkSimdInt<256>&, const hkSimdInt<256>&) = &hkSimdInt<256>::compareFractions;
