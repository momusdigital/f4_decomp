// src: PC_PDB_2019 0x141604dd0
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkRefCountedProperties.h"

extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
extern const hkVector4f g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0, g_vectorfConstants_38_m128_f32_0;
extern const float real_3fb33333;

// Partial layouts from PC_PDB_2019. Virtual function names and enum values inferred.
class hkcdVertex : public hkVector4f {};
template<class T> struct hkRelArray {
    hkUint16 m_size, m_offset;
    __forceinline T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
    __forceinline const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
};

namespace hkcdGsk {
    enum GetClosestPointStatus { LAST_USABLE = 4 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        unsigned m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        float m_terminationGrowthRate;
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA, m_pointAinA;
    };
    struct Cache {
        unsigned char m_vertexIds[4], m_dimAb;
    };
    GetClosestPointStatus getClosestPoint(const hkcdVertex*, int, const hkcdVertex*, int,
        const GetClosestPointInput&, Cache* __restrict, GetClosestPointOutput&);
}

struct hknpShape : hkReferencedObject {
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    hkUint64 pad28;
};

struct __declspec(align(16)) hknpConvexShape : hknpShape {
    hkRelArray<hkcdVertex> m_vertices;
    hkUint8 pad34[12];
};

struct hknpConvexPolytopeShape : hknpConvexShape {
    hkRelArray<hkVector4f> m_planes;
    hkUint8 pad44[12];
};

struct hknpTriangleShape : hknpConvexPolytopeShape {
    __forceinline void setVertices(const hkcdVertex* v) {
        hkcdVertex* verts = m_vertices.begin();
        hkVector4f* planes = m_planes.begin();
        hkVector4f ab, ac, plane;
        ab.setSub(v[1], v[0]);
        ac.setSub(v[2], v[0]);
        plane.setCross(ab, ac);
        hkSimdFloat32 zero;
        zero.setZero();
        const hkSimdFloat32 inv = plane.lengthInverse<3>();
        plane.setW(zero - plane.dot<3>(v[0]));
        plane.mul(inv);
        verts[0] = v[0];
        verts[1] = v[1];
        verts[2] = v[2];
        verts[3] = v[0];
        verts[0].setInt24W(0);
        verts[1].setInt24W(1);
        verts[2].setInt24W(2);
        verts[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }
};

struct hknpExternMeshShapeGeometry {
    struct Methods {
        void* base[5];
        void (*getTriangle)(const hknpExternMeshShapeGeometry*, int, hkcdVertex*);
        hkUint16 (*getShapeTag)(const hknpExternMeshShapeGeometry*, int);
    }* methods;
    hkUint64 pad08;
};

class hknpExternMeshShapeData;
struct hknpExternMeshShape : hknpShape {
    hkUint8 pad30[48];
    const hknpExternMeshShapeGeometry* m_geometry;
    hknpExternMeshShapeData* m_boundingVolumeData;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
    __forceinline hknpBodyId() : hkHandle(0x7fffffff) {}
};

struct hknpBody {
    hkTransformf m_transform;
    hkUint8 pad40[32];
    hknpBodyId m_id;
    hkUint8 pad64[44];
};

struct hknpShapeKeyPath {
    unsigned int m_key;
    int m_size;

    __forceinline void reset() {
        m_key = 0xffffffff;
        m_size = 0;
    }

    __forceinline hknpShapeKeyPath() { reset(); }

    __forceinline unsigned int makeKey(unsigned int subKey, int numBits) const {
        const int size = m_size + numBits;
        unsigned int shiftedSubkey = ((subKey + 1) << (sizeof(unsigned int) * 8 - (unsigned int)size)) - 1;
        unsigned int maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
        return maskedOldKey | shiftedSubkey;
    }

    __forceinline void appendSubKey(unsigned int subKey, int numBits) {
        const int size = m_size + numBits;
        m_key = makeKey(subKey, numBits);
        m_size = size;
    }
};

struct hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline void setFromInfo(const hknpShapeQueryInfo& other) {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = other.m_shapeKeyMask;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo* other) { setFromInfo(*other); }
};

struct hknpQueryFilterData {
    hkUint16 m_materialId;
    unsigned m_collisionFilterInfo;
    hkUint64 m_userData;
    __forceinline hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpShapeTagCodec {
    struct Methods {
        void* base[5];
        void (*decode)(const hknpShapeTagCodec*, hkUint16, int, const hknpBody*, const hknpShape*,
                       const hknpShape*, unsigned, const hknpShape*, hknpQueryFilterData*);
    }* methods;
    hkUint8 pad08[16];
};

class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
};

enum { CLOSEST_POINTS = 4 };
struct hknpCollisionFilter {
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape *m_rootShape, *m_parentShape;
        unsigned m_shapeKey;
        const hknpShape* m_shape;
    };
    struct Methods {
        void* base[5];
        bool (*isCollisionEnabled)(const hknpCollisionFilter*, int, bool, const FilterInput&, const FilterInput&);
    }* methods;
};

struct hknpClosestPointsQuery {
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hkUint16 m_shapeMaterialId;
        unsigned m_shapeKey, m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
        __forceinline BodyInfo() : m_bodyId(), m_shapeMaterialId(0xffff), m_shapeKey(~0u),
                                  m_shapeCollisionFilterInfo(0), m_shapeUserData(0) {}
        __forceinline void set(const hknpShapeQueryInfo& info, const hknpQueryFilterData& filter) {
            m_bodyId = info.m_body ? info.m_body->m_id : hknpBodyId();
            m_shapeKey = info.m_shapeKeyPath.m_key;
            m_shapeMaterialId = filter.m_materialId;
            m_shapeCollisionFilterInfo = filter.m_collisionFilterInfo;
            m_shapeUserData = filter.m_userData;
        }
    };
    hkVector4f m_position, m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo, m_hitBodyInfo;
    unsigned int m_queryType;
    unsigned m_hitResult;
    __forceinline void setHit(const hkTransformf& world, const hkVector4f& position, const hkVector4f& normal) {
        m_position._setTransformedPos(world, position);
        m_normal._setRotatedDir(world.getRotation(), normal);
    }
    __forceinline hknpCollisionResult() : m_queryType(CLOSEST_POINTS), m_hitResult(0) {
        m_position.setZero();
        m_normal.setZero();
    }
};

struct hknpCollisionQueryCollector {
    struct Methods {
        void* base[3];
        void (*addHit)(hknpCollisionQueryCollector*, const hknpCollisionResult&);
    }* methods;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

static_assert(sizeof(hknpShapeQueryInfo) == 96 && sizeof(hknpCollisionFilter::FilterInput) == 56, "query");
static_assert(offsetof(hknpTriangleShape, m_planes) == 64 && offsetof(hknpTriangleShape, m_vertices) == 48, "triangle");
static_assert(sizeof(hknpTriangleShape) == 80 && sizeof(hknpExternMeshShape) == 112 && sizeof(hknpBody) == 144, "shape");
static_assert(sizeof(hkcdGsk::GetClosestPointInput) == 112 && sizeof(hkcdGsk::Cache) == 5, "GSK");
static_assert(sizeof(hknpCollisionResult) == 96 && sizeof(hknpClosestPointsQuery) == 56, "result");

namespace hknpExternMeshShapeInternals {

struct BaseQuery {
    const hknpExternMeshShape* m_targetShape;
};

struct GetClosestPointsToConvexQueryBase : BaseQuery {
    hknpCollisionQueryContext* m_queryContext;
    const hknpClosestPointsQuery* m_query;
    const hknpConvexShape* m_queryShape;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hkTransformf m_queryToTarget;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    bool m_isPoint;
    unsigned processLeaf(int leafShapeKey);
};

static_assert(sizeof(GetClosestPointsToConvexQueryBase) == 160, "base");

static __forceinline void scaleVertices(const hkcdVertex*& in, int count, const hknpShapeQueryInfo& info) {
    if (!info.m_shapeIsScaled) return;
    hkcdVertex* scaled = hkAllocateStack<hkcdVertex>(count);
    for (int i = 0; i < count; ++i) {
        const hkcdVertex& v = in[i];
        hkVector4f pos;
        pos.setMul(v, info.m_shapeScale);
        pos.add(info.m_shapeScaleOffset);
        // The original vertex ID is stored in W.
        scaled[i].setXYZ_W(pos, v);
    }
    in = scaled;
}

// Use a single reciprocal estimate, then clear lanes with a zero divisor.
static __forceinline void divideOrZero(hkSimdFloat32& out, const hkSimdFloat32& x, const hkSimdFloat32& y, const __m128& zero) {
    out.m_real = _mm_mul_ps(x.m_real, _mm_rcp_ps(y.m_real));
    const hkVector4fComparison zeroMask = hkVector4fComparison::convert(_mm_cmpeq_ps(y.m_real, zero));
    out.zeroIfTrue(zeroMask);
}

static __forceinline void divideOrZero(hkVector4f& out, const hkVector4f& x, const hkVector4f& y, const __m128& zero) {
    out.m_quad = _mm_mul_ps(x.m_quad, _mm_rcp_ps(y.m_quad));
    const hkVector4fComparison zeroMask = hkVector4fComparison::convert(_mm_cmpeq_ps(y.m_quad, zero));
    out.zeroIfTrue(zeroMask);
}

static __forceinline void hkcdPointTriangleProject(const hkVector4f& p, const hkcdVertex* v, hkVector4f& closest) {
    hkVector4f lo, hi;
    lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_38_m128_f32_0);
    hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0);

    hkVector4f e0, e1, e2, d0, d1, d2;
    e0.setSub(v[1], v[0]);
    e1.setSub(v[2], v[1]);
    e2.setSub(v[0], v[2]);
    d0.setSub(p, v[0]);
    d1.setSub(p, v[1]);
    d2.setSub(p, v[2]);

    hkVector4f n, c0, c1, c2, side;
    n.setCross(e0, e1);
    c0.setCross(e0, d0);
    c1.setCross(e1, d1);
    c2.setCross(e2, d2);
    hkVector4fUtil::dot3_1vs3(n, c0, c1, c2, side);
    const __m128 zero = _mm_setzero_ps();
    if (side.greater(lo).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        // Project onto the face when the point lies inside all three edges.
        hkSimdFloat32 t;
        divideOrZero(t, n.dot<3>(d0), n.lengthSquared<3>(), zero);
        closest.setSubMul(p, n, t);
    } else {
        // Otherwise clamp the three edge projections and choose the closest.
        hkVector4f lengths, dots, ts;
        hkVector4fUtil::dot3_3vs3(e0, e0, e1, e1, e2, e2, lengths);
        hkVector4fUtil::dot3_3vs3(d0, e0, d1, e1, d2, e2, dots);
        divideOrZero(ts, dots, lengths, zero);
        ts.setClamped(ts, lo, hi);
        d0.subMul(e0, ts.getComponent<0>());
        d1.subMul(e1, ts.getComponent<1>());
        d2.subMul(e2, ts.getComponent<2>());
        hkVector4f best;
        best.setSelect(d0.lengthSquared<3>().less(d1.lengthSquared<3>()), d0, d1);
        best.setSelect(best.lengthSquared<3>().less(d2.lengthSquared<3>()), best, d2);
        closest.setSub(p, best);
    }
}

template<bool Point>
static __forceinline void getClosestPointsWithScale(
        const hkcdVertex* verts, int nVerts, const hkcdVertex* target, const hkTransformf& transform,
        const hknpShapeQueryInfo& queryInfo, const hknpShapeQueryInfo& targetInfo,
        const hknpQueryFilterData& queryFilter, const hknpQueryFilterData& targetFilter,
        hknpCollisionQueryCollector* collector) {
    const int count = Point ? 1 : nVerts;
    const int numTarget = Point ? 3 : 4;
    const hkcdVertex* query = verts;
    scaleVertices(query, count, queryInfo);
    scaleVertices(target, numTarget, targetInfo);

    // The mesh is shape A in the closest-point calculation.
    const float radA = targetInfo.m_shapeConvexRadius;
    const float radB = queryInfo.m_shapeConvexRadius;
    const hkSimdFloat32 radiusA = hkSimdFloat32::fromFloat(radA);
    const hkSimdFloat32 radiusB = hkSimdFloat32::fromFloat(radB);
    const hkSimdFloat32 radiusSum = radiusB + radiusA;
    hkSimdFloat32 distance = collector->m_earlyOutThreshold;
    hkVector4f position, normal;
    normal.setZero();
    position.setZero();

    bool found;
    if (!Point) {
        hkcdGsk::GetClosestPointInput input;
        input.m_handlePenetration = 1;
        input.m_terminationGrowthRate = real_3fb33333;
        input.m_coreCollisionTolerance = hkSimdFloat32::convert(g_vectorfConstants_33_m128_f32_0.m_quad);
        input.m_aTb = transform;
        hkcdGsk::Cache cache = {{0, 0, 0, 0}, 0x41};
        hkcdGsk::GetClosestPointOutput output;
        hkcdGsk::GetClosestPointStatus status = hkcdGsk::getClosestPoint(
            target, numTarget, query, count, input, &cache, output);
        hkSimdFloat32 d;
        d.setSub(output.m_distance, radiusSum);
        if (status <= hkcdGsk::LAST_USABLE && d.isLess(distance)) {
            position.setSubMul(output.m_pointAinA, output.m_normalInA, radiusA);
            normal.setNeg<4>(output.m_normalInA);
            found = true;
            distance = d;
        } else {
            found = false;
        }
    } else {
        hkVector4f p, closest, dir;
        p._setTransformedPos(transform, query[0]);
        hkcdPointTriangleProject(p, target, closest);
        dir.setSub(p, closest);
        hkSimdFloat32 d = dir.normalizeWithLength<3>() - radiusSum;
        if (d.isLess(distance)) {
            normal = dir;
            position.setAddMul(closest, dir, radiusA);
            distance = d;
            found = true;
        } else {
            found = false;
        }
    }

    if (targetInfo.m_shapeIsScaled != 0) hkDeallocateStack(const_cast<hkcdVertex*>(target), numTarget);
    if (queryInfo.m_shapeIsScaled) hkDeallocateStack(const_cast<hkcdVertex*>(query), count);

    if (found) {
        hknpCollisionResult result;
        result.m_fraction = distance.getReal();
        result.setHit(*targetInfo.m_shapeToWorld, position, normal);
        result.m_queryBodyInfo.set(queryInfo, queryFilter);
        result.m_hitBodyInfo.set(targetInfo, targetFilter);
        collector->methods->addHit(collector, result);
    }
}

unsigned GetClosestPointsToConvexQueryBase::processLeaf(int leafShapeKey) {
    hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
    hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
    hknpShapeKeyPath leafPath = targetChildShapeInfo.m_shapeKeyPath;
    leafPath.appendSubKey(leafShapeKey, m_targetShape->m_numShapeKeyBits);
    targetChildShapeInfo.m_shapeKeyPath = leafPath;

    hkcdVertex vertices[4];
    const hknpExternMeshShapeGeometry* geometry = m_targetShape->m_geometry;
    geometry->methods->getTriangle(geometry, leafShapeKey, vertices);
    for (uint32_t i = 0; i < 3; ++i)
        vertices[i].setInt24W(i);
    vertices[3] = vertices[0];  // Pad the GSK input to four vertices.

    if (m_queryContext->m_shapeTagCodec) {
        geometry = m_targetShape->m_geometry;
        hkUint16 targetShapeTag = geometry->methods->getShapeTag(geometry, leafShapeKey);
        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->setVertices(vertices);
        targetTriangleShape->m_convexRadius = m_targetShape->m_convexRadius;
        m_targetShapeTagCodec->methods->decode(m_targetShapeTagCodec, targetShapeTag, CLOSEST_POINTS,
            m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_targetShape,
            leafPath.m_key, targetTriangleShape, &targetChildShapeFilterData);

        if (m_query->m_filter) {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData.m_materialId = m_query->m_filterData.m_materialId;
            shapeFilterInputA.m_filterData.m_collisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
            shapeFilterInputA.m_filterData.m_userData = m_query->m_filterData.m_userData;
            shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
            shapeFilterInputA.m_shape = m_queryShape;

            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData.m_materialId = targetChildShapeFilterData.m_materialId;
            shapeFilterInputB.m_filterData.m_collisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
            shapeFilterInputB.m_filterData.m_userData = targetChildShapeFilterData.m_userData;
            shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape = m_targetShape;
            shapeFilterInputB.m_shapeKey = leafPath.m_key;
            shapeFilterInputB.m_shape = targetTriangleShape;
            if (!m_query->m_filter->methods->isCollisionEnabled(
                    m_query->m_filter, CLOSEST_POINTS,
                    !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB)) {
                return 1;
            }
        }
    }

    if (m_isPoint) {
        getClosestPointsWithScale<true>(
            m_queryShape->m_vertices.begin(), 1, vertices, m_queryToTarget,
            hknpShapeQueryInfo(m_queryShapeInfo), targetChildShapeInfo,
            m_query->m_filterData, targetChildShapeFilterData, m_collector);
    } else {
        getClosestPointsWithScale<false>(
            m_queryShape->m_vertices.begin(), m_queryShape->m_vertices.m_size, vertices, m_queryToTarget,
            hknpShapeQueryInfo(m_queryShapeInfo), targetChildShapeInfo,
            m_query->m_filterData, targetChildShapeFilterData, m_collector);
    }
    return 1;
}
}  // namespace hknpExternMeshShapeInternals
