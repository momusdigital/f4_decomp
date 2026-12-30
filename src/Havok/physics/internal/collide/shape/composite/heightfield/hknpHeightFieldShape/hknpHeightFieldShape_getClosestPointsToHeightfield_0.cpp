#define g_vectorfConstants g_vectorfConstants_2
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkRefCountedProperties.h"

class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};
struct hknpBody;
struct hknpCollisionResult;
class hknpCollisionQueryCollector : public hkBaseObject {
  public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &hit);
    virtual bool hasHit() const;
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { CLOSEST_POINTS = 4 };
}
struct hknpShapeKeyPath {
    uint32_t m_key;
    int m_size;
    void appendSubKey(uint32_t subKey, unsigned char numBits) {
        const unsigned char newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }
};

struct hknpShapeQueryInfo {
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

struct hknpShapeTagCodec : hkReferencedObject {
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
};
struct hknpCollisionQuery {
    hkPadSpu<const class hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
  public:
    T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
    hkUint16 m_size;
    hkUint16 m_offset;
};
struct hknpAabbQuery;
struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk {
    struct Cache;
};
template <class T> class hkBlockStream {
  public:
    class Writer;
};
class hknpShape : public hkReferencedObject {
  public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &, hkAabb &) const;
    virtual hknpShapeSignals *getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
    virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *, int, hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int, hkVector4f &, int &) const;
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
    virtual int getSupportingFace(hkVector4f const &, hkVector4f const &, hkcdGsk::Cache const *, bool,
                                  unsigned int, hkVector4f &, int &) const;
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
    virtual int selectLevelOfDetail(const class hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual void buildMassProperties(const MassConfig &, class hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &, class hkGeometry *) const;
    virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShape : public hknpCompositeShape {
  public:
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    char m_minMaxTree[48];
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
    virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
    virtual void getMinMax(int level, int x, int z, hkVector4f *minY, hkVector4f *maxY) const;
};

class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
  protected:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
  protected:
    hkRelArray<hkVector4f> m_planes;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
  public:
    hkVector4f *getVertices() { return m_vertices.begin(); }
    hkVector4f *getPlanes() { return m_planes.begin(); }

    __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c) {
        hkVector4f *vertices = getVertices();
        hkVector4f *planes = getPlanes();

        hkVector4f normal;
        hkVector4Util::setNormalOfTriangle(normal, a, b, c);

        hkVector4f plane;
        plane.setXYZ_W(normal, -a.dot<3>(normal));
        const hkSimdFloat32 invLength = normal.lengthInverse<3>();
        plane.mul(invLength);
        vertices[0] = a;
        vertices[1] = b;
        vertices[2] = c;
        vertices[3] = a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }
};

struct hknpClosestPointsQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape *> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody *> m_body;
};
namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
    hkAabb m_aabb;
    int m_level, m_x, m_z;
    float m_minSquaredDist;
};
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
    hkVector4f left = a;
    hkVector4f right = b;
    hkVector4f ax, bx;
    ax.setBroadcast<0>(a);
    bx.setBroadcast<0>(b);
    hkVector4fComparison mask = ax.less(bx);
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
    --stackSize;
    hkVector4f distSquared[4];
    hkVector4fComparison mask[4];
    mask[0].set(hkVector4ComparisonMask::MASK_NONE);
    mask[1].set(hkVector4ComparisonMask::MASK_X);
    mask[2].set(hkVector4ComparisonMask::MASK_XZ);
    mask[3].set(hkVector4ComparisonMask::MASK_Z);
    hkAabb subAabb[4];
    hkVector4f center;
    const hkVector4f hi = aabb.m_max, lo = aabb.m_min;
    center.setAdd(lo, hi);
    center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    for (int i = 0; i < 4; ++i) {
        const hkVector4fComparison quadrant = mask[i];
        hkVector4f childMin, childMax;
        childMin.setSelect(quadrant, center, lo);
        childMax.setSelect(quadrant, hi, center);
        childMin.setComponent<1>(minY.getComponent(i));
        childMax.setComponent<1>(maxY.getComponent(i));
        subAabb[i].m_min = childMin;
        subAabb[i].m_max = childMax;
        hkAabb scaledAabb;
        scaledAabb.m_min.setMul(childMin, intToFloatScale);
        scaledAabb.m_max.setMul(childMax, intToFloatScale);
        scaledAabb.m_min.sub(cvxHalfExtent);
        scaledAabb.m_max.add(cvxHalfExtent);
        hkVector4f nearest;
        nearest.setMin(scaledAabb.m_max, cvxCenter);
        nearest.setMax(scaledAabb.m_min, nearest);
        nearest.sub(cvxCenter);
        distSquared[i].setAll(nearest.lengthSquared<3>());
        distSquared[i].setInt24W(i);
    }
    sortByX(distSquared);
    for (int i = 0; i < 4; ++i) {
        hkSimdFloat32 distSq = distSquared[i].getComponent<0>();
        if (distSq > maxSquaredDist)
            continue;
        int index = distSquared[i].getInt16W();
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        distSq.store<1>(&newElement.m_minSquaredDist);
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
        newElement.m_z = 2 * z + ((index >> 1) & 1);
        newElement.m_aabb = subAabb[index];
    }
}

}

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
struct QuadTreeWalker {
    __forceinline QuadTreeWalkerStackElement *getNextLeafClosestPoint(const hknpCollisionQueryCollector &,
                                                                      const hkVector4f &, const hkVector4f &,
                                                                      const hkVector4f &,
                                                                      const hkTransformf &);
    QuadTreeWalkerStackElement m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape *m_shape;
    struct QuadInfo {
        hkVector4f m_heights;
        hkUint16 m_shapeTag;
        hkBool32 m_flip;
    } m_quad;
    struct QuadCollector {
        const hknpHeightFieldShape *shape;
        QuadInfo quad;
        inline const QuadInfo &get(int x, int z) {
            shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag, &quad.m_flip);
            return quad;
        }
    } m_collector;
};

extern void QuadTreeWalker_0_0_ctor(QuadTreeWalker *, const hknpHeightFieldShape *, const hkVector4f &,
                          const hkVector4f &);
__forceinline QuadTreeWalkerStackElement *QuadTreeWalker::getNextLeafClosestPoint(
    const hknpCollisionQueryCollector &collector, const hkVector4f &halfExtent, const hkVector4f &center,
    const hkVector4f &intToFloatScale, const hkTransformf &heightfieldToWorld) {
    while (m_stackSize) {
        const QuadTreeWalkerStackElement &node = (m_stack + m_stackSize)[-1];
        if (!node.m_level) {
            if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
                const QuadTreeWalkerStackElement &leaf = (m_stack + m_stackSize)[-1];
                const QuadInfo &quad = m_collector.get(leaf.m_x, leaf.m_z);
                const hkUint16 shapeTag = quad.m_shapeTag;
                --m_stackSize;
                m_quad.m_heights = quad.m_heights;
                m_quad.m_shapeTag = shapeTag;
                m_quad.m_flip = quad.m_flip;
                return &m_stack[m_stackSize];
            }
            --m_stackSize;
        } else {
            hkSimdFloat32 maxDistance;
            maxDistance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), collector.m_earlyOutThreshold);
            maxDistance.mul(maxDistance);
            hkSimdFloat32 distance;
            distance.load<1>(&m_stack[m_stackSize - 1].m_minSquaredDist);
            if (distance > maxDistance) {
                --m_stackSize;
                continue;
            }
            hkVector4f maxY, minY;
            minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
            maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
            if (node.m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
                m_shape->getMinMax(node.m_level - 1, node.m_x, node.m_z, &minY, &maxY);
            const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
            hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<0>(
                m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z,
                parent.m_level - 1, maxDistance, halfExtent, center, intToFloatScale, heightfieldToWorld);
        }
    }
    return 0;
}
extern void hknpHeightFieldShape_getClosestPoints_1(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                          const hknpShapeQueryInfo &targetShapeInfo,
                          const hkVector4f &targetCenterInQuerySpace,
                          const hkVector4f &targetHalfExtentsInQuerySpace,
                          const hknpHeightFieldShape *queryShape,
                          const hknpQueryFilterData &queryShapeFilterData,
                          const hknpShapeQueryInfo &queryShapeInfo, const hkTransformf &targetToQuery,
                          bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
extern void hknpHeightFieldShape_getClosestPoints_0(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                          const hknpShapeQueryInfo &targetShapeInfo,
                          const hkVector4f &targetCenterInQuerySpace,
                          const hkVector4f &targetHalfExtentsInQuerySpace,
                          const hknpHeightFieldShape *queryShape,
                          const hknpQueryFilterData &queryShapeFilterData,
                          const hknpShapeQueryInfo &queryShapeInfo, const hkTransformf &targetToQuery,
                          bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
template <int Mode>
void hknpHeightFieldShape_getClosestPointsToHeightfield(
    hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &targetShapeInfo, const hkVector4f &targetCenterInQuerySpace,
    const hkVector4f &targetHalfExtentsInQuerySpace, const hknpHeightFieldShape *queryShape,
    const hknpQueryFilterData &queryShapeFilterData, const hknpShapeQueryInfo &queryShapeInfo,
    const hkTransformf &targetToQuery, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);

// src: PC_PDB_2019 0x1414f0d50
template <>
void hknpHeightFieldShape_getClosestPointsToHeightfield<0>(
    hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &targetShapeInfo, const hkVector4f &targetCenterInQuerySpace,
    const hkVector4f &targetHalfExtentsInQuerySpace, const hknpHeightFieldShape *queryShape,
    const hknpQueryFilterData &queryShapeFilterData, const hknpShapeQueryInfo &queryShapeInfo,
    const hkTransformf &targetToQuery, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {

    const hknpHeightFieldShape *targetHeightfieldShape =
        static_cast<const hknpHeightFieldShape *>(query.m_shape.val());
    QuadTreeWalker quadTreeWalker;
    {
        hkVector4f m;
        m.set(float(queryShape->m_intSizeX), 0, float(queryShape->m_intSizeZ), 0);
        QuadTreeWalker_0_0_ctor(&quadTreeWalker, queryShape, hkVector4f::getZero(), m);
    }
    hkVector4fComparison mask[4];
    mask[0].set(hkVector4ComparisonMask::MASK_NONE);
    mask[1].set(hkVector4ComparisonMask::MASK_X);
    mask[2].set(hkVector4ComparisonMask::MASK_Z);
    mask[3].set(hkVector4ComparisonMask::MASK_XZ);
    const hkVector4f intToFloatScale = queryShape->m_intToFloatScale;
    hkTransformf queryToTarget;
    // Invert the rigid transform by rotating the negated translation.
    queryToTarget.getRotation()._setTranspose(targetToQuery.getRotation());
    hkVector4f tr;
    tr.setNeg<4>(targetToQuery.getTranslation());
    hkVector4f x;
    x.setBroadcast<0>(tr);
    x.mul(queryToTarget.getColumn(0));
    hkVector4f y;
    y.setBroadcast<1>(tr);
    y.mul(queryToTarget.getColumn(1));
    hkVector4f z;
    z.setBroadcast<2>(tr);
    z.mul(queryToTarget.getColumn(2));
    queryToTarget.getTranslation().setAdd(x, y);
    queryToTarget.getTranslation().add(z);
    while (const QuadTreeWalkerStackElement *leaf = quadTreeWalker.getNextLeafClosestPoint(
               *collector, targetHalfExtentsInQuerySpace, targetCenterInQuerySpace, intToFloatScale,
               *queryShapeInfo.m_shapeToWorld)) {
        hkVector4f vertices[4];
        for (int v = 0; v < 4; ++v) {
            vertices[v].setSelect(mask[v], leaf->m_aabb.m_max, leaf->m_aabb.m_min);
            vertices[v].setComponent<1>(quadTreeWalker.m_quad.m_heights.getComponent(v));
            vertices[v].mul(intToFloatScale);
        }
        hkUint16 queryShapeTag = quadTreeWalker.m_quad.m_shapeTag;
        hknpShapeQueryInfo queryChildShapeInfo;
        queryChildShapeInfo.m_body = queryShapeInfo.m_body;
        queryChildShapeInfo.m_rootShape = queryShapeInfo.m_rootShape;
        queryChildShapeInfo.m_parentShape = queryShape;
        queryChildShapeInfo.m_shapeKeyPath = queryShapeInfo.m_shapeKeyPath;
        queryChildShapeInfo.m_shapeToWorld = queryShapeInfo.m_shapeToWorld;
        queryChildShapeInfo.m_shapeKeyMask = nullptr;
        queryChildShapeInfo.m_shapeScaleMode = queryShapeInfo.m_shapeScaleMode;
        queryChildShapeInfo.m_shapeConvexRadius = queryShapeInfo.m_shapeConvexRadius;
        queryChildShapeInfo.m_shapeScale.setAll(1.0f);
        queryChildShapeInfo.m_shapeScaleOffset.setZero();
        queryChildShapeInfo.m_shapeIsScaled = 0;
        // First triangle of the cell.
        {
            unsigned key = (leaf->m_z << (queryShape->m_numBitsX + 1)) + 2 * leaf->m_x;
            queryChildShapeInfo.m_shapeKeyPath.appendSubKey(key, queryShape->m_numShapeKeyBits);
            hknpTriangleShape *queryTriangleShape = queryContext->m_queryTriangle;

            const hkVector4f flipVert = quadTreeWalker.m_quad.m_flip ? vertices[3] : vertices[2];
            queryTriangleShape->_setVertices(vertices[0], flipVert, vertices[1]);
            queryTriangleShape->m_convexRadius = queryShape->m_convexRadius;
            hknpQueryFilterData queryChildShapeFilterData = queryShapeFilterData;
            if (queryContext->m_shapeTagCodec)
                queryContext->m_shapeTagCodec->decode(queryShapeTag, hknpCollisionQueryType::CLOSEST_POINTS,
                                                      queryShapeInfo.m_body, queryShapeInfo.m_rootShape,
                                                      queryShape, queryChildShapeInfo.m_shapeKeyPath.m_key,
                                                      queryTriangleShape, &queryChildShapeFilterData);
            hknpClosestPointsQuery subQuery = query;
            subQuery.m_shape = queryTriangleShape;
            subQuery.m_filterData.m_materialId = queryChildShapeFilterData.m_materialId;
            subQuery.m_filterData.m_collisionFilterInfo = queryChildShapeFilterData.m_collisionFilterInfo;
            subQuery.m_filterData.m_userData = queryChildShapeFilterData.m_userData;
            if (targetShapeInfo.m_shapeIsScaled) {
                hkAabb queryAabb;
                queryTriangleShape->calcAabb(*queryShapeInfo.m_shapeToWorld, queryAabb);
                hkVector4f queryCenter, queryHalfExtents;
                queryAabb.getHalfExtents(queryHalfExtents);
                queryAabb.getCenter(queryCenter);
                hknpHeightFieldShape_getClosestPoints_1(queryContext, subQuery, queryChildShapeInfo, queryCenter, queryHalfExtents,
                              targetHeightfieldShape, query.m_filterData, targetShapeInfo, queryToTarget,
                              !queryAndTargetSwapped, collector);
            } else {
                hkAabb queryAabb;
                queryTriangleShape->calcAabb(queryToTarget, queryAabb);
                hkVector4f queryCenter, queryHalfExtents;
                queryAabb.getHalfExtents(queryHalfExtents);
                queryAabb.getCenter(queryCenter);
                hknpHeightFieldShape_getClosestPoints_0(queryContext, subQuery, queryChildShapeInfo, queryCenter, queryHalfExtents,
                              targetHeightfieldShape, query.m_filterData, targetShapeInfo, queryToTarget,
                              !queryAndTargetSwapped, collector);
            }
        }

        // Restore the parent key before appending the second triangle.
        {
            unsigned key = (leaf->m_z << (queryShape->m_numBitsX + 1)) + 2 * leaf->m_x + 1;
            queryChildShapeInfo.m_shapeKeyPath = queryShapeInfo.m_shapeKeyPath;
            queryChildShapeInfo.m_shapeKeyPath.appendSubKey(key, queryShape->m_numShapeKeyBits);
            hknpTriangleShape *queryTriangleShape = queryContext->m_queryTriangle;

            const hkVector4f flipVert = quadTreeWalker.m_quad.m_flip ? vertices[0] : vertices[1];
            queryTriangleShape->_setVertices(flipVert, vertices[2], vertices[3]);
            queryTriangleShape->m_convexRadius = queryShape->m_convexRadius;
            hknpQueryFilterData queryChildShapeFilterData = queryShapeFilterData;
            if (queryContext->m_shapeTagCodec)
                queryContext->m_shapeTagCodec->decode(queryShapeTag, hknpCollisionQueryType::CLOSEST_POINTS,
                                                      queryShapeInfo.m_body, queryShapeInfo.m_rootShape,
                                                      queryShape, queryChildShapeInfo.m_shapeKeyPath.m_key,
                                                      queryTriangleShape, &queryChildShapeFilterData);
            hknpClosestPointsQuery subQuery = query;
            subQuery.m_shape = queryTriangleShape;
            subQuery.m_filterData.m_materialId = queryChildShapeFilterData.m_materialId;
            subQuery.m_filterData.m_collisionFilterInfo = queryChildShapeFilterData.m_collisionFilterInfo;
            subQuery.m_filterData.m_userData = queryChildShapeFilterData.m_userData;
            if (targetShapeInfo.m_shapeIsScaled) {
                hkAabb queryAabb;
                queryTriangleShape->calcAabb(*queryShapeInfo.m_shapeToWorld, queryAabb);
                hkVector4f queryCenter, queryHalfExtents;
                queryAabb.getHalfExtents(queryHalfExtents);
                queryAabb.getCenter(queryCenter);
                hknpHeightFieldShape_getClosestPoints_1(queryContext, subQuery, queryChildShapeInfo, queryCenter, queryHalfExtents,
                              targetHeightfieldShape, query.m_filterData, targetShapeInfo, queryToTarget,
                              !queryAndTargetSwapped, collector);
            } else {
                hkAabb queryAabb;
                queryTriangleShape->calcAabb(queryToTarget, queryAabb);
                hkVector4f queryCenter, queryHalfExtents;
                queryAabb.getHalfExtents(queryHalfExtents);
                queryAabb.getCenter(queryCenter);
                hknpHeightFieldShape_getClosestPoints_0(queryContext, subQuery, queryChildShapeInfo, queryCenter, queryHalfExtents,
                              targetHeightfieldShape, query.m_filterData, targetShapeInfo, queryToTarget,
                              !queryAndTargetSwapped, collector);
            }
        }
    }
}
