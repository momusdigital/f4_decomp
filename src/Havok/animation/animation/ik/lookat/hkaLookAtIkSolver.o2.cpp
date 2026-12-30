// Functions of Havok/animation/animation/ik/lookat/hkaLookAtIkSolver in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaLookAtIkSolver
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkaLookAtIkSolver.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkaLookAtIkSolver[64]; }

// @f4 0x142036d00  Havok/animation/animation/ik/lookat/hkaLookAtIkSolver.cpp:224
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaLookAtIkSolver

#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
// src: PC_PDB_2019 0x142036d00
void hkaLookAtIkSolver::cartesianFromSpherical(hkVector4f& sphericalInCartesianOut) {
    hkVector4f angles; angles.setPermutation<hkVectorPermutation::YYZZ>(sphericalInCartesianOut);
    hkSimdFloat32 radius = sphericalInCartesianOut.getComponent<0>();
    hkVector4f sinCos; hkVector4Util::sinCos(angles, sinCos);
    hkSimdFloat32 horizontalRadius = sinCos.getComponent<3>() * radius;
    hkVector4f factors; factors.set(horizontalRadius, horizontalRadius, radius, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f direction; direction.setPermutation<hkVectorPermutation::YXZW>(sinCos);
    sphericalInCartesianOut.setMul(factors, direction);
}


#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")
