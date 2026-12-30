#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"

class hknpCsUint8Reader;
struct hknpSolverVelocity;
class hknpManifoldCollisionCache;
struct hknpStreamContactJacobian {
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType, m_clipImpulseFraction,
        m_padding0;
    hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    hkUint32 m_padding1;
    hkVector4f m_normal;
    hkUint16 m_contactPlaneNormal[3], m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
    hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
    hkVector4f m_invMassA, m_invMassB;
    hknpSolverVelocity *m_velA;
    hknpSolverVelocity *m_velB;
    hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
    hkSimdFloat32 maxImpulseThreshold, maxImpulseToAppply;
    float sumUnclipped, sumClipped;
    unsigned wasClipped;
    bool hasModifier, enableSticky;
};
struct SolveStateHdr {
    float frictionFraction, firstNormalImpulse;
    float *normalImpulse(int i) { return &firstNormalImpulse + i; }
};
struct ConvergeState {
    hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
    hkVector4f m_angular[2];
    hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
static __forceinline hkSimdFloat32 clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 impulse,
                                                       float *stored) {
    hkSimdFloat32 old;
    old.load<1>(stored);
    hkSimdFloat32 lower;
    lower.setZero();
    if (clipper.enableSticky)
        lower = -old;
    impulse.setMax(lower, impulse);
    (impulse + old).store<1>(stored);
    return impulse;
}
template <int STATIC_B>
static __forceinline void applyImpulseBroadscast(const hkVector4f &normal, const JacAngular &aj,
                                                 hkSimdFloat32 impulse, VelocityAccumulator &accum) {
    hkVector4f scaleA, scaleB;
    scaleA.setMul(impulse, accum.m_invMassA);
    if (!STATIC_B)
        scaleB.setMul(impulse, accum.m_invMassB);
    accum.m_linVelA.addMul(scaleA.getComponent<3>(), normal);
    if (!STATIC_B)
        accum.m_linVelB.subMul(scaleB.getComponent<3>(), normal);
    accum.m_angVelA.addMul(scaleA, aj.m_angular[0]);
    if (!STATIC_B)
        accum.m_angVelB.addMul(scaleB, aj.m_angular[1]);
    accum.m_iterSumImpulses.add(impulse);
}
template <int StaticB, int Normal, int Clip, int Converge, int StatsEnabled>
void solveContactNormalsConverge(hknpCsUint8Reader &, const hknpStreamContactJacobian *,
                                 VelocityAccumulator &, ImpulseClipper &, SolveStateHdr *, ConvergeState &,
                                 Stats &);

// src: PC_PDB_2019 0x1416cd350
template <>
void solveContactNormalsConverge<1, 1, 0, 1, 0>(hknpCsUint8Reader &reader,
                                                const hknpStreamContactJacobian *jh,
                                                VelocityAccumulator &accum, ImpulseClipper &clipper,
                                                SolveStateHdr *state, ConvergeState &converge,
                                                Stats &stats) {
    converge.maxDv.setZero();
    int z = 0;
    do {
        const JacAngular *angular = reinterpret_cast<const JacAngular *>(jh + 1);
        for (int pi = 0; pi < jh->m_numPoints; ++pi, ++angular) {
            hkVector4f contributions[2] = {accum.m_linVelA, accum.m_angVelA};
            contributions[0].mul(jh->m_normal);
            contributions[1].mul(angular->m_angular[0]);
            contributions[0].add(contributions[1]);
            hkSimdFloat32 dv =
                angular->m_angular[1].getComponent<3>() - contributions[0].horizontalAdd<3>();
            converge.maxDv.setMax(converge.maxDv, dv);
            hkSimdFloat32 previous, active;
            previous.load<1>(state->normalImpulse(pi));
            active.setMax(previous, dv);
            if (active.isGreaterZero()) {
                hkSimdFloat32 impulse =
                    clipAndStoreImpulse(clipper, angular->getEffMass() * dv, state->normalImpulse(pi));
                applyImpulseBroadscast<1>(jh->m_normal, *angular, impulse, accum);
            }
        }
    } while (++z < 16 && converge.maxDv.isGreaterEqual(hkSimdFloat32::getConstant<HK_QUADREAL_1>()));
}
} // namespace StreamContactSolver
