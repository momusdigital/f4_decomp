#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_signMask hkMath_hkSse_signMask
#define g_vectorfConstants g_vectorfConstants_2
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpBuildJacobiansFromAtoms
#include "hkPlanarPrelude.h"

extern const __m128 a1_hknpBuildJacobiansFromAtoms;
extern const __m128 a0_hknpBuildJacobiansFromAtoms;
extern const __m128 b1_hknpBuildJacobiansFromAtoms;
extern const __m128 b0_hknpBuildJacobiansFromAtoms;
extern const __m128 d1_hknpBuildJacobiansFromAtoms;
extern const __m128 d0_hknpBuildJacobiansFromAtoms;
extern const __m128 e1_hknpBuildJacobiansFromAtoms;
extern const __m128 e0_hknpBuildJacobiansFromAtoms;
__forceinline static __m128 __cdecl quadAtan(const __m128 &inX) {
  __m128 x = inX;
  __m128 sign = _mm_and_ps(*(__m128 *)hkMath::hkSse_signMask, x);
  __m128 xabs = _mm_andnot_ps(*(__m128 *)hkMath::hkSse_signMask, x);
  __m128 inv_x = hkMath::quadReciprocal(x);
  inv_x = _mm_xor_ps(inv_x, *(__m128 *)hkMath::hkSse_signMask);
  __m128 select = _mm_cmpgt_ps(xabs, *(__m128 *)hkMath::hkSse_floatOne);
  sign = _mm_or_ps(sign, *(__m128 *)hkMath::hkSse_piOver2);
  __m128 bias = _mm_and_ps(sign, select);
  x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));
  __m128 z = _mm_mul_ps(x, x);
  __m128 zm = _mm_mul_ps(z, x);
  bias = _mm_add_ps(bias, x);
  __m128 y = _mm_add_ps(_mm_mul_ps(z, a1_hknpBuildJacobiansFromAtoms), a0_hknpBuildJacobiansFromAtoms);
  __m128 z0 = _mm_add_ps(z, b1_hknpBuildJacobiansFromAtoms);
  __m128 z1 = _mm_add_ps(z, d1_hknpBuildJacobiansFromAtoms);
  __m128 z2 = _mm_add_ps(z, e1_hknpBuildJacobiansFromAtoms);
  __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), b0_hknpBuildJacobiansFromAtoms);
  __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), d0_hknpBuildJacobiansFromAtoms);
  __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), e0_hknpBuildJacobiansFromAtoms);
  y = _mm_mul_ps(zm, y);
  y0 = _mm_mul_ps(y1, y0);
  y2 = _mm_mul_ps(y, y2);
  y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);
  return y0;
}
__forceinline static __m128 __cdecl coneAtan2(const __m128 &y,
                                              const __m128 &x) {
  __m128 xIsZero = _mm_cmpeq_ps(x, _mm_setzero_ps());
  __m128 yIsZero = _mm_cmpeq_ps(y, _mm_setzero_ps());
  __m128 xIsNeg = _mm_cmplt_ps(x, _mm_setzero_ps());
  __m128 ySign = _mm_and_ps(*(__m128 *)hkMath::hkSse_signMask, y);
  __m128 ratio = _mm_div_ps(y, x);
  __m128 z = quadAtan(ratio);
  z = _mm_andnot_ps(_mm_or_ps(xIsZero, yIsZero), z);
  __m128 wx = _mm_and_ps(xIsNeg, *(__m128 *)hkMath::hkSse_pi);
  wx = _mm_xor_ps(wx, ySign);
  __m128 wy = _mm_xor_ps(*(__m128 *)hkMath::hkSse_piOver2, ySign);
  wy = _mm_andnot_ps(yIsZero, wy);
  __m128 w = _mm_or_ps(_mm_and_ps(xIsZero, wy), _mm_andnot_ps(xIsZero, wx));
  __m128 result = _mm_add_ps(w, z);
  return result;
}

struct hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime,
      m_subStepInvDeltaTime, m_frameDeltaTime, m_frameInvDeltaTime,
      m_invNumSteps, m_invNumStepsTimesMicroSteps, m_maxConstraintViolationSqrd,
      m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
  int stepPadding;
};
struct hkpVelocityAccumulator;
struct hkpConstraintQueryIn : hkpConstraintQueryStepInfo {
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau;
};

struct hkp1dAngularLimitInfo {
  hkVector4f axis;
  float minAngle, maxAngle, angle, tau;
};
struct hkpConeLimitConstraintAtom {
  unsigned short m_type;
  unsigned char m_isEnabled, m_twistAxisInA, m_refAxisInB,
      m_angleMeasurementMode, m_memOffsetToAngleOffset;
  float m_minAngle, m_maxAngle, m_angularLimitsTauFactor;
};
struct hkpSolverResults {
  float impulseApplied, internalSolverData;
};
class hkpJacobianSchema;
struct hkpConstraintQueryOut {
  hkpJacobianSchema* m_jacobianSchemas;
  hkpSolverResults *m_constraintRuntime;
};
static __forceinline hkResult buildJacobianFromConeLimitAtom(
    const hkpConeLimitConstraintAtom &atom, const hkpConstraintQueryIn &in,
    const hkRotationf &baseA, const hkRotationf &baseB, hkp1dAngularLimitInfo &ali,
    hkpConstraintQueryOut *out) {

  const hkVector4f &twistRef = baseA.getColumn(atom.m_twistAxisInA);
  const hkVector4f &constraintV = baseB.getColumn(atom.m_refAxisInB);
  hkVector4f axis;
  axis.setCross(twistRef, constraintV);
  const hkSimdFloat32 lenSqrd = axis.lengthSquared<3>();
  if (lenSqrd.isLess(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    return HK_FAILURE;
  hkSimdFloat32 sinAngle = lenSqrd.sqrt<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
  hkSimdFloat32 cosAngle = twistRef.dot<3>(constraintV);
  hkSimdFloat32 angle;
  angle.m_real = coneAtan2(sinAngle.m_real, cosAngle.m_real);
  hkVector4fComparison angleMode;
  angleMode.set(atom.m_angleMeasurementMode
                    ? hkVector4ComparisonMask::MASK_XYZW
                    : hkVector4ComparisonMask::MASK_NONE);
  angle.setSelect(angleMode,
                  hkSimdFloat32::getConstant<HK_QUADREAL_PI_HALF>() - angle,
                  angle);
  hkSimdFloat32 flipAxis;
  flipAxis.setFlipSign(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(),
                       angleMode);
  ali.tau = in.m_tau * atom.m_angularLimitsTauFactor;
  hkSimdFloat32 inv = lenSqrd.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
  hkVector4f unit;
  unit.setMul(axis, inv);
  ali.axis.setMul(unit, flipAxis);
  angle.store<1>(&ali.angle);
  ali.minAngle = atom.m_minAngle;
  ali.maxAngle = atom.m_maxAngle;
  return HK_SUCCESS;
}

namespace NpJacobianBuilder {
// src: PC_PDB_2019 0x1419d9850
hkResult buildJacobianFromStabilizedConeLimitAtom(
    const hkpConeLimitConstraintAtom &atom, const hkpConstraintQueryIn &in,
    const hkRotationf &baseA, const hkRotationf &baseB, hkp1dAngularLimitInfo &ali,
    hkpConstraintQueryOut *out) {
  hkResult result =
      buildJacobianFromConeLimitAtom(atom, in, baseA, baseB, ali, out);
  if (result == HK_SUCCESS && atom.m_memOffsetToAngleOffset > 1) {
    hkpSolverResults *runtime = out->m_constraintRuntime;
    float *solverData = reinterpret_cast<float *>(runtime);
    float &offset = *hkAddByteOffset(solverData,
                                     atom.m_memOffsetToAngleOffset);
    float coneAngleOffset = offset;
    const float measuredAngle = ali.angle;
    float angle = measuredAngle - coneAngleOffset;
    const float solverAngle = runtime->internalSolverData;
    const float estimatedAngle = -solverAngle;
    const float secondOrderError = estimatedAngle - angle;
    const float halfStep = in.m_frameDeltaTime * 0.5f;
    const float maxDiff = hkMath::max2(coneAngleOffset * 0.05f, halfStep);
    coneAngleOffset -= maxDiff;
    angle += maxDiff;
    const float limit = (2.0f * maxDiff + halfStep) * 0.5f;
    if (-secondOrderError > limit &&
        estimatedAngle != 0.0f) {
      coneAngleOffset -= secondOrderError;
      angle += secondOrderError;
    }
    const float epsilon = 1.1920928955078125e-7f;
    const float adjusted = coneAngleOffset;
    offset = _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&adjusted), _mm_load_ss(&epsilon)));
    ali.angle = angle;
  }
  return result;
}
} // namespace NpJacobianBuilder
