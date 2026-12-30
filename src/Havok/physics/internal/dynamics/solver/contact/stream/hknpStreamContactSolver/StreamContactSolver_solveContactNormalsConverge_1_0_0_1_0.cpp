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
template <int STATIC_B>
static __forceinline void applyImpulseBroadscast(const hkVector4f &normal, const JacAngular &aj,
                                                 hkSimdFloat32 impulse, VelocityAccumulator &accum) {
    hkVector4f scale[2];
    scale[0].setMul(impulse, accum.m_invMassA);
    if (!STATIC_B)
        scale[1].setMul(impulse, accum.m_invMassB);
    accum.m_linVelA.addMul(scale[0].getComponent<3>(), normal);
    if (!STATIC_B)
        accum.m_linVelB.subMul(scale[1].getComponent<3>(), normal);
    accum.m_angVelA.addMul(scale[0], aj.m_angular[0]);
    if (!STATIC_B) {
        scale[1].mul(aj.m_angular[1]);
        scale[1].add(accum.m_angVelB);
        accum.m_angVelB = scale[1];
    }
    accum.m_iterSumImpulses.add(impulse);
}
template <int, int, int, int, int>
void solveContactNormalsConverge(hknpCsUint8Reader &, const hknpStreamContactJacobian *,
                                 VelocityAccumulator &, ImpulseClipper &, SolveStateHdr *, ConvergeState &,
                                 Stats &);

// src: 0x1416cd660 solver specialization symbol
template <>
void solveContactNormalsConverge<1, 0, 0, 1, 0>(hknpCsUint8Reader &reader,
                                                const hknpStreamContactJacobian *jh,
                                                VelocityAccumulator &accum, ImpulseClipper &clipper,
                                                SolveStateHdr *state, ConvergeState &converge,
                                                Stats &stats) {
    converge.maxDv.setZero();
    int iteration = 0;
    do {
        const JacAngular *angular = reinterpret_cast<const JacAngular *>(jh + 1);
        for (int point = 0; point < jh->m_numPoints; ++point, ++angular) {
            enum { AngularB, RelativeLinear, AngularA };
            hkVector4f contributions[3] = {angular->m_angular[1], accum.m_linVelA, accum.m_angVelA};
            contributions[AngularB].mul(accum.m_angVelB);
            contributions[RelativeLinear].sub(accum.m_linVelB);
            contributions[RelativeLinear].mul(jh->m_normal);
            contributions[AngularA].mul(angular->m_angular[0]);
            contributions[AngularB].add(contributions[AngularA]);
            contributions[AngularB].add(contributions[RelativeLinear]);
            hkSimdFloat32 dv = angular->m_angular[1].getComponent<3>() - contributions[AngularB].horizontalAdd<3>();
            converge.maxDv.setMax(converge.maxDv, dv);
            hkSimdFloat32 previous, active;
            previous.load<1>(state->normalImpulse(point));
            active.setMax(previous, dv);
            if (active.isGreaterZero()) {
                hkSimdFloat32 impulse = angular->getEffMass() * dv;
                hkSimdFloat32 lower;
                lower.setZero();
                if (clipper.enableSticky)
                    lower = -previous;
                impulse.setMax(lower, impulse);
                previous.add(impulse);
                previous.store<1>(state->normalImpulse(point));
                applyImpulseBroadscast<0>(jh->m_normal, *angular, impulse, accum);
            }
        }
    } while (++iteration < 16 && converge.maxDv.isGreaterEqual(hkSimdFloat32::getConstant<HK_QUADREAL_1>()));
}
} // namespace StreamContactSolver
