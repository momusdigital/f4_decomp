// src: PC_PDB_2019 0x1417a06e0
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "types/hknpBodyIdBaseDiscriminant.h"

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (members and getKey only)
struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;

    __forceinline void getKey(unsigned short& key) const { key = m_key; }
    __forceinline void getKey(unsigned int& key) const { key = (m_key1 << 16) | m_key; }
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h (one static member)
class hkIntSpaceUtil
{
public:
    static __forceinline void convertIntToFloatAabbIntSpace(const hkAabb16& aabbI, hkAabb& aabbOut)
    {
        hkIntVector iZero; iZero.setZero();
        hkIntVector intAabb; intAabb.load<4>((const unsigned int*)&aabbI);
        hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
        hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);
        hkVector4f mi; iMi.convertS32ToF32(mi);
        hkVector4f ma; iMa.convertS32ToF32(ma);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h (members and the two used methods)
struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    __forceinline void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction);
    __forceinline hkSimdFloat32 getFraction() const { return m_direction.getComponent<3>(); }
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl
__forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl (setOriginDirection)
__forceinline void hkcdRay::setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, this);
    m_origin = origin;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (fraction read only, as the game reads it at this call site)
__forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4fParameter rayInvDirection, const hkAabb& aabb, const hkSimdFloat32& fraction)
{
    hkVector4f dNearTemp; dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp; dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear; dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar; dFar.setMax(dNearTemp, dFarTemp);
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);
    return nearMax.isLessEqual(farMin);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (a read-only fraction form of the ray-box intersection, written here)
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, const hkSimdFloat32& fraction)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fraction);
}

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h (members and the used inline members)
class hkMonitorStream
{
public:
    class TimerCommand
    {
    public:
        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;
        __forceinline void setTime() { m_time0 = (unsigned int)__rdtsc(); }
    };

    static __forceinline hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h (the scoped timer helper: its constructor and destructor)
class hkTimeFunctionHelper
{
public:
    __forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    __forceinline ~hkTimeFunctionHelper()
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
};

// src: PDB 1.10.155 (the discriminant of the material id handle)
struct hknpMaterialIdBaseDiscriminant {};

typedef hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> hknpMaterialId;

// src: PDB 1.10.155 (the query type enumeration with its enumerators)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

class hknpBody;
class hknpShape;
class hknpShapeKeyMask;
class hknpTriangleShape;

// src: PDB 1.10.155 (class layouts)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    void reset() { m_key = 0xffffffff; m_size = 0; }

    unsigned int m_key;
    int m_size;
};

// src: PDB 1.10.155 (the shape query info: its members at their offsets, the constructors and setFromInfo)
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    uint8_t unknown03c[4];
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo()
    {
        m_body = (const hknpBody*)0;
        m_rootShape = (const hknpShape*)0;
        m_shapeKeyPath.reset();
        m_parentShape = (const hknpShape*)0;
        m_shapeScale.setAll(1.0f);
        m_shapeToWorld = (const hkTransformf*)0;
        m_shapeKeyMask = (const hknpShapeKeyMask*)0;
        m_shapeScaleOffset.setZero();
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
    }

    hknpShapeQueryInfo(const hknpShapeQueryInfo* source) { setFromInfo(*source); }

    void setFromInfo(const hknpShapeQueryInfo& source)
    {
        m_body = source.m_body;
        m_rootShape = source.m_rootShape;
        m_parentShape = source.m_parentShape;
        m_shapeKeyPath = source.m_shapeKeyPath;
        m_shapeToWorld = source.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = source.m_shapeIsScaled;
        m_shapeScaleMode = source.m_shapeScaleMode;
        m_shapeScale = source.m_shapeScale;
        m_shapeScaleOffset = source.m_shapeScaleOffset;
        m_shapeConvexRadius = source.m_shapeConvexRadius;
    }
};

// src: PDB 1.10.155 (the query filter data: its members, the constructor and setFromBody)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    void setFromBody(const hknpBody& body);
};

// src: PDB 1.10.155 (the shape: the convex radius at its offset; the rest is a gap named by its offset)
class hknpShape
{
public:
    uint8_t unknown000[0x14];
    float m_convexRadius;
    uint8_t deleteThisReferencedObject[0x18];
};

// src: PDB 1.10.155 (the body: its members at their offsets)
class hknpBody
{
public:
    hkTransformf m_transform;
    uint8_t unknown040[4];
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    const hknpShape* m_shape;
    uint8_t unknown050[0x10];
    hknpBodyId m_id;
    uint8_t unknown064[0xc];
    hknpMaterialId m_materialId;
    uint8_t unknown072[0x16];
    hkPadSpu<unsigned __int64> m_userData;
};

// src: PDB 1.10.155 (setFromBody)
inline void hknpQueryFilterData::setFromBody(const hknpBody& body)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
}

// src: PDB 1.10.155 (the collision filter: the two isCollisionEnabled overloads)
class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void filterBodyPairs();
    virtual void unknown028();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId queryBodyId, hknpBodyId targetBodyId) const;
};

// src: PDB 1.10.155 (the shape tag codec: overrideInitialFilterData)
class hknpShapeTagCodec
{
public:
    virtual ~hknpShapeTagCodec();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* targetShape, hknpQueryFilterData* targetShapeFilterData) const;
};

// src: PDB 1.10.155 (the collector: the early-out threshold at its offset)
class hknpCollisionQueryCollector
{
public:
    uint8_t unknown000[0x10];
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (the query context: its members)
struct hknpCollisionQueryContext
{
    const class hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (the query: the filter, the filter data and the level of detail)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
    uint8_t unknown019[7];
};

// src: PDB 1.10.155 (the shape cast query: its members)
struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
    uint8_t unknown078[8];
};

// src: PDB 1.10.155 (the dispatcher base: castShape)
class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.inl (setEOT)
inline __forceinline void hknpShapeQueryInterface_setEOT(const hkSimdFloat32& maxFractionOrDistance, hkSimdFloat32* collectorEOT)
{
    collectorEOT->setMin(*collectorEOT, maxFractionOrDistance);
}

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.h (castShape, the timed cast helper)
class hknpShapeQueryInterface
{
public:
    static __forceinline void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) // inlined at its call site, as in the game
    {
        hkMonitorStream* _timerStreamPtr129 = hkMonitorStream::getInstancePtr();
        if (_timerStreamPtr129->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr129->getEnd());
            h->m_commandAndMonitor = "TtCastShape";
            h->setTime();
            _timerStreamPtr129->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper timerHelper(_timerStreamPtr129);

        hkTransformf queryShapeToWorldFullTransform = *queryShapeInfo.m_shapeToWorld;
        queryShapeToWorldFullTransform.getTranslation()._setTransformedPos(*targetShapeInfo.m_shapeToWorld, query.m_ray.m_origin);

        hknpShapeQueryInfo queryShapeInfoWithFullTransform(&queryShapeInfo);
        queryShapeInfoWithFullTransform.m_shapeToWorld = &queryShapeToWorldFullTransform;

        hknpShapeQueryInterface_setEOT(query.m_ray.getFraction(), &collector->m_earlyOutThreshold);

        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);

        queryContext->m_dispatcher->castShape(queryContext, query, queryShapeInfoWithFullTransform, &targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, false, collector, startCollector);
    }
};

// src: PDB 1.10.155 (the hybrid tree: the leaf data with its box count, age and boxes)
template <typename AabbTreeNodeIndex, typename AabbTreeLeafIndex, typename AabbTreeBox>
class hknpHybridAabbTree
{
public:
    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        uint8_t unknown008[8];
        AabbTreeBox m_aabbs[31];
    };
};

// src: PDB 1.10.155 (the in-place triangle shape: its size; the rest is a gap named by its offset)
struct hknpInplaceTriangleShape
{
    uint8_t unknown000[0xf0];
};

namespace
{
    // src: PDB 1.10.155 (the visitor: its members and visit)
    class ShapeCastVisitor
    {
    public:
        hkVector4f m_queryStartPoint;
        hkVector4f m_queryDirection;
        hkVector4f m_halfExtentInTreeSpace;
        hkSimdFloat32 m_hitFraction;
        hknpInplaceTriangleShape m_queryTriangle;
        hknpInplaceTriangleShape m_targetTriangle;
        hknpCollisionQueryContext m_queryContext;
        hknpShapeCastQuery m_localQuery;
        const hkcdRay& m_rayInTreeSpace;
        const hknpBody* m_bodies;
        hknpCollisionQueryCollector* m_collector;
        hknpCollisionQueryCollector* m_startCollector;
        hknpShapeQueryInfo m_queryShapeInfo;

        void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData& leafData);
    };
}

void ShapeCastVisitor::visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData& leafData)
{
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;

    const int numAabbs = leafData.m_numAabbs; // Q14: the number of boxes in this leaf, kept for the bytes (the PDB lists no such local); 1568 B with it (exact), 1566 B without it with 264 bytes differing
    for (int aabbIndex = 0; aabbIndex < numAabbs; ++aabbIndex)
    {
        const hkAabb16& aabb16 = leafData.m_aabbs[aabbIndex];

        hkAabb nodeAabbInTreeSpace;
        hkIntSpaceUtil::convertIntToFloatAabbIntSpace(aabb16, nodeAabbInTreeSpace);
        nodeAabbInTreeSpace.m_min.sub(m_halfExtentInTreeSpace);
        nodeAabbInTreeSpace.m_max.add(m_halfExtentInTreeSpace);

        if (!hkcdIntersectRayAabb(m_rayInTreeSpace, nodeAabbInTreeSpace, m_collector->m_earlyOutThreshold))
        {
            continue;
        }

        unsigned int targetBodyId;
        aabb16.getKey(targetBodyId);
        const hknpBody* body = &m_bodies[targetBodyId];
        const hknpBody* queryBody = m_localQuery.m_body;

        if (queryBody && (body->m_id == queryBody->m_id))
        {
            continue;
        }

        if (m_localQuery.m_filter)
        {
            if (queryBody && !m_localQuery.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, queryBody->m_id, body->m_id))
            {
                continue;
            }
            if (!m_localQuery.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, m_localQuery.m_filterData, *body))
            {
                continue;
            }
        }

        hkVector4f queryStartTargetSpace;
        queryStartTargetSpace._setTransformedInversePos(body->m_transform, m_queryStartPoint);
        hkVector4f queryDirTargetSpace;
        queryDirTargetSpace._setRotatedInverseDir(body->m_transform.getRotation(), m_queryDirection);
        m_localQuery.m_ray.setOriginDirection(queryStartTargetSpace, queryDirTargetSpace, m_hitFraction);

        const hknpShape* targetShape = body->m_shape;
        targetShapeFilterData.setFromBody(*body);
        m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST, body, targetShape, &targetShapeFilterData);

        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_body = body;
        targetShapeInfo.m_shapeToWorld = &body->m_transform;
        targetShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;

        hknpShapeQueryInterface::castShape(&m_queryContext, m_localQuery, m_queryShapeInfo, *targetShape, targetShapeFilterData, targetShapeInfo, m_collector, m_startCollector);

        m_hitFraction = m_collector->m_earlyOutThreshold;
    }
}
