// Functions of Havok/physics/constraintsolver/constraint/bilateral/hkpInternalConstraintUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <time.h>

// @f4 0x141931c40  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:490
namespace ns_hkMath_quadAtan_hkpInternalConstraintUtils {
// hkMath SSE constants (not in the symbol map; bound by address).
extern __declspec(align(16)) const int hkMath_hkSse_signMask[4];  // hkSse_signMask
extern __declspec(align(16)) const int hkMath_hkSse_piOver2[4];  // hkSse_piOver2
extern __declspec(align(16)) const int hkMath_hkSse_floatOne[4];  // hkSse_floatOne
extern __declspec(align(16)) const int hkMath_hkSse_floatTwo[4];  // hkSse_floatTwo

// quadAtan's polynomial coefficients (function-local statics a1..e0 in the SDK).
extern __declspec(align(16)) const int a1_hkpInternalConstraintUtils[4];  // a1
extern __declspec(align(16)) const int a0_hkpInternalConstraintUtils[4];  // a0
extern __declspec(align(16)) const int b1_hkpInternalConstraintUtils[4];  // b1
extern __declspec(align(16)) const int b0_hkpInternalConstraintUtils[4];  // b0
extern __declspec(align(16)) const int d1_hkpInternalConstraintUtils[4];  // d1
extern __declspec(align(16)) const int d0_hkpInternalConstraintUtils[4];  // d0
extern __declspec(align(16)) const int e1_hkpInternalConstraintUtils[4];  // e1
extern __declspec(align(16)) const int e0_hkpInternalConstraintUtils[4];  // e0

namespace hkMath {
    __forceinline __m128 __cdecl quadReciprocal(const __m128& r)
    {
        const __m128 rb = _mm_rcp_ps(r);
        const __m128 rbr = _mm_mul_ps(r, rb);
        const __m128 d = _mm_sub_ps(*(__m128*)hkMath_hkSse_floatTwo, rbr);
        return _mm_mul_ps(rb, d);
    }

    // Another out-of-line copy of quadAtan (the shared map gives that name to 0x141803180).
    __m128 __cdecl LocalQuadAtan(const __m128& inX);
}

// src: PC_PDB_2019 0x141931c40
__m128 __cdecl hkMath::LocalQuadAtan(const __m128& inX)
{
    __m128 x = inX;

    __m128 sign = _mm_and_ps(*(__m128*)hkMath_hkSse_signMask, x);
    __m128 xabs = _mm_andnot_ps(*(__m128*)hkMath_hkSse_signMask, x);

    __m128 inv_x = hkMath::quadReciprocal(x);
    inv_x = _mm_xor_ps(inv_x, *(__m128*)hkMath_hkSse_signMask);

    __m128 select = _mm_cmpgt_ps(xabs, *(__m128*)hkMath_hkSse_floatOne);

    sign = _mm_or_ps(sign, *(__m128*)hkMath_hkSse_piOver2);
    __m128 bias = _mm_and_ps(sign, select);

    x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));

    __m128 z = _mm_mul_ps(x, x);
    __m128 zm = _mm_mul_ps(z, x);
    bias = _mm_add_ps(bias, x);

    __m128 y = _mm_add_ps(_mm_mul_ps(z, *(__m128*)a1_hkpInternalConstraintUtils), *(__m128*)a0_hkpInternalConstraintUtils);
    __m128 z0 = _mm_add_ps(z, *(__m128*)b1_hkpInternalConstraintUtils);
    __m128 z1 = _mm_add_ps(z, *(__m128*)d1_hkpInternalConstraintUtils);
    __m128 z2 = _mm_add_ps(z, *(__m128*)e1_hkpInternalConstraintUtils);
    __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), *(__m128*)b0_hkpInternalConstraintUtils);
    __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), *(__m128*)d0_hkpInternalConstraintUtils);
    __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), *(__m128*)e0_hkpInternalConstraintUtils);
    y = _mm_mul_ps(zm, y);
    y0 = _mm_mul_ps(y1, y0);
    y2 = _mm_mul_ps(y, y2);
    y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);

    return y0;
}
}   // namespace ns_hkMath_quadAtan_hkpInternalConstraintUtils

// @f4 0x141931e90  Havok/physics/constraintsolver/constraint/bilateral/hkpInternalConstraintUtils.cpp:15
namespace ns_hkInternalConstraintUtils_calcRelativeAngle {
// src: PC_PDB_2019 coefficient tables for the arctangent approximation
extern "C" {
extern const hkQuadFloat32 a1_hkpInternalConstraintUtils;  // a1
extern const hkQuadFloat32 a0_hkpInternalConstraintUtils;  // a0
extern const hkQuadFloat32 b1_hkpInternalConstraintUtils;  // b1
extern const hkQuadFloat32 b0_hkpInternalConstraintUtils;  // b0
extern const hkQuadFloat32 d1_hkpInternalConstraintUtils;  // d1
extern const hkQuadFloat32 d0_hkpInternalConstraintUtils;  // d0
extern const hkQuadFloat32 e1_hkpInternalConstraintUtils;  // e1
extern const hkQuadFloat32 e0_hkpInternalConstraintUtils;  // e0
}

namespace
{
// src: shared quadAtan implementation and the constraint solver coefficient tables
// Q14: Keep the two quadratic factors in their original evaluation order.
static __forceinline __m128 __cdecl quadAtan(const __m128& input)
{
    __m128 x = input;

    __m128 ratioSign = _mm_and_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_signMask), x);
    __m128 absoluteRatio = _mm_andnot_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_signMask), x);

    __m128 negativeReciprocal = hkMath::quadReciprocal(x);
    negativeReciprocal = _mm_xor_ps(negativeReciprocal, *reinterpret_cast<const __m128*>(hkMath::hkSse_signMask));

    __m128 useReciprocal = _mm_cmpgt_ps(absoluteRatio, *reinterpret_cast<const __m128*>(hkMath::hkSse_floatOne));

    ratioSign = _mm_or_ps(ratioSign, *reinterpret_cast<const __m128*>(hkMath::hkSse_piOver2));
    __m128 linearTerm = _mm_and_ps(ratioSign, useReciprocal);

    x = _mm_or_ps(_mm_andnot_ps(useReciprocal, x), _mm_and_ps(useReciprocal, negativeReciprocal));

    __m128 squaredRatio = _mm_mul_ps(x, x);
    __m128 cubedRatio = _mm_mul_ps(squaredRatio, x);
    linearTerm = _mm_add_ps(linearTerm, x);

    __m128 correction = _mm_add_ps(_mm_mul_ps(squaredRatio, a1_hkpInternalConstraintUtils), a0_hkpInternalConstraintUtils);
    __m128 bLinear = _mm_add_ps(squaredRatio, b1_hkpInternalConstraintUtils);
    __m128 dLinear = _mm_add_ps(squaredRatio, d1_hkpInternalConstraintUtils);
    __m128 eLinear = _mm_add_ps(squaredRatio, e1_hkpInternalConstraintUtils);
    __m128 bQuadratic = _mm_add_ps(_mm_mul_ps(bLinear, squaredRatio), b0_hkpInternalConstraintUtils);
    __m128 dQuadratic = _mm_add_ps(_mm_mul_ps(dLinear, squaredRatio), d0_hkpInternalConstraintUtils);
    __m128 eQuadratic = _mm_add_ps(_mm_mul_ps(eLinear, squaredRatio), e0_hkpInternalConstraintUtils);
    correction = _mm_mul_ps(cubedRatio, correction);
    bQuadratic = _mm_mul_ps(dQuadratic, bQuadratic);
    eQuadratic = _mm_mul_ps(correction, eQuadratic);
    bQuadratic = _mm_add_ps(_mm_mul_ps(bQuadratic, eQuadratic), linearTerm);

    return bQuadratic;
}

static __forceinline __m128 __cdecl quadAtan2(const __m128& y, const __m128& x)
{
    __m128 xIsZero = _mm_cmpeq_ps(x, _mm_setzero_ps());
    __m128 yIsZero = _mm_cmpeq_ps(y, _mm_setzero_ps());
    __m128 xIsNegative = _mm_cmplt_ps(x, _mm_setzero_ps());
    __m128 ySign = _mm_and_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_signMask), y);

    __m128 ratio = _mm_div_ps(y, x);
    __m128 angle = quadAtan(ratio);
    angle = _mm_andnot_ps(_mm_or_ps(xIsZero, yIsZero), angle);

    __m128 xQuadrant = _mm_and_ps(xIsNegative, *reinterpret_cast<const __m128*>(hkMath::hkSse_pi));
    xQuadrant = _mm_xor_ps(xQuadrant, ySign);

    __m128 yQuadrant = _mm_xor_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_piOver2), ySign);
    yQuadrant = _mm_andnot_ps(yIsZero, yQuadrant);

    __m128 quadrant = _mm_or_ps(_mm_and_ps(xIsZero, yQuadrant), _mm_andnot_ps(xIsZero, xQuadrant));

    __m128 result = _mm_add_ps(quadrant, angle);

    return result;
}

__forceinline hkSimdFloat32 constraintAtan2(hkSimdFloat32Parameter y, hkSimdFloat32Parameter x)
{
    hkSimdFloat32 result;
    result.m_real = quadAtan2(y.m_real, x.m_real);
    return result;
}
}  // namespace

// src: PC_PDB_2019 0x141931e90
extern "C" void __cdecl hkInternalConstraintUtils_calcRelativeAngle(
    const hkVector4f& twistAxisAinWorld,
    const hkVector4f& twistAxisBinWorld,
    const hkVector4f& planeAxisAinWorld,
    const hkVector4f& planeAxisBinWorld,
    hkVector4f& axisOut,
    hkReal& angleOut)
{
    hkPadSpu<hkReal> maxTau;
    hkVector4f axis = twistAxisAinWorld;
    axis.add(twistAxisBinWorld);

    const hkSimdFloat32 axisLength = axis.length<3>();
    if (axisLength.isGreater(hkSimdFloat32::fromFloat(1e-16f)))
    {
        (axisLength * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).store<1>(&maxTau.ref());
        axis.mul(axisLength.reciprocal());
    }
    else
    {
        axis = twistAxisBinWorld;
    }

    hkRotationf twistFrame;
    {
        hkVector4f& frameAxis = twistFrame.getColumn(0);
        hkVector4f& frameTangent = twistFrame.getColumn(1);
        hkVector4f& framePlaneAxis = twistFrame.getColumn(2);
        frameAxis = axis;
        frameTangent.setCross(axis, planeAxisBinWorld);
        framePlaneAxis.setCross(frameTangent, frameAxis);
    }
    const hkSimdFloat32 sinAngle = twistFrame.getColumn<1>().dot<3>(planeAxisAinWorld);
    const hkSimdFloat32 cosAngle = twistFrame.getColumn<2>().dot<3>(planeAxisAinWorld);
    const hkSimdFloat32 angle = constraintAtan2(sinAngle, cosAngle);
    angle.store<1>(&angleOut);
    axisOut = axis;
}
}   // namespace ns_hkInternalConstraintUtils_calcRelativeAngle

// @f4 0x1419322e0  Havok/physics/constraintsolver/constraint/bilateral/hkpInternalConstraintUtils.h:30
// src: PC_PDB_2019 0x1419322e0

void hkInternalConstraintUtils_inlineCalcRelativeAngle(
	const hkVector4& twistAxisAinWorld, const hkVector4& twistAxisBinWorld,
	const hkVector4& planeAxisAinWorld, const hkVector4& planeAxisBinWorld,
	hkVector4& axisOut, hkPadSpu<hkReal>& angleOut, hkPadSpu<hkReal>& tauMaxOut )
{
	// Note : This algorithm is replicated inside the physics tools (max/maya)
	//		  Any changes should be ported there also.

	hkVector4 twist_axis_ws;	twist_axis_ws.setAdd( twistAxisBinWorld , twistAxisAinWorld );

	const hkSimdReal twist_axis_ws_length3 = twist_axis_ws.length<3>();
	if (twist_axis_ws_length3 > hkSimdReal::fromFloat(1e-16f) )
	{
		const hkSimdReal tauMax = twist_axis_ws_length3 * hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
		tauMax.store<1>((hkReal*)&tauMaxOut);

		hkSimdReal invF; invF.setReciprocal(twist_axis_ws_length3);
		twist_axis_ws.mul(invF);
	}
	else
	{
		tauMaxOut = hkReal(0);
		twist_axis_ws = twistAxisBinWorld;
	}

	hkRotation m_ws_us;
	{
		hkVector4& c0 = m_ws_us.getColumn(0);
		hkVector4& c1 = m_ws_us.getColumn(1);
		hkVector4& c2 = m_ws_us.getColumn(2);
		c0 = twist_axis_ws;
		c1.setCross(twist_axis_ws, planeAxisBinWorld);
		c2.setCross(c1, c0);
	}

	hkSimdReal d1 = m_ws_us.getColumn<1>().dot<3>( planeAxisAinWorld );
	hkSimdReal d2 = m_ws_us.getColumn<2>().dot<3>( planeAxisAinWorld );
	hkSimdReal a = hkVector4Util::atan2(d1,d2);
	a.store<1>((hkReal*)&angleOut);
	axisOut = twist_axis_ws;
}
