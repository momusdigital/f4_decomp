// Functions of Havok/geometry/collide/algorithms/triangle/hkcdTriangleUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416a2a20  Havok/geometry/collide/algorithms/triangle/hkcdTriangleUtil.cpp:28
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: havok2013 Source/Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.cpp:24
namespace hkcdTriangleUtil
{
	hkBool32 __cdecl isDegenerate(hkVector4Parameter a, hkVector4Parameter b, hkVector4Parameter c, hkSimdRealParameter tolerance);
}

// src: havok2013 Source/Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.cpp:24
hkBool32 __cdecl hkcdTriangleUtil::isDegenerate(hkVector4Parameter a, hkVector4Parameter b, hkVector4Parameter c, hkSimdRealParameter tolerance)
{
	if ( tolerance.isLessZero() )
	{
		return false;
	}

	struct LocalUtilities
	{
		static __forceinline hkReal dot3fpu(const hkVector4& aa, const hkVector4& bb)
		{
			volatile hkReal p0 = aa(0) * bb(0); // src: havok2013 Source/Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.cpp:30
			volatile hkReal p1 = aa(1) * bb(1); // src: havok2013 Source/Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.cpp:31
			volatile hkReal p2 = aa(2) * bb(2); // src: havok2013 Source/Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.cpp:32
			return p0 + p1 + p2;
		}
	};
	// Small area check
	{
		hkVector4 edge1; edge1.setSub(a, b);
		hkVector4 edge2; edge2.setSub(a, c);
		hkVector4 cross; cross.setCross(edge1, edge2);

		hkVector4 edge1b; edge1b.setSub(b, a);
		hkVector4 edge2b; edge2b.setSub(b, c);
		hkVector4 crossb; crossb.setCross(edge1b, edge2b);

		hkVector4Comparison cmp0 = tolerance.greater(cross.lengthSquared<3>());
		hkVector4Comparison cmp1 = tolerance.greater(crossb.lengthSquared<3>());
		cmp0.setOr(cmp0, cmp1);
		if ( cmp0.allAreSet() )
		{
			return true;
		}
	}

	// Point triangle distance check
	{
		hkVector4 Q; Q.setSub(a, b);
		hkVector4 R; R.setSub(c, b);

		// Use FPU math for better determinism across platforms
		const hkReal QQ = LocalUtilities::dot3fpu(Q, Q);
		const hkReal RR = LocalUtilities::dot3fpu(R, R);
		const hkReal QR = LocalUtilities::dot3fpu(R, Q);

		volatile hkReal QQRR = QQ * RR; // src: havok2013 Source/Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.cpp:65
		volatile hkReal QRQR = QR * QR; // src: havok2013 Source/Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.cpp:66
		hkReal Det = (QQRR - QRQR);

		return (Det == 0.0f);
	}
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
