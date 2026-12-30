#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// The plane-intersect edge table (hkcdTriangleUtil.cpp in the Havok 2013.2.0 SDK)
extern const hkUint8 s_planeIntersectEdgeTable[27];

namespace hkcdTriangleUtil
{
	int clipWithPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter plane, hkSimdFloat32Parameter tolerance, hkVector4f* edgesOut);
}

// src: PC_PDB_2019 0x1416a31f0
int hkcdTriangleUtil::clipWithPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter plane, hkSimdFloat32Parameter tolerance, hkVector4f* edgesOut)
{
	hkVector4f d012;
	{
		hkSimdFloat32 d0 = plane.dot4xyz1(a);
		hkSimdFloat32 d1 = plane.dot4xyz1(b);
		hkSimdFloat32 d2 = plane.dot4xyz1(c);

		d012.set(d0, d1, d2, d2);
	}

	{
		hkVector4f absd012; absd012.setAbs(d012);
		hkVector4f tol; tol.setAll(tolerance);

		const hkVector4fComparison cmp = absd012.less(tol);
		d012.zeroIfTrue(cmp);
	}

	int rule;
	{
		const hkVector4fComparison lt0 = d012.lessZero();
		const hkVector4fComparison gt0 = d012.greaterZero();

		const int maskLt0 = lt0.getMask();
		const int maskGt0 = gt0.getMask();

		const int c0 = ((maskLt0 & hkVector4ComparisonMask::MASK_X) | ((maskGt0 & hkVector4ComparisonMask::MASK_X) << 1)) >> hkVector4ComparisonMask::INDEX_X;
		const int c1 = ((maskLt0 & hkVector4ComparisonMask::MASK_Y) | ((maskGt0 & hkVector4ComparisonMask::MASK_Y) << 1)) >> hkVector4ComparisonMask::INDEX_Y;
		const int c2 = ((maskLt0 & hkVector4ComparisonMask::MASK_Z) | ((maskGt0 & hkVector4ComparisonMask::MASK_Z) << 1)) >> hkVector4ComparisonMask::INDEX_Z;

		rule = c0 * 9 + c1 * 3 + c2;
	}

	if ( !rule )
	{
		edgesOut[0] = a; edgesOut[1] = b;
		edgesOut[2] = b; edgesOut[3] = c;
		edgesOut[4] = c; edgesOut[5] = a;
		return 3;
	}

	if( (rule == 13) || (rule == 26) )
		return 0;

	hkVector4f factors;
	{
		hkVector4f d001, d212;
		d001.setPermutation<hkVectorPermutation::XXYY>(d012);
		d212.setPermutation<hkVectorPermutation::ZYZZ>(d012);

		hkVector4f diff;
		diff.setSub(d001, d212);

		factors.setDiv<HK_ACC_23_BIT, HK_DIV_SET_HIGH>(d001, diff);
	}

	hkVector4f vecs[6];
	vecs[0] = a; vecs[1] = b; vecs[2] = c;
	vecs[3].setInterpolate(a, b, factors.getComponent<1>());
	vecs[4].setInterpolate(a, c, factors.getComponent<0>());
	vecs[5].setInterpolate(b, c, factors.getComponent<2>());

	{
		const hkUint8 edgeCode = s_planeIntersectEdgeTable[rule];
		const int idx0 = (edgeCode >> 4) & 0xF;
		const int idx1 = edgeCode & 0xF;
		edgesOut[0] = vecs[idx0];
		edgesOut[1] = vecs[idx1];
	}

	return 1;
}
