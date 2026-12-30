#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
#include "hknpCollisionTypes.h"
#include "havok_base.h"
#include "types/hknpShapeTagCodec.h"
#include "types/hknpIdxRange.h"
#include "types/hknpConstraintSolver.h"
#include "types/hknpContactConstraintSolver.h"

// src: PC_PDB_2019. Local declarations cover the types missing from the shared headers.
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
    explicit hknpQueryFilterData(const hknpBody &body)
        : m_materialId(body.m_materialId), m_collisionFilterInfo(body.m_collisionFilterInfo),
          m_userData(body.m_userData) {}
};
struct hknpCollisionQueryType {
    enum Enum : int;
};
// Our names for the child cache helpers are copyTo and init. ChildCache is our short name.
struct hknpSignedDistanceFieldChildCollisionCache : hknpManifoldCollisionCache {
    hkUint16 m_vertexIds[4], m_shapeTag;

    __forceinline void copyTo(hknpSignedDistanceFieldChildCollisionCache *__restrict dst) {
        // Q14: Advance the source one quad at a time and keep a fixed byte distance to the separate output stream.
        const hkLong delta = hkGetByteOffset(this, dst);
        hkQuadFloat32 *src = reinterpret_cast<hkQuadFloat32 *>(this);
        int count = m_sizeDiv16;
        do {
            *hkAddByteOffset(src, delta) = *src;
            ++src;
        } while (--count > 0);
    }
    __forceinline void init(hkUint16 shapeTag) {
        // Q14: Copy both halves of the cleared header into the GSK area before setting the fields.
        hkString::memClear16(this, 1);
        const hkUint64 *header = reinterpret_cast<const hkUint64 *>(this);
        hkUint64 *gsk = reinterpret_cast<hkUint64 *>(&m_gskCache);
        gsk[0] = header[0];
        gsk[1] = header[1];
        m_type = hknpCollisionCacheType::GSK;
        m_sizeDiv16 = 2;
        m_scratch[0] = m_scratch[1] = 0;
        // Q14: Clear the timing, quality and vertex fields in two words. Clear the property offsets in both stages.
        hkString::memSet4(&m_linearTim, 0, 2);
        m_gskCache.m_dimAb = 0x41;
        hkString::memSet4(&m_propertyOffsets, 0, 1);
        hkString::memClear16(&m_manifoldSolverInfo, 8);
        m_propertyOffsets = 0;
        m_maxImpulse.setMax();
        m_fractionOfClippedImpulseToApply = 255;
        m_shapeTag = shapeTag;
        // Q14: Get the modifier size before publishing the header size, then set the count just before the clear.
        int start = sizeof(*this) + getModifierPropertiesSize();
        m_sizeDiv16 = sizeof(*this) >> 4;
        m_scratch[1] = m_sizeDiv16;
        m_numContactPoints = 1;
        hkString::memClear16(reinterpret_cast<char *>(this) + start, getSolverPropertiesSize() >> 4);
        unsigned bytes = getSolverPropertiesBufferOffset() + getSolverPropertiesSize();
        m_sizeDiv16 = hkUint8(bytes >> 4);
    }
};
typedef hknpSignedDistanceFieldChildCollisionCache ChildCache;
// src: PC_PDB_2019. SdfContactPoint stands for hknpShape::SdfContactPoint.
struct SdfContactPoint {
    hkVector4f m_position, m_normal;
    float m_distance;
    hkUint16 m_vertexId;
    unsigned m_queryShapeKey, m_shapeKey;
    hkUint16 m_shapeTag;
};

namespace hkBlockStreamBase {
struct Block {
    unsigned m_numElementsAndBytesUsed;
    int m_blockIndexInStream;
    Block *m_next;
    hkBlockStreamAllocator *m_allocator;
    Stream *m_blockStream;
    unsigned char m_data[4064];
};

class Reader {
  protected:
    const Block *m_currentBlock;
    const char *m_currentByteLocation;
    int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
    const void *advanceToNewBlock();
    __forceinline const void *advanceAndAccessNext(int bytes) {
        // Q14: Return the new byte cursor directly on both paths.
        const char *next;
        if (--m_numElementsToReadInThisBlock > 0) {
            next = m_currentByteLocation + bytes;
            m_currentByteLocation = next;
        } else {
            next = static_cast<const char *>(advanceToNewBlock());
        }
        return next;
    }
};
class Consumer : public Reader {
  protected:
    Stream *m_blockStream;
    int m_numElementsToFreeInThisBlock;
    hkThreadLocalBlockStreamAllocator *m_allocator;
    const void *freeAndAdvanceToNewBlock();
    __forceinline const void *consumeAndAccessNext(int bytes) {
        int remaining = m_numElementsToReadInThisBlock - 1;
        const char *next = hkAddByteOffsetConst(m_currentByteLocation, bytes);
        m_numElementsToReadInThisBlock = remaining;
        if (remaining > 0)
            m_currentByteLocation = next;
        else
            next = static_cast<const char *>(freeAndAdvanceToNewBlock());
        return next;
    }
};
class Writer {
  protected:
    Stream *m_blockStream;
    Block *m_currentBlock;
    int m_currentByteLocation, m_currentBlockNumElems;
    hkThreadLocalBlockStreamAllocator *m_tlAllocator;
    hkBool m_finalized;
    int m_accessSize;
    void *allocateAndAccessNewBlock();
    __forceinline void *reserveBytes(int bytes) {
        if (m_currentByteLocation + bytes <= 4064)
            return m_currentBlock->m_data + m_currentByteLocation;
        return allocateAndAccessNewBlock();
    }

  public:
    __forceinline void advance(int bytes) {
        m_currentByteLocation += bytes;
        ++m_currentBlockNumElems;
    }
};
}

template <> class hkBlockStream<SdfContactPoint> : public hkBlockStreamBase::Stream {
  public:
    class Reader : public hkBlockStreamBase::Reader {
      public:
        __forceinline const SdfContactPoint *access() const {
            return reinterpret_cast<const SdfContactPoint *>(m_currentByteLocation);
        }
        __forceinline const SdfContactPoint *advance() {
            return static_cast<const SdfContactPoint *>(advanceAndAccessNext(sizeof(SdfContactPoint)));
        }
    };
};
typedef hkBlockStream<SdfContactPoint>::Reader ContactReader;

template <> class hkBlockStream<hknpCollisionCache> : public hkBlockStreamBase::Stream {
  public:
    class Consumer : public hkBlockStreamBase::Consumer {
      public:
        __forceinline hknpCollisionCache *access() const {
            return reinterpret_cast<hknpCollisionCache *>(const_cast<char *>(m_currentByteLocation));
        }
        __forceinline hknpCollisionCache *consume(int bytes) {
            return static_cast<hknpCollisionCache *>(const_cast<void *>(consumeAndAccessNext(bytes)));
        }
    };
    class Writer : public hkBlockStreamBase::Writer {
      public:
        __forceinline hknpCollisionCache *reserve(int bytes) {
            return static_cast<hknpCollisionCache *>(reserveBytes(bytes));
        }
    };
};
// Our advance and reserve wrappers work in units of one child cache.
class hknpCollisionCacheConsumer : public hkBlockStream<hknpCollisionCache>::Consumer {
  public:
    __forceinline ChildCache *access() const { return static_cast<ChildCache *>(Consumer::access()); }
    __forceinline ChildCache *advance(int bytes) { return static_cast<ChildCache *>(consume(bytes)); }
};
class hknpCollisionCacheWriter : public hkBlockStream<hknpCollisionCache>::Writer {
  public:
    __forceinline ChildCache *reserve() { return static_cast<ChildCache *>(Writer::reserve(208)); }
};
class hknpCollisionFilter : public hkReferencedObject {
  public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody *m_body;
        const hknpShape *m_rootShape, *m_parentShape;
        unsigned m_shapeKey;
        const hknpShape *m_shape;
    };
    virtual int filterBodyPairs(const hknpWorld &, struct hknpBodyIdPair *, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput &,
                                    const FilterInput &) const;
};
// Solver declarations follow the sibling manifold builder.
class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpCsContactJacWriter;
class hknpSolverVelocity;
struct hknpSolverStep;

// decodeTag is our name for the shared tag and material update.
static __forceinline void decodeTag(const hknpSimulationThreadContext &tl, hknpCdBody *body, hkUint16 tag,
                                    const hknpShape *shape, hknpQueryFilterData &data) {
    tl.m_shapeTagCodec->overrideInitialFilterData(static_cast<hknpCollisionQueryType::Enum>(5), body->m_body,
                                                  shape, &data);
    tl.m_shapeTagCodec->decode(tag, static_cast<hknpCollisionQueryType::Enum>(5), body->m_body, body->m_rootShape,
                               shape, body->m_shapeKey, 0, &data);
    body->m_material = &tl.m_materials[data.m_materialId.m_value];
}
struct hknpCachedVertexReader {
    ChildCache *m_currentCache;
    hkBool m_cacheWasCopied;
    int m_nextVertexIndex;
    hknpCollisionCacheConsumer *m_srcChildCacheConsumer;
    // Our consume helper handles one entry of consumeRemaining.
    __forceinline void consume(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData,
                               hknpCdBody *__restrict cdBodyA, hknpCdBody *__restrict cdBodyB,
                               hkUint16 shapeTagB) {
        if (!m_cacheWasCopied) {
            const hknpShape *shape = cdBodyB->m_rootShape;
            hknpQueryFilterData decodedShapeTagDataB(*cdBodyB->m_body);
            decodeTag(tl, cdBodyB, shapeTagB, shape, decodedShapeTagDataB);
            m_currentCache->fireManifoldDestroyed(tl, sharedData, *cdBodyA, *cdBodyB,
                                                  hknpCollisionCacheDestructReason::SHAPE_TAG_CHANGED);
        }
        m_cacheWasCopied = false;
        m_currentCache = m_srcChildCacheConsumer->advance(m_currentCache->m_sizeDiv16 * 16);
        m_nextVertexIndex = 0;
    }
    __forceinline void readContactPointCache(const hknpSimulationThreadContext &tl,
                                             const hknpModifierSharedData &sharedData,
                                             hknpCdBody *__restrict cdBodyA, hknpCdBody *__restrict cdBodyB,
                                             hkUint16 vertexId, hkUint16 shapeTagB,
                                             hkSimdFloat32 &lastFrameImpulseOut, hkSimdFloat32 &distanceOffsetOut,
                                             hkSimdFloat32 &prevFrameRhsOut) {
        // Q14: Scan with a local index and cache pointer. Read the vertex ID through the reader itself.
        int index = m_nextVertexIndex;
        hknpSignedDistanceFieldChildCollisionCache *cache = m_currentCache;
        while (cache) {
            if (index >= cache->m_numContactPoints) {
                if (!m_cacheWasCopied) {
                    const hknpShape *shape = cdBodyB->m_rootShape;
                    hknpQueryFilterData decodedShapeTagDataB(*cdBodyB->m_body);
                    decodeTag(tl, cdBodyB, shapeTagB, shape, decodedShapeTagDataB);
                    cache->fireManifoldDestroyed(tl, sharedData, *cdBodyA, *cdBodyB,
                                                 hknpCollisionCacheDestructReason::SHAPE_TAG_CHANGED);
                }
                m_cacheWasCopied = false;
                // Q14: Update both pointers together and reset the saved index from the local.
                cache = m_currentCache = m_srcChildCacheConsumer->advance(m_currentCache->m_sizeDiv16 * 16);
                index = 0;
                m_nextVertexIndex = index;
            } else {
                const int cachedId = m_currentCache->m_vertexIds[index];
                if (vertexId < cachedId)
                    break;
                if (vertexId == cachedId) {
                    // Q14: Load each scalar directly into its SIMD output.
                    lastFrameImpulseOut.load<1>(cache->getImpulsesApplied() + index);
                    distanceOffsetOut.load<1>(cache->getDistanceOffsets() + index);
                    prevFrameRhsOut.load<1>(cache->getPreviousFrameRhs() + index);
                    m_nextVertexIndex = index + 1;
                    return;
                }
                ++index;
            }
        }
        lastFrameImpulseOut.setZero();
        distanceOffsetOut.setZero();
        prevFrameRhsOut.setZero();
    }
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable;

// ContactReader and the descriptive names of register locals are ours.
// src: PC_PDB_2019 0x141787750
void buildSdfJacobians(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData,
                       hknpCdBody *__restrict cdBodyA, hknpCdBody *__restrict cdBodyB,
                       ContactReader *contactReader, hknpCollisionCacheConsumer *srcChildCdCacheConsumer,
                       hknpCollisionCacheWriter *__restrict childCdCacheWriter,
                       hknpCsContactJacInjector *jacInjector) {
    // Q14: Initialize the reader before fetching the contact. The writer has its own output stream.
    hknpCachedVertexReader reader = {srcChildCdCacheConsumer->access(), false, 0, srcChildCdCacheConsumer};
    const SdfContactPoint *contact = contactReader->access();
    if (!contact) {
        while (reader.m_currentCache)
            reader.consume(tl, sharedData, cdBodyA, cdBodyB, 0xffff);
        return;
    }
    // Q14: Declare the previous tag first.
    hkUint16 previousTag = 0xffff, shapeTagB = 0xffff;
    unsigned keyA = ~0u, keyB = ~0u;
    hkVector4f normal;
    normal.setZero();
    int numPoints = 0;
    ChildCache *cache = 0;
    int isNew = 0;
    bool disabled = false;
    bool startManifold = false;
    hknpManifold manifold;
    hknpContactConstraintSolver *solver =
        static_cast<hknpContactConstraintSolver *>(tl.m_modifierManager->m_constraintSolvers[0]);
    solver->initInjector(jacInjector, cdBodyA->m_motion, cdBodyA->m_body, cdBodyB->m_motion, cdBodyB->m_body);
    // Q14: Declare the three SIMD values in reverse output order.
    hkSimdFloat32 prevFrameRhs, distanceOffset, lastFrameImpulse;
    for (;; contact = contactReader->advance()) {
        if (!contact) {
            if (!numPoints)
                break;
        } else {
            shapeTagB = contact->m_shapeTag;
            hkUint16 vertexId = contact->m_vertexId;
            keyA = contact->m_queryShapeKey;
            // Q14: Narrow the shape key shift to one byte.
            keyB = hknpShapeKeyPath_usedBitsMaskTable |
                   (((contact->m_shapeKey + 1) << (hkUint8(32 - cdBodyB->m_rootShape->m_numShapeKeyBits))) - 1);
            cdBodyA->m_shapeKey = keyA;
            cdBodyB->m_shapeKey = keyB;
            reader.readContactPointCache(tl, sharedData, cdBodyA, cdBodyB, vertexId, shapeTagB, lastFrameImpulse,
                                         distanceOffset, prevFrameRhs);
            if (shapeTagB != previousTag) {
                const hknpShape *shape = cdBodyB->m_rootShape;
                hknpQueryFilterData decodedShapeTagDataB(*cdBodyB->m_body);
                tl.m_shapeTagCodec->overrideInitialFilterData(static_cast<hknpCollisionQueryType::Enum>(5),
                                                              cdBodyB->m_body, shape, &decodedShapeTagDataB);
                tl.m_shapeTagCodec->decode(shapeTagB, static_cast<hknpCollisionQueryType::Enum>(5),
                                           cdBodyB->m_body, cdBodyB->m_rootShape, shape, keyB, 0,
                                           &decodedShapeTagDataB);
                cdBodyB->m_material = &tl.m_materials[decodedShapeTagDataB.m_materialId.m_value];
                previousTag = shapeTagB;
                // Q14: Refer to the manager's smart pointer and fill the inputs field by field through the material ID values.
                const hkRefPtr<hknpCollisionFilter> &filter = tl.m_modifierManager->m_collisionFilter;
                if (filter) {
                    disabled = false;
                    hknpCollisionFilter::FilterInput shapeFilterInputA;
                    shapeFilterInputA.m_filterData.m_materialId.m_value = cdBodyA->m_body->m_materialId.m_value;
                    shapeFilterInputA.m_filterData.m_collisionFilterInfo = cdBodyA->m_body->m_collisionFilterInfo;
                    shapeFilterInputA.m_filterData.m_userData = cdBodyA->m_body->m_userData;
                    shapeFilterInputA.m_body = cdBodyA->m_body;
                    shapeFilterInputA.m_rootShape = cdBodyA->m_rootShape;
                    shapeFilterInputA.m_parentShape = 0;
                    shapeFilterInputA.m_shapeKey = cdBodyA->m_shapeKey;
                    shapeFilterInputA.m_shape = 0;
                    hknpCollisionFilter::FilterInput shapeFilterInputB;
                    shapeFilterInputB.m_filterData.m_materialId.m_value =
                        decodedShapeTagDataB.m_materialId.m_value;
                    shapeFilterInputB.m_filterData.m_collisionFilterInfo =
                        decodedShapeTagDataB.m_collisionFilterInfo;
                    shapeFilterInputB.m_filterData.m_userData = decodedShapeTagDataB.m_userData;
                    shapeFilterInputB.m_body = cdBodyB->m_body;
                    shapeFilterInputB.m_rootShape = cdBodyB->m_rootShape;
                    shapeFilterInputB.m_parentShape = shape;
                    shapeFilterInputB.m_shapeKey = keyB;
                    shapeFilterInputB.m_shape = 0;
                    if (!filter->isCollisionEnabled(static_cast<hknpCollisionQueryType::Enum>(5), true,
                                                    shapeFilterInputA, shapeFilterInputB))
                        disabled = true;
                }
            }
            if (disabled) {
                continue;
            }
            startManifold = false;
            if (!numPoints)
                startManifold = true;
            else if (numPoints >= 4 || cache->m_shapeTag != shapeTagB || manifold.m_shapeKeyA != keyA ||
                     manifold.m_shapeKeyB != keyB ||
                     contact->m_normal.dot<3>(normal).isLess(
                         hkSimdFloat32::fromFloat(0.95f) *
                         hkSimdFloat32::getConstant(static_cast<hkVectorConstant>(HK_QUADREAL_0 + numPoints))))
                startManifold = true;
        }
        if (!contact || (startManifold && numPoints)) {
            cache->m_numContactPoints = hkUint8(numPoints);
            manifold.m_collisionCache = cache;
            manifold.m_collisionCacheInMainMemory = cache;
            manifold.m_isNewManifold = manifold.m_isNewSurface = hkUint8(isNew);
            normal.normalize<3>();
            manifold.m_normal._setRotatedDir(cdBodyB->m_body->m_transform.getRotation(), normal);
            // Q14: Set the iteration flag first and load the distances before resetting the mass factors and keys.
            manifold.m_useIncreasedIterations = (cache->m_qualityFlagsOrTriggerFlags.get() >> 6) & 1;
            manifold.m_manifoldType = hknpManifoldBase::TYPE_NORMAL;
            manifold.m_numPoints = numPoints;
            manifold.m_materialB = cdBodyB->m_material;
            for (int i = numPoints; i < 4; ++i) {
                hkVector4f position = manifold.m_positions[0];
                float distance = manifold.m_distances[0];
                manifold.m_distances[i] = distance;
                manifold.m_positions[i] = position;
            }
            hkVector4f distances;
            distances.load<4>(manifold.m_distances);
            manifold.m_invInertiaAndMassFactorA = hkVector4f::getConstant<HK_QUADREAL_1>();
            manifold.m_invInertiaAndMassFactorB = hkVector4f::getConstant<HK_QUADREAL_1>();
            cdBodyA->m_shapeKey = manifold.m_shapeKeyA;
            cdBodyB->m_shapeKey = manifold.m_shapeKeyB;
            manifold.m_comAOffset.setZero();
            manifold.m_comBOffset.setZero();
            manifold.m_minimumDistance = distances.horizontalMin<4>().getReal();
            // Q14: Keep the flag wrapper and refresh it after each modifier loop that ran.
            hknpCollisionFlags flags = cache->m_collisionFlags;
            if (isNew) {
                const hknpModifierManager *manager = tl.m_modifierManager;
                if (manager->m_modifiersPerFunction[0].m_allEnablingFlags & flags.get()) {
                    hknpModifier::ManifoldCreatedCallbackInput callbackInput = {cache, cache, &manifold};
                    int i = 0;
                    do {
                        const hknpModifierManager::ModifierEntry &entry =
                            manager->m_modifiersPerFunction[0].m_entries[i];
                        if (entry.m_enablingFlags.get() & flags.get())
                            entry.m_modifier->manifoldCreatedCallback(tl, sharedData, *cdBodyA, *cdBodyB,
                                                                      &callbackInput);
                    } while (++i < manager->m_modifiersPerFunction[0].m_numModifiers);
                    flags = cache->m_collisionFlags;
                }
            }
            const hknpModifierManager *manager = tl.m_modifierManager;
            if (manager->m_modifiersPerFunction[1].m_allEnablingFlags & flags.get()) {
                int i = 0;
                do {
                    const hknpModifierManager::ModifierEntry &entry =
                        manager->m_modifiersPerFunction[1].m_entries[i];
                    if (entry.m_enablingFlags.get() & flags.get())
                        entry.m_modifier->manifoldProcessCallback(tl, sharedData, *cdBodyA, *cdBodyB, &manifold);
                } while (++i < manager->m_modifiersPerFunction[1].m_numModifiers);
                flags = cache->m_collisionFlags;
            }
            if (!(flags.get() & 512))
                solver->injectJacobian(jacInjector, 1, &tl, *sharedData.m_solverInfo, cache, &manifold, *cdBodyA,
                                       *cdBodyB);
            else {
                cache->m_contactJacobianBlock = 0;
                cache->m_contactJacobianOffset = 0;
            }
            numPoints = 0;
            normal.setZero();
            cdBodyB->m_shapeKey = keyB;
            cdBodyA->m_shapeKey = keyA;
            if (!contact) {
                childCdCacheWriter->advance(cache->m_sizeDiv16 * 16);
                while (reader.m_currentCache)
                    reader.consume(tl, sharedData, cdBodyA, cdBodyB, shapeTagB);
                break;
            }
        }
        if (startManifold) {
            manifold.m_shapeKeyA = keyA;
            manifold.m_shapeKeyB = keyB;
            if (cache)
                childCdCacheWriter->advance(cache->m_sizeDiv16 * 16);
            cache = childCdCacheWriter->reserve();
            if (reader.m_currentCache && !reader.m_cacheWasCopied &&
                reader.m_currentCache->m_shapeTag == shapeTagB) {
                reader.m_currentCache->copyTo(cache);
                reader.m_cacheWasCopied = true;
                isNew = 0;
            } else {
                cache->init(shapeTagB);
                cache->setFrictionAndRestitution(*cdBodyA->m_material, *cdBodyB->m_material);
                cache->m_collisionFlags.setAll(cdBodyA->m_body->m_flags.get() | cdBodyB->m_body->m_flags.get() |
                                               cdBodyB->m_material->m_flags.get() |
                                               tl.m_modifierManager->m_globalBodyFlags.get() |
                                               cdBodyA->m_material->m_flags.get());
                isNew = 1;
            }
        }
        // Q14: Accumulate the normal before writing the distance and use separate pointers for the three disjoint arrays.
        normal.add(contact->m_normal);
        manifold.m_distances[numPoints] = contact->m_distance;
        manifold.m_positions[numPoints]._setTransformedPos(cdBodyB->m_body->m_transform, contact->m_position);
        cache->m_vertexIds[numPoints] = contact->m_vertexId;
        float *__restrict impulses = cache->getImpulsesApplied();
        float *__restrict offsets = cache->getDistanceOffsets();
        float *__restrict rhs = cache->getPreviousFrameRhs();
        impulses[numPoints] = lastFrameImpulse.getReal();
        offsets[numPoints] = distanceOffset.getReal();
        rhs[numPoints] = prevFrameRhs.getReal();
        ++numPoints;
    }
}
