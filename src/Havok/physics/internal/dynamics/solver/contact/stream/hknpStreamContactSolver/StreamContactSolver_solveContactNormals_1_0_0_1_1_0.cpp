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
    hkSimdFloat32 clipAbove(hkSimdFloat32 impulse) {
        hkSimdFloat32 unclipped = impulse;
        hkSimdFloat32 limit = maxImpulseToAppply;
        wasClipped |= unclipped.isGreater(maxImpulseThreshold);
        hkVector4fComparison exceeds = unclipped.greater(maxImpulseThreshold);
        impulse.m_real = _mm_or_ps(_mm_and_ps(limit.m_real, exceeds.m_mask),
                                   _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
        hkSimdFloat32 clippedSum, unclippedSum;
        unclippedSum = hkSimdFloat32::fromFloat(sumUnclipped);
        unclippedSum.add(unclipped);
        clippedSum.load<1>(&sumClipped);
        clippedSum.add(impulse);
        unclippedSum.store<1>(&sumUnclipped);
        clippedSum.store<1>(&sumClipped);
        return impulse;
    }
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
template <int CLIP>
static __forceinline hkSimdFloat32 clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                                       hkSimdFloat32 &previous, float *storedImpulse) {
    hkSimdFloat32 lower;
    lower.setZero();
    if (clipper.enableSticky)
        lower = -previous;
    impulse.setMax(lower, impulse);
    if (CLIP) {
        impulse = clipper.clipAbove(impulse);
    }
    (impulse + previous).store<1>(storedImpulse);
    return impulse;
}
template <int STATIC_B>
static __forceinline void applyImpulseBroadscast(const hkVector4f &normal, const JacAngular &aj,
                                                hkSimdFloat32 impulse, VelocityAccumulator &accum) {
    hkVector4f &angularB = accum.m_angVelB;
    hkVector4f scale[2] = {accum.m_invMassA, accum.m_invMassB};
    scale[0].mul(impulse);
    if (!STATIC_B)
        scale[1].mul(impulse);
    accum.m_linVelA.addMul(scale[0].getComponent<3>(), normal);
    if (!STATIC_B)
        accum.m_linVelB.subMul(scale[1].getComponent<3>(), normal);
    accum.m_angVelA.addMul(scale[0], aj.m_angular[0]);
    if (!STATIC_B) {
        scale[1].mul(aj.m_angular[1]);
        scale[1].add(angularB);
        angularB = scale[1];
    }
    accum.m_iterSumImpulses.add(impulse);
}
template <int, int, int, int, int, int>
void solveContactNormals(hknpCsUint8Reader &, const hknpStreamContactJacobian *, VelocityAccumulator &,
                         ImpulseClipper &, SolveStateHdr *, ConvergeState &, Stats &);

// src: PC_PDB_2019 0x1416ccdd0
template <>
void solveContactNormals<1, 0, 0, 1, 1, 0>(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *jh,
                                           VelocityAccumulator &accum, ImpulseClipper &clipper,
                                           SolveStateHdr *state, ConvergeState &converge, Stats &stats) {
    const JacAngular *angular = reinterpret_cast<const JacAngular *>(jh + 1);
    for (int point = 0; point < jh->m_numPoints; ++point, ++angular) {
        enum { AngularB, RelativeLinear, AngularA };
        hkVector4f contributions[3] = {angular->m_angular[1], accum.m_linVelA, angular->m_angular[0]};
        contributions[AngularB].mul(accum.m_angVelB);
        contributions[RelativeLinear].sub(accum.m_linVelB);
        contributions[RelativeLinear].mul(jh->m_normal);
        contributions[AngularA].mul(accum.m_angVelA);
        contributions[AngularB].add(contributions[AngularA]);
        contributions[AngularB].add(contributions[RelativeLinear]);
        hkSimdFloat32 dv = angular->m_angular[1].getComponent<3>() - contributions[AngularB].horizontalAdd<3>();
        hkSimdFloat32 previous, active;
        previous.load<1>(state->normalImpulse(point));
        active.setMax(previous, dv);
        if (active.isGreaterZero()) {
            hkSimdFloat32 impulse = angular->getEffMass() * dv;
            hkSimdFloat32 applied =
                clipAndStoreImpulse<1>(clipper, impulse, previous, state->normalImpulse(point));
            applyImpulseBroadscast<0>(jh->m_normal, *angular, applied, accum);
        }
    }
}
} // namespace StreamContactSolver
