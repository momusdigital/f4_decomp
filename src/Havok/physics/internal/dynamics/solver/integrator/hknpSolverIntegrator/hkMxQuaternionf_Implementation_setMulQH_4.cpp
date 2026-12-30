// src: f4decomp_symbols.json 0x1419a08f0
#include "f4_common.h"

extern "C" __declspec(align(16)) const int32_t hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection[16 * 4];
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

template void hkMxQuaternionf_Implementation::setMulQH<4>(hkQuaternionf* v, const hkQuaternionf* p, const hkQuaternionf* q);
