// hkcdRayCastTriangle::safeUsingDynamicTolerance  // src: PC_PDB_2019 0x1417b9880
// Written after the Havok 2014.1.0 SDK: the declaration is in Geometry/Internal/Algorithms/RayCast/hkcdRayCastTriangle.h;
// the body of the function it forwards to (_rayTriangleImpl, declared forced-inline there) is in an .inl that is not
// shipped, so it follows the SDK's own compiled hkcdInternal.lib (statement order, calls and variable names of its debug
// build). Which template parameter each condition tests was read from the two instances in that library
// (<true,true,true> and <false,true,false>).
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"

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

template hkcdRayCastResult hkcdRayCastTriangle::_rayTriangleImpl<false, true, false>(
	const hkcdRay& ray, hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
	hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags, hkSimdFloat32& fractionInOut, hkVector4f& nonUnitNormalOut);
