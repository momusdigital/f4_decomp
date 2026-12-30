#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hknpContactSolverTemp.h"

struct hknpSolverStep
{
    hkSimdFloat32 m_rhsFactor;          // 0x00
    hkSimdFloat32 m_frictionRhsFactor;  // 0x10
    uint32_t m_flags;                   // 0x20
};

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
    void calcFrictionImpulse3(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const Velocities& cp,
        hkVector4f& dvOut);

    // src: PC_PDB_2019 0x1417b10c0
    template <>
    void calcFrictionImpulse3<0, VelocitiesForContactPoints<1, 0> >(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const VelocitiesForContactPoints<1, 0>& cp,
        hkVector4f& dvOut)
    {
        hkVector4f friction0Ang0, friction0Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

        hkVector4f friction1Ang0, friction1Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);

        hkVector4f friction2Ang0, friction2Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &friction2Ang0, &friction2Ang1);

        hkVector4f angularVelocityA = cp.m_angularVelocityA.getVector<0>();

        hkVector4f vel0v;
        vel0v.setMul(angularVelocityA, friction0Ang0);

        hkVector4f vel1v;
        vel1v.setMul(angularVelocityA, friction1Ang0);

        hkVector4f vel2v;
        vel2v.setMul(friction2Ang0, angularVelocityA);

        hkVector4f friction0Lin, friction1Lin;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &friction0Lin, &friction1Lin);

        vel0v.addMul(friction0Lin, cp.m_linearVelocityA.getVector<0>());
        vel1v.addMul(friction1Lin, cp.m_linearVelocityA.getVector<0>());

        // HK_TRANSPOSE3f(vel0v, vel1v, vel2v)
        {
            const hkQuadFloat32 _tmp = _mm_unpacklo_ps(vel0v.m_quad, vel1v.m_quad);
            const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(vel0v.m_quad, vel1v.m_quad), vel2v.m_quad, 0xe4);
            vel0v.m_quad = _mm_movelh_ps(_tmp, vel2v.m_quad);
            vel1v.m_quad = _mm_shuffle_ps(_mm_movehl_ps(vel0v.m_quad, _tmp), vel2v.m_quad, 0xd4);
            vel2v.m_quad = _ctmp;
        }

        vel0v.add(vel1v);
        hkVector4f vel;
        vel.setAdd(vel2v, vel0v);

        hkVector4f frictionRhs;
        frictionRhs.load<4>(jac->m_frictionRhs);

        hkVector4f deltaFrictionRhs;
        deltaFrictionRhs.load<4>(jac->m_deltaFrictionRhs);

        frictionRhs.addMul(deltaFrictionRhs, solverStep.m_frictionRhsFactor);
        dvOut.setSub(frictionRhs, vel);
    }
}
