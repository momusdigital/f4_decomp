// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14179d790  Havok/geometry/internal/algorithms/intersect/hkcdintersectrayaabb.inl:182
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// permuter: matched under flags: /O2 /GS /MD /GR
// hkcdRayDirectionAabbBundleIntersect (0x14179d790, 173 bytes), hknpHybridBroadPhase.obj
// Body ported from the Havok 2014 SDK: Source/Common/Algorithms/Intersect/hkcdIntersectRayAabb.inl:179-196
// (SDK hkcdRayDirectionAabbBundleIntersect, HK_FORCE_INLINE here so emitted out of line in this unit).
// hkFourTransposedPointsf declarations copied from SDK Source/Common/Base/Math/Vector/hkFourTransposedPointsf.h/.inl
// (setMulC at .inl:123, setMin at .inl:155, setMax after it).

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

// SDK hkFourTransposedPointsf.h: four AABB corners in SoA form, one vector per axis
struct hkFourTransposedPointsf
{
	hkVector4f m_vertices[3];

	__forceinline void setMulC(const hkFourTransposedPointsf& v, const hkVector4f& a)
	{
		hkVector4f ax; ax.setAll(a.getComponent<0>());
		hkVector4f ay; ay.setAll(a.getComponent<1>());
		hkVector4f az; az.setAll(a.getComponent<2>());

		m_vertices[0].setMul(v.m_vertices[0], ax);
		m_vertices[1].setMul(v.m_vertices[1], ay);
		m_vertices[2].setMul(v.m_vertices[2], az);
	}
	__forceinline void setMin(const hkFourTransposedPointsf& v, const hkFourTransposedPointsf& a)
	{
		m_vertices[0].setMin(v.m_vertices[0], a.m_vertices[0]);
		m_vertices[1].setMin(v.m_vertices[1], a.m_vertices[1]);
		m_vertices[2].setMin(v.m_vertices[2], a.m_vertices[0x2]);
	}
	__forceinline void setMax(const hkFourTransposedPointsf& v, const hkFourTransposedPointsf& a)
	{
		m_vertices[0].setMax(v.m_vertices[0], a.m_vertices[0]);
		m_vertices[1].setMax(v.m_vertices[1], a.m_vertices[1]);
		m_vertices[2].setMax(v.m_vertices[2], a.m_vertices[2]);
	}
};

hkVector4fComparison hkcdRayDirectionAabbBundleIntersect(const hkVector4f& rayInvDirection, const hkFourTransposedPointsf& aabbMin, const hkFourTransposedPointsf& aabbMax, const hkVector4f& fraction)
{
	hkFourTransposedPointsf dNearTemp = aabbMin;	dNearTemp.setMulC(aabbMin, rayInvDirection);
	hkFourTransposedPointsf dFarTemp;	dFarTemp.setMulC(aabbMax, rayInvDirection);

	hkFourTransposedPointsf dNear;	dNear.setMin(dNearTemp, dFarTemp);
	hkFourTransposedPointsf dFar;	dFar.setMax(dNearTemp, dFarTemp);

	hkVector4f nearYZ;	nearYZ.setMax( dNear.m_vertices[1], dNear.m_vertices[2] );
	hkVector4f farYZ;	farYZ .setMin( dFar.m_vertices[1],  dFar.m_vertices[2] );
	hkVector4f nearX;	nearX .setMax( dNear.m_vertices[0], hkVector4f::getZero() );
	hkVector4f farX;	farX  .setMin( dFar.m_vertices[0],  fraction);

	nearX.setMax(nearX, nearYZ);
	farX.setMin(farX, farYZ);

	return nearX.lessEqual(farX);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
