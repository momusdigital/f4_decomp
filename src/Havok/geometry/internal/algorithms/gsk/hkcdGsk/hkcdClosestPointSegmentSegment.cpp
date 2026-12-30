#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"

__forceinline void hkcdClosestPointSegmentSegment(hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB,
                   hkSimdReal& tOut, hkSimdReal& uOut)
{
	hkVector4 d12; d12.setSub(B,A);
	hkSimdReal R = dA.dot<3>(dB);
	hkSimdReal S1 = dA.dot<3>(d12);
	hkSimdReal S2 = dB.dot<3>(d12);
	const hkSimdReal D1 = dA.lengthSquared<3>();
	const hkSimdReal D2 = dB.lengthSquared<3>();
	const hkSimdReal eps = hkSimdReal::getConstant<HK_QUADREAL_EPS>();

	hkSimdReal denom = D1 * D2 - R * R;
	denom.setMax(denom, eps);

	hkSimdReal invDenom; invDenom.setReciprocal(denom);
	hkSimdReal invD2; invD2.setReciprocal(D2);
	hkSimdReal invD1; invD1.setReciprocal(D1);

	hkSimdReal t;
	{
		t = (S1 * D2 - S2 * R);
		t.setClamped(t, hkSimdReal::getConstant<HK_QUADREAL_0>(), denom);
		t.mul( invDenom );
	}

	t.setSelect(denom.lessEqual(eps), hkSimdReal::getConstant<HK_QUADREAL_1>(), t);

	hkSimdReal u;
	{
		u = t * (invD2*R) - (invD2*S2);
		u.setClampedZeroOne(u);
	}

	{
		t = u * (invD1*R) + (invD1*S1);
		t.setClampedZeroOne(t);
	}

	uOut = u;
	tOut = t;
}

// The closest points of two segments, their difference and its squared length; the mask is set where t == 1, u == 0.
// src: PC_PDB_2019 0x14151b530
hkVector4Comparison hkcdClosestPointSegmentSegment(hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB,
		hkVector4& closestPointAout, hkVector4& closestAminusClosestBout, hkSimdReal& distanceSquaredOut)
{
	hkSimdReal t,u;
	hkcdClosestPointSegmentSegment(A,dA,B,dB, t,u);

	hkVector4 closestPointA; closestPointA.setAddMul( A, dA, t );
	hkVector4 closestPointB; closestPointB.setAddMul( B, dB, u );

	hkVector4 AminusB; AminusB.setSub( closestPointA, closestPointB );
	hkVector4 ttuu; ttuu.set(t,t,u,u);
	const hkVector4 c1010 = hkVector4::getConstant<HK_QUADREAL_1010>();
	closestPointAout = closestPointA;
	closestAminusClosestBout = AminusB;
	distanceSquaredOut = AminusB.lengthSquared<3>();
	return ttuu.equal(c1010);
}
