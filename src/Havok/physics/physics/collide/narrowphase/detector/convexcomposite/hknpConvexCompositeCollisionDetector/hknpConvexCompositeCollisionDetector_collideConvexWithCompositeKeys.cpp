#define HKNP_COLLISION_CACHE_UNIONS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define g_vectorfConstants g_vectorfConstants_2
#include "hknpCollisionTypes.h"
#include "havok_base.h"
#include "types/hknpCollisionShapeKeyArrayCache.h"
#include "types/hknpConstraintSolver.h"
#include "types/hknpContactConstraintSolver.h"
#include "types/hknpCheckContactCacheTimers.h"
#include "types/hknpIdxRange.h"

// Local names in this reconstruction include QualityFlags, triangleVertices, setTriangleVertices,
// prepareTriangle, prepareShape, relativeTransform, skipLeafShape, destroyChildCache and the Inl suffixes.
// Short stream accessors, the collector flag names and descriptive local names are ours.
typedef hkUint32 hknpShapeKey;
typedef hkUint16 hknpShapeTag;

template <class T> class hkBlockStream {
public:
  class Writer;
};
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream__m_instance;
struct hknpShapeKeyPath {
  void reset() {
    m_key = 0xffffffff;
    m_size = 0;
  }
  hknpShapeKey m_key;
  int m_size;
};

struct hknpShapeCollector;
template <class T> struct hknpSparseCompactMap {
  hkUint32 m_secondaryKeyMask;
  hkUint32 m_sencondaryKeyBits;
  hkArray<hkUint16> m_primaryKeyToIndex;
  hkArray<T> m_valueAndSecondaryKeys;
  __forceinline hkUint32 lookup(hkUint32 key) const {
    if (m_secondaryKeyMask != 0xffffffff) {
      const hkUint32 secondary = key & m_secondaryKeyMask;
      const hkUint32 primary = key >> m_sencondaryKeyBits;
      hkUint32 first = m_primaryKeyToIndex[primary];
      hkUint32 last = m_primaryKeyToIndex[primary + 1];
      while (first < last) {
        const hkUint32 middle = (last + first) >> 1;
        const hkUint32 entry = m_valueAndSecondaryKeys[middle];
        // Q14: Mask each comparison directly to keep the second transform in operand order.
        if ((m_secondaryKeyMask & entry) > secondary)
          last = middle;
        else if ((m_secondaryKeyMask & entry) < secondary)
          first = middle + 1;
        else
          return entry >> m_sencondaryKeyBits;
      }
    }
    return 0xffffffff;
  }
};

// The shared shape stops before these virtuals. The nested argument types stand in for those on hknpShape.
struct hknpCompositeShape : hknpShape {
  struct SdfQuery;
  struct SdfContactPoint;
  struct GetShapeKeysConfig;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
  virtual int getSignedDistanceContacts(hknpCdBody const &, float, int,
                                        hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
  virtual int getLeafShapes(unsigned int const *, int, hknpShapeCollector *) const;
  __declspec(align(16)) hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
  hkUint32 m_shapeTagCodecInfo;
  __forceinline hkUint8 getEdgeWeldingInfo(hknpShapeKey key) const {
    // Q14: Narrow the shift count and return the low byte on the successful path.
    const hkUint32 value = m_edgeWeldingMap.lookup(key >> hkUint8(32 - m_numShapeKeyBits));
    if (value != 0xffffffff)
      return hkUint8(value);
    return 0;
  }
};

typedef hkFlags<hknpBodyQuality::FlagsEnum, hkUint32> QualityFlags;
static __forceinline hkVector4f *triangleVertices(hknpTriangleShape *shape) {
  return const_cast<hkcdVertex *>(shape->m_vertices.begin());
}
static __forceinline void setTriangleVertices(hknpTriangleShape *shape, const hkVector4f &a,
                                              const hkVector4f &b, const hkVector4f &c, const hkVector4f &d) {
  hkVector4f *vertices = triangleVertices(shape);
  hkVector4f *planes = const_cast<hkVector4f *>(shape->getPlanes());
  // Q14: Form both edges and the plane here, subtracting from B before C.
  hkVector4f ab = b;
  hkVector4f ac = c;
  ab.sub(a);
  ac.sub(a);
  hkVector4f plane;
  plane.setCross(ab, ac);
  const hkSimdFloat32 invLength = plane.lengthInverse<3>();
  plane.setPlaneConstant(a);
  plane.mul(invLength);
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

struct hknpShapeTagPathEntry {
  hknpShapeTag m_shapeTag;
  const hknpShape *m_parentShape;
  hknpShapeKey m_shapeKey;
  const hknpShape *m_shape;
};
template <class T, int N> struct hkFixedInplaceArray {
  T m_data[N];
  int m_size;
};

struct hknpShapeCollector {
  enum Flag {
    IS_IDENTITY = 1,
    TRANSFORM_CHANGED = 2,
    ROTATION_IDENTITY = 4,
    SCALE_IDENTITY = 8,
    TRIANGLES = 0x10
  };

  __forceinline hknpShapeCollector(hknpTriangleShape *triangleShapePrototype) {
    m_parentShapeKeyPath.reset();
    m_triangleShapePrototype = triangleShapePrototype;
    m_shapeTagPath.m_size = 0;
  }

  __forceinline void reset(const hkTransformf &transform, int numShapes) {
    m_shapeOut = 0;
    m_parentShape = 0;
    m_parentShapeKeyPath.reset();
    // Q14: Copy the transform by column so the two inverse products keep their operand order.
    m_transformOut.setColumn<0>(transform.getColumn<0>());
    m_transformOut.setColumn<1>(transform.getColumn<1>());
    m_transformOut.setColumn<2>(transform.getColumn<2>());
    m_transformOut.setColumn<3>(transform.getColumn<3>());
    m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
    m_shapeTagPath.m_size = 0;
    m_flags = SCALE_IDENTITY;
    if (transform.getRotation().isApproximatelyEqualSimd(hkRotationf::getIdentity(),
                                                         hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
      m_flags |= ROTATION_IDENTITY;
      if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(),
                                                 hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        m_flags |= IS_IDENTITY;
      }
    }
    for (int i = 0; i < numShapes; ++i) {
      m_shapeTags[i] = 0xffff;
    }
  }

  __forceinline void prepareTriangle(int index, int first) {
    hknpTriangleShape *triangle = m_triangleShapePrototype;
    const hkUint16 triangleFlags = m_trianglesFlags[index];
    setTriangleVertices(triangle, m_vertices[first], m_vertices[first + 1], m_vertices[first + 2],
                        m_vertices[first + 3]);
    triangle->m_flags.setAll(triangleFlags);
    triangle->m_convexRadius = m_convexRadius;
    triangle->m_userData = m_parentShape->m_userData;
    if (triangle->m_flags.noneIsSet(hknpShape::IS_QUAD_SHAPE)) {
      hkVector4f *vertices = triangleVertices(triangle);
      vertices[3] = vertices[0];
    }
    m_shapeOut = triangle;
  }

  __forceinline void prepareShape(int index) {
    if (m_flags & TRIANGLES) {
      prepareTriangle(index, index * 4);
      m_shapeTagOut = m_shapeTags[index];
    } else {
      m_shapeTagOut = m_shapeTags[0];
    }
  }

  hkTransformf m_transformOut;
  hkVector4f m_scaleOut;
  hkUint32 m_flags;
  const hknpShape *m_shapeOut;
  hknpShapeTag m_shapeTagOut;
  hknpTriangleShape *m_triangleShapePrototype;
  const hknpShape *m_parentShape;
  hknpShapeKeyPath m_parentShapeKeyPath;
  hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
  hkVector4f m_vertices[40];
  hknpShapeTag m_shapeTags[10];
  hkUint16 m_trianglesFlags[10];
  hkReal m_convexRadius;
  __declspec(align(16)) hkUint8 m_shapeBuffer[2048];
  int m_debugNumShapesStored;
};


struct hknpCsContactJacInjector;
class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpCsContactJacWriter;
class hknpSolverVelocity;

struct hknpSolverStep;


struct hknpQueryFilterData {
  __forceinline hknpQueryFilterData() {
    m_materialId = hknpMaterialId(0xffff);
    m_collisionFilterInfo = 0;
    m_userData = 0;
  }
  __forceinline void setFromBody(const hknpBody &body) {
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
  }
  hknpMaterialId m_materialId;
  hkPadSpu<hkUint32> m_collisionFilterInfo;
  hkPadSpu<hkUint64> m_userData;
};
namespace hknpCollisionQueryType {
// QUERY_TYPE_5 is our name for the narrow phase query.
enum Enum { QUERY_TYPE_5 = 5 };
} // namespace hknpCollisionQueryType
class hknpShapeTagCodec : public hkReferencedObject {
public:
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody *body,
                                         const hknpShape *rootShape,
                                         hknpQueryFilterData *filterDataOut) const;
  // The path overload calls this virtual function once per tag.
  virtual void decode(hknpShapeTag shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody *body,
                      const hknpShape *rootShape, const hknpShape *parentShape, hknpShapeKey shapeKey,
                      const hknpShape *shape, hknpQueryFilterData *decodedDataOut) const;
  __forceinline void decode(const hknpShapeTagPathEntry *shapeTagPath, int numShapeTagPathEntries,
                            hknpShapeTag finalTag, hknpCollisionQueryType::Enum queryType,
                            const hknpBody *body, const hknpShape *rootShape, const hknpShape *parentShape,
                            hknpShapeKey shapeKey, const hknpShape *shape,
                            hknpQueryFilterData *decodedDataOut) const {
    for (int i = 0; i < numShapeTagPathEntries; ++i) {
      const hknpShapeTagPathEntry &entry = shapeTagPath[i];
      decode(entry.m_shapeTag, queryType, body, rootShape, entry.m_parentShape, entry.m_shapeKey,
             entry.m_shape, decodedDataOut);
    }
    decode(finalTag, queryType, body, rootShape, parentShape, shapeKey, shape, decodedDataOut);
  }
};

class hknpInternalCollideSharedData : public hknpModifierSharedData {};

namespace hkBlockStreamBase {
class Writer {
protected:
  void *allocateAndAccessNewBlock();

public:
  Stream *m_blockStream;
  char *m_currentBlock;
  int m_currentByteLocation, m_currentBlockNumElems;
};

class Reader {
public:
  const Block *m_currentBlock;
  const char *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
};

class Consumer : public Reader {
protected:
  const void *freeAndAdvanceToNewBlock();
};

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
class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer {
public:
  __forceinline void advance(int size) {
    // Q14: Advance the byte offset before the element count.
    m_currentByteLocation += size;
    ++m_currentBlockNumElems;
  }
  __forceinline void *reserve(int size) {
    return m_currentByteLocation + size <= 4064
               ? (m_currentBlock + 32 + m_currentByteLocation)
               : allocateAndAccessNewBlock();
  }
};

class hknpCollisionCacheConsumer : public hkBlockStreamBase::Consumer {
public:
  hknpManifoldCollisionCache *access() {
    return reinterpret_cast<hknpManifoldCollisionCache *>(const_cast<char *>(m_currentByteLocation));
  }
  hknpManifoldCollisionCache *advance(int size) {
    // Q14: Compute the remaining count before the address of the next record.
    int left = m_numElementsToReadInThisBlock - 1;
    const char *next = hkAddByteOffsetConst(m_currentByteLocation, size);
    m_numElementsToReadInThisBlock = left;
    if (left > 0)
      m_currentByteLocation = next;
    else
      next = static_cast<const char *>(freeAndAdvanceToNewBlock());
    return reinterpret_cast<hknpManifoldCollisionCache *>(const_cast<char *>(next));
  }
};

struct hknpJacobianConsumer : hkBlockStreamBase::RandomAccessConsumer {};


struct hknpCvxCompositeKeysTimers : hknpCheckContactCacheTimers {
  hkMonitorStream::MultiTimerCommand m_getData, m_getLeafShapes, m_createNewCache;
  hknpCvxCvxCollideTimers m_cvxCvxTimers;
  hkMonitorStream::MultiTimerCommand m_CvxVsPlane, m_buildJac, m_weldingModifier, m_processModifiers;
};

// hknpCollision2DFastProcessUtil::collideWithInteriorTriangle has no declaration in the shared class.
extern int hknpCollision2DFastProcessUtil_collideWithInteriorTriangle(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData,
                         const hkTransformf &aTb, unsigned int delayProcessCallback,
                         const hknpCdBody &cdBodyA, const hknpCdBody &cdBodyB,
                         hknpGskCollisionCache *__restrict cache,
                         hknpGskCollisionCache *__restrict cacheOnPpu, hknpManifold *__restrict manifoldOut);

namespace {
class LeafShapeIterator {
public:
  __forceinline LeafShapeIterator(const hknpCompositeShape *compositeShape,
                                  hknpCollisionShapeKeyArrayCache *shapeKeyCache,
                                  hknpTriangleShape *triangleShapePrototype)
      : m_leafShapeCollector(triangleShapePrototype) {
    m_shapeKeyCache = shapeKeyCache;
    m_compositeShape = compositeShape;
    m_numShapesLeftInCollector = 0;
    if (shapeKeyCache) {
      m_nextKeyInShapeKeyCache = &shapeKeyCache->m_firstKey;
      m_numKeysLeftInShapeKeyCache = shapeKeyCache->m_numKeys;
    } else {
      m_nextKeyInShapeKeyCache = 0;
      m_numKeysLeftInShapeKeyCache = 0;
    }
  }

  __forceinline void relativeTransform(const hkTransformf &aToWorld, hkTransformf *__restrict aTb) {
    aTb->_setMulInverseMul(aToWorld, m_leafShapeCollector.m_transformOut);
  }

  // Drop the reused key and step past its leaf shape.
  __forceinline void skipLeafShape(hknpShapeKey key) {
    if (m_numKeysLeftInShapeKeyCache > 0 && *m_nextKeyInShapeKeyCache == key) {
      const hknpShapeKey *end = hkAddByteOffset(m_nextKeyInShapeKeyCache, m_numKeysLeftInShapeKeyCache * 4);
      hkString::memCpy4(m_nextKeyInShapeKeyCache, m_nextKeyInShapeKeyCache + 1,
                        int(end - (m_nextKeyInShapeKeyCache + 1)));
      --m_shapeKeyCache->m_numKeys;
      --m_numKeysLeftInShapeKeyCache;
      --m_numShapesLeftInCollector;
      ++m_triangleIndex;
    }
  }

  __forceinline void getNextLeafShapeInl(const hknpShapeKey *key, const hkTransformf &aToWorld,
                                         const hkTransformf &bToWorld, hkTransformf *__restrict aTb,
                                         unsigned *__restrict recalcATB) {
    if (m_numKeysLeftInShapeKeyCache > 0 && *key == *m_nextKeyInShapeKeyCache) {
      if (m_numShapesLeftInCollector <= 0) {
        m_leafShapeCollector.reset(bToWorld, 10);
        m_numShapesLeftInCollector = m_compositeShape->getLeafShapes(
            m_nextKeyInShapeKeyCache, m_numKeysLeftInShapeKeyCache, &m_leafShapeCollector);
        *recalcATB |= m_leafShapeCollector.m_flags & hknpShapeCollector::TRANSFORM_CHANGED;
        if (*recalcATB) {
          relativeTransform(aToWorld, aTb);
          *recalcATB &= ~1u;
        }
        m_triangleIndex = 0;
      }
      ++m_nextKeyInShapeKeyCache;
      --m_numKeysLeftInShapeKeyCache;
      --m_numShapesLeftInCollector;
      m_leafShapeCollector.prepareShape(m_triangleIndex++);
    } else {
      const unsigned savedFlags = m_leafShapeCollector.m_flags;
      m_leafShapeCollector.reset(bToWorld, 1);
      m_compositeShape->getLeafShapes(key, 1, &m_leafShapeCollector);
      m_leafShapeCollector.prepareShape(0);
      *recalcATB |= m_leafShapeCollector.m_flags & hknpShapeCollector::TRANSFORM_CHANGED;
      if (*recalcATB) {
        relativeTransform(aToWorld, aTb);
        *recalcATB &= ~1u;
      }
      if (m_shapeKeyCache && m_shapeKeyCache->m_numKeys < m_shapeKeyCache->m_capacity) {
        if (m_numKeysLeftInShapeKeyCache > 0) {
          hknpShapeKey *end = m_nextKeyInShapeKeyCache + m_numKeysLeftInShapeKeyCache;
          hknpShapeKey *src = end - 1;
          for (int i = 0; i < m_numKeysLeftInShapeKeyCache; ++i) {
            *end = *src;
            --src;
            --end;
          }
        }
        *m_nextKeyInShapeKeyCache++ = *key;
        ++m_shapeKeyCache->m_numKeys;
      }
      m_leafShapeCollector.m_flags = savedFlags;
    }
  }

  const hknpCompositeShape *m_compositeShape;
  hknpCollisionShapeKeyArrayCache *m_shapeKeyCache;
  hknpShapeKey *m_nextKeyInShapeKeyCache;
  int m_numKeysLeftInShapeKeyCache;
  hknpShapeCollector m_leafShapeCollector;
  int m_numShapesLeftInCollector;
  int m_triangleIndex;
};
} // namespace

// Free form of hknpModifierManager::getCombinedBodyRootFlags.
static __forceinline hknpCollisionFlags
getCombinedBodyRootFlags(const hknpModifierManager *manager, const hknpMaterial *materials,
                         const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB,
                         const hknpMotionProperties *motionProperties) {
  hknpCollisionFlags flags;
  flags.setAll(motionProperties[cdBodyA.m_motion->m_motionPropertiesId.value()].m_flags.get() |
               motionProperties[cdBodyB.m_motion->m_motionPropertiesId.value()].m_flags.get() |
               materials[cdBodyA.m_body->m_materialId.value()].m_flags.get() |
               materials[cdBodyB.m_body->m_materialId.value()].m_flags.get() | cdBodyA.m_body->m_flags.get() |
               cdBodyB.m_body->m_flags.get() | manager->m_globalBodyFlags.get());
  return flags;
}

// Q14: Keep the welding input in the inline method so its storage can be reused after the callback.
__forceinline void hknpModifierManager::fireWeldingModifier(const hknpSimulationThreadContext &tl,
                                                            const hknpModifierSharedData &sharedData,
                                                            QualityFlags flags, const hknpCdBody &cdBodyA,
                                                            hknpCdBody *cdBodyB, hknpManifold *manifolds,
                                                            int numManifolds) {
  hknpWeldingModifier *weld = 0;
  if (flags.anyIsSet(hknpBodyQuality::ENABLE_NEIGHBOR_WELDING))
    weld = m_neighborWeldingModifier;
  else if (flags.anyIsSet(hknpBodyQuality::ENABLE_MOTION_WELDING))
    weld = m_motionWeldingModifier;
  else if (flags.anyIsSet(hknpBodyQuality::ENABLE_TRIANGLE_WELDING))
    weld = m_triangleWeldingModifier;
  hknpWeldingModifier::WeldingInfo wInfo = {flags};
  weld->postMeshCollideCallback(tl, sharedData, wInfo, cdBodyA, *cdBodyB, manifolds, numManifolds);
}

// The file-local manifold flush, inlined into the key loop. The monitor-stream argument is unused.
static __forceinline void buildJacobiansForManifoldInl(
    const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, int delayProcessCallback,
    hknpManifold *manifolds, const int numManifolds, hkMonitorStream *mStream, const hknpCdBody &cdBodyA,
    hknpCdBody *__restrict cdBodyB, hknpJacobianConsumer *jacobianConsumer,
    hknpCsContactJacInjector *jacInjector, hknpCvxCompositeKeysTimers *collideTimers) {
  const hknpBodyQuality &qa = *cdBodyA.m_quality;
  const hknpBodyQuality &qb = *cdBodyB->m_quality;
  QualityFlags quality;
  if (qa.m_priority >= qb.m_priority)
    quality = qb.m_supportedFlags.get() & qa.m_requestedFlags.get();
  else
    quality = qb.m_requestedFlags.get() & qa.m_supportedFlags.get();

  if (delayProcessCallback) {
    hknpModifierManager *manager = tl.m_modifierManager;
    const hknpCollisionFlags flags =
        getCombinedBodyRootFlags(manager, tl.m_materials, cdBodyA, *cdBodyB, tl.m_motionProperties);

    if (quality.anyIsSet(hknpBodyQuality::ANY_WELDING)) {
      hkMultiTimerScopeHelper _multiTimerHelper75(&collideTimers->m_weldingModifier);
      manager->fireWeldingModifier(tl, sharedData, quality, cdBodyA, cdBodyB, manifolds, numManifolds);
    }

    if (tl.m_modifierManager->m_modifiersPerFunction[1].m_allEnablingFlags & flags.get()) {
      hkMultiTimerScopeHelper _multiTimerHelper83(&collideTimers->m_processModifiers);
      // Q14: Both loops enter on their first item. This path has manifolds and registered modifiers.
      int i = 0;
      do {
        cdBodyB->m_shapeKey = manifolds[i].m_shapeKeyB;
        cdBodyB->m_material = manifolds[i].m_materialB;
        const hknpModifierManager::ModifierEntries &list = tl.m_modifierManager->m_modifiersPerFunction[1];
        int j = 0;
        do {
          const hknpModifierManager::ModifierEntry &entry = list.m_entries[j];
          if (entry.m_enablingFlags.anyIsSet(flags.get()))
            entry.m_modifier->manifoldProcessCallback(tl, sharedData, cdBodyA, *cdBodyB, &manifolds[i]);
        } while (++j < list.m_numModifiers);
      } while (++i < numManifolds);
    }
  }

  {
    hkMultiTimerScopeHelper _multiTimerHelper111(&collideTimers->m_buildJac);

    const hknpSolverInfo &solverInfo = *sharedData.m_solverInfo;
    hknpContactConstraintSolver *solver =
        static_cast<hknpContactConstraintSolver *>(tl.m_modifierManager->m_constraintSolvers[0]);
    solver->initInjector(jacInjector, cdBodyA.m_motion, cdBodyA.m_body, cdBodyB->m_motion, cdBodyB->m_body);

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
      // Q14: Read the material directly and assign it before the key after any friction update.
      if (manifold.m_materialB == cdBodyB->m_material &&
          quality.anyIsSet(hknpBodyQuality::MERGE_FRICTION_JACOBIANS)) {
        unsigned remaining = numManifolds - i - 1;
        if (mergeCount != remaining) {
          mergeCount = remaining;
          solver->setMergeFriction(jacInjector, remaining);
        }
      }
      cdBodyB->m_material = manifold.m_materialB;
      cdBodyB->m_shapeKey = manifold.m_shapeKeyB;
      solver->injectJacobian(jacInjector, 1, &tl, solverInfo, cache, &manifold, cdBodyA, *cdBodyB);
    }
  }
}

// Our free-function form of hknpGskCollisionCache::setQuality.
static __forceinline void setQuality(hknpGskCollisionCache *dstCache, const hknpSolverInfo &solverInfo,
                                     const hknpBody &bodyA, const hknpBodyQuality *qualityA,
                                     const hknpMaterial &materialA, const hknpShape &shapeA,
                                     const hknpBody &bodyB, const hknpBodyQuality *qualityB,
                                     const hknpMaterial &materialB, const hknpShape &shapeB) {
  QualityFlags flags;
  hknpBodyQuality::combineBodyQualities(qualityA, qualityB, &flags);
  // Q14: Combine shape flags B first and material flags A first, with a bitwise test.
  if (((shapeB.m_flags.get() | shapeA.m_flags.get()) & hknpShape::USE_SINGLE_POINT_MANIFOLD) |
      ((materialA.m_flags.get() | materialB.m_flags.get()) & 0x200000))
    flags.orWith(hknpBodyQuality::FORCE_GSK_SINGLE_POINT_MANIFOLD);
  dstCache->m_qualityFlagsOrTriggerFlags.setAll(hkUint16(flags.get()));

  if (bodyA.m_flags.get() & bodyB.m_flags.get() & 0x800) {
    hkSimdFloat32 distanceA, distanceB, thresholdA, thresholdB;
    distanceA.setFromUint16(bodyA.m_maxContactDistance);
    distanceB.setFromUint16(bodyB.m_maxContactDistance);
    thresholdA.setFromHalf(materialA.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance);
    thresholdB.setFromHalf(materialB.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance);
    // Q14: Reuse the first threshold for the maximum and add distances B first.
    thresholdA.setMax(thresholdA, thresholdB);
    hkSimdFloat32 value = thresholdA * solverInfo.m_distanceToLinearTim + (distanceB + distanceA);
    value.storeSaturateUint16(&dstCache->m_linearTim);
  }
}

// Decode the child material before setting up its cache and welding flags.
static __forceinline void _createNewCvxCvxCollisionCache(const hknpSimulationThreadContext &tl,
                                                         const hknpInternalCollideSharedData &sharedData,
                                                         const hknpCdBody &cdBodyA, const hknpCdBody *cdBodyB,
                                                         const hknpCompositeShape *rootShapeB,
                                                         hknpShapeKey shapeKey,
                                                         const hknpShapeCollector &leafShapeCollector,
                                                         hknpGskCollisionCache *__restrict dstCache) {
  const hknpBody *bodyB = cdBodyB->m_body;
  hknpQueryFilterData decodedShapeTagDataB;
  decodedShapeTagDataB.setFromBody(*bodyB);
  tl.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::QUERY_TYPE_5, bodyB,
                                                cdBodyB->m_rootShape, &decodedShapeTagDataB);
  tl.m_shapeTagCodec->decode(
      leafShapeCollector.m_shapeTagPath.m_data, leafShapeCollector.m_shapeTagPath.m_size,
      leafShapeCollector.m_shapeTagOut, hknpCollisionQueryType::QUERY_TYPE_5, bodyB, cdBodyB->m_rootShape,
      leafShapeCollector.m_parentShape, shapeKey, leafShapeCollector.m_shapeOut, &decodedShapeTagDataB);

  hkString::memSet16(dstCache, &hkVector4f::getConstant<HK_QUADREAL_0>(), 2);
  dstCache->m_qualityFlagsOrTriggerFlags.clear();
  dstCache->m_linearTim = 0;
  // Q14: Clear both scratch bytes together. Separate stores change zero reuse in the modifier loop.
  dstCache->m_scratch.m_data16 = 0;
  dstCache->m_sizeDiv16 = 2;
  dstCache->m_type = hknpCollisionCacheType::GSK;
  hkcdGsk::Cache &simplex = dstCache->m_gskCache;
  for (int i = 0; i < 4; ++i)
    simplex.m_vertexIds[i] = 0;
  simplex.m_dimAb = 0x41;
  dstCache->m_propertyOffsets = 0;
  dstCache->m_bodyA = hknpBodyId(shapeKey);
  dstCache->m_shapeBmaterialId = decodedShapeTagDataB.m_materialId;
  if (rootShapeB->m_flags.anyIsSet(hknpShape::IS_COMPOSITE_SHAPE)) {
    dstCache->m_scratch.m_gsk.m_edgeWeldingInfo = rootShapeB->getEdgeWeldingInfo(shapeKey);
  }

  setQuality(dstCache, *sharedData.m_solverInfo, *cdBodyA.m_body, cdBodyA.m_quality, *cdBodyA.m_material,
             *cdBodyA.m_leafShape, *cdBodyB->m_body, cdBodyB->m_quality,
             tl.m_materials[decodedShapeTagDataB.m_materialId.value()], *leafShapeCollector.m_shapeOut);
}

static __forceinline void destroyChildCache(hknpManifoldCollisionCache *srcCache,
                                            const hknpSimulationThreadContext &tl,
                                            const hknpModifierSharedData &sharedData,
                                            const hknpCdBody &cdBodyA, const hknpCdBody &cdBodyB,
                                            hknpJacobianConsumer *jacobianConsumer) {
  if (srcCache->hasManifoldData()) {
    srcCache->fireManifoldDestroyed(tl, sharedData, cdBodyA, cdBodyB,
                                    hknpCollisionCacheDestructReason::AABBS_DONT_OVERLAP);
    if (srcCache->m_contactJacobianBlock)
      jacobianConsumer->consume(srcCache->m_contactJacobianBlock, srcCache->m_contactJacobianOffset);
  }
}

class hknpConvexCompositeCollisionDetector {
public:
  static void collideConvexWithCompositeKeys(
      const hknpSimulationThreadContext &tl, const hknpInternalCollideSharedData &sharedData,
      const hknpCdBody &cdBodyA, hknpCdBody *__restrict cdBodyB, const hknpShapeKey *keys, int keysStriding,
      int numKeys, hknpCollisionShapeKeyArrayCache *keysCache,
      hknpCollisionCacheConsumer *__restrict srcChildCacheConsumer,
      hknpCollisionCacheWriter *__restrict childCacheWriter, hknpManifold *__restrict manifoldBuffer,
      hknpJacobianConsumer *__restrict jacobianConsumer, hknpCsContactJacInjector *__restrict jacInjector,
      hkUint16 *__restrict minLinearTimOut, hkUint32 *__restrict pminAngularTimForContactCachingOut,
      hknpCvxCompositeKeysTimers *__restrict collideTimers);
};

// src: PC_PDB_2019 0x141783090
void hknpConvexCompositeCollisionDetector::collideConvexWithCompositeKeys(
    const hknpSimulationThreadContext &tl, const hknpInternalCollideSharedData &sharedData,
    const hknpCdBody &cdBodyA, hknpCdBody *__restrict cdBodyB, const hknpShapeKey *keys, int keysStriding,
    int numKeys, hknpCollisionShapeKeyArrayCache *keysCache,
    hknpCollisionCacheConsumer *__restrict srcChildCacheConsumer,
    hknpCollisionCacheWriter *__restrict childCacheWriter, hknpManifold *__restrict manifoldBuffer,
    hknpJacobianConsumer *__restrict jacobianConsumer, hknpCsContactJacInjector *__restrict jacInjector,
    hkUint16 *__restrict minLinearTimOut, hkUint32 *__restrict pminAngularTimForContactCachingOut,
    hknpCvxCompositeKeysTimers *__restrict collideTimers) {
  hkMonitorStream &mStream = *hkMonitorStream__m_instance.getData();
  const hknpCompositeShape *compositeShape = static_cast<const hknpCompositeShape *>(cdBodyB->m_rootShape);
  LeafShapeIterator leafShapeIterator(compositeShape, keysCache, tl.m_triangleShapePrototypes[1]);

  // Q14: Keep separate restricted pointers for the input stream and the output reservation.
  hknpManifoldCollisionCache *__restrict srcCache = srcChildCacheConsumer->access();
  hknpConvexConvexManifoldCollisionCache *__restrict dstCache =
      static_cast<hknpConvexConvexManifoldCollisionCache *>(childCacheWriter->reserve(384));
  hknpManifold *manifolds = manifoldBuffer;

  const int linearTim = cdBodyA.m_body->m_maxTimDistance + cdBodyB->m_body->m_maxTimDistance;
  const hknpBodyQuality &qualityB = *cdBodyB->m_quality;
  const hknpBodyQuality &qualityA = *cdBodyA.m_quality;
  unsigned quality;
  if (qualityA.m_priority >= qualityB.m_priority)
    quality = qualityB.m_supportedFlags.get() & qualityA.m_requestedFlags.get();
  else
    quality = qualityB.m_requestedFlags.get() & qualityA.m_supportedFlags.get();
  int numManifolds = 0;
  unsigned delayProcessCallback = quality & hknpBodyQuality::ANY_WELDING;
  if (quality & hknpBodyQuality::DROP_MANIFOLD_CACHE)
    delayProcessCallback = 0;
  int minAngularTim = *pminAngularTimForContactCachingOut;
  unsigned recalcATB = 1;
  hkTransformf aTb;

  while (numKeys) {
    bool isNewCache = true;
    hknpShapeKey shapeKey;
    int tim;
    if (!srcCache || srcCache->m_type != hknpCollisionCacheType::GSK)
      goto newChild;
    shapeKey = srcCache->m_bodyA.valueUnchecked();
    // Q14: Handle a matching key first to keep the cache copy ahead of destruction in the source.
    if (!keys || shapeKey == *keys) {
      const int quads = srcCache->m_sizeDiv16;
      hkString::memCpy16NonEmpty(dstCache, srcCache, quads);
      tim = srcCache->m_linearTim - linearTim;
      srcCache = srcChildCacheConsumer->advance(quads * 16);
      hkMath::prefetch128(hkAddByteOffsetConst(srcCache, 256));
    } else {
      if (shapeKey >= *keys)
        goto newChild;
      cdBodyB->m_shapeKey = shapeKey;
      destroyChildCache(srcCache, tl, sharedData, cdBodyA, *cdBodyB, jacobianConsumer);
      srcCache = srcChildCacheConsumer->advance(srcCache->m_sizeDiv16 * 16);
      continue;
    }
    // Q14: Both labels precede the timer constructor in its scope. Only a new child reads the key here.
    // An expired child keeps the key from its cache. Both paths time the leaf lookup.
    if (tim <= linearTim) {
      {
        isNewCache = false;
        goto collideChild;
newChild:
        shapeKey = *keys;
collideChild:
        hkMultiTimerScopeHelper _multiTimerHelper610(&collideTimers->m_getLeafShapes);
        leafShapeIterator.getNextLeafShapeInl(&shapeKey, *cdBodyA.m_transform, cdBodyB->m_body->m_transform,
                                              &aTb, &recalcATB);
      }

      if (isNewCache) {
        hkMultiTimerScopeHelper _multiTimerHelper617(&collideTimers->m_createNewCache);
        _createNewCvxCvxCollisionCache(tl, sharedData, cdBodyA, cdBodyB, compositeShape, shapeKey,
                                       leafShapeIterator.m_leafShapeCollector, dstCache);
      }

      cdBodyB->m_shapeKey = shapeKey;
      cdBodyB->m_transform = &leafShapeIterator.m_leafShapeCollector.m_transformOut;
      cdBodyB->m_leafShape = leafShapeIterator.m_leafShapeCollector.m_shapeOut;
      cdBodyB->m_material = &tl.m_materials[dstCache->m_shapeBmaterialId.value()];

      int numNewManifolds;
      if (dstCache->m_qualityFlagsOrTriggerFlags.anyIsSet(
              hknpBodyQuality::ALLOW_INTERIOR_TRIANGLE_COLLISIONS) &&
          cdBodyA.m_leafShape->m_flags.anyIsSet(hknpShape::SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES) &&
          cdBodyB->m_leafShape->m_flags.anyIsSet(hknpShape::IS_INTERIOR_TRIANGLE)) {
        hkMultiTimerScopeHelper _multiTimerHelper652(&collideTimers->m_CvxVsPlane);
        numNewManifolds = hknpCollision2DFastProcessUtil_collideWithInteriorTriangle(tl, sharedData, aTb, delayProcessCallback, cdBodyA, *cdBodyB,
                                        dstCache, dstCache, manifoldBuffer);
      } else {
        hkMultiTimerScopeHelper _multiTimerHelper667(&collideTimers->m_cvxCvxTimers.m_CvxCvx);
        numNewManifolds = hknpCollision2DFastProcessUtil::collide(
            tl, &collideTimers->m_cvxCvxTimers, sharedData, aTb, delayProcessCallback, cdBodyA, *cdBodyB,
            dstCache, dstCache, manifoldBuffer);
      }
      numManifolds += numNewManifolds;
      manifoldBuffer += numNewManifolds;

      if (dstCache->m_sizeDiv16 > 2) {
        minAngularTim = hkMath::min2(
            minAngularTim,
            hkMath::min2<int>(dstCache->m_scratch2.m_cvxCvx.m_contactCacheMaxAngTim, dstCache->m_angularTim));
      } else {
        *minLinearTimOut = hkMath::min2(dstCache->m_linearTim, *minLinearTimOut);
      }
    } else {
      // Q14: Test the cache size again after updating the minimum.
      if (dstCache->m_sizeDiv16 <= 2)
        *minLinearTimOut = hkMath::min2(hkUint16(tim), *minLinearTimOut);
      if (dstCache->m_sizeDiv16 > 2) {
        dstCache->m_contactJacobianBlock = 0;
        dstCache->m_contactJacobianOffset = 0;
      }
      leafShapeIterator.skipLeafShape(shapeKey);
      dstCache->m_linearTim = hkUint16(tim);
    }

    if (numManifolds >= 127 || (numKeys == 1 && numManifolds > 0)) {
      cdBodyB->m_leafShape = 0;
      cdBodyB->m_material = manifolds[0].m_materialB;
      buildJacobiansForManifoldInl(tl, sharedData, delayProcessCallback, manifolds, numManifolds, &mStream,
                                   cdBodyA, cdBodyB, jacobianConsumer, jacInjector, collideTimers);
      manifoldBuffer = manifolds;
      numManifolds = 0;
    }

    childCacheWriter->advance(dstCache->m_sizeDiv16 * 16);
    dstCache = static_cast<hknpConvexConvexManifoldCollisionCache *>(childCacheWriter->reserve(384));
    keys = hkAddByteOffsetConst(keys, keysStriding);
    --numKeys;
  }

  *pminAngularTimForContactCachingOut = minAngularTim;

  while (srcCache && srcCache->m_type == hknpCollisionCacheType::GSK) {
    cdBodyB->m_shapeKey = srcCache->m_bodyA.valueUnchecked();
    destroyChildCache(srcCache, tl, sharedData, cdBodyA, *cdBodyB, jacobianConsumer);
    srcCache = srcChildCacheConsumer->advance(srcCache->m_sizeDiv16 * 16);
  }
}
