// Functions of Havok/behavior/behavior/driver/docking/hkbDockingDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "shared/Vector4.h"
#include "types/hkbBlendCurveUtils.h"

// @f4 0x141a6a750  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkbDockingDriver(const __m128* r)
{
    const __m128 estimate = _mm_rcp_ps(*r);
    const __m128 product = _mm_mul_ps(*r, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x141a6a770  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hkbDockingDriver(const Vector4* r)
{
    const __m128 estimate = _mm_rsqrt_ps(r->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(r->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x141a6b510  Havok/behavior/behavior/driver/docking/hkbDockingDriver.cpp:181

class hkbDockingDriver
{
protected:
    void getError(const hkQsTransformf& transformA, const hkQsTransformf& transformB,
        float blendParam, float lastBlendParam, hkQsTransformf& error);
};

// src: PC_PDB_2019 0x141a6b510
void hkbDockingDriver::getError(const hkQsTransformf& transformA, const hkQsTransformf& transformB,
    float blendParam, float lastBlendParam, hkQsTransformf& error)
{
    error.m_rotation.setMulInverse(transformB.m_rotation, transformA.m_rotation);
    error.m_translation.setSub(transformB.m_translation, transformA.m_translation);
    const float t = hkbBlendCurveUtils::computeFractionOfRemaining(0, lastBlendParam, blendParam);
    if (t > 0.0f)
    {
        if (t >= 1.0f)
        {
            return;
        }
        hkVector4f identityPart;
        const hkSimdFloat32 oneMinusT = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - hkSimdFloat32(t);
        const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        error.m_translation.mul(hkSimdFloat32(t));
        identityPart.set(zero, zero, zero, oneMinusT);
        const float signedT = (error.m_rotation.getReal() < 0.0f) ? -t : t;
        hkSimdFloat32 signedTS; signedTS.setFromFloat(signedT);
        error.m_rotation.m_vec.setAddMul(identityPart, error.m_rotation.m_vec, signedTS);
        error.m_rotation.normalize();
    }
    else
    {
        error.m_rotation.setIdentity();
        error.m_translation.setZero();
    }
}
