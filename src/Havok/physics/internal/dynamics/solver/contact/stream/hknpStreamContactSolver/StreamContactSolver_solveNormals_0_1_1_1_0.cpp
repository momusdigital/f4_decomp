#include "hkPlanarPrelude.h"

class hknpCsUint8Reader;
struct hknpSolverVelocity;
class hknpManifoldCollisionCache;
struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes,
      m_manifoldType, m_clipImpulseFraction, m_padding0;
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
static __forceinline hkSimdFloat32
clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 impulse,
                    hkSimdFloat32 previous, float *storedImpulse) {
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
static __forceinline void
applyImpulseBroadscast(const hkVector4f &normal, const JacAngular &aj,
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
void solveNormals(hknpCsUint8Reader &, const hknpStreamContactJacobian *,
                  VelocityAccumulator &, ImpulseClipper &, SolveStateHdr *,
                  ConvergeState &, Stats &);

// src: PC_PDB_2019 0x1416ce6e0
template <>
void solveNormals<0, 1, 1, 1, 0>(hknpCsUint8Reader &reader,
                                 const hknpStreamContactJacobian *header,
                                 VelocityAccumulator &accum,
                                 ImpulseClipper &clipper, SolveStateHdr *state,
                                 ConvergeState &converge, Stats &stats) {
  const JacAngular *aj = reinterpret_cast<const JacAngular *>(header + 1);
  for (int pi = 0; pi < header->m_numPoints; ++pi, ++aj) {
    hkVector4f angularA, angularB, relativeLinear;
    angularA.setMul(aj->m_angular[0], accum.m_angVelA);
    angularB.setMul(aj->m_angular[1], accum.m_angVelB);
    relativeLinear.setSub(accum.m_linVelA, accum.m_linVelB);
    relativeLinear.mul(header->m_normal);
    angularA.add(angularB);
    angularA.add(relativeLinear);
    hkSimdFloat32 dv =
        aj->m_angular[1].getComponent<3>() - angularA.horizontalAdd<3>();
    hkSimdFloat32 previous =
        hkSimdFloat32::fromFloat(*state->normalImpulse(pi));
    hkSimdFloat32 checkdv;
    checkdv.setMax(previous, dv);
    if (checkdv.isGreaterZero()) {
      hkSimdFloat32 impulse = clipAndStoreImpulse<1>(
          clipper, aj->getEffMass() * dv, previous, state->normalImpulse(pi));
      applyImpulseBroadscast<0>(header->m_normal, *aj, impulse, accum);
    }
  }
}
} // namespace StreamContactSolver
