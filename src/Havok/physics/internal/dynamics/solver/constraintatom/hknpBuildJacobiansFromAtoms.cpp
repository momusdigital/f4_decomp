// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpBuildJacobiansFromAtoms in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <float.h>
#include "shared/hkpSolverResults.h"
#include "types/hkpConstraintAtom.h"
#include "types/hkpLinFrictionConstraintAtom.h"
#include "types/hkpJacobianSchema.h"
#include "types/hkpLinSoftConstraintAtom.h"
#include "types/hkpAngConstraintAtom.h"

// @f4 0x1419d2900  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:490
namespace ns_hkMath_quadAtan_hknpBuildJacobiansFromAtoms {
// hkMath::quadAtan
// src: PC_PDB_2019 0x1419d2900
typedef int hkInt32;
extern const __m128 hkMath_hkSse_signMask; // hkMath::hkSse_signMask
extern const __m128 hkMath_hkSse_piOver2; // hkMath::hkSse_piOver2
extern const __m128 hkMath_hkSse_floatOne; // hkMath::hkSse_floatOne
extern const __m128 hkMath_hkSse_floatTwo; // hkMath::hkSse_floatTwo
extern const __m128 a1_hknpBuildJacobiansFromAtoms; // a1
extern const __m128 a0_hknpBuildJacobiansFromAtoms; // a0
extern const __m128 b1_hknpBuildJacobiansFromAtoms; // b1
extern const __m128 b0_hknpBuildJacobiansFromAtoms; // b0
extern const __m128 d1_hknpBuildJacobiansFromAtoms; // d1
extern const __m128 d0_hknpBuildJacobiansFromAtoms; // d0
extern const __m128 e1_hknpBuildJacobiansFromAtoms; // e1
extern const __m128 e0_hknpBuildJacobiansFromAtoms; // e0
namespace hkMath
{

    __forceinline __m128 quadReciprocal(const __m128& r)
    {
        const __m128 rb = _mm_rcp_ps(r);
        const __m128 rbr = _mm_mul_ps(r, rb);
        const __m128 d = _mm_sub_ps(hkMath_hkSse_floatTwo, rbr);
        return _mm_mul_ps(rb, d);
    }

}
    __m128 hkMath_quadAtan_hknpBuildJacobiansFromAtoms(const __m128& inX)
    {

        __m128 x = inX;
        __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, x);
        __m128 xabs = _mm_andnot_ps(hkMath_hkSse_signMask, x);
        __m128 inv_x = hkMath::quadReciprocal(x);
        inv_x = _mm_xor_ps(inv_x, hkMath_hkSse_signMask);
        __m128 select = _mm_cmpgt_ps(xabs, hkMath_hkSse_floatOne);
        sign = _mm_or_ps(sign, hkMath_hkSse_piOver2);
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
}   // namespace ns_hkMath_quadAtan_hknpBuildJacobiansFromAtoms

// @f4 0x1419d29d0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:559
namespace ns_hkMath_quadAtan2_hknpBuildJacobiansFromAtoms {
extern "C" {
extern const __declspec(align(16)) int hkMath_hkSse_signMask[4];
extern const __declspec(align(16)) int hkMath_hkSse_pi[4];
extern const __declspec(align(16)) int hkMath_hkSse_piOver2[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatOne[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatTwo[4];
extern const __declspec(align(16)) int a1_hknpBuildJacobiansFromAtoms[4];
extern const __declspec(align(16)) int a0_hknpBuildJacobiansFromAtoms[4];
extern const __declspec(align(16)) int b1_hknpBuildJacobiansFromAtoms[4];
extern const __declspec(align(16)) int b0_hknpBuildJacobiansFromAtoms[4];
extern const __declspec(align(16)) int d1_hknpBuildJacobiansFromAtoms[4];
extern const __declspec(align(16)) int d0_hknpBuildJacobiansFromAtoms[4];
extern const __declspec(align(16)) int e1_hknpBuildJacobiansFromAtoms[4];
extern const __declspec(align(16)) int e0_hknpBuildJacobiansFromAtoms[4];
}

static __forceinline __m128 quadAtan(const __m128& inX)
{
    const __m128 signMask = *reinterpret_cast<const __m128*>(hkMath_hkSse_signMask);
    const __m128 one = *reinterpret_cast<const __m128*>(hkMath_hkSse_floatOne);
    const __m128 two = *reinterpret_cast<const __m128*>(hkMath_hkSse_floatTwo);
    const __m128 piOver2 = *reinterpret_cast<const __m128*>(hkMath_hkSse_piOver2);
    const __m128 a1 = *reinterpret_cast<const __m128*>(a1_hknpBuildJacobiansFromAtoms);
    const __m128 a0 = *reinterpret_cast<const __m128*>(a0_hknpBuildJacobiansFromAtoms);
    const __m128 b1 = *reinterpret_cast<const __m128*>(b1_hknpBuildJacobiansFromAtoms);
    const __m128 b0 = *reinterpret_cast<const __m128*>(b0_hknpBuildJacobiansFromAtoms);
    const __m128 d1 = *reinterpret_cast<const __m128*>(d1_hknpBuildJacobiansFromAtoms);
    const __m128 d0 = *reinterpret_cast<const __m128*>(d0_hknpBuildJacobiansFromAtoms);
    const __m128 e1 = *reinterpret_cast<const __m128*>(e1_hknpBuildJacobiansFromAtoms);
    const __m128 e0 = *reinterpret_cast<const __m128*>(e0_hknpBuildJacobiansFromAtoms);

    __m128 x = inX;
    __m128 sign = _mm_and_ps(signMask, x);
    __m128 xabs = _mm_andnot_ps(signMask, x);
    __m128 inv_x = _mm_rcp_ps(x);
    inv_x = _mm_mul_ps(inv_x, _mm_sub_ps(two, _mm_mul_ps(x, inv_x)));
    inv_x = _mm_xor_ps(inv_x, signMask);
    __m128 select = _mm_cmpgt_ps(xabs, one);
    sign = _mm_or_ps(sign, piOver2);
    __m128 bias = _mm_and_ps(sign, select);
    x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));
    __m128 z = _mm_mul_ps(x, x);
    __m128 zm = _mm_mul_ps(z, x);
    bias = _mm_add_ps(bias, x);
    __m128 y = _mm_add_ps(_mm_mul_ps(z, a1), a0);
    __m128 z0 = _mm_add_ps(z, b1);
    __m128 z1 = _mm_add_ps(z, d1);
    __m128 z2 = _mm_add_ps(z, e1);
    __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), b0);
    __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), d0);
    __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), e0);
    y = _mm_mul_ps(zm, y);
    y0 = _mm_mul_ps(y1, y0);
    y2 = _mm_mul_ps(y, y2);
    y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);
    return y0;
}

namespace hkMath {

// src: PC_PDB_2019 0x1419d29d0
__m128 __cdecl quadAtan2(const __m128& y, const __m128& x)
{
    const __m128 signMask = *reinterpret_cast<const __m128*>(hkMath_hkSse_signMask);
    const __m128 pi = *reinterpret_cast<const __m128*>(hkMath_hkSse_pi);
    const __m128 piOver2 = *reinterpret_cast<const __m128*>(hkMath_hkSse_piOver2);
    __m128 xIsZero = _mm_cmpeq_ps(x, _mm_setzero_ps());
    __m128 yIsZero = _mm_cmpeq_ps(y, _mm_setzero_ps());
    __m128 xIsNeg = _mm_cmplt_ps(x, _mm_setzero_ps());
    __m128 ySign = _mm_and_ps(signMask, y);
    __m128 ratio = _mm_div_ps(y, x);
    __m128 z = quadAtan(ratio);
    z = _mm_andnot_ps(_mm_or_ps(xIsZero, yIsZero), z);
    __m128 wx = _mm_and_ps(xIsNeg, pi);
    wx = _mm_xor_ps(wx, ySign);
    __m128 wy = _mm_xor_ps(piOver2, ySign);
    wy = _mm_andnot_ps(yIsZero, wy);
    __m128 w = _mm_or_ps(_mm_and_ps(xIsZero, wy), _mm_andnot_ps(xIsZero, wx));
    return _mm_add_ps(w, z);
}

}
}   // namespace ns_hkMath_quadAtan2_hknpBuildJacobiansFromAtoms

// @f4 0x1419d7a30  Havok/physics/internal/dynamics/solver/constraintatom/hknpBuildJacobiansFromAtoms.cpp:37
// Same code as 0x140043a30 (matched). Original name unknown.

void hknpBeginConstraints()
{
}

// @f4 0x1419d7ba0  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:193
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NpJacobianBuilder_buildJacobianFromStiffSpringAtom {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkpVelocityAccumulator {
  hkUint8 m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;
};

struct hknpVelocityAccumulator : hkpVelocityAccumulator {
  hkQuaternionf m_coreQworld;
};

struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps, m_invNumStepsTimesMicroSteps;
  hkPadSpu<float> m_maxConstraintViolationSqrd, m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};

struct hkpConstraintQueryIn : hkpConstraintQueryStepInfo {
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau;
};

class hkpJacobianSchema;
struct hkpConstraintQueryOut {
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
};

struct hkpConstraintAtom {
  hkUint16 m_type;
};

struct hkpStiffSpringConstraintAtom : hkpConstraintAtom {
  float m_length, m_maxLength;
};

struct hkpStableStiffSpringSchema {
  hkVector4f m_data0, m_armVecA, m_armVecB;

  __forceinline void setArms(const hkVector4f &vArmA, const hkVector4f &vArmB) {
    const hkVector4f axis = hkVector4f::getConstant<HK_QUADREAL_1000>();
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    const hkSimdFloat32 armLenA = vArmA.length<3>();
    const hkSimdFloat32 armLenB = vArmB.length<3>();
    const hkVector4fComparison cmpA = armLenA.greater(eps);
    const hkVector4fComparison cmpB = armLenB.greater(eps);
    hkSimdFloat32 invArmLenA;
    invArmLenA.setReciprocal(armLenA);
    hkSimdFloat32 invArmLenB;
    invArmLenB.setReciprocal(armLenB);
    hkVector4f dA;
    dA.setMul(vArmA, invArmLenA);
    hkVector4f dB;
    dB.setMul(vArmB, invArmLenB);
    dA.setSelect(cmpA, dA, axis);
    dB.setSelect(cmpB, dB, axis);
    m_armVecA.setXYZ_W(dA, armLenA);
    m_armVecB.setXYZ_W(dB, armLenB);
  }
};

class hknpStableStiffSpringSchema : public hkpStableStiffSpringSchema {
public:
  hkVector4f m_comAinWorld;
  hkQuaternionf m_coreQworldA;
  hkVector4f m_comBinWorld;
  hkQuaternionf m_coreQworldB;
};

namespace NpJacobianBuilder {
// src: PC_PDB_2019 0x1419d7ba0
void buildJacobianFromStiffSpringAtom(
    const hkpStiffSpringConstraintAtom &atom, const hkpConstraintQueryIn &in,
    const hkTransformf &baseA, const hkTransformf &baseB,
    const hkVector4f &vLocalArmA, const hkVector4f &vLocalArmB,
    float maxAngularImpulse, float maxLinearImpulse,
    hkpConstraintQueryOut &out) {
  // The new schema occupies its own slot in the output stream.
  hknpStableStiffSpringSchema *__restrict schema =
      reinterpret_cast<hknpStableStiffSpringSchema *>(out.m_jacobianSchemas.val());
  schema->setArms(vLocalArmA, vLocalArmB);

  const hknpVelocityAccumulator *velA = static_cast<const hknpVelocityAccumulator *>(in.m_bodyA.val());
  const hknpVelocityAccumulator *velB = static_cast<const hknpVelocityAccumulator *>(in.m_bodyB.val());
  schema->m_comAinWorld = velA->m_scratch3;
  schema->m_comBinWorld = velB->m_scratch3;
  schema->m_coreQworldA = velA->m_coreQworld;
  schema->m_coreQworldB = velB->m_coreQworld;
  schema->m_comAinWorld(3) = in.m_virtMassFactor;

  hkSimdFloat32 erp = hkSimdFloat32::fromFloat(in.m_subStepInvDeltaTime.val()) *
                      hkSimdFloat32::fromFloat(in.m_tau.val());
  schema->m_data0.setW(erp);
  const hkSimdFloat32 maxLength = hkSimdFloat32::fromFloat(atom.m_maxLength);
  schema->m_data0.setComponent<1>(hkSimdFloat32::fromFloat(atom.m_length));
  schema->m_data0.setComponent<2>(maxLength);

  // Bias the header before packing the stiff spring type into its low byte.
  schema->m_data0(0) += FLT_EPSILON;
  *reinterpret_cast<unsigned char *>(&schema->m_data0) = 0x13;
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(schema + 1);
}
} // namespace NpJacobianBuilder
}   // namespace ns_NpJacobianBuilder_buildJacobianFromStiffSpringAtom
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419d7e70  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:241
struct Vector4 {
	__m128 m_quad;
};

struct Matrix3 {
	Vector4 m_col0;
	Vector4 m_col1;
	Vector4 m_col2;
};

struct Transform {
	Matrix3 m_rotation;
	Vector4 m_translation;
};

static __forceinline void SetRotatedDir(Vector4& arOut, const Matrix3& arM, const Vector4& arB)
{
	const __m128 b1 = _mm_shuffle_ps(arB.m_quad, arB.m_quad, 0x55);
	const __m128 b0 = _mm_shuffle_ps(arB.m_quad, arB.m_quad, 0x00);
	const __m128 b2 = _mm_shuffle_ps(arB.m_quad, arB.m_quad, 0xaa);
	const __m128 r1 = _mm_mul_ps(b1, arM.m_col1.m_quad);
	const __m128 r0 = _mm_mul_ps(b0, arM.m_col0.m_quad);
	const __m128 r2 = _mm_mul_ps(b2, arM.m_col2.m_quad);
	arOut.m_quad = _mm_add_ps(_mm_add_ps(r1, r0), r2);
}

static __forceinline void RotatePoints(const Matrix3& arM, const Vector4* __restrict apIn, int aiNum, Vector4* __restrict apOut)
{
	Matrix3 m = arM;
	for (int i = aiNum - 1; i >= 0; i--)
		SetRotatedDir(apOut[i], m, apIn[i]);
}

static __forceinline void SetMul(Transform& arOut, const Transform& arA, const Transform& arB)
{
	RotatePoints(arA.m_rotation, &arB.m_rotation.m_col0, 4, &arOut.m_rotation.m_col0);
	arOut.m_translation.m_quad = _mm_add_ps(arA.m_translation.m_quad, arOut.m_translation.m_quad);
}

struct ConstraintAtom {
	void* unk00[8];
	const Transform* pTransformA;
	const Transform* pTransformB;
};

class JacobianBuilder {
public:
	void* unk00;
	void* unk08;
	Transform localA;
	Transform localB;

	void NpJacobianBuilder_setLocalTransformsFromAtom(const ConstraintAtom* apAtom, Transform& arOutA, Transform& arOutB);
};

void JacobianBuilder::NpJacobianBuilder_setLocalTransformsFromAtom(const ConstraintAtom* apAtom, Transform& arOutA, Transform& arOutB)
{
	SetMul(arOutA, *apAtom->pTransformA, localA);
	SetMul(arOutB, *apAtom->pTransformB, localB);
}

// @f4 0x1419d80a0  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:262
namespace ns_NpJacobianBuilder_buildJacobianFromLinAtom {
struct hkpConstraintQueryIn
{
    uint8_t pad00[2];
    uint8_t selector;
};

struct NpMatrix
{
    __m128 col[3];
    __m128 translation;
};

class hkpLinConstraintAtom
{
public:
    static void buildJacobianFromLinAtom(const hkpConstraintQueryIn* atom, const void* in,
        const NpMatrix* baseA, const NpMatrix* baseB, void* out);
};

extern "C" void hk1dLinearBilateralConstraintBuildJacobian(void* bp, const void* in, void* out);

// src: PC_PDB_2019 0x1419d80a0
void hkpLinConstraintAtom::buildJacobianFromLinAtom(const hkpConstraintQueryIn* atom, const void* in,
    const NpMatrix* baseA, const NpMatrix* baseB, void* out)
{
    __m128 bp[3];
    bp[0] = baseA->translation;
    bp[1] = baseB->translation;
    bp[2] = baseB->col[atom->selector];
    hk1dLinearBilateralConstraintBuildJacobian(bp, in, out);
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromLinAtom

// @f4 0x1419d80f0  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:272
namespace ns_NpJacobianBuilder_buildJacobianFromLinSoftAtom {
struct hkTransformf {
    __m128 entries[4];
};


struct CallData {
    __m128 first;
    __m128 second;
    __m128 third;
    float unk30;
    float unk34;
};

void hk1dLinearBilateralConstraintUserTauBuildJacobian(CallData* data, void* arg2, void* arg5, const hkTransformf* transforms);

void NpJacobianBuilder_buildJacobianFromLinSoftAtom(const hkpLinSoftConstraintAtom& atom, void* in, const hkTransformf& baseA, const hkTransformf& baseB, void* out)
{
    CallData bp;
    bp.first = baseA.entries[3];
    bp.second = baseB.entries[3];
    bp.third = baseB.entries[atom.m_axisIndex];
    bp.unk30 = atom.m_tau;
    bp.unk34 = atom.m_damping;
    hk1dLinearBilateralConstraintUserTauBuildJacobian(&bp, in, out, &baseB);
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromLinSoftAtom

// @f4 0x1419d8150  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:294
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatTwo

// src: reasoned names from the stabilization limits and solver input.
struct NpSetupStabilizationAtom
{
    hkUint16 m_type;
    hkUint8 m_enabled;
    hkFloat32 m_maxLinearImpulse;
    hkFloat32 m_maxAngularImpulse;
    hkFloat32 m_maxAngle;
};

struct NpSolverBody
{
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity;
    hkVector4 m_centerOfMass;
    hkVector4 m_inverseInertia;
    hkTransform m_coreFromWorld;

    const hkRotation& getCoreFromWorldMatrix() const { return m_coreFromWorld.getRotation(); }
};

struct NpStabilizationInput
{
    hkFloat32 m_deltaTime;
    hkFloat32 m_substepDeltaTime;
    hkFloat32 m_invH;
    hkFloat32 m_invSubstepDeltaTime;
    hkVector4 m_virtualMassFactor;
    hkVector4 m_impulseFactor;
    const NpSolverBody* m_bodyA;
    const NpSolverBody* m_bodyB;
};

class hkpSetupStabilizationAtom
{
public:
    static void setupStabilizationFromAtom(const NpSetupStabilizationAtom& atom, const NpStabilizationInput& in,
                                           const hkTransform& baseA, const hkTransform& baseB,
                                           hkVector4& vLocalArmA, hkVector4& vLocalArmB,
                                           hkSimdReal& maxAngularImpulse, hkSimdReal& maxLinearImpulse, void* noOut);
};

// src: PC_PDB_2019 0x1419d8150
void hkpSetupStabilizationAtom::setupStabilizationFromAtom(const NpSetupStabilizationAtom& atom, const NpStabilizationInput& in,
                                                  const hkTransform& baseA, const hkTransform& baseB,
                                                  hkVector4& vLocalArmA, hkVector4& vLocalArmB,
                                                  hkSimdReal& maxAngularImpulse, hkSimdReal& maxLinearImpulse, void*)
{
    const hkTransform& coreFromWorldA = in.m_bodyA->m_coreFromWorld;
    const hkTransform& coreFromWorldB = in.m_bodyB->m_coreFromWorld;
    hkVector4 vArmA;
    hkVector4 vArmB;
    vArmA.setSub(baseA.getTranslation(), coreFromWorldA.getTranslation());
    vArmB.setSub(baseB.getTranslation(), coreFromWorldB.getTranslation());
    vLocalArmA._setRotatedDir(coreFromWorldA.getRotation(), vArmA);
    vLocalArmB._setRotatedDir(coreFromWorldB.getRotation(), vArmB);

    const hkVector4& invInertiaA = in.m_bodyA->m_inverseInertia;
    const hkVector4& invInertiaB = in.m_bodyB->m_inverseInertia;
    const hkSimdReal maxInvInertiaA = invInertiaA.horizontalMax<3>();
    const hkSimdReal maxInvInertiaB = invInertiaB.horizontalMax<3>();
    hkSimdReal maxInvInertiaAB;
    maxInvInertiaAB.setMax(maxInvInertiaA, maxInvInertiaB);

    const hkSimdReal invArmTimesInertiaA = vLocalArmA.lengthInverse<3>() * maxInvInertiaA;
    const hkSimdReal invArmTimesInertiaB = vLocalArmB.lengthInverse<3>() * maxInvInertiaB;
    hkSimdReal maxInvArmTimesInertia;
    maxInvArmTimesInertia.setMax(invArmTimesInertiaA, invArmTimesInertiaB);

    const hkSimdReal minimumInvInertia = hkSimdReal::getConstant<HK_QUADREAL_EPS>();
    maxInvInertiaAB.setMax(maxInvInertiaAB, minimumInvInertia);
    maxInvArmTimesInertia.setMax(maxInvArmTimesInertia, minimumInvInertia);

    const hkSimdReal invH = hkSimdReal::fromFloat(in.m_invH);
    const hkSimdReal maxAngle = hkSimdReal::fromFloat(atom.m_maxAngle);
    const hkSimdReal maxOmega = maxAngle * invH;
    maxAngularImpulse.setMin(maxOmega / maxInvInertiaAB, hkSimdReal::fromFloat(atom.m_maxAngularImpulse));
    maxLinearImpulse.setMin(maxOmega / maxInvArmTimesInertia, hkSimdReal::fromFloat(atom.m_maxLinearImpulse));
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419d8780  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:436
struct Input {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t index;
    uint8_t unk03;
    float unk04;
    float unk08;
};

struct Local {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    float unk30;
    float unk34;
};

void hk1dLinearLimitBuildJacobian(Local* local, void* context, void* result, __m128* vectors);

void NpJacobianBuilder_buildJacobianFromLinLimitAtom(Input* input, void* context, __m128* first, __m128* vectors, void* result)
{
    Local local;
    local.unk00 = first[3];
    local.unk10 = vectors[3];
    local.unk30 = input->unk04;
    local.unk34 = input->unk08;
    local.unk20 = vectors[input->index];
    hk1dLinearLimitBuildJacobian(&local, context, result, vectors);
}

// @f4 0x1419d87e0  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:457
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NpJacobianBuilder_buildJacobianFrom2dAngAtom {
// src: PC_PDB_2019 0x1419d87e0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern const unsigned char modulo3Table[]; // perp-zero-axis table

struct hkp2dAngConstraintAtom { unsigned char m_info[4]; };
struct hkpConstraintQueryIn { unsigned char m_info[1]; };
struct hkpConstraintQueryOut { unsigned char m_info[1]; };

struct hkp1dAngularBilateralConstraintInfo {
    hkVector4f m_atom0;
    hkVector4f m_atom1;
    hkVector4f m_atom2;
};

extern "C" void hk1dAngularBilateralConstraintBuildJacobian(hkp1dAngularBilateralConstraintInfo&, const hkpConstraintQueryIn&, const hkpConstraintQueryOut&);

struct NpJacobianBuilder { static void buildJacobianFrom2dAngAtom(const hkp2dAngConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out); };
void NpJacobianBuilder::buildJacobianFrom2dAngAtom(const hkp2dAngConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
{
	hkp1dAngularBilateralConstraintInfo bp;
	int perpZeroAxisB1 = modulo3Table[atom.m_info[2] + 1];
	int perpZeroAxisB2 = modulo3Table[atom.m_info[2] + 2];
	bp.m_atom0 = baseA.getColumn(atom.m_info[2]);
	bp.m_atom2 = *((const hkVector4f*)((const unsigned char*)&baseB + perpZeroAxisB1));
	bp.m_atom1 = *((const hkVector4f*)((const unsigned char*)&baseB + perpZeroAxisB2));
	hk1dAngularBilateralConstraintBuildJacobian(bp, in, out);
	bp.m_atom2 = *((const hkVector4f*)((const unsigned char*)&baseB + perpZeroAxisB2));
	hkVector4f tempneg;
	const hkVector4f& srcv = *((const hkVector4f*)((const unsigned char*)&baseB + perpZeroAxisB1));
	tempneg.setNeg<4>(srcv);
	bp.m_atom1 = tempneg;
	hk1dAngularBilateralConstraintBuildJacobian(bp, in, out);
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFrom2dAngAtom
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419d8890  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:488
namespace ns_NpJacobianBuilder_buildJacobianFromAngAtom {
extern uint8_t modulo3Table[];

struct BlendVector
{
    __m128 value;
};

struct BlendItem
{
    BlendVector first;
    BlendVector second;
    BlendVector third;
};


void hk1dAngularBilateralConstraintBuildJacobian(BlendItem* item, void* context, void* output);

void NpJacobianBuilder_buildJacobianFromAngAtom(const hkpAngConstraintAtom& atom, void* in,
                   const uint8_t* baseA, const uint8_t* baseB,
                   void* out)
{
    uint8_t mode = atom.m_numConstrainedAxes;
    BlendItem bp;

    if (mode != 2)
    {
        int32_t i = atom.m_firstConstrainedAxis;
        for (; i < atom.m_numConstrainedAxes + atom.m_firstConstrainedAxis; ++i)
        {
            uint8_t t0 = modulo3Table[i];
            uint8_t t1 = modulo3Table[i + 1];
            uint8_t t2 = modulo3Table[i + 2];

            bp.second.value = *reinterpret_cast<const __m128*>(baseA + t0);
            bp.first.value = *reinterpret_cast<const __m128*>(baseA + t1);
            bp.third.value = *reinterpret_cast<const __m128*>(baseB + t2);
            hk1dAngularBilateralConstraintBuildJacobian(&bp, in, out);
        }
    }
    else
    {
        uint8_t m_firstConstrainedAxis = atom.m_firstConstrainedAxis;
        uint8_t packed = modulo3Table[m_firstConstrainedAxis + 2];
        uint8_t i = packed >> 4;
        uint8_t i1 = modulo3Table[i + 1];
        uint8_t i2 = modulo3Table[i + 2];

        const BlendVector* vectors =
            reinterpret_cast<const BlendVector*>(baseA);

        (&bp.first.value)[0] = vectors[i].value;
        (&bp.third.value)[0] = *reinterpret_cast<const __m128*>(baseB + i1);
        (&bp.second.value)[0] = *reinterpret_cast<const __m128*>(baseB + i2);
        hk1dAngularBilateralConstraintBuildJacobian(&bp, in, out);

        (&bp.third.value)[0] = *reinterpret_cast<const __m128*>(baseB + i2);
        __m128 zero = _mm_setzero_ps();
        __m128i signBits = _mm_insert_epi16(_mm_castps_si128(zero), 0x8000, 1);
        __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(signBits, 0));
        (&bp.second.value)[0] = _mm_xor_ps(mask, *reinterpret_cast<const __m128*>(baseB + i1));
        hk1dAngularBilateralConstraintBuildJacobian(&bp, in, out);
    }
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromAngAtom

// @f4 0x1419d8a00  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:521
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NpJacobianBuilder_buildJacobianFrom3dAngularAtom {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkp3dAngConstraintAtom
{
    hkUint16 m_type;                         // 0x00
};

struct hknpSolverVelocityInfo
{
    hkUint64 unk00;                          // 0x00
    hkVector4f unk10;                        // 0x10
    hkVector4f unk20;                        // 0x20
    hkVector4f unk30;                        // 0x30
    hkRotationf m_coreFromWorld;             // 0x40
    hkVector4f m_angularVelocity;            // 0x70
    hkVector4f m_invInertia;                 // 0x80

    const hkRotationf& getCoreFromWorldMatrix() const { return m_coreFromWorld; }
};

struct NpJacobianBuildInput
{
    hkUint64 unk00;                          // 0x00
    hkPadSpu<hkFloat32> m_invDt;             // 0x08
    hkFloat32 unk0c;                         // 0x0c
    hkUint64 unk10;                          // 0x10
    hkUint64 unk18;                          // 0x18
    hkUint32 unk20;                          // 0x20
    hkUint32 m_velocityIds;                  // 0x24
    hkUint64 unk28;                          // 0x28
    const hknpSolverVelocityInfo* m_velA;    // 0x30
    const hknpSolverVelocityInfo* m_velB;    // 0x38
    hkUint64 unk40;                          // 0x40
    hkUint64 unk48;                          // 0x48
    hkPadSpu<hkFloat32> m_erp;               // 0x50
};

struct NpJacobianHeader
{
    union
    {
        hkFloat32 m_value;                   // 0x00
        hkUint8 m_type;                      // 0x00
    };
};

struct NpStableAngularSchema3d
{
    hkVector4f m_data;                       // 0x00
    hkQuaternionf m_pivotA;                  // 0x10
    hkQuaternionf m_pivotB;                  // 0x20
    hkVector4f m_angVelA;                    // 0x30
    hkVector4f m_angVelB;                    // 0x40
    hkVector4f m_invInertiaA;                // 0x50
    hkVector4f m_invInertiaB;                // 0x60
};

struct NpJacobianWriter
{
    NpStableAngularSchema3d* m_schema;       // 0x00
};

struct NpJacobianBuilder
{
    static void buildJacobianFrom3dAngularAtom(const hkp3dAngConstraintAtom& atom, const NpJacobianBuildInput& in,
                                               const hkRotationf& baseA, const hkRotationf& baseB,
                                               hkVector4fParameter vLocalArmA, hkVector4fParameter vLocalArmB,
                                               hkSimdFloat32Parameter maxAngularImpulse,
                                               hkSimdFloat32Parameter maxLinearImpulse, NpJacobianWriter& out);
};

static __forceinline void setData(NpStableAngularSchema3d* schema, hkSimdFloat32Parameter tau,
                                  hkSimdFloat32Parameter maxImpulse)
{
    hkVector4f data;
    data.m_quad = _mm_movelh_ps(_mm_unpacklo_ps(hkVector4f::getZero().m_quad, tau.m_real),
                                _mm_unpacklo_ps(maxImpulse.m_real, hkVector4f::getZero().m_quad));
    schema->m_data = data;
}

// Q14: stand-in copy of the SDK's rotation-to-quaternion conversion with the trace summed from the second diagonal
// element first; the SDK form allocates the first two diagonal loads in swapped registers for the first quaternion
static __forceinline void setFromRotationSwapped(const hkRotationf& r, hkVector4f& vec)
{
    const hkFloat32 trace = r(1,1) + r(0,0) + r(2,2);
    const hkFloat32 half = hkFloat32(0.5f);
    __declspec(align(16)) hkFloat32 v[4];
    if( trace > hkFloat32(0) )
    {
        hkFloat32 s = hkMath::sqrt( trace + hkFloat32(1) );
        hkFloat32 t = half / s;
        v[0] = (r(2,1)-r(1,2)) * t;
        v[1] = (r(0,2)-r(2,0)) * t;
        v[2] = (r(1,0)-r(0,1)) * t;
        v[3] = half * s;
    }
    else
    {
        const int next[] = {1,2,0};
        int i=0;
        if(r(1,1) > r(0,0)) i=1;
        if(r(2,2) > r(i,i)) i=2;
        int j = next[i];
        int k = next[j];
        hkFloat32 s = hkMath::sqrt(r(i,i) - (r(j,j)+r(k,k)) + hkFloat32(1));
        hkFloat32 t = half / s;
        v[i] = half * s;
        v[3] = (r(k,j)-r(j,k)) * t;
        v[j] = (r(j,i)+r(i,j)) * t;
        v[k] = (r(k,i)+r(i,k)) * t;
    }
    vec.load<4>(v);
}

// src: PC_PDB_2019 0x1419d8a00
void NpJacobianBuilder::buildJacobianFrom3dAngularAtom(const hkp3dAngConstraintAtom& atom, const NpJacobianBuildInput& in,
                                                       const hkRotationf& baseA, const hkRotationf& baseB,
                                                       hkVector4fParameter vLocalArmA, hkVector4fParameter vLocalArmB,
                                                       hkSimdFloat32Parameter maxAngularImpulse,
                                                       hkSimdFloat32Parameter maxLinearImpulse, NpJacobianWriter& out)
{
    const hknpSolverVelocityInfo* velA = in.m_velA;
    const hknpSolverVelocityInfo* velB = in.m_velB;
    // Q14: restrict-qualified schema pointer
    NpStableAngularSchema3d* __restrict schema = out.m_schema;

    const hkRotationf& worldToCoreA = velA->getCoreFromWorldMatrix();
    const hkRotationf& worldToCoreB = velB->getCoreFromWorldMatrix();

    hkRotationf pivotLocalRotA; pivotLocalRotA.setMul(worldToCoreA, baseA);
    hkRotationf pivotLocalRotB; pivotLocalRotB.setMul(worldToCoreB, baseB);

    hkQuaternionf qPivA; setFromRotationSwapped(pivotLocalRotA, qPivA.m_vec); qPivA.normalize<HK_ACC_MID,HK_SQRT_IGNORE>();
    hkQuaternionf qPivB; qPivB.setAndNormalize(pivotLocalRotB);

    schema->m_pivotA = qPivA;
    schema->m_pivotB = qPivB;

    const hkSimdFloat32 invDt = hkSimdFloat32::fromFloat(in.m_invDt.val());
    const hkSimdFloat32 erp = hkSimdFloat32::fromFloat(in.m_erp.val());
    setData(schema, erp * invDt, maxAngularImpulse);
    schema->m_angVelA = velA->m_angularVelocity;
    // Q14: the velocity ids go into the w lane as a plain 32-bit store
    schema->m_angVelA.m_quad.m128_u32[3] = in.m_velocityIds;
    schema->m_angVelB = velB->m_angularVelocity;
    schema->m_invInertiaA = velA->m_invInertia;
    schema->m_invInertiaB = velB->m_invInertia;
    NpJacobianHeader* header = reinterpret_cast<NpJacobianHeader*>(schema);
    header->m_value += 1.192092896e-07f;
    out.m_schema = schema + 1;
    header->m_type = 0x21;
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFrom3dAngularAtom
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419d8e80  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:721
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NpJacobianBuilder_buildJacobianFromAngLimitAtom {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkpAngLimitConstraintAtom {
  unsigned short m_type;
  unsigned char m_isEnabled, m_limitAxis;
  float m_minAngle, m_maxAngle, m_angularLimitsTauFactor;
};
struct hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime, m_frameDeltaTime,
      m_frameInvDeltaTime, m_invNumSteps, m_invNumStepsTimesMicroSteps, m_maxConstraintViolationSqrd,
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
struct hkpSolverResults {
  float impulseApplied, internalSolverData;
};
class hkpJacobianSchema;
struct hkpConstraintQueryOut {
  hkpJacobianSchema* m_jacobianSchemas;
  hkpSolverResults *m_constraintRuntime;
};
extern const unsigned char modulo3Table[];

namespace NpJacobianBuilder {
// src: PC_PDB_2019 0x1419d8e80
hkResult buildJacobianFromAngLimitAtom(const hkpAngLimitConstraintAtom &atom,
                                       const hkpConstraintQueryIn &in, const hkRotationf &baseA,
                                       const hkRotationf &baseB, hkp1dAngularLimitInfo &ali,
                                       hkpConstraintQueryOut *out) {
  if (atom.m_isEnabled) {
    const int axis = atom.m_limitAxis;
    const int perpZeroAxis1 = modulo3Table[atom.m_limitAxis + 1];
    const int perpZeroAxis2 = modulo3Table[atom.m_limitAxis + 2];
    ali.tau = atom.m_angularLimitsTauFactor * in.m_tau;
    ali.axis = baseA.getColumn(axis);

    const hkVector4f zeroErrorAxisAinW = *hkAddByteOffsetConst(&baseA.getColumn(0), perpZeroAxis1);
    const hkVector4f negZeroErrorAxisBinW = *hkAddByteOffsetConst(&baseB.getColumn(0), perpZeroAxis2);
    const hkVector4f constraintDofInB = baseB.getColumn(axis);
    ali.minAngle = atom.m_minAngle;
    ali.maxAngle = atom.m_maxAngle;

    const hkSimdFloat32 sinAngle = zeroErrorAxisAinW.dot<3>(negZeroErrorAxisBinW);

    // Form the cross product in cyclic component order for the cosine projection.
    hkVector4f rotatedB;
    rotatedB.setPermutation<hkVectorPermutation::YZXW>(negZeroErrorAxisBinW);
    hkVector4f subtrahend;
    subtrahend.setMul(rotatedB, constraintDofInB);
    hkVector4f rotatedDof;
    rotatedDof.setPermutation<hkVectorPermutation::YZXW>(constraintDofInB);
    hkVector4f difference;
    difference.setMul(rotatedDof, negZeroErrorAxisBinW);
    difference.sub(subtrahend);
    hkVector4f cosCheck;
    cosCheck.setPermutation<hkVectorPermutation::YZXW>(difference);
    const hkSimdFloat32 cosx = cosCheck.dot<3>(zeroErrorAxisAinW);
    hkSimdFloat32 ca = hkVector4UtilImpl<float>::atan2(sinAngle, cosx);

    // Choose the equivalent angle nearest the last solver angle.
    const float la = -1.0f * out->m_constraintRuntime->internalSolverData;
    const hkSimdFloat32 lastAngle = hkSimdFloat32::fromFloat(la);
    const hkSimdFloat32 turn = hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>();
    const hkSimdFloat32 pi = hkSimdFloat32::getConstant<HK_QUADREAL_PI>();
    hkSimdFloat32 revolutions;
    hkVector4UtilImpl<float>::toRange(ca - lastAngle, pi, turn, revolutions);
    ali.angle = (ca - revolutions * turn).getReal();
    return HK_SUCCESS;
  }
  return HK_FAILURE;
}
} // namespace NpJacobianBuilder
}   // namespace ns_NpJacobianBuilder_buildJacobianFromAngLimitAtom
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419d9c80  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:1337
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NpJacobianBuilder_hkPulleyConstraintBuildJacobian {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hkpVelocityAccumulator {
  hkUint8 m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;
  __forceinline const hkRotationf &getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkRotationf *>(&m_scratch0);
  }
};
struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps,
      m_invNumStepsTimesMicroSteps;
  hkPadSpu<float> m_maxConstraintViolationSqrd, m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};
struct hkpConstraintQueryIn : hkpConstraintQueryStepInfo {
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau;
};
class hkpJacobianSchema;
struct hkpConstraintQueryOut {
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
};
class hkp2Lin2AngJacobian {
public:
  hkVector4f m_linear[2], m_angular[2];
};
struct hkpPulleyConstraintInfo {
  hkVector4f m_positionA, m_positionB, m_pulleyPivotA, m_pulleyPivotB;
  hkPadSpu<float> m_ropeLength, m_leverageOnBodyB;
};

namespace hkJacobianBuilder {
struct build2LinearAndRhsInfo {
  const hkpVelocityAccumulator *m_opaA, *m_opaB;
  hkVector4f m_positionA, m_positionB, m_direction0, m_direction1, m_pulleyPivotA, m_pulleyPivotB;
  hkReal m_ropeLength, m_leverageRatio, m_rhsFactor, m_virtMassFactor;
};

// Both axes stay in registers. Return the first row so the caller can read
// the existing header before storing all four components.
static __forceinline hkVector4f build2LinearAndRhs(const build2LinearAndRhsInfo &info,
                                                   const hkVector4f &axisA, const hkVector4f &axisB,
                                                   hkp2Lin2AngJacobian *jac) {
  hkSimdFloat32 leverageRatio = hkSimdFloat32::fromFloat(info.m_leverageRatio);
  hkVector4f direction1;
  direction1.setMul(leverageRatio, axisB);
  jac->m_linear[1] = direction1;

  hkVector4f massCenterRelative0, massCenterRelative1, cross0, cross1;
  hkVector4f angularA;
  hkVector4f angularB;
  massCenterRelative0.setSub(info.m_positionA, info.m_opaA->m_scratch3);
  massCenterRelative1.setSub(info.m_positionB, info.m_opaB->m_scratch3);
  cross0.setCross(massCenterRelative0, axisA);
  cross1.setCross(direction1, massCenterRelative1);

  hkVector4f inertiaA, inertiaB;
  angularA._setRotatedDir(info.m_opaA->getCoreFromWorldMatrix(), cross0);
  angularB._setRotatedDir(info.m_opaB->getCoreFromWorldMatrix(), cross1);
  const hkVector4f invMassesA = info.m_opaA->m_invMasses;
  const hkVector4f invMassesB = info.m_opaB->m_invMasses;
  jac->m_angular[1] = angularB;

  inertiaA.setMul(angularA, angularA);
  inertiaA.mul(invMassesA);
  inertiaB.setMul(angularB, angularB);
  inertiaB.mul(invMassesB);
  hkSimdFloat32 invMass =
      invMassesA.getComponent<3>() + invMassesB.getComponent<3>() * (leverageRatio * leverageRatio);
  inertiaB.add(inertiaA);
  invMass.add(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
  invMass.add(inertiaB.horizontalAdd<3>());
  hkSimdFloat32 mass = hkSimdFloat32::fromFloat(info.m_virtMassFactor) / invMass;
  jac->m_angular[0].setXYZ_W(angularA, mass);

  hkVector4f diff, diff2;
  diff.setSub(info.m_pulleyPivotA, info.m_positionA);
  diff2.setSub(info.m_positionB, info.m_pulleyPivotB);
  hkSimdFloat32 rhs;
  rhs.setAddMul(diff.length<3>(), leverageRatio, diff2.length<3>());
  rhs.sub(hkSimdFloat32::fromFloat(info.m_ropeLength));
  rhs.mul(hkSimdFloat32::fromFloat(info.m_rhsFactor));
  hkVector4f linear;
  linear.setXYZ_W(axisA, rhs);
  return linear;
}
} // namespace hkJacobianBuilder

namespace NpJacobianBuilder {
// src: PC_PDB_2019 0x1419d9c80
void hkPulleyConstraintBuildJacobian(const hkpPulleyConstraintInfo &pulleyInput,
                                     const hkpConstraintQueryIn &in, hkpConstraintQueryOut &out) {
  hkJacobianBuilder::build2LinearAndRhsInfo info;
  const hkpVelocityAccumulator *accuA = in.m_bodyA;
  const hkpVelocityAccumulator *accuB = in.m_bodyB;
  // The output stream owns this slot independently of the two bodies.
  hkp2Lin2AngJacobian *__restrict psc =
      reinterpret_cast<hkp2Lin2AngJacobian *>(out.m_jacobianSchemas.val());

  hkVector4f axisA;
  hkVector4f axisB;
  axisA.setSub(pulleyInput.m_pulleyPivotA, pulleyInput.m_positionA);
  axisB.setSub(pulleyInput.m_positionB, pulleyInput.m_pulleyPivotB);
  if (axisA.lengthSquared<3>() > hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())
    axisA.normalize<3>();
  else
    axisA = hkVector4f::getConstant<HK_QUADREAL_1000>();
  if (axisB.lengthSquared<3>() > hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())
    axisB.normalize<3>();
  else
    axisB.setNeg<1>(hkVector4f::getConstant<HK_QUADREAL_1000>());

  info.m_opaA = accuA;
  info.m_opaB = accuB;
  info.m_positionA = pulleyInput.m_positionA;
  info.m_positionB = pulleyInput.m_positionB;
  info.m_pulleyPivotA = pulleyInput.m_pulleyPivotA;
  info.m_pulleyPivotB = pulleyInput.m_pulleyPivotB;
  info.m_ropeLength = pulleyInput.m_ropeLength;
  info.m_leverageRatio = pulleyInput.m_leverageOnBodyB;
  info.m_rhsFactor = in.m_subStepInvDeltaTime;
  info.m_virtMassFactor = in.m_virtMassFactor;

  hkVector4f linear = hkJacobianBuilder::build2LinearAndRhs(info, axisA, axisB, psc);
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(psc + 1);

  // The schema type occupies the low byte of the biased header.
  const float header = psc->m_linear[0](0);
  linear.store<4>(&psc->m_linear[0](0));
  psc->m_linear[0](0) = header + FLT_EPSILON;
  *reinterpret_cast<hkUint8 *>(psc) = 0x0b;
}
} // namespace NpJacobianBuilder
}   // namespace ns_NpJacobianBuilder_hkPulleyConstraintBuildJacobian
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419da060  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:1387
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NpJacobianBuilder_buildJacobianFromPulleyAtom {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkpVelocityAccumulator {
  hkUint8 m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;
  __forceinline const hkRotationf &getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkRotationf *>(&m_scratch0);
  }
};
struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps, m_invNumStepsTimesMicroSteps;
  hkPadSpu<float> m_maxConstraintViolationSqrd, m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};
struct hkpConstraintQueryIn : hkpConstraintQueryStepInfo {
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau;
};
struct hkpConstraintQueryOut {
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
};
struct hkpPulleyConstraintAtom : hkpConstraintAtom {
  hkVector4f m_fixedPivotAinWorld, m_fixedPivotBinWorld;
  hkReal m_ropeLength, m_leverageOnBodyB;
};
class hkp2Lin2AngJacobian {
public:
  hkVector4f m_linear[2], m_angular[2];
};
struct hkpPulleyConstraintInfo {
  hkVector4f m_positionA, m_positionB, m_pulleyPivotA, m_pulleyPivotB;
  hkPadSpu<float> m_ropeLength, m_leverageOnBodyB;
};
namespace hkJacobianBuilder {
struct build2LinearAndRhsInfo {
  const hkpVelocityAccumulator *m_opaA, *m_opaB;
  hkVector4f m_positionA, m_positionB, m_direction0, m_direction1, m_pulleyPivotA, m_pulleyPivotB;
  hkReal m_ropeLength, m_leverageRatio, m_rhsFactor, m_virtMassFactor;
};

static __forceinline void build2LinearAndRhs(const build2LinearAndRhsInfo &info,
                                             const hkVector4f &axisA, const hkVector4f &axisB,
                                             hkp2Lin2AngJacobian *jac) {
  hkSimdFloat32 leverageRatio = hkSimdFloat32::fromFloat(info.m_leverageRatio);
  hkVector4f direction1;
  direction1.setMul(leverageRatio, axisB);
  axisA.store<4>(&jac->m_linear[0](0));
  direction1.store<4>(&jac->m_linear[1](0));
  hkVector4f massCenterRelative0, massCenterRelative1, cross0, cross1;
  hkVector4f angularA;
  hkVector4f angularB;
  massCenterRelative0.setSub(info.m_positionA, info.m_opaA->m_scratch3);
  massCenterRelative1.setSub(info.m_positionB, info.m_opaB->m_scratch3);
  cross0.setCross(massCenterRelative0, axisA);
  cross1.setCross(direction1, massCenterRelative1);
  angularA._setRotatedDir(info.m_opaA->getCoreFromWorldMatrix(), cross0);
  jac->m_angular[0] = angularA;
  const hkVector4f rotatedA = jac->m_angular[0];
  angularB._setRotatedDir(info.m_opaB->getCoreFromWorldMatrix(), cross1);
  jac->m_angular[1] = angularB;
  hkVector4f inertiaA, inertiaB;
  inertiaA.setMul(rotatedA, rotatedA);
  inertiaA.mul(info.m_opaA->m_invMasses);
  inertiaB.setMul(angularB, angularB);
  inertiaB.mul(info.m_opaB->m_invMasses);
  inertiaB.add(inertiaA);
  hkSimdFloat32 invMass = info.m_opaA->m_invMasses.getComponent<3>() +
                          info.m_opaB->m_invMasses.getComponent<3>() * (leverageRatio * leverageRatio);
  invMass.add(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
  invMass.add(inertiaB.horizontalAdd<3>());
  hkSimdFloat32 mass = hkSimdFloat32::fromFloat(info.m_virtMassFactor) / invMass;
  jac->m_angular[0].setXYZ_W(rotatedA, mass);
  hkVector4f diff, diff2;
  diff.setSub(info.m_pulleyPivotA, info.m_positionA);
  diff2.setSub(info.m_positionB, info.m_pulleyPivotB);
  hkSimdFloat32 rhs;
  rhs.setAddMul(diff.length<3>(), leverageRatio, diff2.length<3>());
  rhs.sub(hkSimdFloat32::fromFloat(info.m_ropeLength));
  rhs.mul(hkSimdFloat32::fromFloat(info.m_rhsFactor));
  jac->m_linear[0].setXYZ_W(axisA, rhs);
}
}
namespace NpJacobianBuilder {
static __forceinline void hkPulleyConstraintBuildJacobian(const hkpPulleyConstraintInfo &pulleyInput,
                                                          const hkpConstraintQueryIn &in,
                                                          hkpConstraintQueryOut &out) {
  hkJacobianBuilder::build2LinearAndRhsInfo info;
  const hkpVelocityAccumulator *accuA = in.m_bodyA;
  const hkpVelocityAccumulator *accuB = in.m_bodyB;
  hkp2Lin2AngJacobian *psc = reinterpret_cast<hkp2Lin2AngJacobian *>(out.m_jacobianSchemas.val());
  hkVector4f axisA;
  hkVector4f axisB;
  axisA.setSub(pulleyInput.m_pulleyPivotA, pulleyInput.m_positionA);
  axisB.setSub(pulleyInput.m_positionB, pulleyInput.m_pulleyPivotB);
  if (axisA.lengthSquared<3>() > hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())
    axisA.normalize<3>();
  else
    axisA = hkVector4f::getConstant<HK_QUADREAL_1000>();
  if (axisB.lengthSquared<3>() > hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())
    axisB.normalize<3>();
  else
    axisB.setNeg<1>(hkVector4f::getConstant<HK_QUADREAL_1000>());
  info.m_opaA = accuA;
  info.m_opaB = accuB;
  info.m_positionA = pulleyInput.m_positionA;
  info.m_positionB = pulleyInput.m_positionB;
  info.m_pulleyPivotA = pulleyInput.m_pulleyPivotA;
  info.m_pulleyPivotB = pulleyInput.m_pulleyPivotB;
  info.m_ropeLength = pulleyInput.m_ropeLength;
  info.m_leverageRatio = pulleyInput.m_leverageOnBodyB;
  info.m_rhsFactor = in.m_subStepInvDeltaTime;
  info.m_virtMassFactor = in.m_virtMassFactor;
  hkJacobianBuilder::build2LinearAndRhs(info, axisA, axisB, psc);
  hkpJacobianSchema *schema = out.m_jacobianSchemas.val();
  hkp2Lin2AngJacobian *header = reinterpret_cast<hkp2Lin2AngJacobian *>(schema);
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(header + 1);
  // The schema type occupies the low byte of the biased first component.
  hkReal *bias = reinterpret_cast<hkReal *>(header);
  *bias += FLT_EPSILON;
  *reinterpret_cast<hkUint8 *>(header) = 0x0b;
}
// src: PC_PDB_2019 0x1419da060
void buildJacobianFromPulleyAtom(const hkpPulleyConstraintAtom &atom, const hkpConstraintQueryIn &in,
                                 const hkTransformf &baseA, const hkTransformf &baseB,
                                 hkpConstraintQueryOut &out) {
  hkpPulleyConstraintInfo info;
  info.m_positionA = baseA.getTranslation();
  info.m_positionB = baseB.getTranslation();
  info.m_pulleyPivotA = atom.m_fixedPivotAinWorld;
  info.m_pulleyPivotB = atom.m_fixedPivotBinWorld;
  info.m_ropeLength = atom.m_ropeLength;
  info.m_leverageOnBodyB = atom.m_leverageOnBodyB;
  hkPulleyConstraintBuildJacobian(info, in, out);
}
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromPulleyAtom
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419db3d0  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:570
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NpJacobianBuilder_buildJacobianFromLinDeformableAtom {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkpVelocityAccumulator {
  hkUint8 m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;
  const hkRotationf &getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkRotationf *>(&m_scratch0);
  }
};
// Each solver body stores its orientation just past the base accumulator.
struct SolverAccumulator : hkpVelocityAccumulator {
  hkQuaternionf m_orientation;
};
struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps;
  hkPadSpu<float> m_invNumStepsTimesMicroSteps, m_maxConstraintViolationSqrd;
  hkPadSpu<float> m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};
class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo {
public:
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau;
};
class hkpJacobianSchema;
class hkpConstraintQueryOut {
public:
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
};
struct hkpDeformableLinConstraintAtom {
  hkUint16 m_type;
  hkVector4f m_offset, m_yieldStrengthDiag, m_yieldStrengthOffDiag;
  hkVector4f m_ultimateStrengthDiag, m_ultimateStrengthOffDiag;
  hkSimdFloat32 getMaxDistance() const { return m_offset.getComponent<3>(); }
};

struct hkpDeformableLinSchema {
  hkVector4f m_yieldStrengthDiag, m_yieldStrengthOffDiag;
  hkVector4f m_ultimateStrengthDiag, m_ultimateStrengthOffDiag;
  hkVector4f m_pivotA, m_pivotB, m_offsetA, m_offsetB;
  __forceinline void setStrength(hkSimdFloat32Parameter dt, const hkSymmetricMatrix3f &y,
                                 const hkSymmetricMatrix3f &u) {
    m_yieldStrengthDiag.setMul(dt, y.m_diag);
    m_yieldStrengthOffDiag.setMul(dt, y.m_offDiag);
    m_ultimateStrengthDiag.setMul(dt, u.m_diag);
    m_ultimateStrengthOffDiag.setMul(dt, u.m_offDiag);
  }
  __forceinline void setPivots(hkVector4fParameter a, hkVector4fParameter b) {
    m_pivotA.setXYZ_W(a, a.length<3>());
    m_pivotB.setXYZ_W(b, b.length<3>());
  }
  __forceinline void setData(hkSimdFloat32Parameter tau, hkSimdFloat32Parameter erp,
                             hkSimdFloat32Parameter d0, hkSimdFloat32Parameter dMax) {
    m_ultimateStrengthDiag.setW(tau);
    m_ultimateStrengthOffDiag.setW(erp);
    m_offsetA.setW(d0);
    m_offsetB.setW(dMax);
  }
};
struct hknpDeformableLinSchema : hkpDeformableLinSchema {
  hkVector4f m_worldComA, m_worldComB;
  hkQuaternionf m_coreFromWorldA, m_coreFromWorldB;
  __forceinline void initNpDeformableLinSchema(const SolverAccumulator &a,
                                               const SolverAccumulator &b) {
    const hkVector4f positionA = a.m_scratch3;
    const hkVector4f positionB = b.m_scratch3;
    const hkQuaternionf orientationA = a.m_orientation;
    const hkQuaternionf orientationB = b.m_orientation;
    m_coreFromWorldA = orientationA;
    m_worldComA = positionA;
    m_worldComB = positionB;
    m_coreFromWorldB = orientationB;
  }
};

namespace NpJacobianBuilder {
template <class Query>
void buildJacobianFromLinDeformableAtom(const hkpDeformableLinConstraintAtom &, const Query &,
                                        const hkTransformf &, const hkTransformf &,
                                        hkpConstraintQueryOut &);
template <>
// src: PC_PDB_2019 0x1419db3d0
void buildJacobianFromLinDeformableAtom<hkpConstraintQueryIn>(
    const hkpDeformableLinConstraintAtom &atom, const hkpConstraintQueryIn &in,
    const hkTransformf &baseA, const hkTransformf &baseB, hkpConstraintQueryOut &out) {
  const SolverAccumulator *bodyA = static_cast<const SolverAccumulator *>(in.m_bodyA.val());
  const SolverAccumulator *bodyB = static_cast<const SolverAccumulator *>(in.m_bodyB.val());
  hknpDeformableLinSchema *__restrict schema =
      reinterpret_cast<hknpDeformableLinSchema *>(out.m_jacobianSchemas.val());
  schema->initNpDeformableLinSchema(*bodyA, *bodyB);

  const hkSimdFloat32 &dt = hkSimdFloat32::fromFloat(in.m_microStepDeltaTime);
  hkSymmetricMatrix3f u, y;
  u.m_diag = atom.m_ultimateStrengthDiag;
  u.m_offDiag = atom.m_ultimateStrengthOffDiag;
  y.m_diag = atom.m_yieldStrengthDiag;
  y.m_offDiag = atom.m_yieldStrengthOffDiag;
  schema->setStrength(dt, y, u);

  const hkRotationf &rotationA = bodyA->getCoreFromWorldMatrix();
  const hkRotationf &rotationB = bodyB->getCoreFromWorldMatrix();
  hkVector4f vPivotPosA, vPivotPosB, arm;
  arm.setSub(baseA.getTranslation(), schema->m_worldComA);
  vPivotPosA._setRotatedDir(rotationA, arm);
  arm.setSub(baseB.getTranslation(), schema->m_worldComB);
  vPivotPosB._setRotatedDir(rotationB, arm);
  schema->setPivots(vPivotPosA, vPivotPosB);

  hkVector4f vWorldOffset, vLocalOffsetA, vLocalOffsetB;
  vWorldOffset._setRotatedDir(in.m_transformA->getRotation(), atom.m_offset);
  vLocalOffsetA._setRotatedDir(rotationA, vWorldOffset);
  vLocalOffsetB._setRotatedDir(rotationB, vWorldOffset);

  const hkSimdFloat32 invMassA = bodyA->m_invMasses.getComponent<3>();
  const hkSimdFloat32 invMassB = bodyB->m_invMasses.getComponent<3>();
  hkSimdFloat32 massAB;
  massAB.setReciprocal(invMassA + invMassB);
  vLocalOffsetA.mul(massAB * invMassB);
  vLocalOffsetB.mul(massAB * invMassA);
  schema->m_offsetA = vLocalOffsetA;
  schema->m_offsetB = vLocalOffsetB;

  const hkSimdFloat32 tau = hkSimdFloat32::fromFloat(in.m_tau);
  const hkSimdFloat32 erp = hkSimdFloat32::fromFloat(in.m_subStepInvDeltaTime) * tau;
  const hkSimdFloat32 dMax = atom.getMaxDistance();
  const hkSimdFloat32 d0 = atom.m_offset.length<3>();
  schema->setData(tau, erp, d0, dMax);

  // The low byte of the biased yield strength holds the schema type.
  float *const header = reinterpret_cast<float *>(&schema->m_yieldStrengthDiag);
  *header += FLT_EPSILON;
  *reinterpret_cast<hkUint8 *>(schema) = 0x24;
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(schema + 1);
}
} // namespace NpJacobianBuilder
}   // namespace ns_NpJacobianBuilder_buildJacobianFromLinDeformableAtom
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419db780  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:646
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NpJacobianBuilder_buildJacobianFromAngDeformableAtom {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

struct hkpVelocityAccumulator {
  hkUint8 m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2;
  hkVector4f m_scratch3;
  const hkRotationf &getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkRotationf *>(&m_scratch0);
  }
};
// Each solver body stores its orientation just past the base accumulator.
struct SolverAccumulator : hkpVelocityAccumulator {
  hkQuaternionf m_orientation;
};
struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps;
  hkPadSpu<float> m_invNumStepsTimesMicroSteps, m_maxConstraintViolationSqrd;
  hkPadSpu<float> m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};
class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo {
public:
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau;
};
class hkpJacobianSchema;
class hkpConstraintQueryOut {
public:
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
};
struct hkpDeformableAngConstraintAtom {
  hkUint16 m_type;
  hkQuaternionf m_offset;
  hkVector4f m_yieldStrengthDiag, m_yieldStrengthOffDiag;
  hkVector4f m_ultimateStrengthDiag, m_ultimateStrengthOffDiag;
  hkSimdFloat32 getCosMaxAngle() const { return m_yieldStrengthDiag.getComponent<3>(); }
};
struct hkpDeformableAngSchema {
  hkVector4f m_yieldStrengthDiag, m_yieldStrengthOffDiag;
  hkVector4f m_ultimateStrengthDiag, m_ultimateStrengthOffDiag;
  hkQuaternionf m_coreFromPivotA, m_coreFromPivotB;
  hkQuaternionf m_pivotFromOffsetA, m_pivotFromOffsetB;
  __forceinline void setStrength(hkSimdFloat32Parameter dt,
                                 const hkSymmetricMatrix3f &yieldStrength,
                                 const hkSymmetricMatrix3f &ultimateStrength) {
    hkVector4f scale;
    scale.setAll(dt);
    m_yieldStrengthDiag.setMul(yieldStrength.m_diag, scale);
    m_yieldStrengthOffDiag.setMul(yieldStrength.m_offDiag, scale);
    m_ultimateStrengthDiag.setMul(ultimateStrength.m_diag, scale);
    m_ultimateStrengthOffDiag.setMul(ultimateStrength.m_offDiag, scale);
  }
  __forceinline void setPivots(const hkRotationf &pivotLocalA, const hkRotationf &pivotLocalB) {
    hkQuaternionf pivotA;
    pivotA.setAndNormalize(pivotLocalA);
    m_coreFromPivotA = pivotA;
    hkQuaternionf pivotB;
    pivotB.setAndNormalize(pivotLocalB);
    m_coreFromPivotB = pivotB;
  }
  __forceinline void setOffsets(hkQuaternionfParameter a, hkQuaternionfParameter b) {
    m_pivotFromOffsetA = a;
    m_pivotFromOffsetB = b;
  }
  __forceinline void setData(hkSimdFloat32Parameter tau, hkSimdFloat32Parameter erp,
                             hkSimdFloat32Parameter cosA0, hkSimdFloat32Parameter cosAMax) {
    m_yieldStrengthDiag.setW(tau);
    m_yieldStrengthOffDiag.setW(erp);
    m_ultimateStrengthDiag.setW(cosA0);
    m_ultimateStrengthOffDiag.setW(cosAMax);
  }
};
struct hknpDeformableAngSchema : hkpDeformableAngSchema {
  hkVector4f m_worldComA, m_worldComB;
  hkQuaternionf m_coreFromWorldA, m_coreFromWorldB;
  __forceinline void initNpDeformableAngSchema(const SolverAccumulator &a, const SolverAccumulator &b) {
    const hkVector4f positionA = a.m_scratch3;
    const hkVector4f positionB = b.m_scratch3;
    m_worldComA = positionA;
    m_coreFromWorldA = a.m_orientation;
    m_worldComB = positionB;
    m_coreFromWorldB = b.m_orientation;
  }
};

namespace NpJacobianBuilder {
template <class Query>
void buildJacobianFromAngDeformableAtom(const hkpDeformableAngConstraintAtom &,
                                       const Query &, const hkTransformf &,
                                       const hkTransformf &, hkpConstraintQueryOut &);

template <>
// src: PC_PDB_2019 0x1419db780
void buildJacobianFromAngDeformableAtom<hkpConstraintQueryIn>(
    const hkpDeformableAngConstraintAtom &atom, const hkpConstraintQueryIn &in,
    const hkTransformf &baseA, const hkTransformf &baseB, hkpConstraintQueryOut &out) {
  const SolverAccumulator *__restrict bodyA = static_cast<const SolverAccumulator *>(in.m_bodyA.val());
  const SolverAccumulator *__restrict bodyB = static_cast<const SolverAccumulator *>(in.m_bodyB.val());
  const hkRotationf &rotationA = bodyA->getCoreFromWorldMatrix();
  const hkRotationf &rotationB = bodyB->getCoreFromWorldMatrix();
  hknpDeformableAngSchema *schema =
      reinterpret_cast<hknpDeformableAngSchema *>(out.m_jacobianSchemas.val());
  schema->initNpDeformableAngSchema(*bodyA, *bodyB);

  const hkSimdFloat32 dt = hkSimdFloat32::fromFloat(in.m_microStepDeltaTime);
  const hkpDeformableAngConstraintAtom *__restrict strength = &atom;
  hkSymmetricMatrix3f yieldStrength, ultimateStrength;
  yieldStrength.m_diag = strength->m_yieldStrengthDiag;
  ultimateStrength.m_offDiag = strength->m_ultimateStrengthOffDiag;
  ultimateStrength.m_diag = strength->m_ultimateStrengthDiag;
  yieldStrength.m_offDiag = strength->m_yieldStrengthOffDiag;
  schema->setStrength(dt, yieldStrength, ultimateStrength);

  const hkRotationf *__restrict pivotLocalA = &baseA.getRotation();
  const hkRotationf *__restrict pivotLocalB = &baseB.getRotation();
  hkRotationf coreFromPivotA, coreFromPivotB;
  coreFromPivotA._setMul(rotationA, *pivotLocalA);
  coreFromPivotB._setMul(rotationB, *pivotLocalB);

  {
    hknpDeformableAngSchema *__restrict dst = schema;
    dst->setPivots(coreFromPivotA, coreFromPivotB);

    const hkSimdFloat32 invMassA = bodyA->m_invMasses.getComponent<3>();
    const hkSimdFloat32 invMassB = bodyB->m_invMasses.getComponent<3>();
    hkSimdFloat32 massAB;
    massAB.setReciprocal(invMassA + invMassB);
    const hkQuaternionf &offset = atom.m_offset;
    hkQuaternionf qUnit, qOffsetA, qOffsetB;
    qUnit.setClosest(hkQuaternionf::getIdentity(), offset);
    hkQuaternionfUtil::_computeNlerp(qUnit, offset, invMassB * massAB, qOffsetA);
    qOffsetB.setInverseMul(offset, qOffsetA);
    const hkSimdFloat32 cosA0 = hkSimdFloat32::getConstant<HK_QUADREAL_1>() -
        hkSimdFloat32::getConstant<HK_QUADREAL_2>() * atom.m_offset.getImag().lengthSquared<3>();
    dst->setOffsets(qOffsetA, qOffsetB);

    const hkSimdFloat32 tau = hkSimdFloat32::fromFloat(in.m_tau);
    const hkSimdFloat32 erp = hkSimdFloat32::fromFloat(in.m_subStepInvDeltaTime) * tau;
    const hkSimdFloat32 cosAMax = strength->getCosMaxAngle();
    dst->setData(tau, erp, cosA0, cosAMax);

    // The low byte of the biased yield strength holds the schema type.
    dst->m_yieldStrengthDiag(0) += FLT_EPSILON;
    *reinterpret_cast<hkUint8 *>(dst) = 0x25;
  }
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(schema + 1);
}
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromAngDeformableAtom
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419dbeb0  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:1274
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NpJacobianBuilder_buildJacobianFromLinFrictionAtom_hkpConstraintQueryIn {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkpVelocityAccumulator
{
public:
    hkUint8 m_type;                 // 0x00 hkEnum<hkpAccumulatorType, hkUint8>
    hkUint8 m_context;              // 0x01 hkEnum<hkpAccumulatorContext, hkUint8>
    hkUint32 m_deactivationClass;   // 0x04
    hkReal m_gravityFactor;         // 0x08
    hkVector4f m_linearVel;         // 0x10
    hkVector4f m_angularVel;        // 0x20
    hkVector4f m_invMasses;         // 0x30
    hkVector4f m_scratch0;          // 0x40
    hkVector4f m_scratch1;          // 0x50
    hkVector4f m_scratch2;          // 0x60
    hkVector4f m_scratch3;          // 0x70

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const { return reinterpret_cast<const hkRotationf&>(m_scratch0); }
    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    __forceinline const hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(mA.m_invMasses);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(mB.m_invMasses);
        hkVector4f linMass; linMass.setAdd(mA.m_invMasses, mB.m_invMasses);
        linMass.setMax(linMass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        mass1.add(mass0);
        mass1.setW(linMass);
        return mass1.horizontalAdd<4>();
    }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }
    __forceinline void setRHS(hkSimdFloat32Parameter v) { m_linear0.setW(v); }
};


class hkpConstraintQueryIn
{
public:
    hkReal m_subStepDeltaTime;              // 0x00
    hkReal m_microStepDeltaTime;            // 0x04
    hkReal m_unk08[6];                      // 0x08
    hkPadSpu<hkReal> m_rhsFactor;           // 0x20
    hkPadSpu<hkReal> m_virtMassFactor;      // 0x24
    hkReal m_unk28[2];                      // 0x28
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyA;   // 0x30
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyB;   // 0x38
};

class hkpJacobianSchema;

class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
    hkPadSpu<hkpSolverResults*> m_constraintRuntime;
};

class hkp1dLinearFrictionInfo
{
public:
    hkVector4f m_pivot;                     // 0x00
    hkVector4f m_constrainedDofW;           // 0x10
    hkPadSpu<hkReal> m_maxFrictionForce;    // 0x20
    hkPadSpu<hkpSolverResults*> m_lastSolverResults; // 0x28
};


class hkp1dLinearFrictionSchema
{
public:
    hkp1Lin2AngJacobian m_jac;              // 0x00
    hkReal m_maxFrictionForce;              // 0x30
    hkReal m_pad[3];
};

namespace hkJacobianBuilder
{
    __forceinline void buildLinearJacobian(const hkpVelocityAccumulator* opaA, const hkpVelocityAccumulator* opaB, const hkVector4f& position, const hkVector4f& direction, float invJacFactor, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(position, opaA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(position, opaB->getCenterOfMassInWorld());
        hkVector4f cross0; cross0.setCross(massCenterRelative0, direction);
        hkVector4f cross1; cross1.setCross(direction, massCenterRelative1);
        jac->m_angular[0]._setRotatedDir(opaA->getCoreFromWorldMatrix(), cross0);
        jac->m_angular[1]._setRotatedDir(opaB->getCoreFromWorldMatrix(), cross1);
        const hkSimdFloat32 a = jac->getDiag(*opaA, *opaB);
        jac->setUserValue(a);
        hkSimdFloat32 invJacFactorSr; invJacFactorSr.setFromFloat(invJacFactor);
        invJacFactorSr.div<HK_ACC_23_BIT, HK_DIV_IGNORE>(a);
        jac->setEffMass(invJacFactorSr);
    }
}

class hkpSkipSolverResultsSchema
{
public:
    hkUint8 m_header[4];
    hkUint8 m_numSolverResults;
    hkUint8 m_pad[11];
};


namespace NpJacobianBuilder
{
    __forceinline void setType(void* sc, int type)
    {
        reinterpret_cast<hkReal*>(sc)[0] += 1.192092896e-07f;
        *reinterpret_cast<hkUint8*>(sc) = hkUint8(type);
    }

    template <typename QUERYIN>
    __forceinline void _1dLinearFrictionBuildJacobian(const hkp1dLinearFrictionInfo& info, const QUERYIN& in, hkpConstraintQueryOut& out)
    {
        hkp1dLinearFrictionSchema*  sc = reinterpret_cast<hkp1dLinearFrictionSchema*>(out.m_jacobianSchemas.val());
        const hkpVelocityAccumulator* accuA = in.m_bodyA;
        const hkpVelocityAccumulator* accuB = in.m_bodyB;
        // Builds on earlier contributors' exact-size draft (bodyA/bodyB register swap); passing accuA through
        // a pointer to it restores the game's register roles (found by permuter, 2026-12-04).
        const hkpVelocityAccumulator* const* ppAccuA = &accuA;
        hkJacobianBuilder::buildLinearJacobian(*ppAccuA, accuB, info.m_pivot, info.m_constrainedDofW, in.m_virtMassFactor, &sc->m_jac);
        const hkpSolverResults* sr = info.m_lastSolverResults; hkSimdFloat32 rhs = hkSimdFloat32::fromFloat(sr->m_internalSolverData); rhs.mul(hkSimdFloat32::fromFloat(in.m_rhsFactor));
        sc->m_jac.setRHS(rhs);
        hkp1dLinearFrictionSchema* s2 = reinterpret_cast<hkp1dLinearFrictionSchema*>(out.m_jacobianSchemas.val());
        out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(s2 + 1);
        const hkReal f = info.m_maxFrictionForce * in.m_microStepDeltaTime;
        setType(s2, 9);
        s2->m_maxFrictionForce = f;
    }

    template <typename QUERYIN>
    void buildJacobianFromLinFrictionAtom(const hkpLinFrictionConstraintAtom* atom, const QUERYIN& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out);

    // src: PC_PDB_2019 0x1419dbeb0
    template <>
    void buildJacobianFromLinFrictionAtom<hkpConstraintQueryIn>(const hkpLinFrictionConstraintAtom* atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
    {
        if (atom->m_isEnabled && atom->m_maxFrictionForce > 0.0f)
        {
            hkp1dLinearFrictionInfo lfi;
            lfi.m_pivot = baseA.getColumn<3>();
            lfi.m_constrainedDofW = baseB.getColumn(atom->m_frictionAxis);
            lfi.m_maxFrictionForce = atom->m_maxFrictionForce;
            lfi.m_lastSolverResults = out.m_constraintRuntime.val();
            _1dLinearFrictionBuildJacobian(lfi, in, out);
        }
        else
        {
            hkpSkipSolverResultsSchema* sc = reinterpret_cast<hkpSkipSolverResultsSchema*>(out.m_jacobianSchemas.val());
            sc->m_numSolverResults = 2;
            setType(sc, 3);
            out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(sc + 1);
        }
    }
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromLinFrictionAtom_hkpConstraintQueryIn
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419dd2c0  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:897
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NpJacobianBuilder_1dAngularFrictionBuildJacobian_hkpConstraintQueryIn {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const __m128 g_vectorfConstants_35_m128_f32_0;

class hkpVelocityAccumulator {
public:
  unsigned char m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;

  __forceinline const hkMatrix3f &getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkMatrix3f *>(&m_scratch0);
  }
};

class hkpConstraintQueryStepInfo {
public:
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps;
  hkPadSpu<float> m_invNumStepsTimesMicroSteps, m_maxConstraintViolationSqrd;
  hkPadSpu<float> m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};

class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo {
public:
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
};


struct AngularFrictionInfo {
  hkPadSpu<const hkVector4f *> axes;
  hkPadSpu<const hkpSolverResults *> targetVelocities;
  hkPadSpu<float> maxTorque;
  hkPadSpu<int> numAxes;
};

struct AngularFrictionSchema {
  union {
    __m128 angularA;
    unsigned char schemaType;
    float header;
  };
  hkVector4f angularB;
  float maxImpulse;
  int axisIndex;
};

class hkpJacobianSchema;
class hkpConstraintRuntime;
class hkpConstraintQueryOut {
public:
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
  hkPadSpu<hkpConstraintRuntime *> m_constraintRuntime;
  hkPadSpu<void *> m_constraintRuntimeInMainMemory;
};

namespace NpJacobianBuilder {
template <class Query>
void _1dAngularFrictionBuildJacobian(const AngularFrictionInfo &, const Query &,
                                     hkpConstraintQueryOut &);

template <>
// src: PC_PDB_2019 0x1419dd2c0
void _1dAngularFrictionBuildJacobian<hkpConstraintQueryIn>(const AngularFrictionInfo &info,
                                                           const hkpConstraintQueryIn &in,
                                                           hkpConstraintQueryOut &out) {
  const hkVector4f *axes = info.axes;
  const hkpSolverResults *velocities = info.targetVelocities;
  // The schema stream is separate from both input streams.
  AngularFrictionSchema *__restrict sc =
      reinterpret_cast<AngularFrictionSchema *>(out.m_jacobianSchemas.val());
  for (int i = 0; i < info.numAxes; ++i, ++axes, velocities += 2) {
    hkVector4f negAxis, angularA, angularB;
    const hkpVelocityAccumulator &a = *in.m_bodyA;
    const hkpVelocityAccumulator &b = *in.m_bodyB;
    const float virtualMassFactor = 1.0f;
    const hkVector4f &constraintDOF = *axes;
    negAxis.setNeg<4>(constraintDOF);
    hkSimdFloat32 effectiveMass = hkSimdFloat32::fromFloat(virtualMassFactor);
    const hkSimdFloat32 rhsFactor = hkSimdFloat32::fromFloat(in.m_rhsFactor);
    const float corrMaxImpulse = info.maxTorque * in.m_microStepDeltaTime;
    sc->axisIndex = i;
    sc->maxImpulse = corrMaxImpulse;
    angularA._setRotatedDir(a.getCoreFromWorldMatrix(), constraintDOF);
    angularB._setRotatedDir(b.getCoreFromWorldMatrix(), negAxis);
    hkVector4f inertiaA, inertiaB;
    inertiaA.setMul(angularA, angularA);
    inertiaB.setMul(angularB, angularB);
    inertiaA.mul(a.m_invMasses);
    inertiaB.mul(b.m_invMasses);
    inertiaA.add(inertiaB);
    hkSimdFloat32 sum = inertiaA.horizontalAdd<3>() + hkSimdFloat32::convert(g_vectorfConstants_35_m128_f32_0);
    effectiveMass.div(sum);
    angularA.setW(effectiveMass);
    sc->angularA = angularA.m_quad;
    hkSimdFloat32 rhs = hkSimdFloat32::fromFloat(velocities->m_internalSolverData) * rhsFactor;
    angularB.setW(rhs);
    sc->angularB = angularB;

    sc->header += FLT_EPSILON;
    sc->schemaType = 14;
    ++sc;
  }
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(sc);
}
} // namespace NpJacobianBuilder
}   // namespace ns_NpJacobianBuilder_1dAngularFrictionBuildJacobian_hkpConstraintQueryIn
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419dd520  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:1252
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NpJacobianBuilder_1dLinearFrictionBuildJacobian_hkpConstraintQueryIn {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkpVelocityAccumulator
{
public:
    hkUint8 m_type;                 // 0x00 hkEnum<hkpAccumulatorType, hkUint8>
    hkUint8 m_context;              // 0x01 hkEnum<hkpAccumulatorContext, hkUint8>
    hkUint32 m_deactivationClass;   // 0x04
    hkReal m_gravityFactor;         // 0x08
    hkVector4f m_linearVel;         // 0x10
    hkVector4f m_angularVel;        // 0x20
    hkVector4f m_invMasses;         // 0x30
    hkVector4f m_scratch0;          // 0x40
    hkVector4f m_scratch1;          // 0x50
    hkVector4f m_scratch2;          // 0x60
    hkVector4f m_scratch3;          // 0x70

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const { return reinterpret_cast<const hkRotationf&>(m_scratch0); }
    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    __forceinline const hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(mA.m_invMasses);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(mB.m_invMasses);
        hkVector4f linMass; linMass.setAdd(mA.m_invMasses, mB.m_invMasses);
        linMass.setMax(linMass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        mass1.add(mass0);
        mass1.setW(linMass);
        return mass1.horizontalAdd<4>();
    }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }
    __forceinline void setRHS(hkSimdFloat32Parameter v) { m_linear0.setW(v); }
};


class hkpConstraintQueryIn
{
public:
    hkReal m_subStepDeltaTime;              // 0x00
    hkReal m_microStepDeltaTime;            // 0x04
    hkReal m_unk08[6];                      // 0x08
    hkPadSpu<hkReal> m_rhsFactor;           // 0x20
    hkPadSpu<hkReal> m_virtMassFactor;      // 0x24
    hkReal m_unk28[2];                      // 0x28
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyA;   // 0x30
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyB;   // 0x38
};


class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
};

class hkp1dLinearFrictionInfo
{
public:
    hkVector4f m_pivot;                     // 0x00
    hkVector4f m_constrainedDofW;           // 0x10
    hkPadSpu<hkReal> m_maxFrictionForce;    // 0x20
    hkPadSpu<hkpSolverResults*> m_lastSolverResults; // 0x28
};


class hkp1dLinearFrictionSchema
{
public:
    hkp1Lin2AngJacobian m_jac;              // 0x00
    hkReal m_maxFrictionForce;              // 0x30
    hkReal m_pad[3];
};

namespace hkJacobianBuilder
{
    __forceinline void buildLinearJacobian(const hkpVelocityAccumulator* opaA, const hkpVelocityAccumulator* opaB, const hkVector4f& position, const hkVector4f& direction, float invJacFactor, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(position, opaA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(position, opaB->getCenterOfMassInWorld());
        hkVector4f cross0; cross0.setCross(massCenterRelative0, direction);
        hkVector4f cross1; cross1.setCross(direction, massCenterRelative1);
        jac->m_angular[0]._setRotatedDir(opaA->getCoreFromWorldMatrix(), cross0);
        jac->m_angular[1]._setRotatedDir(opaB->getCoreFromWorldMatrix(), cross1);
        const hkSimdFloat32 a = jac->getDiag(*opaA, *opaB);
        jac->setUserValue(a);
        hkSimdFloat32 invJacFactorSr; invJacFactorSr.setFromFloat(invJacFactor);
        invJacFactorSr.div<HK_ACC_23_BIT, HK_DIV_IGNORE>(a);
        jac->setEffMass(invJacFactorSr);
    }
}

namespace NpJacobianBuilder
{
    __forceinline void initHeader(void* sc, int type)
    {
        reinterpret_cast<hkReal*>(sc)[0] += 1.192092896e-07f;
        *reinterpret_cast<hkUint8*>(sc) = hkUint8(type);
    }

    template <typename QUERYIN>
    void _1dLinearFrictionBuildJacobian(const hkp1dLinearFrictionInfo& info, const QUERYIN& in, hkpConstraintQueryOut& out);

    // src: PC_PDB_2019 0x1419dd520
    template <>
    void _1dLinearFrictionBuildJacobian<hkpConstraintQueryIn>(const hkp1dLinearFrictionInfo& info, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
    {
        hkp1dLinearFrictionSchema* __restrict sc = reinterpret_cast<hkp1dLinearFrictionSchema*>(out.m_jacobianSchemas.val());
        const hkpVelocityAccumulator* accuA = in.m_bodyA;
        const hkpVelocityAccumulator* accuB = in.m_bodyB;
        hkJacobianBuilder::buildLinearJacobian(accuA, accuB, info.m_pivot, info.m_constrainedDofW, in.m_virtMassFactor, &sc->m_jac);

        const hkpSolverResults* sr = info.m_lastSolverResults; hkSimdFloat32 rhs = hkSimdFloat32::fromFloat(sr->m_internalSolverData); rhs.mul(hkSimdFloat32::fromFloat(in.m_rhsFactor));
        sc->m_jac.setRHS(rhs);
        hkp1dLinearFrictionSchema* s2 = reinterpret_cast<hkp1dLinearFrictionSchema*>(out.m_jacobianSchemas.val());
        out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(s2 + 1);
        const hkReal x = reinterpret_cast<hkReal*>(s2)[0] + 1.192092896e-07f;
        const hkReal f = info.m_maxFrictionForce * in.m_microStepDeltaTime;
        s2->m_maxFrictionForce = f;
        reinterpret_cast<hkReal*>(s2)[0] = x;
        *reinterpret_cast<hkUint8*>(s2) = 9;
    }
}
}   // namespace ns_NpJacobianBuilder_1dLinearFrictionBuildJacobian_hkpConstraintQueryIn
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419ddbe0  Havok/physics/constraintsolver/jacobian/hkpjacobianbuilder.h:39
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkJacobianBuilder_build2LinearAndRhs {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkpVelocityAccumulator
{
public:
    hkUint8 m_type;                 // 0x00 hkEnum<hkpAccumulatorType, hkUint8>
    hkUint8 m_context;              // 0x01 hkEnum<hkpAccumulatorContext, hkUint8>
    hkUint32 m_deactivationClass;   // 0x04
    hkReal m_gravityFactor;         // 0x08
    hkVector4f m_linearVel;         // 0x10
    hkVector4f m_angularVel;        // 0x20
    hkVector4f m_invMasses;         // 0x30
    hkVector4f m_scratch0;          // 0x40
    hkVector4f m_scratch1;          // 0x50
    hkVector4f m_scratch2;          // 0x60
    hkVector4f m_scratch3;          // 0x70

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const { return reinterpret_cast<const hkRotationf&>(m_scratch0); }
    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
};

class hkp2Lin2AngJacobian
{
public:
    hkVector4f m_linear[2];
    hkVector4f m_angular[2];

    __forceinline const hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB, hkSimdFloat32Parameter leverageRatio) const
    {
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(mA.m_invMasses);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(mB.m_invMasses);
        mass1.add(mass0);
        const hkSimdFloat32 linear = mB.m_invMasses.getW() * (leverageRatio * leverageRatio) + mA.m_invMasses.getW();
        return linear + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() + mass1.horizontalAdd<3>();
    }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    __forceinline void setRHS(hkSimdFloat32Parameter v) { m_linear[0].setW(v); }
};

namespace hkJacobianBuilder
{
    struct build2LinearAndRhsInfo
    {
        const hkpVelocityAccumulator* m_opaA;
        const hkpVelocityAccumulator* m_opaB;
        hkVector4f m_positionA;
        hkVector4f m_positionB;
        hkVector4f m_direction0;
        hkVector4f m_direction1;
        hkVector4f m_pulleyPivotA;
        hkVector4f m_pulleyPivotB;
        float m_ropeLength;
        float m_leverageRatio;
        float m_rhsFactor;
        float m_virtMassFactor;
    };

    // src: PC_PDB_2019 0x1419ddbe0
    void build2LinearAndRhs(const build2LinearAndRhsInfo& info, hkp2Lin2AngJacobian* __restrict jac)
    {
        hkSimdFloat32 leverageRatio; leverageRatio.setFromFloat(info.m_leverageRatio);
        hkVector4f direction1; direction1.setMul(info.m_direction1, leverageRatio);
        jac->m_linear[0] = info.m_direction0;
        jac->m_linear[1] = direction1;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(info.m_positionA, info.m_opaA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(info.m_positionB, info.m_opaB->getCenterOfMassInWorld());
        hkVector4f cross0; cross0.setCross(massCenterRelative0, info.m_direction0);
        hkVector4f cross1; cross1.setCross(direction1, massCenterRelative1);
        jac->m_angular[0]._setRotatedDir(info.m_opaA->getCoreFromWorldMatrix(), cross0);
        jac->m_angular[1]._setRotatedDir(info.m_opaB->getCoreFromWorldMatrix(), cross1);
        const hkSimdFloat32 a = jac->getDiag(*info.m_opaA, *info.m_opaB, leverageRatio);
        jac->setEffMass(hkSimdFloat32::fromFloat(info.m_virtMassFactor) / a);

        hkVector4f diff; diff.setSub(info.m_positionB, info.m_pulleyPivotB);
        hkVector4f diff2; diff2.setSub(info.m_pulleyPivotA, info.m_positionA);
        hkSimdFloat32 rhs; rhs.setAddMul(diff2.length<3>(), diff.length<3>(), leverageRatio);
        rhs.sub(hkSimdFloat32::fromFloat(info.m_ropeLength));
        jac->setRHS(rhs * hkSimdFloat32::fromFloat(info.m_rhsFactor));
    }
}
}   // namespace ns_hkJacobianBuilder_build2LinearAndRhs
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419ddf20  Havok/physics/constraintsolver/solve/fpu/hkpfpujacobianbuilder.h:47
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkJacobianBuilder_buildLinearAndRhs {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkpVelocityAccumulator
{
public:
    hkUint8 m_type;                 // 0x00 hkEnum<hkpAccumulatorType, hkUint8>
    hkUint8 m_context;              // 0x01 hkEnum<hkpAccumulatorContext, hkUint8>
    hkUint32 m_deactivationClass;   // 0x04
    hkReal m_gravityFactor;         // 0x08
    hkVector4f m_linearVel;         // 0x10
    hkVector4f m_angularVel;        // 0x20
    hkVector4f m_invMasses;         // 0x30
    hkVector4f m_scratch0;          // 0x40
    hkVector4f m_scratch1;          // 0x50
    hkVector4f m_scratch2;          // 0x60
    hkVector4f m_scratch3;          // 0x70

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const { return reinterpret_cast<const hkRotationf&>(m_scratch0); }
    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    __forceinline const hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(mA.m_invMasses);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(mB.m_invMasses);
        hkVector4f linMass; linMass.setAdd(mA.m_invMasses, mB.m_invMasses);
        linMass.setMax(linMass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        mass1.add(mass0);
        mass1.setW(linMass);
        return mass1.horizontalAdd<4>();
    }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }
    __forceinline void setRHS(hkSimdFloat32Parameter v) { m_linear0.setW(v); }
};

namespace hkJacobianBuilder
{
    // src: PC_PDB_2019 0x1419ddf20
    void buildLinearAndRhs(const hkpVelocityAccumulator* opaA, const hkpVelocityAccumulator* opaB, const hkVector4f& positionA, const hkVector4f& positionB, const hkVector4f& direction, const float& rhsFactor, float virtMassFactor, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(positionA, opaA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(positionB, opaB->getCenterOfMassInWorld());
        hkVector4f cross0; cross0.setCross(massCenterRelative0, direction);
        hkVector4f cross1; cross1.setCross(direction, massCenterRelative1);
        jac->m_angular[0]._setRotatedDir(opaA->getCoreFromWorldMatrix(), cross0);
        jac->m_angular[1]._setRotatedDir(opaB->getCoreFromWorldMatrix(), cross1);
        const hkSimdFloat32 a = jac->getDiag(*opaA, *opaB);
        jac->setUserValue(a);
        hkSimdFloat32 virtMassFactorSr; virtMassFactorSr.setFromFloat(virtMassFactor);
        virtMassFactorSr.div<HK_ACC_23_BIT, HK_DIV_IGNORE>(a);
        jac->setEffMass(virtMassFactorSr);

        hkVector4f diff; diff.setSub(positionB, positionA);
        hkSimdFloat32 rhsF; rhsF.setFromFloat(rhsFactor);
        const hkSimdFloat32 rhs = diff.dot<3>(direction) * rhsF;
        jac->setRHS(rhs);
    }
}
}   // namespace ns_hkJacobianBuilder_buildLinearAndRhs
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419de0c0  Havok/physics/constraintsolver/jacobian/hkpjacobianbuilder.h:70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkJacobianBuilder_buildLinearAndRhsForScrew {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkpVelocityAccumulator
{
public:
    hkUint8 m_type;                 // 0x00 hkEnum<hkpAccumulatorType, hkUint8>
    hkUint8 m_context;              // 0x01 hkEnum<hkpAccumulatorContext, hkUint8>
    hkUint32 m_deactivationClass;   // 0x04
    hkReal m_gravityFactor;         // 0x08
    hkVector4f m_linearVel;         // 0x10
    hkVector4f m_angularVel;        // 0x20
    hkVector4f m_invMasses;         // 0x30
    hkVector4f m_scratch0;          // 0x40
    hkVector4f m_scratch1;          // 0x50
    hkVector4f m_scratch2;          // 0x60
    hkVector4f m_scratch3;          // 0x70

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const { return reinterpret_cast<const hkRotationf&>(m_scratch0); }
    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    __forceinline const hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        const hkVector4f invA = mA.m_invMasses; const hkVector4f invB = mB.m_invMasses;
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(invA);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(invB);
        hkVector4f linMass; linMass.setAdd(invB, invA);
        linMass.setMax(linMass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        mass1.add(mass0);
        mass1.setW(linMass);
        return mass1.horizontalAdd<4>();
    }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }
    __forceinline void setRHS(hkSimdFloat32Parameter v) { m_linear0.setW(v); }
};

namespace hkJacobianBuilder
{
    // src: PC_PDB_2019 0x1419de0c0
    void buildLinearAndRhsForScrew(const hkpVelocityAccumulator* opaA, const hkpVelocityAccumulator* opaB, const hkVector4f& positionA, const hkVector4f& positionB, const hkVector4f& direction, float rhsFactor, float virtMassFactor, float screwPitch, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(positionA, opaA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(positionB, opaB->getCenterOfMassInWorld());
        hkVector4f cross0; cross0.setCross(massCenterRelative0, direction);
        hkVector4f cross1; cross1.setCross(direction, massCenterRelative1);
        hkSimdFloat32 screwFactor; screwFactor.setFromFloat(screwPitch);
        cross0.addMul(direction, screwFactor);
        cross1.subMul(direction, screwFactor);
        jac->m_angular[0]._setRotatedDir(opaA->getCoreFromWorldMatrix(), cross0);
        jac->m_angular[1]._setRotatedDir(opaB->getCoreFromWorldMatrix(), cross1);
        const hkSimdFloat32 a = jac->getDiag(*opaA, *opaB);
        jac->setUserValue(a);
        jac->setEffMass(hkSimdFloat32::fromFloat(virtMassFactor) / a);

        hkVector4f diff; diff.setSub(positionB, positionA);
        const hkSimdFloat32 rhs = diff.dot<3>(direction) * hkSimdFloat32::fromFloat(rhsFactor);
        jac->setRHS(rhs);
    }
}
}   // namespace ns_hkJacobianBuilder_buildLinearAndRhsForScrew
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419de280  Havok/physics/constraintsolver/solve/fpu/hkpfpujacobianbuilder.h:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkJacobianBuilder_buildLinearJacobian {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkpVelocityAccumulator
{
public:
    hkUint8 m_type;                 // 0x00 hkEnum<hkpAccumulatorType, hkUint8>
    hkUint8 m_context;              // 0x01 hkEnum<hkpAccumulatorContext, hkUint8>
    hkUint32 m_deactivationClass;   // 0x04
    hkReal m_gravityFactor;         // 0x08
    hkVector4f m_linearVel;         // 0x10
    hkVector4f m_angularVel;        // 0x20
    hkVector4f m_invMasses;         // 0x30
    hkVector4f m_scratch0;          // 0x40
    hkVector4f m_scratch1;          // 0x50
    hkVector4f m_scratch2;          // 0x60
    hkVector4f m_scratch3;          // 0x70

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const { return reinterpret_cast<const hkRotationf&>(m_scratch0); }
    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    __forceinline const hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        const hkVector4f invA = mA.m_invMasses; const hkVector4f invB = mB.m_invMasses;
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(invA);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(invB);
        hkVector4f linMass; linMass.setAdd(invB, invA);
        linMass.setMax(linMass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        mass1.add(mass0);
        mass1.setW(linMass);
        return mass1.horizontalAdd<4>();
    }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }
};

namespace hkJacobianBuilder
{
    // src: PC_PDB_2019 0x1419de280
    void buildLinearJacobian(const hkpVelocityAccumulator* opaA, const hkpVelocityAccumulator* opaB, const hkVector4f& position, const hkVector4f& direction, float invJacFactor, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(position, opaA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(position, opaB->getCenterOfMassInWorld());
        hkVector4f cross0; cross0.setCross(massCenterRelative0, direction);
        hkVector4f cross1; cross1.setCross(direction, massCenterRelative1);
        jac->m_angular[0]._setRotatedDir(opaA->getCoreFromWorldMatrix(), cross0);
        jac->m_angular[1]._setRotatedDir(opaB->getCoreFromWorldMatrix(), cross1);
        const hkSimdFloat32 a = jac->getDiag(*opaA, *opaB);
        jac->setUserValue(a);
        hkSimdFloat32 invJacFactorSr; invJacFactorSr.setFromFloat(invJacFactor);
        invJacFactorSr.div<HK_ACC_23_BIT, HK_DIV_IGNORE>(a);
        jac->setEffMass(invJacFactorSr);
    }
}
}   // namespace ns_hkJacobianBuilder_buildLinearJacobian
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419de580  Havok/physics/constraintsolver/constraint/bilateral/hkpInternalConstraintUtils.h:75
// src: PC_PDB_2019 0x1419de580
void hkInternalConstraintUtils_computeInertiaScaleFactors(const hkVector4f& invInertiaA, const hkVector4f& invInertiaB,
                                                         const hkSimdFloat32& armLenA, const hkSimdFloat32& armLenB,
                                                         const hkSimdFloat32& scaleFactor,
                                                         hkSimdFloat32& fOutA, hkSimdFloat32& fOutB)
{
    const hkSimdFloat32 maxInvInertiaA = invInertiaA.horizontalMax<3>();
    const hkSimdFloat32 maxInvInertiaB = invInertiaB.horizontalMax<3>();

    hkSimdFloat32 fA = maxInvInertiaA * armLenA * scaleFactor;
    hkSimdFloat32 fB = maxInvInertiaB * armLenB * scaleFactor;
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    const hkVector4fComparison cmpA = fA.greater(eps);
    const hkVector4fComparison cmpB = fB.greater(eps);
    fA.setDiv(invInertiaA.getComponent<3>(), fA);
    fB.setDiv(invInertiaB.getComponent<3>(), fB);

    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    fA.setSelect(cmpA, fA, one);
    fB.setSelect(cmpB, fB, one);
    fA.setMin(fA, one);
    fB.setMin(fB, one);

    fOutA = armLenA * fA;
    fOutB = armLenB * fB;
}

// @f4 0x1419de9e0  Havok/physics/constraintsolver/jacobian/hkpstableschemas.inl:52
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkpStableBallSocketSchema_setArms {
#define HK_DISABLE_MATH_CONSTRUCTORS
namespace hkpJacobianSchemaInfo { struct StableBallSocket {}; }
class hkpStableBallSocketSchema : public hkpJacobianSchemaInfo::StableBallSocket
{
public:
    void setArms(hkVector4f const& vArmA, hkVector4f const& vArmB);
    hkVector4f m_data0;
    hkVector4f m_armVecA;
    hkVector4f m_armVecB;
    hkVector4f m_data1;
};
// src: PC_PDB_2019 0x1419de9e0
void hkpStableBallSocketSchema::setArms(hkVector4f const& vArmA, hkVector4f const& vArmB)
{
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
    const hkVector4f big = hkVector4f::getConstant<HK_QUADREAL_1000>();
    const hkSimdFloat32 dA = vArmA.lengthSquared<3>();
    const hkSimdFloat32 dB = vArmB.lengthSquared<3>();
    const hkVector4fComparison cmpA = dA.greater(eps);
    const hkVector4fComparison cmpB = dB.greater(eps);
    const hkSimdFloat32 invArmLenA = dA.sqrtInverse();
    const hkSimdFloat32 invArmLenB = dB.sqrtInverse();
    const hkSimdFloat32 armLenA = invArmLenA * dA;
    const hkSimdFloat32 armLenB = invArmLenB * dB;
    hkVector4f armA; armA.setMul(vArmA, invArmLenA);
    hkVector4f armB; armB.setMul(vArmB, invArmLenB);
    armA.setSelect(cmpA, armA, big);
    armB.setSelect(cmpB, armB, big);
    m_armVecA.setXYZ_W(armA, armLenA);
    m_armVecB.setXYZ_W(armB, armLenB);
}
}   // namespace ns_hkpStableBallSocketSchema_setArms
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419deb40  Havok/physics/constraintsolver/jacobian/hkpstableschemas.inl:249
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkpStableStiffSpringSchema_setArms {
#define HK_DISABLE_MATH_CONSTRUCTORS
namespace hkpJacobianSchemaInfo { struct StableStiffSpring {}; }
class hkpStableStiffSpringSchema : public hkpJacobianSchemaInfo::StableStiffSpring
{
public:
    void setArms(hkVector4f const& vArmA, hkVector4f const& vArmB);
    hkVector4f m_data0;
    hkVector4f m_armVecA;
    hkVector4f m_armVecB;
};
// src: PC_PDB_2019 0x1419deb40
void hkpStableStiffSpringSchema::setArms(hkVector4f const& vArmA, hkVector4f const& vArmB)
{
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    const hkVector4f big = hkVector4f::getConstant<HK_QUADREAL_1000>();
    const hkSimdFloat32 armLenA = vArmA.length<3>();
    const hkSimdFloat32 armLenB = vArmB.length<3>();
    const hkVector4fComparison cmpA = armLenA.greater(eps);
    const hkVector4fComparison cmpB = armLenB.greater(eps);
    hkSimdFloat32 invArmLenA; invArmLenA.setReciprocal(armLenA);
    hkSimdFloat32 invArmLenB; invArmLenB.setReciprocal(armLenB);
    hkVector4f dA; dA.setMul(vArmA, invArmLenA);
    hkVector4f dB; dB.setMul(vArmB, invArmLenB);
    dA.setSelect(cmpA, dA, big);
    dB.setSelect(cmpB, dB, big);
    m_armVecA.setXYZ_W(dA, armLenA);
    m_armVecB.setXYZ_W(dB, armLenB);
}
}   // namespace ns_hkpStableStiffSpringSchema_setArms
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419dee60  Havok/physics/constraintsolver/jacobian/hkpstableschemas.inl:89
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpDeformableAngSchema_setPivots {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
// src: PC_PDB_2019 0x1419dee60
// src: Havok 2014.1 SDK hkQuaternionf.inl (setAndNormalize); layout from pack.json
// ref: Ghidra decompile of the Havok 2014 prebuilt hkpInternal (release)
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkpDeformableAngSchema
{
public:
	hkVector4f m_yieldStrengthDiag;
	hkVector4f m_yieldStrengthOffDiag;
	hkVector4f m_ultimateStrengthDiag;
	hkVector4f m_ultimateStrengthOffDiag;
	hkQuaternionf m_coreFromPivotA;
	hkQuaternionf m_coreFromPivotB;
	hkQuaternionf m_pivotFromOffsetA;
	hkQuaternionf m_pivotFromOffsetB;
	void setPivots(const hkRotationf& pivotLocalA, const hkRotationf& pivotLocalB);
};

void hkpDeformableAngSchema::setPivots(const hkRotationf& pivotLocalA, const hkRotationf& pivotLocalB)
{
	m_coreFromPivotA.setAndNormalize(pivotLocalA);
	m_coreFromPivotB.setAndNormalize(pivotLocalB);
}
}   // namespace ns_hkpDeformableAngSchema_setPivots
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419df1e0  Havok/physics/constraintsolver/jacobian/hkpstableschemas.inl:82
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpDeformableLinSchema_setPivots {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkpDeformableLinSchema {
public:
    void setPivots(const hkVector4f& pivotA, const hkVector4f& pivotB);

private:
    hkVector4f m_constraintData[4];
    hkVector4f m_pivotA;
    hkVector4f m_pivotB;
};

// src: PC_PDB_2019 0x1419df1e0
void hkpDeformableLinSchema::setPivots(const hkVector4f& vArmA, const hkVector4f& vArmB)
{
    m_pivotA.setXYZ_W(vArmA, vArmA.length<3>());
    m_pivotB.setXYZ_W(vArmB, vArmB.length<3>());
}
}   // namespace ns_hkpDeformableLinSchema_setPivots
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
