#include "f4_common.h"
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpMxContactSolver
#include "hkPlanarPrelude.h"

struct hknpContactSolverTemp
{
    hkFloat32 m_impulse;
};

template <int N>
struct hknpMxContactJacobianBase
{
    struct Header
    {
        uint32_t m_unk00;
        uint32_t m_unk04;
        uint32_t m_unk08;
        uint32_t m_unk0C;
        uint32_t m_unk10;
        uint32_t m_unk14;
        hkUint8 m_unk18;
        hkUint8 m_unk19;
        hkUint8 m_unk1A;
        hkUint8 m_unk1B;
        hkUint8 m_numContactPoints;
        hkUint8 m_unk1D;
        hkUint8 m_maxImpulseFactor;
        hkUint8 m_unk1F;
        uint32_t m_unk20;
        uint32_t m_unk24;
        uint64_t m_unk28;
    };

    struct ContactPoint
    {
        hkMxHalf8<N> m_angular;
        hkFloat32 m_effMass[N];
        hkFloat32 m_rhs[N];
    };

    Header m_headers[N];                        // 0x00
    hkUint8 m_noNegativeImpulse;                // 0x30
    hkUint8 m_flags1;                           // 0x31
    hkUint8 m_maxNumContactPoints;              // 0x32
    hkFloat32 m_maxImpulse[N];                  // 0x34
    __declspec(align(16)) hkFloat32 m_unk40[N]; // 0x40
    hkMxVectorf<N> m_linear0;                   // 0x50
    ContactPoint m_contactPoints[4];            // 0x60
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

    template <int C, int D>
    void calculateAndApplyNormalForces(
        int contactPointIdx,
        const hkVector4fComparison* __restrict filter,
        hkVector4f* __restrict maxDv);
};

// The per-contact-point angular rows, unpacked from their hkHalf storage
static __forceinline void unpackContactPointAngular(
    const hknpMxContactJacobianBase<1>& jac, int contactPointIdx,
    hkMxVectorf<1>& angularA, hkMxVectorf<1>& angularB)
{
    jac.m_contactPoints[contactPointIdx].m_angular.unpack(angularA, angularB);
}

// The relative normal velocity of one contact point: (linear0 . linearVelocityA) + (angular . angularVelocityA)
static __forceinline hkSimdFloat32 getLinearDv0ForBatch(
    const hkMxVectorf<1>& linear0,
    const hkMxVectorf<1>& linVelA,
    const hkMxVectorf<1>& angA,
    const hkMxVectorf<1>& angVelA)
{
    hkMxVectorf<1> lin;
    lin.setMul(linVelA, linear0);
    hkMxVectorf<1> ang;
    ang.setMul(angA, angVelA);
    ang.add(lin);
    hkSimdFloat32 out;
    ang.horizontalAdd<3>(out);
    return out;
}

// src: PC_PDB_2019 0x1417b4c80
template <>
template <>
void VelocitiesForContactPoints<1, 0>::calculateAndApplyNormalForces<1, 1>(
    int contactPointIdx,
    const hkVector4fComparison* __restrict filter,
    hkVector4f* __restrict maxDv)
{
    hkMxVectorf<1> angularA, angularB;
    unpackContactPointAngular(*m_jac, contactPointIdx, angularA, angularB);
    hkSimdFloat32 rhs;
    rhs.setFromFloat(m_jac->m_contactPoints[contactPointIdx].m_rhs[0]);
    hkSimdFloat32 impulseApplied;
    impulseApplied.setFromFloat(m_temps[contactPointIdx].m_impulse);
    rhs.sub(getLinearDv0ForBatch(m_linear0, m_linearVelocityA, angularA, m_angularVelocityA));

    hkSimdFloat32 maxcheck;
    maxcheck.setMax(rhs, impulseApplied);
    if (maxcheck.isGreaterZero())
    {
        const hknpMxContactJacobianBase<1>* jac = m_jac;
        hkVector4f rhsVec;
        rhsVec.setAll(rhs);
        maxDv->setMax(*maxDv, rhsVec);

        hkVector4fComparison mask;
        mask.set((hkVector4ComparisonMask::Mask)((-(int)jac->m_noNegativeImpulse) & 0xf));

        hkSimdFloat32 minImpulse;
        minImpulse.setSelect(mask, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), -impulseApplied);

        hkSimdFloat32 effMass;
        effMass.load<1>(jac->m_contactPoints[contactPointIdx].m_effMass);

        hkSimdFloat32 impulse;
        impulse.setMul(effMass, rhs);
        impulse.setMax(minImpulse, impulse);

        m_sumImpulsesUnclipped.add(impulse);

        hkSimdFloat32 maxImpulse;
        maxImpulse.load<1>(jac->m_maxImpulse);
        hkVector4fComparison exceeds = maxImpulse.less(impulse);
        if (exceeds.anyIsSet())
        {
            hkSimdFloat32 factor;
            factor.setFromUint8(jac->m_headers[0].m_maxImpulseFactor);
            factor.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
            factor.mul(maxImpulse);
            impulse.setSelect(exceeds, factor, impulse);
        }

        // Q14: Route through hkMxRealf<1> so MSVC loads m_sumImpulses into xmm0 before addps xmm0, xmm3.
        hkMxRealf<1> sumClipped(m_sumImpulses);
        sumClipped.add(hkMxRealf<1>(impulse));
        m_sumImpulses = sumClipped.getReal<0>();

        hkMxVectorf<1> invInertiaImpulseA;
        invInertiaImpulseA.setMul(hkMxRealf<1>(impulse), m_invInertiaA);
        hkMxVectorf<1> linImpulseA;
        linImpulseA.setScalarBroadcast<3>(invInertiaImpulseA);
        linImpulseA.mul(m_linear0);
        m_linearVelocityA.add(linImpulseA);
        m_angularVelocityA.addMul(invInertiaImpulseA, angularA);

        impulse.add(impulseApplied);
        impulse.store<1>(&m_temps[contactPointIdx].m_impulse);
    }
}
