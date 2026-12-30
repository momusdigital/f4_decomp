// Functions of Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416c5c40  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1201
namespace ns_StreamContactSolver_buildPairEffMass_1_StreamContactSolver_JacAngular {
namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5c40
    template <>
    void buildPairEffMass<1, JacAngular>(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        JacAngular* __restrict ja0,
        JacAngular* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1; effm1.setMul(angA1, invInertiaA);
        hkVector4f sm = invInertiaA;
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }
}
}   // namespace ns_StreamContactSolver_buildPairEffMass_1_StreamContactSolver_JacAngular

// @f4 0x1416c5d50  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1201
namespace ns_StreamContactSolver_buildPairEffMass_1_hkp1Lin2AngJacobian {
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    template <int N, typename T>
    void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5d50
    template <>
    void buildPairEffMass<1, hkp1Lin2AngJacobian>(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkp1Lin2AngJacobian* __restrict ja0,
        hkp1Lin2AngJacobian* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1; effm1.setMul(angA1, invInertiaA);
        hkVector4f sm = invInertiaA;
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }
}
}   // namespace ns_StreamContactSolver_buildPairEffMass_1_hkp1Lin2AngJacobian

// @f4 0x1416c5fa0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1201
namespace ns_StreamContactSolver_buildPairEffMass_0_hkp1Lin2AngJacobian {
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    template <int T, class Jacobian>
    void buildPairEffMass(
        hkVector4f const& invInertiaA,
        hkVector4f const& invInertiaB,
        hkSimdFloat32 const& effmFactor,
        Jacobian* __restrict ja0,
        Jacobian* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5fa0
    template <>
    void buildPairEffMass<0, hkp1Lin2AngJacobian>(
        hkVector4f const& invInertiaA,
        hkVector4f const& invInertiaB,
        hkSimdFloat32 const& effmFactor,
        hkp1Lin2AngJacobian* __restrict ja0,
        hkp1Lin2AngJacobian* __restrict ja1)
    {
        hkVector4f angA0;
        angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]);
        angA0.zeroComponent<3>();
        angA0.mul(invInertiaA);

        hkVector4f angB0;
        angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]);
        angB0.zeroComponent<3>();
        angB0.mul(invInertiaB);

        hkVector4f angA1;
        angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]);
        angA1.zeroComponent<3>();
        angA1.mul(invInertiaA);

        hkVector4f angB1;
        angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]);
        angB1.zeroComponent<3>();
        angB1.mul(invInertiaB);

        hkVector4f effm0 = angB0;
        effm0.add(angA0);
        hkVector4f effm1 = angB1;
        effm1.add(angA1);

        hkVector4f sm;
        sm.setAdd(invInertiaA, invInertiaB);
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 e0;
        e0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 e1;
        e1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(e0);
        ja1->setEffMass(e1);
    }
}
}   // namespace ns_StreamContactSolver_buildPairEffMass_0_hkp1Lin2AngJacobian

// @f4 0x1416ccc20  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2202
#pragma push_macro("g_vectorfConstants")
namespace ns_StreamContactSolver_solveContactNormals_1_0_0_1_1_1 {
#define g_vectorfConstants g_vectorfConstants_2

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
    hkVector4f linVelA = accum.m_linVelA;
    hkVector4f angularVelocityB = accum.m_angVelB;
    hkVector4f scale[2];
    scale[0].setMul(impulse, accum.m_invMassA);
    if (!STATIC_B)
        scale[1].setMul(impulse, accum.m_invMassB);
    hkVector4f linVelB = accum.m_linVelB;
    linVelA.addMul(scale[0].getComponent<3>(), normal);
    accum.m_linVelA = linVelA;
    if (!STATIC_B) {
        linVelB.subMul(scale[1].getComponent<3>(), normal);
        accum.m_linVelB = linVelB;
    }
    accum.m_angVelA.addMul(scale[0], aj.m_angular[0]);
    if (!STATIC_B) {
        scale[1].mul(aj.m_angular[1]);
        scale[1].add(angularVelocityB);
        accum.m_angVelB = scale[1];
    }
    accum.m_iterSumImpulses.add(impulse);
}
template <int, int, int, int, int, int>
void solveContactNormals(hknpCsUint8Reader &, const hknpStreamContactJacobian *, VelocityAccumulator &,
                         ImpulseClipper &, SolveStateHdr *, ConvergeState &, Stats &);

// src: PC_PDB_2019 0x1416ccc20
template <>
void solveContactNormals<1, 0, 0, 1, 1, 1>(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *jh,
                                           VelocityAccumulator &accum, ImpulseClipper &clipper,
                                           SolveStateHdr *state, ConvergeState &converge, Stats &stats) {
    // The variable-length array of angular rows immediately follows the contact header.
    const JacAngular *angular = reinterpret_cast<const JacAngular *>(jh + 1);
    for (int point = 0; point < jh->m_numPoints; ++point, ++angular) {
        enum { AngularA, AngularB, RelativeLinear };
        hkVector4f contributions[3] = {accum.m_angVelA, angular->m_angular[1], accum.m_linVelA};
        contributions[AngularA].mul(angular->m_angular[0]);
        contributions[AngularB].mul(accum.m_angVelB);
        contributions[RelativeLinear].sub(accum.m_linVelB);
        contributions[RelativeLinear].mul(jh->m_normal);
        contributions[AngularA].add(contributions[AngularB]);
        contributions[AngularA].add(contributions[RelativeLinear]);
        hkSimdFloat32 dv = angular->m_angular[1].getComponent<3>() - contributions[AngularA].horizontalAdd<3>();
        converge.maxDv.setMax(converge.maxDv, dv);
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
}   // namespace ns_StreamContactSolver_solveContactNormals_1_0_0_1_1_1
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416cefb0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:870
#pragma push_macro("g_vectorfConstants")
namespace ns_StreamContactSolver_solvePairNormal_1_1_0_1 {
#define g_vectorfConstants g_vectorfConstants_2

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
static __forceinline void clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                                       hkSimdFloat32 old, float *stored) {
  hkSimdFloat32 lower;
  lower.setZero();
  if (clipper.enableSticky)
    lower = -old;
  impulse.setMax(lower, impulse);
  (old + impulse).store<1>(stored);
}
static __forceinline void applyImpulseBroadscast(const hkVector4f &normal, const JacAngular &aj,
                                                 hkSimdFloat32 impulse, VelocityAccumulator &accum) {
  PairVelocities &velocity = accum;
  hkVector4f scaleA;
  scaleA.setMul(impulse, accum.m_invMassA);
  velocity.m_linVelA.addMul(scaleA.getComponent<3>(), normal);
  velocity.m_angVelA.addMul(scaleA, aj.m_angular[0]);
  hkSimdFloat32 sum = accum.m_iterSumImpulses;
  sum.add(impulse);
  accum.m_iterSumImpulses = sum;
}
static __forceinline hkSimdFloat32 calcPairDependency(const JacAngular &aj0, const JacAngular &aj1,
                                                      const VelocityAccumulator &accum) {
  hkVector4f crossMass;
  crossMass.setMul(aj0.m_angular[0], aj1.m_angular[0]);
  crossMass.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  hkSimdFloat32 coupling = crossMass.dot<4>(accum.m_invMassA);
  return coupling;
}
template <int, int, int, int>
void solvePairNormal(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                     VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                     ConvergeState &converge, Stats &stats);

// src: PC_PDB_2019 0x1416cefb0
template <>
void solvePairNormal<1, 1, 0, 1>(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                                VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                ConvergeState &converge, Stats &stats) {
  hkSimdFloat32 dv0 = calcNormalVelDiff(header, aj0[0], accum);
  converge.maxDv.setMax(converge.maxDv, dv0);
  const JacAngular &second = aj0[1];
  hkSimdFloat32 dv1 = calcNormalVelDiff(header, second, accum);
  converge.maxDv.setMax(converge.maxDv, dv1);
  hkSimdFloat32 old0;
  old0.load<1>(state->normalImpulse(pi));
  hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
  clipAndStoreImpulse(clipper, impulse0, old0, state->normalImpulse(pi));
  applyImpulseBroadscast(header->m_normal, aj0[0], impulse0, accum);
  dv1.subMul(impulse0, calcPairDependency(aj0[0], second, accum));
  hkSimdFloat32 old1, checkdv1;
  old1.load<1>(state->normalImpulse(pi + 1));
  checkdv1.setMax(old1, dv1);
  if (!checkdv1.isGreaterZero())
    return;
  hkSimdFloat32 impulse1 = dv1 * second.getEffMass();
  clipAndStoreImpulse(clipper, impulse1, old1, state->normalImpulse(pi + 1));
  applyImpulseBroadscast(header->m_normal, second, impulse1, accum);
}
} // namespace StreamContactSolver
}   // namespace ns_StreamContactSolver_solvePairNormal_1_1_0_1
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416cf310  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:870
namespace ns_StreamContactSolver_solvePairNormal_0_1_1_1 {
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
  hkSimdFloat32 maxImpulseThreshold, maxImpulseToApply;
  float sumUnclipped, sumClipped;
  unsigned wasClipped;
  bool hasModifier, enableSticky;
  hkSimdFloat32 clipAbove(hkSimdFloat32 unclipped) {
    hkSimdFloat32 impulse;
    const hkSimdFloat32 threshold = maxImpulseThreshold;
    wasClipped |= unclipped.isGreater(threshold);
    hkVector4fComparison exceeds = unclipped.greater(threshold);
    impulse.m_real = _mm_or_ps(_mm_and_ps(exceeds.m_mask, maxImpulseToApply.m_real),
                               _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
    hkSimdFloat32 clippedSum, unclippedSum;
    unclippedSum = hkSimdFloat32::fromFloat(sumUnclipped);
    unclippedSum.add(unclipped);
    float &limitedTotal = sumClipped;
    clippedSum.load<1>(&limitedTotal);
    clippedSum.add(impulse);
    unclippedSum.store<1>(&sumUnclipped);
    clippedSum.store<1>(&limitedTotal);
    return impulse;
  }
};
struct SolveStateHdr {
  float frictionFraction;
  float normalImpulses[1];
  float *normalImpulse(int i) { return normalImpulses + i; }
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
  hkVector4f linear;
  linear.setSub(accum.m_linVelA, accum.m_linVelB);
  linear.mul(header->m_normal);
  hkVector4f angular;
  angular.setMul(accum.m_angVelA, aj.m_angular[0]);
  angular.addMul(accum.m_angVelB, aj.m_angular[1]);
  angular.add(linear);
  return aj.m_angular[1].getComponent<3>() - angular.horizontalAdd<3>();
}

static __forceinline void clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                                       const hkSimdFloat32 &old, float *stored) {
  hkSimdFloat32 lower;
  lower.setZero();
  if (clipper.enableSticky)
    lower = -old;
  impulse.setMax(lower, impulse);
  impulse = clipper.clipAbove(impulse);
  (old + impulse).store<1>(stored);
}

static __forceinline void applyImpulseBroadscast(const hkVector4f &normal, const JacAngular &aj,
                                                 const hkSimdFloat32 &impulse, VelocityAccumulator &accum) {
  PairVelocities &velocity = accum;
  hkVector4f &angularB = accum.m_angVelB;
  hkVector4f scale[2];
  scale[0].setMul(impulse, accum.m_invMassA);
  scale[1].setMul(impulse, accum.m_invMassB);
  velocity.m_linVelA.addMul(scale[0].getComponent<3>(), normal);
  velocity.m_linVelB.subMul(scale[1].getComponent<3>(), normal);
  velocity.m_angVelA.addMul(scale[0], aj.m_angular[0]);
  angularB.addMul(scale[1], aj.m_angular[1]);
  accum.m_iterSumImpulses.setAdd(impulse, accum.m_iterSumImpulses);
}

static __forceinline hkSimdFloat32 calcPairDependency(const JacAngular &aj0, const JacAngular &aj1,
                                                      const VelocityAccumulator &accum) {
  hkVector4f crossMass;
  crossMass.setMul(aj0.m_angular[0], aj1.m_angular[0]);
  // Both dot products use body A. The linear weight is set twice.
  crossMass.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  crossMass.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  hkSimdFloat32 coupling = crossMass.dot<4>(accum.m_invMassA);
  coupling.add(crossMass.dot<4>(accum.m_invMassA));
  return coupling;
}
template <int, int, int, int>
void solvePairNormal(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                     VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                     ConvergeState &converge, Stats &stats);

// src: PC_PDB_2019 0x1416cf310
template <>
void solvePairNormal<0, 1, 1, 1>(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                                VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                ConvergeState &converge, Stats &stats) {
  hkSimdFloat32 dv0 = calcNormalVelDiff(header, aj0[0], accum);
  converge.maxDv.setMax(converge.maxDv, dv0);
  hkSimdFloat32 dv1 = calcNormalVelDiff(header, aj0[1], accum);
  converge.maxDv.setMax(converge.maxDv, dv1);
  hkSimdFloat32 old0 = hkSimdFloat32::fromFloat(*state->normalImpulse(pi));
  hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
  clipAndStoreImpulse(clipper, impulse0, old0, state->normalImpulse(pi));
  applyImpulseBroadscast(header->m_normal, aj0[0], impulse0, accum);
  dv1.subMul(impulse0, calcPairDependency(aj0[0], aj0[1], accum));
  hkSimdFloat32 old1, checkdv1;
  old1.setFromFloat(*state->normalImpulse(pi + 1));
  checkdv1.setMax(old1, dv1);
  if (!checkdv1.isGreaterZero())
    return;
  hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
  const JacAngular &second = aj0[1];
  clipAndStoreImpulse(clipper, impulse1, old1, state->normalImpulse(pi + 1));
  applyImpulseBroadscast(header->m_normal, second, impulse1, accum);
}
} // namespace StreamContactSolver
}   // namespace ns_StreamContactSolver_solvePairNormal_0_1_1_1
