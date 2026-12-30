// Functions of Havok/geometry/internal/algorithms/raycast/hkcdRayCastTriangle in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1417b85c0  Havok/geometry/internal/algorithms/raycast/hkcdRayCastTriangle.cpp:197
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdRayCastTriangle_safeUsingDynamicTolerance {
// hkcdRayCastTriangle::safeUsingDynamicTolerance  // src: PC_PDB_2019 0x1417b85c0
// Written after the Havok 2014.1.0 SDK: the declaration is in Geometry/Internal/Algorithms/RayCast/hkcdRayCastTriangle.h;
// the body of the function it forwards to (_rayTriangleImpl, declared forced-inline there) is in an .inl that is not
// shipped, so it follows the SDK's own compiled hkcdInternal.lib (statement order, calls and variable names of its debug
// build). Which template parameter each condition tests was read from the two instances in that library
// (<true,true,true> and <false,true,false>).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h (hkcdRayQueryFlags and hkcdRayCastResult);
// private stand-ins until include/ has them
struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 1 << 3,
	};
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h
struct hkcdRayCastResult
{
	enum Enum
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1 << 0,
		FRONT_FACE_HIT = 1 << 1,
		INSIDE_HIT = 1 << 2
	};

	hkcdRayCastResult() {}
	hkcdRayCastResult(Enum e) { m_value = (hkUint32)e; }
	explicit hkcdRayCastResult(int i) { m_value = (hkUint32)i; }

	hkUint32 m_value;
};

// src: PDB 1.10.155 (hkcdRayCastTriangle::g_tolerance, a global the shared map does not name)
extern hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;
// src: PDB 1.10.155 (hkcdRayCastTriangle::flagsToRayResultTable, a global the shared map does not name)
extern const char hkcdRayCastTriangle_flagsToRayResultTable[];

namespace hkcdRayCastTriangle
{
	// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/RayCast/hkcdRayCastTriangle.h line 89 (declared forced-inline there)
	template<bool ENABLE_DYNAMIC_TOLERANCE, bool SORT_EDGES, bool ENABLE_BEVEL_PLANE_CHECK>
	__forceinline hkcdRayCastResult _rayTriangleImpl(
		const hkcdRay& ray, hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
		hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags, hkSimdFloat32& fractionInOut, hkVector4f& nonUnitNormalOut)
	{
		hkVector4f vAB;	vAB.setSub(vB, vA);
		hkVector4f vCA;	vCA.setSub(vA, vC);

		hkVector4f vN;	vN.setCross(vAB, vCA);
		hkVector4f vAP;	vAP.setSub(ray.m_origin, vA);
		hkVector4f end0;	end0.setAddMul(vAP, ray.m_direction, fractionInOut);

		hkSimdFloat32 d = vN.dot<3>(vAP);
		hkSimdFloat32 e = vN.dot<3>(end0);

		if ((d * e).isGreaterEqualZero())
		{
			return hkcdRayCastResult(hkcdRayCastResult::NO_HIT);
		}

		hkSimdFloat32 fraction;	fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(d, d - e);
		nonUnitNormalOut.setFlipSign(vN, d);

		hkVector4f vBC;	vBC.setSub(vC, vB);

		hkVector4f c0;	c0.setCross(vAB, ray.m_direction);
		hkVector4f c1;	c1.setCross(vBC, ray.m_direction);
		hkVector4f c2;	c2.setCross(vCA, ray.m_direction);

		fractionInOut = fraction * fractionInOut;

		hkVector4f edgeLenSqrd;
		int side;
		if (ENABLE_DYNAMIC_TOLERANCE)
		{
			hkVector4Util::dot3_4vs4(vAB, vAB, vBC, vBC, vCA, vCA, ray.m_direction, ray.m_direction, edgeLenSqrd);
			side = d.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		}

		hkVector4f r0, r1, r2;
		if (SORT_EDGES)
		{
			r0.setAdd(vA, vB);
			r1.setAdd(vB, vC);
			r2.setAdd(vC, vA);
			hkVector4f o2;	o2.setAdd(ray.m_origin, ray.m_origin);
			r0.setSub(o2, r0);
			r1.setSub(o2, r1);
			r2.setSub(o2, r2);
		}
		else
		{
			r0.setSub(ray.m_origin, vA);
			r1.setSub(ray.m_origin, vB);
			r2.setSub(ray.m_origin, vC);
		}

		hkVector4f edgeLengths;
		hkVector4f eps4;
		if (ENABLE_DYNAMIC_TOLERANCE)
		{
			edgeLengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(edgeLenSqrd);
			hkSimdFloat32 apLength = vAP.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			hkSimdFloat32 rayLength = edgeLengths.getW();
			hkVector4f crossMag;	crossMag.setMul(edgeLengths, rayLength);

			hkSimdFloat32 eps;	eps.setAddMul(hkcdRayCastTriangle_g_tolerance, apLength, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
			if (SORT_EDGES)
			{
				eps.add(eps);
			}
			eps4.setMul(crossMag, eps);
		}

		hkVector4f dots;
		hkVector4Util::dot3_3vs3(c0, r0, c1, r1, c2, r2, dots);

		if (!ENABLE_DYNAMIC_TOLERANCE)
		{
			hkVector4fComparison notOutside = dots.lessZero();
			int mask = notOutside.getMask();

			int maskIndex = (flags.get() & 3) * 16 + mask;
			return hkcdRayCastResult((int)hkcdRayCastTriangle_flagsToRayResultTable[maskIndex]);
		}

		hkVector4f negEps;	negEps.setNeg<4>(eps4);
		hkVector4fComparison notInside = dots.greater(eps4);
		hkVector4fComparison notOutside = dots.less(negEps);
		int imask = notInside.getMask<hkVector4ComparisonMask::MASK_XYZ>();
		int omask = notOutside.getMask<hkVector4ComparisonMask::MASK_XYZ>();
		int hit = (side >> imask) | (side >> omask);
		int invFlags = flags.get() ^ 3;
		int check = side & invFlags;
		int isHit = hit & check;

		if (!ENABLE_BEVEL_PLANE_CHECK)
		{
			return hkcdRayCastResult(isHit);
		}

		if (!flags.anyIsSet(hkcdRayQueryFlags::ENABLE_EXTRA_TRIANGLE_BEVELPLANES))
		{
			return hkcdRayCastResult(isHit);
		}

		hkSimdFloat32 maxEdgeLen = edgeLengths.horizontalMax<3>();
		hkSimdFloat32 areaSqrd = vN.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
		if ((maxEdgeLen * maxEdgeLen) < (areaSqrd * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
		{
			return hkcdRayCastResult(isHit);
		}

		hkVector4f edgePlaneLenSqrd;
		hkVector4Util::dot3_3vs3(c0, c0, c1, c1, c2, c2, edgePlaneLenSqrd);
		hkVector4f edgePlaneLenInv;	edgePlaneLenInv.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(edgePlaneLenSqrd);

		hkVector4f c0S;	c0S.setMul(c0, edgePlaneLenInv.getComponent<0>());
		hkVector4f c1S;	c1S.setMul(c1, edgePlaneLenInv.getComponent<1>());
		hkVector4f c2S;	c2S.setMul(c2, edgePlaneLenInv.getComponent<2>());

		hkVector4f b0;	b0.setAdd(c2S, c0S);
		hkVector4f b1;	b1.setAdd(c0S, c1S);
		hkVector4f b2;	b2.setAdd(c1S, c2S);
		hkVector4f bcrossLenSqrd;
		hkVector4Util::dot3_4vs4(b0, b0, b1, b1, b2, b2, ray.m_direction, ray.m_direction, bcrossLenSqrd);

		hkVector4f bdots;
		{
			hkVector4f r0;	r0.setSub(ray.m_origin, vA);
			hkVector4f r1;	r1.setSub(ray.m_origin, vB);
			hkVector4f r2;	r2.setSub(ray.m_origin, vC);

			hkVector4f bcrossMag;	bcrossMag.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(bcrossLenSqrd);
			hkSimdFloat32 apLength = vAP.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			hkSimdFloat32 rayLength = bcrossMag.getW();

			hkSimdFloat32 eps;	eps.setAddMul(hkcdRayCastTriangle_g_tolerance, apLength, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_2>());
			hkVector4f beps;	beps.setMul(bcrossMag, eps);

			hkVector4Util::dot3_3vs3(b0, r0, b1, r1, b2, r2, bdots);
			bdots.setFlipSign(bdots, d);
			hkVector4fComparison notBInside = bdots.greater(beps);
			int bimask = notBInside.getMask<hkVector4ComparisonMask::MASK_XYZ>();
			if (bimask)
			{
				return hkcdRayCastResult(hkcdRayCastResult::NO_HIT);
			}
		}

		return hkcdRayCastResult(isHit);
	}
}

hkcdRayCastResult hkcdRayCastTriangle_safeUsingDynamicTolerance(
	const hkcdRay& ray, hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
	hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags, hkSimdFloat32& fractionInOut, hkVector4f& nonUnitNormalOut)
{
	return hkcdRayCastTriangle::_rayTriangleImpl<true, true, true>(ray, vA, vB, vC, flags, fractionInOut, nonUnitNormalOut);
}
}   // namespace ns_hkcdRayCastTriangle_safeUsingDynamicTolerance
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417b8af0  Havok/geometry/internal/algorithms/raycast/hkcdRayCastTriangle.cpp:230
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkcdRayCastTriangle_fastUsingZeroTolerance {
// src: rebuilt from the listing, PDB line map and PDB layouts (hkcdRayCastTriangle.inl is not in the SDK tree); the dot3_3vs3 and transpose steps follow Havok 2014 SDK Common/Base/Math/Vector/hkVector4Util.inl:1023-1032 and Types/Sse/hkSseMathTypes.h:136-141
// target: hkcdRayCastTriangle::fastUsingZeroTolerance (name from PDB 1.10.155 / Havok 2014 SDK hkcdRayCastTriangle.h:68)
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkcdRayCastResult
{
	enum Enum { NO_HIT = 0, BACK_FACE_HIT = 1 << 0, FRONT_FACE_HIT = 1 << 1, INSIDE_HIT = 1 << 2 };   // src: Havok 2014 SDK Geometry/Internal/Types/hkcdRay.h:111
	unsigned int m_value;   // 0x0
	hkcdRayCastResult(Enum e) { m_value = e; }
	explicit hkcdRayCastResult(int v) { m_value = (unsigned int)v; }   // src: hkcdRay.h:131-132
};
struct hkcdRayQueryFlags
{
	enum Enum {};
};

extern const signed char hkcdRayCastTriangle_flagsToRayResultTable[];

namespace hkcdRayCastTriangle { hkcdRayCastResult fastUsingZeroTolerance(const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkFlags<hkcdRayQueryFlags::Enum, unsigned int> flags, hkSimdFloat32& fractionInOut, hkVector4f& nonUnitNormalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vCA; vCA.setSub(vA, vC);
		hkVector4f vN; vN.setCross(vAB, vCA);
		hkVector4f vAP; vAP.setSub(ray.m_origin, vA);
		hkSimdFloat32 d = vAP.dot<3>(vN);
		hkVector4f end0; end0.setAddMul(vAP, ray.m_direction, fractionInOut);
		hkSimdFloat32 e = end0.dot<3>(vN);
		hkSimdFloat32 de = d * e;
		if (de.isGreaterEqualZero())
		{
			return hkcdRayCastResult(hkcdRayCastResult::NO_HIT);
		}
		hkSimdFloat32 dme = d - e;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(d, dme);
		nonUnitNormalOut.setFlipSign(vN, d);
		hkVector4f vBC; vBC.setSub(vC, vB);
		hkVector4f c0; c0.setCross(vAB, ray.m_direction);
		hkVector4f c1; c1.setCross(vBC, ray.m_direction);
		hkVector4f c2; c2.setCross(vCA, ray.m_direction);
		fractionInOut = fraction * fractionInOut;
		hkVector4f s0; s0.setAdd(vA, vB);
		hkVector4f s1; s1.setAdd(vB, vC);
		hkVector4f s2; s2.setAdd(vC, vA);
		hkVector4f o2; o2.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f r0; r0.setSub(o2, s0);
		hkVector4f r1; r1.setSub(o2, s1);
		hkVector4f r2; r2.setSub(o2, s2);
		hkVector4f m0; m0.setMul(r0, c0);
		hkVector4f m1; m1.setMul(r1, c1);
		hkVector4f m2; m2.setMul(r2, c2);
		const hkQuadFloat32 _tmp = _mm_unpacklo_ps(m0.m_quad, m1.m_quad);
		const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(m0.m_quad, m1.m_quad), m2.m_quad, _MM_SHUFFLE(3,2,1,0));
		m0.m_quad = _mm_movelh_ps(_tmp, m2.m_quad);
		m1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m0.m_quad, _tmp), m2.m_quad, _MM_SHUFFLE(3,1,1,0));
		m2.m_quad = _ctmp;
		hkVector4f dots; dots.setAdd(m0, m1);
		dots.add(m2);
		int mask = dots.lessZero().getMask();
		int maskIndex = (flags.get() & 3) * 16 + mask;
		return hkcdRayCastResult((int)hkcdRayCastTriangle_flagsToRayResultTable[maskIndex]);
	}
}
}   // namespace ns_hkcdRayCastTriangle_fastUsingZeroTolerance
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1417b8d10  Havok/geometry/internal/algorithms/raycast/hkcdRayCastTriangle.cpp:102
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkcdRayCastTriangle_hkcdSegmentBundleTriangleIntersect {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkFourTransposedPointsf
// Each vector holds one coordinate of four points.
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];

    // Q14: use the same coordinate accessors for the inputs and outputs.
    hkVector4f& coord(int i) { return m_vertices[i]; }
    const hkVector4f& coord(int i) const { return m_vertices[i]; }

    void setAll(const hkVector4f& v)
    {
        // Q14: broadcast Y before X for the plane tests.
        coord(1).setBroadcast<1>(v);
        coord(0).setBroadcast<0>(v);
        coord(2).setBroadcast<2>(v);
    }

    void setSub(const hkFourTransposedPointsf& a, const hkFourTransposedPointsf& b)
    {
        coord(0).setSub(a.coord(0), b.coord(0));
        coord(1).setSub(a.coord(1), b.coord(1));
        coord(2).setSub(a.coord(2), b.coord(2));
    }

    void setSub(const hkFourTransposedPointsf& a, const hkVector4f& b)
    {
        coord(0).setSub(a.coord(0), b.getComponent<0>());
        coord(1).setSub(a.coord(1), b.getComponent<1>());
        coord(2).setSub(a.coord(2), b.getComponent<2>());
    }

    void setAddMulT(const hkFourTransposedPointsf& start,
        const hkFourTransposedPointsf& direction, const hkVector4f& t)
    {
        coord(0).setAddMul(start.coord(0), direction.coord(0), t);
        coord(1).setAddMul(start.coord(1), direction.coord(1), t);
        coord(2).setAddMul(start.coord(2), direction.coord(2), t);
    }

    // src: PC_PDB_2019 0x1417b9c00
    void setCross(const hkVector4f& n, const hkFourTransposedPointsf& v)
    {
        const hkSimdFloat32 nx = n.getComponent<0>();
        const hkSimdFloat32 ny = n.getComponent<1>();
        const hkSimdFloat32 nz = n.getComponent<2>();
        hkVector4f v0, v1, v2;
        v0.setMul(v.coord(2), ny);
        v0.subMul(v.coord(1), nz);
        v1.setMul(v.coord(0), nz);
        v1.subMul(v.coord(2), nx);
        v2.setMul(v.coord(1), nx);
        v2.subMul(v.coord(0), ny);
        coord(0) = v0;
        coord(1) = v1;
        coord(2) = v2;
    }

    void dot3(const hkFourTransposedPointsf& v, hkVector4f& dots) const
    {
        // Accumulate before writing dots, which may alias an input.
        hkVector4f d;
        d.setMul(coord(0), v.coord(0));
        d.addMul(coord(1), v.coord(1));
        d.addMul(coord(2), v.coord(2));
        dots = d;
    }

    void flipSigns(const hkVector4f& signs)
    {
        coord(0).setFlipSign(coord(0), signs);
        coord(1).setFlipSign(coord(1), signs);
        coord(2).setFlipSign(coord(2), signs);
    }

    void setSelect(const hkVector4fComparison& mask,
        const hkFourTransposedPointsf& a, const hkFourTransposedPointsf& b)
    {
        coord(0).setSelect(mask, a.coord(0), b.coord(0));
        coord(1).setSelect(mask, a.coord(1), b.coord(1));
        coord(2).setSelect(mask, a.coord(2), b.coord(2));
    }
};

// src: PC_PDB_2019 hkcdRayBundle
struct hkcdRayBundle
{
    hkFourTransposedPointsf m_start;
    hkFourTransposedPointsf m_end;
    hkVector4fComparison m_activeRays;

    void getDirection(hkFourTransposedPointsf& direction) const
    {
        direction.setSub(m_end, m_start);
    }
};

static_assert(sizeof(hkFourTransposedPointsf) == 48, "Four points");
static_assert(sizeof(hkcdRayBundle) == 112, "Ray bundle");

// src: PC_PDB_2019 0x1417b9770
// The scalar triple product gives a signed edge test for each intersection.
static inline void hkcdHelperEdgeDots(const hkVector4f& vA, const hkVector4f& vB,
    const hkFourTransposedPointsf& vI, const hkVector4f& vN, hkVector4f& vDotsOut)
{
    hkFourTransposedPointsf vAI, vBI;
    vAI.setSub(vI, vA);
    vAI.setCross(vN, vAI);
    vBI.setSub(vI, vB);
    vBI.dot3(vAI, vDotsOut);
}

namespace hkcdRayCastTriangle
{
// src: PC_PDB_2019 0x1417b8d10
hkVector4fComparison hkcdSegmentBundleTriangleIntersect(
    const hkcdRayBundle& rayBundle, const hkVector4f& vA, const hkVector4f& vB,
    const hkVector4f& vC, const hkSimdFloat32& tolerance,
    hkFourTransposedPointsf& normalsOut, hkVector4f& fractionsInOut)
{
    hkFourTransposedPointsf direction;
    rayBundle.getDirection(direction);

    hkVector4f vAB, vAC, vN;
    vAB.setSub(vB, vA);
    vAC.setSub(vC, vA);
    vN.setCross(vAB, vAC);

    hkFourTransposedPointsf vAP;
    vAP.setSub(rayBundle.m_start, vA);
    hkVector4f distAP, projLen, distAQ, distance;

    hkFourTransposedPointsf allNormals;
    allNormals.setAll(vN);
    vAP.dot3(allNormals, distAP);
    direction.dot3(allNormals, projLen);
    distAQ.setAdd(projLen, distAP);
    distance.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distAP, projLen);
    distance.setNeg<4>(distance);

    // Q14: reuse the rejection mask for the surviving rays after setAndNot.
    // Accept a start on the plane if the segment leaves it, but exclude an end on it.
    hkVector4fComparison hits;
    hits.setOr(distAQ.equalZero(), distAP.notEqualZero());
    distAQ.mul(distAP);
    hits.setAnd(hits, distAQ.greaterEqualZero());
    hits.setAndNot(distance.less(fractionsInOut), hits);
    hits.setAnd(hits, rayBundle.m_activeRays);
    if (hits.anyIsSet())
    {
        hkVector4f limit, dots;
        // Q14: tolerance expression passed straight to setAll, before the hit points.
        limit.setAll(-vN.lengthSquared<3>() * tolerance);
        hkFourTransposedPointsf vI;
        vI.setAddMulT(rayBundle.m_start, direction, distance);

        hkcdHelperEdgeDots(vA, vB, vI, vN, dots);
        hits.setAnd(hits, dots.greaterEqual(limit));
        hkcdHelperEdgeDots(vB, vC, vI, vN, dots);
        hits.setAnd(hits, dots.greaterEqual(limit));
        hkcdHelperEdgeDots(vC, vA, vI, vN, dots);
        hits.setAnd(hits, dots.greaterEqual(limit));

        fractionsInOut.setSelect(hits, distance, fractionsInOut);
        vN.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        // Q14: broadcast the unit normal in XYZ order before orienting it.
        allNormals.coord(0).setBroadcast<0>(vN);
        allNormals.coord(1).setBroadcast<1>(vN);
        allNormals.coord(2).setBroadcast<2>(vN);
        allNormals.flipSigns(distAP);
        normalsOut.setSelect(hits, allNormals, normalsOut);
    }
    return hits;
}
}
}   // namespace ns_hkcdRayCastTriangle_hkcdSegmentBundleTriangleIntersect
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x1417b9200  Havok/geometry/internal/algorithms/raycast/hkcdRayCastTriangle.cpp:38
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdRayCastTriangle_sphereCastTriangle {
// hkcdRayCastTriangle::sphereCastTriangle  // src: PC_PDB_2019 0x1417b9200
// Written after the Havok 2014.1.0 SDK: the declaration is in Geometry/Internal/Algorithms/RayCast/hkcdRayCastTriangle.h;
// the file that holds the body is not shipped, so the body follows the SDK's own compiled hkcdInternal.lib (statement
// order, calls and variable names of its debug build); the point-to-triangle projection it calls is the SDK's own
// Geometry/Internal/Algorithms/Distance/hkcdDistancePointTriangle.inl.
// Casts a sphere along a ray against one triangle by repeated projection: starting at the ray's origin, it projects the
// current point onto the triangle, takes the plane through the projection with the direction from it to the point, moves
// along the ray to where that plane is the sphere's radius away, and repeats until the distance stops shrinking. When the
// resulting fraction is within the ray's and the point ends up within a small tolerance of the sphere, it returns the
// fraction and the plane.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Distance/hkcdDistancePointTriangle.h line 52 and .inl (declared
// forced-inline there)
static __forceinline hkBool32 hkcdPointTriangleProject(hkVector4fParameter x,
	hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
	hkVector4f* projectionOut, hkVector4f* triangleNormalOut = 0)
{
	hkVector4f loBounds;	loBounds.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
	hkVector4f hiBounds;	hiBounds.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

	hkVector4f ab;	ab.setSub(b, a);
	hkVector4f bc;	bc.setSub(c, b);
	hkVector4f ca;	ca.setSub(a, c);

	hkVector4f ax;	ax.setSub(x, a);
	hkVector4f bx;	bx.setSub(x, b);
	hkVector4f cx;	cx.setSub(x, c);

	hkVector4f n;	n.setCross(ab, bc);

	hkVector4f cab;	cab.setCross(ab, ax);
	hkVector4f cbc;	cbc.setCross(bc, bx);
	hkVector4f cca;	cca.setCross(ca, cx);

	hkVector4f signs;	hkVector4Util::dot3_3vs3(n, cab, n, cbc, n, cca, signs);

	hkBool32 isInside;
	if (signs.greater(loBounds).allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		hkSimdFloat32 sol;	sol.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(n.dot<3>(ax), n.lengthSquared<3>());
		projectionOut->setSubMul(x, n, sol);
		isInside = true;
	}
	else
	{
		isInside = false;
		hkVector4f dens;	hkVector4Util::dot3_3vs3(ab, ab, bc, bc, ca, ca, dens);
		hkVector4f nums;	hkVector4Util::dot3_3vs3(ab, ax, bc, bx, ca, cx, nums);

		hkVector4f sols;	sols.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nums, dens);
		sols.setClamped(sols, loBounds, hiBounds);

		hkVector4f prj0, prj1, prj2;
		prj0.setSubMul(ax, ab, sols.getComponent<0>());
		prj1.setSubMul(bx, bc, sols.getComponent<1>());
		prj2.setSubMul(cx, ca, sols.getComponent<2>());

		hkVector4f minProj = prj0;
		{
			hkVector4fComparison minProj_lt_prj1 = minProj.lengthSquared<3>().less(prj1.lengthSquared<3>());
			minProj.setSelect(minProj_lt_prj1, minProj, prj1);
		}
		{
			hkVector4fComparison minProj_lt_prj2 = minProj.lengthSquared<3>().less(prj2.lengthSquared<3>());
			minProj.setSelect(minProj_lt_prj2, minProj, prj2);
		}

		projectionOut->setSub(x, minProj);
	}

	if (triangleNormalOut)
	{
		*triangleNormalOut = n;
	}

	return isInside;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/RayCast/hkcdRayCastTriangle.h
namespace hkcdRayCastTriangle
{
	hkBool32 sphereCastTriangle(
		const hkcdRay& ray, hkSimdFloat32Parameter radius,
		hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
		hkSimdFloat32* fractionOut, hkVector4f* planeOut);
}

hkBool32 hkcdRayCastTriangle::sphereCastTriangle(
	const hkcdRay& ray, hkSimdFloat32Parameter radius,
	hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
	hkSimdFloat32* fractionOut, hkVector4f* planeOut)
{
	hkVector4f plane;	plane.setZero();
	hkVector4f current = ray.m_origin;
	hkSimdFloat32 distance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
	hkSimdFloat32 fraction;	fraction.setZero();
	hkSimdFloat32 invDen;	invDen.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(plane.dot<3>(ray.m_direction));

	while (true)
	{
		hkVector4f prj;
		hkcdPointTriangleProject(current, vA, vB, vC, &prj);
		plane.setSub(current, prj);
		plane.normalize<3>();
		plane.setComponent<3>(-plane.dot<3>(prj));

		hkSimdFloat32 num = plane.dot4xyz1(current) - radius;

		hkSimdFloat32 dFraction;
		dFraction.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), -num * invDen);
		fraction.add(dFraction);
		current.addMul(ray.m_direction, dFraction);

		hkSimdFloat32 conv = distance - num;
		distance.setMin(distance, num);
		if (conv.isLess(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
		{
			break;
		}
	}

	hkSimdFloat32 eps;	eps.setFromFloat(1e-4f);
	if (fraction.isLessEqual(ray.m_direction.getComponent<3>()) && distance.isLess(eps))
	{
		*fractionOut = fraction;
		*planeOut = plane;
		return 1;
	}
	return 0;
}
}   // namespace ns_hkcdRayCastTriangle_sphereCastTriangle
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417b9c00  Havok/common/base/math/vector/hkFourTransposedPointsf.inl:440
class hkFourTransposedPointsf
{
public:
    void setCross(const hkVector4f& n, const hkFourTransposedPointsf& v);

private:
    hkVector4f m_vertices[3];
};

// src: PC_PDB_2019 0x1417b9c00
void hkFourTransposedPointsf::setCross(const hkVector4f& n, const hkFourTransposedPointsf& v)
{
    const hkSimdFloat32 nx = n.getComponent<0>();
    const hkSimdFloat32 ny = n.getComponent<1>();
    const hkSimdFloat32 nz = n.getComponent<2>();

    // Each lane represents a separate cross product with n.
    hkVector4f x;
    hkVector4f y;
    hkVector4f z;
    x.setMul(v.m_vertices[2], ny);
    x.subMul(v.m_vertices[1], nz);
    y.setMul(v.m_vertices[0], nz);
    y.subMul(v.m_vertices[2], nx);
    z.setMul(v.m_vertices[1], nx);
    z.subMul(v.m_vertices[0], ny);

    m_vertices[0] = x;
    m_vertices[1] = y;
    m_vertices[2] = z;
}

// @f4 0x142ae1a50  Havok/geometry/internal/algorithms/raycast/hkcdRayCastTriangle.cpp:21
extern __m128 hkcdRayCastTriangle_g_defaultTolerance;

// Static initializer: all four lanes of the vector constant hold 0.0002f.
void init_hkcdRayCastTriangle_g_defaultTolerance()
{
    float value = 0.0002f;
    __m128 v = _mm_load_ss(&value);
    hkcdRayCastTriangle_g_defaultTolerance = _mm_shuffle_ps(v, v, 0);
}

// @f4 0x142ae1a70  Havok/geometry/internal/algorithms/raycast/hkcdRayCastTriangle.cpp:22
namespace ns_init_hkcdRayCastTriangle_g_tolerance {
// src: Havok hkVector4 / hkIntVector
struct LocalHkVector4
{
    __m128 quad;
};

struct LocalHkIntVector
{
    __m128i quad;
};

extern const LocalHkVector4 hkcdRayCastTriangle_g_defaultTolerance;
extern LocalHkIntVector     hkcdRayCastTriangle_g_tolerance;

// Static initialiser: copies a constant vector into its integer twin.
void init_hkcdRayCastTriangle_g_tolerance()
{
    *reinterpret_cast<LocalHkVector4*>(&hkcdRayCastTriangle_g_tolerance) = hkcdRayCastTriangle_g_defaultTolerance;
}
}   // namespace ns_init_hkcdRayCastTriangle_g_tolerance
