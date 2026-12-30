// Functions of Havok/common/base/algorithm/collide/linesegment/hkLineSegmentUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x141890830  Havok/common/base/algorithm/collide/linesegment/hkLineSegmentUtil.cpp:15
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkLineSegmentUtil_closestLineSegLineSeg {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 (Common/Base/Algorithm/Collide/LineSegment/hkLineSegmentUtil.h:15-46)
class hkLineSegmentUtil
{
public:
	enum
	{
		CLSLS_POINTA_START = 1,
		CLSLS_POINTA_END   = 2,
		CLSLS_POINTB_START = 4,
		CLSLS_POINTB_END   = 8
	};

	struct ClosestLineSegLineSegResult
	{
		hkVector4 m_closestPointA;
		hkVector4 m_closestAminusClosestB;
		hkPadSpu<hkReal> m_distanceSquared;
		hkSimdReal m_t;
		hkSimdReal m_u;
	};

	static int __cdecl closestLineSegLineSeg(hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB, ClosestLineSegLineSegResult& result);
};

int __cdecl hkLineSegmentUtil::closestLineSegLineSeg(hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB, ClosestLineSegLineSegResult& result)
{
	hkVector4 segDelta; segDelta.setSub(B, A);

	const hkSimdReal dotAB = dA.dot<3>(dB);
	const hkSimdReal dotADelta = dA.dot<3>(segDelta);
	const hkSimdReal dotBDelta = dB.dot<3>(segDelta);

	const hkSimdReal lenSqA = dA.lengthSquared<3>();
	const hkSimdReal lenSqB = dB.lengthSquared<3>();

	hkSimdReal paramA, paramB;
	int flags;

	hkSimdReal det; det.setAbs(lenSqA * lenSqB - dotAB * dotAB);

	{
		paramA = dotADelta * lenSqB - dotBDelta * dotAB;

		if (paramA * det >= det * det)
		{
			paramA = hkSimdReal::getConstant<HK_QUADREAL_1>();
			flags = CLSLS_POINTA_START;
		}
		else if (paramA.isLessEqualZero())
		{
			paramA.setZero();
			flags = CLSLS_POINTA_END;
		}
		else
		{
			const hkSimdReal tol = (lenSqA * lenSqB + dotAB * dotAB) * (hkSimdReal::getConstant<HK_QUADREAL_EPS>() * hkSimdReal::getConstant<HK_QUADREAL_8>());
			if (det > tol)
			{
				paramA.div(det);
				flags = 0;
			}
			else
			{
				paramA = hkSimdReal::getConstant<HK_QUADREAL_1>();
				flags = CLSLS_POINTA_START;
			}
		}
	}

	{
		paramB = paramA * dotAB - dotBDelta;

		if (paramB >= lenSqB)
		{
			paramB = hkSimdReal::getConstant<HK_QUADREAL_1>();
			flags = CLSLS_POINTB_START;
		}
		else if (paramB.isLessEqualZero())
		{
			paramB.setZero();
			flags = CLSLS_POINTB_END;
		}
		else
		{
			paramB.div(lenSqB);
			goto finish;
		}
	}

	{
		paramA = paramB * dotAB + dotADelta;
		if (paramA.isLessEqualZero())
		{
			paramA.setZero();
			flags |= CLSLS_POINTA_END;
		}
		else if (paramA >= lenSqA)
		{
			paramA = hkSimdReal::getConstant<HK_QUADREAL_1>();
			flags |= CLSLS_POINTA_START;
		}
		else
		{
			paramA.div(lenSqA);
		}
	}

finish:
	result.m_t = paramA;
	result.m_u = paramB;

	hkVector4 ptA; ptA.setAddMul(A, dA, paramA);
	hkVector4 ptB; ptB.setAddMul(B, dB, paramB);

	hkVector4 sep; sep.setSub(ptA, ptB);
	result.m_closestAminusClosestB = sep;
	result.m_closestPointA = ptA;
	const hkSimdReal distSq = sep.lengthSquared<3>();
	distSq.store<1>(&(hkReal&)result.m_distanceSquared);
	return flags;
}
}   // namespace ns_hkLineSegmentUtil_closestLineSegLineSeg
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141891260  Havok/common/base/algorithm/collide/linesegment/hkLineSegmentUtil.cpp:438
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkLineSegmentUtil_closestPointLineSeg {
#define HK_DISABLE_MATH_CONSTRUCTORS
struct ClosestPointLineSegResult { hkVector4f m_pointOnEdge; };
// src: Havok 2013.2 hkLineSegmentUtil.h:25 (which end of segment B the closest point lies on)
enum ClosestLineSegLineSegResult { CLSLS_POINTA_START = 1, CLSLS_POINTA_END = 2, CLSLS_POINTB_START = 4, CLSLS_POINTB_END = 8 };
// src: Havok 2013.2 hkLineSegmentUtil.cpp closestPointLineSeg
int hkLineSegmentUtil_closestPointLineSeg(const hkVector4f& A, const hkVector4f& B, const hkVector4f& B2, ClosestPointLineSegResult& result)
{
    hkVector4f d12; d12.setSub(A, B);
    hkVector4f dB; dB.setSub(B2, B);
    hkSimdFloat32 S2 = dB.dot<3>(d12);
    hkSimdFloat32 D2 = dB.dot<3>(dB);
    if (S2.isLessEqualZero())
    {
        result.m_pointOnEdge = B;
        return CLSLS_POINTB_END;
    }
    else
    {
        if (S2 >= D2)
        {
            result.m_pointOnEdge = B2;
            return CLSLS_POINTB_START;
        }
        else
        {
            S2.div(D2);
            result.m_pointOnEdge.setAddMul(B, dB, S2);
            return 0;
        }
    }
}
}   // namespace ns_hkLineSegmentUtil_closestPointLineSeg
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141891320  Havok/common/base/algorithm/collide/linesegment/hkLineSegmentUtil.cpp:469
namespace ns_hkLineSegmentUtil_closestPointInfLineInfLine {
class hkLineSegmentUtil
{
public:
    struct ClosestPointInfLineInfLineResult
    {
        hkPadSpu<float> m_distanceSquared;
        hkPadSpu<float> m_fractionA;
        hkPadSpu<float> m_fractionB;
        hkVector4f m_closestPointA;
        hkVector4f m_closestPointB;
    };

    static hkResult closestPointInfLineInfLine(const hkVector4f& A, const hkVector4f& dA,
        const hkVector4f& B, const hkVector4f& dB, ClosestPointInfLineInfLineResult& result);
};

// src: PC_PDB_2019 0x141891320
hkResult hkLineSegmentUtil::closestPointInfLineInfLine(const hkVector4f& A, const hkVector4f& dA,
    const hkVector4f& B, const hkVector4f& dB, ClosestPointInfLineInfLineResult& result)
{
    hkVector4f offset;
    offset.setSub(B, A);
    const hkSimdFloat32 ab = dA.dot<3>(dB);
    const hkSimdFloat32 alongB = dB.dot<3>(offset);
    const hkSimdFloat32 alongA = dA.dot<3>(offset);
    const hkSimdFloat32 aa = dA.lengthSquared<3>();
    const hkSimdFloat32 bb = dB.lengthSquared<3>();
    const hkSimdFloat32 crossSquared = ab * ab;
    const hkSimdFloat32 determinant = aa * bb - crossSquared;
    hkSimdFloat32 absProduct, absDeterminant;
    absProduct.setAbs(aa * bb);
    absDeterminant.setAbs(determinant);
    const hkSimdFloat32 tolerance = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() *
        hkSimdFloat32::getConstant<HK_QUADREAL_8>();
    hkResult status;
    hkSimdFloat32 fractionA;
    if (absDeterminant.isGreater(tolerance * (crossSquared + absProduct)))
    {
        status = HK_SUCCESS;
        fractionA.setDiv(alongA * bb - alongB * ab, determinant);
    }
    else
    {
        fractionA.setZero();
        status = HK_FAILURE;
    }
    const hkSimdFloat32 fractionB = (ab * fractionA - alongB) / bb;
    hkVector4f pointA, pointB;
    pointA.setAddMul(A, dA, fractionA);
    pointB.setAddMul(B, dB, fractionB);
    hkVector4f separation;
    separation.setSub(pointA, pointB);
    result.m_closestPointA = pointA;
    result.m_closestPointB = pointB;
    const hkSimdFloat32 distance = separation.lengthSquared<3>();
    distance.store<1>(&result.m_distanceSquared.ref());
    fractionA.store<1>(&result.m_fractionA.ref());
    fractionB.store<1>(&result.m_fractionB.ref());
    return status;
}
}   // namespace ns_hkLineSegmentUtil_closestPointInfLineInfLine

// @f4 0x141891520  Havok/common/base/algorithm/collide/linesegment/hkLineSegmentUtil.cpp:521
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkLineSegmentUtil_intersectionInfLinePlane {
// hkLineSegmentUtil::intersectionInfLinePlane  // src: PC_PDB_2019 0x141891520
// Written after the Havok 2014.1.0 SDK (Common/Base/Algorithm/Collide/LineSegment/hkLineSegmentUtil.h).
// Intersects the infinite line A + t * dA with a plane: the fraction t and the point on the plane; fails (with t = 0)
// when the line is parallel to the plane.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Collide/LineSegment/hkLineSegmentUtil.h (the members this file
// uses); a private stand-in until include/ has the class
class hkLineSegmentUtil
{
	public:
		struct IntersectionInfLinePlaneResult
		{
			hkPadSpu<hkReal> m_fractionA;
			hkVector4 m_pointOnPlane;
		};

		static hkResult __cdecl intersectionInfLinePlane( const hkVector4& A, const hkVector4& dA, const hkVector4& planeEquation, IntersectionInfLinePlaneResult& result );
};

// src: Havok 2014.1.0 SDK, hkBase.lib (hkLineSegmentUtil.obj): the .cpp is not shipped; the body follows its debug
// build (statement order, calls and variable names)
hkResult __cdecl hkLineSegmentUtil::intersectionInfLinePlane( const hkVector4& A, const hkVector4& dA, const hkVector4& planeEquation, IntersectionInfLinePlaneResult& result )
{
	const hkSimdReal denom = dA.dot<3>( planeEquation );
	hkSimdReal denomAbs; denomAbs.setAbs( denom );

	hkResult returnVal;

	hkVector4Comparison denomBad = denomAbs.less( hkSimdReal::getConstant<HK_QUADREAL_EPS>() );
	hkSimdReal t;
	t = -planeEquation.dot4xyz1( A ) * denom.reciprocal();
	t.zeroIfTrue( denomBad );

	returnVal = denomBad.anyIsSet() ? HK_FAILURE : HK_SUCCESS;

	result.m_pointOnPlane.setAddMul( A, dA, t );
	t.store<1>( (hkReal*)&result.m_fractionA );

	return returnVal;
}
}   // namespace ns_hkLineSegmentUtil_intersectionInfLinePlane
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
