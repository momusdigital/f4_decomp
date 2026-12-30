// Functions of Havok/geometry/collide/algorithms/triangle/hkcdTriangleUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416a2c50  Havok/geometry/collide/algorithms/triangle/hkcdTriangleUtil.cpp:86
namespace ns_hkcdTriangleUtil_calcBarycentricCoordinates {
extern const hkQuadFloat32 hkMath_hkSse_floatTwo;
extern const hkUint8 hkVector4Comparison_maskToFirstIndex_2[16];
extern const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern const hkVector4f g_vectorfConstants_35_m128_f32_0;

namespace {

inline hkQuadFloat32 refinedReciprocal(hkQuadFloat32 value)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(value);
    const hkQuadFloat32 product = _mm_mul_ps(value, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, product);
    return _mm_mul_ps(estimate, correction);
}

}

namespace hkcdTriangleUtil {

// src: PC_PDB_2019 0x1416a2c50
void calcBarycentricCoordinates(const hkVector4f& vP, const hkVector4f& vA,
                                const hkVector4f& vB, const hkVector4f& vC,
                                hkVector4f& result)
{
    hkVector4f ab, ac, normal, pa, pb, pc;
    ab.setSub(vB, vA);
    ac.setSub(vC, vA);
    normal.setCross(ab, ac);

    pa.setSub(vA, vP);
    pb.setSub(vB, vP);
    pc.setSub(vC, vP);

    hkVector4f pcCross, paCross, pbCross, areas;
    hkVector4fUtil::cross_3vs1(pc, pa, pb, normal, pcCross, paCross, pbCross);
    hkVector4fUtil::dot3_3vs3(pcCross, pb, paCross, pc, pbCross, pa, areas);
    const hkSimdFloat32 total = areas.horizontalAdd<3>();
    if (total.isNotEqualZero()) {
        const hkSimdFloat32 inverse = hkSimdFloat32::convert(refinedReciprocal(total.m_real));
        result.setMul(inverse, areas);
    } else {
        // Project onto the longest edge of a degenerate triangle.
        hkVector4f bc, ca, ap, bp, cp;
        bc.setSub(vC, vB);
        ca.setSub(vA, vC);
        ap.setSub(vP, vA);
        bp.setSub(vP, vB);
        cp.setSub(vP, vC);

        hkVector4f projections, lengthsSquared;
        hkVector4fUtil::dot3_3vs3(ap, ab, bp, bc, cp, ca, projections);
        hkVector4fUtil::dot3_3vs3(ab, ab, bc, bc, ca, ca, lengthsSquared);

        const hkSimdFloat32 longest = lengthsSquared.horizontalMax<3>();
        hkVector4f longestVector;
        longestVector.setAll(longest);
        const int longestMask = lengthsSquared.equal(longestVector).getMask();
        const int edge = (longestMask & hkVector4ComparisonMask::MASK_XYZ) ? hkVector4Comparison_maskToFirstIndex_2[longestMask] : -1;

        hkVector4f denominators, fractions, complements, zero;
        denominators.setMax(lengthsSquared, g_vectorfConstants_35_m128_f32_0);
        const hkQuadFloat32 estimate = _mm_rcp_ps(denominators.m_quad);
        const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, _mm_mul_ps(denominators.m_quad, estimate));
        fractions.m_quad = _mm_mul_ps(_mm_mul_ps(correction, estimate), projections.m_quad);
        complements.setSub(g_vectorfConstants_3_m128_f32_0, fractions);
        zero.setZero();

        hkVector4f lastEdge = zero;
        hkVector4fUtil::transpose(complements, fractions, lastEdge);
        hkVector4f yz, zx;
        yz.setPermutation<hkVectorPermutation::ZXYZ>(fractions);
        zx.setPermutation<hkVectorPermutation::YZXZ>(lastEdge);
        hkIntVector bary[3];
        bary[2].loadAsFloat32BitRepresentation(zx);
        bary[1].loadAsFloat32BitRepresentation(yz);
        bary[0].loadAsFloat32BitRepresentation(complements);
        hkVector4f edgeWeights;
        bary[edge].storeAsFloat32BitRepresentation(edgeWeights);
        result.setSelect(longest.greaterZero(), edgeWeights, zero);
    }
}

}
}   // namespace ns_hkcdTriangleUtil_calcBarycentricCoordinates

// @f4 0x1416a2f20  Havok/geometry/collide/algorithms/triangle/hkcdTriangleUtil.cpp:170
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTriangleUtil_calcBarycentricCoordinatesDeprecated {
// src: Havok 2013.2.0 Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.cpp:162 + PC_PDB_2019 0x1416a2f20
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

// src: Havok 2013.2.0 Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.h
namespace hkcdTriangleUtil
{
	void calcBarycentricCoordinatesDeprecated(hkVector4Parameter pos, hkVector4Parameter t0, hkVector4Parameter t1, hkVector4Parameter t2, hkVector4& result);
}

// Previous version for computing barycentric coordinates, now deprecated.
void hkcdTriangleUtil::calcBarycentricCoordinatesDeprecated(hkVector4Parameter pos, hkVector4Parameter t0, hkVector4Parameter t1, hkVector4Parameter t2, hkVector4& result)
{
	hkVector4 R, Q;
	Q.setSub(t0, t1);
	R.setSub(t2, t1);

	const hkReal QQ = Q.lengthSquared<3>().getReal();
	const hkReal RR = R.lengthSquared<3>().getReal();
	const hkReal QR = R.dot<3>(Q).getReal();

	const hkReal QQRR = QQ * RR;
	const hkReal QRQR = QR * QR;
	const hkReal Det = (QQRR - QRQR);

	if ( Det > 0.0f )
	{
		const hkReal invDet = 1.0f / Det;

		hkVector4 relPos; relPos.setSub( t1, pos );
		hkReal sq = relPos.dot<3>(Q).getReal();
		hkReal sr = relPos.dot<3>(R).getReal();

		hkReal q = (sr * QR - RR * sq);
		hkReal r = (sq * QR - QQ * sr);

		result(0) = invDet * q;
		result(1) = invDet * (Det - q - r);
		result(2) = invDet * r;
		return;
	}

	hkVector4 S;
	S.setSub( t0, t2 );
	const hkReal SS = S.lengthSquared<3>().getReal();

	if ( QQ >= RR )
	{
		if ( SS >= QQ )
		{
			result(1) = 0.0f;
			if ( SS > 0.0f )
			{
				hkVector4 relPos; relPos.setSub( pos, t2 );
				hkReal p = relPos.dot<3>(S).getReal();
				result(0) = p / SS;
				result(2) = 1.0f - result(0);
				return;
			}
			result(0) = 0.0f;
			result(2) = 0.0f;
			return;
		}
		else
		{
			hkVector4 relPos; relPos.setSub( pos, t1 );
			hkReal p = relPos.dot<3>(Q).getReal();
			result(0) = p / QQ;
			result(1) = 1.0f - result(0);
			result(2) = 0.0f;
			return;
		}
	}
	else
	{
		if ( SS >= RR )
		{
			hkVector4 relPos; relPos.setSub( pos, t2 );
			hkReal p = relPos.dot<3>(S).getReal();
			result(0) = p / SS;
			result(1) = 0.0f;
			result(2) = 1.0f - result(0);
			return;
		}
		else
		{
			hkVector4 relPos; relPos.setSub( pos, t1 );
			hkReal p = relPos.dot<3>(R).getReal();
			result(0) = 0.0f;
			result(2) = p / RR;
			result(1) = 1.0f - result(2);
			return;
		}
	}
}
}   // namespace ns_hkcdTriangleUtil_calcBarycentricCoordinatesDeprecated
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416a3450  Havok/geometry/collide/algorithms/triangle/hkcdTriangleUtil.cpp:402
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTriangleUtil_checkForFlatConvexQuad {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2013.2 source, Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.h
namespace hkcdTriangleUtil
{
	void calcUnitNormal(hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4& normal);
	hkBool32 checkForFlatConvexQuad(hkVector4Parameter a, hkVector4Parameter b, hkVector4Parameter c, hkVector4Parameter d, hkReal tolerance);
}

// src: Havok 2013.2 source, Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.inl
inline void hkcdTriangleUtil::calcUnitNormal(hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4& normal)
{
	hkVector4 vAB;	vAB.setSub(vB, vA);
	hkVector4 vAC;	vAC.setSub(vC, vA);
	hkVector4 vN;	vN.setCross(vAB, vAC);

	vN.normalize<3>();
	normal = vN;
}

// src: Havok 2013.2 source, Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.cpp:395
// src: PC_PDB_2019 0x1416a3450
hkBool32 hkcdTriangleUtil::checkForFlatConvexQuad(hkVector4Parameter a, hkVector4Parameter b, hkVector4Parameter c, hkVector4Parameter d, hkReal tolerance)
{
	hkVector4 normal; hkcdTriangleUtil::calcUnitNormal(a, b, c, normal);

	hkVector4 p30; p30.setSub(a, d);
	hkSimdReal outOfPlane; outOfPlane.setAbs(p30.dot<3>(normal));
	hkSimdReal eps; eps.setFromFloat(tolerance);

	if (outOfPlane > eps)
	{
		return false;
	}

	// check for convex
	hkVector4 p01; p01.setSub(b, a);
	hkVector4 p12; p12.setSub(c, b);
	hkVector4 en01; en01.setCross(normal, p01);
	hkVector4 en12; en12.setCross(normal, p12);
	en01.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
	en12.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();

	hkVector4 p32; p32.setSub(c, d);
	hkSimdReal d013 = en01.dot<3>(p30);
	hkSimdReal d123 = en12.dot<3>(p32);
	hkSimdReal md; md.setMax(d013, d123);
	return md.isLess(eps);
}
}   // namespace ns_hkcdTriangleUtil_checkForFlatConvexQuad
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
