// Functions of Havok/physics/physics/dynamics/modifier/restitution/hknpRestitutionModifier in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpRestitutionModifier
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hknpCollisionTypes.h"

// @f4 0x14177ef00  Havok/physics/physics/dynamics/modifier/restitution/hknpRestitutionModifier.cpp:84
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpRestitutionModifier_postContactJacobianSetup {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpRestitutionModifier
#define g_vectorfConstants g_vectorfConstants_2

namespace hknpContactSolverType {
enum Enum { SOLVER_DEFAULT = 0 };
}
struct hknpSimulationThreadContext {
  const void *m_world, *m_qualities;
  unsigned m_numQualities;
  const hknpMaterial* m_materials;
  unsigned m_numMaterials;
  const void *m_motionProperties, *m_modifierManager, *m_shapeTagCodec;
  hknpContactSolverType::Enum m_contactSolverType;
};
struct hknpManifold {
  int m_numPoints;
  float m_minimumDistance;
  hkVector4f m_normal, m_weldNormal;
  float m_distances[4];
  hkVector4f m_positions[4], m_gskPosition;
  unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface,
      m_isNewManifold;
  int m_numVerticesOfQuad;
  const hknpMaterial* m_materialB;
  unsigned m_shapeKeyA, m_shapeKeyB;
  void *m_collisionCache, *m_collisionCacheInMainMemory;
  hkVector4f m_comAOffset, m_comBOffset;
  hkVector4f m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};
struct RestitutionData {
  hkVector4f m_velocities;
  unsigned m_pointIds[4];
};
struct hknpManifoldCollisionCache {
  unsigned m_bodyA, m_bodyB;
  unsigned char m_type, m_sizeDiv16, m_scratch, m_propertyOffsetDiv16;
  unsigned short m_linearTim, m_qualityFlags;
  unsigned char m_vertexIds[4], m_dimAb, m_propertyKeysUsed;
  unsigned short m_shapeBmaterialId;
  unsigned m_propertyOffsets, m_separatingNormal;
  struct ManifoldSolverInfo {
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex, m_flags;
  };
  mutable ManifoldSolverInfo m_manifoldSolverInfo;
  unsigned m_collisionFlags;
  const void *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
  hkHalf m_friction, m_staticFrictionExtra, m_restitution, m_maxImpulse;
  unsigned char m_fractionOfClippedImpulseToApply, m_numContactPoints;
  void getPointIds(unsigned *) const;
  RestitutionData *accessRestitution() const {
    if (!(m_propertyKeysUsed & 2))
      return 0;
    int offset =
        (m_propertyOffsetDiv16 * 4 + ((m_propertyOffsets >> 4) & 15)) * 4;
    return reinterpret_cast<RestitutionData *>(hkAddByteOffset(
        const_cast<hknpManifoldCollisionCache *>(this), offset));
  }
};
struct hknpContactJacobian;
template <class Id, class Value>
void hkShuffleById(int, const Id *, const Value *, const Id *, const Value &,
                   Value *__restrict);
namespace hknpContactJacobianUtil {
void enableStickiness(hknpContactSolverType::Enum, hknpContactJacobian *, bool);
}
// The return value bounds the contact loop.
extern int hknpContactJacobianUtil_getNumContactPoints(hknpContactSolverType::Enum,
                         const hknpContactJacobian *);
namespace hknpContactJacobianUtil {
void getProjVelDiff(hknpContactSolverType::Enum, const hknpContactJacobian *,
                    const hknpMotion &, const hknpMotion &, const hkVector4f &,
                    hkSimdFloat32 *);
}
// One accessor supplies effective mass and the other supplies the writable
// velocity term.
extern float *hknpContactJacobianUtil_accessPointEffectiveMass(hknpContactSolverType::Enum,
                            const hknpContactJacobian *, int);
extern float *hknpContactJacobianUtil_accessPointRhs(hknpContactSolverType::Enum,
                            const hknpContactJacobian *, int);
namespace hknpContactJacobianUtil {
void scaleFriction(hknpContactSolverType::Enum, hknpContactJacobian *, float,
                   float);
}
extern bool g_preHNP523Fix;
extern const float hknpRestitutionModifier_s_contactRestingVelocityFactor;
class hknpRestitutionModifier {
public:
  virtual void postContactJacobianSetup(const hknpSimulationThreadContext &,
                                        const hknpSolverInfo &,
                                        const hknpCdBodyBase &,
                                        const hknpCdBodyBase &,
                                        const hknpManifoldCollisionCache *,
                                        const hknpManifold *,
                                        hknpContactJacobian *, int);
};

// src: PC_PDB_2019 0x14177ef00
void hknpRestitutionModifier::postContactJacobianSetup(
    const hknpSimulationThreadContext &tl, const hknpSolverInfo &solverInfo,
    const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB,
    const hknpManifoldCollisionCache *cache, const hknpManifold *manifold,
    hknpContactJacobian *jac, int mxId) {
  if (cache->m_restitution.isZero())
    return;
  RestitutionData *data = cache->accessRestitution();
  if (!data)
    return;
  hkVector4f old(data->m_velocities);
  unsigned newIds[4];
  cache->getPointIds(newIds);
  hkShuffleById(cache->m_numContactPoints, data->m_pointIds, &old(0), newIds,
                0.f, &data->m_velocities(0));
  for (int i = 0; i < 4; ++i)
    data->m_pointIds[i] = newIds[i];
  const hknpMotion &motionA = *cdBodyA.m_motion;
  const hknpMotion &motionB = *cdBodyB.m_motion;
  if (g_preHNP523Fix)
    hknpContactJacobianUtil::enableStickiness(tl.m_contactSolverType, jac,
                                              false);
  hkVector4f inertiaA;
  inertiaA.load<4>(motionA.m_inverseInertia);
  const hkVector4f &factorA = manifold->m_invInertiaAndMassFactorA;
  hkVector4f inertiaB;
  inertiaB.load<4>(motionB.m_inverseInertia);
  const hkVector4f &factorB = manifold->m_invInertiaAndMassFactorB;
  const hkSimdFloat32 invMassA = inertiaA.getComponent<3>(),
                      massFactorA = factorA.getComponent<3>();
  const hkSimdFloat32 invMassB = inertiaB.getComponent<3>(),
                      massFactorB = factorB.getComponent<3>();
  hkSimdFloat32 invMass;
  invMass.setMul(invMassA, massFactorA);
  invMass.addMul(invMassB, massFactorB);
  int numPoints = hknpContactJacobianUtil_getNumContactPoints(tl.m_contactSolverType, jac);
  hkSimdFloat32 projVelocities[4];
  hknpContactJacobianUtil::getProjVelDiff(tl.m_contactSolverType, jac, motionA,
                                          motionB, manifold->m_normal,
                                          projVelocities);
  hkVector4f projected;
  projected.set(projVelocities[0], projVelocities[1], projVelocities[2],
                projVelocities[3]);
  hkSimdFloat32 threshold =
      -(hkSimdFloat32::fromFloat(hknpRestitutionModifier_s_contactRestingVelocityFactor) *
        hkSimdFloat32::fromFloat(solverInfo.m_nominalGravityLength) *
        solverInfo.m_deltaTime);
  bool bounced = false;
  for (int i = 0; i < numPoints; ++i) {
    hkSimdFloat32 cached = hkSimdFloat32::fromFloat(data->m_velocities(i));
    hkSimdFloat32 speed = projVelocities[i];
    if (cached < threshold &&
        speed > cached * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>()) {
      hkSimdFloat32 invDamping, restitution, effMass;
      if (g_preHNP523Fix) {
        restitution.load<1>(&cache->m_restitution);
        effMass.setFromFloat(*hknpContactJacobianUtil_accessPointEffectiveMass(tl.m_contactSolverType, jac, i));
        invDamping.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(
            solverInfo.m_damping);
        float *rhs = hknpContactJacobianUtil_accessPointRhs(tl.m_contactSolverType, jac, i);
        (restitution * -invDamping * cached * (effMass * invMass * invDamping))
            .store<1>(rhs);
      } else {
        float *rhs =
            hknpContactJacobianUtil_accessPointRhs(hknpContactSolverType::SOLVER_DEFAULT, jac, i);
        effMass.setFromFloat(
            *hknpContactJacobianUtil_accessPointEffectiveMass(hknpContactSolverType::SOLVER_DEFAULT, jac, i));
        restitution.load<1>(&cache->m_restitution);
        invDamping.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(
            solverInfo.m_damping);
        (restitution * -invDamping * cached * (effMass * invMass * invDamping))
            .store<1>(rhs);
        data->m_velocities(i) = 0;
      }
      bounced = true;
    }
  }
  hkVector4f updated;
  hkVector4f velocityBufferDamping;
  velocityBufferDamping.setAll(1.0f);
  updated.setAddMul(data->m_velocities, velocityBufferDamping,
                    solverInfo.m_deltaTime);
  updated.setMin(updated, projected);
  hkVector4fComparison active;
  active.set(static_cast<hkVector4ComparisonMask::Mask>(
      hkVector4ComparisonMask::MASK_XYZW >> (4 - manifold->m_numPoints)));
  updated.zeroIfFalse(active);
  data->m_velocities = updated;
  if (bounced) {
    if (!g_preHNP523Fix)
      hknpContactJacobianUtil::enableStickiness(
          hknpContactSolverType::SOLVER_DEFAULT, jac, false);
    data->m_velocities = hkVector4f::getZero();
    hknpContactJacobianUtil::scaleFriction(tl.m_contactSolverType, jac, 0.25f,
                                           0);
    cache->m_manifoldSolverInfo.m_frictionRhsMultiplier.setZero();
  }
}
}   // namespace ns_hknpRestitutionModifier_postContactJacobianSetup
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
