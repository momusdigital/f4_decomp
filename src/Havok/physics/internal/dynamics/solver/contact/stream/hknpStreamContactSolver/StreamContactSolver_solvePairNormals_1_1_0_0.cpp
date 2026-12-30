#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"

class hknpCsUint8Reader;
struct hknpSolverVelocity;
class hknpManifoldCollisionCache;
struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType,
      m_clipImpulseFraction, m_padding0;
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
  float frictionFraction;
  float firstNormalImpulse;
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
static __forceinline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian *header,
                                                     const JacAngular &aj,
                                                     const VelocityAccumulator &accum) {
  hkVector4f linear = accum.m_linVelA;
  linear.mul(header->m_normal);
  hkVector4f angular;
  angular.setMul(accum.m_angVelA, aj.m_angular[0]);
  angular.add(linear);
  return aj.m_angular[1].getComponent<3>() - angular.horizontalAdd<3>();
}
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
static __forceinline void applyImpulseBroadscast(const hkVector4f &normal, const JacAngular &aj,
                                                 const hkSimdFloat32& impulse, VelocityAccumulator &accum) {
  PairVelocities& velocity = accum;
  hkVector4f scaleA;
  scaleA.setMul(impulse, accum.m_invMassA);
  velocity.m_linVelA.addMul(scaleA.getComponent<3>(), normal);
  velocity.m_angVelA.addMul(scaleA, aj.m_angular[0]);
  accum.m_iterSumImpulses.add(impulse);
}
static __forceinline hkSimdFloat32 calcPairDependency(const JacAngular *aj,
                                                      const VelocityAccumulator &accum) {
  hkVector4f crossMass;
  crossMass.setMul(aj[0].m_angular[0], aj[1].m_angular[0]);
  crossMass.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  hkSimdFloat32 coupling = crossMass.dot<4>(accum.m_invMassA);
  return coupling;
}
static __forceinline void solvePairNormal(const hknpStreamContactJacobian *header, const JacAngular *aj0,
                                          int pi, VelocityAccumulator &accum, ImpulseClipper &clipper,
                                          SolveStateHdr *state) {
  hkSimdFloat32 dv0 = calcNormalVelDiff(header, aj0[0], accum);
  hkSimdFloat32 dv1 = calcNormalVelDiff(header, aj0[1], accum);
  hkSimdFloat32 impulse0 =
      clipAndStoreImpulse(clipper, dv0 * aj0[0].getEffMass(), state->normalImpulse(pi));
  applyImpulseBroadscast(header->m_normal, aj0[0], impulse0, accum);
  dv1.subMul(impulse0, calcPairDependency(aj0, accum));
  hkSimdFloat32 old;
  old.load<1>(state->normalImpulse(pi + 1));
  hkSimdFloat32 active;
  active.setMax(old, dv1);
  if (!active.isGreaterZero())
    return;
  hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
  hkSimdFloat32 lower;
  lower.setZero();
  if (clipper.enableSticky)
    lower = -old;
  impulse1.setMax(lower, impulse1);
  hkSimdFloat32 total;
  total.setAdd(old, impulse1);
  total.store<1>(state->normalImpulse(pi + 1));
  applyImpulseBroadscast(header->m_normal, aj0[1], impulse1, accum);
}
template <int STATIC_B, int PAIR, int CLIP, int CONVERGE>
void solvePairNormals(hknpCsUint8Reader &, const hknpStreamContactJacobian *, VelocityAccumulator &,
                      ImpulseClipper &, SolveStateHdr *, ConvergeState &, Stats &);

// src: shared symbol map 0x1416d0510
template <>
void solvePairNormals<1, 1, 0, 0>(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *header,
                                  VelocityAccumulator &accum, ImpulseClipper &clipper,
                                  SolveStateHdr *state, ConvergeState &converge, Stats &stats) {
  const JacAngular *aj0 = reinterpret_cast<const JacAngular *>(header + 1);
  for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
    solvePairNormal(header, aj0, pi, accum, clipper, state);
}
} // namespace StreamContactSolver
