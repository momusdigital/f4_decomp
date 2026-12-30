#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#include "hkPlanarPrelude.h"
#include "f4_common.h"
#include "hknpCollisionTypes.h"
#include "types/hknpContactSolverTemp.h"


namespace hknpContactJacobianTypes
{
    struct HeaderData
    {
        unsigned int m_solverVelIdA;
        unsigned int m_solverVelIdB;
        unsigned int m_bodyIdA;
        unsigned int m_bodyIdB;
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned char m_cellIndexA;
        unsigned char m_cellIndexB;
        unsigned char m_manifoldType;
        unsigned char m_isLinkFlipped;
        unsigned char m_numContactPoints;
        unsigned char m_frictionEnabled;
        unsigned char m_fractionOfClippedImpulseToApply;
    };
}

template <int M>
struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[M];
};


struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];
    float m_frictionRadius;
    float m_frictionRhs[3];
    float m_maxFrictionImpulse;
    hkHalf m_deltaFictionRhs[3];
    hkHalf m_padding;
    __declspec(align(16)) hkHalf m_friction01Lin0[8];
    __declspec(align(16)) hkHalf m_friction0Ang01[8];
    __declspec(align(16)) hkHalf m_friction1Ang01[8];
    __declspec(align(16)) hkHalf m_frictionAngularAng01[8];
};

struct hknpSolverStep
{
    hkPadSpu<int> m_currentStep;
    hkSimdFloat32 m_intregratePositionFactor;
    hkPadSpu<int> m_flags;

    enum { LAST_ITERATION = 2 };
    hkBool32 isLastIteration() const { return m_flags.val() & LAST_ITERATION; }
};

template <int M, int N>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<M>* m_jac;
    int m_jacobianId;
    hknpContactSolverTemp* m_temps;
    hkMxVector<M> m_linear0;
    hkMxVector<M> m_linearVelocityA;
    hkMxVector<M> m_angularVelocityA;
    hkMxVector<M> m_invInertiaA;
    hkMxVector<M> m_linearVelocityB;
    hkMxVector<M> m_angularVelocityB;
    hkMxVector<M> m_invInertiaB;
    hkSimdFloat32 m_sumImpulses;
    hkSimdFloat32 m_sumImpulsesUnclipped;
};

template <int M>
struct ExportRhs
{
    const hknpMxContactJacobianBase<M>* m_jac;
    hknpContactSolverTemp* m_temps;
    hkVector4f m_frictionMultiplier;
    float* m_impulseApplied[M];
    hknpManifoldSolverInfo* m_manifoldSolverInfo[M];
};

namespace hknpContactSolverFunctions {
template<int Mode, class Velocities, class Export>
void calculateAndApplyFriction(Velocities& velocities, const hknpContactFrictionJacobian* __restrict jac,
    const hknpSolverStep& step, hknpContactSolverTemp* __restrict temp, int point, Export& output);

// src: PC_PDB_2019 0x1417b0da0
template<int Mode, class Velocities>
__forceinline void calcFrictionImpulse3(const hknpContactFrictionJacobian* __restrict jac,
    const hknpSolverStep& step, const Velocities& velocities, hkVector4f& deltaOut)
{
    hkVector4f tangent0, tangent1, angularA0, angularA1, angularA2, angularB0, angularB1, angularB2;
    hkVector4f u, v, spin;
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &angularA0, &angularB0);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &angularA1, &angularB1);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &angularA2, &angularB2);
    // Q14: Form the second tangent product before reducing the three axes together.
    v.setMul(velocities.m_angularVelocityA.getVector<0>(), angularA1);
    u.setMul(velocities.m_angularVelocityA.getVector<0>(), angularA0);
    spin.setMul(velocities.m_angularVelocityA.getVector<0>(), angularA2);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &tangent0, &tangent1);
    hkVector4f relativeVelocity;
    relativeVelocity.setSub(velocities.m_linearVelocityA.getVector<0>(), velocities.m_linearVelocityB.getVector<0>());
    v.addMul(angularB1, velocities.m_angularVelocityB.getVector<0>());
    u.addMul(angularB0, velocities.m_angularVelocityB.getVector<0>());
    spin.addMul(angularB2, velocities.m_angularVelocityB.getVector<0>());
    u.addMul(tangent0, relativeVelocity);
    v.addMul(tangent1, relativeVelocity);
    // Sum the two tangent dot products and the twist dot product in parallel.
    hkVector4UtilImpl<hkFloat32>::transpose(u, v, spin);
    hkVector4f velocity;
    velocity.setAdd(u, v);
    velocity.add(spin);

    hkVector4f correction;
    correction.load<4, HK_IO_SIMD_ALIGNED>(jac->m_deltaFictionRhs);
    hkVector4f delta;
    delta.load<4, HK_IO_SIMD_ALIGNED>(jac->m_frictionRhs);
    hkVector4f rhsFactor;
    rhsFactor.setAll(step.m_intregratePositionFactor);
    delta.addMul(rhsFactor, correction);
    deltaOut.setSub(delta, velocity);
}

// src: PC_PDB_2019 0x1417b0ed0
template<int Mode, class Velocities>
__forceinline void applyFrictionImpulse3(const hknpContactFrictionJacobian* jac,
    const hknpSolverStep&, Velocities& velocities, const hkVector4f& impulse, hknpContactSolverTemp*)
{
    hkVector4f tangent0, tangent1, angularA0, angularA1, angularA2, angularB0, angularB1, angularB2;
    hkVector4f angularA;
    hkVector4f angularB;
    hkVector4f linearA;
    hkVector4f linearB;
    // Q14: Unpack the tangent pair before reading inverse inertia vectors.
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &tangent0, &tangent1);
    hkVector4f inertiaA; velocities.m_invInertiaA.getVector<0>(inertiaA);
    hkVector4f inertiaB; velocities.m_invInertiaB.getVector<0>(inertiaB);
    const hkSimdFloat32 massA = inertiaA.getComponent<3>();
    const hkSimdFloat32 x = impulse.getComponent<0>();
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &angularA0, &angularB0);
    angularA0.mul(inertiaA);
    angularA0.mul(x);
    angularA.setAdd(velocities.m_angularVelocityA.getVector<0>(), angularA0);
    hkVector4f tangentA0; tangentA0.setMul(tangent0, massA);
    linearA.setAddMul(velocities.m_linearVelocityA.getVector<0>(), tangentA0, x);
    const hkSimdFloat32 massB = inertiaB.getComponent<3>();
    hkVector4f tangentB0; tangentB0.setMul(tangent0, massB);
    linearB.setSubMul(velocities.m_linearVelocityB.getVector<0>(), tangentB0, x);
    angularB0.mul(inertiaB);
    angularB0.mul(x);
    angularB.setAdd(velocities.m_angularVelocityB.getVector<0>(), angularB0);
    const hkSimdFloat32 y = impulse.getComponent<1>();
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &angularA1, &angularB1);
    angularA1.mul(inertiaA);
    angularB1.mul(inertiaB);
    hkVector4f tangentA1; tangentA1.setMul(tangent1, massA);
    linearA.addMul(tangentA1, y);
    angularA1.mul(y);
    angularA.add(angularA1);
    // Q14: Update body B linear velocity before its angular velocity on the second axis.
    hkVector4f tangentB1; tangentB1.setMul(tangent1, massB);
    linearB.subMul(tangentB1, y);
    angularB1.mul(y);
    angularB.add(angularB1);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &angularA2, &angularB2);
    hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jac->m_frictionRadius);
    const hkSimdFloat32 twist = impulse.getComponent<2>() * frictionRadius;
    angularA2.mul(inertiaA);
    angularA2.mul(twist);
    angularA.add(angularA2);
    angularB2.mul(inertiaB);
    angularB2.mul(twist);
    angularB.add(angularB2);
    // Q14: Store angular velocity A before linear velocity A.
    velocities.m_angularVelocityA.setVector<0>(angularA);
    velocities.m_linearVelocityA.setVector<0>(linearA);
    velocities.m_linearVelocityB.setVector<0>(linearB);
    velocities.m_angularVelocityB.setVector<0>(angularB);
}

// src: PC_PDB_2019 0x1417b4310
template<>
void calculateAndApplyFriction<0, VelocitiesForContactPoints<1, 1>, ExportRhs<1> >(
    VelocitiesForContactPoints<1, 1>& cp, const hknpContactFrictionJacobian* __restrict jac,
    const hknpSolverStep& solverStep, hknpContactSolverTemp* __restrict temps, int jacobianId, ExportRhs<1>& exporter)
{
    if (!cp.m_jac->m_manifoldData[0].m_frictionEnabled) {
        exporter.m_frictionMultiplier(0) = 0.0f;
        return;
    }

    const hkSimdFloat32 maxFrictionImpulse = hkSimdFloat32::fromFloat(jac->m_maxFrictionImpulse);
    if (maxFrictionImpulse <= hkSimdFloat32::getConstant<HK_QUADREAL_0>()) {
        exporter.m_frictionMultiplier(0) = 0.0f;
        return;
    }

    hkVector4f dv;
    calcFrictionImpulse3<0>(jac, solverStep, cp, dv);
    hkVector4f impulse;
    impulse.load<4, HK_IO_SIMD_ALIGNED>(jac->m_frictionEffMass);
    impulse.setMul(impulse, dv);
    if (impulse.lengthSquared<3>() > maxFrictionImpulse * maxFrictionImpulse) {
        // Split the friction limit between tangential motion and twist.
        hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jac->m_frictionRadius);
        const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        const hkSimdFloat32 angVel = dv.getComponent<2>() * frictionRadius;
        const hkSimdFloat32 angVelSqr = angVel * angVel;
        const hkSimdFloat32 speed = dv.lengthSquared<2>();
        const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
        hkSimdFloat32 relLinFrictionImportance;
        relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(speed * half, angVelSqr);
        const hkSimdFloat32 minimum = hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>();
        const hkSimdFloat32 sumSqrLinFrictionImpulses = impulse.lengthSquared<2>();
        // Q14: Broadcast the twist impulse component before taking its absolute value after the linear clamp.
        hkSimdFloat32 angFrictionImpulse = impulse.getComponent<2>();
        const hkSimdFloat32 invLength = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
        relLinFrictionImportance.setMin(relLinFrictionImportance, one);
        relLinFrictionImportance.setMax(relLinFrictionImportance, minimum);
        const hkSimdFloat32 linearLimit = relLinFrictionImportance * maxFrictionImpulse;
        hkSimdFloat32 relAngFrictionImportance;
        relAngFrictionImportance.setMax(one - relLinFrictionImportance, minimum);
        const hkSimdFloat32 maxAngFriction = relAngFrictionImportance * maxFrictionImpulse;
        hkSimdFloat32 linFrictionMultiplier;
        linFrictionMultiplier.setMul(linearLimit, invLength);
        linFrictionMultiplier.setMin(one, linFrictionMultiplier);
        // Q14: Compute the absolute twist impulse into a temporary before dividing.
        hkSimdFloat32 absAngImpulse;
        absAngImpulse.setAbs(angFrictionImpulse);
        angFrictionImpulse = absAngImpulse;
        hkSimdFloat32 angFrictionMultiplier;
        angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
        angFrictionMultiplier.setMin(one, angFrictionMultiplier);

        hkVector4f multiplier;
        multiplier.set(linFrictionMultiplier, linFrictionMultiplier, angFrictionMultiplier, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        impulse.mul(multiplier);
        if (solverStep.isLastIteration()) {
            hkSimdFloat32 minMultiplier, maxMultiplier;
            minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
            maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
            minMultiplier.setMin(minMultiplier * hkSimdFloat32::getConstant<HK_QUADREAL_15>(), maxMultiplier);
            minMultiplier.store<1>(&exporter.m_frictionMultiplier(0));
        } else {
            exporter.m_frictionMultiplier(0) = 0.0f;
        }
    } else {
        exporter.m_frictionMultiplier(0) = 1.0f;
    }

    applyFrictionImpulse3<0>(jac, solverStep, cp, impulse, temps);
}
}
