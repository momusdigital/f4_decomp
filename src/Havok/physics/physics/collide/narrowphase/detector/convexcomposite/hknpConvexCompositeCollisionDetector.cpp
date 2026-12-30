// Functions of Havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpConvexCompositeCollisionDetector in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <Windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpSolverInfo.h"
#include "hkAabb16.h"
#include <stdint.h>
#include "hknpCollisionTypes.h"
#include "shared/hkFixedInplaceArray.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/hknpCollisionDetector.h"
#include "types/hknpCompositeCollisionDetector.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesIdBaseDiscriminant.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "types/hknpSurfaceVelocity.h"
#include "types/hknpShapeSignals.h"

// @f4 0x141782da0  Havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpConvexCompositeCollisionDetector.cpp:894
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConvexCompositeCollisionDetector_getMaximumLinearTim {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getMaximumLinearTim@hknpConvexCompositeCollisionDetector@@SAGPEBUhknpSolverInfo@@PEBUhknpCdBody@@1@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/NarrowPhase/Detector/ConvexComposite/hknpConvexCompositeCollisionDetector.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hknpConvexCompositeCollisionDetector;
class hknpConvexCompositeCollisionDetector : public hknpCompositeCollisionDetector
{
public:
	static unsigned short getMaximumLinearTim(hknpSolverInfo const * solverInfo, hknpCdBody const * cdBodyA, hknpCdBody const * cdBodyB);
};
extern const __m128 xmm_477fff00477fff00477fff00477fff00;
unsigned short hknpConvexCompositeCollisionDetector::getMaximumLinearTim(const hknpSolverInfo* solverInfo, const hknpCdBody* cdBodyA, const hknpCdBody* cdBodyB)
{
    const hknpBody* bodyA = cdBodyA->m_body;
    const hknpBody* bodyB = cdBodyB->m_body;
    hkSimdFloat32 radA; radA.load<1>(&bodyA->m_radiusOfComCenteredBoundingSphere);
    hkSimdFloat32 radB; radB.load<1>(&bodyB->m_radiusOfComCenteredBoundingSphere);
    hkSimdFloat32 maxA = radA * hkSimdFloat32::fromFloat(cdBodyA->m_quality->m_contactCachingRelativeMovementThreshold);
    hkSimdFloat32 maxB = radB * hkSimdFloat32::fromFloat(cdBodyB->m_quality->m_contactCachingRelativeMovementThreshold);
    hkSimdFloat32 distA = hkSimdFloat32::fromUint16(bodyA->m_maxContactDistance);
    hkSimdFloat32 distB = hkSimdFloat32::fromUint16(bodyB->m_maxContactDistance);
    hkSimdFloat32 dist = (distB + distA) * solverInfo->m_linearTimToDistance;
    if (!bodyA->m_flags.anyIsSet(1))
        dist.setMin(dist, maxA);
    if (!bodyB->m_flags.anyIsSet(1))
        dist.setMin(dist, maxB);
    hkSimdFloat32 tim = solverInfo->m_distanceToLinearTim * dist;
    hkSimdFloat32 zero; zero.setZero(); tim.setMax(tim, zero);
    tim.setMin(tim, hkSimdFloat32::convert(xmm_477fff00477fff00477fff00477fff00));
    return (unsigned short)_mm_cvtsi128_si32(_mm_cvttps_epi32(tim.m_real));
}
}   // namespace ns_hknpConvexCompositeCollisionDetector_getMaximumLinearTim
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141784880  Havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpConvexCompositeCollisionDetector.cpp:771
namespace ns_hknpConvexCompositeCollisionDetector_reuseConvexWithComposite {
class hknpMotion;
struct hknpCdBodyBase {
  const hknpBody *m_body;
  const class hknpBodyQuality *m_quality;
  const hknpMotion *m_motion;
  const class hknpShape *m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};
struct hknpCdBody : hknpCdBodyBase {};
struct hknpCsContactJacInjector;
class hknpCsUint8Reader;
struct hknpSolverInfo;
class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpCsContactJacWriter;
class hknpSolverVelocity;
struct hknpSolverStepInfo;
struct hknpSolverStep;
struct hknpIdxRange;
class hknpSimulationThreadContext;
class hknpConstraintSolver : public hkReferencedObject {
public:
  virtual hknpCsJacRange *allocateTemps(hknpCsJacRange *, hknpCsUint8Writer **);
  virtual const hknpCsJacRange *
  solveJacobians(const hknpSimulationThreadContext &,
                 const hknpSolverStepInfo &, const hknpSolverStep &,
                 const hknpCsJacRange *, hknpSolverVelocity *__restrict,
                 hknpSolverVelocity *__restrict, const hknpIdxRange &,
                 const hknpIdxRange &);
  virtual int getContactSolverType();
  virtual void createInjectors(int, hknpCsContactJacInjector **);
  virtual void destroyInjectors(hknpCsContactJacInjector **, int);
  virtual void bindInjectors(hknpCsContactJacInjector **,
                             hknpCsContactJacWriter **, int);
  virtual void flushInjectors(hknpCsContactJacInjector **, int);
  virtual void initInjector(hknpCsContactJacInjector *, const hknpMotion *,
                            const hknpBody *, const hknpMotion *,
                            const hknpBody *);
};
struct hknpModifierManager {
  char m_modifiers[1384];
  hknpConstraintSolver *m_constraintSolvers[8];
};
class hknpSimulationThreadContext {
public:
  char worldAndQualities[24];
  const hknpMaterial *m_materials;
  char motionProperties[16];
  hknpModifierManager *m_modifierManager;
};
class hknpInternalCollideSharedData {
public:
  char spaceSplitter[24];
  const hknpSolverInfo *m_solverInfo;
};
struct hknpManifoldCollisionCache {
  union {
    unsigned m_bodyA;
    unsigned m_shapeKey;
  };
  unsigned m_bodyB;
  hkUint8 m_type, m_sizeDiv16, m_scratch[2];
  hkUint16 m_linearTim, m_qualityFlagsOrTriggerFlags;
  char m_gskCache[5];
  hkUint8 m_propertyKeysUsed;
  hkUint16 m_shapeBmaterialId;
  char m_solverProperties[16];
  // The stored block and its byte displacement form the Jacobian address.
  const char *m_contactJacobianBlock;
  hkUint16 m_contactJacobianOffset;
  char m_contactData[14];
  hkVector4f m_integratedFrictionRhs;
};
struct hknpConvexConvexManifoldCollisionCache : hknpManifoldCollisionCache {
  hkPackedUnitVector<3> m_normal;
  hkUint16 m_faceIndices;
  hkUint8 m_bestQuad[4];
  hkUint8 m_angularTim;
  hkUint8 m_angularTimPadding;
  hkUint8 m_startPointIndex;
  hkUint16 m_contactCacheLinearTim;
};
extern void *hkBlockStreamBase_Writer_allocateAndAccessNewBlock(void *);
extern const void *hkBlockStreamBase_Consumer_freeAndAdvanceToNewBlock(void *);
extern void hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(void *);
extern hkResult hknpStreamContactSolver_reuseJacobian(const hknpSimulationThreadContext *,
                              const hknpSolverInfo &, const void *,
                              hknpManifoldCollisionCache *,
                              const hknpCdBodyBase &, const hknpCdBodyBase &,
                              hknpCsUint8Reader *, hknpCsContactJacInjector *);
class hknpCollisionCacheWriter {
public:
  void *m_stream;
  char *m_currentBlock;
  int m_currentByteOffset, m_currentBlockNumElems;
  hknpManifoldCollisionCache *reserve() {
    return static_cast<hknpManifoldCollisionCache *>(
        m_currentByteOffset + 384 <= 4064
            ? (m_currentBlock + 32 + m_currentByteOffset)
            : hkBlockStreamBase_Writer_allocateAndAccessNewBlock(this));
  }
};
class hknpCollisionCacheConsumer {
public:
  void *m_block;
  const char *m_current;
  int m_numElementsInOtherBlocks, m_numElementsToReadInThisBlock;
  const hknpManifoldCollisionCache *advance(int size) {
    const char *next = m_current + size;
    int left = m_numElementsToReadInThisBlock - 1;
    m_numElementsToReadInThisBlock = left;
    if (left > 0)
      m_current = next;
    else
      next = static_cast<const char *>(hkBlockStreamBase_Consumer_freeAndAdvanceToNewBlock(this));
    return reinterpret_cast<const hknpManifoldCollisionCache *>(next);
  }
};
struct hknpJacobianConsumer {
  void *m_blockStream;
  int m_debugOffset;
  hkThreadLocalBlockStreamAllocator* m_allocator;
  const char *m_currentBlock;
  int m_numElementsToFreeInCurrentBlock;
  void consume(const char *block, int offset) {
    if (block == m_currentBlock)
      ++m_numElementsToFreeInCurrentBlock;
    else {
      if (m_currentBlock)
        hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(this);
      m_currentBlock = block;
      m_numElementsToFreeInCurrentBlock = 1;
    }
    m_debugOffset = offset;
  }
};
struct hknpReuseContactCacheTimers {
  struct TimerCommand {
    const char *name;
    unsigned m_time0, m_time1;
  };
  struct MultiTimer {
    TimerCommand m_timerCommand;
    unsigned m_callCount;
  } m_reuseContactCache;
  hkPadSpu<unsigned> m_compositeNumCachesReused;
};
struct MultiTimerScope {
  hknpReuseContactCacheTimers::MultiTimer &cmd;
  // The monitoring mode stays fixed for the duration of the cache pass.
  hknpReuseContactCacheTimers::TimerCommand m_start;
  __forceinline MultiTimerScope(hknpReuseContactCacheTimers::MultiTimer &c)
      : cmd(c) {
    if (!cmd.m_timerCommand.m_time1)
      m_start.m_time0 = (unsigned)__rdtsc();
  }
  __forceinline void end() {
    if (!cmd.m_timerCommand.m_time1) {
      unsigned end = (unsigned)__rdtsc(), start = m_start.m_time0;
      if (start > end) {
        cmd.m_timerCommand.m_time0 += end - start - 1;
        ++cmd.m_callCount;
      } else {
        cmd.m_timerCommand.m_time0 += end - start;
        ++cmd.m_callCount;
      }
    }
  }
};
class hknpConvexCompositeCollisionDetector {
public:
  static void reuseConvexWithComposite(const hknpSimulationThreadContext &,
                                       const hknpInternalCollideSharedData &,
                                       const hknpCdBody &,
                                       hknpCdBody *__restrict, int,
                                       hknpCollisionCacheConsumer *__restrict,
                                       hknpCollisionCacheWriter *__restrict,
                                       hknpJacobianConsumer *__restrict,
                                       hknpCsContactJacInjector *__restrict,
                                       hknpReuseContactCacheTimers *__restrict);
};

// src: PC_PDB_2019 0x141784880
void hknpConvexCompositeCollisionDetector::reuseConvexWithComposite(
    const hknpSimulationThreadContext &tl,
    const hknpInternalCollideSharedData &sharedData, const hknpCdBody &cdBodyA,
    hknpCdBody *__restrict cdBodyB, int numKeys,
    hknpCollisionCacheConsumer *__restrict srcChildCacheConsumer,
    hknpCollisionCacheWriter *__restrict childCacheWriter,
    hknpJacobianConsumer *__restrict jacobianConsumer,
    hknpCsContactJacInjector *__restrict jacInjector,
    hknpReuseContactCacheTimers *__restrict collideTimers) {
  MultiTimerScope _multiTimerHelper772(collideTimers->m_reuseContactCache);
  collideTimers->m_compositeNumCachesReused += numKeys;
  const hknpManifoldCollisionCache *src =
      reinterpret_cast<const hknpManifoldCollisionCache *>(
          srcChildCacheConsumer->m_current);
  // The writer reserves a separate output range for the cache copy.
  hknpManifoldCollisionCache *__restrict dst = childCacheWriter->reserve();
  int linearTim =
      cdBodyA.m_body->m_maxTimDistance + cdBodyB->m_body->m_maxTimDistance;
  int angularTim = cdBodyA.m_body->m_timAngle + cdBodyB->m_body->m_timAngle;
  while (--numKeys >= 0) {
    int quads = src->m_sizeDiv16;
    hkString::memCpy16NonEmpty(dst, src, quads);
    src = srcChildCacheConsumer->advance(quads * 16);
    hkMath::prefetch128(hkAddByteOffsetConst(src, 256));
    if (dst->m_sizeDiv16 > 2 && dst->m_contactJacobianBlock) {
      const char *block = dst->m_contactJacobianBlock;
      const hkUlong offset = dst->m_contactJacobianOffset;
      hknpConvexConvexManifoldCollisionCache *cache =
          static_cast<hknpConvexConvexManifoldCollisionCache *>(dst);
      const int delta = int(cache->m_angularTim) - angularTim;
      const hkUint8 remaining = delta < 0 ? 0 : static_cast<hkUint8>(delta);
      cache->m_angularTim = remaining;
      cdBodyB->m_shapeKey = dst->m_shapeKey;
      cdBodyB->m_material = &tl.m_materials[dst->m_shapeBmaterialId];
      hknpConstraintSolver *solver = tl.m_modifierManager->m_constraintSolvers[0];
      solver->initInjector(jacInjector, cdBodyA.m_motion, cdBodyA.m_body,
                           cdBodyB->m_motion, cdBodyB->m_body);
      hknpStreamContactSolver_reuseJacobian(&tl, *sharedData.m_solverInfo, block + offset, dst, cdBodyA,
                    *cdBodyB, 0, jacInjector);
      jacobianConsumer->consume(block, static_cast<int>(offset));
    }
    dst->m_linearTim = static_cast<hkUint16>(
        hkMath::max2(0, int(dst->m_linearTim) - linearTim));
    ++childCacheWriter->m_currentBlockNumElems;
    childCacheWriter->m_currentByteOffset += dst->m_sizeDiv16 * 16;
    dst = childCacheWriter->reserve();
  }
  _multiTimerHelper772.end();
}
}   // namespace ns_hknpConvexCompositeCollisionDetector_reuseConvexWithComposite

// @f4 0x141785960  Havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpConvexCompositeCollisionDetector.cpp:50
namespace ns_buildJacobiansForManifold {
namespace hkBlockStreamBase {
class Block;
class Stream;
} // namespace hkBlockStreamBase
class hkThreadLocalBlockStreamAllocator;
struct hknpMaterialId {
  hkUint16 m_value;
};
struct hknpMotionPropertiesId {
  hkUint16 m_value;
};
struct hknpBodyQuality {
  enum FlagsEnum {
    NeighborWelding = 0x80,
    MotionWelding = 0x100,
    TriangleWelding = 0x200,
    WeldingMask = NeighborWelding | MotionWelding | TriangleWelding,
    MergeFriction = 1u << 18
  };
  typedef hkFlags<FlagsEnum, unsigned> Flags;
  int m_priority;
  Flags m_supportedFlags, m_requestedFlags;
  float m_contactCachingRelativeMovementThreshold;
};
struct hknpMaterial {
  char m_nameAndSharing[12];
  hknpCollisionFlags m_flags;
  char m_properties[64];
};
struct hknpMotionProperties {
  enum FlagsEnum : int;
  unsigned m_exclusive;
  hkFlags<FlagsEnum, unsigned> m_flags;
  char m_properties[56];
};
class hknpMotion {
public:
  char m_state[56];
  hknpMotionPropertiesId m_motionPropertiesId;
};
struct hknpCdBodyBase {
  const hknpBody *m_body;
  const hknpBodyQuality *m_quality;
  const hknpMotion *m_motion;
  const class hknpShape *m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};
struct hknpCdBody : hknpCdBodyBase {};
struct hknpManifoldCollisionCache {
  char m_cacheAndSolverInfo[36];
  hknpCollisionFlags m_collisionFlags;
  hkBlockStreamBase::Block *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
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

class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpCsContactJacWriter;
class hknpSolverVelocity;
struct hknpSolverStepInfo;
struct hknpSolverStep;
struct hknpIdxRange;
class hknpSimulationThreadContext;
class hknpConstraintSolver : public hkReferencedObject {
public:
  virtual hknpCsJacRange *allocateTemps(hknpCsJacRange *, hknpCsUint8Writer **);
  virtual const hknpCsJacRange *
  solveJacobians(const hknpSimulationThreadContext &, const hknpSolverStepInfo &,
                 const hknpSolverStep &, const hknpCsJacRange *, hknpSolverVelocity *__restrict,
                 hknpSolverVelocity *__restrict, const hknpIdxRange &, const hknpIdxRange &);
};
class hknpContactConstraintSolver : public hknpConstraintSolver {
public:
  virtual int getContactSolverType();
  virtual void createInjectors(int, hknpCsContactJacInjector **);
  virtual void destroyInjectors(hknpCsContactJacInjector **, int);
  virtual void bindInjectors(hknpCsContactJacInjector **, hknpCsContactJacWriter **, int);
  virtual void flushInjectors(hknpCsContactJacInjector **, int);
  virtual void initInjector(hknpCsContactJacInjector *, const hknpMotion *, const hknpBody *,
                            const hknpMotion *, const hknpBody *);
  virtual void setMergeFriction(hknpCsContactJacInjector *, unsigned);
  virtual void injectJacobian(hknpCsContactJacInjector *, unsigned,
                              const hknpSimulationThreadContext *, const hknpSolverInfo &,
                              const hknpManifoldCollisionCache *, const hknpManifold *,
                              const hknpCdBodyBase &, const hknpCdBodyBase &);
};

class hknpModifier {
public:
  virtual ~hknpModifier();
  struct ManifoldCreatedCallbackInput;
  virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const hknpCdBody &,
                                       const hknpCdBody &, ManifoldCreatedCallbackInput *);
  virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &,
                                         const hknpModifierSharedData &, const hknpCdBodyBase &,
                                         const hknpCdBodyBase &, hknpManifoldCollisionCache *,
                                         hknpCollisionCacheDestructReason::Enum);
  virtual void manifoldProcessCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const hknpCdBody &,
                                       const hknpCdBody &, hknpManifold *);
};
class hknpWeldingModifier {
public:
  struct WeldingInfo {
    hknpBodyQuality::Flags m_qualityFlags;
  };
  virtual ~hknpWeldingModifier();
  virtual void postMeshCollideCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const WeldingInfo &,
                                       const hknpCdBody &, const hknpCdBodyBase &, hknpManifold *,
                                       int);
};
struct hknpModifierManager {
  struct ModifierEntry {
    hknpCollisionFlags m_enablingFlags;
    hknpModifier *m_modifier;
  };
  struct ModifierEntries {
    int m_allEnablingFlags;
    int m_numModifiers;
    ModifierEntry m_entries[8];
  };
  ModifierEntries m_modifiersPerFunction[10];
  hknpWeldingModifier *m_neighborWeldingModifier, *m_motionWeldingModifier,
      *m_triangleWeldingModifier;
  hknpConstraintSolver *m_constraintSolvers[8];
  void *m_collisionDetectors[8], *m_collisionFilter;
  hknpCollisionFlags m_globalBodyFlags;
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
  void consume(Block *block, int offset) {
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
struct hknpCvxCvxCollideTimers {
  hkMonitorStream::MultiTimerCommand m_CvxCvx, m_Gsk;
  hkPadSpu<unsigned> m_rerunGskBecauseOfNormal, m_skippedSinceNoPredictedHit;
};
struct hknpCvxCompositeKeysTimers : hknpCheckContactCacheTimers {
  hkMonitorStream::MultiTimerCommand m_getData, m_getLeafShapes, m_createNewCache;
  hknpCvxCvxCollideTimers m_cvxCvxTimers;
  hkMonitorStream::MultiTimerCommand m_CvxVsPlane, m_buildJac, m_weldingModifier,
      m_processModifiers;
};
struct hknpJacobianConsumer : hkBlockStreamBase::RandomAccessConsumer {};
class hkMultiTimerScopeHelper {
  hkMonitorStream::MultiTimerCommand *m_timer;
  hkMonitorStream::TimerCommand m_scopeTime;

public:
  // The caller keeps each timer enabled or disabled for the entire interval.
  __forceinline explicit hkMultiTimerScopeHelper(hkMonitorStream::MultiTimerCommand *timer)
      : m_timer(timer) {
    if (m_timer->m_timerCommand.m_time1 == 0)
      m_scopeTime.m_time0 = static_cast<unsigned>(__rdtsc());
  }

  __forceinline void end() {
    if (m_timer->m_timerCommand.m_time1 == 0) {
      const unsigned end = static_cast<unsigned>(__rdtsc());
      const unsigned start = m_scopeTime.m_time0;
      m_timer->m_timerCommand.m_time0 += start > end ? end - start - 1 : end - start;
      ++m_timer->m_callCount;
    }
  }
};

// The monitor-stream argument occupies the unused slot before the collision
// bodies. Its pointee is never accessed.

// src: PC_PDB_2019 0x141785960
void _buildJacobiansForManifold(const hknpSimulationThreadContext &tl,
                                const hknpModifierSharedData &sharedData, int delayProcessCallback,
                                hknpManifold *manifolds, const int numManifolds,
                                hkMonitorStream *mStream, const hknpCdBody &cdBodyA,
                                hknpCdBody *__restrict cdBodyB,
                                hknpJacobianConsumer *jacobianConsumer,
                                hknpCsContactJacInjector *jacInjector,
                                hknpCvxCompositeKeysTimers *collideTimers) {
  const hknpBodyQuality &qa = *cdBodyA.m_quality;
  const hknpBodyQuality &qb = *cdBodyB->m_quality;
  hknpBodyQuality::Flags quality;
  if (qa.m_priority >= qb.m_priority)
    quality = qb.m_supportedFlags.get() & qa.m_requestedFlags.get();
  else
    quality = qb.m_requestedFlags.get() & qa.m_supportedFlags.get();

  if (delayProcessCallback) {
    const hknpModifierManager *manager = tl.m_modifierManager;
    hknpCollisionFlags flags;
    flags.setAll(
        tl.m_motionProperties[cdBodyA.m_motion->m_motionPropertiesId.m_value].m_flags.get() |
        tl.m_motionProperties[cdBodyB->m_motion->m_motionPropertiesId.m_value].m_flags.get() |
        tl.m_materials[cdBodyA.m_body->m_materialId.m_value].m_flags.get() |
        tl.m_materials[cdBodyB->m_body->m_materialId.m_value].m_flags.get() |
        cdBodyA.m_body->m_flags.get() | cdBodyB->m_body->m_flags.get() |
        manager->m_globalBodyFlags.get());

    if (quality.anyIsSet(hknpBodyQuality::WeldingMask)) {
      hkMultiTimerScopeHelper _multiTimerHelper75(&collideTimers->m_weldingModifier);
      hknpWeldingModifier *weld = 0;
      if (quality.anyIsSet(hknpBodyQuality::NeighborWelding))
        weld = manager->m_neighborWeldingModifier;
      else if (quality.anyIsSet(hknpBodyQuality::MotionWelding))
        weld = manager->m_motionWeldingModifier;
      else if (quality.anyIsSet(hknpBodyQuality::TriangleWelding))
        weld = manager->m_triangleWeldingModifier;
      hknpWeldingModifier::WeldingInfo info = {quality};
      weld->postMeshCollideCallback(tl, sharedData, info, cdBodyA, *cdBodyB, manifolds,
                                    numManifolds);
      _multiTimerHelper75.end();
    }

    if (tl.m_modifierManager->m_modifiersPerFunction[1].m_allEnablingFlags & flags.get()) {
      hkMultiTimerScopeHelper _multiTimerHelper83(&collideTimers->m_processModifiers);
      int i = 0;
      do {
        cdBodyB->m_shapeKey = manifolds[i].m_shapeKeyB;
        cdBodyB->m_material = manifolds[i].m_materialB;
        const hknpModifierManager::ModifierEntries &list =
            tl.m_modifierManager->m_modifiersPerFunction[1];
        int j = 0;
        do {
          const hknpModifierManager::ModifierEntry &entry = list.m_entries[j];
          if (entry.m_enablingFlags.anyIsSet(flags.get()))
            entry.m_modifier->manifoldProcessCallback(tl, sharedData, cdBodyA, *cdBodyB,
                                                      &manifolds[i]);
        } while (++j < list.m_numModifiers);
      } while (++i < numManifolds);
      _multiTimerHelper83.end();
    }
  }

  hkMultiTimerScopeHelper _multiTimerHelper111(&collideTimers->m_buildJac);

  const hknpSolverInfo &solverInfo = *sharedData.m_solverInfo;
  hknpContactConstraintSolver *solver =
      static_cast<hknpContactConstraintSolver *>(tl.m_modifierManager->m_constraintSolvers[0]);
  solver->initInjector(jacInjector, cdBodyA.m_motion, cdBodyA.m_body, cdBodyB->m_motion,
                       cdBodyB->m_body);

  cdBodyB->m_material = manifolds[0].m_materialB;
  unsigned mergeCount = 0;
  for (int i = 0; i < numManifolds; ++i) {
    hknpManifold &manifold = manifolds[i];
    hknpManifoldCollisionCache *cache = manifold.m_collisionCache;
    if (!tl.m_contactSolverType && cache && cache->m_contactJacobianBlock)
      jacobianConsumer->consume(cache->m_contactJacobianBlock, cache->m_contactJacobianOffset);
    if (cache && cache->m_collisionFlags.anyIsSet(0x200)) {
      cache->m_contactJacobianBlock = 0;
      cache->m_contactJacobianOffset = 0;
      continue;
    }
    const hknpMaterial *material = manifold.m_materialB;
    if (material == cdBodyB->m_material && quality.anyIsSet(hknpBodyQuality::MergeFriction)) {
      unsigned remaining = numManifolds - i - 1;
      if (mergeCount != remaining) {
        mergeCount = remaining;
        solver->setMergeFriction(jacInjector, remaining);
      }
    }
    cdBodyB->m_shapeKey = manifold.m_shapeKeyB;
    cdBodyB->m_material = material;
    solver->injectJacobian(jacInjector, 1, &tl, solverInfo, cache, &manifold, cdBodyA, *cdBodyB);
  }
  _multiTimerHelper111.end();
}
}   // namespace ns_buildJacobiansForManifold

// @f4 0x141785f20  Havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpConvexCompositeCollisionDetector.cpp:168
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_createNewCvxCvxCollisionCache {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Reasoned from collision queries, shape tag traversal and cache layout.

class hknpShape;
class hknpBodyQuality;
class hknpWorld;
class hknpMotion;
class hknpMotionProperties;
class hknpModifierManager;
class hknpSurfaceVelocity;

typedef hkHandle<hkUint16, 0xffff, struct hknpMaterialIdTag> hknpMaterialId;

class hknpMaterial
{
public:
    hkStringPtr m_name;
    hkUint32 m_isExclusive;
    hkUint32 m_flags;
    hkUint8 m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    hkHalf m_restitution;
    hkUint8 m_frictionCombinePolicy;
    hkUint8 m_restitutionCombinePolicy;
    hkHalf m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
    hkUint8 m_massChangerCategory;
    hkHalf m_massChangerHeavyObjectFactor;
    hkHalf m_softContactForceFactor;
    hkHalf m_softContactDampFactor;
    hkUFloat8 m_softContactSeparationVelocity;
    hknpSurfaceVelocity* m_surfaceVelocity;
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
    hkUint64 m_userData;
    hkBool m_isShared;
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hkUint32 m_id;
    hkUint32 m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkUint32 m_motionToBodyRotation;
    hkUint64 m_userData;
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;
    const hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    hkUint32 m_shapeKey;
};

struct hknpCdBody : hknpCdBodyBase
{
    const hknpShape* m_leafShape;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpCollisionQueryType
{
    enum Enum : int
    {
        SIMULATION = 5
    };
};

struct hknpShapeTagPathEntry
{
    hkUint16 m_shapeTag;
    const hknpShape* m_shape;
    hkUint32 m_shapeKey;
    const hknpShape* m_childShape;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*,
        hknpQueryFilterData*) const;
    virtual void decode(hkUint16, hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, const hknpShape*,
        hkUint32, const hknpShape*, hknpQueryFilterData*) const;

    // src: PC_PDB_2019 0x14176e0e0
    __forceinline void decodeImpl(const hknpShapeTagPathEntry* path, int count, hkUint16 tag,
        hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* root,
        const hknpShape* parent, hkUint32 key, const hknpShape* leaf, hknpQueryFilterData* data) const
    {
        for (int i = 0; i < count; ++i)
        {
            const hknpShapeTagPathEntry& entry = path[i];
            decode(entry.m_shapeTag, queryType, body, root, entry.m_shape,
                entry.m_shapeKey, entry.m_childShape, data);
        }
        decode(tag, queryType, body, root, parent, key, leaf, data);
    }
};

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld*> m_world;
    hkPadSpu<const hknpBodyQuality*> m_qualities;
    hkPadSpu<unsigned int> m_numQualities;
    hkPadSpu<const hknpMaterial*> m_materials;
    hkPadSpu<unsigned int> m_numMaterials;
    hkPadSpu<const hknpMotionProperties*> m_motionProperties;
    hkPadSpu<hknpModifierManager*> m_modifierManager;
    hkPadSpu<const hknpShapeTagCodec*> m_shapeTagCodec;
};

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

template <typename StoreT>
class hknpSparseCompactMap
{
public:
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_secondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<StoreT> m_valueAndSecondaryKeys;

    // src: PC_PDB_2019 0x141786fb0
    __forceinline hkUint32 lookup(hkUint32 key) const
    {
        if (m_secondaryKeyMask == 0xffffffffu)
            return 0xffffffffu;
        hkUint32 secondaryKey = key & m_secondaryKeyMask;
        hkUint32 primaryKey = key >> m_secondaryKeyBits;
        hkUint32 lo = m_primaryKeyToIndex[primaryKey];
        hkUint32 hi = m_primaryKeyToIndex[primaryKey + 1];
        while (lo < hi)
        {
            hkUint32 mid = (lo + hi) >> 1;
            hkUint32 value = m_valueAndSecondaryKeys[mid];
            hkUint32 valueKey = value & m_secondaryKeyMask;
            if (valueKey > secondaryKey)
                hi = mid;
            else if (valueKey < secondaryKey)
                lo = mid + 1;
            else
                return value >> m_secondaryKeyBits;
        }
        return 0xffffffffu;
    }
};

class hknpCompositeShape : public hknpShape
{
public:
    __declspec(align(16)) hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;

    // src: PC_PDB_2019 0x1417866b0
    __forceinline hkUint8 getEdgeWeldingInfo(hkUint32 shapeKey) const
    {
        hkUint32 info = m_edgeWeldingMap.lookup(shapeKey >> (hkUint8)(32 - m_numShapeKeyBits));
        if (info == 0xffffffffu)
            return 0;
        return hkUint8(info);
    }
};

class hknpBodyQuality
{
public:
    enum FlagsEnum { ENABLE_WELDING = 4 };
    hkInt32 m_priority;
    hkFlags<FlagsEnum, hkUint32> m_supportedFlags;
    hkFlags<FlagsEnum, hkUint32> m_requestedFlags;
};

struct hknpShapeKeyPath
{
    hkUint32 m_shapeKey;
};


class hknpTriangleShape;

struct hknpShapeCollector
{
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
};

#pragma pack(push, 1)
struct Cache
{
    union
    {
        hkUint8 m_vertexIds[4];
        hkUint32 m_packedVertexIds;
    };
    hkUint8 m_dimAb;
};
#pragma pack(pop)

typedef hkHandle<hkUint32, 0xffffffffu, struct hknpBodyIdTag> hknpBodyId;

struct hknpCollisionCacheScratch
{
    struct Gsk
    {
        hkUint8 m_edgeWeldingInfo;
        hkUint8 m_propertiesStartOffset;
    };
    struct Trigger
    {
        hkUint8 m_state;
    };
    union
    {
        Gsk m_gsk;
        Trigger m_trigger;
        hkUint16 m_data16;
    };
};

struct hknpCollisionCache
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkUint8 m_type;
    hkUint8 m_sizeDiv16;
    hknpCollisionCacheScratch m_scratch;
    hkUint16 m_linearTim;
    hkUint16 m_qualityFlagsOrTriggerFlags;
};


struct hknpGskCollisionCache : hknpCollisionCache
{
    Cache m_gskCache;
    hkUint8 m_propertyKeysUsed;
    hknpMaterialId m_shapeBmaterialId;
    hkUint32 m_propertyOffsets;
    hkPackedUnitVector8 m_separatingNormal;

    // src: PC_PDB_2019 0x141787060
    __forceinline void setQuality(const hknpSolverInfo& solverInfo,
        const hknpBody& bodyA, const hknpBodyQuality* qualityA,
        const hknpMaterial& materialA, const hknpShape& leafShapeA,
        const hknpBody& bodyB, const hknpBodyQuality* qualityB,
        const hknpMaterial& materialB, const hknpShape& leafShapeB)
    {
        hkFlags<hknpBodyQuality::FlagsEnum, hkUint32> qualityFlags;
        if (qualityA->m_priority >= qualityB->m_priority)
            qualityFlags = qualityA->m_requestedFlags.get() & qualityB->m_supportedFlags.get();
        else
            qualityFlags = qualityA->m_supportedFlags.get() & qualityB->m_requestedFlags.get();
        if (((leafShapeB.m_flags | leafShapeA.m_flags) & 0x10) |
            ((materialA.m_flags | materialB.m_flags) & 0x200000))
            qualityFlags.orWith(hknpBodyQuality::ENABLE_WELDING);
        m_qualityFlagsOrTriggerFlags = (hkUint16)qualityFlags.get();

        if (bodyA.m_flags & bodyB.m_flags & 0x800)
        {
            hkSimdFloat32 maxDistanceA;
            maxDistanceA.setFromUint16(bodyA.m_maxContactDistance);
            hkSimdFloat32 maxDistanceB;
            maxDistanceB.setFromUint16(bodyB.m_maxContactDistance);
            hkSimdFloat32 disableDistanceA;
            disableDistanceA.setFromHalf(materialA.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance);
            hkSimdFloat32 disableDistanceB;
            disableDistanceB.setFromHalf(materialB.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance);
            hkSimdFloat32 disableDistance;
            disableDistance.setMax(disableDistanceA, disableDistanceB);
            hkSimdFloat32 linearTim = disableDistance * solverInfo.m_distanceToLinearTim
                + (maxDistanceB + maxDistanceA);
            linearTim.storeSaturateUint16(&m_linearTim);
        }
    }
};

class hknpModifierSharedData
{
public:
    hkPadSpu<void*> m_lastFrameContactData;
    hkPadSpu<void*> m_spaceSplitter;
    hkPadSpu<unsigned int> m_spaceSplitterSize;
    hkPadSpu<const hknpSolverInfo*> m_solverInfo;
};

class hknpInternalCollideSharedData : public hknpModifierSharedData
{
};

namespace {

// src: PC_PDB_2019 0x141785f20
void _createNewCvxCvxCollisionCache(
    const hknpSimulationThreadContext& tl,
    const hknpInternalCollideSharedData& sharedData,
    const hknpCdBody& cdBodyA,
    const hknpCdBody& cdBodyB,
    const hknpCompositeShape* __restrict rootShapeB,
    hkUint32 shapeKey,
    const hknpShapeCollector* leafShapeCollector,
    hknpGskCollisionCache* dstCache)
{
    const hknpCollisionQueryType::Enum queryType = hknpCollisionQueryType::SIMULATION;
    const hknpBody* bodyB = cdBodyB.m_body;
    hknpQueryFilterData decodedShapeTagDataB;
    decodedShapeTagDataB.m_materialId = hknpMaterialId::invalid();
    const hknpShapeTagCodec* codec = tl.m_shapeTagCodec;
    decodedShapeTagDataB.m_collisionFilterInfo = 0;
    decodedShapeTagDataB.m_userData = 0;
    const hknpShape* rootShape = cdBodyB.m_rootShape;
    decodedShapeTagDataB.m_materialId = bodyB->m_materialId;
    decodedShapeTagDataB.m_collisionFilterInfo = bodyB->m_collisionFilterInfo;
    decodedShapeTagDataB.m_userData = bodyB->m_userData;
    codec->overrideInitialFilterData(queryType, bodyB, rootShape, &decodedShapeTagDataB);

    tl.m_shapeTagCodec->decodeImpl(leafShapeCollector->m_shapeTagPath.m_data,
        leafShapeCollector->m_shapeTagPath.m_size, leafShapeCollector->m_shapeTagOut, queryType,
        bodyB, cdBodyB.m_rootShape, leafShapeCollector->m_parentShape, shapeKey,
        leafShapeCollector->m_shapeOut, &decodedShapeTagDataB);

    // Q14: Keep the packed cache clears and the two local pointers together.
    hkString::memClear16(dstCache, sizeof(*dstCache) / 16);
    hknpGskCollisionCache* cache = dstCache;
    const hknpCompositeShape* shapeB = rootShapeB;
    cache->m_type = 1;
    cache->m_sizeDiv16 = 2;
    memset(&cache->m_scratch, 0, sizeof(cache->m_scratch));
    cache->m_linearTim = 0;
    cache->m_qualityFlagsOrTriggerFlags = 0;
    cache->m_gskCache.m_packedVertexIds = 0;
    cache->m_gskCache.m_dimAb = 0x41;
    memset(&cache->m_propertyOffsets, 0, sizeof(cache->m_propertyOffsets));
    cache->m_bodyA.m_value = shapeKey;
    cache->m_shapeBmaterialId = decodedShapeTagDataB.m_materialId;

    if (shapeB->m_flags & 4)
    {
        cache->m_scratch.m_gsk.m_edgeWeldingInfo = shapeB->getEdgeWeldingInfo(shapeKey);
    }

    dstCache->setQuality(*sharedData.m_solverInfo,
        *cdBodyA.m_body, cdBodyA.m_quality, *cdBodyA.m_material, *cdBodyA.m_leafShape,
        *cdBodyB.m_body, cdBodyB.m_quality, tl.m_materials[decodedShapeTagDataB.m_materialId.value()],
        *leafShapeCollector->m_shapeOut);
}

} // namespace
}   // namespace ns_createNewCvxCvxCollisionCache
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141786280  Havok/common/base/algorithm/sort/hkSort.inl:155
// src: PC_PDB_2019 0x141786280

// src: PC_PDB_2019 0x141786280
namespace hkAlgorithm
{
    template <typename T, typename Less>
    void _explicitStackQuickSort(T* base, int numMem, Less cmpLess)
    {
        if (numMem <= 1)
        {
            return;
        }

        T* lbStack[64];
        T* ubStack[64];
        int stackPos = 0;

        lbStack[0] = base;
        ubStack[0] = base + (numMem - 1);

        while (stackPos >= 0)
        {
            T* lb = lbStack[stackPos];
            T* ub = ubStack[stackPos];

            while (true)
            {
                T* i = lb;
                T* j = ub;
                T pivot = lb[(ub - lb) >> 1];

                do
                {
                    while (cmpLess(*i, pivot))
                    {
                        ++i;
                    }
                    while (cmpLess(pivot, *j))
                    {
                        --j;
                    }
                    if (j >= i)
                    {
                        if (j != i)
                        {
                            T swap = *j;
                            *j = *i;
                            *i = swap;
                        }
                        --j;
                        ++i;
                    }
                }
                while (i <= j);

                if (lb < j)
                {
                    if (i < ub)
                    {
                        if ((ub - i) > (j - lb))
                        {
                            lbStack[stackPos] = i;
                            ubStack[stackPos] = ub;
                            ++stackPos;
                            ub = j;
                        }
                        else
                        {
                            lbStack[stackPos] = lb;
                            ubStack[stackPos] = j;
                            ++stackPos;
                            lb = i;
                        }
                        continue;
                    }
                    ub = j;
                }
                else if (i < ub)
                {
                    lb = i;
                }
                else
                {
                    --stackPos;
                    break;
                }
            }
        }
    }

    template void _explicitStackQuickSort<unsigned int, bool (__cdecl*)(unsigned int, unsigned int)>(
        unsigned int*, int, bool (__cdecl*)(unsigned int, unsigned int));
}

// @f4 0x141786580  Havok/physics/physics/dynamics/world/modifiermanager/hknpModifierManager.inl:118
struct vc0 {
    virtual void s0();
    virtual void s1(void*, void*, void*, void*, void*, void*, int);
};

struct Manager {
    uint8_t m_modifiersPerFunction[0x550]; // +0x0
    vc0* m_neighborWeldingModifier; // +0x550
    vc0* m_motionWeldingModifier; // +0x558
    vc0* m_triangleWeldingModifier; // +0x560
    void hknpModifierManager_fireWeldingModifier(void* tl, void* sharedData, uint32_t flags, void* cdBodyA, void* cdBodyB, void* manifolds, int numManifolds);
};

void Manager::hknpModifierManager_fireWeldingModifier(void* tl, void* sharedData, unsigned int flags, void* cdBodyA, void* cdBodyB, void* manifolds, int numManifolds)
{
    Manager& self = *this;
    if ((flags & 0x380u) != 0)
    {
        vc0* wInfo;
        wInfo = nullptr;
        if ((int8_t)flags < 0)
            wInfo = self.m_neighborWeldingModifier;
        else if ((flags & 0x100u) != 0)
            wInfo = self.m_motionWeldingModifier;
        else if ((flags & 0x200u) != 0)
            wInfo = self.m_triangleWeldingModifier;
        __declspec(align(16)) uint32_t flagsCopy;
        flagsCopy = flags;
        wInfo->s1(tl, sharedData, &flagsCopy, cdBodyA, cdBodyB, manifolds, numManifolds);
    }
}

// @f4 0x141786610  Havok/physics/physics/dynamics/world/modifiermanager/hknpModifierManager.inl:89
uint32_t * hknpModifierManager_getCombinedBodyRootFlags_hknpMotionProperties(int64_t argument1,uint32_t *argument2,int64_t argument3,int64_t *argument4, int64_t *argument5,int64_t argument6)
{
  *argument2 = *(uint32_t *)((uint64_t)*(uint16_t *)(argument4[2] + 0x38) * 0x40 + 4 + argument6) |
             *(uint32_t *)((uint64_t)*(uint16_t *)(argument5[2] + 0x38) * 0x40 + 4 + argument6) |
             *(uint32_t *)(argument3 + 0xc + (uint64_t)*(uint16_t *)(*argument5 + 0x70) * 0x50) |
             *(uint32_t *)(argument3 + 0xc + (uint64_t)*(uint16_t *)(*argument4 + 0x70) * 0x50) |
             *(uint32_t *)(*argument5 + 0x40) | *(uint32_t *)(*argument4 + 0x40) | *(uint32_t *)(argument1 + 0x5f0);
  return argument2;
}

// @f4 0x1417866b0  Havok/physics/physics/collide/shape/composite/hknpCompositeShape.inl:25
namespace ns_hknpCompositeShape_getEdgeWeldingInfo {
// src: PC_PDB_2019 0x1417866b0
// hknpCompositeShape::getEdgeWeldingInfo: look up the welding info of a child key in the sparse map.


template <typename StoreT>
struct hknpSparseCompactMap
{
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<unsigned short> m_primaryKeyToIndex;
    hkArray<StoreT> m_valueAndSecondaryKeys;

    __forceinline unsigned int lookup(unsigned int key) const
    {
        if (m_secondaryKeyMask != 0xFFFFFFFF)
        {
            unsigned int secondaryKey = key & m_secondaryKeyMask;
            unsigned int primaryKey = key >> m_sencondaryKeyBits;
            unsigned int lo = m_primaryKeyToIndex[primaryKey];
            unsigned int hi = m_primaryKeyToIndex[primaryKey + 1];
            while (lo < hi)
            {
                unsigned int mid = (lo + hi) >> 1;
                unsigned int entry = m_valueAndSecondaryKeys[mid];
                unsigned int entryKey = entry & m_secondaryKeyMask;
                if (entryKey > secondaryKey)
                {
                    hi = mid;
                }
                else if (entryKey < secondaryKey)
                {
                    lo = mid + 1;
                }
                else
                {
                    return entry >> m_sencondaryKeyBits;
                }
            }
        }
        return 0xFFFFFFFF;
    }
};

class hknpCompositeShape
{
public:
    unsigned char getEdgeWeldingInfo(unsigned int key) const;

    char m_pad0[0x12];
    unsigned char m_numShapeKeyBits;  // 0x12
    char m_pad13[0x30 - 0x13];
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;  // 0x30
};

unsigned char hknpCompositeShape::getEdgeWeldingInfo(unsigned int key) const
{
    unsigned char shift = 32 - m_numShapeKeyBits;
    unsigned int childKey = key >> shift;
    unsigned int info = m_edgeWeldingMap.lookup(childKey);
    if (info != 0xFFFFFFFF)
    {
        return (unsigned char)info;
    }
    return 0;
}
}   // namespace ns_hknpCompositeShape_getEdgeWeldingInfo

// @f4 0x141786760  Havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpConvexCompositeCollisionDetector.cpp:260
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_LeafShapeIterator_getNextLeafShape {
#define HK_DISABLE_MATH_CONSTRUCTORS

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
    void reset() { m_key = 0xffffffff; m_size = 0; }
    hknpShapeKey m_key;
    int m_size;
};

template <class T>
class hkRelArray {
public:
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
    hkUint16 m_size;
    hkUint16 m_offset;
};

struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    enum Flag { QUAD = 0x1000 };
    hkFlags<Flag, hkUint16> m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    struct SdfQuery; struct SdfContactPoint; struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &,hkAabb &) const;
    virtual hknpShapeSignals * getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex *,int) const;
    virtual void getSupportingVertex(hkVector4f const &,hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *,int,hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int,hkVector4f &,int &) const;
    virtual int getFaceVertices(int,hkVector4f &,hkcdVertex * const) const;
    virtual int getSupportingFace(hkVector4f const &,hkVector4f const &,hkcdGsk::Cache const *,bool,unsigned int,hkVector4f &,int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &,SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &,float,int,hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask * createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *,int,unsigned int,GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *,int,struct hknpShapeCollector *) const;
};
class hknpConvexShape : public hknpShape {};
class hknpTriangleShape : public hknpConvexShape {
public:
    hkVector4f* getVertices() { return m_vertices.begin(); }
    hkVector4f* getPlanes() { return m_planes.begin(); }

    static __forceinline hkVector4f getPlane(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c) {
        hkVector4f ab = b;
        hkVector4f ac = c;
        ac.sub(a);
        ab.sub(a);
        hkVector4f normal;
        normal.setCross(ab, ac);
        const hkSimdFloat32 invLength = normal.lengthInverse<3>();
        normal.setPlaneConstant(a);
        normal.mul(invLength);
        return normal;
    }

    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d) {
        hkVector4f* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        const hkVector4f plane = getPlane(a, b, c);
        vertices[0] = a;
        vertices[1] = b;
        vertices[2] = c;
        vertices[3] = d;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(3);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    hkRelArray<hkVector4f> m_vertices;
    char m_polytopeData[0xc];
    hkRelArray<hkVector4f> m_planes;
};

struct hknpShapeCollector {
    enum Flag { IS_IDENTITY = 1, TRANSFORM_CHANGED = 2, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, TRIANGLES = 0x10 };

    __forceinline void reset(const hkTransformf& transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_parentShapeKeyPath.reset();
        m_transformOut.setColumn<0>(transform.getColumn<0>());
        m_transformOut.setColumn<1>(transform.getColumn<1>());
        m_transformOut.setColumn<2>(transform.getColumn<2>());
        m_transformOut.setColumn<3>(transform.getColumn<3>());
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_numShapeTags = 0;
        m_flags.setAll(SCALE_IDENTITY);
        if (transform.getRotation().isApproximatelyEqualSimd(hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags.orWith(ROTATION_IDENTITY);
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags.orWith(IS_IDENTITY);
            }
        }
        for (int i = 0; i < numShapes; ++i) {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareTriangle(int index, int first) {
        hknpTriangleShape* triangle = m_triangleShapePrototype;
        const hkUint16 triangleFlags = m_trianglesFlags[index];
        triangle->_setVertices(m_vertices[first], m_vertices[first + 1], m_vertices[first + 2], m_vertices[first + 3]);
        triangle->m_flags.setAll(triangleFlags);
        triangle->m_convexRadius = m_convexRadius;
        triangle->m_userData = m_parentShape->m_userData;
        if (triangle->m_flags.noneIsSet(hknpShape::QUAD)) {
            hkVector4f* vertices = triangle->getVertices();
            vertices[3] = vertices[0];
        }
        m_shapeOut = triangle;
    }

    __forceinline void prepareShape(int index) {
        if (m_flags.anyIsSet(TRIANGLES)) {
            prepareTriangle(index, index * 4);
            m_shapeTagOut = m_shapeTags[index];
        } else {
            m_shapeTagOut = m_shapeTags[0];
        }
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkFlags<Flag, hkUint32> m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    char m_shapeTagPath[0x100];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    hkReal m_convexRadius;
    __declspec(align(16)) hkUint8 m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

namespace {
struct ShapeKeyBuffer {
    hknpShapeKey* m_keys;
    int m_first, m_last;
    int m_capacity, m_size;
    bool hasSpace() const { return m_size < m_capacity; }
};

class LeafShapeIterator {
public:
    __forceinline void relativeTransform(const hkTransformf& aToWorld, hkTransformf* __restrict aTb) {
        aTb->_setMulInverseMul(aToWorld, m_collector.m_transformOut);
    }

    void getNextLeafShape(const hknpShapeKey* key, const hkTransformf& aToWorld,
                          const hkTransformf& bToWorld, hkTransformf* __restrict aTb, unsigned* __restrict recalcATB);

    const hknpShape* m_shape;
    ShapeKeyBuffer* m_buffer;
    hknpShapeKey* m_keys;
    int m_numKeys;
    hknpShapeCollector m_collector;
    int m_numShapes;
    int m_index;
};

// src: PC_PDB_2019 0x141786760
void LeafShapeIterator::getNextLeafShape(const hknpShapeKey* key, const hkTransformf& aToWorld,
                                         const hkTransformf& bToWorld, hkTransformf* __restrict aTb, unsigned* __restrict recalcATB)
{
    if (m_numKeys > 0 && *key == *m_keys) {
        if (m_numShapes <= 0) {
            m_collector.reset(bToWorld, 10);
            m_numShapes = m_shape->getLeafShapes(m_keys, m_numKeys, &m_collector);
            *recalcATB |= m_collector.m_flags.get(hknpShapeCollector::TRANSFORM_CHANGED);
            if (*recalcATB) {
                relativeTransform(aToWorld, aTb);
                *recalcATB &= ~1u;
            }
            m_index = 0;
        }
        ++m_keys;
        --m_numKeys;
        --m_numShapes;
        m_collector.prepareShape(m_index++);
    } else {
        const unsigned savedFlags = m_collector.m_flags.get();
        m_collector.reset(bToWorld, 1);
        m_shape->getLeafShapes(key, 1, &m_collector);
        m_collector.prepareShape(0);
        *recalcATB |= m_collector.m_flags.get(hknpShapeCollector::TRANSFORM_CHANGED);
        if (*recalcATB) {
            relativeTransform(aToWorld, aTb);
            *recalcATB &= ~1u;
        }
        if (m_buffer && m_buffer->hasSpace()) {
            if (m_numKeys > 0) {
                hknpShapeKey* end = m_keys + m_numKeys;
                hknpShapeKey* src = end - 1;
                for (int i = 0; i < m_numKeys; ++i) {
                    *end = *src;
                    --src;
                    --end;
                }
            }
            *m_keys++ = *key;
            ++m_buffer->m_size;
        }
        m_collector.m_flags.setAll(savedFlags);
    }
}
}
}   // namespace ns_LeafShapeIterator_getNextLeafShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141786fb0  Havok/physics/physics/collide/shape/composite/hknpSparseCompactMap.inl:72
namespace ns_hknpSparseCompactMap_unsigned_short_lookup {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



template<typename T>
class hknpSparseCompactMap
{
public:
    hkUint32 lookup(hkUint32 key) const;

    hkUint32 m_secondaryKeyMask;
    hkUint32 m_sencondaryKeyBits;
    hkArray<T, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// Looks the key up: its high bits pick a range of sorted entries, a binary search on the low bits finds the value.
// src: PC_PDB_2019 0x141786fb0
template<typename T>
hkUint32 hknpSparseCompactMap<T>::lookup(hkUint32 key) const
{
    if (m_secondaryKeyMask == 0xffffffff)
        return 0xffffffff;

    const hkUint32 secondaryKey = key & m_secondaryKeyMask;
    const hkUint32 primaryKey = key >> m_sencondaryKeyBits;

    hkUint32 start = m_primaryKeyToIndex[primaryKey];
    hkUint32 end = m_primaryKeyToIndex[primaryKey + 1];
    while (start < end)
    {
        const hkUint32 mid = (start + end) >> 1;
        const hkUint32 entry = m_valueAndSecondaryKeys[mid];
        const hkUint32 entryKey = m_secondaryKeyMask & entry;
        if (entryKey > secondaryKey)
            end = mid;
        else if (entryKey < secondaryKey)
            start = mid + 1;
        else
            return entry >> m_sencondaryKeyBits;
    }
    return 0xffffffff;
}

template hkUint32 hknpSparseCompactMap<hkUint16>::lookup(hkUint32 key) const;
}   // namespace ns_hknpSparseCompactMap_unsigned_short_lookup

// @f4 0x141787060  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache.inl:64








extern __m128 const xmm_477fff00477fff00477fff00477fff00;

// src: PC_PDB_2019 0x141787060
void hknpGskCollisionCache::setQuality(hknpSolverInfo const& solverInfo, hknpBody const& bodyA, hknpBodyQuality const* qualityA, hknpMaterial const& materialA, hknpShape const& shapeA, hknpBody const& bodyB, hknpBodyQuality const* qualityB, hknpMaterial const& materialB, hknpShape const& shapeB)
{
	hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> v10;
	// Q14: Use requested flags only when qualityA has lower priority.
	if (qualityA->m_priority >= qualityB->m_priority)
	{
		v10.setAll(qualityB->m_supportedFlags.get());
		v10.andWith(qualityA->m_requestedFlags.get());
	}
	else
	{
		v10.setAll(qualityB->m_requestedFlags.get());
		v10.andWith(qualityA->m_supportedFlags.get());
	}

	if ((((materialB.m_flags.get() | materialA.m_flags.get()) & 0x200000) |
		 ((shapeB.m_flags.get() | shapeA.m_flags.get()) & 0x10)) != 0)
		v10.orWith(4);

	m_qualityFlagsOrTriggerFlags.setAll((unsigned short)v10.get());

	if ((bodyB.m_flags.get() & bodyA.m_flags.get() & 0x800) != 0)
	{
		__m128 maxContactDistance = _mm_cvtsi32_ss(_mm_setzero_ps(), bodyA.m_maxContactDistance);
		__m128 maxContactDistance2 = _mm_cvtsi32_ss(_mm_setzero_ps(), bodyB.m_maxContactDistance);
		// Q14: Reuse one scalar slot for both half-distance bit patterns.
		unsigned int factorBits = (unsigned int)((int)materialA.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance.getStorage() << 16);
		__m128 v13 = _mm_load_ss(reinterpret_cast<float const*>(&factorBits));
		factorBits = (unsigned int)((int)materialB.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance.getStorage() << 16);
		__m128 v14 = _mm_load_ss(reinterpret_cast<float const*>(&factorBits));

		m_linearTim = _mm_cvtsi128_si32(_mm_cvttps_epi32(_mm_min_ps(_mm_max_ps(_mm_add_ps(_mm_mul_ps(_mm_max_ps(_mm_shuffle_ps(v13, v13, 0), _mm_shuffle_ps(v14, v14, 0)), solverInfo.m_distanceToLinearTim.m_real), _mm_add_ps(_mm_shuffle_ps(maxContactDistance2, maxContactDistance2, 0), _mm_shuffle_ps(maxContactDistance, maxContactDistance, 0))), _mm_setzero_ps()), xmm_477fff00477fff00477fff00477fff00)));
	}
}
