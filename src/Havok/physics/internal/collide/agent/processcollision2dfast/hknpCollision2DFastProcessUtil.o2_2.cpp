// Functions of Havok/physics/internal/collide/agent/processcollision2dfast/hknpCollision2DFastProcessUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x1419134d0  Havok/physics/internal/collide/fullmanifoldutil/hknpFullManifoldUtil.inl:183
// src: PC_PDB_2019 0x1419134d0
void computeMinMax(hk4xVector2f const& vertsA, hk4xVector2f const& vertsB, hk4xVector2f const& edgeDirectionsA4, hk4xVector2f const& edgeDirectionsB4, hk4xVector2f const& edgeDirectionsB4normalized, hkVector4f& mins, hkVector4f& maxs, hkVector4f& distAToB)
{
	hk4xVector2f diff;
	diff.setSub(vertsB, vertsA);

	hkVector4f distBToA;
	hk4xVector2f::dotPerpendicular(diff, edgeDirectionsA4, distBToA);
	hk4xVector2f::dotPerpendicular(diff, edgeDirectionsB4normalized, distAToB);

	hkVector4f denom;
	hk4xVector2f::dotPerpendicular(edgeDirectionsA4, edgeDirectionsB4, denom);

	hkVector4fComparison isZero = denom.equalZero();

	hkVector4f denomInv;
	denomInv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(denom);
	hkVector4f noInf = denomInv;
	denomInv.setSelect(isZero, hkVector4f::getConstant<HK_QUADREAL_HIGH>(), noInf);

	hkVector4fComparison less0 = denom.lessZero();
	hkVector4f fractions;
	fractions.setMul(denomInv, distBToA);

	mins = fractions;
	mins.zeroIfTrue(less0);
	maxs.setSelect(less0, fractions, hkVector4f::getConstant<HK_QUADREAL_1>());
}
