// Vehicle friction solver: builds the per-axle friction Jacobians and effective
// masses, applies the delayed forward impulse, computes the slip velocities and
// right-hand sides for the two axles, couples the side forces through the
// inverse mass matrix, clips the impulses, and applies the resulting forward
// and side impulses to the chassis and ground velocities.
//
// src: Havok 2014.1.0 SDK, Physics/ConstraintSolver/VehicleFriction/hkpVehicleFrictionSolver.h
// src: Havok 2014.1.0 SDK, Physics/ConstraintSolver/VehicleFriction/hkpVehicleFriction.h
// src: PDB 1.10.155 (class, member and parameter names, layouts)

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"
#include <float.h>
#include "shared/hkpVehicleFrictionStatus.h"
#include "types/hkpSolverElemTemp.h"

// src: Havok 2014.1.0 SDK, Physics/ConstraintSolver/VehicleFriction/hkpVehicleFriction.h
struct hkpVehicleStepInfo
{
    float m_deltaTime;
    float m_invDeltaTime;
};

// src: Havok 2014.1.0 SDK, Physics/ConstraintSolver/VehicleFriction/hkpVehicleFriction.h
class hkpVehicleFrictionDescription : public hkReferencedObject
{
public:
    struct AxisDescription
    {
        float m_frictionCircleYtab[16];
        float m_xStep;
        float m_xStart;
        float m_wheelSurfaceInertia;
        float m_wheelSurfaceInertiaInv;
        float m_wheelChassisMassRatio;
        float m_wheelRadius;
        float m_wheelRadiusInv;
        float m_wheelDownForceFactor;
        float m_wheelDownForceSumFactor;
    };

    float m_wheelDistance;
    float m_chassisMassInv;
    AxisDescription m_axleDescr[2];
};


// src: Havok 2014.1.0 SDK, Physics/ConstraintSolver/Accumulator/hkpVelocityAccumulator.h
class hkpVelocityAccumulator
{
public:
    enum hkpAccumulatorType
    {
        HK_RIGID_BODY,
        HK_KEYFRAMED_RIGID_BODY,
        HK_NO_GRAVITY_RIGID_BODY,
        HK_END
    };
    enum hkpAccumulatorContext
    {
        ACCUMULATOR_CONTEXT_BUILD_JACOBIANS,
        ACCUMULATOR_CONTEXT_SOLVER,
    };

    hkEnum<hkpAccumulatorType, hkUint8> m_type;
    hkEnum<hkpAccumulatorContext, hkUint8> m_context;
    hkUint32 m_deactivationClass;
    hkReal m_gravityFactor;
    hkVector4 m_linearVel;
    hkVector4 m_angularVel;
    hkVector4 m_invMasses;

    const hkVector4& getCenterOfMassInWorld() const
    {
        return m_scratch3;
    }

    const hkRotation& getCoreFromWorldMatrix() const
    {
        return *(const hkRotation*)&m_scratch0;
    }

    hkVector4 m_scratch0;
    hkVector4 m_scratch1;
    hkVector4 m_scratch2;
    hkVector4 m_scratch3;
};

// src: Havok 2014.1.0 SDK, Physics/ConstraintSolver/VehicleFriction/hkpVehicleFrictionSolver.h
struct hkpVehicleFrictionSolverAxleParams
{
    hkVector4 m_contactPointWs;
    hkVector4 m_constraintNormalWs;
    hkVector4 m_forwardDirWs;
    hkpVelocityAccumulator* m_groundObject;
    hkpVelocityAccumulator* m_groundObjectAtLastIntegration;
    float m_frictionCoefficient;
    float m_viscosityFrictionCoefficient;
    float m_maxFrictionCoefficient;
    float m_wheelDownForce;
    float m_forwardForce;
    float m_slipVelocityFactor;
    unsigned char m_wheelFixed;
};

// src: Havok 2014.1.0 SDK, Physics/ConstraintSolver/VehicleFriction/hkpVehicleFrictionSolver.h
struct hkpVehicleFrictionSolverParams
{
    hkpVehicleFrictionSolverAxleParams m_axleParams[2];
    float m_maxVelocityForPositionalFriction;
    hkpVelocityAccumulator m_chassis;
    hkpVelocityAccumulator m_chassisAtLastIntegration;
};

// src: PDB 1.10.155 (class and members); Havok 2013.2.0 SDK, Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h
class hkp1Lin2AngJacobian
{
public:
    hkVector4 m_linear0;
    hkVector4 m_angular[2];

    hkReal getEffMass() const { return m_angular[0](3); }
    void setEffMass(hkSimdRealParameter v) { m_angular[0].setComponent<3>(v); }
    hkReal getUserValue() const { return m_angular[1](3); }
    void setUserValue(hkSimdRealParameter v) { m_angular[1].setComponent<3>(v); }

    template <class VEL>
    static hkSimdReal computeDiag(hkVector4Parameter jacLinA, hkVector4Parameter jacAngA, hkVector4Parameter jacAngB, const VEL& velAccA, const VEL& velAccB);
    hkSimdReal getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const;
    hkSimdReal getNonDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB, const hkp1Lin2AngJacobian& jacB) const;
    hkSimdReal getNonDiagSameObjects(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB, const hkp1Lin2AngJacobian& jacB) const;
    hkSimdReal getNonDiagDifferentObjects(const hkpVelocityAccumulator& mA, const hkp1Lin2AngJacobian& jacB) const;
};

// src: Havok 2013.2.0 SDK, Physics/ConstraintSolver/Jacobian/hkpJacobianElement.inl
template <class VEL>
// Q14: forced inline, kept for the bytes; 3815 B with it (exact), 3879 B without it with 3540 bytes differing
__forceinline hkSimdReal hkp1Lin2AngJacobian::computeDiag(hkVector4Parameter jacLinA, hkVector4Parameter jacAngA, hkVector4Parameter jacAngB, const VEL& velAccA, const VEL& velAccB)
{
    hkVector4 angularA; angularA.setMul(jacAngA, jacAngA);
    hkVector4 angularB; angularB.setMul(jacAngB, jacAngB);
    angularA.mul(velAccA->m_invMasses);
    angularB.mul(velAccB->m_invMasses);
    angularA.add(angularB);
    hkVector4 massSum; massSum.setAdd(velAccA->m_invMasses, velAccB->m_invMasses);
    massSum.setMax(massSum, hkVector4::getConstant<HK_QUADREAL_EPS_SQRD>());
    angularA.setW(massSum);
    hkSimdReal diag = angularA.horizontalAdd<4>();
    return diag;
}

// src: Havok 2013.2.0 SDK, Physics/ConstraintSolver/Jacobian/hkpJacobianElement.inl
// Q14: forced inline, kept for the bytes; 3815 B with it (exact), 3767 B without it with 3536 bytes differing
__forceinline hkSimdReal hkp1Lin2AngJacobian::getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
{
    return computeDiag(m_linear0, m_angular[0], m_angular[1], &mA, &mB);
}

// src: Havok 2013.2.0 SDK, Physics/ConstraintSolver/Jacobian/hkpJacobianElement.inl
// Q14: forced inline, kept for the bytes; 3815 B with it (exact), 3666 B without it with 3402 bytes differing
__forceinline hkSimdReal hkp1Lin2AngJacobian::getNonDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB, const hkp1Lin2AngJacobian& jacB) const
{
    const hkp1Lin2AngJacobian& jac = *this;
    hkVector4 linear; linear.setMul(jac.m_linear0, jacB.m_linear0);
    hkVector4 angularA; angularA.setMul(jac.m_angular[0], jacB.m_angular[0]);
    hkVector4 angularB; angularB.setMul(jac.m_angular[1], jacB.m_angular[1]);
    hkVector4 invMassA; invMassA.setBroadcast<3>(mA.m_invMasses);
    hkVector4 invMassB; invMassB.setBroadcast<3>(mB.m_invMasses);
    hkVector4 linearA; linearA.setMul(invMassA, linear);
    hkVector4 linearB; linearB.setMul(invMassB, linear);
    angularA.mul(mA.m_invMasses);
    angularB.mul(mB.m_invMasses);
    linearA.add(linearB);
    angularA.add(angularB);
    angularA.add(linearA);
    hkSimdReal nonDiag = angularA.horizontalAdd<3>();
    return nonDiag;
}

// src: Havok 2013.2.0 SDK, Physics/ConstraintSolver/Jacobian/hkpJacobianElement.inl
// Q14: forced inline, kept for the bytes; 3815 B with it (exact), 3666 B without it with 3388 bytes differing
__forceinline hkSimdReal hkp1Lin2AngJacobian::getNonDiagSameObjects(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB, const hkp1Lin2AngJacobian& jacB) const
{
    return getNonDiag(mA, mB, jacB);
}

// src: Havok 2013.2.0 SDK, Physics/ConstraintSolver/Jacobian/hkpJacobianElement.inl
// Q14: forced inline, kept for the bytes; 3815 B with it (exact), 3682 B without it with 3387 bytes differing
__forceinline hkSimdReal hkp1Lin2AngJacobian::getNonDiagDifferentObjects(const hkpVelocityAccumulator& mA, const hkp1Lin2AngJacobian& jacB) const
{
    const hkp1Lin2AngJacobian& jac = *this;
    hkVector4 linear; linear.setMul(jac.m_linear0, jacB.m_linear0);
    hkVector4 angularA; angularA.setMul(jac.m_angular[0], jacB.m_angular[0]);
    hkVector4 invMassA; invMassA.setBroadcast<3>(mA.m_invMasses);
    hkVector4 linearA; linearA.setMul(invMassA, linear);
    angularA.mul(mA.m_invMasses);
    angularA.add(linearA);
    hkSimdReal nonDiag = angularA.horizontalAdd<3>();
    return nonDiag;
}

namespace hkJacobianBuilder
{
    // src: PDB 1.10.155 (name and parameters)
    // Q14: forced inline, kept for the bytes; 3815 B with it (exact), 3310 B without it with 3071 bytes differing
    __forceinline void buildLinearJacobian(const hkpVelocityAccumulator* opaA, const hkpVelocityAccumulator* opaB, hkVector4Parameter position, hkVector4Parameter direction, hkReal invJacFactor, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4 relativeA; relativeA.setSub(position, opaA->getCenterOfMassInWorld());
        hkVector4 relativeB; relativeB.setSub(position, opaB->getCenterOfMassInWorld());

        hkVector4 momentA; momentA.setCross(relativeA, direction);
        hkVector4 momentB; momentB.setCross(direction, relativeB);

        jac->m_angular[0]._setRotatedDir(opaA->getCoreFromWorldMatrix(), momentA);
        jac->m_angular[1]._setRotatedDir(opaB->getCoreFromWorldMatrix(), momentB);

        hkSimdReal diag = jac->getDiag(*opaA, *opaB);
        jac->setUserValue(diag);

        hkSimdReal effMass; effMass.setFromFloat(invJacFactor);
        effMass.div(diag);
        jac->setEffMass(effMass);
    }

    // src: PDB 1.10.155 (name and parameters)
    inline hkReal getNonDiagSameObjects(const hkpVelocityAccumulator* opaA, const hkpVelocityAccumulator* opaB, hkp1Lin2AngJacobian& last, hkp1Lin2AngJacobian& other)
    {
        return last.getNonDiagSameObjects(*opaA, *opaB, other).getReal();
    }

    // src: PDB 1.10.155 (name and parameters)
    inline hkReal getNonDiagDifferentObjects(const hkpVelocityAccumulator* opaA, hkp1Lin2AngJacobian& last, hkp1Lin2AngJacobian& other)
    {
        return last.getNonDiagDifferentObjects(*opaA, other).getReal();
    }
}


namespace hkSolver
{
    // src: PDB 1.10.155 (name and parameters)
    template <typename VEL>
    inline hkSimdReal getVelocity(const hkp1Lin2AngJacobian& jac, const VEL* __restrict mA, const VEL* __restrict mB)
    {
        hkVector4 linear; linear.setSub(mA->m_linearVel, mB->m_linearVel);
        hkVector4 angularA; angularA.setMul(mA->m_angularVel, jac.m_angular[0]);
        hkVector4 angularB; angularB.setMul(mB->m_angularVel, jac.m_angular[1]);
        linear.mul(jac.m_linear0);
        angularA.add(angularB);
        angularA.add(linear);
        hkSimdReal velocity = angularA.horizontalAdd<3>();
        return velocity;
    }

    // src: PDB 1.10.155 (name and parameters)
    template <typename VEL>
    inline void applyImpulse(hkSimdRealParameter imp, const hkp1Lin2AngJacobian& jac, VEL* __restrict mA, VEL* __restrict mB, hkpSolverElemTemp* __restrict sr)
    {
        hkVector4 impulseA; impulseA.setMul(imp, mA->m_invMasses);
        hkVector4 impulseB; impulseB.setMul(imp, mB->m_invMasses);

        hkVector4 linearA; linearA.setBroadcast<3>(impulseA);
        hkVector4 linearB; linearB.setBroadcast<3>(impulseB);

        linearA.mul(jac.m_linear0);
        linearB.mul(jac.m_linear0);

        mA->m_linearVel.add(linearA);
        mB->m_linearVel.sub(linearB);

        impulseA.mul(jac.m_angular[0]);
        impulseB.mul(jac.m_angular[1]);

        hkSimdReal impulseSum; impulseSum.load<1>(&sr->m_impulseApplied);

        hkVector4& angularVelA = mA->m_angularVel;
        hkVector4& angularVelB = mB->m_angularVel;

        angularVelA.add(impulseA);
        angularVelB.add(impulseB);

        impulseSum = impulseSum + imp;
        impulseSum.store<1>(&sr->m_impulseApplied);
    }
}

// src: PDB 1.10.155 (class and members)
struct hkpVehicleFrictionAxisTmp
{
    hkp1Lin2AngJacobian m_forwardJac;
    hkp1Lin2AngJacobian m_sideJac;
    float m_forward_vel;
    float m_forwardSlipVel;
    float m_sideSlipVel;
    float m_wheel_down_force;
    float m_sideVirtMass;
    float m_invSideVirtMass;
    float m_wheelForwardVirtMass;
    float m_invWheelForwardVirtMass;
    float m_forwardImpulse;
    float m_sideImpulse;
    float m_maxForwardImpulse;
    float m_maxSideImpulse;
    float m_invMaxForwardImpulse;
    float m_invMaxSideImpulse;
    float m_restForwardSlipImpulse;
};

// src: PDB 1.10.155 (name and parameters)
static inline void hkVehicleFrictionSolverCalcRelativeForces(const hkpVehicleFrictionAxisTmp& axis, hkpVehicleFrictionStatus::AxisStatus& status)
{
    status.m_relativeSideForce = axis.m_invMaxSideImpulse * axis.m_sideImpulse;
    status.m_relativeForwardForce = axis.m_invMaxForwardImpulse * axis.m_forwardImpulse;
}

// src: PDB 1.10.155 hkCalculateFrictionalEllipsoidScale (the shared map spells its first parameter's type FrictionAxisDesc)
// @f4-second-body 0x142012970
static void hkCalculateFrictionalEllipsoidScale(const hkpVehicleFrictionDescription::AxisDescription& adesc, hkReal xs, hkReal ys, hkReal& scaleXOut, hkReal& scaleYOut)
{
    hkReal curX = adesc.m_xStart * xs;
    hkReal curY;
    hkReal curLength;
    hkReal prevX = 0.0f;
    hkReal prevY = 0.0f;
    hkReal prevLength = 0.0f;
    int segment = 0;
    while (true)
    {
        curY = adesc.m_frictionCircleYtab[segment] * ys;
        curLength = curX * curX + curY * curY;
        if (curLength > 1.0f || ++segment >= 16)
        {
            break;
        }
        prevX = curX;
        prevY = curY;
        prevLength = curLength;
        curX *= adesc.m_xStep;
    }

    curLength = hkMath::sqrt(curLength) - 1.0f;
    prevLength = hkMath::sqrt(prevLength) - 1.0f;
    hkReal range = curLength - prevLength;
    if (hkMath::equal(range, 0.0f, FLT_EPSILON))
    {
        range = FLT_EPSILON;
    }
    const hkReal invRange = 1.0f / range;
    const hkReal curWeight = -prevLength * invRange;
    const hkReal prevWeight = curLength * invRange;
    scaleXOut = hkMath::clamp(curX * curWeight + prevX * prevWeight, -1.1f, 1.1f);
    scaleYOut = hkMath::clamp(curY * curWeight + prevY * prevWeight, -1.1f, 1.1f);
}

// @f4-second-body 0x142012b40
static void hkVehicleFrictionSolverClipImpulse(const hkpVehicleFrictionSolverAxleParams* apar, hkpVehicleFrictionAxisTmp* atmp, const hkpVehicleFrictionDescription::AxisDescription* adesc, hkpVehicleFrictionStatus::AxisStatus* astatus)
{
    // the limit is a little under the square root of the largest float, so the squares below stay finite
    const hkReal relativeSide = hkMath::clamp(atmp->m_sideImpulse * atmp->m_invMaxSideImpulse, -1.8446726e19f, 1.8446726e19f);
    const hkReal relativeForward = hkMath::clamp(atmp->m_forwardImpulse * atmp->m_invMaxForwardImpulse, -1.8446726e19f, 1.8446726e19f);
    astatus->m_relativeSideForce = relativeSide;
    astatus->m_relativeForwardForce = relativeForward;

    if (relativeSide * relativeSide + relativeForward * relativeForward < 1.0f)
    {
        atmp->m_restForwardSlipImpulse = 0.0f;
        return;
    }

    hkReal scaleX;
    hkReal scaleY;
    hkCalculateFrictionalEllipsoidScale(*adesc, relativeSide, relativeForward, scaleX, scaleY);
    const hkReal newSideImpulse = scaleX * atmp->m_maxSideImpulse;
    const hkReal newForwardImpulse = scaleY * atmp->m_maxForwardImpulse;
    const hkReal restSideImpulse = atmp->m_sideImpulse - newSideImpulse;
    atmp->m_sideImpulse = newSideImpulse;
    atmp->m_restForwardSlipImpulse = atmp->m_forwardImpulse - newForwardImpulse;
    atmp->m_forwardImpulse = newForwardImpulse;

    hkReal groundSpeedSqr = atmp->m_forward_vel * atmp->m_forward_vel + atmp->m_sideSlipVel * atmp->m_sideSlipVel;
    if (hkMath::equal(groundSpeedSqr, 0.0f, FLT_EPSILON))
    {
        groundSpeedSqr = FLT_EPSILON;
    }
    const hkReal invGroundSpeedSqr = 1.0f / groundSpeedSqr;
    const hkReal forwardEnergy = atmp->m_restForwardSlipImpulse * atmp->m_invWheelForwardVirtMass * atmp->m_maxForwardImpulse;
    const hkReal sideEnergy = restSideImpulse * atmp->m_invSideVirtMass * atmp->m_maxSideImpulse;
    const hkReal energySqr = forwardEnergy * forwardEnergy + sideEnergy * sideEnergy;
    astatus->m_skid_energy_density = hkMath::sqrt(energySqr * invGroundSpeedSqr);
}

// src: PC_PDB_2019 0x142011a40
extern "C" void hkVehicleFrictionApplyVehicleFriction(const hkpVehicleStepInfo& stepInfo, const hkpVehicleFrictionDescription& descr, hkpVehicleFrictionSolverParams& params, hkpVehicleFrictionStatus& status)
{
    hkpVehicleFrictionAxisTmp m_axis[2];
    hkReal relativeImpulseSqr[2];
    __declspec(align(16)) hkReal invMassMatrix[4];

    // Jacobians, virtual masses and the velocity error left by the last integration
    for (int axisIndex = 0; axisIndex < 2; axisIndex++)
    {
        hkpVehicleFrictionSolverAxleParams& axleParams = params.m_axleParams[axisIndex];
        hkpVehicleFrictionAxisTmp& axisTmp = m_axis[axisIndex];
        {
            hkpVelocityAccumulator* chassis = &params.m_chassis;
            hkpVelocityAccumulator* ground = axleParams.m_groundObject;

            hkJacobianBuilder::buildLinearJacobian(chassis, ground, axleParams.m_contactPointWs, axleParams.m_forwardDirWs, 1.0f, &axisTmp.m_forwardJac);
            axisTmp.m_invWheelForwardVirtMass = axisTmp.m_forwardJac.getUserValue() + descr.m_axleDescr[axisIndex].m_wheelSurfaceInertiaInv;
            axisTmp.m_wheelForwardVirtMass = 1.0f / axisTmp.m_invWheelForwardVirtMass;

            hkJacobianBuilder::buildLinearJacobian(chassis, ground, axleParams.m_contactPointWs, axleParams.m_constraintNormalWs, 1.0f, &axisTmp.m_sideJac);
            axisTmp.m_sideVirtMass = axisTmp.m_sideJac.getEffMass();
            axisTmp.m_invSideVirtMass = axisTmp.m_sideJac.getUserValue();
        }

        hkpVehicleFrictionStatus::AxisStatus& axisStatus = status.m_axis[axisIndex];
        {
            hkpVelocityAccumulator* chassisAtLast = &params.m_chassisAtLastIntegration;
            hkpVelocityAccumulator* groundAtLast = axleParams.m_groundObjectAtLastIntegration;

            const hkReal forwardVelocity = hkSolver::getVelocity(axisTmp.m_forwardJac, chassisAtLast, groundAtLast).getReal();
            const hkReal sideVelocity = hkSolver::getVelocity(axisTmp.m_sideJac, chassisAtLast, groundAtLast).getReal();

            axisStatus.m_sideRhs += sideVelocity;
            axisStatus.m_forwardRhs += forwardVelocity;
        }
    }

    {
        hkpVelocityAccumulator* chassis = &params.m_chassis;
        hkpVelocityAccumulator* ground = params.m_axleParams[0].m_groundObject;

        const hkReal coupling = (ground == params.m_axleParams[1].m_groundObject)
            ? hkJacobianBuilder::getNonDiagSameObjects(chassis, ground, m_axis[0].m_sideJac, m_axis[1].m_sideJac)
            : hkJacobianBuilder::getNonDiagDifferentObjects(chassis, m_axis[0].m_sideJac, m_axis[1].m_sideJac);

        invMassMatrix[0] = m_axis[0].m_invSideVirtMass;
        invMassMatrix[3] = m_axis[1].m_invSideVirtMass;
        invMassMatrix[1] = coupling;
        invMassMatrix[2] = coupling;
    }
    // Forward impulses delayed by the last step
    for (int axisIndex = 0; axisIndex < 2; axisIndex++)
    {
        hkpVehicleFrictionAxisTmp& axisTmp = m_axis[axisIndex];

        hkSimdReal delayedImpulse = hkSimdReal::fromFloat(status.m_axis[axisIndex].m_delayed_forward_impulse);
        if (delayedImpulse.isEqualZero())
        {
            continue;
        }
        hkpVelocityAccumulator* chassis = &params.m_chassis;
        hkpVelocityAccumulator* ground = params.m_axleParams[axisIndex].m_groundObject;
        hkp1Lin2AngJacobian& jac = axisTmp.m_forwardJac;
        hkpSolverElemTemp sr;
        sr.m_impulseApplied = 0.0f;
        hkSolver::applyImpulse(delayedImpulse, jac, chassis, ground, &sr);
    }

    // Down force of each wheel
    {
        const hkReal downForce0 = params.m_axleParams[0].m_wheelDownForce;
        const hkReal downForce1 = params.m_axleParams[1].m_wheelDownForce;
        const hkReal downForceSum = downForce0 + downForce1;
        m_axis[0].m_wheel_down_force = descr.m_axleDescr[0].m_wheelDownForceFactor * downForce0 + descr.m_axleDescr[0].m_wheelDownForceSumFactor * downForceSum;
        m_axis[1].m_wheel_down_force = descr.m_axleDescr[1].m_wheelDownForceFactor * downForce1 + descr.m_axleDescr[1].m_wheelDownForceSumFactor * downForceSum;
    }

    status.m_axis[0].m_skid_energy_density = 0.0f;
    status.m_axis[1].m_skid_energy_density = 0.0f;

    // Slip velocities and impulse limits
    for (int axisIndex = 0; axisIndex < 2; axisIndex++)
    {
        hkpVehicleFrictionAxisTmp& axisTmp = m_axis[axisIndex];
        hkpVehicleFrictionSolverAxleParams& axleParams = params.m_axleParams[axisIndex];
        hkpVehicleFrictionStatus::AxisStatus& axisStatus = status.m_axis[axisIndex];

        {
            hkpVelocityAccumulator* chassis = &params.m_chassis;
            hkpVelocityAccumulator* ground = axleParams.m_groundObject;
            // Q14: the two Jacobians by reference, kept for the bytes (the PDB lists no such locals); 3815 B with them (exact), 3815 B without the forward one with 18 bytes differing, 3815 B without the side one with 363 bytes differing
            const hkp1Lin2AngJacobian& forwardJac = axisTmp.m_forwardJac;
            axisTmp.m_forward_vel = hkSolver::getVelocity(forwardJac, chassis, ground).getReal();

            const hkp1Lin2AngJacobian& sideJac = axisTmp.m_sideJac;
            axisTmp.m_sideSlipVel = hkSolver::getVelocity(sideJac, chassis, ground).getReal();
            axisTmp.m_sideSlipVel += axisStatus.m_sideRhs * 0.25f;
        }

        const hkReal downForceImpulse = hkMath::fabs(axisTmp.m_wheel_down_force) * stepInfo.m_deltaTime;
        hkReal driveForce = axleParams.m_forwardForce;
        hkReal frictionSlipVel;

        if (axleParams.m_wheelFixed)
        {
            const hkReal combinedMass = axisTmp.m_sideVirtMass * axisTmp.m_invWheelForwardVirtMass;

            axisTmp.m_forwardSlipVel = -axisTmp.m_forward_vel;
            frictionSlipVel = axisTmp.m_forwardSlipVel;

            hkReal restSlip = (axisStatus.m_forwardRhs * 0.5f + axisTmp.m_forward_vel) * combinedMass * 0.5f;
            hkReal maxRestSlip = downForceImpulse * axleParams.m_frictionCoefficient * axisTmp.m_invWheelForwardVirtMass;
            if (hkMath::fabs(restSlip) > maxRestSlip)
            {
                restSlip = (restSlip > 0.0f) ? maxRestSlip : -maxRestSlip;
            }
            axisTmp.m_forwardSlipVel -= restSlip;
            driveForce = 0.0f;
        }
        else
        {
            axisStatus.m_forwardRhs = 0.0f;
            axisTmp.m_forwardSlipVel = status.m_axis[axisIndex].m_forward_slip_velocity;
            frictionSlipVel = axisTmp.m_forwardSlipVel;
        }

        {
            hkReal frictionCoefficient = axleParams.m_frictionCoefficient;
            if (axleParams.m_viscosityFrictionCoefficient != 0.0f)
            {
                const hkReal slipSpeedSqr = frictionSlipVel * frictionSlipVel + axisTmp.m_sideSlipVel * axisTmp.m_sideSlipVel;
                const hkReal slipSpeed = hkMath::sqrt(slipSpeedSqr);
                frictionCoefficient += slipSpeed * axleParams.m_viscosityFrictionCoefficient;
                frictionCoefficient = hkMath::min2(frictionCoefficient, axleParams.m_maxFrictionCoefficient);
                frictionCoefficient = hkMath::max2(0.0f, frictionCoefficient);
            }
            axisTmp.m_maxForwardImpulse = downForceImpulse * frictionCoefficient;
            axisTmp.m_maxSideImpulse = axisTmp.m_maxForwardImpulse;
            axisTmp.m_invMaxSideImpulse = axisTmp.m_invMaxForwardImpulse = 1.0f / (axisTmp.m_maxSideImpulse + FLT_EPSILON * FLT_EPSILON);

            // Q14: the impulse before it is stored, kept for the bytes (the PDB lists no such local); 3815 B with it (exact), 3815 B without it with 18 bytes differing
            const hkReal forwardImpulse = axisTmp.m_forwardSlipVel * axisTmp.m_wheelForwardVirtMass + stepInfo.m_deltaTime * driveForce;
            axisTmp.m_forwardImpulse = forwardImpulse;
        }
    }

    // Soften the side constraints while the wheels slip
    if (params.m_axleParams[0].m_slipVelocityFactor + params.m_axleParams[1].m_slipVelocityFactor > 0.0f)
    {
        hkReal downForceTotal = hkMath::fabs(params.m_axleParams[0].m_wheelDownForce) + hkMath::fabs(params.m_axleParams[1].m_wheelDownForce);
        hkReal downForceAccel = downForceTotal * descr.m_chassisMassInv;
        hkReal invTaus[2];
        for (int axisIndex = 0; axisIndex < 2; axisIndex++)
        {
            const hkReal maxInvTau = 10000.0f;

            hkReal maxVelocityChange = downForceAccel * stepInfo.m_deltaTime;
            if (maxVelocityChange == 0.0f)
            {
                invTaus[axisIndex] = maxInvTau;
            }
            else
            {
                hkReal slipFactor = hkMath::max2(params.m_axleParams[axisIndex].m_slipVelocityFactor, 0.0f);
                invTaus[axisIndex] = (maxVelocityChange >= slipFactor) ? 1.0f : slipFactor / maxVelocityChange;
                invTaus[axisIndex] = hkMath::min2(maxInvTau, invTaus[axisIndex]);
            }
        }

        invMassMatrix[0] *= invTaus[0];
        invMassMatrix[3] *= invTaus[1];
        hkReal couplingScale = hkMath::sqrt(invTaus[0] * invTaus[1]);
        invMassMatrix[1] *= couplingScale;
        invMassMatrix[2] *= couplingScale;
        for (int axisIndex = 0; axisIndex < 2; axisIndex++)
        {
            hkpVehicleFrictionAxisTmp& axisTmp = m_axis[axisIndex];
            axisTmp.m_sideVirtMass /= invTaus[axisIndex];
            axisTmp.m_invSideVirtMass *= invTaus[axisIndex];
        }
    }

    // Impulses that stop both wheels from sliding sideways
    {
        __declspec(align(16)) hkReal massMatrix[4];
        {
            hkVector4 invMass; invMass.load<4>(&invMassMatrix[0]);
            hkVector4 mass; mass.set(1.0f, 0.0f, 0.0f, 1.0f);
            hkVector4Util::invert2x2Matrix(invMass, hkSimdReal::getConstant<HK_QUADREAL_0>(), mass);
            mass.store<4>(&massMatrix[0]);
        }

        m_axis[0].m_sideImpulse = -(massMatrix[0] * m_axis[0].m_sideSlipVel + massMatrix[1] * m_axis[1].m_sideSlipVel);
        m_axis[1].m_sideImpulse = -(massMatrix[2] * m_axis[0].m_sideSlipVel + massMatrix[3] * m_axis[1].m_sideSlipVel);

        for (int axisIndex = 0; axisIndex < 2; axisIndex++)
        {
            hkpVehicleFrictionAxisTmp& axisTmp = m_axis[axisIndex];
            const hkReal forwardRatio = axisTmp.m_forwardImpulse * axisTmp.m_invMaxForwardImpulse;
            const hkReal sideRatio = axisTmp.m_sideImpulse * axisTmp.m_invMaxSideImpulse;
            relativeImpulseSqr[axisIndex] = forwardRatio * forwardRatio + sideRatio * sideRatio;
        }
    }

    // No positional friction above the velocity limit
    if (hkMath::fabs(m_axis[0].m_forward_vel) >= params.m_maxVelocityForPositionalFriction)
    {
        status.m_axis[0].m_sideRhs = 0.0f;
        status.m_axis[0].m_forwardRhs = 0.0f;
        status.m_axis[1].m_sideRhs = 0.0f;
        status.m_axis[1].m_forwardRhs = 0.0f;
    }

    if (relativeImpulseSqr[0] > 1.0f || relativeImpulseSqr[1] > 1.0f)
    {
        if (relativeImpulseSqr[0] > 1.0f)
        {
            hkReal scale = 1.0f / relativeImpulseSqr[0];
            status.m_axis[0].m_sideRhs *= scale;
            status.m_axis[0].m_forwardRhs *= scale;
        }
        if (relativeImpulseSqr[1] > 1.0f)
        {
            hkReal scale = 1.0f / relativeImpulseSqr[1];
            status.m_axis[1].m_sideRhs *= scale;
            status.m_axis[1].m_forwardRhs *= scale;
        }

        // Clip the axis that slides most first, the other one afterwards
        int slidingAxis;
        int otherAxis;
        if (relativeImpulseSqr[0] > relativeImpulseSqr[1])
        {
            slidingAxis = 0;
            otherAxis = 1;
        }
        else
        {
            slidingAxis = 1;
            otherAxis = 0;
        }

        for (int pass = 0; pass < 2; pass++)
        {
            hkpVehicleFrictionAxisTmp& axisTmp = m_axis[slidingAxis];
            axisTmp.m_sideImpulse = -axisTmp.m_sideSlipVel * axisTmp.m_sideVirtMass;
            hkVehicleFrictionSolverClipImpulse(&params.m_axleParams[slidingAxis], &axisTmp, &descr.m_axleDescr[slidingAxis], &status.m_axis[slidingAxis]);

            m_axis[otherAxis].m_sideSlipVel += axisTmp.m_sideImpulse * invMassMatrix[1];
            slidingAxis = otherAxis;
        }

        status.m_axis[0].m_forward_slip_velocity = m_axis[0].m_restForwardSlipImpulse * m_axis[0].m_invWheelForwardVirtMass;
        status.m_axis[1].m_forward_slip_velocity = m_axis[1].m_restForwardSlipImpulse * m_axis[1].m_invWheelForwardVirtMass;

        status.m_axis[0].m_side_slip_velocity = m_axis[0].m_sideSlipVel;
        status.m_axis[1].m_side_slip_velocity = m_axis[1].m_sideSlipVel;
    }
    else
    {
        for (int axisIndex = 0; axisIndex < 2; axisIndex++)
        {
            hkpVehicleFrictionAxisTmp& axisTmp = m_axis[axisIndex];
            const hkReal sideRatio = axisTmp.m_sideImpulse * axisTmp.m_invMaxSideImpulse;
            const hkReal forwardRatio = axisTmp.m_forwardImpulse * axisTmp.m_invMaxForwardImpulse;

            if (sideRatio * sideRatio + forwardRatio * forwardRatio >= 1.0f)
            {
                hkReal scaleX;
                hkReal scaleY;
                hkCalculateFrictionalEllipsoidScale(descr.m_axleDescr[axisIndex], sideRatio, forwardRatio, scaleX, scaleY);
                const hkReal maxSideImpulse = scaleX * axisTmp.m_maxSideImpulse;
                const hkReal sideLimit = hkMath::fabs(maxSideImpulse);
                hkReal newSideImpulse = hkMath::clamp(axisTmp.m_sideImpulse, -sideLimit, sideLimit);
                axisTmp.m_sideImpulse = newSideImpulse;
            }
            else
            {
                // Q14: the impulse before it is stored, kept for the bytes (the PDB lists no such local); 3815 B with it (exact), 3815 B without it with 18 bytes differing
                hkReal newSideImpulse = -axisTmp.m_sideSlipVel * axisTmp.m_sideVirtMass;
                axisTmp.m_sideImpulse = newSideImpulse;
            }

            m_axis[1].m_sideSlipVel += axisTmp.m_sideImpulse * invMassMatrix[1];
        }
        hkVehicleFrictionSolverCalcRelativeForces(m_axis[0], status.m_axis[0]);
        hkVehicleFrictionSolverCalcRelativeForces(m_axis[1], status.m_axis[1]);
        status.m_axis[0].m_forward_slip_velocity = 0.0f;
        status.m_axis[1].m_forward_slip_velocity = 0.0f;

        status.m_axis[0].m_side_slip_velocity = 0.0f;
        status.m_axis[1].m_side_slip_velocity = 0.0f;
    }

    status.m_axis[0].m_delayed_forward_impulse = m_axis[0].m_forwardImpulse;
    status.m_axis[1].m_delayed_forward_impulse = m_axis[1].m_forwardImpulse;

    status.m_axis[0].m_side_force = m_axis[0].m_sideImpulse * stepInfo.m_invDeltaTime;
    status.m_axis[1].m_side_force = m_axis[1].m_sideImpulse * stepInfo.m_invDeltaTime;

    // Apply the side impulses
    for (int axisIndex = 0; axisIndex < 2; axisIndex++)
    {
        hkpVehicleFrictionAxisTmp& axisTmp = m_axis[axisIndex];
        hkpVelocityAccumulator* chassis = &params.m_chassis;
        hkpVelocityAccumulator* ground = params.m_axleParams[axisIndex].m_groundObject;
        hkp1Lin2AngJacobian& jac = axisTmp.m_sideJac;
        hkpSolverElemTemp sr;
        sr.m_impulseApplied = 0.0f;
        hkSolver::applyImpulse(hkSimdReal::fromFloat(axisTmp.m_sideImpulse), jac, chassis, ground, &sr);
    }
}
