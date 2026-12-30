// Functions of Havok/physics/physics/dynamics/world/hknpWorldQueries in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>
#include "hkAabb16.h"
#include "hknpCollisionTypes.h"
#include "types/hknpShapeTagCodec.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hkTaskGraph.h"

// @f4 0x14151f340  Havok/physics/physics/dynamics/world/hknpWorldQueries.cpp:113
namespace ns_hknpWorld_setShapeTagCodec {
extern "C" long __cdecl _InterlockedCompareExchange(long* dest, long exchange, long comparand);

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck* m_check;

    __forceinline hknpWriteAccessGuard(hknpThreadSafetyCheck* check)
        : m_check(check)
    {
        check->acquireWriteAccess();
    }

    __forceinline ~hknpWriteAccessGuard()
    {
        m_check->releaseWriteAccess();
    }
};




class hknpWorld
{
public:
    unsigned char m_padding00_638[0x638];
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpShapeTagCodec* m_nullShapeTagCodec;
    unsigned char m_padding648_690[0x690 - 0x648];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setShapeTagCodec(hknpShapeTagCodec* shapeTagCodec);
};

// src: PC_PDB_2019 0x14151f340
void hknpWorld::setShapeTagCodec(hknpShapeTagCodec* shapeTagCodec)
{
    hknpWriteAccessGuard guard(&m_threadSafetyCheck);
    if (!shapeTagCodec)
    {
        m_shapeTagCodec = m_nullShapeTagCodec;
    }
    else
    {
        m_shapeTagCodec = shapeTagCodec;
    }
}
}   // namespace ns_hknpWorld_setShapeTagCodec

// @f4 0x14151f5f0  Havok/physics/physics/dynamics/world/hknpWorldQueries.cpp:144
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_TIMER_BEGIN2")
#pragma push_macro("HK_TIMER_END2")
#pragma push_macro("HK_TIMER_INTERN")
#pragma push_macro("HK_TIME_CODE_BLOCK")
#pragma push_macro("HK_TIME_CODE_BLOCK_JOIN")
#pragma push_macro("HK_TIME_CODE_BLOCK_JOIN2")
namespace ns_hknpWorld_queryAabb_hknpCollisionQueryCollector {
// src: PC_PDB_2019 0x14151f5f0
// PDB signature: hknpWorld::queryAabb
// Bound symbol: ?queryAabb@hknpWorld@@QEBAXAEBUhknpAabbQuery@@PEAVhknpCollisionQueryCollector@@@Z
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkQuadFloat32 hkIntSpaceUtil_s_aabb16Max;

class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpMotionManager;
class hknpShape;
class hknpWorld;
struct hknpBody;

// src: PC_PDB_2019 hknpThreadSafetyCheck, hknpThreadSafetyCheck::Accessor<0>
class hknpThreadSafetyCheck
{
public:
    template <int T>
    struct Accessor;

    void acquireReadAccess();
    void releaseReadAccess();
};

template <>
struct hknpThreadSafetyCheck::Accessor<0>
{
    hknpThreadSafetyCheck& m_owner;
    inline Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner)
    {
        m_owner.acquireReadAccess();
    }
    inline ~Accessor()
    {
        m_owner.releaseReadAccess();
    }
};

// src: Havok 2014.1.0 hkMonitorStream.h:53-164 (subset), hkMonitorStream.inl:36-121,161-168,256-267,326-328
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;   // src: kit symbol map 0x145b02f18

class hkMonitorStream
{
public:
    static hkMonitorStream* getInstancePtr()
    {
        return hkMonitorStream__m_instance.getData();
    }

    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public hkMonitorStream::Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>( __rdtsc() );
        }
    };
};

#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND "t" NAME; h->setTime(); (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_BEGIN2( STREAM, NAME, OBJECT ) HK_TIMER_INTERN( STREAM, NAME, "T", OBJECT )
#define HK_TIMER_END2( STREAM ) HK_TIMER_INTERN( STREAM, "", "E", 0 )

class hkTimeFunctionHelper
{
public:
    __forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    __forceinline ~hkTimeFunctionHelper() { HK_TIMER_END2((*m_streamPtr)); }
    hkMonitorStream* m_streamPtr;
};

#define HK_TIME_CODE_BLOCK_JOIN2(A, B) A##B
#define HK_TIME_CODE_BLOCK_JOIN(A, B) HK_TIME_CODE_BLOCK_JOIN2(A, B)
#define HK_TIME_CODE_BLOCK( NAME, OBJECT ) hkMonitorStream* HK_TIME_CODE_BLOCK_JOIN(_timerStreamPtr, __LINE__) = hkMonitorStream::getInstancePtr(); HK_TIMER_BEGIN2( (*HK_TIME_CODE_BLOCK_JOIN(_timerStreamPtr, __LINE__)), NAME, OBJECT); hkTimeFunctionHelper HK_TIME_CODE_BLOCK_JOIN(_timerHelper, __LINE__)(HK_TIME_CODE_BLOCK_JOIN(_timerStreamPtr, __LINE__))

// src: PC_PDB_2019 (hknpBodyId, hknpMaterialId, hknpQueryFilterData, hknpCollisionQuery, hknpAabbQuery, hknpShapeKeyPath,
//      hknpShapeQueryInfo, hknpCollisionQueryContext layouts). The hknp headers are not among our held SDKs: the trivial inline
//      constructors below are written from those layouts, not transcribed.

struct hknpMaterialIdBaseDiscriminant;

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

// src: PC_PDB_2019 hknpBody (layout)
struct hknpBody
{
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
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
    hkUint8 m_motionToBodyRotation[8];
    hkUint64 m_userData;

    inline const hkTransformf& getTransform() const { return m_transform; }
};

// src: PC_PDB_2019 hknpQueryFilterData (layout); hknpQueryFilterData::hknpQueryFilterData, ::setFromBody (inline)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;

    inline hknpQueryFilterData()
        : m_materialId(hknpMaterialId::invalid())
        , m_collisionFilterInfo(0)
        , m_userData(0)
    {
    }

    inline void setFromBody(const hknpBody& body)
    {
        m_materialId = body.m_materialId;
        m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_userData = body.m_userData;
    }
};

// src: PC_PDB_2019 hknpCollisionQuery / hknpAabbQuery (layout); hknpAabbQuery::hknpAabbQuery(const hkAabb&) (inline)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;

    inline hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;

    inline hknpAabbQuery(const hkAabb& aabb)
    {
        m_aabb = aabb;
    }
};

// src: PC_PDB_2019 hknpShapeKeyPath, hknpShapeQueryInfo (layout); hknpShapeQueryInfo::hknpShapeQueryInfo (inline)
struct hknpShapeKeyPath
{
    hkUint32 m_key;
    hkInt32 m_size;

    inline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
};

class hknpShapeKeyMask;

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<hkReal> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    inline hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeScaleMode = 0;
        m_shapeIsScaled = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, hknpQueryFilterData* filterDataOut) const = 0;
};

class hknpCollisionQueryDispatcherBase;

// src: PC_PDB_2019 hknpCollisionQueryContext (layout); hknpCollisionQueryContext(hknpTriangleShape*, hknpTriangleShape*), ~hknpCollisionQueryContext (inline)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;

    inline hknpCollisionQueryContext(hknpTriangleShape* queryTriangle, hknpTriangleShape* targetTriangle)
        : m_dispatcher(0)
        , m_shapeTagCodec(0)
        , m_queryTriangle(queryTriangle)
        , m_targetTriangle(targetTriangle)
        , m_externallyAllocatedTriangles(1)
    {
    }

    inline ~hknpCollisionQueryContext()
    {
        if (!m_externallyAllocatedTriangles)
        {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
};

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkUint64 m_properties;

    virtual void getType() const = 0;
    virtual void calcSize() const = 0;
    virtual void calcAabb() const = 0;
    virtual void getMutationSignals() const = 0;
    virtual void getNumberOfSupportVertices() const = 0;
    virtual void getSupportVertices() const = 0;
    virtual void getSupportingVertex() const = 0;
    virtual void convertVertexIdsToVertices() const = 0;
    virtual void getNumberOfFaces() const = 0;
    virtual void getFaceInfo() const = 0;
    virtual void getFaceVertices() const = 0;
    virtual void getSupportingFace() const = 0;
    virtual void calcMinAngleBetweenFaces() const = 0;
    virtual void getSignedDistances() const = 0;
    virtual void getSignedDistanceContacts() const = 0;
    virtual void createShapeKeyMask() const = 0;
    virtual void getShapeKeys() const = 0;
    virtual void getLeafShapes() const = 0;
    virtual void castRayImpl() const = 0;
    virtual void queryPointImpl() const = 0;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* unused) const = 0;
};

// src: PC_PDB_2019 hknpShapeQueryInterface::queryAabb (hknpShapeQueryInterface.inl:322-331, same unit, inlined)
struct hknpShapeQueryInterface
{
    static inline void queryAabb(
        hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShape& targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector)
    {
        HK_TIME_CODE_BLOCK("QueryAabb", 0);

        hknpShapeQueryInfo queryShapeInfo;

        targetShape.queryAabbImpl(queryContext, query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, collector, 0);
    }
};

// src: Havok 2014.1.0 hkIntSpaceUtil.h:16-63 / hkIntSpaceUtil.inl:49-71 (convertAabb)
class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;

    inline void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const
    {
        hkVector4f mi;  mi.setAdd( m_bitOffsetLow,  aabbF.m_min );
        hkVector4f ma;  ma.setAdd( m_bitOffsetHigh, aabbF.m_max );

        mi.mul( m_bitScale );
        ma.mul( m_bitScale );

        hkVector4f minVal; minVal.setZero();
        hkVector4f maxVal; maxVal.m_quad = hkIntSpaceUtil_s_aabb16Max;

        mi.setMax( minVal, mi );
        ma.setMax( minVal, ma );
        mi.setMin( maxVal, mi );
        ma.setMin( maxVal, ma );

        hkIntVector imi; imi.setConvertF32toS32( mi );
        hkIntVector ima; ima.setConvertF32toS32( ma );

        ((hkIntVector&)aabbOut).setConvertU32ToU16( imi, ima );
    }
};

// src: PC_PDB_2019 hknpBroadPhase::AabbQuery (layout), AabbQuery(const hknpAabbQuery&, const hkIntSpaceUtil&) (hknpBroadPhase.h:48-53, same unit, inlined)
class hknpBroadPhase : public hkReferencedObject
{
public:
    struct __declspec(align(16)) AabbQuery
    {
        hkAabb16 m_aabb16;
        const hknpCollisionFilter* m_collisionFilter;
        hknpQueryFilterData m_filterData;
        const hknpBody* m_bodies;

        inline AabbQuery(const hknpAabbQuery& aabbQuery, const hkIntSpaceUtil& intSpaceUtil)
        {
            intSpaceUtil.convertAabb(aabbQuery.m_aabb, m_aabb16);
            m_collisionFilter = aabbQuery.m_filter;
            m_filterData = aabbQuery.m_filterData;
        }
    };

    virtual void update() const = 0;
    virtual void optimize() const = 0;
    virtual void buildTaskGraph() const = 0;
    virtual void getExtents() const = 0;
    virtual void findAllPairs() const = 0;
    virtual void findNewPairs() const = 0;
    virtual void queryAabb(const AabbQuery& query, hkArray<hknpBodyId>& hitsOut) const = 0;
};

namespace hkAabbUtil
{
    // src: Havok 2014.1.0 hkAabbUtil.inl:91-118 transformAabbIntoLocalSpace (hkAabbUtil.h:62 HK_FORCE_INLINE; same unit, inlined)
    __forceinline void transformAabbIntoLocalSpace( const hkTransform& localToWorld, const hkAabb& aabb, hkAabb& aabbOut )
    {
        // Q14: expand hkAabb::getCenter/getHalfExtents (hkPlanarPrelude.h:77742-77758) to flip m_min+m_max addps key order.
        const hkVector4& amin = aabb.m_min;
        const hkVector4& amax = aabb.m_max;
        hkVector4 center; center.setAdd(amin, amax); center.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
        hkVector4 halfExtents; halfExtents.setSub(amax, amin); halfExtents.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());

        hkRotation rot; rot._setTranspose( localToWorld.getRotation() );

        hkVector4 transformedX; transformedX.setMul( halfExtents.getComponent<0>(), rot.getColumn<0>());
        hkVector4 transformedY; transformedY.setMul( halfExtents.getComponent<1>(), rot.getColumn<1>());
        hkVector4 transformedZ; transformedZ.setMul( halfExtents.getComponent<2>(), rot.getColumn<2>());
        transformedX.setAbs( transformedX );
        transformedY.setAbs( transformedY );
        transformedZ.setAbs( transformedZ );

        hkVector4 max;
        max.setAdd( transformedX, transformedY );
        max.add( transformedZ );

        hkVector4 min;  min.setNeg<4>(max);

        // Q14: expand hkVector4f::_setTransformedInversePos/_setRotatedInverseDir (hkPlanarPrelude.h:31151-31155, 22403-22431)
        // and accumulate via hkVector4::setAdd/add so c2*b2 (mulps) and temp+max (addps) match the game symkey order.
        hkVector4 t0; t0.setSub(center, localToWorld.getTranslation());
        const hkMatrix3f& r = localToWorld.getRotation();
        hkVector4 c0 = r.getColumn<0>();
        hkVector4 c1 = r.getColumn<1>();
        hkVector4 c2 = r.getColumn<2>();
        const hkQuadFloat32 _tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, _MM_SHUFFLE(3,2,1,0));
        c0.m_quad = _mm_movelh_ps(_tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, _tmp), c2.m_quad, _MM_SHUFFLE(3,1,1,0));
        c2.m_quad = _ctmp;
        const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, _MM_SHUFFLE(0,0,0,0));
        const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, _MM_SHUFFLE(1,1,1,1));
        const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, _MM_SHUFFLE(2,2,2,2));
        const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
        const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
        const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
        hkVector4 v0, v1, v2; v0.m_quad = r0; v1.m_quad = r1; v2.m_quad = r2;
        hkVector4 temp; temp.setAdd(v0, v1); temp.add(v2);

        min.add( temp );
        max.add( temp );

        aabbOut.m_max = max;
        aabbOut.m_min = min;
    }
}

// src: PC_PDB_2019 hknpBodyManager (layout)
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkUint8 m_pad20[0xa8];

    inline const hknpBody* getBodyBuffer() const { return m_bodies.begin(); }
    inline const hknpBody& getBody(hknpBodyId bodyId) const { return m_bodies[bodyId.value()]; }
};

class hknpWorld : public hkReferencedObject
{
public:
    hknpBodyManager m_bodyManager;
    hkUint8 m_padD8[0xa0];
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkUint8 m_pad1e0[0x458];
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hkUint8 m_pad640[0x50];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    inline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& body = m_bodyManager.getBody(bodyId);
        m_threadSafetyCheck.releaseReadAccess();
        return body;
    }

    void queryAabb(const hknpAabbQuery& query, hknpCollisionQueryCollector* collector) const;
};

// src: PC_PDB_2019 line map (hknpWorldQueries.cpp:144-192)
void hknpWorld::queryAabb(const hknpAabbQuery& query, hknpCollisionQueryCollector* collector) const
{
    HK_TIME_CODE_BLOCK("WorldQueryAabb", 0);

    hknpThreadSafetyCheck::Accessor<0> readAccess(m_threadSafetyCheck);

    hkInplaceArray<hknpBodyId, 256> hitBodyIds;
    {
        hknpBroadPhase::AabbQuery bpQuery(query, m_intSpaceUtil);
        bpQuery.m_bodies = m_bodyManager.getBodyBuffer();
        m_broadPhase->queryAabb(bpQuery, hitBodyIds);
    }

    hknpCollisionQueryContext queryContext(0, 0);
    queryContext.m_shapeTagCodec = m_shapeTagCodec;

    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;

    for (int i = 0, numHits = hitBodyIds.getSize(); i < numHits; i++)
    {
        const hknpBody& body = getBody(hitBodyIds[i]);

        hkAabb aabbInTargetSpace;
        hkAabbUtil::transformAabbIntoLocalSpace(body.getTransform(), query.m_aabb, aabbInTargetSpace);

        const hknpShape* shape = body.m_shape;

        targetShapeInfo.m_body = &body;
        targetShapeInfo.m_rootShape = shape;
        targetShapeInfo.m_shapeToWorld = &body.getTransform();
        targetShapeInfo.m_shapeConvexRadius = shape->m_convexRadius;

        targetShapeFilterData.setFromBody(body);
        m_shapeTagCodec->decode(hknpCollisionQueryType::QUERY_AABB, &body, shape, &targetShapeFilterData);

        hknpShapeQueryInterface::queryAabb(&queryContext, hknpAabbQuery(aabbInTargetSpace), *shape, targetShapeFilterData, targetShapeInfo, collector);
    }
}
}   // namespace ns_hknpWorld_queryAabb_hknpCollisionQueryCollector
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_TIMER_BEGIN2")
#pragma pop_macro("HK_TIMER_END2")
#pragma pop_macro("HK_TIMER_INTERN")
#pragma pop_macro("HK_TIME_CODE_BLOCK")
#pragma pop_macro("HK_TIME_CODE_BLOCK_JOIN")
#pragma pop_macro("HK_TIME_CODE_BLOCK_JOIN2")

// @f4 0x14151fc50  Havok/physics/physics/dynamics/world/hknpWorldQueries.cpp:21
namespace ns_hknpWorld_castRay {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

class hknpWorld;
struct hknpBodyIdPair;
class hknpCollisionQueryCollector;
class hknpSimulationContext;
struct hknpRayCastQuery;
class hknpSolverVelocity;
class hknpSolverSumVelocity;

template <class T>
class hkBlockStream;

// src: PC_PDB_2019, body buffer identified by the broad phase query.
class hknpBodyManager
{
public:
    std::aligned_storage<16, 8>::type m_bodyAllocation;
    const hknpBody* m_bodies;
};

// src: PC_PDB_2019, layout extent from hknpWorld.
class hkIntSpaceUtil
{
    std::aligned_storage<96, 16>::type m_storage;
};

// src: PC_PDB_2019 0x1414b2500, 0x1414b2640
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

private:
    std::aligned_storage<64, 8>::type m_state;
};

// src: PC_PDB_2019, virtual query signatures from hknpHybridBroadPhase.
class hknpBroadPhase
{
public:
    struct AabbQuery;
    enum UpdateMode { UPDATE_MODE_DEFAULT };

    virtual ~hknpBroadPhase();
    virtual void addBodies(const hknpBodyId* bodyIds, int count, hknpBody* bodies) = 0;
    virtual void removeBodies(const hknpBodyId* bodyIds, int count, hknpBody* bodies) = 0;
    virtual void markBodiesDirty(hknpBodyId* bodyIds, int count) = 0;
    virtual void update(hknpBody* bodies, UpdateMode mode) = 0;
    virtual void optimize(hknpBody* bodies);
    virtual void buildTaskGraph(hknpWorld* world, hknpSimulationContext* context,
        hkBlockStream<hknpBodyIdPair>* pairs, hkTaskGraph* taskGraph) = 0;
    virtual void getExtents(hkAabb16& bounds) const = 0;
    virtual void findAllPairs(const hknpSimulationThreadContext& context, void* pairs) = 0;
    virtual void findNewPairs(const hknpSimulationThreadContext& context, hknpBody* bodies,
        const hkAabb16* previousAabbs, void* pairs) = 0;
    virtual void queryAabb(const AabbQuery& query, hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const = 0;
    virtual void queryAabbNmp(const AabbQuery& query, const hkAabb16& bounds, hkAabb* cacheBounds,
        hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const = 0;
    virtual void castRay(const hknpRayCastQuery& query, const hknpBody* bodies, const hknpWorld& world,
        const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const = 0;
};

// src: PC_PDB_2019 0x14151fc50, opaque members retain their enclosing layout.
class hknpWorld : public hkReferencedObject
{
public:
    void castRay(const hknpRayCastQuery& query, hknpCollisionQueryCollector* collector) const;

private:
    union
    {
        hknpBodyManager m_bodyManager;
        std::aligned_storage<200, 8>::type m_bodyManagerStorage;
    };
    std::aligned_storage<72, 8>::type m_motionManager;
    std::aligned_storage<48, 8>::type m_constraintManager;
    class hknpModifierManager* m_modifierManager;
    hkRefPtr<class hkBlockStreamAllocator> m_persistentStreamAllocator;
    class hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    class hknpSimulation* m_simulation;
    class hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    class hknpCollisionCacheManager* m_collisionCacheManager;
    class hknpCollisionDispatcher* m_collisionDispatcher;
    class hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    std::aligned_storage<256, 16>::type m_lastFrameContactData;
    unsigned int m_contactSolverType;
    class hknpContactConstraintSolver* m_contactSolver;
    class hknpConstraintAtomSolver* m_constraintAtomSolver;
    std::aligned_storage<320, 16>::type m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    class hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    std::aligned_storage<232, 8>::type m_signals;
    class hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<class hkSecondaryCommandDispatcher> m_traceDispatcher;
    hkUint64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<class hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<class hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<class hknpBodyQualityLibrary> m_qualityLibrary;
    std::aligned_storage<24, 8>::type m_dirtyMaterials;
    std::aligned_storage<24, 8>::type m_dirtyQualities;
    std::aligned_storage<40, 8>::type m_shapeManager;
    hkRefPtr<class hknpShapeTagCodec> m_shapeTagCodec;
    class hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<class hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<class hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    class hknpPostCollideTask* m_postCollideTask;
    class hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    class hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 hkMonitorStream and TimerCommand, with stream bounds inferred from timer writes.
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// src: reasoned name for the world query's read access scope.
class hknpScopedReadAccess
{
public:
    explicit hknpScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpScopedReadAccess()
    {
        m_check.releaseReadAccess();
    }

private:
    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 0x14151fc50
void hknpWorld::castRay(const hknpRayCastQuery& query, hknpCollisionQueryCollector* collector) const
{
    hknpScopedReadAccess readAccess(m_threadSafetyCheck);

    hkMonitorStream* monitor = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (monitor->m_end < monitor->m_capacityMinus16) {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitor->m_end);
        command->m_commandAndMonitor = "TtWorldCastRay";
        command->m_time0 = static_cast<hkUint32>(__rdtsc());
        monitor->m_end = reinterpret_cast<char*>(command + 1);
    }

    m_broadPhase->castRay(query, m_bodyManager.m_bodies, *this, m_intSpaceUtil, collector);

    if (monitor->m_end < monitor->m_capacityMinus16) {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitor->m_end);
        command->m_commandAndMonitor = str_Et;
        command->m_time0 = static_cast<hkUint32>(__rdtsc());
        monitor->m_end = reinterpret_cast<char*>(command + 1);
    }

}
}   // namespace ns_hknpWorld_castRay
