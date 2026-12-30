#define HK_MASKTOCMP_D hkVector4dComparison_maskToComparison_hkcdPlanarGeometryPredicates
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// src: Havok 2014.1.0 SDK, hkSseMathTypes.h
#define HK_TRANSPOSE4d(v0,v1,v2,v3) { __m128d __t1,__t2; __t1 = v1.m_quad.xy; v1.m_quad.xy = _mm_unpackhi_pd(v0.m_quad.xy, v1.m_quad.xy); v0.m_quad.xy = _mm_unpacklo_pd(v0.m_quad.xy, __t1); __t2 = v3.m_quad.zw; v3.m_quad.zw = _mm_unpackhi_pd(v2.m_quad.zw, v3.m_quad.zw); v2.m_quad.zw = _mm_unpacklo_pd(v2.m_quad.zw, __t2); __t1 = v0.m_quad.zw; __t2 = v1.m_quad.zw; v0.m_quad.zw = _mm_unpacklo_pd(v2.m_quad.xy, v3.m_quad.xy); v1.m_quad.zw = _mm_unpackhi_pd(v2.m_quad.xy, v3.m_quad.xy); v2.m_quad.xy = _mm_unpacklo_pd(__t1,__t2); v3.m_quad.xy = _mm_unpackhi_pd(__t1,__t2); }

#define INV_2_POW_24		0.000000059604644775390625f
#define TOL_DET_3_XYW		19.0f
#define TOL_DET_3_XYZ		(TOL_DET_3_XYW * INV_2_POW_24)

// @f4-second-body 0x141ff4720
// src: PC_PDB_2019 0x141ff4720 (function name, parameters and locals); src: PDB 1.10.155 (parameters and locals)
void __cdecl hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(const Plane (&planes)[3], hkSimdInt<256>* outDetX, hkSimdInt<256>* outDetY, hkSimdInt<256>* outDetZ, hkSimdInt<256>* outDetW)
{
	hkInt64Vector4 iNrm0, iNrm1, iNrm2;
	planes[0].getExactNormal(iNrm0);
	planes[1].getExactNormal(iNrm1);
	planes[2].getExactNormal(iNrm2);

	hkInt128Vector4 nAB; nAB.setCross(iNrm0, iNrm1);
	hkInt128Vector4 nBC; nBC.setCross(iNrm1, iNrm2);
	hkInt128Vector4 nCA; nCA.setCross(iNrm2, iNrm0);

	hkSimdInt<128> iOffset0, iOffset1, iOffset2;
	planes[0].getExactOffset(iOffset0);
	planes[1].getExactOffset(iOffset1);
	planes[2].getExactOffset(iOffset2);

	if (outDetX)
	{
		hkSimdInt<256> detX; detX.setMul(iOffset0, nBC.m_x);
		hkSimdInt<256> term1; term1.setMul(iOffset1, nCA.m_x); detX.setAdd(detX, term1);
		hkSimdInt<256> term2; term2.setMul(iOffset2, nAB.m_x); detX.setAdd(detX, term2);
		outDetX->setNeg(detX);
	}
	if (outDetY)
	{
		hkSimdInt<256> detY; detY.setMul(iOffset0, nBC.m_y);
		hkSimdInt<256> term1; term1.setMul(iOffset1, nCA.m_y); detY.setAdd(detY, term1);
		hkSimdInt<256> term2; term2.setMul(iOffset2, nAB.m_y); detY.setAdd(detY, term2);
		outDetY->setNeg(detY);
	}
	if (outDetZ)
	{
		hkSimdInt<256> detZ; detZ.setMul(iOffset0, nBC.m_z);
		hkSimdInt<256> term1; term1.setMul(iOffset1, nCA.m_z); detZ.setAdd(detZ, term1);
		hkSimdInt<256> term2; term2.setMul(iOffset2, nAB.m_z); detZ.setAdd(detZ, term2);
		outDetZ->setNeg(detZ);
	}
	if (outDetW)
	{
		*outDetW = nBC.dot<3>(iNrm0);
	}
}

namespace hkcdPlanarGeometryPredicatesImpl
{
	// src: Havok 2013.2.0 SDK, hkcdPlanarGeometryPredicates.cpp
	// Q14: __forceinline inferred from game-side measurement; ordinary inline gave 3987 bytes vs 5521.
	static __forceinline hkBool32 __cdecl approxCompareFractions(hkSimdDouble64Parameter origA, hkSimdDouble64Parameter origB, hkSimdDouble64Parameter origC, hkSimdDouble64Parameter origD, hkSimdDouble64Parameter errAC, hkSimdDouble64Parameter errBD, int& cmpOut)
	{
		hkVector4dComparison pmmp;	pmmp.set<hkVector4ComparisonMask::MASK_YZ>();
		hkVector4d vErrAC;			vErrAC.setAll(errAC);
									vErrAC.setFlipSign(vErrAC, pmmp);
		hkVector4dComparison mppm;	mppm.set<hkVector4ComparisonMask::MASK_XW>();
		hkVector4d vErrBD;			vErrBD.setAll(errBD);
									vErrBD.setFlipSign(vErrBD, mppm);
		const hkSimdDouble64 inv	= hkSimdDouble64::fromFloat(INV_2_POW_24);

		hkSimdDouble64 fMin, fMax;
		{
			hkVector4d vA;		vA.setAll(origA);	vA.add(vErrAC);
			hkVector4d vB;		vB.setAll(origB);	vB.add(vErrBD);
			hkVector4d vAB;		vAB.setDiv(vA, vB);
			hkVector4d vMax;	vMax = hkVector4d::getConstant<HK_QUADREAL_MAX>();
								vMax.setFlipSign(vMax, vA.lessZero());
								vAB.setSelect(vB.equalZero(), vMax, vAB);

			fMin = vAB.horizontalMin<4>();
			fMin.subMul(fMin, inv);
			fMax = vAB.horizontalMax<4>();
			fMax.addMul(fMax, inv);
		}

		hkSimdDouble64 gMin, gMax;
		{
			hkVector4d vC;		vC.setAll(origC);	vC.add(vErrAC);
			hkVector4d vD;		vD.setAll(origD);	vD.add(vErrBD);
			hkVector4d vCD;		vCD.setDiv(vC, vD);
			hkVector4d vMax;	vMax = hkVector4d::getConstant<HK_QUADREAL_MAX>();
								vMax.setFlipSign(vMax, vC.lessZero());
								vCD.setSelect(vD.equalZero(), vMax, vCD);

			gMin = vCD.horizontalMin<4>();
			gMin.subMul(gMin, inv);
			gMax = vCD.horizontalMax<4>();
			gMax.addMul(gMax, inv);
		}

		if ( fMin.greater(gMax).anyIsSet() )	{	cmpOut = 1;		return true;	}
		if ( gMin.greater(fMax).anyIsSet() )	{	cmpOut = -1;	return true;	}
		return false;
	}

	// src: Havok 2013.2.0 SDK, hkcdPlanarGeometryPredicates.cpp
	// Q14: __forceinline inferred from game-side measurement; ordinary inline gave 4629 bytes vs 5521.
	static __forceinline int __cdecl compareFinalFractions_exactWinding(const hkcdPlanarGeometryPrimitives::Plane (&planesA)[3], const hkcdPlanarGeometryPrimitives::Plane (&planesB)[3], const hkcdPlanarGeometryPrimitives::Plane (&planesC)[3], int axisX, int axisY)
	{
		hkSimdInt<256> dAX, dAY, dA;
		hkSimdInt<256> dBX, dBY, dB;
		hkSimdInt<256> dCX, dCY, dC;
		{
			hkSimdInt<256>* dets[3] = { 0 };
			dets[axisX] = &dAX;	dets[axisY] = &dAY;		hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(planesA, dets[0], dets[1], dets[2], &dA);
			dets[axisX] = &dBX;	dets[axisY] = &dBY;		hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(planesB, dets[0], dets[1], dets[2], &dB);
			dets[axisX] = &dCX;	dets[axisY] = &dCY;		hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(planesC, dets[0], dets[1], dets[2], &dC);
		}

		{
			hkSimdInt<512> topL;	topL.setMul(dB, dAX);	topL.subMul(dA, dBX);	topL.setAbs(topL);
			hkSimdInt<512> botL;	botL.setMul(dB, dAY);	botL.subMul(dA, dBY);	botL.setAbs(botL);
			hkSimdInt<512> topR;	topR.setMul(dC, dBX);	topR.subMul(dB, dCX);	topR.setAbs(topR);
			hkSimdInt<512> botR;	botR.setMul(dC, dBY);	botR.subMul(dB, dCY);	botR.setAbs(botR);

			return hkSimdInt<512>::compareFractions(topL, botL, topR, botR);
		}
	}
}

// src: PC_PDB_2019 0x141ff5420
// src: Havok 2013.2.0 SDK, hkcdPlanarGeometryPredicates.cpp
hkcdPlanarGeometryPredicates::Winding hkcdPlanarGeometryPredicates::estimateTriangleWinding(const Plane (&planesA)[3], const Plane (&planesB)[3], const Plane (&planesC)[3], const Plane& supportPlane, int axisX, int axisY, int axisZ)
{
	hkVector4d detsX, detsY, detsW;
	{
		hkcdMathErrorBoundsCalculator::Vector dets[3];
		computeIntersectionDeterminants(planesA[0].getApproxEquation(), planesA[1].getApproxEquation(), planesA[2].getApproxEquation(), dets[0]);
		computeIntersectionDeterminants(planesB[0].getApproxEquation(), planesB[1].getApproxEquation(), planesB[2].getApproxEquation(), dets[1]);
		computeIntersectionDeterminants(planesC[0].getApproxEquation(), planesC[1].getApproxEquation(), planesC[2].getApproxEquation(), dets[2]);

		detsW.setZero();
		HK_TRANSPOSE4d(dets[0].m_val, dets[1].m_val, dets[2].m_val, detsW);
		detsX = dets[axisX].m_val;
		detsY = dets[axisY].m_val;

		hkVector4d temp;		temp.setAbs(detsW);
		hkVector4d vTol;		vTol.setAll(TOL_DET_3_XYZ);
		if ( temp.less(vTol).horizontalOr<3>().anyIsSet() )
		{
			return WINDING_UNKNOWN;
		}
	}

	int signAX, signAY, signBX, signBY;
	const hkSimdDouble64 tolAC	= hkSimdDouble64::fromFloat(TOL_DET_3_XYW);
	const hkSimdDouble64 tolBD	= hkSimdDouble64::fromFloat(TOL_DET_3_XYZ);
	const hkSimdDouble64 dAX	= detsX.getComponent<0>(), dBX	= detsX.getComponent<1>(),	dCX	= detsX.getComponent<2>();
	const hkSimdDouble64 dAY	= detsY.getComponent<0>(), dBY	= detsY.getComponent<1>(),	dCY	= detsY.getComponent<2>();
	const hkSimdDouble64 dA		= detsW.getComponent<0>(), dB	= detsW.getComponent<1>(),	dC	= detsW.getComponent<2>();

	if (	!hkcdPlanarGeometryPredicatesImpl::approxCompareFractions(dAX, dA, dBX, dB, tolAC, tolBD, signAX) ||
			!hkcdPlanarGeometryPredicatesImpl::approxCompareFractions(dAY, dA, dBY, dB, tolAC, tolBD, signAY) ||
			!hkcdPlanarGeometryPredicatesImpl::approxCompareFractions(dBX, dB, dCX, dC, tolAC, tolBD, signBX) ||
			!hkcdPlanarGeometryPredicatesImpl::approxCompareFractions(dBY, dB, dCY, dC, tolAC, tolBD, signBY) )
	{
		return WINDING_UNKNOWN;
	}

	const int signLeft	= signAX * signBY;
	const int signRight	= signAY * signBX;

	int flipResult = 0;
	{
		const int signR_EqZero		= 1 - (signRight & 1);
		const int signL_EqZero		= 1 - (signLeft & 1);
		const int signR_LessZero	= (signRight >> 1) & 1;
		const int signL_LessZero	= (signLeft >> 1) & 1;
		const int signsMask			= (signR_EqZero << 3) | (signR_LessZero << 2) | (signL_EqZero << 1) | signL_LessZero;
		const int retCode			= (0x5252AE03 >> (signsMask << 1)) & 3;
		hkInt64Vector4 iNrm;		supportPlane.getExactNormal(iNrm);
		flipResult					= (iNrm.getComponent(axisZ) >> 63L) & 1;

		if ( retCode != 3 )
		{
			const Winding wind	= (Winding)(retCode - 1);
			return flipResult ? (Winding)-wind : wind;
		}

		flipResult = (signsMask == 5) ? (1 - flipResult) : flipResult;
	}

	{
		hkSimdDouble64 topL;	topL.setMul(dB, dAX);	topL.subMul(dA, dBX);	topL.setAbs(topL);
		hkSimdDouble64 botL;	botL.setMul(dB, dAY);	botL.subMul(dA, dBY);	botL.setAbs(botL);
		hkSimdDouble64 topR;	topR.setMul(dC, dBX);	topR.subMul(dB, dCX);	topR.setAbs(topR);
		hkSimdDouble64 botR;	botR.setMul(dC, dBY);	botR.subMul(dB, dCY);	botR.setAbs(botR);

		int iWind;
		const hkSimdDouble64 tol = hkSimdDouble64::fromFloat(457.0f);
		if ( !hkcdPlanarGeometryPredicatesImpl::approxCompareFractions(topL, botL, topR, botR, tol, tol, iWind) )
		{
			iWind = hkcdPlanarGeometryPredicatesImpl::compareFinalFractions_exactWinding(planesA, planesB, planesC, axisX, axisY);
		}
		const Winding wind = (Winding)iWind;
		return flipResult ? (Winding)-wind : wind;
	}
}
