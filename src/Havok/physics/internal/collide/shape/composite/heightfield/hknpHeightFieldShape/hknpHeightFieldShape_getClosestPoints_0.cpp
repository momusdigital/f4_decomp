// Q14: Use the explicit SIMD interface with math constructors disabled for aligned vector copies.
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "hkPlanarPrelude.h"
#include "havok_base.h"

#include "hknpCollisionTypes.h"
#include "shared/hknpSparseCompactMap.h"
#include "types/hknpBodyIdPair.h"

extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { GET_CLOSEST_POINTS = 4 };
}
namespace hkcdGsk {
GetClosestPointStatus getClosestPoint(const hkcdVertex *, int, const hkcdVertex *, int,
                                      const GetClosestPointInput &, Cache *__restrict, GetClosestPointOutput &);
} // namespace hkcdGsk

// Helper names asConvexShape, setVertices, setBodyInfo and orderByX are local. So are names absent from the symbols and SDK.
struct hknpShapeKeyMask;
struct hknpQueryFilterData {
    // Q14: Initialize the material, filter info and user data in the member initializer list.
    __forceinline hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};
// Q14: Force the query constructors, triangle and scale helpers inline to keep the original call list.
struct hknpCollisionResult {
    struct BodyInfo {
        // Q14: Keep the BodyInfo constructor empty and assign both sets of fields directly in the result constructor.
        __forceinline BodyInfo() {}
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned> m_hitResult;
    __forceinline explicit hknpCollisionResult(hknpCollisionQueryType::Enum type) {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        // Q14: Share the invalid body and material handles between the two records. Clear the hit result through its reference.
        const hknpBodyId invalidBody(0x7fffffff);
        const hknpMaterialId invalidMaterial(0xffff);
        m_queryBodyInfo.m_bodyId = invalidBody;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = invalidMaterial;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = invalidBody;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = invalidMaterial;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryType = type;
        m_hitResult.ref() = 0;
    }
};
class hknpCollisionQueryCollector : public hkBaseObject {
  public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &hit);
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpShapeKeyPath {
    unsigned getKey() const { return m_key; }
    __forceinline void appendSubKey(unsigned subKey, int numBits) {
        // Q14: Keep the new path length as int and index the mask with the old length.
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeQueryInfo {
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo &other) {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        // Q14: Copy both scale flags through references.
        m_shapeIsScaled.ref() = other.m_shapeIsScaled.ref();
        m_shapeScaleMode.ref() = other.m_shapeScaleMode.ref();
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
    hkPadSpu<const hknpBody *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape;
    hkPadSpu<const hknpShape *> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled;
    hkPadSpu<unsigned> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};
class hknpCollisionFilter : public hkReferencedObject {
  public:
    struct FilterInput {
        __forceinline FilterInput() {}
        hknpQueryFilterData m_filterData;
        const hknpBody *m_body;
        const hknpShape *m_rootShape;
        const hknpShape *m_parentShape;
        unsigned m_shapeKey;
        const hknpShape *m_shape;
    };
    virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type, bool swapped, const FilterInput &a,
                                    const FilterInput &b) const;
};
class hknpShapeTagCodec : public hkReferencedObject {
  public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *,
                                           hknpQueryFilterData *) const;
    virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type, const hknpBody *body,
                        const hknpShape *root, const hknpShape *parent, unsigned key, const hknpShape *child,
                        hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
    const class hknpCollisionQueryDispatcherBase *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpMinMaxQuadTree {
    struct MinMaxLevel;
    hkArray<MinMaxLevel> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier, m_invMultiplier;
};
struct hknpAabbQuery;
struct hknpShapeCollector;
template <class T> class hkBlockStream {
  public:
    class Writer;
};
// The shared shape declaration ends at getSupportingFace. Continue its virtual slots here.
class hknpCompositeShape : public hknpShape {
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                                          hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *, int, struct hknpShapeCollector *) const;

    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual void castRayImpl(hknpCollisionQueryContext *, const class hknpRayCastQuery &,
                             const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                             class hknpCollisionQueryCollector *) const;
    virtual void queryPointImpl(hknpCollisionQueryContext *, const class hknpPointQuery &,
                                const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                                hknpCollisionQueryCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                               const hknpQueryFilterData &, const hknpShapeQueryInfo &, hkArray<unsigned> *,
                               hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                               const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                               hknpCollisionQueryCollector *, hkAabb *) const;
    virtual int selectLevelOfDetail(const struct hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual void buildMassProperties(const MassConfig &, class hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &, class hkGeometry *) const;
    virtual void checkConsistency() const;
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShape : public hknpCompositeShape {
  public:
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
    virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
    virtual void getMinMax(int level, int x, int z, hkVector4f *minY, hkVector4f *maxY) const;
};

static __forceinline const hknpConvexShape *asConvexShape(const hknpShape *shape) {
    return shape->getFlags().anyIsSet(hknpShape::IS_CONVEX_SHAPE) ? static_cast<const hknpConvexShape *>(shape) : 0;
}

// Q14: Compute inverse length before putting the plane distance in the normal. See _setVertices at 0x1414f9010.
static __forceinline void setVertices(hknpTriangleShape *triangle, const hkVector4f &a, const hkVector4f &b,
                                      const hkVector4f &c) {
    hkcdVertex *verts = const_cast<hkcdVertex *>(triangle->getVertices().begin());
    hkVector4f *planes = const_cast<hkVector4f *>(triangle->getPlanes());
    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, a, b, c);

    const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
    normal.setXYZ_W(normal, -a.dot<3>(normal));
    normal.mul(invNormalLen);
    // Q14: Index the vertex array as hkcdVertex and assign each vector base before writing the four IDs.
    static_cast<hkVector4f &>(verts[0]) = a;
    static_cast<hkVector4f &>(verts[1]) = b;
    static_cast<hkVector4f &>(verts[2]) = c;
    static_cast<hkVector4f &>(verts[3]) = a;
    verts[0].setInt24W(0);
    verts[1].setInt24W(1);
    verts[2].setInt24W(2);
    verts[3].setInt24W(0);
    planes[0] = normal;
    planes[1].setNeg<4>(normal);
    planes[2] = normal;
    planes[3] = normal;
}

struct hknpClosestPointsQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape *> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody *> m_body;
};

static __forceinline hkBool32 hkcdPointTriangleProject(hkVector4fParameter x, hkVector4fParameter a,
                                                       hkVector4fParameter b, hkVector4fParameter c,
                                                       hkVector4f *__restrict projectionOut,
                                                       hkVector4f *__restrict triangleNormalOut = 0) {
    // Q14: Set W with scalar limits and use three paired dot products for the edge tests.
    hkVector4f loBounds;
    loBounds.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(),
                      hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    hkVector4f hiBounds;
    hiBounds.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

    hkVector4f ab;
    ab.setSub(b, a);
    hkVector4f bc;
    bc.setSub(c, b);
    hkVector4f ca;
    ca.setSub(a, c);

    hkVector4f ax;
    ax.setSub(x, a);
    hkVector4f bx;
    bx.setSub(x, b);
    hkVector4f cx;
    cx.setSub(x, c);

    hkVector4f n;
    n.setCross(ab, bc);

    hkVector4f cab;
    cab.setCross(ab, ax);
    hkVector4f cbc;
    cbc.setCross(bc, bx);
    hkVector4f cca;
    cca.setCross(ca, cx);

    hkVector4f signs;
    hkVector4fUtil::dot3_3vs3(n, cab, n, cbc, n, cca, signs);

    hkBool32 isInside;
    if (signs.greater(loBounds).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        hkSimdFloat32 sol;
        sol.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(n.dot<3>(ax), n.lengthSquared<3>());
        projectionOut->setSubMul(x, n, sol);
        isInside = true;
    } else {
        isInside = false;
        hkVector4f dens;
        hkVector4fUtil::dot3_3vs3(ab, ab, bc, bc, ca, ca, dens);
        // Q14: Divide the edge numerators in place.
        hkVector4f sols;
        hkVector4fUtil::dot3_3vs3(ab, ax, bc, bx, ca, cx, sols);

        sols.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(sols, dens);
        sols.setClamped(sols, loBounds, hiBounds);

        hkVector4f prj0, prj1, prj2;
        prj0.setSubMul(ax, ab, sols.getComponent<0>());
        prj1.setSubMul(bx, bc, sols.getComponent<1>());
        prj2.setSubMul(cx, ca, sols.getComponent<2>());

        // Q14: Compare the first two projected residuals directly and initialize the minimum with their selection.
        hkVector4f minProj;
        {
            hkVector4fComparison minProj_lt_prj1 = prj0.lengthSquared<3>().less(prj1.lengthSquared<3>());
            minProj.setSelect(minProj_lt_prj1, prj0, prj1);
        }
        {
            // Q14: Use setDot for the current minimum and a self dot product for the last edge.
            hkSimdFloat32 minDistanceSq;
            minDistanceSq.setDot<3>(minProj, minProj);
            hkVector4fComparison minProj_lt_prj2 = minDistanceSq.less(prj2.dot<3>(prj2));
            minProj.setSelect(minProj_lt_prj2, minProj, prj2);
        }

        projectionOut->setSub(x, minProj);
    }

    if (triangleNormalOut)
        *triangleNormalOut = n;
    return isInside;
}

// Local adapters for the dimension packing and initialization in hkcdGskData.h.
static __forceinline hkUint8 packDims(int dimA, int dimB, int userData) {
    // Q14: Combine the two dimensions in an int before adding the user bits.
    const int dimensions = (dimA << 6) | dimB;
    return hkUint8(dimensions | (userData << 2));
}
static __forceinline void initGsk(hkcdGsk::GetClosestPointInput &input, hkcdGsk::Cache &cache,
                                 const hkTransformf &queryToTarget) {
    // Q14: Initialize the transform with the cache. Bind the destination rotation and source translation. Set the translation on the input directly. Copy three columns separately.
    hkRotationf &rotation = input.m_aTb.getRotation();
    rotation.setColumn<0>(queryToTarget.getColumn<0>());
    rotation.setColumn<1>(queryToTarget.getColumn<1>());
    rotation.setColumn<2>(queryToTarget.getColumn<2>());
    const hkVector4f &translation = queryToTarget.getTranslation();
    input.m_aTb.setTranslation(translation);
    // Q14: Clear four vertex IDs with memSet4. Inline the helper that returns the packed dimensions from hkcdGskData.h.
    hkString::memSet4(cache.m_vertexIds, 0, 1);
    cache.m_dimAb = packDims(1, 1, 0);
}

// src: PC_PDB_2019 0x140067f60 (parameters and locals)
static __forceinline bool getClosestPoints(const hkcdVertex *queryVertices, int numQueryVertices,
                                           hkReal queryRadius, const hkcdVertex *targetVertices,
                                           int numTargetVertices, hkReal targetRadius,
                                           const hkTransformf &queryToTarget, hkSimdFloat32 *distance,
                                           hkVector4f *__restrict normal, hkVector4f *__restrict pointOnTarget) {
    // Q14: Load the target radius first with setFromFloat and use a separate sum for the two radii.
    hkSimdFloat32 radiusA, radiusB, sumRadii;
    radiusB.setFromFloat(targetRadius);
    radiusA.setFromFloat(queryRadius);
    sumRadii.setAdd(radiusA, radiusB);
    if (numQueryVertices == 1 && numTargetVertices == 3) {
        hkVector4f center, closest;
        center._setTransformedPos(queryToTarget, queryVertices[0]);
        hkcdPointTriangleProject(center, targetVertices[0], targetVertices[1], targetVertices[2], &closest);
        // Q14: Reuse the center for the direction. Write the point and normal before the distance.
        center.sub(closest);
        const hkSimdFloat32 separation = center.normalizeWithLength<3>() - sumRadii;
        if (separation.isLess(*distance)) {
            pointOnTarget->setAddMul(closest, center, radiusB);
            *normal = center;
            *distance = separation;
            return true;
        }
        return false;
    }
    hkcdGsk::GetClosestPointInput input;
    hkcdGsk::Cache cache;
    initGsk(input, cache, queryToTarget);
    hkcdGsk::GetClosestPointOutput output;
    hkcdGsk::GetClosestPointStatus status = hkcdGsk::getClosestPoint(
        targetVertices, numTargetVertices, queryVertices, numQueryVertices, input, &cache, output);
    const hkSimdFloat32 separation = output.m_distance - sumRadii;
    if (status <= hkcdGsk::STATUS_OK_FLAG && separation.isLess(*distance)) {
        pointOnTarget->setSubMul(output.m_pointAinA, output.m_normalInA, radiusB);
        *distance = separation;
        normal->setNeg<4>(output.m_normalInA);
        return true;
    }
    return false;
}

// Local name for the common result fields.
static __forceinline void setBodyInfo(hknpCollisionResult::BodyInfo &out, const hknpShapeQueryInfo &shape,
                                      const hknpQueryFilterData &filter) {
    out.m_bodyId = shape.m_body.val() ? shape.m_body->m_id : hknpBodyId(0x7fffffff);
    // Q14: Bind the shape key path by reference and read the key with getKey().
    const hknpShapeKeyPath &path = shape.m_shapeKeyPath;
    out.m_shapeKey = path.getKey();
    out.m_shapeMaterialId = filter.m_materialId;
    out.m_shapeCollisionFilterInfo = filter.m_collisionFilterInfo;
    out.m_shapeUserData = filter.m_userData;
}

// Local helpers for the zero-safe normalization in the point query.
// Q14: Pass the squared length by value to the 12-bit estimate and to the refinement. Pass the estimate by reference.
static __forceinline hkQuadFloat32 estimateDirectionScale(hkSimdFloat32 lengthSq) {
    return hkSimdReal_AdvancedInterface::unrollf_sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>::apply(lengthSq);
}

static __forceinline void normalizeDirection(hkVector4f &direction, const hkQuadFloat32 &estimate,
                                              hkSimdFloat32 lengthSq) {
    const hkQuadFloat32 nonPositive = _mm_cmple_ps(lengthSq.m_real, _mm_setzero_ps());
    const hkQuadFloat32 halfEstimate =
        _mm_mul_ps(estimate, *reinterpret_cast<const hkQuadFloat32 *>(hkMath::hkSse_floatHalf));
    const hkQuadFloat32 residual = _mm_sub_ps(
        *reinterpret_cast<const hkQuadFloat32 *>(hkMath::hkSse_floatThree),
        _mm_mul_ps(_mm_mul_ps(lengthSq.m_real, estimate), estimate));
    const hkQuadFloat32 invLength = _mm_andnot_ps(nonPositive, _mm_mul_ps(halfEstimate, residual));
    direction.m_quad = _mm_mul_ps(direction.m_quad, invLength);
}

// src: PC_PDB_2019 0x1414facd0 (parameters, locals and inline list)
static __forceinline bool getClosestPointsToTriangleWithScale(
    const hkcdVertex &queryShapeVertex, const hknpQueryFilterData &queryShapeFilterData,
    const hknpShapeQueryInfo &queryShapeInfo, const hkcdVertex *targetShapeVertices,
    const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, hknpCollisionQueryCollector *__restrict collector) {
    // Q14: Scale the query point in place.
    hkVector4f scaledQueryVertex = queryShapeVertex;
    if (queryShapeInfo.m_shapeIsScaled) {
        scaledQueryVertex.mul(queryShapeInfo.m_shapeScale);
        scaledQueryVertex.add(queryShapeInfo.m_shapeScaleOffset);
        scaledQueryVertex.setXYZ_W(scaledQueryVertex, queryShapeVertex);
    }

    // Q14: Index the three vertices in a for loop. Pass the source reference before the scale field to setAddMul.
    hkcdVertex scaledTargetVertices[3];
    if (targetShapeInfo.m_shapeIsScaled) {
        for (int i = 0; i < 3; ++i) {
            const hkcdVertex &src = targetShapeVertices[i];
            hkVector4f scaledTargetVertex;
            scaledTargetVertex.setAddMul(targetShapeInfo.m_shapeScaleOffset, src, targetShapeInfo.m_shapeScale);
            scaledTargetVertices[i].setXYZ_W(scaledTargetVertex, src);
        }
        targetShapeVertices = scaledTargetVertices;
    }

    hkVector4f positionInShape;
    positionInShape._setTransformedPos(queryToTarget, scaledQueryVertex);
    hkVector4f pointOnTarget;
    hkcdPointTriangleProject(positionInShape, targetShapeVertices[0], targetShapeVertices[1],
                             targetShapeVertices[2], &pointOnTarget);
    // Q14: Reuse the transformed position for the displacement and unit direction.
    positionInShape.sub(pointOnTarget);
    const hkSimdFloat32 distanceSq = positionInShape.lengthSquared<3>();
    // Q14: Square the point limit using the collector field directly.
    if (distanceSq.isLess(collector->m_earlyOutThreshold * collector->m_earlyOutThreshold)) {
        hknpCollisionResult hit(hknpCollisionQueryType::GET_CLOSEST_POINTS);
        // Q14: Refine the direction's reciprocal length as in hkMath::quadReciprocalSquareRoot.
        const hkQuadFloat32 estimate = estimateDirectionScale(distanceSq);
        normalizeDirection(positionInShape, estimate, distanceSq);
        // Q14: Write the point distance with a single-lane store.
        distanceSq.sqrt().store<1>(&hit.m_fraction.ref());
        // Q14: Share the world transform and write directly to the two output fields.
        const hkTransformf &toWorld = *targetShapeInfo.m_shapeToWorld;
        hit.m_position._setTransformedPos(toWorld, pointOnTarget);
        hit.m_normal._setRotatedDir(toWorld.getRotation(), positionInShape);

        setBodyInfo(hit.m_queryBodyInfo, queryShapeInfo, queryShapeFilterData);
        setBodyInfo(hit.m_hitBodyInfo, targetShapeInfo, targetShapeFilterData);
        collector->addHit(hit);
    }
    return false;
}

// src: PC_PDB_2019 0x140068530 (parameters and locals)
static __forceinline bool
getClosestPointsWithScale(const hkcdVertex *queryShapeVertices, int numQueryShapeVertices,
                          const hknpQueryFilterData &queryShapeFilterData, const hknpShapeQueryInfo &queryShapeInfo,
                          const hkcdVertex *targetShapeVertices, int numTargetShapeVertices,
                          const hknpQueryFilterData &targetShapeFilterData,
                          const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget,
                          hknpCollisionQueryCollector *__restrict collector) {
    // Q14: Bind each scale before allocation. Pass it before the vertex to setAddMul and read the offset directly.
    if (queryShapeInfo.m_shapeIsScaled) {
        const hkVector4f &scale = queryShapeInfo.m_shapeScale;
        hkcdVertex *scaled = hkAllocateStack<hkcdVertex>(numQueryShapeVertices);
        for (int i = 0; i < numQueryShapeVertices; ++i) {
            hkVector4f vertex;
            const hkcdVertex &source = queryShapeVertices[i];
            vertex.setAddMul(queryShapeInfo.m_shapeScaleOffset, scale, source);
            scaled[i].setXYZ_W(vertex, source);
        }
        queryShapeVertices = scaled;
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        const hkVector4f &scale = targetShapeInfo.m_shapeScale;
        hkcdVertex *scaled = hkAllocateStack<hkcdVertex>(numTargetShapeVertices);
        for (int i = 0; i < numTargetShapeVertices; ++i) {
            hkVector4f vertex;
            const hkcdVertex &source = targetShapeVertices[i];
            vertex.setAddMul(targetShapeInfo.m_shapeScaleOffset, scale, source);
            scaled[i].setXYZ_W(vertex, source);
        }
        targetShapeVertices = scaled;
    }

    // Q14: Bind the convex limit by reference before passing a writable copy to the query.
    const hkSimdFloat32 &maxDist = collector->m_earlyOutThreshold;
    hkSimdFloat32 distance = maxDist;
    hkVector4f normal, position;
    normal.setZero();
    position.setZero();
    const bool hit = getClosestPoints(
        queryShapeVertices, numQueryShapeVertices, queryShapeInfo.m_shapeConvexRadius, targetShapeVertices,
        numTargetShapeVertices, targetShapeInfo.m_shapeConvexRadius, queryToTarget, &distance, &normal, &position);

    if (targetShapeInfo.m_shapeIsScaled)
        hkDeallocateStack(const_cast<hkcdVertex *>(targetShapeVertices), numTargetShapeVertices);
    if (queryShapeInfo.m_shapeIsScaled)
        hkDeallocateStack(const_cast<hkcdVertex *>(queryShapeVertices), numQueryShapeVertices);

    if (hit) {
        hknpCollisionResult collisionResult(hknpCollisionQueryType::GET_CLOSEST_POINTS);
        // Q14: Assign the scalar convex distance through the fraction wrapper.
        collisionResult.m_fraction = distance.getReal();
        collisionResult.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, position);
        collisionResult.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normal);

        setBodyInfo(collisionResult.m_queryBodyInfo, queryShapeInfo, queryShapeFilterData);
        setBodyInfo(collisionResult.m_hitBodyInfo, targetShapeInfo, targetShapeFilterData);
        collector->addHit(collisionResult);
        return true;
    }
    return false;
}

namespace hkAabbUtil {
void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &);
}

static __forceinline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkAabb &box, hkVector4fParameter center,
                                                               hkVector4fParameter halfExtents) {
    hkAabb expanded;
    expanded.m_min.setSub(box.m_min, halfExtents);
    expanded.m_max.setAdd(box.m_max, halfExtents);
    hkVector4f nearest;
    nearest.setMin(expanded.m_max, center);
    nearest.setMax(expanded.m_min, nearest);
    return nearest.distanceToSquared(center);
}

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
    hkAabb m_aabb;
    int m_level, m_x, m_z;
    float m_minSquaredDist;
};
// Q14: Broadcast right X before left X, compare with greater and save the lower vector first as in 0x1414f6100.
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
    hkVector4f left = a;
    hkVector4f right = b;
    hkVector4f ax, bx;
    bx.setBroadcast<0>(right);
    ax.setBroadcast<0>(left);
    hkVector4fComparison mask = bx.greater(ax);
    hkVector4f lo;
    lo.setSelect(mask, left, right);
    a.setSelect(mask, right, left);
    b = lo;
}
static __forceinline void sortByX(hkVector4f *values) {
    orderByX(values[0], values[2]);
    orderByX(values[1], values[3]);
    orderByX(values[0], values[1]);
    orderByX(values[2], values[3]);
    orderByX(values[1], values[2]);
}
template <int Mode>
static __forceinline void
descendQuadTreeWithClosestPoint(QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
                                const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
                                const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
                                const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
                                const hkTransformf &heightfieldToWorld) {
    hkVector4f distSquared[4];
    hkVector4fComparison mask[4];
    hkAabb subAabb[4];
    // Q14: Bind the upper corner after declaring the child arrays and before popping the parent.
    const hkVector4f &maximum = aabb.m_max;
    --stackSize;
    hkVector4f center;
    // Q14: Halve the corner sum before setting the masks. Scale each child bound before measuring distance.
    hkVector4f sum;
    sum.setAdd(aabb.m_min, maximum);
    center.setMul(sum, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    mask[0].set(hkVector4ComparisonMask::MASK_NONE);
    mask[1].set(hkVector4ComparisonMask::MASK_X);
    mask[2].set(hkVector4ComparisonMask::MASK_XZ);
    mask[3].set(hkVector4ComparisonMask::MASK_Z);
    // Q14: Reuse the loop index and test the sorted loop at the bottom.
    int i;
    for (i = 0; i < 4; ++i) {
        // Q14: Index the child array directly for quadrant selection, height and scaling.
        subAabb[i].m_min.setSelect(mask[i], center, aabb.m_min);
        subAabb[i].m_max.setSelect(mask[i], maximum, center);
        subAabb[i].m_min.setComponent<1>(minY.getComponent(i));
        subAabb[i].m_max.setComponent<1>(maxY.getComponent(i));
        hkAabb scaledAabb;
        scaledAabb.m_min.setMul(subAabb[i].m_min, intToFloatScale);
        scaledAabb.m_max.setMul(subAabb[i].m_max, intToFloatScale);
        // Mode 1 transforms each child to world space, as in 0x1414f6100. Mode 0 measures in shape space.
        // Q14: Only the Mode 0 arm runs here. The Mode 1 arm comes from the sibling 0x1414ee1f0 and the compiler removes it. Dropping it breaks the match.
        if (Mode) {
            hkAabb scaledAabbWS;
            hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, scaledAabbWS);
            distSquared[i].setAll(hkcdAabbAabbDistanceSquared(scaledAabbWS, cvxCenter, cvxHalfExtent));
        } else {
            distSquared[i].setAll(hkcdAabbAabbDistanceSquared(scaledAabb, cvxCenter, cvxHalfExtent));
        }
        distSquared[i].setInt24W(i);
    }
    sortByX(distSquared);
    i = 0;
    do {
        // Q14: Read distance and child index from one reference to the sorted vector.
        const hkVector4f &distance = distSquared[i];
        hkSimdFloat32 distSq = distance.getComponent<0>();
        if (distSq > maxSquaredDist)
            continue;
        int index = distance.getInt16W();
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        distSq.store<1>(&newElement.m_minSquaredDist);
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
        newElement.m_z = 2 * z + ((index >> 1) & 1);
        newElement.m_aabb = subAabb[index];
    } while (++i < 4);
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
struct QuadTreeWalker {
    __forceinline QuadTreeWalkerStackElement *getNextLeafClosestPoint(const hknpCollisionQueryCollector &,
                                                                      const hkVector4f &, const hkVector4f &,
                                                                      const hkVector4f &, const hkTransformf &);
    __forceinline const QuadTreeWalkerStackElement &top() const { return m_stack[m_stackSize - 1]; }
    // Q14: Pass the child level and index the stack for bounds and coordinates. Use the rotations from 0x1414fa340.
    __forceinline void calcNextMinMax(int nextlevel, int rotOffset, hkVector4f *__restrict minYOut,
                                      hkVector4f *__restrict maxYOut) const {
        const hkAabb &bounds = m_stack[m_stackSize - 1].m_aabb;
        minYOut->setAll(bounds.m_min.getComponent<1>());
        maxYOut->setAll(bounds.m_max.getComponent<1>());
        if (nextlevel >= m_hfShape->m_minMaxTreeCoarseness) {
            m_hfShape->getMinMax(nextlevel, m_stack[m_stackSize - 1].m_x, m_stack[m_stackSize - 1].m_z, minYOut, maxYOut);
            // Q14: rotOffset is always 0 here, so only the default case runs. The other cases follow 0x1414fa340 and the compiler removes them. Dropping them breaks the match.
            hkVector4f lo, hi;
            switch (rotOffset) {
            case 1:
                lo.setPermutation<hkVectorPermutation::YZWX>(*minYOut);
                hi.setPermutation<hkVectorPermutation::YZWX>(*maxYOut);
                break;
            case 2:
                lo.setPermutation<hkVectorPermutation::ZWXY>(*minYOut);
                hi.setPermutation<hkVectorPermutation::ZWXY>(*maxYOut);
                break;
            case 3:
                lo.setPermutation<hkVectorPermutation::WXYZ>(*minYOut);
                hi.setPermutation<hkVectorPermutation::WXYZ>(*maxYOut);
                break;
            default:
                return;
            }
            *minYOut = lo;
            *maxYOut = hi;
        }
    }
    QuadTreeWalkerStackElement m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape *m_hfShape;
    hkVector4f m_cornerLeafHeights;
    hkUint16 m_shapeTag;
    hkBool32 m_triangleFlip;
    // Local names for the no-cache specializations in hknpHeightFieldShapeUtils. The get method is local.
    struct NoCacheT {};
    struct QuadCollector {
        const hknpHeightFieldShape *m_obj;
        NoCacheT m_cache;
    };
    // Q14: Group the three evaluator outputs in a local QuadInfo and return them by reference.
    struct QuadInfo {
        hkVector4f m_heights;
        hkUint16 m_shapeTag;
        hkBool32 m_triangleFlip;
    };
    struct TriangleEvaluator : QuadCollector {
        QuadInfo quad;
        inline const QuadInfo &get(int x, int z) {
            m_obj->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag, &quad.m_triangleFlip);
            return quad;
        }
    } m_eval;
};

__forceinline void rayCastFindStartCell(QuadTreeWalkerStackElement &startOut, const hkVector4f &from,
                                        const hkVector4f &to, int sizeX, int sizeZ, float minHeight,
                                        float maxHeight) {
    int x1 = hkMath::clamp(int(from(0)), 0, sizeX - 1);
    int z1 = hkMath::clamp(int(from(2)), 0, sizeZ - 1);
    int x2 = hkMath::clamp(int(to(0)), 0, sizeX - 1);
    int z2 = hkMath::clamp(int(to(2)), 0, sizeZ - 1);
    unsigned leadingEqualBitsX = hkMath::countLeadingZeros(x1 ^ x2);
    unsigned leadingEqualBitsZ = hkMath::countLeadingZeros(z1 ^ z2);
    int level = 32 - hkMath::min2(leadingEqualBitsX, leadingEqualBitsZ);
    x1 >>= level;
    z1 >>= level;
    int gridSize = 1 << level;
    startOut.m_level = level;
    startOut.m_x = x1;
    startOut.m_z = z1;
    startOut.m_aabb.m_min.set(float(x1 * gridSize), minHeight, float(z1 * gridSize), 0.f);
    startOut.m_aabb.m_max.set(float((x1 + 1) * gridSize), maxHeight, float((z1 + 1) * gridSize), 0.f);
}

// Q14: Keep the walker constructor visible and return the constructed object.
// @f4-second-body 0x1414f8b20
QuadTreeWalker *QuadTreeWalker_0_0_ctor(QuadTreeWalker *walker, const hknpHeightFieldShape *__restrict shape,
                              const hkVector4f &posA, const hkVector4f &posB) {
    walker->m_eval.m_obj = shape;
    hkVector4f lo, hi;
    walker->m_hfShape = shape;
    lo.setMul(walker->m_hfShape->m_aabb.m_min, shape->m_floatToIntScale);
    hi.setMul(walker->m_hfShape->m_aabb.m_max, shape->m_floatToIntScale);
    rayCastFindStartCell(walker->m_stack[0], posA, posB, walker->m_hfShape->m_intSizeX, walker->m_hfShape->m_intSizeZ,
                         lo.getComponent<1>().getReal(), hi.getComponent<1>().getReal());
    walker->m_stack[0].m_minSquaredDist = 0.0f;
    walker->m_stackSize = 1;
    return walker;
}

__forceinline QuadTreeWalkerStackElement *
QuadTreeWalker::getNextLeafClosestPoint(const hknpCollisionQueryCollector &collector, const hkVector4f &halfExtent,
                                        const hkVector4f &center, const hkVector4f &intToFloatScale,
                                        const hkTransformf &heightfieldToWorld) {
    while (m_stackSize) {
        // Q14: Index the node and parent from the stack end. Use top() for distance and parent bounds.
        const QuadTreeWalkerStackElement &node = (m_stack + m_stackSize)[-1];
        const int level = node.m_level;
        if (!level) {
            if (node.m_x < m_hfShape->m_intSizeX && node.m_z < m_hfShape->m_intSizeZ) {
                const QuadTreeWalkerStackElement &leaf = (m_stack + m_stackSize)[-1];
                const QuadInfo &quad = m_eval.get(leaf.m_x, leaf.m_z);
                // Q14: Save the tag before popping the cell and copy the three quad fields separately.
                const hkUint16 shapeTag = quad.m_shapeTag;
                --m_stackSize;
                m_cornerLeafHeights = quad.m_heights;
                m_shapeTag = shapeTag;
                m_triangleFlip = quad.m_triangleFlip;
                return &m_stack[m_stackSize];
            }
            --m_stackSize;
        } else {
            hkSimdFloat32 maxDistance;
            maxDistance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), collector.m_earlyOutThreshold);
            // Q14: Square the clamped limit in place.
            maxDistance.mul(maxDistance);
            hkSimdFloat32 distance;
            distance.load<1>(&top().m_minSquaredDist);
            if (distance > maxDistance) {
                --m_stackSize;
                continue;
            }
            // Q14: Keep the upper and lower outputs in symbol order.
            hkVector4f maxY, minY;
            calcNextMinMax(level - 1, 0, &minY, &maxY);
            const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
            // Q14: Name the child level before descending.
            const int nextlevel = parent.m_level - 1;
            hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<0>(
                m_stack, m_stackSize, top().m_aabb, minY, maxY, parent.m_x, parent.m_z, nextlevel,
                maxDistance, halfExtent, center, intToFloatScale, heightfieldToWorld);
        }
    }
    return 0;
}

template <int Mode>
void hknpHeightFieldShape_getClosestPoints(
    hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo, const hkVector4f &queryCenter, const hkVector4f &queryHalfExtents,
    const hknpHeightFieldShape *targetShape, const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector *collector);

// src: PC_PDB_2019 0x1414eb6c0
template <>
void hknpHeightFieldShape_getClosestPoints<0>(
    hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo, const hkVector4f &queryCenter, const hkVector4f &queryHalfExtents,
    const hknpHeightFieldShape *targetShape, const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector *collector) {
    const hknpConvexShape *queryConvexShape = asConvexShape(query.m_shape);
    QuadTreeWalker quadTreeWalker;
    {
        hkVector4f m;
        m.set(float(targetShape->m_intSizeX), 0, float(targetShape->m_intSizeZ), 0);
        QuadTreeWalker_0_0_ctor(&quadTreeWalker, targetShape, hkVector4f::getZero(), m);
    }
    // Q14: Copy the scale for the walk and compare the half extents with a zeroed vector.
    const hkVector4f intToFloatScale = targetShape->m_intToFloatScale;
    hkVector4f zero;
    zero.setZero();
    const bool isQueryShapePoint = queryHalfExtents.equal(zero).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    hkVector4fComparison mask[4];
    mask[0].set(hkVector4ComparisonMask::MASK_NONE);
    mask[1].set(hkVector4ComparisonMask::MASK_X);
    mask[2].set(hkVector4ComparisonMask::MASK_Z);
    mask[3].set(hkVector4ComparisonMask::MASK_XZ);

    while (const QuadTreeWalkerStackElement *leaf = quadTreeWalker.getNextLeafClosestPoint(
               *collector, queryHalfExtents, queryCenter, intToFloatScale, *targetShapeInfo.m_shapeToWorld)) {
        hkcdVertex vertices[4];
        for (int v = 0; v < 4; ++v) {
            // Q14: Assemble each corner in a vector before scaling it into the vertex array.
            hkVector4f corner;
            corner.setSelect(mask[v], leaf->m_aabb.m_max, leaf->m_aabb.m_min);
            corner.setComponent<1>(quadTreeWalker.m_cornerLeafHeights.getComponent(v));
            vertices[v].setMul(corner, targetShape->m_intToFloatScale);
        }
        hknpCollisionFilter::FilterInput shapeFilterInputA;
        hknpCollisionFilter::FilterInput shapeFilterInputB;
        hknpShapeQueryInfo targetChildShapeInfo(targetShapeInfo);
        targetChildShapeInfo.m_parentShape = targetShape;
        const hkUint16 targetShapeTag = quadTreeWalker.m_shapeTag;

        // Q14: Copy whole filter records. Use a separate enabled flag and a value copy of the flip vertex for each triangle.
        // First triangle of the cell.
        {
            unsigned key = (leaf->m_z << (targetShape->m_numBitsX + 1)) + 2 * leaf->m_x;
            targetChildShapeInfo.m_shapeKeyPath.appendSubKey(key, targetShape->m_numShapeKeyBits);
            hknpTriangleShape *targetTriangleShape = queryContext->m_targetTriangle;

            const hkVector4f flipVert = quadTreeWalker.m_triangleFlip ? vertices[3] : vertices[2];
            setVertices(targetTriangleShape, vertices[0], flipVert, vertices[1]);
            targetTriangleShape->m_convexRadius = targetShape->m_convexRadius;
            hknpQueryFilterData targetChildShapeFilterData = targetShapeFilterData;
            bool enabled = true;
            if (queryContext->m_shapeTagCodec) {
                queryContext->m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::GET_CLOSEST_POINTS,
                                                      targetShapeInfo.m_body, targetShapeInfo.m_rootShape,
                                                      targetShape, targetChildShapeInfo.m_shapeKeyPath.m_key,
                                                      targetTriangleShape, &targetChildShapeFilterData);
                if (query.m_filter.val()) {
                    shapeFilterInputA.m_filterData = query.m_filterData;
                    shapeFilterInputA.m_body = queryShapeInfo.m_body;
                    shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
                    shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
                    shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
                    shapeFilterInputA.m_shape = queryConvexShape;
                    shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                    shapeFilterInputB.m_body = targetShapeInfo.m_body;
                    shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
                    shapeFilterInputB.m_parentShape = targetShape;
                    shapeFilterInputB.m_shapeKey = targetChildShapeInfo.m_shapeKeyPath.m_key;
                    shapeFilterInputB.m_shape = targetTriangleShape;
                    enabled = query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS,
                                                                 !queryAndTargetSwapped, shapeFilterInputA,
                                                                 shapeFilterInputB);
                }
            }
            if (enabled) {
                if (isQueryShapePoint)
                    getClosestPointsToTriangleWithScale(queryConvexShape->getVertices()[0], query.m_filterData,
                                                        queryShapeInfo, targetTriangleShape->getVertices().begin(),
                                                        targetChildShapeFilterData, targetChildShapeInfo,
                                                        queryToTarget, collector);
                else
                    getClosestPointsWithScale(queryConvexShape->getVertices().begin(),
                                              queryConvexShape->getVertices().m_size, query.m_filterData,
                                              queryShapeInfo, targetTriangleShape->getVertices().begin(),
                                              targetTriangleShape->getVertices().m_size, targetChildShapeFilterData,
                                              targetChildShapeInfo, queryToTarget, collector);
            }
        }

        // Restore the parent key before appending the second triangle.
        {
            // Q14: Restore the path before computing the second key.
            targetChildShapeInfo.m_shapeKeyPath = targetShapeInfo.m_shapeKeyPath;
            unsigned key = (leaf->m_z << (targetShape->m_numBitsX + 1)) + 2 * leaf->m_x + 1;
            targetChildShapeInfo.m_shapeKeyPath.appendSubKey(key, targetShape->m_numShapeKeyBits);
            hknpTriangleShape *targetTriangleShape = queryContext->m_targetTriangle;

            const hkVector4f flipVert = quadTreeWalker.m_triangleFlip ? vertices[0] : vertices[1];
            setVertices(targetTriangleShape, flipVert, vertices[2], vertices[3]);
            targetTriangleShape->m_convexRadius = targetShape->m_convexRadius;
            hknpQueryFilterData targetChildShapeFilterData = targetShapeFilterData;
            bool enabled = true;
            if (queryContext->m_shapeTagCodec) {
                queryContext->m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::GET_CLOSEST_POINTS,
                                                      targetShapeInfo.m_body, targetShapeInfo.m_rootShape,
                                                      targetShape, targetChildShapeInfo.m_shapeKeyPath.m_key,
                                                      targetTriangleShape, &targetChildShapeFilterData);
                if (query.m_filter.val()) {
                    // Only the parts that change between the two triangles are written again.
                    shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                    shapeFilterInputB.m_shapeKey = targetChildShapeInfo.m_shapeKeyPath.m_key;
                    enabled = query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS,
                                                                 !queryAndTargetSwapped, shapeFilterInputA,
                                                                 shapeFilterInputB);
                }
            }
            if (enabled) {
                if (isQueryShapePoint)
                    getClosestPointsToTriangleWithScale(queryConvexShape->getVertices()[0], query.m_filterData,
                                                        queryShapeInfo, targetTriangleShape->getVertices().begin(),
                                                        targetChildShapeFilterData, targetChildShapeInfo,
                                                        queryToTarget, collector);
                else
                    getClosestPointsWithScale(queryConvexShape->getVertices().begin(),
                                              queryConvexShape->getVertices().m_size, query.m_filterData,
                                              queryShapeInfo, targetTriangleShape->getVertices().begin(),
                                              targetTriangleShape->getVertices().m_size, targetChildShapeFilterData,
                                              targetChildShapeInfo, queryToTarget, collector);
            }
        }
    }
}
