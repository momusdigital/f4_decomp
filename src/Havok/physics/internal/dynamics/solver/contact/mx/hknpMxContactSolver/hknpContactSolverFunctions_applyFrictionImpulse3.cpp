#include "f4_common.h"
#include "hkPlanarPrelude.h"

struct hknpSolverStep;
struct hknpContactSolverTemp;
template <int NumContactPoints> struct hknpMxContactJacobianBase;

struct hknpContactFrictionJacobian
{
    hkFloat32 m_frictionEffMass[3];                     // 0x00
    hkFloat32 m_frictionRadius[1];                      // 0x0c
    hkFloat32 m_frictionRhs[3];                         // 0x10
    hkFloat32 m_maxFrictionImpulse[1];                  // 0x1c
    hkHalf m_deltaFrictionRhs[3];                       // 0x20
    hkHalf m_padding;                                   // 0x26
    __declspec(align(16)) hkHalf m_friction01Lin0[8];   // 0x30
    hkHalf m_friction0Ang01[8];                         // 0x40
    hkHalf m_friction1Ang01[8];                         // 0x50
    hkHalf m_frictionAngularAng01[8];                   // 0x60
};

template <int NumBodiesA, int NumBodiesB>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<1>* m_jac;  // 0x00
    int m_jacobianId;                           // 0x08
    hknpContactSolverTemp* m_temps;             // 0x10
    hkMxVectorf<1> m_linear0;                   // 0x20
    hkMxVectorf<1> m_linearVelocityA;           // 0x30
    hkMxVectorf<1> m_angularVelocityA;          // 0x40
    hkMxVectorf<1> m_invInertiaA;               // 0x50
    hkMxVectorf<1> m_linearVelocityB;           // 0x60
    hkMxVectorf<1> m_angularVelocityB;          // 0x70
    hkMxVectorf<1> m_invInertiaB;               // 0x80
    hkSimdFloat32 m_sumImpulses;                // 0x90
    hkSimdFloat32 m_sumImpulsesUnclipped;       // 0xa0
};

namespace hknpContactSolverFunctions
{
    template <int Flags, typename Velocities>
    void applyFrictionImpulse3(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        Velocities& cp,
        const hkVector4f& impulse,
        hknpContactSolverTemp* temps);

    // src: PC_PDB_2019 0x1417b1170
    template <>
    void applyFrictionImpulse3<0, VelocitiesForContactPoints<1, 0> >(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        VelocitiesForContactPoints<1, 0>& cp,
        const hkVector4f& impulse,
        hknpContactSolverTemp* temps)
    {
        hkVector4f lin0Lin0, lin1Lin0;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0Lin0, &lin1Lin0);

        hkVector4f friction0Ang0, friction0Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

        const hkVector4f invInertiaA = cp.m_invInertiaA.getVector<0>();
        const hkSimdFloat32 imp0 = impulse.getComponent<0>();

        hkVector4f lin0;
        lin0.setMul(invInertiaA.getComponent<3>(), lin0Lin0);
        hkVector4f linearVelocityA = cp.m_linearVelocityA.getVector<0>();
        linearVelocityA.addMul(lin0, imp0);

        friction0Ang0.mul(invInertiaA);
        hkVector4f angularVelocityA = cp.m_angularVelocityA.getVector<0>();
        angularVelocityA.addMul(friction0Ang0, imp0);

        hkVector4f friction1Ang0, friction1Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);
        friction1Ang0.mul(invInertiaA);

        const hkSimdFloat32 imp1 = impulse.getComponent<1>();
        lin0.setMul(invInertiaA.getComponent<3>(), lin1Lin0);
        linearVelocityA.addMul(lin0, imp1);
        angularVelocityA.addMul(friction1Ang0, imp1);

        hkVector4f friction2Ang0, friction2Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &friction2Ang0, &friction2Ang1);
        friction2Ang0.mul(invInertiaA);

        const hkSimdFloat32 imp2 = impulse.getComponent<2>();
        hkSimdFloat32 frictionRadius;
        frictionRadius.load<1>(jac->m_frictionRadius);
        angularVelocityA.addMul(imp2 * frictionRadius, friction2Ang0);

        cp.m_linearVelocityA.setVector<0>(linearVelocityA);
        cp.m_angularVelocityA.setVector<0>(angularVelocityA);
    }
}
