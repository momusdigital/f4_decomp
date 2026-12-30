#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hknpContactSolverTemp.h"


namespace hknpContactJacobianTypes
{
    struct HeaderData
    {
        unsigned int m_solverVelIdA;                // 0x00
        unsigned int m_solverVelIdB;                // 0x04
        unsigned int m_bodyIdA;                     // 0x08
        unsigned int m_bodyIdB;                     // 0x0C
        unsigned int m_shapeKeyA;                   // 0x10
        unsigned int m_shapeKeyB;                   // 0x14
        unsigned char m_cellIndexA;                 // 0x18
        unsigned char m_cellIndexB;                 // 0x19
        unsigned char m_manifoldType;               // 0x1A
        unsigned char m_isLinkFlipped;              // 0x1B
        unsigned char m_numContactPoints;           // 0x1C
        unsigned char m_frictionEnabled;            // 0x1D
        unsigned char m_fractionOfClippedImpulseToApply; // 0x1E
    };
}

template <int M> struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[M];
};


struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];                     // 0x00
    float m_frictionRadius;                         // 0x0C
    float m_frictionRhs[3];                         // 0x10
    float m_maxFrictionImpulse;                     // 0x1C
    hkHalf m_deltaFictionRhs[3];                    // 0x20
    hkHalf m_padding;                               // 0x26
    __declspec(align(16)) hkHalf m_friction01Lin0[8];       // 0x30
    __declspec(align(16)) hkHalf m_friction0Ang01[8];       // 0x40
    __declspec(align(16)) hkHalf m_friction1Ang01[8];       // 0x50
    __declspec(align(16)) hkHalf m_frictionAngularAng01[8]; // 0x60
};

struct hknpSolverStep
{
    hkPadSpu<int> m_currentStep;                    // 0x00
    hkSimdFloat32 m_intregratePositionFactor;       // 0x10
    hkPadSpu<int> m_flags;                          // 0x20

    enum { LAST_ITERATION = 2 };
    hkBool32 isLastIteration() const { return m_flags.val() & LAST_ITERATION; }
};

template <int M, int N>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<M>* m_jac;  // 0x00
    int m_jacobianId;                           // 0x08
    hknpContactSolverTemp* m_temps;             // 0x10
    hkMxVector<M> m_linear0;                    // 0x20
    hkMxVector<M> m_linearVelocityA;            // 0x30
    hkMxVector<M> m_angularVelocityA;           // 0x40
    hkMxVector<M> m_invInertiaA;                // 0x50
    hkMxVector<M> m_linearVelocityB;            // 0x60
    hkMxVector<M> m_angularVelocityB;           // 0x70
    hkMxVector<M> m_invInertiaB;                // 0x80
    hkSimdFloat32 m_sumImpulses;                // 0x90
    hkSimdFloat32 m_sumImpulsesUnclipped;       // 0xA0
};

template <int M>
struct ExportRhs
{
    const hknpMxContactJacobianBase<M>* m_jac;  // 0x00
    hknpContactSolverTemp* m_temps;             // 0x08
    hkVector4f m_frictionMultiplier;            // 0x10
    float* m_impulseApplied[M];                 // 0x20
    hknpManifoldSolverInfo* m_manifoldSolverInfo[M]; // 0x28
};

namespace hknpContactSolverFunctions {
template<int Mode, class Velocities, class Export>
void calculateAndApplyFriction(Velocities& cp, const hknpContactFrictionJacobian* __restrict jac,
    const hknpSolverStep& solverStep, hknpContactSolverTemp* __restrict temps, int point, Export& exporter);

// src: PC_PDB_2019 0x1417b10c0
template<int Mode, class Velocities>
__forceinline void calcFrictionImpulse3(const hknpContactFrictionJacobian* __restrict jac,
    const hknpSolverStep& solverStep, const Velocities& cp, hkVector4f& deltaOut)
{
    hkVector4f other;
    hkVector4f tangent0, tangent1, angular0, angular1, angular2;
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &angular0, &other);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &angular1, &other);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &angular2, &other);
    hkVector4f u, v, spin;
    u.setMul(cp.m_angularVelocityA.getVector<0>(), angular0);
    v.setMul(cp.m_angularVelocityA.getVector<0>(), angular1);
    spin.setMul(cp.m_angularVelocityA.getVector<0>(), angular2);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &tangent0, &tangent1);
    hkVector4f dv;
    dv.load<4, HK_IO_SIMD_ALIGNED>(jac->m_frictionRhs);
    u.addMul(tangent0, cp.m_linearVelocityA.getVector<0>());
    v.addMul(tangent1, cp.m_linearVelocityA.getVector<0>());
    hkVector4UtilImpl<hkFloat32>::transpose(u, v, spin);
    hkVector4f velocity;
    velocity.setAdd(u, v);
    velocity.add(spin);
    hkVector4f correction;
    correction.load<4, HK_IO_SIMD_ALIGNED>(jac->m_deltaFictionRhs);
    dv.addMul(solverStep.m_intregratePositionFactor, correction);
    deltaOut.setSub(dv, velocity);
}

// src: PC_PDB_2019 0x1417b1170
template<int Mode, class Velocities>
__forceinline void applyFrictionImpulse3(const hknpContactFrictionJacobian* __restrict jac,
    const hknpSolverStep&, Velocities& cp, const hkVector4f& impulse, hknpContactSolverTemp*)
{
    hkVector4f other;
    hkVector4f tangent0, tangent1, angular0, angular1, angular2;
    const hkVector4f inertia = cp.m_invInertiaA.getVector<0>();
    // Q14: cache angular velocity alongside invInertiaA and preserve unpack/add/store order.
    const hkVector4f angVel = cp.m_angularVelocityA.getVector<0>();
    hkVector4f lin, ang;
    const hkSimdFloat32 invMass = inertia.getComponent<3>();
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &tangent0, &tangent1);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &angular0, &other);
    angular0.mul(inertia);
    const hkSimdFloat32 x = impulse.getComponent<0>();
    angular0.mul(x);
    ang.setAdd(angular0, angVel);
    tangent0.mul(invMass);
    tangent1.mul(invMass);
    tangent0.mul(x);
    lin.setAdd(tangent0, cp.m_linearVelocityA.getVector<0>());
    const hkSimdFloat32 y = impulse.getComponent<1>();
    tangent1.mul(y);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &angular1, &other);
    angular1.mul(inertia);
    angular1.mul(y);
    ang.add(angular1);
    lin.add(tangent1);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &angular2, &other);
    angular2.mul(inertia);
    hkSimdFloat32 fr; fr.load<1>(&jac->m_frictionRadius);
    const hkSimdFloat32 twist = impulse.getComponent<2>() * fr;
    ang.addMul(angular2, twist);
    cp.m_angularVelocityA.m_vec.v[0] = ang;
    cp.m_linearVelocityA.m_vec.v[0] = lin;
}

// src: PC_PDB_2019 0x1417b4770
template<>
void calculateAndApplyFriction<0, VelocitiesForContactPoints<1, 0>, ExportRhs<1> >(
    VelocitiesForContactPoints<1, 0>& cp, const hknpContactFrictionJacobian* __restrict jac,
    const hknpSolverStep& solverStep, hknpContactSolverTemp* __restrict temps, int jacobianId, ExportRhs<1>& exporter)
{
    if (!cp.m_jac->m_manifoldData[0].m_frictionEnabled) {
        exporter.m_frictionMultiplier(0) = 0.0f;
        return;
    }

    hkSimdFloat32 maxFrictionImpulse;
    maxFrictionImpulse.load<1>(&jac->m_maxFrictionImpulse);
    if (maxFrictionImpulse <= hkSimdFloat32::getConstant<HK_QUADREAL_0>()) {
        exporter.m_frictionMultiplier(0) = 0.0f;
        return;
    }

    hkVector4f dv;
    calcFrictionImpulse3<0>(jac, solverStep, cp, dv);
    hkVector4f impulse;
    impulse.load<4, HK_IO_SIMD_ALIGNED>(jac->m_frictionEffMass);
    impulse.mul(dv);
    if (impulse.lengthSquared<3>() > maxFrictionImpulse * maxFrictionImpulse) {
        hkSimdFloat32 relLinFrictionImportance;
        hkSimdFloat32 linFrictionMultiplier;
        hkSimdFloat32 angFrictionMultiplier;
        hkSimdFloat32 angVelSqr;
        hkSimdFloat32 frictionRadius;
        hkSimdFloat32 angVel;
        hkSimdFloat32 angFrictionImpulse;
        hkSimdFloat32 sumSqrLinFrictionImpulses;
        hkSimdFloat32 maxAngFriction;
        hkSimdFloat32 relAngFrictionImportance;
        hkSimdFloat32 minMultiplier, maxMultiplier;
        hkVector4f multiplier;
        frictionRadius.load<1>(&jac->m_frictionRadius);
        angVel = dv.getComponent<2>() * frictionRadius;
        angVelSqr = angVel * angVel;
        relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(
            dv.lengthSquared<2>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(), angVelSqr);
        relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        relLinFrictionImportance.setMax(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
        sumSqrLinFrictionImpulses = impulse.lengthSquared<2>();
        const hkSimdFloat32 invLength = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
        angFrictionImpulse.setAbs(impulse.getComponent<2>());
        relAngFrictionImportance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
        maxAngFriction.setMul(relAngFrictionImportance, maxFrictionImpulse);
        linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), relLinFrictionImportance * maxFrictionImpulse * invLength);
        // Q14: cache m_flags value and pointer, output pointer, and zero constant between clamps;
        // both reads of non-volatile m_flags test LAST_ITERATION and are semantically identical to isLastIteration().
        const int f = solverStep.m_flags.val();
        const hkPadSpu<int>* pFlags = &solverStep.m_flags;
        float* outMult = &exporter.m_frictionMultiplier(0);
        const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
        angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);
        multiplier.set(linFrictionMultiplier, linFrictionMultiplier, angFrictionMultiplier, zero);
        impulse.mul(multiplier);
        if ((pFlags->val() & hknpSolverStep::LAST_ITERATION) && (f & hknpSolverStep::LAST_ITERATION)) {
            minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
            maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
            minMultiplier.setMin(minMultiplier * hkSimdFloat32::getConstant<HK_QUADREAL_15>(), maxMultiplier);
            minMultiplier.store<1>(outMult);
        } else {
            *outMult = 0.0f;
        }
    } else {
        exporter.m_frictionMultiplier(0) = 1.0f;
    }

    applyFrictionImpulse3<0>(jac, solverStep, cp, impulse, temps);
}
}
