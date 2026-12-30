// Functions of Havok/physics/physics/collide/narrowphase/hknpCollidePipeline in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <intrin.h>
#include "hknpCollisionTypes.h"

// @f4 0x1418f3560  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionDetector.inl:44
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConvexConvexCollisionDetector_collideConvexConvex {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkBlockStreamBase {
class Block;
class Stream;
} // namespace hkBlockStreamBase
class hkThreadLocalBlockStreamAllocator;
class hknpShape;
struct hknpMaterial;
struct hknpMotionProperties;
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags;
  char m_shapeAndMotion[0x73 - 0x44];
  hkUint8 m_timAngle;
  hkUint16 m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  hkHalf m_radiusOfComCenteredBoundingSphere;
};
class hknpMotion {
public:
  char m_integrationState[0x60];
  hkVector4f m_previousStepLinearVelocity;
};
struct hknpCdBodyBase {
  const hknpBody *m_body;
  const hknpBodyQuality *m_quality;
  const hknpMotion *m_motion;
  const class hknpShape *m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};

struct hknpCdBody : hknpCdBodyBase {
  const hknpShape *m_leafShape;
  const hkTransformf *m_transform;
};
struct hknpGskCollisionCache {
  unsigned m_bodyA, m_bodyB;
  hkUint8 m_type, m_sizeDiv16;
  hkUint16 m_scratch, m_linearTim, m_qualityFlagsOrTriggerFlags;
  char m_gskAndProperties[16];
};
struct hknpManifoldCollisionCache : hknpGskCollisionCache {
  struct SolverInfo {
    hkHalf m_frictionRhsMultiplier;
    hkUint8 m_manifoldIndex, m_flags;
  } m_manifoldSolverInfo;
  unsigned m_collisionFlags;
  hkBlockStreamBase::Block *m_contactJacobianBlock;
  hkUint16 m_contactJacobianOffset;
  hkHalf m_friction, m_staticFrictionExtra, m_restitution, m_maxImpulse;
  hkUint8 m_fractionOfClippedImpulseToApply, m_numContactPoints;
  struct Scratch {
    hkUint16 m_contactCacheLinearTim;
    hkUint8 m_angularTim;
  } m_scratch2;
  hkVector4f m_integratedFrictionRhs;
};
struct hknpConvexConvexManifoldCollisionCache : hknpManifoldCollisionCache {
  hkUint16 m_normal[3], m_faceIndices;
  hkUint8 m_bestQuad[4], m_angularTim;
};
struct hknpManifold {
  int m_numPoints;
  float m_minimumDistance;
  hkVector4f m_normal, m_weldNormal;
  float m_distances[4];
  hkVector4f m_positions[4], m_gskPosition;
  unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
  int m_numVerticesOfQuad;
  const hknpMaterial *m_materialB;
  unsigned m_shapeKeyA, m_shapeKeyB;
  hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
  hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};
class hknpModifierSharedData;
struct hknpCsContactJacInjector;

class hknpCsUint8Reader;
class hknpSimulationThreadContext;
class hknpContactConstraintSolver {
public:
  struct Methods {
    void *constraintMethods[11];
    void (*initInjector)(hknpContactConstraintSolver *, hknpCsContactJacInjector *, const hknpMotion *,
                         const hknpBody *, const hknpMotion *, const hknpBody *);
    void (*setMergeFriction)(hknpContactConstraintSolver *, hknpCsContactJacInjector *, unsigned);
    void (*injectJacobian)(hknpContactConstraintSolver *, hknpCsContactJacInjector *, unsigned,
                           const hknpSimulationThreadContext *, const hknpSolverInfo &,
                           const hknpManifoldCollisionCache *, const hknpManifold *, const hknpCdBodyBase &,
                           const hknpCdBodyBase &);
  } *methods;
};
class hknpModifierManager {
public:
  char m_modifiers[0x568];
  hknpContactConstraintSolver *m_constraintSolvers[8];
};
class hknpShapeTagCodec;
class hknpSimulationThreadContext {
public:
  hkPadSpu<void *> m_world;
  hkPadSpu<const hknpBodyQuality *> m_qualities;
  hkPadSpu<unsigned> m_numQualities;
  hkPadSpu<const hknpMaterial *> m_materials;
  hkPadSpu<unsigned> m_numMaterials;
  hkPadSpu<const hknpMotionProperties *> m_motionProperties;
  hkPadSpu<hknpModifierManager *> m_modifierManager;
  const hknpShapeTagCodec* m_shapeTagCodec;
  int m_contactSolverType;
};
class hknpModifierSharedData {
public:
  hkPadSpu<void *> m_lastFrameContactData;
  hkPadSpu<void *> m_spaceSplitter;
  hkPadSpu<unsigned> m_spaceSplitterSize;
  hkPadSpu<const hknpSolverInfo *> m_solverInfo;
  hkSimdFloat32 m_collisionTolerance;
};
namespace hkBlockStreamBase {
class RandomAccessConsumer {
protected:
  void consumeCurrentBlock();

public:
  Stream *m_blockStream;
  int m_debugOffset;
  hkThreadLocalBlockStreamAllocator *m_allocator;
  Block *m_currentBlock;
  int m_numElementsToFreeInCurrentBlock;
  __forceinline void consume(Block *block, int offset) {
    if (block == m_currentBlock)
      ++m_numElementsToFreeInCurrentBlock;
    else {
      if (m_currentBlock)
        consumeCurrentBlock();
      m_currentBlock = block;
      m_numElementsToFreeInCurrentBlock = 1;
    }
    m_debugOffset = offset;
  }
};
} // namespace hkBlockStreamBase
struct hknpCheckContactCacheTimers {
  hkMonitorStream::MultiTimerCommand m_checkContactCache;
  hkPadSpu<unsigned> m_maxRotationExceeded, m_maxPositionExceeded;
};

struct hknpJacobianConsumer : hkBlockStreamBase::RandomAccessConsumer {};
struct hknpReuseContactCacheTimers {
  hkMonitorStream::MultiTimerCommand m_reuseContactCache;
  unsigned m_compositeNumCachesReused;
};
struct hknpCvxCvxDetectorTimers {
  hkMonitorStream::MultiTimerCommand m_CvxCvx;
  hknpCheckContactCacheTimers m_checkCacheTimers;
  hknpReuseContactCacheTimers m_reuseContactCache;
  hknpCvxCvxCollideTimers m_cvxCvxTimers;
  hkMonitorStream::MultiTimerCommand m_buildJac;
};
class hknpCollideTimers {
public:
  hknpCvxCvxDetectorTimers m_cvxCvxTimers;
};
class hkMultiTimerScopeHelper {
public:
  hkMonitorStream::MultiTimerCommand *__restrict m_timer;
  hkMonitorStream::TimerCommand m_scopeTime;
  __forceinline hkMultiTimerScopeHelper(hkMonitorStream::MultiTimerCommand *__restrict timer)
      : m_timer(timer) {
    if (!m_timer->m_timerCommand.m_time1)
      m_scopeTime.setTime();
  }
  __forceinline ~hkMultiTimerScopeHelper() {
    if (!m_timer->m_timerCommand.m_time1) {
      unsigned end = static_cast<unsigned>(__rdtsc());
      unsigned start = m_scopeTime.m_time0;
      m_timer->m_timerCommand.m_time0 += start > end ? end - start - 1 : end - start;
      ++m_timer->m_callCount;
    }
  }
};
class hknpStreamContactSolver {
public:
  static struct hkResult
  reuseJacobian(class hknpSimulationThreadContext const *tc, struct hknpSolverInfo const &solverInfo,
                void const *jacobian, struct hknpManifoldCollisionCache *collisionCacheInMainMemory,
                struct hknpCdBodyBase const &cdBodyA, struct hknpCdBodyBase const &cdBodyB,
                class hknpCsUint8Reader *jacReader, struct hknpCsContactJacInjector *jacInjector);
};
class hknpCollision2DFastProcessUtil {
public:
  static int collide(class hknpSimulationThreadContext const &tl,
                     struct hknpCvxCvxCollideTimers *__restrict collideTimers,
                     class hknpModifierSharedData const &sharedData, class hkTransformf const &aTb,
                     unsigned int delayProcessCallback, struct hknpCdBody const &cdBodyA,
                     struct hknpCdBody const &cdBodyB, struct hknpGskCollisionCache *__restrict cache,
                     struct hknpGskCollisionCache *__restrict cacheOnPpu,
                     struct hknpManifold *__restrict manifoldOut);
};

static __forceinline hkSimdFloat32 getBoundingRadius(const hknpBody &body) {
  __m128 value = _mm_castsi128_ps(
      _mm_cvtsi32_si128(hkUint32(body.m_radiusOfComCenteredBoundingSphere.getStorage()) << 16));
  return hkSimdFloat32::convert(_mm_shuffle_ps(value, value, 0));
}
extern const __m128 xmm_477fff00477fff00477fff00477fff00;
static __forceinline bool checkContactCache(const hknpBody &a, const hknpBody &b, const hknpCdBody &cdBodyA,
                                            const hknpCdBody &cdBodyB,
                                            const hknpModifierSharedData &sharedData,
                                            hknpCvxCvxDetectorTimers &timers,
                                            hknpConvexConvexManifoldCollisionCache *cache, int angularTim) {
  hkMultiTimerScopeHelper _multiTimerHelper142(&timers.m_checkCacheTimers.m_checkContactCache);
  if (angularTim <= 0) {
    ++timers.m_checkCacheTimers.m_maxRotationExceeded;
    cache->m_scratch2.m_contactCacheLinearTim = 0;
    return false;
  }
  if ((a.m_flags | b.m_flags) & 0x2000) {
    cache->m_scratch2.m_contactCacheLinearTim = 0;
    return false;
  }
  if (cache->m_manifoldSolverInfo.m_frictionRhsMultiplier.isOne() && !(cache->m_collisionFlags & 0x2000000))
    return true;
  const hknpSolverInfo &solver = *sharedData.m_solverInfo;
  hkVector4f relativeVelocity;
  relativeVelocity.setSub(cdBodyA.m_motion->m_previousStepLinearVelocity,
                          cdBodyB.m_motion->m_previousStepLinearVelocity);
  hkSimdFloat32 speed = relativeVelocity.length<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
  hkSimdFloat32 delta = speed * (solver.m_deltaTime * solver.m_distanceToLinearTim);
  int distance = _mm_cvtsi128_si32(_mm_cvttps_epi32(delta.m_real));
  if (!cache->m_scratch2.m_contactCacheLinearTim) {
    hkSimdFloat32 radiusA, radiusB;
    radiusA = getBoundingRadius(a);
    radiusB = getBoundingRadius(b);
    radiusA =
        radiusA * hkSimdFloat32::fromFloat(cdBodyA.m_quality->m_contactCachingRelativeMovementThreshold);
    radiusB =
        radiusB * hkSimdFloat32::fromFloat(cdBodyB.m_quality->m_contactCachingRelativeMovementThreshold);
    hkSimdFloat32 threshold;
    threshold.setMin(radiusA, radiusB);
    __m128 limit = _mm_mul_ps(threshold.m_real, solver.m_distanceToLinearTim.m_real);
    limit = _mm_min_ps(_mm_max_ps(limit, _mm_setzero_ps()), xmm_477fff00477fff00477fff00477fff00);
    cache->m_scratch2.m_contactCacheLinearTim =
        static_cast<hkUint16>(_mm_cvtsi128_si32(_mm_cvttps_epi32(limit)));
  }
  int remaining = cache->m_scratch2.m_contactCacheLinearTim - distance - 1;
  if (remaining <= 0) {
    ++timers.m_checkCacheTimers.m_maxPositionExceeded;
    cache->m_scratch2.m_contactCacheLinearTim = 0;
    return false;
  }
  cache->m_scratch2.m_contactCacheLinearTim = static_cast<hkUint16>(remaining);
  return true;
}
static __forceinline bool
reuseContactCache(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData,
                  const hknpCdBody &cdBodyA, hknpCdBody &cdBodyB,
                  hknpConvexConvexManifoldCollisionCache *cache, hknpJacobianConsumer *jacobianConsumer,
                  hknpCsContactJacInjector *jacInjector, hknpCvxCvxDetectorTimers &timers, int angularTim) {
  hkMultiTimerScopeHelper _multiTimerHelper206(&timers.m_reuseContactCache.m_reuseContactCache);
  hkBlockStreamBase::Block *block = cache->m_contactJacobianBlock;
  hkLong offset = cache->m_contactJacobianOffset;
  hknpContactConstraintSolver *solver = tl.m_modifierManager->m_constraintSolvers[0];
  solver->methods->initInjector(solver, jacInjector, cdBodyA.m_motion, cdBodyA.m_body, cdBodyB.m_motion,
                                cdBodyB.m_body);
  hkResult result = hknpStreamContactSolver::reuseJacobian(&tl, *sharedData.m_solverInfo,
                                                           reinterpret_cast<const char *>(block) + offset,
                                                           cache, cdBodyA, cdBodyB, 0, jacInjector);
  if (result == HK_SUCCESS) {
    cache->m_angularTim = static_cast<hkUint8>(angularTim);
    jacobianConsumer->consume(block, static_cast<int>(offset));
    return true;
  }
  return false;
}
class hknpConvexConvexCollisionDetector {
public:
  static void collideConvexConvex(const hknpSimulationThreadContext &tl,
                                  const hknpModifierSharedData &sharedData, hkMonitorStream *mStream,
                                  const hknpCdBody &cdBodyA, hknpCdBody &cdBodyB,
                                  hknpGskCollisionCache *__restrict cvxCvxCache,
                                  hknpGskCollisionCache *__restrict cvxCvxCachePpu,
                                  hknpJacobianConsumer *jacobianConsumer,
                                  hknpCsContactJacInjector *__restrict jacInjector,
                                  hknpCollideTimers *__restrict collideTimers);
};

// src: PC_PDB_2019 0x1418f3560
void hknpConvexConvexCollisionDetector::collideConvexConvex(
    const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData,
    hkMonitorStream *mStream, const hknpCdBody &cdBodyA, hknpCdBody &cdBodyB,
    hknpGskCollisionCache *__restrict cvxCvxCache, hknpGskCollisionCache *__restrict cvxCvxCachePpu,
    hknpJacobianConsumer *jacobianConsumer, hknpCsContactJacInjector *__restrict jacInjector,
    hknpCollideTimers *__restrict collideTimers) {
  hknpManifold manifolds[2];
  hknpCvxCvxDetectorTimers &timers = collideTimers->m_cvxCvxTimers;
  hkMultiTimerScopeHelper _multiTimerHelper60(&timers.m_CvxCvx);
  hknpConvexConvexManifoldCollisionCache *cache =
      static_cast<hknpConvexConvexManifoldCollisionCache *>(cvxCvxCache);
  // Only an expanded cache carries the saved contact block.
  if (cache->m_sizeDiv16 > 2 && cache->m_contactJacobianBlock &&
      (cache->m_qualityFlagsOrTriggerFlags & 0x400)) {
    for (;;) {
      const hknpBody &a = *cdBodyA.m_body;
      const hknpBody &b = *cdBodyB.m_body;
      int angularTim = hkMath::min2<int>(cache->m_angularTim, cache->m_scratch2.m_angularTim) -
                       b.m_timAngle - a.m_timAngle;
      if (!checkContactCache(a, b, cdBodyA, cdBodyB, sharedData, timers, cache, angularTim))
        break;
      if (reuseContactCache(tl, sharedData, cdBodyA, cdBodyB, cache, jacobianConsumer, jacInjector, timers,
                            angularTim))
        return;
    }
  }
  int numManifolds;
  {
    hkMultiTimerScopeHelper _multiTimerHelper232(&timers.m_cvxCvxTimers.m_CvxCvx);
    hkTransformf aTb;
    aTb._setMulInverseMul(*cdBodyA.m_transform, *cdBodyB.m_transform);
    numManifolds =
        hknpCollision2DFastProcessUtil::collide(tl, &timers.m_cvxCvxTimers, sharedData, aTb, 0, cdBodyA,
                                                cdBodyB, cvxCvxCache, cvxCvxCachePpu, manifolds);
  }
  if (numManifolds) {
    if (!tl.m_contactSolverType && cache->m_contactJacobianBlock)
      jacobianConsumer->consume(cache->m_contactJacobianBlock, cache->m_contactJacobianOffset);
    if (!(cache->m_collisionFlags & 0x200)) {
      hkMultiTimerScopeHelper _multiTimerHelper265(&timers.m_buildJac);
      hknpContactConstraintSolver *solver = tl.m_modifierManager->m_constraintSolvers[0];
      solver->methods->initInjector(solver, jacInjector, cdBodyA.m_motion, cdBodyA.m_body, cdBodyB.m_motion,
                                    cdBodyB.m_body);
      hkLong i = 0;
      do {
        cdBodyB.m_material = manifolds[i].m_materialB;
        solver->methods->injectJacobian(solver, jacInjector, 0, &tl, *sharedData.m_solverInfo, cache,
                                        &manifolds[i], cdBodyA, cdBodyB);
      } while (++i < numManifolds);
    } else {
      cache->m_contactJacobianBlock = 0;
      cache->m_contactJacobianOffset = 0;
    }
  }
}
}   // namespace ns_hknpConvexConvexCollisionDetector_collideConvexConvex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
