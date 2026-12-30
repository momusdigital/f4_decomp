#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMonitorStream_m_instance;
extern "C" const char str_Et[];
extern "C" const __m128 g_vectorfConstants_2_m128_f32_0;

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

class hkVector4f {
public:
    __m128 m_quad;
};

class hkSimdFloat32 {
public:
    __m128 m_real;
};

class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;

    __forceinline void operator=(const hkTransformf& other)
    {
        m_rotation.m_col0.m_quad = other.m_rotation.m_col0.m_quad;
        m_rotation.m_col1.m_quad = other.m_rotation.m_col1.m_quad;
        m_rotation.m_col2.m_quad = other.m_rotation.m_col2.m_quad;
        m_translation.m_quad = other.m_translation.m_quad;
    }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpQueryFilterData;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject {
public:
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;
    uint64_t m_shapeTail;
};

struct hknpDynamicCompoundShapeTree {
    uint64_t m_treeWords[5];
};

class hknpDynamicCompoundShapeData : public hkReferencedObject {
public:
    hknpDynamicCompoundShapeTree m_tree;
};

struct hknpCompoundShapeBody {
    uint64_t m_compoundWords[18];
};

class hknpDynamicCompoundShape : public hknpShape {
public:
    hknpCompoundShapeBody m_compound;
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline void setTransformWithScale(const hkTransformf& T, hkTransformf& out) const
    {
        __m128 s = m_shapeScale.m_quad;
        __m128 sx = _mm_shuffle_ps(s, s, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 sy = _mm_shuffle_ps(s, s, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 sz = _mm_shuffle_ps(s, s, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_rotation.m_col0.m_quad = _mm_mul_ps(sx, T.m_rotation.m_col0.m_quad);
        out.m_rotation.m_col1.m_quad = _mm_mul_ps(sy, T.m_rotation.m_col1.m_quad);
        out.m_rotation.m_col2.m_quad = _mm_mul_ps(sz, T.m_rotation.m_col2.m_quad);
        out.m_translation.m_quad = _mm_add_ps(m_shapeScaleOffset.m_quad, T.m_translation.m_quad);
    }
};

struct hknpCollisionQuery {
    uint64_t m_queryWords[4];
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdTreeQueriesStacks {
    struct Dynamic;
}

template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(const TREE& tree, const hkAabb& aabb, QUERY& query, const hkSimdFloat32& maxDistSq);
};

struct hknpDynamicCompoundShapeInternals {};

template <class INTERNALS>
struct hknpCompoundShapeInternals : public INTERNALS {
    template <int FILTER>
    struct Accessor {
        const hknpDynamicCompoundShape* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const hknpDynamicCompoundShape& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = mask;
        }
    };

    template <int FILTER>
    struct ClosestPointsToConvexQuery : public Accessor<FILTER> {
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;

        __forceinline void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpClosestPointsQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const hknpDynamicCompoundShape& targetShape,
            const hknpQueryFilterData& targetShapeFilterData,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hkTransformf& queryToTarget,
            bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector)
        {
            Accessor<FILTER>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
            m_queryContext = queryContext;
            m_query = &query;
            m_queryShapeInfo = &queryShapeInfo;
            m_targetShapeInfo = &targetShapeInfo;
            m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_queryToTarget = queryToTarget;
            m_queryAndTargetSwapped = queryAndTargetSwapped;
            m_collector = collector;
        }
    };

    template <int FILTER>
    static void getClosestPointsImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget,
        bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector);
};

// src: PC_PDB_2019 0x1415294f0
template <>
template <>
void hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::getClosestPointsImpl<0>(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtCompoundGetClosestPoints");

    const hknpDynamicCompoundShape& compoundShape = *static_cast<const hknpDynamicCompoundShape*>(targetShape);
    ClosestPointsToConvexQuery<0> treeQuery;
    treeQuery.initialize(queryContext, query, queryShapeInfo, compoundShape, targetShapeFilterData, targetShapeInfo,
                         queryToTarget, queryAndTargetSwapped, collector);

    hkTransformf queryToTargetScaled;
    queryShapeInfo.setTransformWithScale(queryToTarget, queryToTargetScaled);

    hkAabb queryAabb;
    query.m_shape->calcAabb(queryToTargetScaled, queryAabb);

    hkSimdFloat32 maxDistSq;
    __m128 d = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, collector->m_earlyOutThreshold.m_real);
    maxDistSq.m_real = _mm_mul_ps(d, d);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        compoundShape.m_boundingVolumeData->m_tree, queryAabb, treeQuery, maxDistSq);

    TimerCommand(stream, str_Et);
}
