// src: Havok 2014.1.0 (hkcdPlanarGeometryPredicates.h:96 declaration; hkcdPlanarGeometryPredicates.inl:14 TOL_DET_4, :297 computeApproxDet4, :330 computeExactDet4); rebuilt from listing and PDB 1.10.155
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"

extern const hkQuadDouble64 g_vectordConstants_2[HK_QUADREAL_END];   // g_vectordConstants (not in the shared map)

// src: PC_PDB_2019 0x141ff2890
hkBool32 __cdecl hkcdPlanarGeometryPredicates::coplanar(
	hkVector4dParameter p,
	PlaneParam planeA,
	PlaneParam planeB,
	PlaneParam planeC,
	const Plane* __restrict testPlanes,
	int numTestPlanes)
{
	// Approximate test: the point must lie on every test plane
	{
		for (int k = 0; k < numTestPlanes; k++)
		{
			const Plane& planeD				= testPlanes[k];
			const hkVector4d& plane			= planeD.getApproxEquation();
			hkVector4d pc;					pc.setXYZ_W(p, (hkSimdDouble64::convert(g_vectordConstants_2[HK_QUADREAL_1].xy)));
			hkSimdDouble64 dotRes;			dotRes = pc.dot<4>(plane);
			hkSimdDouble64 absDotRes;		absDotRes.setAbs(dotRes);
			hkSimdDouble64 tol;				tol = hkSimdDouble64::fromFloat((1 << (2)));
			if ( absDotRes.isGreaterEqual(tol) )
			{
				return false;
			}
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
