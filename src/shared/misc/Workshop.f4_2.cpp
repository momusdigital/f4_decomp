// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "shared/NiQuaternion.h"
#include "TESObjectREFR.h"
#include "hknpCollisionTypes.h"
#include "shared/CFilter.h"
#include "hkcdRay.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/BSTArrayIteratorBase.h"
#include "types/bhkNPCollisionObject.h"

// @f4 0x140216f00  shared/misc/Workshop.cpp:11287
namespace ns_Workshop_lambda_e30d1162_operator_call {
// Set while this thread already holds the physics world's lock.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Scale from game units to Havok units.
extern "C" const float fBS2HkScaleSC_Workshop;
// Radius of the query triangle.
extern "C" const float real_3c23d70a;
// Collision filter info used by the ground query.
extern "C" const unsigned int hknpBSCustomCollisionFilter_QueryFilterValueSC;


// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld
{
public:
    void markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

// src: PC_PDB_2019 (bhkWorld)
class bhkWorld
{
public:
    void* pVTable;
    char cPad08[0x58];
    hknpBSWorld* spWorldNP;
};

// src: PC_PDB_2019 (hknpTriangleShape)
class hknpTriangleShape : public hkReferencedObject
{
public:
    static hknpTriangleShape* createEmptyTriangleShape(float radius);
    void setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c);
};

// src: PC_PDB_2019 (hknpCollisionFilter)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type
    {
        TYPE_UNKNOWN,
        TYPE_CONSTRAINT,
        TYPE_GROUP,
        TYPE_PAIR,
        TYPE_USER
    };

    hknpCollisionFilter(Type aType) : m_type(static_cast<unsigned char>(aType)) {}
    virtual ~hknpCollisionFilter() {}

    unsigned char m_type;
};


// src: PC_PDB_2019 (hknpBSCustomCollisionFilter)
class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    hknpBSCustomCollisionFilter(unsigned __int64 aCollideAgainstLayers, unsigned int auiFilter)
        : hknpCollisionFilter(TYPE_USER), CollideAgainstLayers(aCollideAgainstLayers), IgnoreNoCollisionFlag(false)
    {
        CustomFilter.uiFilter = auiFilter;
    }
    virtual ~hknpBSCustomCollisionFilter() {}

    unsigned __int64 CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;
};

// src: PC_PDB_2019 (hknpQueryFilterData)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xFFFF), m_collisionFilterInfo(0), m_userData(0) {}

    unsigned short m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

// src: PC_PDB_2019 (hknpCollisionQuery)
struct hknpCollisionQuery
{
    hknpCollisionQuery() : m_filter(0), m_levelOfDetail(0) {}

    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

// src: PC_PDB_2019 (hknpClosestPointsQuery)
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape* apShape, float afMaxDistance) : m_shape(apShape), m_maxDistance(afMaxDistance), m_body(0) {}

    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}

    int m_hints;
    __m128 m_earlyOutThreshold;
};

// src: PC_PDB_2019 (hknpCollisionResult)
struct hknpCollisionResult
{
    hkVector4f m_position;
    hkVector4f m_normal;
    char cRest[0x40];
};

// src: PC_PDB_2019 (hknpClosestHitCollector)
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpClosestHitCollector() {}
    bool hasHit() const { return m_hasHit != 0; }

    hknpCollisionResult m_hit;
    char m_hasHit;
};

// src: PC_PDB_2019 (hknpAnyHitCollector)
class hknpAnyHitCollector : public hknpClosestHitCollector
{
public:
    virtual ~hknpAnyHitCollector() {}
};

// src: PC_PDB_2019 (hknpWorld)
class hknpWorld
{
public:
    void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, hknpCollisionQueryCollector* collector) const;
};

namespace Workshop
{
// src: PC_PDB_2019 (Workshop::GroundIntersectCollector)
class GroundIntersectCollector : public hknpAnyHitCollector
{
public:
    GroundIntersectCollector(const hknpBSWorld& arPhysicsWorld, const TESObjectREFR* apIgnore);
    virtual ~GroundIntersectCollector() {}

    const hknpBSWorld* pPhysicsWorld;
    const TESObjectREFR* pIgnore;
};
} // namespace Workshop

// Holds a read lock on a physics world unless this thread already holds its lock.
struct bhkWorldReadLock
{
    enum Mode
    {
        kRead,
        kWrite,
        kNone
    };

    bhkWorldReadLock(bhkWorld* apWorld) : eMode(kRead)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            pWorld = apWorld ? apWorld->spWorldNP : 0;
            if (pWorld)
                pWorld->markForRead();
        } else {
            pWorld = 0;
            eMode = kNone;
        }
    }
    ~bhkWorldReadLock()
    {
        if (pWorld) {
            if (eMode == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    Mode eMode;
};

// Tests a triangle against the ground for workshop placement (a lambda in Workshop.cpp).
struct GroundTriangleTest
{
    bool Workshop_lambda_e30d1162_operator_call(const NiPoint3& arPoint0, const NiPoint3& arPoint1, const NiPoint3& arPoint2) const;

    hknpBSWorld*& pPhysicsWorld;
    const TESObjectREFR*& pIgnore;
    bhkWorld*& pWorld;
    const hkTransformf& kTransform;
};

// src: PC_PDB_2019 0x140216f00 (lambda in Workshop.cpp)
bool GroundTriangleTest::Workshop_lambda_e30d1162_operator_call(const NiPoint3& arPoint0, const NiPoint3& arPoint1, const NiPoint3& arPoint2) const
{
    hkVector4f triPoint1HK;
    triPoint1HK.m_quad.m128_f32[0] = arPoint0.x * fBS2HkScaleSC_Workshop;
    triPoint1HK.m_quad.m128_f32[1] = arPoint0.y * fBS2HkScaleSC_Workshop;
    triPoint1HK.m_quad.m128_f32[2] = arPoint0.z * fBS2HkScaleSC_Workshop;
    triPoint1HK.m_quad.m128_f32[3] = 0.0f;
    hkVector4f triPoint2HK;
    triPoint2HK.m_quad.m128_f32[0] = arPoint1.x * fBS2HkScaleSC_Workshop;
    triPoint2HK.m_quad.m128_f32[1] = arPoint1.y * fBS2HkScaleSC_Workshop;
    triPoint2HK.m_quad.m128_f32[2] = arPoint1.z * fBS2HkScaleSC_Workshop;
    triPoint2HK.m_quad.m128_f32[3] = 0.0f;
    hkVector4f triPoint3HK;
    triPoint3HK.m_quad.m128_f32[0] = arPoint2.x * fBS2HkScaleSC_Workshop;
    triPoint3HK.m_quad.m128_f32[1] = arPoint2.y * fBS2HkScaleSC_Workshop;
    triPoint3HK.m_quad.m128_f32[2] = arPoint2.z * fBS2HkScaleSC_Workshop;
    triPoint3HK.m_quad.m128_f32[3] = 0.0f;

    hkRefPtr<hknpTriangleShape> spTriangle = hkRefNew<hknpTriangleShape>(hknpTriangleShape::createEmptyTriangleShape(real_3c23d70a));
    spTriangle->setVertices(triPoint1HK, triPoint2HK, triPoint3HK);

    Workshop::GroundIntersectCollector intersectCollector(*pPhysicsWorld, pIgnore);
    hknpClosestPointsQuery intersectQuery(reinterpret_cast<const hknpShape*>(spTriangle.val()), 0.0f);
    hknpBSCustomCollisionFilter customFilter(0x20022116, 0x60000);
    intersectQuery.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
    intersectQuery.m_filter = &customFilter;
    {
        bhkWorldReadLock kLock(pWorld);
        reinterpret_cast<const hknpWorld*>(pPhysicsWorld)->getClosestPoints(intersectQuery, kTransform, &intersectCollector);
    }
    return intersectCollector.hasHit();
}
}   // namespace ns_Workshop_lambda_e30d1162_operator_call

// @f4 0x14022fcb0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_Workshop {
// The flipped shape cast for compressed mesh shapes: the unit's shapeCastFlipped template for castShapeFunc over
// hknpCompressedMeshShape (src: PC_PDB_2019 0x14022fcb0). It sits in an anonymous namespace, so it keeps its FUN_ name.
// It casts the target shape against the query shape instead, then flips the hits back for the caller's collectors.

class hknpCollisionFilter;
struct hknpCollisionResult;


// Private stand-ins until include/ has these types.
// src: PDB 1.10.155 (member layout)
struct hknpMaterialIdBaseDiscriminant {};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    uint8_t unknown008[0x18];
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    uint8_t unknown028[0x38];
};


class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); }
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(const hkVector4f& castDirectionWS, hknpCollisionQueryCollector* childCollector)
    {
        m_castDirectionWS = castDirectionWS;
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    virtual void addHit(const hknpCollisionResult& hit);

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    virtual void addHit(const hknpCollisionResult& hit);

    hknpCollisionQueryCollector* m_childCollector;
};

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
namespace hkAlgorithm
{
    template <typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }
}

class hknpCompressedMeshShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector);
};

void hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_Workshop(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    flippedDirection.setNeg<3>(flippedDirection);

    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction = flippedDirection;
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;

    hkAlgorithm::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);

    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCompressedMeshShape::castShapeImpl(queryContext, flippedQuery, targetShapeInfo, query.m_shape,
            flippedTargetShapeFilterData, queryShapeInfo, !queryAndTargetSwapped, &flipBackCollector,
            &flipBackStartCollector);
    }
    else
    {
        hknpCompressedMeshShape::castShapeImpl(queryContext, flippedQuery, targetShapeInfo, query.m_shape,
            flippedTargetShapeFilterData, queryShapeInfo, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkAlgorithm::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_Workshop

// @f4 0x14022fed0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_Workshop {
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionResult;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hkUint32 m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};


struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(hkVector4fParameter castDirectionWS, hknpCollisionQueryCollector* childCollector)
        : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
        : m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionQueryCollector* m_childCollector;
};

class hknpDynamicCompoundShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

namespace
{
namespace hknpCastShapeFuncs
{
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

template <class SHAPE>
void castShapeFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
        queryAndTargetSwapped, collector, startCollector);
}

// src: PC_PDB_2019 0x14022fed0
template <ShapeCastFunc FUNC>
void shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction.setNeg<3>(flippedDirection);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;
    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);
    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    }
    else
    {
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, nullptr);
    }
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

template void shapeCastFlipped<&castShapeFunc<hknpDynamicCompoundShape> >(hknpCollisionQueryContext*,
    const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
    hknpCollisionQueryCollector*);
}
}
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_Workshop

// @f4 0x1402300f0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_Workshop {
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionResult;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hkUint32 m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};


struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(hkVector4fParameter castDirectionWS, hknpCollisionQueryCollector* childCollector)
        : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
        : m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionQueryCollector* m_childCollector;
};

class hknpExternMeshShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

namespace
{
namespace hknpCastShapeFuncs
{
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

template <class SHAPE>
void castShapeFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
        queryAndTargetSwapped, collector, startCollector);
}

// src: PC_PDB_2019 0x1402300f0
template <ShapeCastFunc FUNC>
void shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction.setNeg<3>(flippedDirection);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;
    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);
    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    }
    else
    {
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, nullptr);
    }
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

template void shapeCastFlipped<&castShapeFunc<hknpExternMeshShape> >(hknpCollisionQueryContext*,
    const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
    hknpCollisionQueryCollector*);
}
}
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_Workshop

// @f4 0x140230310  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_Workshop {
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionResult;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hkUint32 m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};


struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(hkVector4fParameter castDirectionWS, hknpCollisionQueryCollector* childCollector)
        : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
        : m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionQueryCollector* m_childCollector;
};

class hknpHeightFieldShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

namespace
{
namespace hknpCastShapeFuncs
{
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

template <class SHAPE>
void castShapeFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
        queryAndTargetSwapped, collector, startCollector);
}

// src: PC_PDB_2019 0x140230310
template <ShapeCastFunc FUNC>
void shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction.setNeg<3>(flippedDirection);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;
    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);
    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    }
    else
    {
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, nullptr);
    }
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

template void shapeCastFlipped<&castShapeFunc<hknpHeightFieldShape> >(hknpCollisionQueryContext*,
    const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
    hknpCollisionQueryCollector*);
}
}
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_Workshop

// @f4 0x140230530  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_Workshop {
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionResult;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hkUint32 m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};


struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(hkVector4fParameter castDirectionWS, hknpCollisionQueryCollector* childCollector)
        : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
        : m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionQueryCollector* m_childCollector;
};

class hknpStaticCompoundShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

namespace
{
namespace hknpCastShapeFuncs
{
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

template <class SHAPE>
void castShapeFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
        queryAndTargetSwapped, collector, startCollector);
}

// src: PC_PDB_2019 0x140230530
template <ShapeCastFunc FUNC>
void shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction.setNeg<3>(flippedDirection);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;
    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);
    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    }
    else
    {
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, nullptr);
    }
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

template void shapeCastFlipped<&castShapeFunc<hknpStaticCompoundShape> >(hknpCollisionQueryContext*,
    const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
    hknpCollisionQueryCollector*);
}
}
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_Workshop

// @f4 0x140241160  shared/misc/Workshop.cpp:4691
namespace ns_Workshop_PlacementItemData_Clear {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

class BSFixedString {
    const char* data;
public:
    ~BSFixedString() throw();
};

extern unsigned BSUntypedPointerHandle_21_5_hNull;   // the invalid handle value
extern float Workshop_fWorkshopItemConnectPointQueryRadius_uValue_str;   // default snap point query radius (48)

class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& aRhs) { uiHandle = aRhs.uiHandle; return *this; }
    unsigned uiHandle;
};

template<class T> class BSPointerHandle : public BSUntypedPointerHandle {};


namespace BSConnectPoint {
class Parent {
public:
    long refCount;
    BSFixedString ParentName, Name;

    static void operator delete(void* ptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(ptr, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            delete previous;
    }
    __forceinline void reset() {
        T* previous = pPtr;
        if (previous) {
            pPtr = 0;
            if (_InterlockedDecrement(&previous->refCount) == 0)
                delete previous;
        }
    }
    T* pPtr;
};


template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator : BSTArrayIteratorBase {
        iterator(T* apPtr) : pPtr(apPtr) {}
        T& operator*() const { return *pPtr; }
        iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const iterator& aRhs) const { return pPtr != aRhs.pPtr; }
        T* pPtr;
    };
    __forceinline iterator begin() const {
        T* first = 0;
        if (size) first = static_cast<T*>(data);
        return iterator(first);
    }
    __forceinline iterator end() const {
        T* last;
        if (!size) last = 0;
        else last = static_cast<T*>(data) + size;
        return iterator(last);
    }
    __forceinline void DestructItems(unsigned aiStartIndex, unsigned aiCount) {
        T* first = static_cast<T*>(data) + aiStartIndex;
        for (unsigned i = 0; i < aiCount; ++i)
            first[i].~T();
    }
    __forceinline void clear() {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    }
    __forceinline void ClearAndFree() {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};

namespace Workshop {
struct PlacementItemData {
    void Clear();

    BSPointerHandle<TESObjectREFR> hPlacementItem;
    BSTArray<hknpShape*> DropProxyA;
    BSTArray<bhkNPCollisionObject*> BodyA;
    BSTArray<BSTSmartPointer<BSConnectPoint::Parent> > SnapPointsA;
    BSTSmartPointer<BSConnectPoint::Parent> spRecenterPoint;
    hkAabb DropProxyExtents;
    float SinkDepth;
    float ZOffset;
    float IntersectTolerance;
    float SnapPointQueryRadius;
    float ForwardCastZRot;
    float XYBoundOverride;
    float XBoundMinOverride;
    float XBoundMaxOverride;
    float YBoundMinOverride;
    float YBoundMaxOverride;
    float ZBoundMinOverride;
    float ZBoundMaxOverride;
    unsigned DropProxyIndex;
    bool AnythingIsGround;
    bool ClampUp;
    bool ForwardCast;
    bool Recenter;
    bool IgnoreSimpleIntersection;
    bool AllowUnsupportedStacking;
    bool IsSet;
    bool MustSnap;
    bool StacksWhenSnapped;
};

// src: PC_PDB_2019 0x140241160
void PlacementItemData::Clear() {
    IsSet = false;
    hPlacementItem = BSPointerHandle<TESObjectREFR>();
    SinkDepth = 0.0f;
    ZOffset = 0.0f;
    IntersectTolerance = 0.0f;
    ForwardCastZRot = 0.0f;
    XYBoundOverride = 0.0f;
    XBoundMinOverride = 0.0f;
    XBoundMaxOverride = 0.0f;
    YBoundMinOverride = 0.0f;
    YBoundMaxOverride = 0.0f;
    ZBoundMinOverride = 0.0f;
    ZBoundMaxOverride = 0.0f;
    DropProxyIndex = 0;
    SnapPointQueryRadius = Workshop_fWorkshopItemConnectPointQueryRadius_uValue_str;
    AnythingIsGround = false;
    ClampUp = false;
    ForwardCast = false;
    Recenter = false;
    IgnoreSimpleIntersection = false;
    AllowUnsupportedStacking = false;
    MustSnap = false;
    StacksWhenSnapped = false;
    spRecenterPoint.reset();
    for (hknpShape* shape : DropProxyA) {
        if (shape)
            shape->removeReference();
    }
    DropProxyA.clear();
    BodyA.clear();
    SnapPointsA.ClearAndFree();
}
}
}   // namespace ns_Workshop_PlacementItemData_Clear

// @f4 0x140241d40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSConnectPoint {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
struct BSIntrusiveRefCounted { long refCount; };

namespace BSConnectPoint {
class Parent : public BSIntrusiveRefCounted {
    BSFixedString ParentName, Name;
    NiQuaternion Rot;
    NiPoint3 Pos;
    float fScale;
public:
    static void operator delete(void* ptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(ptr, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefPolicy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            delete previous;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> ParentPtr;
template<>
// src: PC_PDB_2019 0x140241d40
void BSTArray<ParentPtr, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ParentPtr* first = static_cast<ParentPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~ParentPtr();
}
}   // namespace ns_BSTArray_DestructItems_BSConnectPoint
