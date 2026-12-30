// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpBuildJacobiansFromAtoms in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>
#include "shared/hkpSolverResults.h"
#include "types/hkpConstraintAtom.h"
#include "types/hkpConstraintMotor.h"

// @f4 0x1419da4b0  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:1401
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NpJacobianBuilder_buildJacobianFromRackAndPinionAtom {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

struct hkpRackAndPinionConstraintAtom : hkpConstraintAtom {
  float m_pinionRadiusOrScrewPitch;
  hkBool m_isScrew;
  char m_memOffsetToInitialAngleOffset, m_memOffsetToPrevAngle, m_memOffsetToRevolutionCounter;
};

struct hkpVelocityAccumulator {
  hkUint8 m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;
  __forceinline const hkRotationf& getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkRotationf*>(&m_scratch0);
  }
};

struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps, m_invNumStepsTimesMicroSteps;
  hkPadSpu<float> m_maxConstraintViolationSqrd, m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};
struct hkpConstraintQueryIn : hkpConstraintQueryStepInfo {
  hkPadSpu<const hkpVelocityAccumulator*> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf*> m_transformA, m_transformB;
  hkPadSpu<float> m_tau, m_damping;
};
class hkpJacobianSchema;
class hkpConstraintRuntime;
struct hkpConstraintQueryOut {
  hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
  hkPadSpu<hkpConstraintRuntime*> m_constraintRuntime;
  hkPadSpu<void*> m_constraintRuntimeInMainMemory;
};
struct hkp1Lin2AngJacobian {
  hkVector4f m_linear0, m_angular[2];
};
struct hkpJacobian1dBilateralUserTauSchema {
  hkp1Lin2AngJacobian m_jac;
  float m_tau, m_damping, m_padding[2];

  __forceinline void init1dBilateralUserTau(float tau, float damping) {
    m_tau = tau;
    m_damping = damping;
  }

  __forceinline void setType() {
    // The schema tag occupies the low byte of the biased first component.
    float* header = &m_jac.m_linear0(0);
    *header += FLT_EPSILON;
    *reinterpret_cast<hkUint8*>(this) = 7;
  }
};

namespace hkJacobianBuilder {
static __forceinline hkSimdFloat32 diagonal(const hkVector4f& angularA, const hkVector4f& angularB,
                                            const hkVector4f& invMassA, const hkVector4f& invMassB) {
  hkVector4f inertiaA, inertiaB, linear;
  inertiaA.setMul(angularA, angularA);
  inertiaB.setMul(angularB, angularB);
  inertiaA.mul(invMassA);
  inertiaB.mul(invMassB);
  inertiaA.add(inertiaB);
  linear.setAdd(invMassA, invMassB);
  linear.setMax(linear, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
  inertiaA.setW(linear);
  return inertiaA.horizontalAdd<4>();
}

static __forceinline void buildLinearAndRhs(const hkpVelocityAccumulator* a,
    const hkpVelocityAccumulator* b, const hkVector4f& positionA, const hkVector4f& positionB,
    const hkVector4f& axis, float virtualMass, const float& rhsFactor, hkp1Lin2AngJacobian& jac) {
  hkVector4f armA, armB, crossA, crossB;
  armA.setSub(positionA, a->m_scratch3);
  armB.setSub(positionB, b->m_scratch3);
  crossA.setCross(armA, axis);
  crossB.setCross(axis, armB);
  hkVector4f angularA, angularB;
  angularA._setRotatedDir(a->getCoreFromWorldMatrix(), crossA);
  angularB._setRotatedDir(b->getCoreFromWorldMatrix(), crossB);
  hkSimdFloat32 diag = diagonal(angularA, angularB, a->m_invMasses, b->m_invMasses);
  jac.m_angular[1].setXYZ_W(angularB, diag);
  hkSimdFloat32 mass = hkSimdFloat32::fromFloat(virtualMass);
  mass.div(diag);
  jac.m_angular[0].setXYZ_W(angularA, mass);
  hkVector4f diff;
  diff.setSub(positionB, positionA);
  jac.m_linear0.setW(diff.dot<3>(axis) * hkSimdFloat32::fromFloat(rhsFactor));
}

static __forceinline void buildLinearAndRhsForScrew(const hkpVelocityAccumulator* a,
    const hkpVelocityAccumulator* b, const hkVector4f& positionA, const hkVector4f& positionB,
    const hkVector4f& axis, float rhsFactor, float virtualMass, float pitch, hkp1Lin2AngJacobian& jac) {
  hkVector4f armA, armB, crossA, crossB;
  armA.setSub(positionA, a->m_scratch3);
  armB.setSub(positionB, b->m_scratch3);
  crossA.setCross(armA, axis);
  crossB.setCross(axis, armB);
  hkSimdFloat32 screwPitch = hkSimdFloat32::fromFloat(pitch);
  crossA.addMul(screwPitch, axis);
  crossB.subMul(screwPitch, axis);
  hkVector4f& angularA = jac.m_angular[0];
  angularA._setRotatedDir(a->getCoreFromWorldMatrix(), crossA);
  hkVector4f& angularB = jac.m_angular[1];
  angularB._setRotatedDir(b->getCoreFromWorldMatrix(), crossB);
  hkVector4f rotatedB = angularB;
  hkSimdFloat32 diag = diagonal(jac.m_angular[0], rotatedB, a->m_invMasses, b->m_invMasses);
  jac.m_angular[1].setXYZ_W(rotatedB, diag);
  hkSimdFloat32 mass = hkSimdFloat32::fromFloat(virtualMass) / diag;
  jac.m_angular[0].setW(mass);
  hkVector4f diff;
  diff.setSub(positionB, positionA);
  jac.m_linear0.setW(diff.dot<3>(axis) * hkSimdFloat32::fromFloat(rhsFactor));
}
}

extern const float real_3dcccccd;
extern const float real_324ccccd;
namespace NpJacobianBuilder {
// src: PC_PDB_2019 0x1419da4b0
void buildJacobianFromRackAndPinionAtom(const hkpRackAndPinionConstraintAtom& atom,
    const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB,
    hkpConstraintQueryOut& out) {
  hkpConstraintRuntime* runtime = out.m_constraintRuntime.val();
  float& initialAngleOffset = *reinterpret_cast<float*>(hkAddByteOffset(runtime, atom.m_memOffsetToInitialAngleOffset));
  float& prevAngle = *reinterpret_cast<float*>(hkAddByteOffset(runtime, atom.m_memOffsetToPrevAngle));
  int& revolutionCounter = *reinterpret_cast<int*>(hkAddByteOffset(runtime, atom.m_memOffsetToRevolutionCounter));
  hkpJacobian1dBilateralUserTauSchema* schema =
      reinterpret_cast<hkpJacobian1dBilateralUserTauSchema*>(out.m_jacobianSchemas.val());
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(schema + 1);

  hkVector4f contactPositionA = baseA.getTranslation();
  hkVector4f contactPositionB = baseB.getTranslation();
  hkVector4f pinionRotationAxis = baseA.getRotation().getColumn<0>();
  hkVector4f rackShiftAxis = baseB.getRotation().getColumn<0>();
  hkVector4f arbitraryErrorAxisInWOrB, cross;
  cross.setZero();
  if (!atom.m_isScrew) {
    cross.setCross(rackShiftAxis, pinionRotationAxis);
    hkSimdFloat32 length2 = cross.lengthSquared<3>();
    if (length2 < hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>()) {
      out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(schema);
      return;
    }
    cross.mul(length2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>());
    hkSimdFloat32 f = hkSimdFloat32::fromFloat(atom.m_pinionRadiusOrScrewPitch);
    contactPositionA.addMul(f, cross);
    contactPositionB.addMul(f, cross);
    arbitraryErrorAxisInWOrB = cross;
  } else {
    hkSimdFloat32 cosx;
    cosx.setAbs(pinionRotationAxis.dot<3>(rackShiftAxis));
    const float minCos = real_3dcccccd;
    if (cosx < hkSimdFloat32::fromFloat(minCos)) {
      out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(schema);
      return;
    }
    arbitraryErrorAxisInWOrB = baseB.getRotation().getColumn<1>();
  }

  hkSimdFloat32 sine = baseA.getRotation().getColumn<1>().dot<3>(arbitraryErrorAxisInWOrB);
  hkSimdFloat32 cosine = baseA.getRotation().getColumn<2>().dot<3>(arbitraryErrorAxisInWOrB);
  float computedAngle;
  const float pi = 3.14159265358979323846f;
  hkVector4fUtil::atan2(sine, cosine).store<1>(&computedAngle);
  hkVector4f diff;
  diff.setSub(contactPositionB, contactPositionA);
  float rhs = diff.dot<3>(rackShiftAxis).getReal();
  if (initialAngleOffset == 0) {
    initialAngleOffset = computedAngle - rhs / atom.m_pinionRadiusOrScrewPitch;
    initialAngleOffset = initialAngleOffset == 0 ? real_324ccccd : initialAngleOffset;
    prevAngle = computedAngle;
  }
  if (computedAngle - prevAngle > pi)
    --revolutionCounter;
  if (computedAngle - prevAngle < -pi)
    ++revolutionCounter;
  prevAngle = computedAngle;
  float fullAngle = revolutionCounter * (2.0f * pi);
  fullAngle += computedAngle - initialAngleOffset;
  float f = atom.m_pinionRadiusOrScrewPitch;
  float fullAngularRhs = fullAngle * f;
  {
    hkp1Lin2AngJacobian* __restrict jac = &schema->m_jac;
    jac->m_linear0 = rackShiftAxis;
    if (!atom.m_isScrew) {
      hkVector4f pinionRhsDirection;
      pinionRhsDirection.setCross(pinionRotationAxis, cross);
      fullAngularRhs *= pinionRhsDirection.dot<3>(rackShiftAxis).getReal();
      hkJacobianBuilder::buildLinearAndRhs(in.m_bodyA, in.m_bodyB, contactPositionA,
          contactPositionB, rackShiftAxis, in.m_virtMassFactor, in.m_rhsFactor.ref(), *jac);
    } else {
      fullAngularRhs *= 1.0f / (2.0f * pi);
      hkJacobianBuilder::buildLinearAndRhsForScrew(in.m_bodyA, in.m_bodyB, contactPositionA,
          contactPositionB, rackShiftAxis, in.m_rhsFactor, in.m_virtMassFactor, f, *jac);
    }
    const hkpConstraintQueryStepInfo* __restrict step = &in;
    schema->init1dBilateralUserTau(in.m_tau, in.m_damping);
    float jacRhs = (rhs - fullAngularRhs) * step->m_rhsFactor;
    jac->m_linear0(3) = jacRhs;
  }
  schema->setType();
}
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromRackAndPinionAtom
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419dac30  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:1571
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace ns_NpJacobianBuilder_buildJacobianFromCogWheelAtom {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

// src: Havok 2014.1.0 SDK, Physics/Constraint/Atom/hkpConstraintAtom.h
struct hkpConstraintAtom
{
    hkUint16 m_type;
};

// src: Havok 2014.1.0 SDK, Physics/Constraint/Atom/hkpConstraintAtom.h (hkpCogWheelConstraintAtom)
struct hkpCogWheelConstraintAtom : public hkpConstraintAtom
{
    hkReal m_cogWheelRadiusA;
    hkReal m_cogWheelRadiusB;
    hkBool m_isScrew;
    hkInt8 m_memOffsetToInitialAngleOffset;
    hkInt8 m_memOffsetToPrevAngle;
    hkInt8 m_memOffsetToRevolutionCounter;
};

struct hkpConstraintRuntime;

// src: Havok 2014.1.0 SDK, Physics/ConstraintSolver/Accumulator/hkpVelocityAccumulator.h
class hkpVelocityAccumulator
{
public:
    hkUint8 m_type;
    hkUint8 m_context;
    hkUint32 m_deactivationClass;
    hkReal m_gravityFactor;
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
    hkVector4f m_scratch0;
    hkVector4f m_scratch1;
    hkVector4f m_scratch2;
    hkVector4f m_scratch3;

    const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
    const hkRotationf& getCoreFromWorldMatrix() const { return *(const hkRotationf*)&m_scratch0; }
};

// src: Havok 2014.1.0 SDK, Physics/ConstraintSolver/Constraint/hkpConstraintQueryIn.h
class hkpConstraintQueryStepInfo
{
public:
    __declspec(align(16)) hkPadSpu<hkReal> m_subStepDeltaTime;
    hkPadSpu<hkReal> m_microStepDeltaTime;
    hkPadSpu<hkReal> m_subStepInvDeltaTime;
    hkPadSpu<hkReal> m_frameDeltaTime;
    hkPadSpu<hkReal> m_frameInvDeltaTime;
    hkPadSpu<hkReal> m_invNumSteps;
    hkPadSpu<hkReal> m_invNumStepsTimesMicroSteps;
    hkPadSpu<hkReal> m_maxConstraintViolationSqrd;
    hkPadSpu<hkReal> m_rhsFactor;
    hkPadSpu<hkReal> m_virtMassFactor;
    hkPadSpu<hkReal> m_frictionRhsFactor;
};

class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo
{
public:
    __declspec(align(16)) hkPadSpu<const hkpVelocityAccumulator*> m_bodyA;
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyB;
    hkPadSpu<const hkTransformf*> m_transformA;
    hkPadSpu<const hkTransformf*> m_transformB;
    hkPadSpu<hkReal> m_tau;
    hkPadSpu<hkReal> m_damping;
};

class hkpJacobianSchema;

// src: Havok 2014.1.0 SDK, Physics/ConstraintSolver/Constraint/hkpConstraintQueryOut.h
class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
    hkPadSpu<hkpConstraintRuntime*> m_constraintRuntime;
};

// src: Havok 2013 SDK, Physics/ConstraintSolver/Jacobian/hkpJacobianSchema.h
class hkpJacobianSchema
{
public:
    enum SchemaType
    {
        SCHEMA_TYPE_1D_BILATERAL_USER_TAU = 7
    };
    typedef hkEnum<SchemaType, hkInt8> JointSchemaType;

    // src: PC_PDB_2019 0x1418f95a0
    // @f4-second-body 0x1418f95a0
    static __forceinline void setType(hkpJacobianSchema* schema, SchemaType type)
    {
        *reinterpret_cast<hkReal*>(schema) += FLT_EPSILON;
        *reinterpret_cast<JointSchemaType*>(hkAddByteOffset(schema, 0)) = type;
    }
};

// src: Havok 2013 SDK, Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h and .inl
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    __forceinline void setRHS(hkReal v) { m_linear0(3) = v; }
    __forceinline void setRHS(hkSimdFloat32Parameter v) { m_linear0.setComponent<3>(v); }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setComponent<3>(v); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setComponent<3>(v); }

    template<class VEL>
    static __forceinline hkSimdFloat32 computeDiag(hkVector4fParameter jacLinA, hkVector4fParameter jacAngA, hkVector4fParameter jacAngB, const VEL& velAccA, const VEL& velAccB)
    {
        hkVector4f ang0; ang0.setMul(jacAngA, jacAngA);
        hkVector4f ang1; ang1.setMul(jacAngB, jacAngB);

        ang0.mul(velAccA->m_invMasses);
        ang1.mul(velAccB->m_invMasses);
        ang0.add(ang1);

        hkVector4f sm; sm.setAdd(velAccA->m_invMasses, velAccB->m_invMasses);
        sm.setMax(sm, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        ang0.setW(sm);
        hkSimdFloat32 dot = ang0.horizontalAdd<4>();
        return dot;
    }

    __forceinline hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        return computeDiag(m_linear0, m_angular[0], m_angular[1], &mA, &mB);
    }
};

namespace hkpJacobianSchemaInfo { struct BilateralUserTau1D {}; }

class hkpJacobian1dBilateralUserTauSchema : public hkpJacobianSchemaInfo::BilateralUserTau1D
{
public:
    hkp1Lin2AngJacobian m_jac;
    hkReal m_tau;
    hkReal m_damping;
    hkReal m_padding[2];

    // src: PC_PDB_2019 0x1419de730
    // @f4-second-body 0x1419de730
    __forceinline void init1dBilateralUserTau(hkReal tau, hkReal damping)
    {
        m_tau = tau;
        m_damping = damping;
        hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema*>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_BILATERAL_USER_TAU);
    }
};

namespace hkJacobianBuilder
{
    // src: PC_PDB_2019 0x1419dee00
    // @f4-second-body 0x1419dee00
    __forceinline void setJacRhs(hkp1Lin2AngJacobian* __restrict jac, hkReal rhs, hkReal rhsFactor)
    {
        jac->setRHS(rhs * rhsFactor);
    }

    // src: PC_PDB_2019 0x1419ddf20
    // @f4-second-body 0x1419ddf20
    __forceinline void buildLinearAndRhs(const hkpVelocityAccumulator* mA, const hkpVelocityAccumulator* mB, const hkVector4f& positionA, const hkVector4f& positionB, const hkVector4f& direction, const hkReal& rhsFactor, hkReal virtMassFactor, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(positionA, mA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(positionB, mB->getCenterOfMassInWorld());
        {
            hkVector4f cross0; cross0.setCross(massCenterRelative0, direction);
            hkVector4f cross1; cross1.setCross(direction, massCenterRelative1);
            jac->m_angular[0]._setRotatedDir(mA->getCoreFromWorldMatrix(), cross0);
            jac->m_angular[1]._setRotatedDir(mB->getCoreFromWorldMatrix(), cross1);
        }
        hkSimdFloat32 a = jac->getDiag(*mA, *mB);
        jac->setUserValue(a);
        hkSimdFloat32 virtMassFactorSr; virtMassFactorSr.setFromFloat(virtMassFactor);
        virtMassFactorSr.div(a);
        jac->setEffMass(virtMassFactorSr);

        hkVector4f diff; diff.setSub(positionB, positionA);
        hkSimdFloat32 rhsF; rhsF.setFromFloat(rhsFactor);
        hkSimdFloat32 rhs = diff.dot<3>(direction) * rhsF;
        jac->setRHS(rhs);
    }
}

extern const float real_324ccccd;

class NpJacobianBuilder
{
public:
    static void buildJacobianFromCogWheelAtom(const hkpCogWheelConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out);
};

// src: PC_PDB_2019 0x1419dac30
void NpJacobianBuilder::buildJacobianFromCogWheelAtom(const hkpCogWheelConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
{
    hkReal* initialAngleOffset = reinterpret_cast<hkReal*>(hkAddByteOffset(out.m_constraintRuntime.val(), atom.m_memOffsetToInitialAngleOffset));
    hkReal* prevAngle = reinterpret_cast<hkReal*>(hkAddByteOffset(out.m_constraintRuntime.val(), atom.m_memOffsetToPrevAngle));
    int* revolutionCounter = reinterpret_cast<int*>(hkAddByteOffset(out.m_constraintRuntime.val(), atom.m_memOffsetToRevolutionCounter));

    hkpJacobian1dBilateralUserTauSchema* schema = reinterpret_cast<hkpJacobian1dBilateralUserTauSchema*>(out.m_jacobianSchemas.val());
    {
        hkp1Lin2AngJacobian* __restrict jac = &schema->m_jac;
        out.m_jacobianSchemas = hkAddByteOffset(reinterpret_cast<hkpJacobianSchema*>(schema), sizeof(hkpJacobian1dBilateralUserTauSchema));
        hkVector4f contactPositionB = baseB.getTranslation();
        hkVector4f contactPositionA = baseA.getTranslation();

        hkVector4f rotationAxisA = baseA.getColumn<0>();
        hkVector4f rotationAxisB = baseB.getColumn<0>();

        hkVector4f posDiff; posDiff.setSub(contactPositionB, contactPositionA);
        const hkSimdFloat32 posDiffLen2 = posDiff.lengthSquared<3>();

        const hkSimdFloat32 eps2 = hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
        if (posDiffLen2 < eps2)
        {
            out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(schema);
            return;
        }

        hkVector4f crossA; crossA.setCross(posDiff, rotationAxisA);
        hkVector4f crossB; crossB.setCross(rotationAxisB, posDiff);
        hkVector4f radiusVecA; radiusVecA.setCross(rotationAxisA, crossA);
        hkVector4f radiusVecB; radiusVecB.setCross(rotationAxisB, crossB);

        const hkSimdFloat32 lenA2 = radiusVecA.lengthSquared<3>();
        const hkSimdFloat32 lenB2 = radiusVecB.lengthSquared<3>();

        if (lenA2 < eps2 || lenB2 < eps2)
        {
            out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(schema);
            return;
        }

        radiusVecA.mul(lenA2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>());
        radiusVecB.mul(lenB2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>());

        contactPositionA.addMul(hkSimdFloat32::fromFloat(atom.m_cogWheelRadiusA), radiusVecA);
        contactPositionB.addMul(hkSimdFloat32::fromFloat(atom.m_cogWheelRadiusB), radiusVecB);

        const hkSimdFloat32 sinA = baseA.getColumn<1>().dot<3>(radiusVecA);
        const hkSimdFloat32 cosA = baseA.getColumn<2>().dot<3>(radiusVecA);
        const hkSimdFloat32 sinB = baseB.getColumn<1>().dot<3>(radiusVecB);
        const hkSimdFloat32 cosB = baseB.getColumn<2>().dot<3>(radiusVecB);
        hkSimdFloat32 zero; zero.setZero();
        hkVector4f sines; sines.set(sinA, sinB, zero, zero);
        hkVector4f cosines; cosines.set(cosA, cosB, zero, zero);
        hkVector4f a;
        hkVector4fUtil::atan2(sines, cosines, a);
        hkReal computedAngle[2];
        a.store<2>(computedAngle);

        if (initialAngleOffset[0] == 0.0f)
        {
            const hkReal smallAngle = real_324ccccd;
            initialAngleOffset[0] = (computedAngle[0] != 0.0f) ? computedAngle[0] : smallAngle;
            initialAngleOffset[1] = (computedAngle[1] != 0.0f) ? computedAngle[1] : smallAngle;
            prevAngle[0] = computedAngle[0];
            prevAngle[1] = computedAngle[1];
        }

        for (int i = 0; i < 2; i++)
        {
            if (computedAngle[i] - prevAngle[i] > 3.14159265358979f)
            {
                revolutionCounter[i]--;
            }
            if (computedAngle[i] - prevAngle[i] < -3.14159265358979f)
            {
                revolutionCounter[i]++;
            }
        }
        prevAngle[0] = computedAngle[0];
        prevAngle[1] = computedAngle[1];

        hkReal fullAngleA = computedAngle[0] - initialAngleOffset[0] + hkReal(revolutionCounter[0]) * 6.28318530717958f;
        hkReal fullAngleB = computedAngle[1] - initialAngleOffset[1] + hkReal(revolutionCounter[1]) * 6.28318530717958f;
        hkReal fullAngularRhsA = fullAngleA * atom.m_cogWheelRadiusA;
        hkReal fullAngularRhsB = fullAngleB * atom.m_cogWheelRadiusB;

        hkVector4f directionA; directionA.setCross(rotationAxisA, radiusVecA);
        hkVector4f directionB; directionB.setCross(rotationAxisB, radiusVecB);
        hkVector4f direction;
        if (directionA.dot<3>(directionB).isLessEqualZero())
        {
            direction.setSub(directionA, directionB);
            direction.normalize<3>();
        }
        else
        {
            direction.setAdd(directionA, directionB);
            direction.normalize<3>();
            fullAngularRhsB *= -1.0f;
        }

        hkJacobianBuilder::buildLinearAndRhs(in.m_bodyA, in.m_bodyB, contactPositionA, contactPositionB, direction, in.m_rhsFactor.ref(), in.m_virtMassFactor, jac);
        hkReal rhs = fullAngularRhsA + fullAngularRhsB;
        hkJacobianBuilder::setJacRhs(jac, -rhs, in.m_rhsFactor);
    }
    schema->init1dBilateralUserTau(in.m_tau, in.m_damping);
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromCogWheelAtom
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

// @f4 0x1419dc0d0  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:946
namespace ns_NpJacobianBuilder_buildJacobianFromLinMotorAtom_hkpConstraintQueryIn {

// Results the solver wrote for one constraint row.
class hkpSolverResults
{
public:
    hkpSolverResults() : impulse(0.0f), solverData(0.0f) {}

    hkReal impulse;      // guess
    hkReal solverData;   // guess
};

class hkpConstraintQueryIn;

class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkUint8*> jacobians;
    hkPadSpu<hkUint8*> runtime;
};

// Field names below are guesses from how this function uses them.
struct hkpLinMotorConstraintAtom
{
    hkUint16 type;
    hkBool enabled;
    hkUint8 axis;
    hkInt16 initializedOffset;
    hkInt16 previousTargetPositionOffset;
    hkReal targetPosition;
    hkpConstraintMotor* motor;
};

// Type names MotorInput/MotorOutput are guesses (pdb locals motorIn/motorOut).
class MotorInput
{
public:
    hkReal fUnknown00;   // meaning unknown: written by the begin-Jacobian call
    const hkpConstraintQueryIn* queryIn;
    hkpSolverResults previousResults;
    hkReal targetChange;
    hkReal distanceToTarget;
};

class MotorOutput
{
public:
    hkUint64 uiUnknown00;   // meaning unknown
    hkUint64 uiUnknown08;   // meaning unknown
    hkUint64 uiUnknown10;   // meaning unknown
};

// Solver schema record that stands in for a disabled atom's result slot.
struct SkippedResultsSchema
{
    union
    {
        hkUint8 schemaType;
        hkReal value;   // meaning unknown
    };
    hkUint8 numResults;   // guess
    hkUint64 uiUnknown08;   // meaning unknown
};

extern "C" void hk1dLinearVelocityMotorBeginJacobian(const hkVector4f& direction, const hkVector4f& pivot,
                                          const hkpConstraintQueryIn& in, hkUint8* jac,
                                          MotorInput& motorIn);
extern "C" void hkCalcMotorData(const hkpConstraintMotor* motor, const MotorInput* motorIn,
                     MotorOutput* motorOut);
extern "C" void hk1dLinearVelocityMotorCommitJacobian(MotorOutput& motorOut, const hkpConstraintQueryIn& in,
                                           hkUint8* jac, hkpConstraintQueryOut& out);

inline void hkSkipSolverResults(hkpConstraintQueryOut& out)
{
    SkippedResultsSchema* schema = reinterpret_cast<SkippedResultsSchema*>(out.jacobians.val());
    schema->numResults = 2;
    schema->value += FLT_EPSILON;
    schema->schemaType = 3;
    out.jacobians = reinterpret_cast<hkUint8*>(schema + 1);
}

namespace NpJacobianBuilder
{
    // src: PC_PDB_2019 0x1419dc0d0
    template <class IN>
    void buildJacobianFromLinMotorAtom(const hkpLinMotorConstraintAtom* atom, const IN& in,
                                       const hkTransformf& baseA, const hkTransformf& baseB,
                                       hkpConstraintQueryOut& out)
    {
        if (!atom->enabled || !atom->motor)
        {
            hkSkipSolverResults(out);
            return;
        }
        hkpConstraintMotor* motorImage = atom->motor;

        hkUint8* runtime = out.runtime.val();
        hkBool* initialized = reinterpret_cast<hkBool*>(hkAddByteOffset(runtime, atom->initializedOffset));
        hkReal* previousTargetPosition =
            reinterpret_cast<hkReal*>(hkAddByteOffset(runtime, atom->previousTargetPositionOffset));
        if (!*initialized)
        {
            *previousTargetPosition = atom->targetPosition;
        }

        hkUint8* jac = out.jacobians.val();
        const hkVector4f& pivot = baseA.getTranslation();
        MotorInput motorIn;
        hk1dLinearVelocityMotorBeginJacobian(baseB.getColumn(atom->axis), pivot, in, jac, motorIn);

        hkpSolverResults sr = *reinterpret_cast<const hkpSolverResults*>(out.runtime.val());
        motorIn.queryIn = &in;
        motorIn.previousResults = sr;
        motorIn.targetChange = atom->targetPosition - *previousTargetPosition;

        hkVector4f pivotDiff;
        pivotDiff.setSub(pivot, baseB.getTranslation());
        motorIn.distanceToTarget =
            *previousTargetPosition - pivotDiff.dot<3>(baseB.getColumn(atom->axis)).getReal();

        MotorOutput motorOut;
        hkCalcMotorData(motorImage, &motorIn, &motorOut);
        hk1dLinearVelocityMotorCommitJacobian(motorOut, in, jac, out);

        if (atom->targetPosition != *previousTargetPosition || !*initialized)
        {
            *previousTargetPosition = atom->targetPosition;
            *initialized = true;
        }
    }

    template void buildJacobianFromLinMotorAtom<hkpConstraintQueryIn>(
        const hkpLinMotorConstraintAtom*, const hkpConstraintQueryIn&, const hkTransformf&, const hkTransformf&,
        hkpConstraintQueryOut&);
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromLinMotorAtom_hkpConstraintQueryIn

// @f4 0x1419dc290  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:925
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NpJacobianBuilder_buildJacobianFromAngFrictionAtom_hkpConstraintQueryIn {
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

struct hkpAngFrictionConstraintAtom {
  hkUint16 m_type;
  hkUint8 m_isEnabled, m_firstFrictionAxis, m_numFrictionAxes;
  float m_maxFrictionTorque;
  hkUint8 m_padding[4];
  __forceinline int numSolverResults() const { return 2 * m_numFrictionAxes; }
};


union SchemaHeader {
  float value;
  hkUint8 type;
  __forceinline void setType(hkUint8 tag) {
    value += FLT_EPSILON;
    type = tag;
  }
};
struct AngularFrictionSchema {
  hkVector4f angularA;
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

struct SkipSchema {
  SchemaHeader header;
  unsigned char m_resultCount;
  unsigned char m_reserved[11];
};

static __forceinline void _1dAngularFrictionBuildJacobian(const hkpAngFrictionConstraintAtom &afi,
                                                          const hkVector4f *axis,
                                                          const hkpConstraintQueryIn &in,
                                                          hkpConstraintQueryOut &out) {
  const hkUint8 count = afi.m_numFrictionAxes;
  const float torque = afi.m_maxFrictionTorque;
  const hkpSolverResults *result =
      reinterpret_cast<const hkpSolverResults *>(out.m_constraintRuntime.val());
  AngularFrictionSchema *sc =
      reinterpret_cast<AngularFrictionSchema *>(out.m_jacobianSchemas.val());

  hkLong cursor = 0;
  for (int i = 0; i < count; ++i, ++sc, ++cursor) {
    const float virtualMassFactor = 1.0f;
    const hkVector4f &direction = axis[cursor];
    hkVector4f negAxis;
    negAxis.setNeg<4>(direction);
    hkSimdFloat32 effectiveMass = hkSimdFloat32::fromFloat(virtualMassFactor);
    const hkpVelocityAccumulator &a = *in.m_bodyA, &b = *in.m_bodyB;
    sc->angularA._setRotatedDir(a.getCoreFromWorldMatrix(), direction);
    sc->angularB._setRotatedDir(b.getCoreFromWorldMatrix(), negAxis);
    hkVector4f inertiaA, inertiaB;
    inertiaA.setMul(sc->angularA, sc->angularA);
    inertiaB.setMul(sc->angularB, sc->angularB);
    inertiaA.mul(a.m_invMasses);
    inertiaB.mul(b.m_invMasses);
    inertiaA.add(inertiaB);
    hkSimdFloat32 sum = inertiaA.horizontalAdd<3>() + hkSimdFloat32::convert(g_vectorfConstants_35_m128_f32_0);
    effectiveMass.div(sum);
    sc->angularA.setW(effectiveMass);
    const hkSimdFloat32 target = hkSimdFloat32::fromFloat(result[2 * cursor].m_internalSolverData);
    sc->angularB.setW(hkSimdFloat32::fromFloat(in.m_rhsFactor) * target);
    sc->maxImpulse = torque * in.m_microStepDeltaTime;
    sc->axisIndex = i;
    reinterpret_cast<SchemaHeader *>(sc)->setType(14);
  }
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(sc);
}

static __forceinline void hkSkipSolverResults(int numResults, hkpConstraintQueryOut &out) {
  SkipSchema *skip = reinterpret_cast<SkipSchema *>(out.m_jacobianSchemas.val());
  const float header = skip->header.value + FLT_EPSILON;
  skip->header.value = header;
  skip->header.type = 3;
  skip->m_resultCount = static_cast<hkUint8>(numResults);
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(skip + 1);
}

namespace NpJacobianBuilder {
template <class Query>
void buildJacobianFromAngFrictionAtom(const hkpAngFrictionConstraintAtom &, const Query &,
                                      const hkRotationf &, const hkRotationf &, hkpConstraintQueryOut *);

template <>
// src: PC_PDB_2019 0x1419dc290
void buildJacobianFromAngFrictionAtom<hkpConstraintQueryIn>(
    const hkpAngFrictionConstraintAtom &atom, const hkpConstraintQueryIn &in,
    const hkRotationf &baseA, const hkRotationf &baseB, hkpConstraintQueryOut *out) {
  if (atom.m_isEnabled && atom.m_maxFrictionTorque != 0.0f) {
    _1dAngularFrictionBuildJacobian(atom, &baseA.getColumn(atom.m_firstFrictionAxis), in, *out);
  } else {
    hkSkipSolverResults(atom.numSolverResults(), *out);
  }
}

}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromAngFrictionAtom_hkpConstraintQueryIn
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419dc4a0  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:1024
namespace ns_NpJacobianBuilder_buildJacobianFromAngMotorAtom_hkpConstraintQueryIn {
struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime, m_frameDeltaTime,
      m_frameInvDeltaTime, m_invNumSteps, m_invNumStepsTimesMicroSteps,
      m_maxConstraintViolationSqrd, m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};
struct hkpVelocityAccumulator;
struct hkpConstraintQueryIn : hkpConstraintQueryStepInfo {
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau, m_damping;
  hkSimdFloat32 m_maxConstraintViolationSqrd;
};

struct hkpVelocityAccumulator {
  hkUint8 m_type, m_context;
  hkUint32 m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel;
  hkVector4f m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;
  const hkMatrix3f &getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkMatrix3f *>(&m_scratch0);
  }
};
struct hkpConstraintMotor;
struct hkpAngMotorConstraintAtom {
  unsigned short m_type;
  hkBool m_isEnabled;
  hkUint8 m_motorAxis;
  short m_initializedOffset, m_previousTargetAngleOffset, m_correspondingAngLimitSolverResultOffset;
  float m_targetAngle;
  hkpConstraintMotor *m_motor;
};
struct hkpSolverResults {
  float m_impulseApplied, m_internalSolverData;
  hkpSolverResults() : m_impulseApplied(0), m_internalSolverData(0) {}
};
struct hkp1dBilateralConstraintStatus {
  hkPadSpu<float> m_effMass;
};
struct hkpConstraintMotorInput : public hkp1dBilateralConstraintStatus {
  hkPadSpu<const hkpConstraintQueryStepInfo *> m_stepInfo;
  hkpSolverResults m_lastResults;
  hkPadSpu<float> m_deltaTarget, m_positionError;
};
struct hkp1dConstraintMotorInfo {
  hkPadSpu<float> m_targetPosition, m_targetVelocity, m_maxForce, m_minForce, m_tau, m_damping;
};
struct hkpConstraintMotorOutput : hkp1dConstraintMotorInfo {};
struct hkp2AngJacobian {
  hkVector4f m_angular[2];
};
struct hkp1dMotorSolverInfo {
  float m_maxImpulsePerSubstep, m_minImpulsePerSubstep, m_velocity, m_tau, m_damping;
};
struct hkpJacobianSchema {};
struct hkpJacobian1dAngularMotorSchema {
  hkp2AngJacobian m_jac;
  hkp1dMotorSolverInfo m_motorSolverInfo;
  hkUint32 m_motorIndex;
};
struct hkpConstraintRuntime;
struct hkpConstraintQueryOut {
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
  hkPadSpu<hkpConstraintRuntime *> m_constraintRuntime;
  hkPadSpu<void *> m_constraintRuntimeInMainMemory;
};
extern "C" void hkCalcMotorData(const hkpConstraintMotor *, const hkpConstraintMotorInput *,
                                hkpConstraintMotorOutput *);
extern const hkUint8 modulo3Table[];

struct SchemaHeader {
  float m_taggedValue;
  hkUint8 m_numSolverResults;
};
static __forceinline void setSchemaType(char *schema, hkUint8 type) {
  SchemaHeader *header = reinterpret_cast<SchemaHeader *>(schema);
  header->m_taggedValue += FLT_EPSILON;
  *reinterpret_cast<hkUint8 *>(&header->m_taggedValue) = type;
}

static __forceinline void
beginAngularMotor(hkVector4fParameter axis, const hkpVelocityAccumulator &bodyA,
                  const hkpVelocityAccumulator &bodyB, hkp2AngJacobian *jac,
                  hkp1dBilateralConstraintStatus &motorIn, float virtualMassFactor) {

  hkVector4f angularA, angularB, negAxis;
  negAxis.setNeg<4>(axis);
  angularA._setRotatedDir(bodyA.getCoreFromWorldMatrix(), axis);
  angularB._setRotatedDir(bodyB.getCoreFromWorldMatrix(), negAxis);
  jac->m_angular[1] = angularB;
  hkVector4f massA, massB;
  massA.setMul(angularA, angularA);
  massA.mul(bodyA.m_invMasses);
  massB.setMul(angularB, angularB);
  massB.mul(bodyB.m_invMasses);
  massB.add(massA);
  hkSimdFloat32 denominator =
      massB.horizontalAdd<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
  hkSimdFloat32 effMass = hkSimdFloat32::fromFloat(virtualMassFactor);
  effMass.div(denominator);
  angularA.setW(effMass);
  jac->m_angular[0] = angularA;
  motorIn.m_effMass = jac->m_angular[0](3);
}

static __forceinline void _hk1dAngularVelocityMotorCommitJacobian(hkp1dConstraintMotorInfo &info,
                                                                 const hkpConstraintQueryIn &in,
                                                                 hkp2AngJacobian *__restrict jac,
                                                                 hkpConstraintQueryOut &out) {
  jac->m_angular[1](3) = info.m_targetPosition * in.m_subStepInvDeltaTime;
  char *schema = reinterpret_cast<char *>(out.m_jacobianSchemas.val());
  setSchemaType(schema, 15);
  hkpJacobian1dAngularMotorSchema *motor =
      reinterpret_cast<hkpJacobian1dAngularMotorSchema *>(schema);
  // The motor fields follow the two angular rows in the same slot.
  hkp1dMotorSolverInfo *__restrict solver = &motor->m_motorSolverInfo;
  solver->m_maxImpulsePerSubstep = info.m_maxForce * in.m_microStepDeltaTime;
  solver->m_minImpulsePerSubstep = info.m_minForce * in.m_microStepDeltaTime;
  solver->m_velocity = info.m_targetVelocity;
  solver->m_tau = info.m_tau;
  solver->m_damping = info.m_damping;
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(motor + 1);
}

namespace NpJacobianBuilder {
template <class Query>
void buildJacobianFromAngMotorAtom(const hkpAngMotorConstraintAtom &, const Query &,
                                   const hkRotationf &, const hkRotationf &,
                                   hkpConstraintQueryOut *);
template <>
// src: PC_PDB_2019 0x1419dc4a0
void buildJacobianFromAngMotorAtom<hkpConstraintQueryIn>(const hkpAngMotorConstraintAtom &atom,
                                                         const hkpConstraintQueryIn &in,
                                                         const hkRotationf &baseA,
                                                         const hkRotationf &baseB,
                                                         hkpConstraintQueryOut *out) {
  const hkpConstraintMotor *motorImage = atom.m_motor;
  if (!motorImage || !atom.m_isEnabled) {
    char *schema = reinterpret_cast<char *>(out->m_jacobianSchemas.val());
    reinterpret_cast<SchemaHeader *>(schema)->m_numSolverResults = 2;
    setSchemaType(schema, 3);
    out->m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(schema + 16);
    return;
  }
  hkpSolverResults *sr = reinterpret_cast<hkpSolverResults *>(out->m_constraintRuntime.val());
  hkBool &initialized = *hkAddByteOffset(reinterpret_cast<hkBool *>(sr), atom.m_initializedOffset);
  float &previousTargetAngle =
      *hkAddByteOffset(reinterpret_cast<float *>(sr), atom.m_previousTargetAngleOffset);
  const hkVector4f &ca =
      *hkAddByteOffset(&baseA.getColumn<0>(), modulo3Table[atom.m_motorAxis + 1]);
  const hkVector4f &la =
      *hkAddByteOffset(&baseB.getColumn<0>(), modulo3Table[atom.m_motorAxis + 2]);

  hkSimdFloat32 sinx = ca.dot<3>(la);
  hkVector4f cosCheck;
  cosCheck.setCross(la, baseB.getColumn(atom.m_motorAxis));
  hkSimdFloat32 cosx = ca.dot<3>(cosCheck);
  hkSimdFloat32 angle;
  angle.m_real = hkMath::quadAtan2(sinx.m_real, cosx.m_real);

  // Unwrap the angle relative to the previous limit result.
  if (atom.m_correspondingAngLimitSolverResultOffset) {
    float lastAngle =
        hkAddByteOffset(sr, atom.m_correspondingAngLimitSolverResultOffset)->m_internalSolverData *
        -1.0f;
    hkSimdFloat32 turns;
    hkVector4UtilImpl<float>::toRange(angle - hkSimdFloat32::fromFloat(lastAngle),
                                      hkSimdFloat32::getConstant<HK_QUADREAL_PI>(),
                                      hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>(), turns);
    angle.subMul(turns, hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>());
  }
  float computedAngle;
  angle.store<1>(&computedAngle);
  if (!initialized)
    previousTargetAngle = computedAngle;

  // The runtime owns the previous results. The new Jacobian occupies the output stream.
  hkpConstraintMotorOutput motorOut;
  hkpConstraintMotorInput motorIn;
  {
    const hkpVelocityAccumulator &bodyA = *in.m_bodyA.val();
    const hkpVelocityAccumulator &bodyB = *in.m_bodyB.val();
    float virtualMassFactor = 1.0f;
    hkp2AngJacobian *__restrict jac =
        reinterpret_cast<hkp2AngJacobian *>(out->m_jacobianSchemas.val());
    const hkVector4f &axis = baseA.getColumn(atom.m_motorAxis);
    beginAngularMotor(axis, bodyA, bodyB, jac, motorIn, virtualMassFactor);
    motorIn.m_stepInfo = &in;
    const hkpSolverResults *__restrict lastResults = sr;
    motorIn.m_lastResults = *lastResults;
    motorIn.m_deltaTarget = atom.m_targetAngle - previousTargetAngle;
    motorIn.m_positionError = previousTargetAngle - computedAngle;
    hkCalcMotorData(motorImage, &motorIn, &motorOut);
    _hk1dAngularVelocityMotorCommitJacobian(motorOut, in, jac, *out);
  }
  if (atom.m_targetAngle != previousTargetAngle || !initialized) {
    previousTargetAngle = atom.m_targetAngle;
    initialized = true;
  }
}
} // namespace NpJacobianBuilder
}   // namespace ns_NpJacobianBuilder_buildJacobianFromAngMotorAtom_hkpConstraintQueryIn

// @f4 0x1419dca40  Havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms.hxx:1132
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_NpJacobianBuilder_buildJacobianFromRagdollMotorAtom_hkpConstraintQueryIn {
// src: PC_PDB_2019 0x1419dca40
// src: Havok 2014.1 SDK (hkpConstraintAtom.h, hkpConstraintQueryIn.h, hkpConstraintQueryOut.h, hkpMotorConstraintInfo.h, hkpInternalConstraintUtils.h)
// src: Havok 2013.2 SDK (hkpJacobianElement.h, hkpJacobianElement.inl, hkpJacobianSchema.h, hkpSolverInfo.h, hkpSolverResults.h, hkpVelocityAccumulator.h)
// src: fnv_decomp hkpbuildjacobianfromatoms.cpp (case19 in 0x00d6f460)

#ifndef HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

// Using HK_REAL_EPSILON (1.192092896e-07F) per Havok 2013.2 hkpJacobianSchema.h:182

class hkpConstraintMotor;
// src: Havok 2013 SDK, Physics/ConstraintSolver/Jacobian/hkpJacobianSchema.h
class hkpJacobianSchema
{
public:
    enum SchemaType
    {
        SCHEMA_TYPE_SHIFT_SOLVER_RESULTS_POINTER = 3,
        SCHEMA_TYPE_1D_ANGULAR_MOTOR = 15
    };
    typedef hkEnum<SchemaType, hkInt8> JointSchemaType;

    // src: PC_PDB_2019 0x1418f95a0
    // @f4-second-body 0x1418f95a0
    static __forceinline void setType(hkpJacobianSchema* schema, SchemaType type)
    {
        *reinterpret_cast<hkReal*>(schema) += FLT_EPSILON;
        *reinterpret_cast<JointSchemaType*>(hkAddByteOffset(schema, 0)) = type;
    }
};
struct hkpConstraintRuntime;

class hkpSolverResults
{
public:
    __forceinline hkpSolverResults() { init(); }
    __forceinline void init()
    {
        m_impulseApplied = 0.0f;
        m_internalSolverData = 0.0f;
    }
    hkReal m_impulseApplied;
    hkReal m_internalSolverData;
};

class __declspec(align(16)) hkpVelocityAccumulator
{
public:
    hkEnum<int, hkUint8> m_type;
    hkEnum<int, hkUint8> m_context;
    hkUint32 m_deactivationClass;
    hkReal m_gravityFactor;
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
    hkVector4f m_scratch0;
    hkVector4f m_scratch1;
    hkVector4f m_scratch2;
    hkVector4f m_scratch3;

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const
    {
        return *reinterpret_cast<const hkRotationf*>(&m_scratch0);
    }
};

class hkpConstraintQueryStepInfo
{
public:
    __declspec(align(16)) hkPadSpu<hkReal> m_subStepDeltaTime;
    hkPadSpu<hkReal> m_microStepDeltaTime;
    hkPadSpu<hkReal> m_subStepInvDeltaTime;
    hkPadSpu<hkReal> m_frameDeltaTime;
    hkPadSpu<hkReal> m_frameInvDeltaTime;
    hkPadSpu<hkReal> m_invNumSteps;
    hkPadSpu<hkReal> m_invNumStepsTimesMicroSteps;
    hkPadSpu<hkReal> m_maxConstraintViolationSqrd;
    hkPadSpu<hkReal> m_rhsFactor;
    hkPadSpu<hkReal> m_virtMassFactor;
    hkPadSpu<hkReal> m_frictionRhsFactor;
};

class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo
{
public:
    __declspec(align(16)) hkPadSpu<const hkpVelocityAccumulator*> m_bodyA;
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyB;
    hkPadSpu<const hkTransformf*> m_transformA;
    hkPadSpu<const hkTransformf*> m_transformB;
};

class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
    hkPadSpu<hkpConstraintRuntime*> m_constraintRuntime;
    hkPadSpu<void*> m_constraintRuntimeInMainMemory;
};

struct hkpRagdollMotorConstraintAtom
{
    hkUint16 m_type;
    hkBool m_isEnabled;
    hkUint8 m_pad3;
    hkInt16 m_initializedOffset;
    hkInt16 m_previousTargetAnglesOffset;
    hkUint8 m_pad8[8];
    hkMatrix3f m_target_bRca;
    hkpConstraintMotor* m_motors[3];
};

class hkp1dBilateralConstraintStatus
{
public:
    hkPadSpu<hkReal> m_effMass;
};

class hkp1dConstraintMotorInfo
{
public:
    hkPadSpu<hkReal> m_targetPosition;
    hkPadSpu<hkReal> m_targetVelocity;
    hkPadSpu<hkReal> m_maxForce;
    hkPadSpu<hkReal> m_minForce;
    hkPadSpu<hkReal> m_tau;
    hkPadSpu<hkReal> m_damping;
};

class hkpConstraintMotorInput : public hkp1dBilateralConstraintStatus
{
public:
    hkPadSpu<const hkpConstraintQueryStepInfo*> m_stepInfo;
    hkpSolverResults m_lastResults;
    hkPadSpu<hkReal> m_deltaTarget;
    hkPadSpu<hkReal> m_positionError;
};

class hkpConstraintMotorOutput : public hkp1dConstraintMotorInfo
{
};

struct hkp1dMotorSolverInfo
{
    hkReal m_maxImpulsePerSubstep;
    hkReal m_minImpulsePerSubstep;
    hkReal m_velocity;
    hkReal m_tau;
    hkReal m_damping;
};

class hkp2AngJacobian
{
public:
    hkVector4f m_angular[2];

    __forceinline hkReal getInvJacDiag() const { return m_angular[0](3); }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setComponent<3>(v); }
    __forceinline void setAngularRhs(hkReal v) { m_angular[1](3) = v; }

    // src: PC_PDB_2019 0x1419de3b0
    // @f4-second-body 0x1419de3b0
    __forceinline hkSimdFloat32 getAngularDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        hkVector4f ang0; ang0.setMul(m_angular[0], m_angular[0]);
        hkVector4f ang1; ang1.setMul(m_angular[1], m_angular[1]);
        ang0.mul(mA.m_invMasses);
        ang1.mul(mB.m_invMasses);
        ang0.add(ang1);
        const hkSimdFloat32 d = ang0.horizontalAdd<3>();
        return d + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    }
};

// src: PC_PDB_2019 hkpJacobian1dAngularMotorSchema
class __declspec(align(16)) hkpJacobian1dAngularMotorSchema
{
public:
    hkp2AngJacobian m_jac;
    hkp1dMotorSolverInfo m_motorSolverInfo;
    hkUint32 m_motorIndex;

    // src: PC_PDB_2019 0x1419de710
    // @f4-second-body 0x1419de710
    __forceinline hkp1dMotorSolverInfo& init1dAngularMotor()
    {
        hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema*>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_ANGULAR_MOTOR);
        return m_motorSolverInfo;
    }
};

// src: PC_PDB_2019 hkpJacobianShiftSolverResultsPointerSchema
class __declspec(align(16)) hkpJacobianShiftSolverResultsPointerSchema
{
public:
    hkUint32 m_padding_1;
    hkUint8 m_numSolverResultsToSkip;
    hkUint32 m_padding2[2];

    // src: PC_PDB_2019 0x1419de830
    // @f4-second-body 0x1419de830
    __forceinline void initShiftSolverResultsPointer(hkUint8 count)
    {
        m_numSolverResultsToSkip = count;
        hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema*>(this), hkpJacobianSchema::SCHEMA_TYPE_SHIFT_SOLVER_RESULTS_POINTER);
    }
};

extern "C" void __cdecl hkCalcMotorData(const hkpConstraintMotor* someMotor, const hkpConstraintMotorInput* input, hkpConstraintMotorOutput* output);

namespace NpJacobianBuilder
{
// src: PC_PDB_2019 0x1419d7b70
// @f4-second-body 0x1419d7b70
__forceinline void hkSkipSolverResults(int numSolverResultsToSkip, hkpConstraintQueryOut& out)
{
    hkpJacobianShiftSolverResultsPointerSchema* s = reinterpret_cast<hkpJacobianShiftSolverResultsPointerSchema*>(out.m_jacobianSchemas.val());
    s->initShiftSolverResultsPointer(static_cast<hkUint8>(numSolverResultsToSkip));
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(s + 1);
}

}

// src: PC_PDB_2019 0x1419322e0
// @f4-second-body 0x1419322e0
__forceinline void hkInternalConstraintUtils_inlineCalcRelativeAngle(
    const hkVector4f& twistAxisAinWorld, const hkVector4f& twistAxisBinWorld,
    const hkVector4f& planeAxisAinWorld, const hkVector4f& planeAxisBinWorld,
    hkVector4f& axisOut, hkPadSpu<hkReal>& angleOut, hkPadSpu<hkReal>& tauMaxOut)
{
    hkVector4f twist_axis_ws;
    twist_axis_ws.setAdd(twistAxisBinWorld, twistAxisAinWorld);

    const hkSimdFloat32 twist_axis_ws_length3 = twist_axis_ws.length<3>();
    if (twist_axis_ws_length3 > hkSimdFloat32::fromFloat(1e-16f))
    {
        const hkSimdFloat32 tauMax = twist_axis_ws_length3 * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
        tauMax.store<1>(reinterpret_cast<hkReal*>(&tauMaxOut));

        hkSimdFloat32 invF;
        invF.setReciprocal(twist_axis_ws_length3);
        twist_axis_ws.mul(invF);
    }
    else
    {
        tauMaxOut = hkReal(0);
        twist_axis_ws = twistAxisBinWorld;
    }

    hkRotationf m_ws_us;
    {
        hkVector4f& c0 = m_ws_us.getColumn(0);
        hkVector4f& c1 = m_ws_us.getColumn(1);
        hkVector4f& c2 = m_ws_us.getColumn(2);
        c0 = twist_axis_ws;
        c1.setCross(twist_axis_ws, planeAxisBinWorld);
        c2.setCross(c1, c0);
    }

    hkSimdFloat32 d1 = m_ws_us.getColumn<1>().dot<3>(planeAxisAinWorld);
    hkSimdFloat32 d2 = m_ws_us.getColumn<2>().dot<3>(planeAxisAinWorld);
    hkSimdFloat32 a = hkVector4Util::atan2(d1, d2);
    a.store<1>(reinterpret_cast<hkReal*>(&angleOut));
    axisOut = twist_axis_ws;
}

namespace hkJacobianBuilder
{
    // src: PC_PDB_2019 0x1419dde40
    // @f4-second-body 0x1419dde40
    __forceinline void buildAngularJacobian(const hkpVelocityAccumulator* bodyA, const hkpVelocityAccumulator* bodyB, const hkVector4f& directionOfConstraint, hkReal factor, hkp2AngJacobian* __restrict jac)
    {
        hkVector4f negDir;
        negDir.setNeg<4>(directionOfConstraint);
        hkVector4f a0;
        a0._setRotatedDir(bodyA->getCoreFromWorldMatrix(), directionOfConstraint);
        hkVector4f a1;
        a1._setRotatedDir(bodyB->getCoreFromWorldMatrix(), negDir);

        jac->m_angular[0] = a0;
        jac->m_angular[1] = a1;
        const hkSimdFloat32 diag = jac->getAngularDiag(*bodyA,*bodyB);
        hkSimdFloat32 invJacDiag;
        invJacDiag.setFromFloat(factor);
        invJacDiag.div(diag);
        jac->setEffMass(invJacDiag);
    }
}

namespace NpJacobianBuilder
{
// src: PC_PDB_2019 0x1419d7a40
// @f4-second-body 0x1419d7a40
__forceinline void _hk1dAngularVelocityMotorBeginJacobian(
    hkVector4fParameter directionOfConstraint, const hkpConstraintQueryIn& in,
    hkp2AngJacobian* __restrict jac, hkp1dBilateralConstraintStatus& statusOut)
{
    const hkpVelocityAccumulator* bodyB = in.m_bodyB;
    hkJacobianBuilder::buildAngularJacobian(in.m_bodyA, bodyB, directionOfConstraint, 1.0f, jac);
    statusOut.m_effMass = jac->getInvJacDiag();
}

// src: PC_PDB_2019 0x1419dd9f0
// @f4-second-body 0x1419dd9f0
__forceinline void _hk1dAngularVelocityMotorCommitJacobian(
    hkp1dConstraintMotorInfo& info, const hkpConstraintQueryIn& in,
    hkp2AngJacobian* __restrict jac, hkpConstraintQueryOut& out)
{
    const hkReal rhs = info.m_targetPosition * in.m_subStepInvDeltaTime;
    jac->setAngularRhs(rhs);
    hkpJacobian1dAngularMotorSchema* __restrict schema = reinterpret_cast<hkpJacobian1dAngularMotorSchema*>(out.m_jacobianSchemas.val());
    hkp1dMotorSolverInfo* __restrict solver = &schema->init1dAngularMotor();
    solver->m_maxImpulsePerSubstep = info.m_maxForce * in.m_microStepDeltaTime;
    solver->m_minImpulsePerSubstep = info.m_minForce * in.m_microStepDeltaTime;
    solver->m_velocity = info.m_targetVelocity;
    solver->m_tau = info.m_tau;
    solver->m_damping = info.m_damping;
    out.m_jacobianSchemas = hkAddByteOffset(reinterpret_cast<hkpJacobianSchema*>(schema), sizeof(hkpJacobian1dAngularMotorSchema));
}

// src: PC_PDB_2019 0x1419dca40
template <typename QueryIn>
void buildJacobianFromRagdollMotorAtom(
    const hkpRagdollMotorConstraintAtom& atom, const QueryIn& in,
    const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out);

template <>
void buildJacobianFromRagdollMotorAtom<hkpConstraintQueryIn>(
    const hkpRagdollMotorConstraintAtom& atom, const hkpConstraintQueryIn& in,
    const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
{
    if (atom.m_isEnabled)
    {
        hkBool* initialized = hkAddByteOffset(reinterpret_cast<hkBool*>(out.m_constraintRuntime.val()), atom.m_initializedOffset);
        hkReal* previousTargetAngles = hkAddByteOffset(reinterpret_cast<hkReal*>(out.m_constraintRuntime.val()), atom.m_previousTargetAnglesOffset);

        hkMatrix3f targetFrameW;
        hkMatrix3f_setMulMat3Mat3(&targetFrameW, in.m_transformB->getRotation(), atom.m_target_bRca);

        hkpConstraintMotorInput motorIn;
        motorIn.m_stepInfo = &in;

        int twistAxisIndex[3] = { 0, 1, 2 };
        int planeAxisIndex[3] = { 1, 0, 0 };

        for (int m = 0; m < 3; ++m)
        {
            hkpConstraintMotor* motorImage = atom.m_motors[m];
            if (motorImage)
            {
                const hkVector4f& twistAxisA = baseA.getColumn(twistAxisIndex[m]);
                const hkVector4f& planeAxisA = baseA.getColumn(planeAxisIndex[m]);
                hkVector4f axis;
                hkPadSpu<hkReal> currentAngle;
                hkPadSpu<hkReal> maxTau;
                hkInternalConstraintUtils_inlineCalcRelativeAngle(
                    twistAxisA, baseB.getColumn(twistAxisIndex[m]),
                    planeAxisA, baseB.getColumn(planeAxisIndex[m]),
                    axis, currentAngle, maxTau);

                hkPadSpu<hkReal> targetAngle;
                hkInternalConstraintUtils_inlineCalcRelativeAngle(
                    targetFrameW.getColumn(twistAxisIndex[m]), baseB.getColumn(twistAxisIndex[m]),
                    targetFrameW.getColumn(planeAxisIndex[m]), baseB.getColumn(planeAxisIndex[m]),
                    axis, targetAngle, maxTau);

                if (!initialized[m])
                {
                    previousTargetAngles[m] = currentAngle;
                    initialized[m] = true;
                }

                {
                    hkp2AngJacobian* __restrict jac = reinterpret_cast<hkp2AngJacobian*>(out.m_jacobianSchemas.val());
                    _hk1dAngularVelocityMotorBeginJacobian(axis, in, jac, motorIn);
                }
                hkpJacobian1dAngularMotorSchema* __restrict motorSchema = reinterpret_cast<hkpJacobian1dAngularMotorSchema*>(out.m_jacobianSchemas.val());
                hkpConstraintRuntime* runtime = out.m_constraintRuntime.val();
                hkpSolverResults* __restrict sr = reinterpret_cast<hkpSolverResults*>(runtime);
                motorSchema->m_motorIndex = m;
                motorIn.m_lastResults = sr[2 * m];
                motorIn.m_deltaTarget = targetAngle - previousTargetAngles[m];
                motorIn.m_positionError = previousTargetAngles[m] - currentAngle;
                hkpConstraintMotorOutput motorOut;
                hkCalcMotorData(motorImage, &motorIn, &motorOut);
                _hk1dAngularVelocityMotorCommitJacobian(motorOut, in, &motorSchema->m_jac, out);
                if (previousTargetAngles[m] != targetAngle)
                {
                    previousTargetAngles[m] = targetAngle;
                }
            }
            else
            {
                hkSkipSolverResults(2, out);
            }
        }
    }
    else
    {
        hkSkipSolverResults(6, out);
    }
}
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromRagdollMotorAtom_hkpConstraintQueryIn
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
