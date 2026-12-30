// src: Havok 2014.1.0 (hkcdPlanarGeometryPredicates.h:96 declaration; hkcdPlanarGeometryPredicates.inl:14 TOL_DET_4, :297 computeApproxDet4, :330 computeExactDet4); rebuilt from listing and PDB 1.10.155
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"

hkBool32 __cdecl hkcdPlanarGeometryPredicates::coplanar(
	PlaneParam planeA,
	PlaneParam planeB,
	PlaneParam planeC,
	const Plane* __restrict testPlanes,
	int numTestPlanes)
{
	const hkSimdDouble64 tol = hkSimdDouble64::fromFloat(1.0e-7f);

	const hkVector4d fEqnA = planeA.getApproxEquation();
	const hkVector4d fEqnB = planeB.getApproxEquation();
	hkVector4d fAB;		fAB.setCross(fEqnA, fEqnB);
	hkVector4d fA;		fA.setMul(fEqnB.getComponent<3>(), fEqnA);
						fA.subMul(fEqnA.getComponent<3>(), fEqnB);

	for (int i = 0; i < numTestPlanes; i++)
	{
		const Plane& planeD = testPlanes[i];
		const hkVector4d fEqnC = planeC.getApproxEquation();
		const hkVector4d fEqnD = planeD.getApproxEquation();
		hkVector4d fCD;		fCD.setCross(fEqnC, fEqnD);
		hkVector4d fC;		fC.setMul(fEqnD.getComponent<3>(), fEqnC);
							fC.subMul(fEqnC.getComponent<3>(), fEqnD);

		hkSimdDouble64 det4;	det4.setAdd(fAB.dot<3>(fC), fCD.dot<3>(fA));
		hkSimdDouble64 absDet;	absDet.setAbs(det4);

		if ( absDet.greaterEqual(tol).anyIsSet() )
		{
			return false;
		}
	}

	hkInt64Vector4 iNrmA, iNrmB;
	hkSimdInt<128> iOffsetA, iOffsetB;
	planeA.getExactNormal(iNrmA);	planeA.getExactOffset(iOffsetA);
	planeB.getExactNormal(iNrmB);	planeB.getExactOffset(iOffsetB);

	hkInt128Vector4 nAB;	nAB.setCross(iNrmA, iNrmB);
	hkInt128Vector4 nA;		nA.setMul<3>(iOffsetB, iNrmA);
							nA.subMul<3>(iOffsetA, iNrmB);

	for (int i = 0; i < numTestPlanes; i++)
	{
		const Plane& planeD = testPlanes[i];
		hkInt64Vector4 iNrmC, iNrmD;
		hkSimdInt<128> iOffsetC, iOffsetD;
		planeC.getExactNormal(iNrmC);	planeC.getExactOffset(iOffsetC);
		planeD.getExactNormal(iNrmD);	planeD.getExactOffset(iOffsetD);

		hkInt128Vector4 nCD;	nCD.setCross(iNrmC, iNrmD);
		hkInt128Vector4 nD;		nD.setMul<3>(iOffsetD, iNrmC);
								nD.subMul<3>(iOffsetC, iNrmD);

		hkSimdInt<256> detLeft	= nAB.dot<3>(nD);
		hkSimdInt<256> detRight;	detRight.setNeg(nCD.dot<3>(nA));

		if ( !detLeft.equal(detRight).anyIsSet() )
		{
			return false;
		}
	}

	return true;
}
