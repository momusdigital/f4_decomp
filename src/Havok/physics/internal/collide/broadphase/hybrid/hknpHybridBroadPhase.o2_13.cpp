// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include "hkcdRay.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdPair.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpCollisionQueryDispatcherBase.h"

// @f4 0x1417a0130  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:54
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_RayCastVisitor_visit {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    // Each timestamp advances the stream by one complete timer command.
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->m_time0 = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() { return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance)); }
};

template <class I, class D, class Bounds> class hknpHybridAabbTree {
  public:
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        __declspec(align(16)) Bounds m_aabbs[31];
    };
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    hkBool32 isAddedToWorld() const { return m_broadPhaseId + 1u; }
    hknpMaterialId m_materialId;
    char motionProperties[22];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    void setFromBody(const hknpBody &body) {
        m_materialId = body.m_materialId;
        m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_userData = body.m_userData;
    }
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQueryType {
    enum Enum { CAST_RAY = 1 };
};
class hknpWorld;
class hknpCollisionFilter : public hkReferencedObject {
  public:
    struct FilterInput;
    virtual int filterBodyPairs(const hknpWorld &, hknpBodyIdPair *, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &,
                                    const hknpBody &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput &,
                                    const FilterInput &) const;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpRayCastQuery : hknpCollisionQuery {
    static __forceinline void setOriginDirection(hkcdRay &ray, const hkVector4f &start,
                                                 const hkVector4f &direction, const hkSimdFloat32 &fraction) {
        hkVector4f dir;
        dir.setXYZ_W(direction, fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        ray.m_direction = dir;
        ray.m_invDirection = inv;
        ray.m_origin = start;
    }
    hkcdRay m_ray;
    unsigned m_flags;
};
class hknpShapeTagCodec : public hkReferencedObject {
  public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *,
                                           hknpQueryFilterData *) const;
};
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
extern const hkVector4f xmm_3f8000003f8000003f8000003f800000;
struct hknpShapeQueryInfo {
    const hknpBody *m_body;
    const hknpShape *m_rootShape, *m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf *m_shapeToWorld;
    const struct hknpShapeKeyMask *m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    unsigned m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo() {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeScale = xmm_3f8000003f8000003f8000003f800000;
        m_shapeScaleOffset.setZero();
        m_shapeConvexRadius = 0.0f;
    }
};
class hknpCollisionQueryCollector : public hkBaseObject {
  public:
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult &);
    virtual bool hasHit() const;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
struct hkcdGsk {
    struct Cache;
};
template <class T> class hkBlockStream {
  public:
    class Writer;
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
  public:
    enum ScaleMode { Surface, Vertices };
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
    virtual void castRay(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpQueryFilterData &,
                         const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
};


struct hknpShapeQueryInterface {
    static __forceinline void castRay(hknpCollisionQueryContext *context, const hknpRayCastQuery &query,
                                      const hknpShape *shape, const hknpQueryFilterData &targetFilter,
                                      const hknpShapeQueryInfo &targetInfo,
                                      hknpCollisionQueryCollector *collector) {
        hkMonitorStream &monitor = hkMonitorStream::getInstance();
        monitor.timer("TtCastRay");
        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
                                              query.m_ray.m_direction.getComponent<3>());
        shape->castRay(context, query, targetFilter, targetInfo, collector);
        monitor.timer(str_Et);
    }
};

struct RayCastVisitor {
    hkVector4f m_rayStartPoint, m_rayDirection;
    hkSimdFloat32 m_hitFraction;
    unsigned m_stopAtFirstHit;
    hknpInplaceTriangleShape m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    hknpRayCastQuery m_targetQuery;
    const hkcdRay &m_rayInTreeSpace;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector;
    bool visit(const BroadPhaseTree::LeafData &leafData);
};

struct hkFourTransposedPointsf {
    hkVector4f m_x, m_y, m_z;
};

static __forceinline void convert4IntToFloatAabbIntSpaceTransposed(const hkAabb16 *boxes, hkFourTransposedPointsf &low,
                                       hkFourTransposedPointsf &high) {
    hkIntVector a, b, c, d, lo01, hi01, lo23, hi23;
    a.load<4>(reinterpret_cast<const hkUint32 *>(&boxes[0]));
    b.load<4>(reinterpret_cast<const hkUint32 *>(&boxes[1]));
    c.load<4>(reinterpret_cast<const hkUint32 *>(&boxes[2]));
    d.load<4>(reinterpret_cast<const hkUint32 *>(&boxes[3]));

    lo01.setMergeHead16(a, b);
    lo23.setMergeHead16(c, d);
    hkIntVector loXY, loZ;
    loXY.setMergeHead32(lo01, lo23);
    loZ.setMergeTail32(lo01, lo23);
    hkIntVector loXExpanded;
    loXExpanded.setConvertLowerU16ToU32(loXY);
    loXExpanded.convertS32ToF32(low.m_x);
    hkIntVector loYExpanded;
    loYExpanded.setConvertUpperU16ToU32(loXY);
    loYExpanded.convertS32ToF32(low.m_y);
    hkIntVector loZExpanded;
    loZExpanded.setConvertLowerU16ToU32(loZ);
    loZExpanded.convertS32ToF32(low.m_z);

    hi01.setMergeTail16(a, b);
    hi23.setMergeTail16(c, d);
    hkIntVector hiXY, hiZ;
    hiXY.setMergeHead32(hi01, hi23);
    hiZ.setMergeTail32(hi01, hi23);
    hkIntVector hiXExpanded;
    hiXExpanded.setConvertLowerU16ToU32(hiXY);
    hiXExpanded.convertS32ToF32(high.m_x);
    hkIntVector hiYExpanded;
    hiYExpanded.setConvertUpperU16ToU32(hiXY);
    hiYExpanded.convertS32ToF32(high.m_y);
    hkIntVector hiZExpanded;
    hiZExpanded.setConvertLowerU16ToU32(hiZ);
    hiZExpanded.convertS32ToF32(high.m_z);
}

static __forceinline int intersectFour(hkFourTransposedPointsf &a, hkFourTransposedPointsf &b, const hkcdRay &ray,
                                       hkSimdFloat32Parameter maxFraction) {

    hkVector4f originX;
    originX.setBroadcast<0>(ray.m_origin);
    hkVector4f originY;
    originY.setBroadcast<1>(ray.m_origin);
    hkVector4f originZ;
    originZ.setBroadcast<2>(ray.m_origin);
    a.m_y.sub(originY);
    a.m_x.sub(originX);
    a.m_z.sub(originZ);
    b.m_y.sub(originY);
    b.m_x.sub(originX);
    b.m_z.sub(originZ);

    hkVector4f invDirectionX;
    invDirectionX.setBroadcast<0>(ray.m_invDirection);
    hkVector4f invDirectionY;
    invDirectionY.setBroadcast<1>(ray.m_invDirection);
    hkVector4f invDirectionZ;
    invDirectionZ.setBroadcast<2>(ray.m_invDirection);
    a.m_y.mul(invDirectionY);
    a.m_x.mul(invDirectionX);
    a.m_z.mul(invDirectionZ);
    b.m_y.mul(invDirectionY);
    b.m_x.mul(invDirectionX);
    b.m_z.mul(invDirectionZ);

    hkVector4f nearX, nearY, nearZ, farX, farY, farZ;
    nearX.setMin(a.m_x, b.m_x);
    nearY.setMin(a.m_y, b.m_y);
    nearZ.setMin(a.m_z, b.m_z);
    farX.setMax(a.m_x, b.m_x);
    farY.setMax(a.m_y, b.m_y);
    farZ.setMax(a.m_z, b.m_z);
    nearX.setMax(nearX, hkVector4f::getConstant<HK_QUADREAL_0>());
    hkVector4f fraction;
    fraction.setAll(maxFraction);
    farX.setMin(farX, fraction);
    nearY.setMax(nearY, nearZ);
    nearX.setMax(nearX, nearY);
    farY.setMin(farY, farZ);
    farX.setMin(farX, farY);
    return nearX.lessEqual(farX).getMask();
}

// src: PC_PDB_2019 0x1417a0130
bool RayCastVisitor::visit(const BroadPhaseTree::LeafData &leafData) {
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;
    const int numNodesInLeaf = leafData.m_numAabbs;
    // Visit the last packet first, then scan the remaining boxes from the start of the leaf.
    int l = hkMath::max2(numNodesInLeaf - 4, 0);
    for (int k = 0; k < numNodesInLeaf; k += 4) {
        hkFourTransposedPointsf lower, upper;
        convert4IntToFloatAabbIntSpaceTransposed(&leafData.m_aabbs[l], lower, upper);
        int mask = intersectFour(lower, upper, m_rayInTreeSpace, m_hitFraction);
        if (mask) {
            for (int m = 0; m < 4; mask >>= 1, ++m) {
                if (!(mask & 1) || m >= numNodesInLeaf - k)
                    continue;
                const hkAabb16 &box = leafData.m_aabbs[l + m];
                const hknpBody &body = m_bodies[(unsigned(box.m_key1) << 16) | box.m_key];
                if (!body.isAddedToWorld())
                    continue;
                if (m_targetQuery.m_filter &&
                    !m_targetQuery.m_filter->isCollisionEnabled(hknpCollisionQueryType::CAST_RAY,
                                                                m_targetQuery.m_filterData, body))
                    continue;
                hkVector4f startBodySpace, dirBodySpace;
                startBodySpace._setTransformedInversePos(body.m_transform, m_rayStartPoint);
                dirBodySpace._setRotatedInverseDir(body.m_transform.getRotation(), m_rayDirection);
                hknpRayCastQuery::setOriginDirection(m_targetQuery.m_ray, startBodySpace, dirBodySpace, m_hitFraction);
                const hknpShape *targetShape = body.m_shape;
                targetShapeInfo.m_body = &body;
                targetShapeInfo.m_rootShape = targetShape;
                targetShapeInfo.m_shapeToWorld = &body.m_transform;
                targetShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;
                targetShapeFilterData.setFromBody(body);
                m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::CAST_RAY, &body,
                                                                          targetShape, &targetShapeFilterData);
                hknpShapeQueryInterface::castRay(&m_queryContext, m_targetQuery, targetShape, targetShapeFilterData, targetShapeInfo,
                                                 m_collector);
                m_hitFraction = m_collector->m_earlyOutThreshold;
                if (m_stopAtFirstHit && m_collector->hasHit())
                    return false;
            }
        }
        l = k;
    }
    return true;
}
}   // namespace ns_RayCastVisitor_visit
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
