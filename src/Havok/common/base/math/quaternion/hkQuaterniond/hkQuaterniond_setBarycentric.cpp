// src: Havok 2013.2.0 SDK, hkQuaterniond.cpp
// src: PC_PDB_2019 0x141aaef00
#define HK_MASKTOCMP_D hkVector4dComparison_maskToComparison_hkQuaterniond  // this unit's own copy of the double mask table; the kit declares it sixteen-byte aligned
#include "hkPlanarPrelude.h"


// @f4-second-body 0x141aae800
void hkQuaterniond::setSlerp(hkQuaterniondParameter q0, hkQuaterniondParameter q1, hkSimdDouble64Parameter t)
{
	const hkSimdDouble64 unitValue = hkSimdDouble64::getConstant<HK_QUADREAL_1>();
	hkSimdDouble64 cutoffValue; cutoffValue.setFromFloat(hkDouble64(1.0f - 1e-3f));
	hkSimdDouble64 cosineValue = q0.m_vec.dot<4>(q1.m_vec);
	const hkVector4dComparison cosineIsNegative = cosineValue.lessZero();
	cosineValue.setFlipSign(cosineValue, cosineIsNegative);
	hkSimdDouble64 firstWeight,secondWeight;
	if (cosineValue < cutoffValue)
	{
		hkSimdDouble64 totalAngle;
		totalAngle.m_real = hkMath::twoAcos(cosineValue.m_real);
		const hkSimdDouble64 inverseSineOfAngle = (unitValue - (cosineValue*cosineValue)).sqrtInverse<HK_ACC_23_BIT,HK_SQRT_IGNORE>();
		const hkSimdDouble64 weightedAngle = t * totalAngle;
		hkSimdDouble64 firstSine,secondSine;
		firstSine.setFromFloat(hkMath::sin((totalAngle-weightedAngle).getReal()));
		secondSine.setFromFloat(hkMath::sin(weightedAngle.getReal()));
		firstWeight = firstSine * inverseSineOfAngle;
		secondWeight = secondSine * inverseSineOfAngle;
	}
	else
	{
		firstWeight = unitValue - t;
		secondWeight = t;
	}
	secondWeight.setFlipSign(secondWeight, cosineIsNegative);
	hkVector4d blendedVector;
	blendedVector.setMul(firstWeight, q0.m_vec);
	blendedVector.addMul(secondWeight, q1.m_vec);
	blendedVector.normalize<4>();
	m_vec = blendedVector;
}

void hkQuaterniond::setBarycentric(const hkQuaterniond* qVerts, hkVector4dParameter vLambda)
{
	hkVector4d cyclicWeightsFirst;
	cyclicWeightsFirst.setPermutation<hkVectorPermutation::YZXW>(vLambda);
	hkVector4d cyclicWeightsSecond;
	cyclicWeightsSecond.setPermutation<hkVectorPermutation::ZXYW>(vLambda);
	hkVector4d pairwiseSums;
	pairwiseSums.setAdd(cyclicWeightsFirst, cyclicWeightsSecond);

	const int dominantIndex = pairwiseSums.getIndexOfMaxAbsComponent<3>();
	const int followingIndex = (1 << dominantIndex) & 3;
	const int lastIndex = (1 << followingIndex) & 3;

	const hkSimdDouble64 l12 = pairwiseSums.getComponent(dominantIndex);
	const hkSimdDouble64 complementaryWeight = cyclicWeightsSecond.getComponent(dominantIndex); // Q14: the complementary pairwise weight at the chosen index, kept for the bytes (the PDB lists no such local); 810 B with it (exact), 814 B without
	hkSimdDouble64 absoluteDominantWeight; // Q14: the absolute pairwise weight, kept for the bytes (the PDB lists no such local); 810 B with it (exact), 826 B without
	absoluteDominantWeight.setAbs(l12);
	hkSimdDouble64 reciprocalDominantWeight; // Q14: the reciprocal pairwise weight, kept for the bytes (the PDB lists no such local); 810 B with it (exact), 814 B without
	reciprocalDominantWeight.setReciprocal(l12);
	hkSimdDouble64 u;
	u.setZero();
	u.setSelect(absoluteDominantWeight.greater(hkSimdDouble64::getConstant<HK_QUADREAL_EPS>()), complementaryWeight * reciprocalDominantWeight, u);

	const hkQuaterniond dominantVertex = qVerts[dominantIndex];
	const hkQuaterniond qB = qVerts[followingIndex];
	const hkQuaterniond qC = qVerts[lastIndex];
	hkQuaterniond q0, q1;
	q0.setClosest(dominantVertex, qB);
	q0.setSlerp(q0, qB, l12);
	q1.setClosest(dominantVertex, qC);
	q1.setSlerp(q1, qC, l12);
	q0.setClosest(q0, q1);
	setSlerp(q0, q1, u);
}
