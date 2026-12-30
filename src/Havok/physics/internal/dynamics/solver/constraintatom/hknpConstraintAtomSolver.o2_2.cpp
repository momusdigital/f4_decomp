// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkpSolverElemTemp.h"

// @f4 0x1417a7770  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:499
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2

struct hkpSolverInfo;
struct hknpAtomSolverStep;
class hknpVelocityAccumulator {
public:
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
};
class hknpStableStiffSpringSchema {
public:
  hkVector4f m_limits, m_armVecA, m_armVecB;
  hkVector4f m_comAinWorld;
  hkQuaternionf m_coreQworldA;
  hkVector4f m_comBinWorld;
  hkQuaternionf m_coreQworldB;
};
extern void hknpAtomSolverFunctions_getFuturePositions(const hkpSolverInfo &,
                          const hknpVelocityAccumulator *, const hkVector4f &,
                          const hkQuaternionf &,
                          const hknpVelocityAccumulator *, const hkVector4f &,
                          const hkQuaternionf &, hkQTransform *__restrict,
                          hkQTransform *__restrict);

static inline hkVector4f rotateArm(const hkQuaternionf &rotation,
                                   const hkVector4f &localArm) {
  hkVector4f result;
  result._setRotatedDir(rotation, localArm);
  result.mul(localArm.getComponent<3>());
  return result;
}

static inline hkVector4f localAngular(hkQuaternionf rotation,
                                      const hkVector4f &impulse) {
  hkVector4f delta;
  delta._setRotatedInverseDir(rotation, impulse);
  return delta;
}
namespace hknpAtomSolverFunctions {
// src: SYMBOL_MAP 0x1417a7770
template <class Accumulator, class SolverInfo, class SolverStep, class Schema>
void solveStableStiffSpring(const SolverInfo &info, const SolverStep &,
                            const Schema &schema, Accumulator *__restrict regA,
                            Accumulator *__restrict regB,
                            hkpSolverElemTemp *__restrict temps) {
  hkQTransform futureComA, futureComB;
  hknpAtomSolverFunctions_getFuturePositions(info, regA, schema.m_comAinWorld, schema.m_coreQworldA,
                regB, schema.m_comBinWorld, schema.m_coreQworldB, &futureComA,
                &futureComB);
  hkVector4f futureArmA = rotateArm(futureComA.getRotation(), schema.m_armVecA);
  hkVector4f futureArmB = rotateArm(futureComB.getRotation(), schema.m_armVecB);
  const hkVector4f &weightsA = regA->m_invMasses;
  hkVector4f futurePivotA, futurePivotB, springVec, direction;
  futurePivotA.setAdd(futureComA.getTranslation(), futureArmA);
  futurePivotB.setAdd(futureComB.getTranslation(), futureArmB);
  springVec.setSub(futurePivotA, futurePivotB);
  hkSimdFloat32 length = direction.setNormalizedEnsureUnitLength<3>(springVec);
  const hkVector4f &limits = schema.m_limits;
  hkSimdFloat32 high = limits.getComponent<2>();
  hkSimdFloat32 low = limits.getComponent<1>();
  hkSimdFloat32 upper, bounded;
  hkVector4fComparison below = length.less(low);
  upper.setSelect(high.less(length), high, length);
  bounded.setSelect(below, low, upper);
  hkSimdFloat32 springBias = bounded - length;
  if (springBias.isNotEqualZero()) {
    hkVector4f impAngANeg, impAngB;
    const hkVector4f &weightsB = regB->m_invMasses;
    impAngANeg.setCross(futureArmA, direction);
    impAngB.setCross(futureArmB, direction);
    hkVector4f linearMass, angularA, angularB;
    linearMass.setAdd(weightsA, weightsB);
    linearMass.setMax(linearMass,
                      hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    angularA.setMul(impAngANeg, impAngANeg);
    angularA.mul(weightsA);
    angularB.setMul(impAngB, impAngB);
    angularB.mul(weightsB);
    hkVector4f combined;
    combined.setAdd(angularA, angularB);
    combined.setW(linearMass);
    hkSimdFloat32 invJB;
    invJB.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(
        combined.horizontalAdd<4>());
    hkSimdFloat32 impulse =
        (schema.m_limits.template getComponent<3>() * springBias) * invJB;
    impulse.mul(schema.m_comAinWorld.template getComponent<3>());
    impAngANeg.mul(impulse);
    impAngB.mul(impulse);
    direction.mul(impulse);
    hkVector4f impLocalAngANeg = localAngular(futureComA.getRotation(), impAngANeg);
    hkVector4f impLocalAngB = localAngular(futureComB.getRotation(), impAngB);
    hkVector4f weightedA;
    weightedA.setMul(weightsA, impLocalAngANeg);
    regA->m_angularVel.add(weightedA);
    hkVector4f weightedB;
    weightedB.setMul(weightsB, impLocalAngB);
    regB->m_angularVel.sub(weightedB);
    regA->m_linearVel.addMul(direction,
                             regA->m_invMasses.template getComponent<3>());
    regB->m_linearVel.subMul(direction,
                             regB->m_invMasses.template getComponent<3>());
    hkSimdFloat32 ctraintImpulseApplied;
    ctraintImpulseApplied.load<1>(&temps->m_impulseApplied);
    ctraintImpulseApplied.add(impulse);
    ctraintImpulseApplied.store<1>(&temps->m_impulseApplied);
  }
}
template void
solveStableStiffSpring<hknpVelocityAccumulator, hkpSolverInfo,
                       hknpAtomSolverStep, hknpStableStiffSpringSchema>(
    const hkpSolverInfo &, const hknpAtomSolverStep &,
    const hknpStableStiffSpringSchema &, hknpVelocityAccumulator *__restrict,
    hknpVelocityAccumulator *__restrict, hkpSolverElemTemp *__restrict);
} // namespace hknpAtomSolverFunctions
#pragma pop_macro("g_vectorfConstants")
