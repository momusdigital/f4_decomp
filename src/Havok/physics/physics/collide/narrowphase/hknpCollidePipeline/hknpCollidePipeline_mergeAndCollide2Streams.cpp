#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"

// Names for unrecorded locals, helper functions, alias types, virtual slots and the pair view are ours.
// The stream, timer and collision layouts follow PC_PDB_2019 and the Havok SDK.
class hknpCollisionCacheStream;
class hknpInternalCollideSharedData : public hknpModifierSharedData {
  public:
    hkPadSpu<hknpBody *> m_bodies;
    hkPadSpu<hknpMotion *> m_motions;
    hkPadSpu<class hkIntSpaceUtil *> m_intSpaceUtil;
    hkPadSpu<hknpCollisionCacheStream *> m_cacheStreamInPpu, m_cacheStreamIn2Ppu, m_childCacheStreamInPpu,
        m_childCacheStreamIn2Ppu;
    hkPadSpu<unsigned> m_enableRebuildCollisionCaches1, m_enableRebuildCollisionCaches2;
};
struct hknpCheckContactCacheTimers {
    hkMonitorStream::MultiTimerCommand m_checkContactCache;
    hkPadSpu<unsigned> m_maxRotationExceeded, m_maxPositionExceeded;
};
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
    void clear(bool);
    void exportTimers(hkMonitorStream *);
};
extern unsigned long hkMonitorStream_m_instance;
extern const hkUint8 hknpSpaceSplitter_s_cellPairToLinkIdlookup[17][17];

// src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseBlock.h
namespace hkBlockStreamBase {
struct Block {
    hkUint32 m_numElementsAndBytesUsed;
    int m_blockIndexInStream;
    Block *m_next;
    hkBlockStreamAllocator *m_allocator;
    Stream *m_blockStream;
    __declspec(align(16)) hkUchar m_data[4064];
    __forceinline hkUchar *begin() { return m_data; }
};
} // namespace hkBlockStreamBase
typedef hkBlockStreamBase::Block CacheBlock;
typedef hkBlockStreamBase::Range CacheRange;
// Local accessors for the packed pair key and the manifold scratch fields.
static __forceinline hkUint64 pairKey(const hknpCollisionCache *cache) {
    return *reinterpret_cast<const hkUint64 *>(&cache->m_bodyA);
}
static __forceinline hkUint16 &linearTim(hknpManifoldCollisionCache *cache) {
    return *reinterpret_cast<hkUint16 *>(cache->m_scratch2);
}
static __forceinline void clearJacobian(hknpManifoldCollisionCache *cache) {
    cache->m_contactJacobianBlock = 0;
    cache->m_contactJacobianOffset = 0;
}
struct hknpCompositeCollisionCache : hknpGskCollisionCache {
    CacheRange m_childCacheRange;
};
// src: Havok 2014.1.0 SDK, hkBlockStreamBaseIterators.inl and hkBlockStream.inl
namespace hkBlockStreamBase {
class Reader {
  public:
    const Block *m_currentBlock;
    const char *m_currentByteLocation;
    int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
    __forceinline void setEmpty() { m_currentByteLocation = 0; }
    __forceinline const void *access() const { return m_currentByteLocation; }
};
class Consumer : public Reader {
  protected:
    const void *freeAndAdvanceToNewBlock();

  public:
    Stream *m_blockStream;
    int m_numElementsToFreeInThisBlock;
    hkThreadLocalBlockStreamAllocator *m_allocator;
    __forceinline const void *consumeAndAccessNext(int bytes) {
        int left = m_numElementsToReadInThisBlock - 1;
        const char *next = hkAddByteOffsetConst(m_currentByteLocation, bytes);
        m_numElementsToReadInThisBlock = left;
        if (left > 0) {
            m_currentByteLocation = next;
            return next;
        }
        return freeAndAdvanceToNewBlock();
    }
};
class Writer {
  protected:
    void *allocateAndAccessNewBlock();

  public:
    Stream *m_blockStream;
    Block *m_currentBlock;
    int m_currentByteLocation, m_currentBlockNumElems;
    hkThreadLocalBlockStreamAllocator *m_tlAllocator;
    hkBool m_finalized;
    int m_accessSize;
    __forceinline void *reserveBytes(int bytes) {
        if (m_currentByteLocation + bytes <= 4064)
            return m_currentBlock->begin() + m_currentByteLocation;
        return allocateAndAccessNewBlock();
    }
    __forceinline Block *getCurrentBlock() const { return m_currentBlock; }
    __forceinline int getTotalNumElems() const {
        return m_blockStream->m_numTotalElements + m_currentBlockNumElems;
    }
    __forceinline void advance(int bytes) {
        const int nextLocation = m_currentByteLocation + bytes;
        const int numElements = m_currentBlockNumElems + 1;
        m_currentByteLocation = nextLocation;
        m_currentBlockNumElems = numElements;
    }
};
} // namespace hkBlockStreamBase
template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {
  public:
    class Consumer : public hkBlockStreamBase::Consumer {
      public:
        __forceinline const T *access() const {
            return static_cast<const T *>(hkBlockStreamBase::Reader::access());
        }
        __forceinline const T *consumeAndAccessNext(int bytes) {
            return static_cast<const T *>(hkBlockStreamBase::Consumer::consumeAndAccessNext(bytes));
        }
    };
    class Writer : public hkBlockStreamBase::Writer {
      public:
        __forceinline T *write16(const T *__restrict data, int bytes) {
            T *dst = static_cast<T *>(reserveBytes(bytes));
            hkString::memCpy16NonEmpty(dst, data, bytes >> 4);
            advance(bytes);
            return dst;
        }
        __forceinline T *write16(const T *__restrict data) { return write16(data, data->m_sizeDiv16 << 4); }
    };
};
class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache> {};
class hknpCollisionCacheConsumer : public hkBlockStream<hknpCollisionCache>::Consumer {};
class hknpCollisionCacheWriter : public hkBlockStream<hknpCollisionCache>::Writer {};
// Range in the shared header has no setEndPoint declaration.
extern void hkBlockStreamBase_Range_setEndPoint(CacheRange *, const hkBlockStreamBase::Writer *__restrict);
static __forceinline void setStartPoint(CacheRange &range,
                                        const hkBlockStreamBase::Writer *__restrict writer) {
    CacheBlock *currentBlock = writer->getCurrentBlock();
    hkUint16 startByteLocation = hkUint16(writer->m_currentByteLocation);
    hkUint16 startBlockNumElements = hkUint16(writer->m_currentBlockNumElems);
    int numElements = -writer->getTotalNumElems();
    range.m_startBlock = currentBlock;
    range.m_startByteLocation = startByteLocation;
    range.m_startBlockNumElements = startBlockNumElements;
    range.m_numElements = numElements;
}
class hknpCdPairWriter : public hkBlockStreamBase::Writer {
  public:
    struct Pair {
        unsigned m_solverIdA, m_solverIdB;
        hkUint8 m_cellIndexA, m_cellIndexB;
    };
};
// src: PC_PDB_2019 0x1418f3d10
static __forceinline void hknpCollidePipeline_exportActivePair(const hknpMotion *__restrict a,
                                                               const hknpMotion *__restrict b,
                                                               hknpCdPairWriter &activePairWriter) {
    hkUint8 cellA = a->m_cellIndex;
    hknpCdPairWriter::Pair *pair =
        static_cast<hknpCdPairWriter::Pair *>(activePairWriter.reserveBytes(sizeof(hknpCdPairWriter::Pair)));
    hkUint8 cellB = b->m_cellIndex;
    pair->m_cellIndexA = cellA;
    pair->m_cellIndexB = cellB;
    pair->m_solverIdA = a->m_solverId.value();
    pair->m_solverIdB = b->m_solverId.value();
    activePairWriter.advance(sizeof(hknpCdPairWriter::Pair));
}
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
    __forceinline RandomAccessConsumer(hkThreadLocalBlockStreamAllocator *allocator, Stream *stream)
        : m_blockStream(stream), m_allocator(allocator), m_currentBlock(0) {}
    __forceinline void consume(CacheBlock *block, int offset) {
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
    __forceinline ~RandomAccessConsumer() {
        if (m_currentBlock)
            consumeCurrentBlock();
    }
};
} // namespace hkBlockStreamBase
struct hknpJacobianConsumer : hkBlockStreamBase::RandomAccessConsumer {
    __forceinline hknpJacobianConsumer(hkThreadLocalBlockStreamAllocator *allocator,
                                       hkBlockStream<char> *stream)
        : RandomAccessConsumer(allocator, stream) {}
};
class hknpConstraintSolver {
  public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void allocateTemps() = 0;
    virtual void solveJacobians() = 0;
    virtual void getContactSolverType() = 0;
    virtual void createInjectors() = 0;
    virtual void destroyInjectors() = 0;
    virtual void bindInjectors() = 0;
    virtual void flushInjectors() = 0;
    virtual void initInjector(hknpCsContactJacInjector *, const hknpMotion *, const hknpBody *,
                              const hknpMotion *, const hknpBody *) = 0;
    virtual void setMergeFriction() = 0;
    virtual void buildJacobians(hknpCsContactJacInjector *, int, const hknpSimulationThreadContext &,
                                const hknpSolverInfo *, hknpManifoldCollisionCache *, hknpManifold *,
                                const hknpCdBodyBase *, const hknpCdBodyBase *) = 0;
    __forceinline void init(hknpCsContactJacInjector *injector, const hknpCdBody &a, const hknpCdBody &b) {
        initInjector(injector, a.m_motion, a.m_body, b.m_motion, b.m_body);
    }
};
class hknpCollisionDetector {
  public:
    virtual ~hknpCollisionDetector() = 0;
    virtual void collide(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &,
                         hknpCdBody *, const hknpShape *, hknpCdBody *, const hknpShape *,
                         hknpCollisionCache *, hknpCsContactJacInjector *) = 0;
    virtual void destructCollisionCache(const hknpSimulationThreadContext &,
                                        const hknpInternalCollideSharedData &, hknpCollisionCache *,
                                        hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBody *,
                                        hknpCdBody *, hknpCollisionCacheDestructReason::Enum) = 0;
    virtual void destructAndKillJacobian() = 0;
    virtual void collideWithChildren(const hknpSimulationThreadContext &,
                                     const hknpInternalCollideSharedData &, hknpCdBody *, const hknpShape *,
                                     hknpCdBody *, const hknpShape *, hknpCollisionCache *,
                                     hknpCollisionCacheStream *, hknpCollisionCacheStream *,
                                     hknpCollisionCacheWriter *, hknpJacobianConsumer *,
                                     hknpCsContactJacInjector *, hknpCollideTimers *) = 0;
    virtual void moveChildCaches(const hknpSimulationThreadContext &, hknpCollisionCache *,
                                 hknpCollisionCacheStream *, hknpCollisionCacheStream *,
                                 hknpCollisionCacheWriter *) = 0;
    int m_hasChildren;
};
// The shared declaration stops at slot 4. Local view of the deactivation callback at slot 12.
struct CacheModifier {
    struct Methods {
        void *unk00;
        void *unk08;
        void *unk10;
        void *unk18;
        void *unk20;
        void *unk28;
        void *unk30;
        void *unk38;
        void *unk40;
        void *unk48;
        void *unk50;
        void *unk58;
        void (*cacheDeactivated)(hknpModifier *, const hknpSimulationThreadContext &,
                                 const hknpModifierSharedData &, const hknpCdBodyBase *,
                                 const hknpCdBodyBase *, const hknpCollisionCache *);
    };
    const Methods *m_methods;
};
class hknpStreamContactSolver {
  public:
    static struct hkResult
    reuseJacobian(class hknpSimulationThreadContext const *tc, struct hknpSolverInfo const &solverInfo,
                  void const *jacobian, struct hknpManifoldCollisionCache *collisionCacheInMainMemory,
                  struct hknpCdBodyBase const &cdBodyA, struct hknpCdBodyBase const &cdBodyB,
                  class hknpCsUint8Reader *jacReader, struct hknpCsContactJacInjector *jacInjector);
};
// src: Havok 2014.1.0 SDK, hkAabb16::disjoint
static __forceinline hkBool32 disjoint(const hkAabb16 &a, const hkAabb16 &b) {
    union Coordinates {
        const hkUint16 *s;
        const hkUint32 *i;
    };
    int z0 = int(a.m_max[2]) - int(b.m_min[2]);
    int z1 = int(b.m_max[2]) - int(a.m_min[2]);
    Coordinates amin, amax, bmin, bmax;
    amin.s = a.m_min;
    amax.s = a.m_max;
    bmin.s = b.m_min;
    bmax.s = b.m_max;
    hkUint32 maxAxy = *amax.i - *bmin.i;
    hkUint32 maxBxy = *bmax.i - *amin.i;
    z0 |= z1;
    maxAxy |= maxBxy;
    maxAxy |= z0;
    return maxAxy & 0x80008000;
}
static __forceinline hkSimdFloat32 getBoundingRadius(const hknpBody &body) {
    hkSimdFloat32 radius;
    radius.load<1>(&body.m_radiusOfComCenteredBoundingSphere);
    return radius;
}
static __forceinline bool checkContactCache(const hknpBody &a, const hknpBody &b, const hknpCdBody &cdBodyA,
                                            const hknpCdBody &cdBodyB,
                                            const hknpModifierSharedData &sharedData,
                                            hknpCvxCvxDetectorTimers &timers,
                                            hknpConvexConvexManifoldCollisionCache *cache, int angularTim) {
    hkMultiTimerScopeHelper _multiTimerHelper142(&timers.m_checkCacheTimers.m_checkContactCache);
    if (angularTim <= 0) {
        ++timers.m_checkCacheTimers.m_maxRotationExceeded;
        linearTim(cache) = 0;
        return false;
    }
    if ((a.m_flags.get() | b.m_flags.get()) & 0x2000) {
        linearTim(cache) = 0;
        return false;
    }
    if (cache->m_manifoldSolverInfo.m_frictionRhsMultiplier.isOne() &&
        !cache->m_collisionFlags.anyIsSet(0x2000000))
        return true;
    const hknpSolverInfo &solver = *sharedData.m_solverInfo;
    hkVector4f relativeVelocity;
    relativeVelocity.setSub(cdBodyA.m_motion->m_previousStepLinearVelocity,
                            cdBodyB.m_motion->m_previousStepLinearVelocity);
    hkSimdFloat32 speed = relativeVelocity.length<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkSimdFloat32 delta = speed * (solver.m_deltaTime * solver.m_distanceToLinearTim);
    int distance;
    delta.storeSaturateInt32(&distance);
    if (!linearTim(cache)) {
        // Q14: Load both half radii before setting the two SIMD scales. Multiply in place, then saturate the minimum.
        hkSimdFloat32 radiusA, radiusB;
        radiusA = getBoundingRadius(a);
        radiusB = getBoundingRadius(b);
        hkSimdFloat32 scaleA;
        scaleA.setFromFloat(cdBodyA.m_quality->m_contactCachingRelativeMovementThreshold);
        hkSimdFloat32 scaleB;
        scaleB.setFromFloat(cdBodyB.m_quality->m_contactCachingRelativeMovementThreshold);
        radiusA.mul(scaleA);
        radiusB.mul(scaleB);
        hkSimdFloat32 threshold;
        threshold.setMin(radiusA, radiusB);
        (threshold * solver.m_distanceToLinearTim).storeSaturateUint16(&linearTim(cache));
    }
    int remaining = linearTim(cache) - distance - 1;
    if (remaining <= 0) {
        ++timers.m_checkCacheTimers.m_maxPositionExceeded;
        linearTim(cache) = 0;
        return false;
    }
    linearTim(cache) = static_cast<hkUint16>(remaining);
    return true;
}
static __forceinline bool
reuseContactCache(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData,
                  const hknpCdBody &cdBodyA, hknpCdBody &cdBodyB,
                  hknpConvexConvexManifoldCollisionCache *cache, hknpJacobianConsumer *jacobianConsumer,
                  hknpCsContactJacInjector *jacInjector, hknpCvxCvxDetectorTimers &timers, int angularTim) {
    hkMultiTimerScopeHelper _multiTimerHelper206(&timers.m_reuseContactCache.m_reuseContactCache);
    CacheBlock *block = cache->m_contactJacobianBlock;
    hkLong offset = cache->m_contactJacobianOffset;
    hknpConstraintSolver *solver = tl.m_modifierManager->m_constraintSolvers[0];
    solver->initInjector(jacInjector, cdBodyA.m_motion, cdBodyA.m_body, cdBodyB.m_motion, cdBodyB.m_body);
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
// src: PC_PDB_2019 0x1418f3330
static __forceinline void hknpCvxCvxCdDetector_buildJacobians(const hknpSimulationThreadContext &tl,
                                                              const hknpModifierSharedData &sharedData,
                                                              const hknpCdBody &cdBodyA, hknpCdBody &cdBodyB,
                                                              hknpManifold *manifolds, int numManifoldCreated,
                                                              hknpManifoldCollisionCache *manifoldCdCache,
                                                              hknpCsContactJacInjector *jacInjector) {
    hknpConstraintSolver *solver = tl.m_modifierManager->m_constraintSolvers[0];
    solver->init(jacInjector, cdBodyA, cdBodyB);
    hkLong i = 0;
    do {
        cdBodyB.m_material = manifolds[i].m_materialB;
        solver->buildJacobians(jacInjector, 0, tl, sharedData.m_solverInfo, manifoldCdCache, &manifolds[i],
                               &cdBodyA, &cdBodyB);
    } while (++i < numManifoldCreated);
}

// src: PC_PDB_2019 0x1418f3560, including the timer names and manifold array
class hknpConvexConvexCollisionDetector {
  public:
    static __forceinline void collideConvexConvex(const hknpSimulationThreadContext &threadContext,
                                                  const hknpModifierSharedData &sharedData, hkMonitorStream *,
                                                  const hknpCdBody &cdBodyA, hknpCdBody &cdBodyB,
                                                  hknpGskCollisionCache *__restrict inputCache,
                                                  hknpGskCollisionCache *__restrict cacheOnPpu,
                                                  hknpJacobianConsumer *jacConsumer,
                                                  hknpCsContactJacInjector *__restrict injector,
                                                  hknpCollideTimers *__restrict collideTimers) {
        hknpManifold manifolds[2];
        hknpCvxCvxDetectorTimers &timers = collideTimers->m_cvxCvxTimers;
        hkMultiTimerScopeHelper _multiTimerHelper60(&timers.m_CvxCvx);
        hknpConvexConvexManifoldCollisionCache *cache =
            static_cast<hknpConvexConvexManifoldCollisionCache *>(inputCache);
        // Only an expanded cache carries the saved contact block.
        if (cache->hasManifoldData() && cache->m_contactJacobianBlock &&
            cache->m_qualityFlagsOrTriggerFlags.anyIsSet(hknpBodyQuality::ENABLE_CONTACT_CACHING)) {
            for (;;) {
                const hknpBody &a = *cdBodyA.m_body;
                const hknpBody &b = *cdBodyB.m_body;
                int angularTim = hkMath::min2<int>(cache->m_angularTim, cache->m_scratch2[2]) - b.m_timAngle -
                                 a.m_timAngle;
                if (!checkContactCache(a, b, cdBodyA, cdBodyB, sharedData, timers, cache, angularTim))
                    break;
                if (reuseContactCache(threadContext, sharedData, cdBodyA, cdBodyB, cache, jacConsumer,
                                      injector, timers, angularTim))
                    return;
            }
        }
        int count;
        {
            hkMultiTimerScopeHelper _multiTimerHelper232(&timers.m_cvxCvxTimers.m_CvxCvx);
            hkTransformf aTb;
            aTb._setMulInverseMul(*cdBodyA.m_transform, *cdBodyB.m_transform);
            count = hknpCollision2DFastProcessUtil::collide(threadContext, &timers.m_cvxCvxTimers, sharedData,
                                                            aTb, 0, cdBodyA, cdBodyB, inputCache, cacheOnPpu,
                                                            manifolds);
        }
        if (count) {
            if (!threadContext.m_contactSolverType && cache->m_contactJacobianBlock)
                jacConsumer->consume(cache->m_contactJacobianBlock, cache->m_contactJacobianOffset);
            // Q14: Keep the Jacobian exclusion bit in a typed mask.
            const hknpCollisionFlags skipJacobians(0x200);
            if (!cache->m_collisionFlags.anyIsSet(skipJacobians.get())) {
                hkMultiTimerScopeHelper _multiTimerHelper265(&timers.m_buildJac);
                hknpCvxCvxCdDetector_buildJacobians(threadContext, sharedData, cdBodyA, cdBodyB, manifolds,
                                                    count, cache, injector);
            } else
                clearJacobian(cache);
        }
    }
};

static __forceinline void setCacheBody(hknpCdBody &cdBody, const hknpBody &body,
                                       const hknpBodyQuality *quality, const hknpMaterial *material) {
    // Q14: Clear the shape and motion before assigning quality and material on both callback paths.
    cdBody.m_body = &body;
    cdBody.m_rootShape = 0;
    cdBody.m_motion = 0;
    cdBody.m_quality = quality;
    cdBody.m_material = material;
    cdBody.m_shapeKey = ~0u;
}
static __forceinline unsigned cellSlot(const hknpMotion &motion) {
    // Q14: Bias the index as unsigned and wrap the invalid cell to slot zero with a byte mask.
    return (unsigned(motion.m_cellIndex) + 1) & 0xff;
}
static __forceinline int getLinkIndex(const hknpMotion &a, const hknpMotion &b) {
    return hknpSpaceSplitter_s_cellPairToLinkIdlookup[cellSlot(b)][cellSlot(a)];
}

static __forceinline const hknpBody &getBody(const hknpBody *bodies, hknpBodyId id) {
    return bodies[id.value()];
}
static __forceinline const hknpMotion &getMotion(const hknpMotion *motions, hknpMotionId id) {
    return motions[id.value()];
}
static __forceinline const hknpBodyQuality *getQuality(const hknpSimulationThreadContext &tl,
                                                       hknpBodyQualityId id) {
    return &tl.m_qualities[id.value()];
}
static __forceinline const hknpMaterial *getMaterial(const hknpSimulationThreadContext &tl,
                                                     hknpMaterialId id) {
    return &tl.m_materials[id.value()];
}
static __forceinline hknpCollisionDetector *getDetector(const hknpSimulationThreadContext &tl, int type) {
    return tl.m_modifierManager->m_collisionDetectors[type];
}
static __forceinline void fireCacheDeactivated(const hknpModifierManager::ModifierEntries &list,
                                               const hknpCollisionFlags &combined,
                                               const hknpSimulationThreadContext &threadContext,
                                               const hknpModifierSharedData &sharedData,
                                               const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB,
                                               const hknpCollisionCache *cache) {
    int i = 0;
    do {
        const hknpModifierManager::ModifierEntry &entry = list.m_entries[i];
        if (entry.m_enablingFlags.anyIsSet(combined.get()))
            reinterpret_cast<CacheModifier *>(entry.m_modifier)
                ->m_methods->cacheDeactivated(entry.m_modifier, threadContext, sharedData, &cdBodyA, &cdBodyB,
                                              cache);
    } while (++i < list.m_numModifiers);
}
static __forceinline hknpCollisionCacheDestructReason::Enum
getDestructReason(const hknpBody &bodyA, const hknpBody &bodyB, unsigned apart) {
    hknpCollisionCacheDestructReason::Enum reason;
    if (apart)
        reason = hknpCollisionCacheDestructReason::AABBS_DONT_OVERLAP;
    else {
        reason = hknpCollisionCacheDestructReason::CACHE_DELETED_BY_USER;
        // Q14: Test for the invalid unsigned ID by incrementing it.
        if (bodyA.m_broadPhaseId + 1 == 0 || bodyB.m_broadPhaseId + 1 == 0)
            reason = hknpCollisionCacheDestructReason::BODY_IS_INVALID;
    }
    return reason;
}
static __forceinline bool advanceLinearTim(const hknpBody &bodyA, const hknpBody &bodyB,
                                           hknpCollisionCache *cache) {
    int step = bodyA.m_maxTimDistance + bodyB.m_maxTimDistance;
    int remaining = cache->m_linearTim - step;
    if (remaining > step) {
        cache->m_linearTim = hkUint16(remaining);
        return true;
    }
    return false;
}
static __forceinline hkMonitorStream *getMonitorStream() {
    return static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
}
static __forceinline hkBool memoryAvailable(const hkMonitorStream &stream) {
    return stream.m_end < stream.m_capacityMinus16;
}
// Q14: Keep selection, destruction reason, deactivation and linear timing in inline helpers.
// Read the second key first. Equal keys retire the first cache before processing the second.
static __forceinline bool selectCache(const hknpCollisionCache *first, const hknpCollisionCache *second,
                                      hkBool &takeSecond, hkBool32 &duplicate) {
    if (first) {
        if (second) {
            const hkUint64 secondKey = pairKey(second);
            const hkUint64 firstKey = pairKey(first);
            if (firstKey >= secondKey) {
                if (secondKey < firstKey)
                    takeSecond = true;
                else
                    duplicate = true;
            }
        }
    } else {
        if (!second)
            return false;
        takeSecond = true;
    }
    return true;
}
class hknpCollidePipeline {
  public:
    static void mergeAndCollide2Streams(
        const hknpSimulationThreadContext &threadContext, const hknpInternalCollideSharedData &sharedData,
        int currentLinkIndex, hknpCollisionCacheConsumer &cdCacheConsumer1,
        hknpCollisionCacheStream &childCdCacheStreamIn1, hknpCollisionCacheStream *childCdCacheStreamIn1OnPpu,
        hknpCollisionCacheConsumer *cdCacheConsumer2, hknpCollisionCacheStream *childCdCacheStreamIn2,
        hknpCollisionCacheStream *childCdCacheStreamIn2OnPpu, hknpCollisionCacheWriter &cdCacheWriter,
        hknpCollisionCacheWriter &childCdCacheWriter, hknpCollisionCacheWriter *inactiveCdCacheWriter,
        hknpCollisionCacheWriter *inactiveChildCdCacheWriter,
        hknpCollisionCacheWriter *crossGridCdCacheWriter,
        hknpCollisionCacheWriter *crossGridChildCdCacheWriter, hknpCdPairWriter &activePairWriter,
        hknpCsContactJacInjector *__restrict jacMovingInjector,
        hknpCsContactJacInjector *__restrict fixedJacInjector,
        hknpCsContactJacInjector *__restrict crossGridJacInjector,
        hknpCollideTimers *__restrict collideTimers);
};

// src: PC_PDB_2019 0x1418f23c0
void hknpCollidePipeline::mergeAndCollide2Streams(
    const hknpSimulationThreadContext &threadContext, const hknpInternalCollideSharedData &sharedData,
    int currentLinkIndex, hknpCollisionCacheConsumer &cdCacheConsumer1,
    hknpCollisionCacheStream &childCdCacheStreamIn1, hknpCollisionCacheStream *childCdCacheStreamIn1OnPpu,
    hknpCollisionCacheConsumer *cdCacheConsumer2, hknpCollisionCacheStream *childCdCacheStreamIn2,
    hknpCollisionCacheStream *childCdCacheStreamIn2OnPpu, hknpCollisionCacheWriter &cdCacheWriter,
    hknpCollisionCacheWriter &childCdCacheWriter, hknpCollisionCacheWriter *inactiveCdCacheWriter,
    hknpCollisionCacheWriter *inactiveChildCdCacheWriter, hknpCollisionCacheWriter *crossGridCdCacheWriter,
    hknpCollisionCacheWriter *crossGridChildCdCacheWriter, hknpCdPairWriter &activePairWriter,
    hknpCsContactJacInjector *__restrict jacMovingInjector,
    hknpCsContactJacInjector *__restrict fixedJacInjector,
    hknpCsContactJacInjector *__restrict crossGridJacInjector, hknpCollideTimers *__restrict collideTimers) {
    hkMonitorStream *monitor = getMonitorStream();
    collideTimers->clear(memoryAvailable(*monitor));
    hknpCollisionCacheConsumer emptyConsumer;
    if (!cdCacheConsumer2) {
        emptyConsumer.setEmpty();
        cdCacheConsumer2 = &emptyConsumer;
    }
    hknpJacobianConsumer jacConsumer(threadContext.m_jacobianAllocator, sharedData.m_lastFrameContactData);
    while (true) {
        const hknpCollisionCache *second = cdCacheConsumer2->access();
        const hknpCollisionCache *first = cdCacheConsumer1.access();
        // Q14: Initialize the 32-bit duplicate flag before selecting the consumer. Use hkBool for the stream choice.
        hkBool32 duplicate = false;
        hknpCollisionCacheConsumer *consumer = &cdCacheConsumer1;
        hknpCollisionCacheStream *children = &childCdCacheStreamIn1,
                                 *childrenOnPpu = childCdCacheStreamIn1OnPpu;
        unsigned rebuild = sharedData.m_enableRebuildCollisionCaches1;
        hkBool takeSecond = false;
        if (!selectCache(first, second, takeSecond, duplicate))
            break;
        if (takeSecond) {
            consumer = cdCacheConsumer2;
            first = second;
            children = childCdCacheStreamIn2;
            childrenOnPpu = childCdCacheStreamIn2OnPpu;
            rebuild = sharedData.m_enableRebuildCollisionCaches2;
        }
        // Q14: The reserved output cache is disjoint from both input streams.
        hknpCollisionCache *__restrict cache =
            static_cast<hknpCollisionCache *>(cdCacheWriter.reserveBytes(384));
        hkMath::prefetch128(hkAddByteOffset(cache, 128));
        hkMath::prefetch128(hkAddByteOffset(cache, 256));
        int quads = first->m_sizeDiv16;
        hkString::memCpy16NonEmpty(cache, first, quads);
        consumer->consumeAndAccessNext(quads * 16);
        const hknpBody *bodies = sharedData.m_bodies;
        const hknpMotion *motions = sharedData.m_motions;
        // Q14: Use restricted pointers for the two distinct input bodies, separate from the writable contact data.
        const hknpBody *__restrict bodyA = &getBody(bodies, cache->m_bodyA);
        const hknpBody *__restrict bodyB = &getBody(bodies, cache->m_bodyB);
        const hknpMotion &motionA = getMotion(motions, bodyA->m_motionId);
        const hknpMotion &motionB = getMotion(motions, bodyB->m_motionId);
        hkMath::prefetch128(&motionA);
        hkMath::prefetch128(&motionB);
        const hknpBodyQuality *qualityA = getQuality(threadContext, bodyA->m_qualityId);
        const hknpBodyQuality *qualityB = getQuality(threadContext, bodyB->m_qualityId);
        const hknpMaterial *materialA = getMaterial(threadContext, bodyA->m_materialId);
        const hknpMaterial *materialB = getMaterial(threadContext, bodyB->m_materialId);
        // Q14: Use typed masks. Form the union before the intersection, then select the injector and writers.
        const hknpCollisionFlags moving(2);
        const hknpCollisionFlags activeMask(8);
        const hknpCollisionFlags special(0x1400);
        const hknpCollisionFlags combined(bodyA->m_flags.get() | bodyB->m_flags.get());
        const hknpCollisionFlags common(bodyA->m_flags.get() & bodyB->m_flags.get());
        hknpCsContactJacInjector *injector = fixedJacInjector;
        hknpCollisionCacheWriter *writer = &cdCacheWriter, *childWriter = &childCdCacheWriter;
        hknpCdBody cdBodyA, cdBodyB;
        if (!(combined.anyIsSet(special.get()) | duplicate)) {
            if (common.anyIsSet(moving.get())) {
                injector = jacMovingInjector;
                hknpCollidePipeline_exportActivePair(&motionA, &motionB, activePairWriter);
            }
        } else {
            // Q14: Bind the second box first and test the pair in stream order.
            const hkAabb16 &boundsB = bodyB->m_aabb;
            const hkAabb16 &boundsA = bodyA->m_aabb;
            hkBool32 apart = disjoint(boundsA, boundsB);
            if (apart | (combined.get() & rebuild & 0x400) | duplicate) {
                hknpCollisionCacheDestructReason::Enum reason = getDestructReason(*bodyA, *bodyB, apart);
                setCacheBody(cdBodyA, *bodyA, qualityA, materialA);
                setCacheBody(cdBodyB, *bodyB, qualityB, materialB);
                hknpCollisionDetector *detector = getDetector(threadContext, cache->m_type);
                detector->destructCollisionCache(threadContext, sharedData, cache, children, childrenOnPpu,
                                                 &cdBodyA, &cdBodyB, reason);
                continue;
            }
            // Q14: Test the low byte of the selected activity mask. Export moving pairs before joining the grid check.
            hknpCollisionFlags active;
            if (common.anyIsSet(moving.get())) {
                active.setAll(common.get(activeMask.get()));
                if (hkUint8(active.get())) {
                    injector = jacMovingInjector;
                    hknpCollidePipeline_exportActivePair(&motionA, &motionB, activePairWriter);
                    goto activePair;
                }
            } else {
                active.setAll(combined.get(activeMask.get()));
            }
            if (!hkUint8(active.get())) {
                const hknpModifierManager::ModifierEntries &list =
                    threadContext.m_modifierManager->m_modifiersPerFunction[9];
                if (threadContext.m_modifierManager->isFunctionRegistered(9, combined)) {
                    setCacheBody(cdBodyA, *bodyA, qualityA, materialA);
                    setCacheBody(cdBodyB, *bodyB, qualityB, materialB);
                    fireCacheDeactivated(list, combined, threadContext, sharedData, cdBodyA, cdBodyB, cache);
                }
                hknpCollisionDetector *detector = getDetector(threadContext, cache->m_type);
                if (cache->m_type == hknpCollisionCacheType::GSK &&
                    static_cast<hknpGskCollisionCache *>(cache)->hasManifoldData())
                    clearJacobian(static_cast<hknpManifoldCollisionCache *>(cache));
                if (detector->m_hasChildren)
                    detector->moveChildCaches(threadContext, cache, children, childrenOnPpu,
                                              inactiveChildCdCacheWriter);
                inactiveCdCacheWriter->write16(cache);
                continue;
            }
        activePair:
            if (crossGridCdCacheWriter && getLinkIndex(motionA, motionB) != currentLinkIndex) {
                injector = crossGridJacInjector;
                hknpCollisionCache *cross =
                    static_cast<hknpCollisionCache *>(crossGridCdCacheWriter->reserveBytes(384));
                hkString::memCpy16NonEmpty(cross, cache, cache->m_sizeDiv16);
                // Q14: Switch both writers after copying the cross-grid cache.
                cache = cross;
                writer = crossGridCdCacheWriter;
                childWriter = crossGridChildCdCacheWriter;
            }
        }
        if (advanceLinearTim(*bodyA, *bodyB, cache)) {
            // Q14: Both the timing fast path and the detector path share one writer advance.
            goto commitCache;
        }
        // Q14: Capture both shapes, set identity fields for both bodies, then attach roots, motions and transforms.
        const hknpShape *shapeA = bodyA->m_shape;
        const hknpShape *shapeB = bodyB->m_shape;
        cdBodyA.m_body = bodyA;
        cdBodyA.m_quality = qualityA;
        cdBodyA.m_material = materialA;
        cdBodyA.m_shapeKey = ~0u;
        cdBodyB.m_body = bodyB;
        cdBodyB.m_quality = qualityB;
        cdBodyB.m_material = materialB;
        cdBodyB.m_shapeKey = ~0u;
        cdBodyA.m_rootShape = shapeA;
        cdBodyA.m_motion = &motionA;
        cdBodyA.m_transform = &bodyA->m_transform;
        cdBodyB.m_rootShape = shapeB;
        cdBodyB.m_motion = &motionB;
        cdBodyB.m_transform = &bodyB->m_transform;
        const hknpCollisionCacheType::Enum type = cache->m_type;
        if (type == hknpCollisionCacheType::GSK) {
            cdBodyA.m_leafShape = shapeA;
            cdBodyB.m_leafShape = shapeB;
            hknpGskCollisionCache *gsk = static_cast<hknpGskCollisionCache *>(cache);
            hknpConvexConvexCollisionDetector::collideConvexConvex(threadContext, sharedData, monitor,
                                                                   cdBodyA, cdBodyB, gsk, gsk, &jacConsumer,
                                                                   injector, collideTimers);
        } else {
            hknpCollisionDetector *detector = getDetector(threadContext, type);
            if (detector->m_hasChildren) {
                cdBodyB.m_leafShape = 0;
                cdBodyB.m_transform = 0;
                CacheRange childCdCacheOutputRange;
                setStartPoint(childCdCacheOutputRange, childWriter);
                detector->collideWithChildren(threadContext, sharedData, &cdBodyA, shapeA, &cdBodyB, shapeB,
                                              cache, children, childrenOnPpu, childWriter, &jacConsumer,
                                              injector, collideTimers);
                CacheRange &range = static_cast<hknpCompositeCollisionCache *>(cache)->m_childCacheRange;
                range = childCdCacheOutputRange;
                hkBlockStreamBase_Range_setEndPoint(&range, childWriter);
            } else {
                detector->collide(threadContext, sharedData, &cdBodyA, shapeA, &cdBodyB, shapeB, cache,
                                  injector);
            }
        }
    commitCache:
        writer->advance(cache->m_sizeDiv16 * 16);
    }
    collideTimers->exportTimers(monitor);
}
