// Functions of shared/havok/HeightFieldCaster in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <new>
#include "BSTArray.h"
#include <windows.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdint.h>
#include "TESForm.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/ChildBounds.h"
#include "shared/ChildCollection.h"
#include "shared/ChildData.h"
#include "shared/ChildListener.h"
#include "shared/ChildShape.h"
#include "shared/DispatchField.h"
#include "shared/DispatchSource.h"
#include "shared/Filter.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/Shape.h"
#include "shared/Walker.h"
#include "shared/hkObj.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "shared/hknpShapeQueryInfo.h"
#include "types/TESObjectCELL.h"
#include "havok_base.h"
#include "TESObjectREFR.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x140060f10  shared/havok/HeightFieldCaster.cpp:539
class HeightField {
public:
    unsigned int QHighResEdgeSize();
};

unsigned int HeightField::QHighResEdgeSize() // src: PC_PDB_2019 0x140060f10
{
    return 0x21;
}

// @f4 0x140060f20  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:151
// src: PC_PDB_2019 0x140060f20
extern "C" void notImplementedClosestPoints_HeightFieldCaster()
{
}

// @f4 0x140060f30  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:162
namespace ns_nopClosestPoints_HeightFieldCaster {
struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void nopClosestPoints_HeightFieldCaster(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
}
}   // namespace ns_nopClosestPoints_HeightFieldCaster

// @f4 0x140060f40  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:173
namespace ns_notImplementedShapeCast_HeightFieldCaster {
struct hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void notImplementedShapeCast_HeightFieldCaster(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
}
}   // namespace ns_notImplementedShapeCast_HeightFieldCaster

// @f4 0x140060f50  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:184
struct hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void nopShapeCast_HeightFieldCaster(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
}

// @f4 0x140060f60  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:450
namespace ns_hknpClosestPointFuncs_convexVsConvex_HeightFieldCaster {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_38_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern "C" const float real_3fb33333;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}

struct hknpCollisionQueryContext;

namespace anon {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x140060f60
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_38_m128_f32_0);
        hkVector4f hi; hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = real_3fb33333;
        input.m_coreCollisionTolerance.m_real = g_vectorfConstants_33_m128_f32_0.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_HeightFieldCaster

// @f4 0x1400619c0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:588
namespace ns_hknpClosestPointFuncs_externMeshVsShape_HeightFieldCaster {
class hknpCollisionQueryCollector;
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct hknpShapeKeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// The query being run (0x38 bytes).
class hknpCollisionFilter;
class hknpShape;
class hknpBody;
struct hknpClosestPointsQuery
{
    hknpCollisionFilter* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    hknpBody* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
class hkTransformf;
class hknpShapeKeyMask;
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    hknpBody* unk00;                // 0x00
    hknpShape* unk08;                // 0x08
    hknpShape* unk10;                // 0x10
    hknpShapeKeyPath path;     // 0x18
    hkTransformf* unk20;                // 0x20
    hknpShapeKeyMask* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, hknpClosestPointsQuery* query, hknpShapeQueryInfo* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_HeightFieldCaster(Walker* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                   const Filter* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    Shape* shape = (Shape*)query.shape;
    ChildCollection* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData triangleVertices;
        children->GetChild(i, &triangleVertices);
        ChildShape* child = queryContext->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(child, &triangleVertices, &bounds.lower, &bounds.upper);
        child->filterInfo = targetShape->filterInfo;

        hknpShapeQueryInfo triangleShapeInfo(queryShapeInfo);
        triangleShapeInfo.path.Append(i, shape->keyBits);

        hknpClosestPointsQuery childQuery = query;
        childQuery.shape = child;

        if (queryContext->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            queryContext->listener->OnChild(childKey, 4, queryShapeInfo.unk00, queryShapeInfo.unk08, shape, triangleShapeInfo.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext->dispatcher, queryContext, &childQuery, &triangleShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_HeightFieldCaster

// @f4 0x140061c00  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:635
namespace ns_hknpClosestPointFuncs_compoundVsShape_HeightFieldCaster {
class hknpCollisionQueryCollector;
// stand-in: QueryTransform (rotation columns, then the translation)
struct hkTransformf {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransformf& a, const hkTransformf& b);

    hkVector4f m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4f& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4f g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4f g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransformf m_transform;            // 00 (w of the first column holds flags)
    hkVector4f m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4f m_shapeScale;             // 40
    hkVector4f m_shapeScaleOffset;       // 50
};


struct hknpClosestPointsQuery {
    uint64_t m_filter;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t m_body;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_HeightFieldCaster(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const void* targetShapeFilterData, const void* targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)query.m_shape;
    for (hknpStaticCompoundShape::Iterator iter(*shape); iter.isValid(); iter.next()) {
        const hknpShapeInstance& instance = shape->m_instances[iter.getIndex()];

        hkTransformf queryChildToTarget;
        queryChildToTarget.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransformf queryChildToWorld;
        SetMul(queryChildToWorld, *queryShapeInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceShapeInfo = queryShapeInfo;
        instanceShapeInfo.m_shapeKeyPath.appendSubKey(iter.getIndex(), shape->m_numShapeKeyBits);
        instanceShapeInfo.m_shapeToWorld = &queryChildToWorld;
        instanceShapeInfo.m_shapeAabb = 0;
        instanceShapeInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceShapeInfo.m_shapeIsScaled = 1;
            instanceShapeInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceShapeInfo.m_shapeScale.m_quad = scale;
            instanceShapeInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        hknpClosestPointsQuery childQuery = query;
        childQuery.m_shape = childShape;
        if (queryContext->m_shapeTagCodec)
            queryContext->m_shapeTagCodec->decode(instance.m_shapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape, shape,
                instanceShapeInfo.m_shapeKeyPath.m_key, childShape, &childQuery.m_filterData);

        queryContext->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext, childQuery, instanceShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
            queryChildToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_HeightFieldCaster

// @f4 0x140061f40  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:694
namespace ns_hknpClosestPointFuncs_compoundVsCompound_HeightFieldCaster {
struct hknpCollisionQueryContext;
void hknpClosestPointFuncs_getClosestPointsFlipped_HeightFieldCaster(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_HeightFieldCaster(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_HeightFieldCaster(hknpCollisionQueryContext* queryContext, DispatchSource* query, void* queryShapeInfo, DispatchField* targetShape, uint64_t targetShapeFilterData, uint64_t targetShapeInfo, uint64_t queryToTarget, bool queryAndTargetSwapped, uint64_t collector)
{
    if (query->unknown020->unknown012 > targetShape->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_HeightFieldCaster(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    else
        hknpClosestPointFuncs_compoundVsShape_HeightFieldCaster(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_HeightFieldCaster

// @f4 0x140061fb0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:785
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCastShapeFuncs_castShapeConvex_HeightFieldCaster {
#define HK_DISABLE_MATH_CONSTRUCTORS

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;             // 0x00
    hkUint16 m_pad02;                        // 0x02
    hkUint32 m_collisionFilterInfo;          // 0x04
    hkUint64 m_userData;                     // 0x08
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04
};

class hknpBody {
public:
    hkTransformf m_transform;                 // 0x00
    hkUint32 m_flags;                         // 0x40
    hkUint32 m_collisionFilterInfo;           // 0x44
    const class hknpShape* m_shape;           // 0x48
    hkUint8 m_aabb[16];                       // 0x50
    hknpBodyId m_id;                          // 0x60
    __forceinline hknpBodyId getId() const { return m_id; }
    hkUint8 m_pad64[0x2c];                    // 0x64
};

class hkcdVertex : public hkVector4f {
};

struct hkRelArrayHeader {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape {
public:
    hkUint8 m_pad00[0x14];                    // 0x00
    hkFloat32 m_convexRadius;                 // 0x14
    hkUint8 m_pad18[0x18];                    // 0x18
    union {
        struct {
            hkUint16 m_numVertices;                   // 0x30
            hkUint16 m_verticesOffset;                // 0x32
        };
        hkRelArrayHeader m_vertices;
    };

    __forceinline const hkcdVertex* getVertices() const {
        return m_vertices.begin();
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    const hknpConvexShape* m_shape;           // 0x20
    hkUint8 m_pad28[0x18];                    // 0x28
    hkVector4f m_ray;                         // 0x40
    hkUint8 m_pad50[0x10];                    // 0x50
    hkFloat32 m_maxExtraPenetration;          // 0x60
    hkFloat32 m_startFraction;                // 0x64
    hkFloat32 m_accuracy;                     // 0x68
};

class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const class hknpShape* m_rootShape;       // 0x08
    const class hknpShape* m_parentShape;     // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const hknpShapeKeyMask* m_scalingInternals;           // 0x28
    hkFloat32 m_scaledRadius;                 // 0x30
    hkBool32 m_isScaled;                      // 0x34
    hkUint64 m_pad38;                         // 0x38
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;                  // 0x00
        hknpMaterialId m_shapeMaterialId;     // 0x04
        hkUint16 m_pad06;                     // 0x06
        hkUint32 m_shapeKey;                  // 0x08
        hkUint32 m_shapeCollisionFilterInfo;  // 0x0c
        hkUint64 m_shapeUserData;             // 0x10

        __forceinline BodyInfo()
            : m_bodyId(0x7fffffff)
            , m_shapeKey(0xffffffffU)
        {
            m_shapeMaterialId = hknpMaterialId(0xffff);
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;                    // 0x00
    hkVector4f m_normal;                      // 0x10
    hkFloat32 m_fraction;                     // 0x20
    hkUint32 m_pad24;                         // 0x24
    BodyInfo m_queryBodyInfo;                 // 0x28
    BodyInfo m_hitBodyInfo;                   // 0x40
    hkUint64 m_queryType;                     // 0x58

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.402820018375656e38f;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;                                  // 0x10
    virtual void addHit(const hknpCollisionResult& hit) = 0;   // 0x18
    virtual bool hasHit() const = 0;                           // 0x20
    virtual int getNumHits() const = 0;                        // 0x28
    virtual const hknpCollisionResult* getHits() const = 0;    // 0x30

    hkInt32 m_numHits;                        // 0x08
    hkSimdFloat32 m_earlyOutThreshold;        // 0x10
};

namespace hkcdGsk {
    enum GetClosestPointStatus {
        GET_CLOSEST_POINT_STATUS_OK = 0
    };

    struct GetClosestPointInput {
        hkTransformf m_aTb;                   // 0x00
        hkUint32 m_enableGjk;                 // 0x40
        hkUint32 m_pad44[3];                  // 0x44
        hkSimdFloat32 m_maxDistance;          // 0x50
        hkFloat32 m_tolerance;                // 0x60
        hkUint32 m_pad64[3];                  // 0x64
    };

    struct Cache {
        hkUint8 m_data[4];                    // 0x00
        hkUint8 m_gskFlags;                   // 0x04
    };

    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;             // 0x00
        hkVector4f m_normalInA;               // 0x10
        hkVector4f m_closestPointOnA;         // 0x20
    };

    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA,
        int numVertsA,
        const hkcdVertex* vertsB,
        int numVertsB,
        const GetClosestPointInput& input,
        Cache* __restrict cache,
        GetClosestPointOutput& output);
}

class hknpCollisionQueryContext;

extern "C" {
    extern const __m128 hkMath_hkSse_floatThree;
    extern const __m128 hkMath_hkSse_floatHalf;
}
static __forceinline __m128 quadRsqrt23(const __m128& r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(e, *&hkMath_hkSse_floatHalf);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(*&hkMath_hkSse_floatThree, ree));
}

static __forceinline hkSimdFloat32 rsqrt23SetZero(const hkSimdFloat32& r)
{
    const __m128 equalsZero = _mm_cmple_ps(r.m_real, _mm_setzero_ps());
    hkSimdFloat32 rNonZero = r;
    const __m128 e = quadRsqrt23(rNonZero.m_real);
    hkSimdFloat32 out; out.m_real = _mm_andnot_ps(equalsZero, e);
    return out;
}

static __forceinline void setDiv12ZeroP_B(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    hkSimdFloat32 bNonZero = b;
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_real, z.m_real);
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP_B(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    hkVector4f bNonZero = b;
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_quad, z.m_real);
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(b.m_real, z.m_real);
    hkSimdFloat32 bNonZero = b;
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(b.m_quad, z.m_real);
    hkVector4f bNonZero = b;
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void closestPointOnTriangleRef(
    const hkVector4f& p,
    const hkcdVertex* targetVerts,
    hkVector4f& closestPoint,
    hkSimdFloat32Parameter zeroParam)
{
    hkVector4f zeroVec;
    zeroVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_0>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    hkVector4f oneVec;
    oneVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_1>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

    const hkVector4f v0 = targetVerts[0];
    const hkVector4f v1 = targetVerts[1];
    const hkVector4f v2 = targetVerts[2];

    hkVector4f e01; e01.setSub(v1, v0);
    hkVector4f e12; e12.setSub(v2, v1);
    hkVector4f e20; e20.setSub(v0, v2);
    hkVector4f p0; p0.setSub(p, v0);
    hkVector4f p2; p2.setSub(p, v2);
    hkVector4f p1; p1.setSub(p, v1);

    hkVector4f n; n.setCross(e01, e12);
    hkVector4f c0; c0.setCross(e01, p0);
    hkVector4f c1; c1.setCross(e12, p1);
    hkVector4f c2; c2.setCross(e20, p2);

    hkVector4f dots;
    hkVector4fUtil::dot3_3vs3(c0, n, c1, n, c2, n, dots);

    if (dots.greater(zeroVec).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        const hkSimdFloat32 nLenSq = n.lengthSquared<3>();
        const hkSimdFloat32 nDotP0 = n.dot<3>(p0);
        hkSimdFloat32 d;
        setDiv12ZeroP_B(d, nDotP0, nLenSq, zeroParam);
        closestPoint.setSubMul(p, n, d);
    } else {
        hkVector4f edgeLenSq;
        hkVector4fUtil::dot3_3vs3(e01, e01, e12, e12, e20, e20, edgeLenSq);
        hkVector4f edgeDots;
        hkVector4fUtil::dot3_3vs3(p0, e01, p1, e12, p2, e20, edgeDots);

        hkVector4f t;
        setDiv12ZeroP_B(t, edgeDots, edgeLenSq, zeroParam);
        hkVector4fComparison cmp = t.less(oneVec);
        t.setSelect(cmp, t, oneVec);
        t.setMax(zeroVec, t);

        hkVector4f d1; d1.setSubMul(p1, e12, t.getComponent<1>());
        hkVector4f d2; d2.setSubMul(p2, e20, t.getComponent<2>());
        hkVector4f d0; d0.setSubMul(p0, e01, t.getComponent<0>());

        const hkSimdFloat32 len0 = d0.lengthSquared<3>();
        const hkSimdFloat32 len1 = d1.lengthSquared<3>();
        hkVector4fComparison cmp01 = len0.less(len1);
        hkVector4f bestD;
        bestD.setSelect(cmp01, d0, d1);
        const hkSimdFloat32 len2 = d2.lengthSquared<3>();
        const hkSimdFloat32 lenBest = bestD.lengthSquared<3>();
        hkVector4fComparison cmp2 = lenBest.less(len2);
        bestD.setSelect(cmp2, bestD, d2);
        closestPoint.setSub(p, bestD);
    }
}

static __forceinline bool sphereVsTriangleStep(
    const hkTransformf& curBToA,
    const hkcdVertex* queryVerts,
    const hkcdVertex* targetVerts,
    const hkSimdFloat32& zero,
    const hkSimdFloat32& combinedRadius,
    const hkSimdFloat32& radB,
    hkSimdFloat32& bestFrac,
    hkVector4f& hitPos,
    hkVector4f& hitNormal)
{
    hkVector4f b0; b0.setMul(curBToA.getColumn<0>(), queryVerts[0].getComponent<0>());
    hkVector4f b1; b1.setMul(curBToA.getColumn<1>(), queryVerts[0].getComponent<1>());
    hkVector4f b2; b2.setMul(curBToA.getColumn<2>(), queryVerts[0].getComponent<2>());
    hkVector4f p;
    p.setAdd(b0, b1);
    p.add(b2);
    p.add(curBToA.getTranslation());
    hkVector4f closestPoint;
    closestPointOnTriangleRef(p, targetVerts, closestPoint, zero);
    hkVector4f normalInA;
    normalInA.setSub(p, closestPoint);
    const hkSimdFloat32 len2 = normalInA.lengthSquared<3>();
    const hkSimdFloat32 lenInv = rsqrt23SetZero(len2);
    normalInA.mul(lenInv);
    const hkSimdFloat32 rawDist = len2 * lenInv;
    hkSimdFloat32 dist;
    dist.setSub(rawDist, combinedRadius);
    if (dist >= bestFrac) {
        return false;
    }
    hitPos.setAddMul(closestPoint, normalInA, radB);
    hitNormal = normalInA;
    bestFrac = dist;
    return true;
}

static __forceinline void loadBothRadiiSwapOrder(
    hkFloat32 t, hkFloat32 q,
    hkSimdFloat32& combined, hkSimdFloat32& radB)
{
    __m128 tb = _mm_load_ss(&t);
    __m128 qa = _mm_load_ss(&q);
    qa = _mm_shuffle_ps(qa, qa, 0);
    tb = _mm_shuffle_ps(tb, tb, 0);
    radB.m_real = tb;
    combined.m_real = _mm_add_ps(qa, tb);
}

static __forceinline hkSimdFloat32 byvalFromFloat(hkFloat32 val)
{
    return hkSimdFloat32::fromFloat(val);
}

static __forceinline hkSimdFloat32 simdFromFloatVal(hkFloat32 val)
{
    hkSimdFloat32 r;
    r.m_real = _mm_set1_ps(val);
    return r;
}

static __forceinline const hkcdVertex* scaleVerticesPtr(
    const hkcdVertex* srcVerts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    hkcdVertex* dst = hkAllocateStack<hkcdVertex>(numVerts);
    const hkcdVertex* src = srcVerts;
    hkInt64 n = numVerts;
    if (numVerts > 0) {
        hkInt64 diff = reinterpret_cast<const char*>(dst) - reinterpret_cast<const char*>(src);
        do {
            const __m128 sc = _mm_load_ps(reinterpret_cast<const float*>(&info.m_scale));
            const hkcdVertex cur = *src;
            hkVector4f v;
            v.m_quad = _mm_mul_ps(sc, cur.m_quad);
            v.add(info.m_offset);
            reinterpret_cast<hkcdVertex*>(const_cast<char*>(reinterpret_cast<const char*>(src) + diff))->setXYZ_W(v, cur);
            ++src;
            --n;
        } while (n != 0);
    }
    return dst;
}

static __forceinline void freeScaledVertices(
    const hkcdVertex* verts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    if (info.m_isScaled) {
        hkDeallocateStack<hkcdVertex>(const_cast<hkcdVertex*>(verts), numVerts);
    }
}

static __forceinline void fillCollisionResult(
    hknpCollisionResult& hit,
    const hkVector4f& posLocal,
    const hkVector4f& normalLocal,
    hkSimdFloat32Parameter fraction,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkUint64 queryType)
{
    (void)targetShape;
    hit.m_queryType = queryType;
    hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, posLocal);
    hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normalLocal);
    hit.m_fraction = fraction.getReal();
    {
        const hknpBodyId& qBodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_queryBodyInfo.m_bodyId = qBodyId;
    }
    hit.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    {
        const hknpBodyId& tBodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_hitBodyInfo.m_bodyId = tBodyId;
    }
    hit.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
}

// src: PC_PDB_2019 0x140061fb0
void hknpCastShapeFuncs_castShapeConvex_HeightFieldCaster(
    hknpCollisionQueryContext* /*queryContext*/,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool /*queryAndTargetSwapped*/,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    bool hitFound = false;
    const hknpConvexShape* queryShape = query.m_shape;
    hkTransformf curBToA = queryToTarget;
    hkSimdFloat32 bestFrac = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    const hkcdVertex* queryVerts = queryShape->getVertices();
    int numTargetVerts = targetShape->m_numVertices;
    hkSimdFloat32 frac; frac.setZero();
    hkSimdFloat32 maxPen = byvalFromFloat(query.m_maxExtraPenetration);
    hkFloat32 targetRadius = targetShape->m_convexRadius;
    int numQueryVerts = queryShape->m_numVertices;
    hkVector4f hitNormal; hitNormal.setZero();
    hkSimdFloat32 zero; zero.setZero();
    hkFloat32 queryRadius = queryShape->m_convexRadius;
    hkVector4f hitPos; hitPos.setZero();
    const hkcdVertex* targetVerts = targetShape->getVertices();
    hkSimdFloat32 startThresh = byvalFromFloat(query.m_startFraction);
    if (queryShapeInfo.m_isScaled) {
        queryVerts = scaleVerticesPtr(queryVerts, numQueryVerts, queryShapeInfo);
        queryRadius = queryShapeInfo.m_scaledRadius;
    }
    if (targetShapeInfo.m_isScaled) {
        targetVerts = scaleVerticesPtr(targetVerts, numTargetVerts, targetShapeInfo);
        targetRadius = targetShapeInfo.m_scaledRadius;
    }

    int iter = 0;
    hkSimdFloat32 radB, combinedRadius;
    loadBothRadiiSwapOrder(targetRadius, queryRadius, combinedRadius, radB);

    do {
        if (numQueryVerts == 1 && numTargetVerts == 3) {
            if (!sphereVsTriangleStep(curBToA, queryVerts, targetVerts, zero, combinedRadius, radB, bestFrac, hitPos, hitNormal)) {
                break;
            }
        } else {
            hkcdGsk::GetClosestPointInput input;
            input.m_maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            input.m_aTb = curBToA;
            input.m_enableGjk = 1;
            input.m_tolerance = 1.4f;

            hkcdGsk::Cache cache;
            *reinterpret_cast<hkUint32*>(cache.m_data) = 0;
            cache.m_gskFlags = 0x41;

            hkcdGsk::GetClosestPointOutput result;
            hkcdGsk::GetClosestPointStatus st = hkcdGsk::getClosestPoint(
                targetVerts, numTargetVerts,
                queryVerts, numQueryVerts,
                input, &cache, result);
            hkSimdFloat32 dist;
            dist.setSub(result.m_distance, combinedRadius);
            if (st > 4 || dist >= bestFrac) {
                break;
            }
            hitPos.setSubMul(result.m_closestPointOnA, result.m_normalInA, radB);
            hitNormal.setNeg<4>(result.m_normalInA);
            bestFrac = dist;
        }

        hkSimdFloat32 accuracy = byvalFromFloat(query.m_accuracy);
        hkSimdFloat32 distWithAcc;
        distWithAcc.setAdd(bestFrac, accuracy);

        if (iter == 0 && startCollector != 0 && bestFrac <= startThresh) {
            hknpCollisionResult hit;
            fillCollisionResult(
                hit, hitPos, hitNormal, bestFrac,
                query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 4);
            startCollector->addHit(hit);
        }

        if (distWithAcc <= maxPen) {
            hitFound = true;
            break;
        }
        curBToA.getTranslation() = query.m_ray;
        hkSimdFloat32 proj = curBToA.getTranslation().dot3(hitNormal);
        if (proj >= zero) {
            break;
        }
        hkSimdFloat32 step;
        step.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distWithAcc, proj);
        hkSimdFloat32 nextFrac;
        nextFrac.setSub(frac, step);
        if (nextFrac > collector->m_earlyOutThreshold) {
            break;
        }
        curBToA.getTranslation().mul(nextFrac);
        curBToA.getTranslation().add(queryToTarget.getTranslation());
        frac = nextFrac;
        ++iter;
    } while (iter < 0x100);

    freeScaledVertices(targetVerts, numTargetVerts, targetShapeInfo);
    freeScaledVertices(queryVerts, numQueryVerts, queryShapeInfo);

    if (hitFound) {
        hknpCollisionResult hit;
        fillCollisionResult(
            hit, hitPos, hitNormal, frac,
            query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 2);
        collector->addHit(hit);
    }
}
}   // namespace ns_hknpCastShapeFuncs_castShapeConvex_HeightFieldCaster
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x140062f70  shared/havok/HeightFieldCaster.cpp:377
namespace ns_InitHiResData {
class TESObjectCELL;
struct BSTSetKeyValuePolicy;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Policy>, set form: the key is the value)
template <class Key, class Value, class Policy>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    BSTScatterTableEntry* pNext;    // 08 null: the slot is free
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key, Value, Policy, HashPolicy, Allocator, N>)
template <class Key, class Value, class Policy, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Policy> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>, reduced)
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    // Drops every entry; the table keeps its storage.
    void Clear()
    {
        if (pTable) {
            entry_type* pEntry = pTable;
            unsigned int uiCount = uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->key);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char unk00[0xc];          // 00
    unsigned int uiSize;      // 0c capacity, a power of two
    unsigned int uiFree;      // 10
    unsigned int uiLastFree;  // 14
    entry_type* pTerminator;  // 18
    char unk20[8];            // 20
    entry_type* pTable;       // 28
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
                                                    BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>,
                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESObjectCELL*,
                                                                                                     const TESObjectCELL*,
                                                                                                     BSTSetKeyValuePolicy> >,
                                                    8> >
    CellSetKernel;

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    // src: PC_PDB_2019 (TESWorldSpace::CellDims): cell-coordinate bounds
    struct CellDims
    {
        short sMinX;  // 00
        short sMinY;  // 02
        short sMaxX;  // 04
        short sMaxY;  // 06
    };
};

extern CellSetKernel CellsWithHiRes;                // the high-resolution cell set
extern TESWorldSpace::CellDims CellDims_2;      // CellDims

// src: PC_PDB_2019 0x140062f70 (Shared/Havok/HeightFieldCaster.cpp, an anonymous-namespace function there):
// empties the high-resolution cell set and resets the bounds to an empty (inverted) box.
void InitHiResData()
{
    CellsWithHiRes.Clear();
    CellDims_2.sMinX = 0x7fff;
    CellDims_2.sMinY = 0x7fff;
    CellDims_2.sMaxX = -0x8000;
    CellDims_2.sMaxY = -0x8000;
}
}   // namespace ns_InitHiResData

// @f4 0x140063010  shared/havok/HeightFieldCaster.cpp:390
namespace ns_IsSetMember {
// src: PC_PDB_2019 0x140063010
// Shared/Havok/HeightFieldCaster.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

template <class Key>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef Key value_type;
    typedef BSTSetEntry<Key> entry_type;
    typedef BSTScatterTableDefaultHashPolicy<Key> hash_policy;
};

template <class Key, class Table>
class BSTSet : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
               public BSTScatterTableBase<BSTSetTraits<Key> >
{
};

class TESObjectCELL;

template <>
struct BSTScatterTableDefaultHashPolicy<TESObjectCELL*>
{
    unsigned int operator()(TESObjectCELL* const& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

// the cells the height-field caster works on
extern BSTSet<TESObjectCELL*, BSTDefaultScatterTable> CellsWithHiRes;

namespace
{
    bool IsSetMember(TESObjectCELL& arCell)
    {
        TESObjectCELL* pCell = &arCell;
        return CellsWithHiRes.QContainsKey(pCell);
    }
}
}   // namespace ns_IsSetMember

// @f4 0x1400630a0  shared/havok/HeightFieldCaster.cpp:399
namespace ns_CollectCellsMarkedHiRes {
struct TESObjectCELL;
struct TESObjectLAND;
namespace BSContainer { enum ForEachResult { kContinue = 1, kStop = 0 }; }

extern "C" {
extern unsigned char CellsWithHiRes_at_8[];
extern unsigned __int64 CellsWithHiRes_pTable;
extern short CellDims_2;
extern short CellDims_sMinCellY;
extern short CellDims_sMaxCellX;
extern short CellDims_sMaxCellY;

TESObjectLAND* TESObjectCELL_GetLand(TESObjectCELL* cell);
bool TESObjectLAND_IsLandMarkedHiRes(TESObjectLAND* land);
void BSCRC32_GenerateCRC_uint64(unsigned int* crc, unsigned __int64 value, int start);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_BSTSetKeyValuePolicy(void* table, void* pTable, unsigned int hash,
                   TESObjectCELL* const* key, TESObjectCELL* const* value,
                   void* previousValueHandler);
void BSTScatterTableBase_Rehash_TESObjectCELL_BSTSetKeyValuePolicy(void* table);
void TESObjectCELL_GetDataXandY(TESObjectCELL* cell, int* x, int* y);
}

namespace {

// Adds a cell with high-resolution land to the tracked set and expands the
// cell bounds to include it. // src: PC_PDB_2019 0x1400630a0
BSContainer::ForEachResult CollectCellsMarkedHiRes(TESObjectCELL* apCell)
{
    TESObjectCELL* cell = apCell;
    if (apCell != nullptr)
    {
        TESObjectLAND* land = TESObjectCELL_GetLand(cell);
        if (land != nullptr && TESObjectLAND_IsLandMarkedHiRes(land))
        {
            unsigned int crc;
            BSCRC32_GenerateCRC_uint64(&crc, (unsigned __int64)cell, 0);
            unsigned int hash = crc;

            char previousValueHandler;
            while (!BSTScatterTableKernel_SetAt_TESObjectCELL_BSTSetKeyValuePolicy(CellsWithHiRes_at_8, (void*)CellsWithHiRes_pTable, hash,
                                  &apCell, &apCell, &previousValueHandler))
                BSTScatterTableBase_Rehash_TESObjectCELL_BSTSetKeyValuePolicy(CellsWithHiRes_at_8);

            int x;
            int y;
            TESObjectCELL_GetDataXandY(cell, &x, &y);

            if (CellDims_sMinCellY >= y)
                CellDims_sMinCellY = (short)y;
            if (CellDims_2 >= x)
                CellDims_2 = (short)x;
            if (CellDims_sMaxCellY <= y)
                CellDims_sMaxCellY = (short)y;
            if (CellDims_sMaxCellX <= x)
                CellDims_sMaxCellX = (short)x;
        }
    }
    return BSContainer::kContinue;
}

} // namespace
}   // namespace ns_CollectCellsMarkedHiRes

// @f4 0x140063200  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HeightFieldCaster_lambda_ac4f495c_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool HeightFieldCaster_lambda_ac4f495c_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_HeightFieldCaster_lambda_ac4f495c_operator_call

// @f4 0x140063280  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HeightFieldCaster_lambda_f505e360_operator_call {
// src: PC_PDB_2019 0x140063280 -- <lambda_f505e3606b021daa746af9ca727f2abb>::operator()
// (Shared/Havok/HeightFieldCaster.cpp): reschedules the stream entry a handle still holds.

// Streamer entry reschedule: takes the streamer, the entry and the id to move it to.
extern "C" void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* aStreamer, void* aEntry, unsigned int aId);
extern "C" void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

// A stream handle: its first member is the entry it currently holds.
struct HFC_Handle
{
    void* entry;
};

// The lambda's capture: the id the entry is rescheduled to.
struct HFC_Reschedule
{
    unsigned int m_id;

    bool HeightFieldCaster_lambda_f505e360_operator_call(HFC_Handle& aHandle) const;
};

bool HFC_Reschedule::HeightFieldCaster_lambda_f505e360_operator_call(HFC_Handle& aHandle) const
{
    if (aHandle.entry)
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle.entry, m_id);
    return false;
}
}   // namespace ns_HeightFieldCaster_lambda_f505e360_operator_call

// @f4 0x140063350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HeightFieldCaster_lambda_dae7bd69_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HeightFieldCaster_lambda_dae7bd69_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HeightFieldCaster_lambda_dae7bd69_operator_call

// @f4 0x1400633a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HeightFieldCaster_lambda_dae7bd69_helper_func_cdecl {
// src: PC_PDB_2019 0x1400633a0

// One entry in the Havok animation database's entry table. The state word is
// published by the database thread, so it is read back after a load request.
struct Entry
{
    int unk00;                      // +0x00
    int unk04;                      // +0x04
    int unk08;                      // +0x08
    volatile unsigned int m_flags;  // +0x0C
};

extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void *self, Entry *entry);

// Pointer to the database singleton; its entry-table base object sits at +0x100.
extern "C" char *BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

bool HeightFieldCaster_lambda_dae7bd69_helper_func_cdecl(Entry **aHandle)
{
    char *db = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry *entry = *aHandle;
    unsigned int state = entry->m_flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(db + 0x100, entry);
        (void)entry->m_flags;
    }
    return true;
}
}   // namespace ns_HeightFieldCaster_lambda_dae7bd69_helper_func_cdecl

// @f4 0x140063420  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool HeightFieldCaster_lambda_9a040334_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x140063440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HeightFieldCaster_lambda_9a040334_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool HeightFieldCaster_lambda_9a040334_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HeightFieldCaster_lambda_9a040334_helper_func_cdecl

// @f4 0x140063470  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_int_HeightFieldCaster {
namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned int data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue);

// src: PC_PDB_2019 0x140063470
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue)
{
    unsigned int result;
    GenerateCRC(result, aData, aInitialValue);
    return result;
}

template unsigned int CRC<int>(const int& aData, unsigned int aInitialValue);

}
}   // namespace ns_BSCRC32_CRC_int_HeightFieldCaster

// @f4 0x140063490  bscore/BSCRC32.h:88
namespace ns_BSCRC32_CRC_int_BSIntToType {
template <unsigned int N>
struct BSIntToType
{
    enum
    {
        value = N
    };
};

namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned int data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<sizeof(T)>);

// src: PC_PDB_2019 0x140063490
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<sizeof(T)>)
{
    unsigned int uiCRC;
    GenerateCRC(uiCRC, aData, aInitialValue);
    return uiCRC;
}

template unsigned int CRC<int>(const int& aData, unsigned int aInitialValue, BSIntToType<4>);

}
}   // namespace ns_BSCRC32_CRC_int_BSIntToType

// @f4 0x1400634b0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_TESObjectREFR_HeightFieldCaster {
class TESObjectREFR;

namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue);

// src: PC_PDB_2019 0x1400634b0
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue)
{
    unsigned int result;
    GenerateCRC(result, (unsigned __int64)aData, aInitialValue);
    return result;
}

template unsigned int CRC<TESObjectREFR*>(TESObjectREFR* const& aData, unsigned int aInitialValue);

}
}   // namespace ns_BSCRC32_CRC_TESObjectREFR_HeightFieldCaster

// @f4 0x1400634d0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESObjectREFR_BSIntToType_HeightFieldCaster {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_TESObjectREFR_HeightFieldCaster(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_TESObjectREFR_BSIntToType_HeightFieldCaster

// @f4 0x1400634f0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_TESObjectCELL_HeightFieldCaster {
class TESObjectCELL;

namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue);

// src: PC_PDB_2019 0x1400634f0
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue)
{
    unsigned int result;
    GenerateCRC(result, (unsigned __int64)aData, aInitialValue);
    return result;
}

template unsigned int CRC<TESObjectCELL const*>(TESObjectCELL const* const& aData, unsigned int aInitialValue);

}
}   // namespace ns_BSCRC32_CRC_TESObjectCELL_HeightFieldCaster

// @f4 0x140063510  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESObjectCELL_BSIntToType_HeightFieldCaster {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_TESObjectCELL_HeightFieldCaster(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_TESObjectCELL_BSIntToType_HeightFieldCaster

// @f4 0x140063530  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_TESObjectREFR_BSTScrapSet {
// addr: 0x140063530
// src: public symbol PC_PDB_2019 0x140063530
// BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<NoOpFunctor>

struct Node {
    char pad[0x30];
    Node* next;
};

struct Policy {
    void* arena;
    unsigned int size;
    unsigned int pad0C;
    Node* root;
    Node* nodes;
};

// ClearNode<NoOpFunctor>(apNode, arFunctor, abFreeMemory)
extern "C" void BSTBTreePolicy_ClearNode_TESObjectREFR_BSTScrapSet(Policy* self, Node** node, void* functor, bool freeMemory);
// BSTObjectArenaScrapAlloc::Deallocate
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Policy* self, void* p);

void BSTBTreePolicy_ClearEachImpl_TESObjectREFR_BSTScrapSet(Policy* self, void* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_ClearNode_TESObjectREFR_BSTScrapSet(self, &self->root, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        Node* node = self->nodes;
        while (node) {
            Node* current = node;
            node = node->next;
            BSTObjectArenaScrapAlloc_Deallocate(self, current);
        }
    }
    self->size = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_TESObjectREFR_BSTScrapSet

// @f4 0x140063590  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_TESObjectREFR_BSTScrapSet {
class TESObjectREFR;

struct BSTObjectArenaScrapAlloc
{
    uint32_t uiPageSize;
    uint32_t uiElementSize;
    uint32_t uiNumPages;
    uint32_t uiAllocatedCount;
    void* pFirstPage;
    void* pFreeList;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(const BSTObjectArenaScrapAlloc* allocator, void* memory);

struct BSTBTreePolicy : public BSTObjectArenaScrapAlloc
{
    struct Node
    {
        TESObjectREFR* entries[6];
        Node* pChildren[7];
        uint32_t uiEntryCount;
    };

    struct NoOpFunctor
    {
    };

    void BSTBTreePolicy_ClearNode_TESObjectREFR_BSTScrapSet(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x140063590
void BSTBTreePolicy::BSTBTreePolicy_ClearNode_TESObjectREFR_BSTScrapSet(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory)
{
    Node* pNode = *appNode;
    if (pNode)
    {
        uint32_t uiCount = pNode->uiEntryCount;
        if (uiCount)
        {
            Node** ppChild = pNode->pChildren;
            do
            {
                BSTBTreePolicy_ClearNode_TESObjectREFR_BSTScrapSet(ppChild, arFunctor, abFreeMemory);
                ++ppChild;
                --uiCount;
            } while (uiCount);
            BSTBTreePolicy_ClearNode_TESObjectREFR_BSTScrapSet(ppChild, arFunctor, abFreeMemory);
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, pNode);
            uiAllocatedCount -= 6;
        }
        else
        {
            pNode->pChildren[0] = static_cast<Node*>(pFreeList);
            pNode->uiEntryCount = 0;
            pFreeList = pNode;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_TESObjectREFR_BSTScrapSet

// @f4 0x140063670  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_int_TESObjectCELL_HeightFieldCaster {
class TESObjectCELL;

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;                              // 0x00
    V value;                            // 0x08
    BSTScatterTableEntry* pNext;        // 0x10
};

struct ScatterKernelBase
{
    uint32_t pad00;
    uint32_t uiCapacity;                // 0x04
    uint32_t uiFreeCount;               // 0x08
    uint32_t pad0c;
    void* pSentinel;                    // 0x10
};

typedef BSTScatterTableEntry<int, TESObjectCELL*> CellEntry;

// src: PC_PDB_2019 0x140063670
bool BSTScatterTableKernel_GetAt_int_TESObjectCELL(const ScatterKernelBase* table, const CellEntry* apTable, uint32_t auiHashValue, const int& aKey, TESObjectCELL*& aValue)
{
    const CellEntry* result = 0;
    if (apTable)
    {
        const CellEntry* entry = &apTable[auiHashValue & (table->uiCapacity - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pSentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_int_TESObjectCELL_HeightFieldCaster

// @f4 0x140063740  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_TESObjectREFR_PreviousValueInvokedDetect {
struct BTreeNode {
    void* entries[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct EntryAccum {
    void* entry;
    BTreeNode* rightChild;
};

struct PrevValDetect {
    uint64_t unk00;
    uint32_t notFound;
};

struct BTree {
    bool InsertEntry(BTreeNode* node, uint32_t& splitFlag, EntryAccum& outAccum,
                     void* const& key, void* const& val,
                     PrevValDetect& prevVal, bool failIfPresent);
};

extern "C" {
void BSTBTreePolicy_ShiftRight_TESObjectREFR_BSTScrapSet(BTreeNode* node, uint32_t idx, uint32_t count);
BTreeNode* BSTBTreePolicy_NewNode_TESObjectREFR_BSTScrapSet(BTree* self);
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESObjectREFR_BSTScrapSet(EntryAccum* accum, BTreeNode* node, uint32_t idx);
void BSTBTreePolicy_MoveToNode_TESObjectREFR_BSTScrapSet(BTreeNode* dst, uint32_t dstIdx, BTreeNode* src, uint32_t srcIdx, uint32_t count);
}

// src: PC_PDB_2019 0x140063740
bool BTree::InsertEntry(BTreeNode* apNode, uint32_t& aruiHeightModified, EntryAccum& arAccum,
                                  void* const& arKey, void* const& arValue,
                                  PrevValDetect& arPreviousValue, bool abRequireUnique) {
    uint32_t count = apNode->count;
    uint32_t lo = 0;
    uint32_t hi = count;
    if (count != 0) {
        void* k = arKey;
        do {
            uint32_t mid = (lo + hi) >> 1;
            if (k <= apNode->entries[mid]) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        } while (lo < hi);
        if (hi < count && apNode->entries[hi] == k) {
            if (!abRequireUnique) {
                arPreviousValue.notFound = 0;
                return true;
            }
            arPreviousValue.notFound = 0;
            return false;
        }
    }

    EntryAccum accum;
    accum.rightChild = 0;
    BTreeNode* child = apNode->children[hi];
    if (child) {
        bool ret = InsertEntry(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
        if (aruiHeightModified == 0) {
            return ret;
        }
    } else {
        accum.entry = arKey;
        aruiHeightModified = 1;
    }

    if (count < 6) {
        BSTBTreePolicy_ShiftRight_TESObjectREFR_BSTScrapSet(apNode, hi, count);
        new (&apNode->entries[hi]) void*(accum.entry);
        apNode->children[hi + 1] = accum.rightChild;
        apNode->count = count + 1;
        aruiHeightModified = 0;
        return true;
    }

    BTreeNode* newNode = BSTBTreePolicy_NewNode_TESObjectREFR_BSTScrapSet(this);
    if (hi < 3) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESObjectREFR_BSTScrapSet(&arAccum, apNode, 2);
        uint32_t moveCount = 2 - hi;
        if (moveCount != 0) {
            void** ep = &apNode->entries[hi];
            memmove_s(ep + 1, moveCount * sizeof(void*),
                      ep, moveCount * sizeof(void*));
            memmove_s((apNode->children + 2) + hi, moveCount * sizeof(BTreeNode*),
                      (apNode->children + 1) + hi, moveCount * sizeof(BTreeNode*));
        }
        new (&apNode->entries[hi]) void*(accum.entry);
        apNode->children[hi + 1] = accum.rightChild;
        memcpy_s(&newNode->entries[0], 3 * sizeof(void*),
                 &apNode->entries[3], 3 * sizeof(void*));
        memcpy_s(&newNode->children[1], 3 * sizeof(BTreeNode*),
                 &apNode->children[4], 3 * sizeof(BTreeNode*));
    } else {
        uint32_t rIdx = hi - 3;
        uint32_t copyStart = 0;
        if (rIdx != 0) {
            BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESObjectREFR_BSTScrapSet(&arAccum, apNode, 3);
            uint32_t insIdx = rIdx - 1;
            BSTBTreePolicy_MoveToNode_TESObjectREFR_BSTScrapSet(newNode, 0, apNode, 4, insIdx);
            new (&newNode->entries[insIdx]) void*(accum.entry);
            newNode->children[insIdx + 1] = accum.rightChild;
            copyStart = rIdx;
        } else {
            arAccum.entry = accum.entry;
            arAccum.rightChild = accum.rightChild;
        }
        if (copyStart < 3) {
            BSTBTreePolicy_MoveToNode_TESObjectREFR_BSTScrapSet(newNode, copyStart, apNode, copyStart + 3, 3 - copyStart);
        }
    }
    apNode->count = 3;
    newNode->count = 3;
    newNode->children[0] = arAccum.rightChild;
    arAccum.rightChild = newNode;
    return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_TESObjectREFR_PreviousValueInvokedDetect

// @f4 0x140063a20  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_TESObjectREFR_BSTScrapSet {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    uint8_t pad10[0x8];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    uint8_t pad40[0x28];
    int m68; // +0x68
};

struct StackObj50
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct StackObj70
{
    int m0; // +0x0
};

struct StackObj40
{
    void* m0; // +0x0
    void* m8; // +0x8
};

unsigned char BSTBTreePolicy_InsertEntry_TESObjectREFR_PreviousValueInvokedDetect(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_InsertEntry_TESObjectREFR_BSTScrapSet(Object2* arpNode, Object* arKey, void* arValue, void* arPreviousValue, void* abRequireUnique, unsigned char apArg6)
{
    StackObj40 accum;
    StackObj70 tmp2;
    StackObj50 pvhid;
    void* value = arKey->m0;
    accum.m8 = 0;
    tmp2.m0 = 0;
    pvhid.m0 = abRequireUnique;
    pvhid.m8 = 1;
    unsigned char result = BSTBTreePolicy_InsertEntry_TESObjectREFR_PreviousValueInvokedDetect(arpNode, value, &tmp2, &accum, arValue, arPreviousValue, &pvhid, apArg6);
    if (tmp2.m0 != 0)
    {
        Object4* value5;
        if (arpNode->m18 != 0)
        {
            void* value3 = arpNode->m18;
            arpNode->m18 = (Object3*)arpNode->m18->m30;
            value5 = (Object4*)value3;
        }
        else
        {
            void* result2 = BSTObjectArenaScrapAlloc_Allocate(arpNode, 0x80);
            arpNode->mc += 6;
            value5 = (Object4*)result2;
        }
        value5->m68 = 1;
        value5->m30 = value;
        value5->m0 = accum.m0;
        value5->m38 = accum.m8;
        arKey->m0 = value5;
    }
    arpNode->m8 += pvhid.m8;
    return result;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_TESObjectREFR_BSTScrapSet

// @f4 0x140063b00  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_TESObjectREFR_BSTScrapSet {

template <class T>
class BSTScrapSet {
public:
	struct Entry {
		T Key;
	};
};


template <class Key, class Value, class EntryT, class Alloc, int Size, int Unk>
class BSTBTreePolicy : public Alloc {
public:
	struct Node {
		EntryT Entries[6];
		Node* pNodes[7];
		unsigned int uiUsedEntries;
	};

	struct NoOpFunctor {};

private:
	template <class F>
	bool InsertEntry(Node*& arpNode, const Key& arKey, const Value& arValue, F& arPreviousValue, bool abRequireUnique);

	template <class F>
	bool InsertEntryAtRoot(const Key& arKey, const Value& arValue, F& arPreviousValue, bool abRequireUnique);

public:
	unsigned int uiActiveEntry;
	unsigned int uiAllocatedSize;
	Node* pRoot;
	Node* pAvailNodes;
};

typedef BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> ScrapSetPolicy;

// src: PC_PDB_2019 0x140063b00
template <>
template <>
bool ScrapSetPolicy::InsertEntryAtRoot<ScrapSetPolicy::NoOpFunctor>(TESObjectREFR* const& arKey, TESObjectREFR* const& arValue, NoOpFunctor& arPreviousValue, bool abRequireUnique)
{
	if (!pRoot) {
		Node* pNode;
		if (pAvailNodes) {
			pNode = pAvailNodes;
			pAvailNodes = pNode->pNodes[0];
		} else {
			pNode = (Node*)Allocate(128);
			uiAllocatedSize += 6;
		}
		pNode->uiUsedEntries = 0;
		pRoot = pNode;
		pNode->pNodes[0] = 0;
	}
	return InsertEntry(pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_TESObjectREFR_BSTScrapSet

// @f4 0x140063ba0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESObjectCELL_BSTSetKeyValuePolicy {
// src: PC_PDB_2019 0x140063ba0
// Shared/Havok/HeightFieldCaster.cpp

class TESObjectCELL;

template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry
{
    Key key;                            // +0x00
    BSTScatterTableEntry* next;         // +0x08
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, KeyValuePolicy> EntryType;
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void MemoryManager_Deallocate(char* cbuffer, void* ptr, bool unk);
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

template <class Traits>
class BSTScatterTableBase
{
public:
    template <class Fun>
    void KillTable(Fun& aFunctor, bool abFreeMemory)
    {
        typedef typename Traits::EntryType Entry;

        Entry* pEntry = m_pTable;
        if (pEntry)
        {
            unsigned int i = m_uiCapacity;
            while (i-- != 0)
            {
                if (pEntry->next)
                {
                    aFunctor(pEntry->key, pEntry->key);
                    pEntry->next = 0;
                }
                ++pEntry;
            }

            if (abFreeMemory)
            {
                Entry* pTable = m_pTable;
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pTable, false);
                m_uiCapacity = 0;
                m_pTable = 0;
            }
        }
        else
        {
            m_uiCapacity = 0;
        }

        m_uiFreeCount = m_uiCapacity;
        m_uiFreeTail = m_uiCapacity;
    }

    unsigned int m_uiUnk00;            // +0x00
    unsigned int m_uiCapacity;         // +0x04
    unsigned int m_uiFreeCount;        // +0x08
    unsigned int m_uiFreeTail;         // +0x0C
    typename Traits::EntryType* m_pSentinel; // +0x10
    unsigned long long m_unk18;        // +0x18
    typename Traits::EntryType* m_pTable;    // +0x20
};

typedef BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
                              BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy> >,
                              8>
    CellTraits;

typedef BSTScatterTableBase<CellTraits> CellTable;

typedef void CellFunctor(const TESObjectCELL* const&, const TESObjectCELL* const&);

template void CellTable::KillTable<CellFunctor>(CellFunctor& aFunctor, bool abFreeMemory);
}   // namespace ns_BSTScatterTableBase_KillTable_TESObjectCELL_BSTSetKeyValuePolicy

// @f4 0x140063c60  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_TESObjectREFR_BSTScrapSet {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search_TESObjectREFR_BSTScrapSet(BTreeSearchNode const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor & arFunctor)
{
    BTreeSearchNode const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace ns_BSTBTreePolicy_Search_TESObjectREFR_BSTScrapSet

// @f4 0x140063ce0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_NiPointer_NoOpPreviousValueFunctor {
struct BaseForm {
    virtual ~BaseForm();
    uint64_t unk08[3];
};

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

struct TESObjectREFR : public BaseForm, public NiRefObject {};

struct NiPtr {
    TESObjectREFR* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        TESObjectREFR* old = ptr;
        TESObjectREFR* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                NiRefObject* refObj = old;
                if (((_InterlockedExchangeAdd(&refObj->refCount, -1) - 1) & 0x3FF) == 0) {
                    refObj->DeleteThis();
                }
            }
        }
        return *this;
    }

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        TESObjectREFR* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    uint64_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_NiPointer(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x140063ce0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const NiPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectREFR_NiPointer(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_NiPointer_NoOpPreviousValueFunctor

// @f4 0x140063eb0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x140063eb0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectCELL_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x140063fe0  bscore/bstbtree.h:251
class BSObjectRef;

bool BSTBTreePolicy_InsertEntryAtRoot_TESObjectREFR_BSTScrapSet(void* apThis, BSObjectRef* const& arKey, BSObjectRef* const& arValue, void* apFunctor, bool abValue);

// src: PC_PDB_2019 0x140063fe0
bool BSTBTreePolicy_SetAtImpl_TESObjectREFR_NoOpFunctor(void* apThis, BSObjectRef* const& arKey, BSObjectRef* const& arValue, void* apFunctor)
{
    return BSTBTreePolicy_InsertEntryAtRoot_TESObjectREFR_BSTScrapSet(apThis, arKey, arValue, apFunctor, false);
}

// @f4 0x140064000  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_NiPointer_BSTScatterTableKernel {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_TESObjectREFR_NiPointer(Entry* table, uint32_t hash, const uint64_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_TESObjectREFR_NiPointer();  // grows the table
    void BSTScatterTableBase_SetAtImpl_TESObjectREFR_NiPointer_BSTScatterTableKernel(const uint64_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_TESObjectREFR_NiPointer_BSTScatterTableKernel(const uint64_t& aKey, const TableValue& aValue, bool& arPreviousValue)
{
    uint32_t hash = HashKey(aKey);
    while (!BSTScatterTableKernel_SetAt_TESObjectREFR_NiPointer(entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_TESObjectREFR_NiPointer();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_NiPointer_BSTScatterTableKernel

// @f4 0x140064090  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_BSTSetKeyValuePolicy_BSTScatterTableKernel {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_TESObjectCELL_BSTSetKeyValuePolicy(Entry* table, uint32_t hash, const uint64_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_TESObjectCELL_BSTSetKeyValuePolicy();  // grows the table
    void BSTScatterTableBase_SetAtImpl_TESObjectCELL_BSTSetKeyValuePolicy(const uint64_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_TESObjectCELL_BSTSetKeyValuePolicy(const uint64_t& aKey, const TableValue& aValue, bool& arPreviousValue)
{
    uint32_t hash = HashKey(aKey);
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_BSTSetKeyValuePolicy(entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_TESObjectCELL_BSTSetKeyValuePolicy();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x140064210  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_HeightFieldCaster {
// src: PC_PDB_2019 0x140064210

class hkVector4f {
public:
    __m128 m_quad;
    hkVector4f() {}
    hkVector4f(const hkVector4f& o) : m_quad(o.m_quad) {}
    hkVector4f& operator=(const hkVector4f& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkMatrix3f m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

class hknpCollisionFilter;
struct hknpCollisionQuery {
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape;
class hknpBody;

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    const hknpShape* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody* m_body;
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void hknpClosestPointFuncs_compoundVsShape_HeightFieldCaster(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void hknpClosestPointFuncs_getClosestPointsFlipped_HeightFieldCaster(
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
    hkTransformf targetToQuery;
    targetToQuery.setInverse(queryToTarget);

    hknpClosestPointsQuery flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    hknpClosestPointFuncs_compoundVsShape_HeightFieldCaster(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        targetToQuery,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_HeightFieldCaster

// @f4 0x140064450  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkcdVertex {
// src: PC_PDB_2019 0x140064450

class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes) = 0;
	virtual void blockFree(void* p, int numBytes) = 0;
};

class hkcdVertex;

template <typename T>
T* hkAllocateStack(int n, const char* what);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
	hkMemoryAllocator* m_allocator;  // 0x08
	int m_slabSize;                  // 0x10
	int m_unknown14;                 // 0x14
	char* m_cur;                     // 0x18
	char* m_end;                     // 0x20

protected:
	void* allocateFromNewSlab(int numBytes);

	friend hkcdVertex* hkAllocateStack<hkcdVertex>(int n, const char* what);
};

class hkVector4f
{
public:
	float m_quad[4];
};

class hkcdVertex : public hkVector4f
{
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" int hkMemoryRouter_s_memoryRouter;

template <typename T>
T* hkAllocateStack(int n, const char* what)
{
	hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	int size = (n * sizeof(T) + 127) & ~127;
	char* p = allocator->m_cur;
	char* end = p + size;
	if (size <= allocator->m_slabSize && end <= allocator->m_end)
	{
		allocator->m_cur = end;
		return (T*)p;
	}
	return (T*)allocator->allocateFromNewSlab(size);
}

template hkcdVertex* hkAllocateStack<hkcdVertex>(int n, const char* what);
}   // namespace ns_hkAllocateStack_hkcdVertex

// @f4 0x1400644a0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkcdVertex {
// src: PC_PDB_2019 0x1400644a0

class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes) = 0;
	virtual void blockFree(void* p, int numBytes) = 0;
};

class hkcdVertex;

template <typename T>
void hkDeallocateStack(T* ptr, int n);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
	hkMemoryAllocator* m_allocator;  // 0x08
	int m_slabSize;                  // 0x10
	int m_unknown14;                 // 0x14
	char* m_top;                     // 0x18
	char* m_end;                     // 0x20
	char* m_first;                   // 0x28

protected:
	void slowBlockFree(void* p, int numBytes);

	friend void hkDeallocateStack<hkcdVertex>(hkcdVertex* ptr, int n);
};

class hkVector4f
{
public:
	float m_quad[4];
};

class hkcdVertex : public hkVector4f
{
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" int hkMemoryRouter_s_memoryRouter;

template <typename T>
void hkDeallocateStack(T* ptr, int n)
{
	int size = (n * sizeof(T) + 127) & ~127;
	hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	int alignedSize = (size + 15) & ~15;
	if (size <= allocator->m_slabSize)
	{
		if ((char*)ptr + alignedSize == allocator->m_top && allocator->m_first != (char*)ptr)
		{
			allocator->m_top = (char*)ptr;
			return;
		}
	}
	allocator->slowBlockFree(ptr, alignedSize);
}

template void hkDeallocateStack<hkcdVertex>(hkcdVertex* ptr, int n);
}   // namespace ns_hkDeallocateStack_hkcdVertex

// @f4 0x140064760  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_TESObjectREFR_BSTScrapSet {
extern void BSTObjectArenaScrapAllocBase_ctor(void);
extern uint64_t BSTObjectArenaScrapAlloc_Allocate(uint64_t, uint64_t);

int64_t BSTBTree_ctor_TESObjectREFR_BSTScrapSet(int64_t self)
{
  int64_t allocate;

  BSTObjectArenaScrapAllocBase_ctor();
  *(uint32_t *)(self + 0xc) = 6;
  *(uint32_t *)(self + 8) = 0;
  *(uint64_t *)(self + 0x10) = 0;
  *(uint64_t *)(self + 0x18) = 0;
  allocate = BSTObjectArenaScrapAlloc_Allocate((uint64_t)(self), (uint64_t)(0x80));
  *(uint32_t *)(allocate + 0x68) = 0;
  *(uint64_t *)(allocate + 0x30) = 0;
  *(int64_t *)(self + 0x10) = allocate;
  return self;
}
}   // namespace ns_BSTBTree_ctor_TESObjectREFR_BSTScrapSet

// @f4 0x1400647b0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_TESObjectREFR_BSTScrapSet {
extern void BSTObjectArenaScrapAllocBase_ctor(void);
extern uint64_t BSTObjectArenaScrapAlloc_Allocate(uint64_t, uint64_t);

int64_t BSTBTreePolicy_ctor_TESObjectREFR_BSTScrapSet(int64_t self)
{
  int64_t allocate;

  BSTObjectArenaScrapAllocBase_ctor();
  *(uint32_t *)(self + 0xc) = 6;
  *(uint32_t *)(self + 8) = 0;
  *(uint64_t *)(self + 0x10) = 0;
  *(uint64_t *)(self + 0x18) = 0;
  allocate = BSTObjectArenaScrapAlloc_Allocate((uint64_t)(self), (uint64_t)(0x80));
  *(uint32_t *)(allocate + 0x68) = 0;
  *(uint64_t *)(allocate + 0x30) = 0;
  *(int64_t *)(self + 0x10) = allocate;
  return self;
}
}   // namespace ns_BSTBTreePolicy_ctor_TESObjectREFR_BSTScrapSet

// @f4 0x140064800  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_HeightFieldCaster {
extern void BSTObjectArenaScrapAllocBase_ctor(void);
extern uint64_t BSTObjectArenaScrapAlloc_Allocate(uint64_t, uint64_t);

int64_t BSTHashMapBase_ctor_TESObjectREFR_BSTScrapSet(int64_t self)
{
  int64_t allocate;

  BSTObjectArenaScrapAllocBase_ctor();
  *(uint32_t *)(self + 0xc) = 6;
  *(uint32_t *)(self + 8) = 0;
  *(uint64_t *)(self + 0x10) = 0;
  *(uint64_t *)(self + 0x18) = 0;
  allocate = BSTObjectArenaScrapAlloc_Allocate((uint64_t)(self), (uint64_t)(0x80));
  *(uint32_t *)(allocate + 0x68) = 0;
  *(uint64_t *)(allocate + 0x30) = 0;
  *(int64_t *)(self + 0x10) = allocate;
  return self;
}
}   // namespace ns_BSTHashMapBase_ctor_HeightFieldCaster

// @f4 0x140064940  bscore/bstscrapset.h:48
extern void BSTObjectArenaScrapAllocBase_ctor(void);
extern uint64_t BSTObjectArenaScrapAlloc_Allocate(uint64_t, uint64_t);

int64_t BSTScrapSet_TESObjectREFR_ctor_HeightFieldCaster(int64_t self)
{
  int64_t allocate;

  BSTObjectArenaScrapAllocBase_ctor();
  *(uint32_t *)(self + 0xc) = 6;
  *(uint32_t *)(self + 8) = 0;
  *(uint64_t *)(self + 0x10) = 0;
  *(uint64_t *)(self + 0x18) = 0;
  allocate = BSTObjectArenaScrapAlloc_Allocate((uint64_t)(self), (uint64_t)(0x80));
  *(uint32_t *)(allocate + 0x68) = 0;
  *(uint64_t *)(allocate + 0x30) = 0;
  *(int64_t *)(self + 0x10) = allocate;
  return self;
}

// @f4 0x140064d40  bshavok/bhkAutoWorldMark.h:45
struct bhkAutoWorldMark;
struct bhkWorld;

class hknpBSWorld;
struct bhkAutoWorldMark
{
    void* pWorld; // +0x0
    int eMark; // +0x8
};

struct bhkWorld
{
    uint8_t pad0[0x60];
    hknpBSWorld* spWorldNP; // +0x60
};

extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
void hknpBSWorld_markForWrite(void*, bhkWorld*, int);
void hknpBSWorld_markForRead(void*, bhkWorld*, int);

bhkAutoWorldMark* bhkAutoWorldMark_ctor_bhkWorld(bhkAutoWorldMark* apArg1, bhkWorld* apArg2, int apArg3)
{
    apArg1->eMark = apArg3;
    if (bhkAutoWorldMark_UseEmptyMarks == 0)
    {
        void* value;
        if (apArg2 != 0)
        {
            value = apArg2->spWorldNP;
        }
        else
        {
            value = 0;
        }
        apArg1->pWorld = value;
        if (value == 0)
        {
            return apArg1;
        }
        if (apArg3 == 0)
        {
            hknpBSWorld_markForRead(value, apArg2, apArg3);
            return apArg1;
        }
        hknpBSWorld_markForWrite(value, apArg2, apArg3);
        return apArg1;
    }
    apArg1->eMark = 2;
    apArg1->pWorld = 0;
    return apArg1;
}

// @f4 0x140065000  Havok/physics/physics/collide/query/hknpCollisionQuery.inl:210
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpShapeCastQuery_ctor_hknpShape {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
class hknpBody;
class hknpCollisionFilter;

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		hkVector4f dir; dir.setXYZ_W(direction, fraction);
		dir.zeroIfTrue(dir.equalZero());
		hkVector4f invDir; invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
		invDir.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
		m_direction = dir;
		m_invDirection = invDir;
	}

	__forceinline void setEndPoints(hkVector4fParameter start, hkVector4fParameter end)
	{
		hkVector4f direction; direction.setSub(end, start);
		setDirection(direction, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
		m_origin = start;
	}
};

struct hknpCollisionQuery
{
	hknpCollisionFilter* m_filter;
	hkUint16 m_shapeTagCodec;
	hkUint32 m_filterData;
	void* m_userData;
	hkUint8 m_levelOfDetail;

	hknpCollisionQuery()
	{
		m_shapeTagCodec = 0xffff;
		m_filterData = 0;
		m_userData = 0;
		m_filter = 0;
		m_levelOfDetail = 0;
	}
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkcdRay m_ray;
	hkPadSpu<float> m_accuracy;
	hkPadSpu<float> m_startTolerance;
	hkPadSpu<float> m_hitTolerance;
	hkPadSpu<const hknpBody*> m_body;

	hknpShapeCastQuery(const hknpShape& shape, const hkVector4f& castStartPosition, const hkVector4f& castDirection);
};

// src: PC_PDB_2019 0x140065000
hknpShapeCastQuery::hknpShapeCastQuery(const hknpShape& shape, const hkVector4f& start, const hkVector4f& end)
: m_body(0)
{
	m_shape = &shape;
	m_accuracy = 0.001f;
	m_hitTolerance = 0.0f;
	m_startTolerance = 0.0f;
	m_ray.setEndPoints(start, end);
}
}   // namespace ns_hknpShapeCastQuery_ctor_hknpShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x140065150  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet {
// addr: 0x140065150
// src: public symbol PC_PDB_2019 0x140065150

struct Node {
    char pad[0x30];
    Node* next;
};

struct Block {
    char pad[0x30];
    Node* slots[8];
    char pad2[0x68 - 0x70 + 0x40];
    unsigned int count;
};

struct Policy {
    void* arena;
    unsigned int size;
    int used;
    Block* root;
    Node* nodes;
};

struct NoOp {
};

extern "C" void BSTBTreePolicy_ClearNode_TESObjectREFR_BSTScrapSet(Policy* self, Node** node, NoOp& functor, bool freeMemory);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(const Policy* self, void* p);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Policy* self);

void BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(Policy* self)
{
    Block* block = self->root;
    if (block) {
        NoOp functor;
        unsigned int n = *(unsigned int*)((char*)block + 0x68);
        if (n) {
            Node** p = (Node**)((char*)block + 0x30);
            do {
                BSTBTreePolicy_ClearNode_TESObjectREFR_BSTScrapSet(self, p, functor, true);
                ++p;
                --n;
            } while (n);
            BSTBTreePolicy_ClearNode_TESObjectREFR_BSTScrapSet(self, p, functor, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(self, block);
        self->used += -6;
    }
    Node** pp = (Node**)&self->root;
    *pp = 0;
    Node* node = self->nodes;
    while (node) {
        Node* cur = node;
        node = node->next;
        BSTObjectArenaScrapAlloc_Deallocate(self, cur);
    }
    self->size = 0;
    BSTObjectArenaScrapAllocBase_dtor(self);
}
}   // namespace ns_BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet

// @f4 0x140065230  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESObjectCELL_BSTSetKeyValuePolicy {
class TESObjectCELL;

class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
public:
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void Deallocate(void* apMemory, bool abAligned);
};
extern char MemoryManager_Instance_cbuffer[];       // MemoryManager singleton buffer
extern uint32_t MemoryManager_Instance_uiinitFence;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

struct CellSetEntry {
    const TESObjectCELL* value;   // 00
    CellSetEntry* next;           // 08
};

class CellSetKernel {   // BSTScatterTableKernel<...TESObjectCELL const*...>
public:
    static void BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_BSTSetKeyValuePolicy(const TESObjectCELL* const& arKey, const TESObjectCELL* const& arValue);   // BSTScatterTableKernel<...>::NoOpFunctor
};

// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const*, TESObjectCELL const*, BSTSetKeyValuePolicy, ...>>
class CellSetBase {
public:
    ~CellSetBase();
    uint32_t pad00;
    uint32_t uiCapacity;    // 04
    uint32_t uiFree;        // 08
    uint32_t uiFreeIndex;   // 0c
    const void* pSentinel;  // 10
    uint64_t pad18;
    CellSetEntry* pEntries; // 20
};

CellSetBase::~CellSetBase() {
    if (pEntries) {
        CellSetEntry* pEntry = pEntries;
        uint32_t uiRemaining = uiCapacity;
        while (uiRemaining) {
            --uiRemaining;
            if (pEntry->next) {
                CellSetKernel::BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_BSTSetKeyValuePolicy(pEntry->value, pEntry->value);
                pEntry->next = 0;
            }
            ++pEntry;
        }
        void* pMemory = pEntries;
        GetMemoryManager().Deallocate(pMemory, false);
        uiCapacity = 0;
        uiFree = 0;
        pEntries = 0;
        uiFreeIndex = 0;
    } else {
        uiCapacity = 0;
        uiFree = 0;
        uiFreeIndex = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESObjectCELL_BSTSetKeyValuePolicy

// @f4 0x1400653a0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpCollisionResult_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1400653a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[12];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpCollisionResult_hkContainerHeapAllocator_dtor

// @f4 0x140065410  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hknpCollisionResult_10_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x140065410)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[12];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_hknpCollisionResult_10_hkContainerHeapAllocator_dtor

// @f4 0x140065470  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpSphereShape_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpSphereShape_dtor

// @f4 0x140065550  Havok/physics/physics/collide/query/collector/hknpAllHitsCollector.inl:16
namespace ns_hknpAllHitsCollector_dtor {
// addr: 0x140065550
// src: PC_PDB_2019 0x140065550
// src: RTTI hknpAllHitsCollector::~hknpAllHitsCollector


extern "C" const __m128 g_vectorfConstants_34_m128_f32_0;   // hkSimdReal max constant
extern void* hknpAllHitsCollector_vftable[];             // hknpAllHitsCollector vftable
extern void* hkBaseObject_vftable[];             // hkBaseObject vftable

struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl
{
    void* slots[4];
    void (*BufFree)(hkMemoryAllocator* self, void* memory, int bytes);   // 0x20
};

struct hkMemoryAllocator
{
    hkMemoryAllocatorVtbl* vtbl;
    void BufFree(void* memory, int bytes) { vtbl->BufFree(this, memory, bytes); }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct LocalHkBaseObject
{
    void* vftable;

    ~LocalHkBaseObject()
    {
        vftable = hkBaseObject_vftable;
    }
};

struct hknpCollisionQueryCollector : LocalHkBaseObject
{
    uint32_t earlyOutThreshold;     // 0x08
    uint32_t pad0c;
    __m128 earlyOutDistance;        // 0x10
};

struct hkHitArray
{
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void* data;                 // 0x20
    int size;                   // 0x28
    int capacityAndFlags;       // 0x2c

    void clear() { size = 0; }
    int getCapacity() const { return capacityAndFlags & CAPACITY_MASK; }

    ~hkHitArray()
    {
        if ((capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator_s_alloc.BufFree(data, getCapacity() * 96);
        data = 0;
        capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

// hknpAllHitsCollector
struct hknpAllHitsCollector : hknpCollisionQueryCollector
{
    hkHitArray hits;  // 0x20

    void hknpAllHitsCollector_dtor();
};

void hknpAllHitsCollector::hknpAllHitsCollector_dtor()
{
    vftable = hknpAllHitsCollector_vftable;
    _mm_store_ps((float*)&earlyOutDistance, g_vectorfConstants_34_m128_f32_0);
    hits.clear();
    hits.~hkHitArray();
    LocalHkBaseObject::~LocalHkBaseObject();
}
}   // namespace ns_hknpAllHitsCollector_dtor

// @f4 0x1400655f0  Havok/physics/physics/collide/query/collector/hknpAllHitsCollector.h:21
namespace ns_hknpAllHitsCollector_operator_delete {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct ThreadPoolState
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hknpAllHitsCollector_operator_delete(void* p)
{
    if (p == 0)
        return;
    ThreadPoolState* state = (ThreadPoolState*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* pool = (hkMemoryAllocator*)state->unk58;
    pool->unk10(p, 0x3f0);
}
}   // namespace ns_hknpAllHitsCollector_operator_delete

// @f4 0x140065630  bshavok/bhkCollisionFilter.h:323
namespace ns_hknpBSCustomCollisionFilter_operator_delete {
// The heap a thread frees its objects to.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, int32_t bytes);
};

// The per-thread set of heaps; only the general heap is used here.
struct MemoryRouter {
    uint8_t unk00[0x58];
    hkMemoryAllocator* heap;
};

// The start of every object that records its own allocation size.
struct SizedObject {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

// The thread-local slot that holds the current thread's memory router.
extern DWORD hkMemoryRouter_s_memoryRouter;

// Returns an object's block to the current thread's heap, using the size the object
// recorded when it has one and the caller's size otherwise.
void hknpBSCustomCollisionFilter_operator_delete(void* p, uint64_t nbytes)
{
    SizedObject* object = static_cast<SizedObject*>(p);
    int32_t size = static_cast<int32_t>((object->memSize == 0xffff) ? nbytes : object->memSize);
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->heap->unk10(p, size);
}
}   // namespace ns_hknpBSCustomCollisionFilter_operator_delete

// @f4 0x140065680  Havok/physics/physics/collide/filter/hknpCollisionFilter.h:60
namespace ns_hknpCollisionFilter_operator_delete {
// The heap a thread frees its objects to.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, int32_t bytes);
};

// The per-thread set of heaps; only the general heap is used here.
struct MemoryRouter {
    uint8_t unk00[0x58];
    hkMemoryAllocator* heap;
};

// The start of every object that records its own allocation size.
struct SizedObject {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

// The thread-local slot that holds the current thread's memory router.
extern DWORD hkMemoryRouter_s_memoryRouter;

// Returns an object's block to the current thread's heap, using the size the object
// recorded when it has one and the caller's size otherwise.
void hknpCollisionFilter_operator_delete(void* p, uint64_t nbytes)
{
    SizedObject* object = static_cast<SizedObject*>(p);
    int32_t size = static_cast<int32_t>((object->memSize == 0xffff) ? nbytes : object->memSize);
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->heap->unk10(p, size);
}
}   // namespace ns_hknpCollisionFilter_operator_delete

// @f4 0x1400656d0  Havok/physics/physics/collide/query/collector/hknpFlippedGetClosestPointsQueryCollector.h:22
namespace ns_hknpFlippedGetClosestPointsQueryCollector_operator_delete {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hknpFlippedGetClosestPointsQueryCollector_operator_delete(void* p)
{
    if (p != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)threadData->unk58;
        allocator->unk10(p, 0x30);
    }
}
}   // namespace ns_hknpFlippedGetClosestPointsQueryCollector_operator_delete

// @f4 0x1400661b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectCELL_BSTSetKeyValuePolicy {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_TESObjectCELL_BSTSetKeyValuePolicy(Object* apArg1, unsigned char apArg2)
{
    apArg1->m8 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectCELL_BSTSetKeyValuePolicy

// @f4 0x140066200
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_TESObjectREFR(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_TESObjectREFR

// @f4 0x140066250
namespace ns_hknpAllHitsCollector_scalar_deleting_dtor {
// addr: 0x140066250
// src: RTTI, PC_PDB_2019 0x140066250


// hknpAllHitsCollector scalar deleting destructor: resets the early out fraction, releases the hit array,
// restores the base vtable, then optionally frees the object from the thread's Havok heap.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index
extern void* hknpAllHitsCollector_vftable[];      // hknpAllHitsCollector vftable
extern void* hkBaseObject_vftable[];      // hkBaseObject vftable
extern __m128 g_vectorfConstants_34_m128_f32_0;       // early out fraction reset value

struct hkMemoryAllocator
{
    virtual void Unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* p, int numBytes);
    virtual void bufAlloc();
    virtual void bufFree(void* p, int numBytes);
};

struct LocalHkMemoryRouter
{
    uint8_t unk00[0x58];
    hkMemoryAllocator* heap;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];   // hkContainerHeapAllocator allocator

struct hknpCollisionResult
{
    uint8_t unk00[0x60];
};

struct hkArray
{
    hknpCollisionResult* data;
    int32_t size;
    int32_t capacityAndFlags;

    void clear()
    {
        for (int i = size - 1; i >= 0; --i)
            data[i].~hknpCollisionResult();
        size = 0;
    }

    void releaseMemory()
    {
        if (capacityAndFlags >= 0)
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(hknpCollisionResult));
    }
};

struct hknpAllHitsCollector
{
    void* vftable;
    uint8_t unk08[0x10 - 0x08];
    __m128 earlyOutHitFraction;
    hkArray hits;
    uint8_t unk30[0x3f0 - 0x30];

    void reset()
    {
        earlyOutHitFraction = g_vectorfConstants_34_m128_f32_0;
        hits.clear();
    }

    hknpAllHitsCollector* hknpAllHitsCollector_scalar_deleting_dtor(uint32_t flags);
};

hknpAllHitsCollector* hknpAllHitsCollector::hknpAllHitsCollector_scalar_deleting_dtor(uint32_t flags)
{
    vftable = hknpAllHitsCollector_vftable;
    reset();
    hits.releaseMemory();
    hits.data = 0;
    hits.capacityAndFlags = (int32_t)0x80000000;
    vftable = hkBaseObject_vftable;

    if (flags & 1)
    {
        LocalHkMemoryRouter* router = (LocalHkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->heap->blockFree(this, 0x3f0);
    }

    return this;
}
}   // namespace ns_hknpAllHitsCollector_scalar_deleting_dtor

// @f4 0x1400662f0
namespace ns_hknpBSCustomCollisionFilter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

// src: PC_PDB_2019 0x1400662f0
hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpBSCustomCollisionFilter_scalar_deleting_dtor

// @f4 0x140066350
namespace ns_hknpCollisionFilter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCollisionFilter_scalar_deleting_dtor

// @f4 0x1400663b0
namespace ns_hknpFlippedGetClosestPointsQueryCollector_scalar_deleting_dtor {
// addr: 0x1400663b0
// src: RTTI


extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable[];

struct hkMemoryAllocator
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void BlockFree(void* p, int numBytes);
};

struct MemoryRouter
{
    uint8_t unk00[0x58];
    hkMemoryAllocator* heap;
};

struct hknpFlippedGetClosestPointsQueryCollector
{
    void* vftable;
};

hknpFlippedGetClosestPointsQueryCollector* hknpFlippedGetClosestPointsQueryCollector_scalar_deleting_dtor(hknpFlippedGetClosestPointsQueryCollector* object, uint32_t flags)
{
    object->vftable = hkBaseObject_vftable;

    if (flags & 1)
    {
        MemoryRouter* router = (MemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->heap->BlockFree(object, 0x30);
    }

    return object;
}
}   // namespace ns_hknpFlippedGetClosestPointsQueryCollector_scalar_deleting_dtor

// @f4 0x140066410  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESObjectREFR_BSTScrapSet {
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESObjectREFR_BSTScrapSet(int64_t self,int64_t apNode,uint32_t auiIndex)
{
  memcpy_s((void *)(self), (size_t)(8), (const void *)(apNode + (uint64_t)auiIndex * 8), (size_t)(8));
  *(uint64_t *)(self + 8) = *(uint64_t *)(apNode + 0x30 + (uint64_t)(auiIndex + 1) * 8);
  return;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESObjectREFR_BSTScrapSet

// @f4 0x140066460  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectREFR_NiPointer {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate_TESObjectREFR_NiPointer(uint64_t self,uint32_t auiCount)
{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)((uint64_t)auiCount * 0x18), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectREFR_NiPointer

// @f4 0x1400664b0  bscore/BSTScatterTable.h:1665
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_BSTSetKeyValuePolicy(uint64_t self,uint32_t auiCount)
{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)((uint64_t)auiCount << 4), (uint64_t)(0), (uint64_t)(0));
  return;
}

// @f4 0x140066540  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_TESObjectREFR_BSTScrapSet {
// addr: 0x140066540
// src: reasoned; PC_PDB_2019 0x140066540 (BSTBTreePolicy ClearImpl, param abFreeMemory, local functor)

struct Node
{
    char pad[0x30];
    Node* pNext;               // +0x30
};

struct NoOpFunctor
{
};

struct Policy
{
    void* pad0;                // +0x00
    unsigned int uiSize;       // +0x08
    Node* pRoot;               // +0x10
    Node* pFreeList;           // +0x18
};

extern "C" void BSTBTreePolicy_ClearNode_TESObjectREFR_BSTScrapSet(Policy* self, Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(const Policy* self, void* apMem);

void BSTBTreePolicy_ClearImpl_TESObjectREFR_BSTScrapSet(Policy* self, bool abFreeMemory)
{
    NoOpFunctor functor;
    BSTBTreePolicy_ClearNode_TESObjectREFR_BSTScrapSet(self, &self->pRoot, functor, abFreeMemory);
    if (abFreeMemory) {
        Node* pNode = self->pFreeList;
        while (pNode) {
            Node* pDead = pNode;
            pNode = pNode->pNext;
            BSTObjectArenaScrapAlloc_Deallocate(self, pDead);
        }
    }
    self->uiSize = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_TESObjectREFR_BSTScrapSet

// @f4 0x140066600  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR_NiPointer {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR_NiPointer(void* apArg1, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apBlock, 0);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR_NiPointer

// @f4 0x140066640  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectCELL_BSTSetKeyValuePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate_TESObjectCELL_BSTSetKeyValuePolicy(void* apArg1, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apBlock, 0);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectCELL_BSTSetKeyValuePolicy

// @f4 0x140066680  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_TESObjectREFR_BSTScrapSet {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void*, void*);
void BSTBTreePolicy_DeleteNode_TESObjectREFR(void* self, void* apNode, bool abFreeMemory) {

    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(self, apNode);
        *(int*)((char*)self + 0xc) -= 6;
        return;
    }
    void* n = *(void**)((char*)self + 0x18);
    *(unsigned int*)((char*)apNode + 0x68) = 0;
    *(void**)((char*)apNode + 0x30) = n;
    *(void**)((char*)self + 0x18) = apNode;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_TESObjectREFR_BSTScrapSet

// @f4 0x140066750  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_int_TESObjectCELL_HeightFieldCaster_2 {
// src: PC_PDB_2019 0x140066750
// Shared/Havok/HeightFieldCaster.cpp
// Bucket-chain lookup in the scatter-table kernel.

class TESObjectCELL;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                     // +0x00
    Value value;                 // +0x08
    BSTScatterTableEntry* next;  // +0x10
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int Size>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, Key const& aKey) const;

    unsigned int m_unk00;      // +0x00
    unsigned int m_uiMask;     // +0x04
    unsigned int m_unk08;      // +0x08
    unsigned int m_unk0C;      // +0x0C
    const Entry* m_pSentinel;  // +0x10
};

typedef BSTScatterTableEntry<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage> HeightFieldEntry;

typedef BSTScatterTableTraits<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<int>,
                              BSTScatterTableHeapAllocator<HeightFieldEntry>, 8>
    HeightFieldTraits;

typedef BSTScatterTableKernel<HeightFieldTraits> HeightFieldKernel;

template <>
const HeightFieldKernel::Entry* HeightFieldKernel::GetAt(
    const Entry* apTable, unsigned int aHashValue, int const& aKey) const
{
    const Entry* pResult = nullptr;
    const Entry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiMask - 1)] : nullptr;
    if (pEntry && pEntry->next)
    {
        do
        {
            if (pEntry->key == aKey)
            {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->next;
        } while (pEntry && pEntry != m_pSentinel);
    }
    return pResult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_int_TESObjectCELL_HeightFieldCaster_2

// @f4 0x140066800  bscore/BSTScatterTable.h:1133
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_int_TESObjectCELL(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}

// @f4 0x140066890  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESObjectCELL_BSTSetKeyValuePolicy {
// src: PC_PDB_2019 0x140066890


namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned __int64 aValue, unsigned int aSeed);
}

struct BSTScatterTableEntry
{
    const TESObjectCELL* key;   // +0x00
    BSTScatterTableEntry* next; // +0x08
};

class BSTScatterTableBase
{
public:
    bool GetAtImpl(const TESObjectCELL* const& aKey, const TESObjectCELL*& aValue) const;

    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, unsigned int aHashValue, const TESObjectCELL* const& aKey) const
    {
        const BSTScatterTableEntry* pResult = nullptr;
        const BSTScatterTableEntry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiMask - 1)] : nullptr;
        if (pEntry && pEntry->next)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != m_pSentinel);
        }
        return pResult;
    }

private:
    uint32_t m_unk00;                        // +0x00
    uint32_t m_uiMask;                       // +0x04
    uint32_t m_unk08;                        // +0x08
    uint32_t m_unk0C;                        // +0x0C
    const BSTScatterTableEntry* m_pSentinel; // +0x10
    uint64_t m_unk18;                        // +0x18
    const BSTScatterTableEntry* m_pTable;    // +0x20
};

bool BSTScatterTableBase::GetAtImpl(const TESObjectCELL* const& aKey, const TESObjectCELL*& aValue) const
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)aKey, 0);

    const BSTScatterTableEntry* pEntry = GetAt(m_pTable, hash, aKey);
    bool result = pEntry != nullptr;
    if (result)
        aValue = pEntry->key;
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESObjectCELL_BSTSetKeyValuePolicy

// @f4 0x140066950  shared/tesforms/world/TESWorldSpace.h:359
namespace ns_TESWorldSpace_GetCellFromKey {
// addr: 0x140066950
// src: PC_PDB_2019 0x140066950
// src: public symbol name, PC_PDB_2019 0x140066950

// TESWorldSpace::GetCellFromKey

// per-thread flag at .tls + 0x6f9
extern __declspec(thread) unsigned char TESDataHandler_bSaveLoad;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned int auiKey, unsigned int auiSeed);
}

// TESObjectCELL
struct TESObjectCELL
{
    unsigned char pad00[0x10];
    unsigned int iFormFlags;  // +0x10
};

struct CellMapEntry
{
    int iKey;                               // +0x00
    unsigned char pad04[4];                 // +0x04
    TESObjectCELL* pValue;        // +0x08
    CellMapEntry* pNext;          // +0x10
};

struct CellMap
{
    unsigned char pad00[0x0c];
    unsigned int uiCapacity;                // +0x0c
    unsigned char pad10[0x08];
    CellMapEntry* pSentinel;      // +0x18
    unsigned char pad20[0x08];
    CellMapEntry* pEntries;       // +0x28
};

struct CellMapIterator
{
    CellMapEntry* pEntry;
};

// TESWorldSpace
struct TESWorldSpace
{
    unsigned char pad00[0x40];
    CellMap kCellMap;  // +0x40

    TESObjectCELL* TESWorldSpace_GetCellFromKey(unsigned int auiKey) const;
};

inline bool TestBit(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

inline CellMapIterator MakeIterator(CellMapEntry* apEntry)
{
    CellMapIterator kIt = { apEntry };
    return kIt;
}

inline CellMapIterator Find(const CellMap& arMap, const unsigned int& auiKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    CellMapEntry* pEntry = arMap.pEntries;
    if (pEntry == nullptr)
        return MakeIterator(nullptr);
    pEntry = &pEntry[uiHash & (arMap.uiCapacity - 1)];
    if (pEntry == nullptr || pEntry->pNext == nullptr)
        return MakeIterator(nullptr);
    do
    {
        if (pEntry->iKey == static_cast<int>(auiKey))
            return MakeIterator(pEntry);
        pEntry = pEntry->pNext;
    } while (pEntry != nullptr && pEntry != arMap.pSentinel);
    return MakeIterator(nullptr);
}

inline bool GetAt(const CellMap& arMap, unsigned int auiKey, TESObjectCELL*& arpValue)
{
    CellMapIterator kIt = Find(arMap, auiKey);
    if (kIt.pEntry == nullptr)
        return false;
    arpValue = kIt.pEntry->pValue;
    return true;
}

TESObjectCELL* TESWorldSpace::TESWorldSpace_GetCellFromKey(unsigned int auiKey) const
{
    TESObjectCELL* pCell = nullptr;
    GetAt(kCellMap, auiKey, pCell);
    if (pCell != nullptr && !TestBit(pCell->iFormFlags, 3) && TESDataHandler_bSaveLoad == 0)
        pCell = nullptr;
    return pCell;
}
}   // namespace ns_TESWorldSpace_GetCellFromKey

// @f4 0x140066a30  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_TESObjectCELL {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains(Owner* owner, const uint64_t& arElem)
{
    return owner->table.find(arElem) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_TESObjectCELL

// @f4 0x140066ae0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectREFR_NiPointer {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x10];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_NiPointer(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_TESObjectREFR_NiPointer(Entry* apTable)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &apTable[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectREFR_NiPointer

// @f4 0x140066b40  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_BSTSetKeyValuePolicy {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[8];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_BSTSetKeyValuePolicy(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_TESObjectCELL_BSTSetKeyValuePolicy(Entry* apTable)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &apTable[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_BSTSetKeyValuePolicy

// @f4 0x140066b90  gamebryo/corelibs/nimain/NiAVObject.inl:18
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t NiAVObject_GetParent_HeightFieldCaster(Word28Holder* object)
{
    return object->unk28;
}

// @f4 0x140066ba0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_int_Hash {
// src: PC_PDB_2019 0x140066ba0

// The CRC helper the hash policies use is not part of the shared headers.
namespace BSCRC32
{

// Folds one value into a running CRC.
void GenerateCRC(unsigned int& auiResult, unsigned int auiData, unsigned int auiSeed);

}  // namespace BSCRC32

// The default hash policy of the scatter table: it hashes a key with the game's CRC.
template <class T>
class BSTScatterTableDefaultHashPolicy
{
public:
    unsigned int Hash(const T& aKey) const;
};

template <class T>
unsigned int BSTScatterTableDefaultHashPolicy<T>::Hash(const T& aKey) const
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, aKey, 0);
    return uiHash;
}

template class BSTScatterTableDefaultHashPolicy<int>;
}   // namespace ns_BSTScatterTableDefaultHashPolicy_int_Hash

// @f4 0x140066bc0  bscore/BSTScatterTable.h:1634
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_TESObjectREFR_Hash_HeightFieldCaster(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}

// @f4 0x140066be0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESObjectCELL_Hash_HeightFieldCaster {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_TESObjectCELL_Hash_HeightFieldCaster(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESObjectCELL_Hash_HeightFieldCaster

// @f4 0x140066cf0  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_TESObjectREFR_BSTScrapSet {
void BSTBTreePolicy_MoveToNode_TESObjectREFR_BSTScrapSet(int64_t apDestNode,uint32_t auiDestIndex,int64_t apSourceNode,uint64_t auiSourceIndex,uint32_t auiCount)
{
  int64_t value1;

  if (auiCount != 0) {
    value1 = (uint64_t)auiCount << 3;
    memcpy_s((void *)(apDestNode + (uint64_t)auiDestIndex * 8), (size_t)(value1), (const void *)(apSourceNode + (auiSourceIndex & 0xffffffff) * 8), (size_t)(value1));
    memcpy_s((void *)(apDestNode + ((uint64_t)auiDestIndex + 7) * 8), (size_t)(value1), (const void *)(apSourceNode + ((auiSourceIndex & 0xffffffff) + 7) * 8), (size_t)(value1));
  }
  return;
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_TESObjectREFR_BSTScrapSet

// @f4 0x140066d70  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_TESObjectREFR_BSTScrapSet {
struct BSTObjectArenaScrapAlloc {
    void* Allocate(uint32_t auiSize) const;
    uint64_t pScrapHeap;
};
class TESObjectREFR;
template <class T> class BSTScrapSet { public: struct Entry { T key; }; };
template <class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy : public A {
public:
    struct Node {
        uint64_t keys[6];
        Node* pChildren[7];   // 30
        uint32_t uiCount;     // 68
        uint32_t pad6c;
        uint64_t unk70, unk78;
    };
private:
    Node* NewNode();
public:
    uint32_t unk08;
    uint32_t uiAllocatedQwords;   // 0c
    uint64_t unk10;
    Node* pFreeNodes;             // 18
};
typedef BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> RefTreePolicy;

// src: PC_PDB_2019 0x140066d70
template <>
RefTreePolicy::Node* RefTreePolicy::NewNode() {
    Node* pNode = pFreeNodes;
    if (pNode) {
        pFreeNodes = pNode->pChildren[0];
    } else {
        pNode = static_cast<Node*>(Allocate(sizeof(Node)));
        uiAllocatedQwords += 6;
    }
    pNode->pChildren[0] = 0;
    pNode->uiCount = 0;
    return pNode;
}
}   // namespace ns_BSTBTreePolicy_NewNode_TESObjectREFR_BSTScrapSet

// @f4 0x140066dc0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_BSTSetKeyValuePolicy {
class TESObjectCELL;

struct TESObjectCELL
{
    static void BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_BSTSetKeyValuePolicy(const TESObjectCELL* const& __formal, const TESObjectCELL* const& __formal2);
};

void TESObjectCELL::BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_BSTSetKeyValuePolicy(const TESObjectCELL* const&, const TESObjectCELL* const&)
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_BSTSetKeyValuePolicy

// @f4 0x140066dd0  shared/havok/HeightFieldCaster.cpp:89
struct HeightFieldCaster
{
    char pad[64];
    float fCastLen;
    float HeightFieldCaster_QCastLen();
};

float HeightFieldCaster::HeightFieldCaster_QCastLen()
{
    return fCastLen;
}

// @f4 0x140066de0  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_TESObjectREFR_BSTScrapSet_Entry {
extern "C" void BSTBTreePolicy_QContainsKeyImpl_TESObjectREFR(void* self);
// src: PC_PDB_2019 0x140066de0
void BSTHashMapBase_QContainsKey_BSTBTreePolicy_BSTScrapSet(void* self) { BSTBTreePolicy_QContainsKeyImpl_TESObjectREFR(self); }
}   // namespace ns_BSTHashMapBase_QContainsKey_TESObjectREFR_BSTScrapSet_Entry

// @f4 0x140066df0  bscore/bstbtree.h:347
// addr: 0x140066df0
// src: reasoned PC_PDB_2019 0x140066df0
bool BSTBTreePolicy_QContainsKeyImpl_TESObjectREFR(const uint8_t* self, const uint64_t* key)
{
    const uint8_t* node = *(const uint8_t* const*)(self + 0x10);
    bool result = false;
    if (node) {
        bool found = false;
        do {
        uint32_t n = *(const uint32_t*)(node + 0x68);
        uint32_t lo = 0, hi = n;
        while (lo < hi) {
            uint32_t mid = (lo + hi) >> 1;
            if (*key <= ((const uint64_t*)node)[mid]) hi = mid;
            else lo = mid + 1;
        }
        if (hi < n && ((const uint64_t*)node)[hi] == *key) { found = true; break; }
        node = *(const uint8_t* const*)(node + 0x30 + (uint64_t)hi * 8);
        } while (node);
        result = found;
    }
    return result;
}

// @f4 0x140066fa0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESObjectREFR_NiPointer {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class TESObjectREFR;

// src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    T* object;
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<TESObjectREFR*, NiPointer<TESObjectREFR>, BSTScatterTableDefaultKVStorage> RefrEntry;
typedef BSTScatterTableTraits<TESObjectREFR*, NiPointer<TESObjectREFR>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<TESObjectREFR*>, BSTScatterTableHeapAllocator<RefrEntry>, 8> RefrTraits;

// src: PC_PDB_2019 0x140066fa0
template void BSTScatterTableBase<RefrTraits>::Rehash();
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectREFR_NiPointer

// @f4 0x1400670b0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESObjectCELL_BSTSetKeyValuePolicy {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class TESObjectCELL;

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// A set entry keeps the key only.  src: PC_PDB_2019
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy> {
    Key key;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy> TableEntry;
typedef BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x1400670b0
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectCELL_BSTSetKeyValuePolicy

// @f4 0x1400671f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_NiPointer_BSTScatterTableHeapAllocator {
struct ScatterEntry {
    uint64_t key;
    uint8_t val[8];
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_NiPointer(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x1400671f0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectREFR_NiPointer(this, entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_NiPointer_BSTScatterTableHeapAllocator

// @f4 0x140067340  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;
};

struct ScatterTable;

extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    __forceinline ScatterEntry* GetNewEntry(ScatterEntry* entries) {
        ScatterEntry* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x140067340
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1400674e0  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet {
struct TESObjectREFR;

// B-tree node: entry elements at 0x00, child links at 0x30, used count at 0x68.
struct Node {
    TESObjectREFR* Entries[6];
    Node* pNodes[7];
    unsigned int uiUsedEntries;
};

// Batched set of entries accumulated during insertion.
struct EntryAccum {
    TESObjectREFR* EntryElem;
    Node* pNode;
};

struct NoOpFunctor {};

// Tracks whether the previous-value functor was actually invoked.
struct PreviousValueInvokedDetect {
    NoOpFunctor* rHandler;
    unsigned int uiUniqueKey;
};

struct BSTBTreePolicy {
    char pad0[8];
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
    bool SetAtImpl(TESObjectREFR* const& arKey, TESObjectREFR* const& arValue);
};

extern "C" bool BSTBTreePolicy_InsertEntry_TESObjectREFR_PreviousValueInvokedDetect(BSTBTreePolicy*, Node*, unsigned int*, EntryAccum*,
                              TESObjectREFR* const&, TESObjectREFR* const&,
                              PreviousValueInvokedDetect*, bool);
extern "C" Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy*, unsigned int);

// src: PC_PDB_2019 0x1400674e0
bool BSTBTreePolicy::SetAtImpl(TESObjectREFR* const& arKey,
                   TESObjectREFR* const& arValue)
{
    Node* pAvailNodes;
    if (this->pRoot == nullptr)
    {
        pAvailNodes = this->pAvailNodes;
        if (pAvailNodes != nullptr)
        {
            this->pAvailNodes = pAvailNodes->pNodes[0];
        }
        else
        {
            pAvailNodes = BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            uiAllocatedSize += 6;
        }
        pAvailNodes->uiUsedEntries = 0;
        this->pRoot = pAvailNodes;
        pAvailNodes->pNodes[0] = nullptr;
    }
    Node* pRoot = this->pRoot;

    EntryAccum arAccum;
    PreviousValueInvokedDetect arPreviousValue;
    NoOpFunctor functor;
    unsigned int aruiHeightModified;

    arPreviousValue.rHandler = &functor;
    arAccum.pNode = nullptr;
    aruiHeightModified = 0;
    arPreviousValue.uiUniqueKey = 1;

    bool inserted = BSTBTreePolicy_InsertEntry_TESObjectREFR_PreviousValueInvokedDetect(this, pRoot, &aruiHeightModified, &arAccum,
                                  arKey, arValue, &arPreviousValue, false);
    if (aruiHeightModified != 0)
    {
        Node* v10 = this->pAvailNodes;
        if (v10 != nullptr)
        {
            this->pAvailNodes = v10->pNodes[0];
        }
        else
        {
            v10 = BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            uiAllocatedSize += 6;
        }
        v10->uiUsedEntries = 1;
        v10->pNodes[0] = pRoot;
        v10->Entries[0] = arAccum.EntryElem;
        v10->pNodes[1] = arAccum.pNode;
        this->pRoot = v10;
    }
    uiActiveEntry += arPreviousValue.uiUniqueKey;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet

// @f4 0x140067600  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_NiPointer_BSTScatterTableHeapAllocator {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_TESObjectREFR_NiPointer(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_TESObjectREFR_NiPointer();  // grows the table
    void BSTScatterTableBase_SetAtImpl_TESObjectREFR_NiPointer_BSTScatterTableHeapAllocator(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_TESObjectREFR_NiPointer_BSTScatterTableHeapAllocator(const uint64_t& aKey, const uint64_t& aValue)
{
    uint32_t hash = HashKey(aKey);
    bool functor;
    while (!BSTScatterTableKernel_SetAt_TESObjectREFR_NiPointer(entries, hash, aKey, aValue, functor))
        BSTScatterTableBase_Rehash_TESObjectREFR_NiPointer();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_NiPointer_BSTScatterTableHeapAllocator

// @f4 0x140067690  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
class TESObjectCELL;
struct BSTSetKeyValuePolicy;

namespace BSCRC32 { void GenerateCRC(unsigned int& aResult, unsigned __int64 aData, unsigned int aSeed); }

template <class T> struct BSTScatterTableDefaultHashPolicy {
	unsigned int operator()(const T& aKey) const {
		unsigned int hash;
		BSCRC32::GenerateCRC(hash, (unsigned __int64)aKey, 0);
		return hash;
	}
};
template <class K, class V, class P> struct BSTScatterTableEntry { V value; BSTScatterTableEntry* next; };
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class P, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

template <class Traits> class BSTScatterTableKernel;
template <class K, class V, class P, class H, class A, unsigned int N>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, P, H, A, N> > {
public:
	typedef BSTScatterTableEntry<K, V, P> Entry;
	struct NoOpPreviousValueFunctor {};
	template <class F> bool SetAt(Entry* apEntries, unsigned int aHash, const K& aKey, const V& aValue, F& aFunctor);
	uint64_t unk00;
	uint32_t unk08;
	uint32_t uiCapacity;
	uint32_t uiFree;
	uint32_t uiLastFree;
	Entry* pSentinel;
	Entry* pEntries;
};

template <class Traits> class BSTScatterTableBase;
template <class K, class V, class P, class H, class A, unsigned int N>
class BSTScatterTableBase<BSTScatterTableTraits<K, V, P, H, A, N> > : public BSTScatterTableKernel<BSTScatterTableTraits<K, V, P, H, A, N> > {
	typedef BSTScatterTableKernel<BSTScatterTableTraits<K, V, P, H, A, N> > Kernel;
	void Rehash();
protected:
	bool SetAtImpl(const K& aKey, const V& aValue);
};

typedef BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
	BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>,
	BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy> >, 8> CellTraits;

// src: PC_PDB_2019 0x140067690
template <>
bool BSTScatterTableBase<CellTraits>::SetAtImpl(const TESObjectCELL* const& aKey, const TESObjectCELL* const& aValue)
{
	Kernel::NoOpPreviousValueFunctor functor;
	unsigned int hash = BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>()(aKey);
	bool result;
	while (!(result = this->SetAt(this->pEntries, hash, aKey, aValue, functor))) {
		Rehash();
	}
	return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140067850  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_TESObjectREFR_BSTScrapSet {
// src: PC_PDB_2019 0x140067850

class TESObjectREFR;

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T m_key;
    };
};

struct BSTObjectArenaScrapAlloc
{
};

template <class Key, class Value, class Entry, class Allocator, int MaxEntries, int Flags>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry m_entries[7];
        Node* m_children[8];
    };

private:
    static void ShiftRight(Node* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class Key, class Value, class Entry, class Allocator, int MaxEntries, int Flags>
void BSTBTreePolicy<Key, Value, Entry, Allocator, MaxEntries, Flags>::ShiftRight(Node* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int count = auiEnd - auiStart;
    if (count == 0)
        return;

    memmove_s(apNode->m_entries + auiStart + 1, count * sizeof(Entry),
              apNode->m_entries + auiStart, count * sizeof(Entry));
    memmove_s(apNode->m_children + auiStart + 1, count * sizeof(Node*),
              apNode->m_children + auiStart, count * sizeof(Node*));
}

template class BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>;
}   // namespace ns_BSTBTreePolicy_ShiftRight_TESObjectREFR_BSTScrapSet

// @f4 0x1400678f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpCollisionResult_clearAndDeallocate {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h
// src: PC_PDB_2019 0x1400678f0 (void hkArrayBase<struct hknpCollisionResult>::_clearAndDeallocate(class hkMemoryAllocator &))

struct hknpCollisionResult
{
    uint8_t unknown000[0x60];
};


template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        const int SIZE_ELEM = sizeof(T);
        int numBytes = getCapacity() * SIZE_ELEM;
        void* dataPtr = m_data;
        alloc.bufFree(dataPtr, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hknpCollisionResult>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hknpCollisionResult_clearAndDeallocate

// @f4 0x140067da0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpCollisionResult_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x140067da0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[12];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpCollisionResult_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140067ee0  Havok/physics/physics/dynamics/world/hknpWorld.inl:107
namespace ns_hknpWorld_getBody {
// addr: 0x14005b500
// src: PC_PDB_2019 0x14005b500
// src: public symbol name, PC_PDB_2019 0x14005b500
// hknpWorld::getBodyUnchecked(bodyId): read-locked body lookup by body id

struct hknpBody {
    char pad[0x90];
};

struct hknpBodyId {
    int32_t value;
};

struct hknpThreadSafetyCheck {
    char pad[1];
};

extern "C" {
// acquireReadAccess
void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck* check) throw();
// releaseReadAccess
void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck* check) throw();
}

struct ReadAccessGuard {
    hknpThreadSafetyCheck& check;

    ReadAccessGuard(hknpThreadSafetyCheck& c) : check(c)
    {
        hknpThreadSafetyCheck_acquireReadAccess(&check);
    }

    ~ReadAccessGuard()
    {
        hknpThreadSafetyCheck_releaseReadAccess(&check);
    }

private:
    ReadAccessGuard& operator=(const ReadAccessGuard&);
};

struct hknpWorld {
    char pad000[0x20];
    hknpBody* m_bodyManager_m_bodies_m_data;
    char pad028[0x690 - 0x28];
    mutable hknpThreadSafetyCheck safetyCheck;

    const hknpBody& hknpWorld_getBody(hknpBodyId bodyId) const;
};

const hknpBody& hknpWorld::hknpWorld_getBody(hknpBodyId bodyId) const
{
    ReadAccessGuard guard(safetyCheck);
    return m_bodyManager_m_bodies_m_data[bodyId.value];
}
}   // namespace ns_hknpWorld_getBody

// @f4 0x140067f60  Havok/physics/physics/collide/shape/convex/hknpConvexShapeUtil.inl:283
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConvexShapeUtil_getClosestPoints_hkcdVertex {
// src: PC_PDB_2019 0x140067f60
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

extern const hkVector4f g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0, g_vectorfConstants_38_m128_f32_0;
extern const float real_3fb33333;

class hkcdVertex : public hkVector4f {};
namespace hkcdGsk {
    enum GetClosestPointStatus { LAST_USABLE=4 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<unsigned> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA,m_pointAinA;
    };
    struct Cache {
        unsigned char m_vertexIds[4],m_dimAb;
    };
    GetClosestPointStatus getClosestPoint(const hkcdVertex*,int,const hkcdVertex*,int,
        const GetClosestPointInput&, Cache* __restrict, GetClosestPointOutput&);
}
static_assert(sizeof(hkcdGsk::GetClosestPointInput)==112 && sizeof(hkcdGsk::GetClosestPointOutput)==48 && sizeof(hkcdGsk::Cache)==5,"closest point ABI");
static __forceinline void closestOnTriangle(const hkVector4f& p,const hkcdVertex* v,hkVector4f& closest) {
    hkVector4f lo,hi;
    lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0,g_vectorfConstants_38_m128_f32_0);
    hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0,g_vectorfConstants_33_m128_f32_0);
    hkVector4f e0,e1,e2,d0,d1,d2;
    e0.setSub(v[1],v[0]);
    e1.setSub(v[2],v[1]);
    d1=p;
    e2.setSub(v[0],v[2]);
    d2=p;
    d0.setSub(p,v[0]);
    d1.sub(v[1]);
    d2.sub(v[2]);
    hkVector4f n,c0,c1,c2,side;
    n.setCross(e0,e1);
    c0.setCross(e0,d0);
    c1.setCross(e1,d1);
    c2.setCross(e2,d2);
    hkVector4fUtil::dot3_1vs3(n,c0,c1,c2,side);
    if (side.greater(lo).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        hkSimdFloat32 t;
        t.setDiv<HK_ACC_12_BIT,HK_DIV_SET_ZERO>(n.dot<3>(d0),n.lengthSquared<3>());
        closest.setSubMul(p,n,t);
    } else {
        hkVector4f lengths,dots,ts;
        hkVector4fUtil::dot3_3vs3(e0,e0,e1,e1,e2,e2,lengths);
        hkVector4fUtil::dot3_3vs3(d0,e0,d1,e1,d2,e2,dots);
        ts.setDiv<HK_ACC_12_BIT,HK_DIV_SET_ZERO>(dots,lengths);
        ts.setClamped(ts,lo,hi);
        d1.subMul(e1,ts.getComponent<1>());
        d2.subMul(e2,ts.getComponent<2>());
        d0.subMul(e0,ts.getComponent<0>());
        hkVector4f& best=d0;
        best.setSelect(d1.lengthSquared<3>().greater(d0.lengthSquared<3>()),d0,d1);
        best.setSelect(best.lengthSquared<3>().less(d2.lengthSquared<3>()),best,d2);
        closest.setSub(p,best);
    }
}

class hknpConvexShapeUtil {
public:
    static bool getClosestPoints(const hkcdVertex*,int,float,const hkcdVertex*,int,float,
        const hkTransformf&,hkSimdFloat32*,hkVector4f* __restrict,hkVector4f* __restrict);
};
bool hknpConvexShapeUtil::getClosestPoints(const hkcdVertex* queryVertices,int numQueryVertices,float queryRadius,
    const hkcdVertex* targetVertices,int numTargetVertices,float targetRadius,const hkTransformf& queryToTarget,
    hkSimdFloat32* distance,hkVector4f* __restrict normal,hkVector4f* __restrict pointOnTarget)
{
    const hkSimdFloat32 radiusA=hkSimdFloat32::fromFloat(queryRadius);
    const hkSimdFloat32 radiusB=hkSimdFloat32::fromFloat(targetRadius);
    const hkSimdFloat32 radii=radiusA+radiusB;
    if (numQueryVertices==1 && numTargetVertices==3) {
        hkVector4f p,closest,dir;
        p._setTransformedPos(queryToTarget,queryVertices[0]);
        closestOnTriangle(p,targetVertices,closest);
        dir.setSub(p,closest);
        const hkSimdFloat32 d=dir.normalizeWithLength<3>()-radii;
        if (d.isLess(*distance)) {
            hkVector4f hit;
            hit.setAddMul(closest,dir,radiusB);
            *pointOnTarget=hit;
            *distance=d;
            *normal=dir;
            return true;
        }
        return false;
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate=real_3fb33333;
        input.m_handlePenetration=1;
        input.m_coreCollisionTolerance=hkSimdFloat32::convert(g_vectorfConstants_33_m128_f32_0.m_quad);
        input.m_aTb=queryToTarget;
        hkcdGsk::Cache cache={{0,0,0,0},0x41};
        hkcdGsk::GetClosestPointOutput output;
        const hkcdGsk::GetClosestPointStatus status=hkcdGsk::getClosestPoint(
            targetVertices,numTargetVertices,queryVertices,numQueryVertices,input,&cache,output);
        hkSimdFloat32 d;
        d.setSub(output.m_distance,radii);
        if (status<=hkcdGsk::LAST_USABLE && d.isLess(*distance)) {
            hkVector4f hit;
            hit.setSubMul(output.m_pointAinA,output.m_normalInA,radiusB);
            *pointOnTarget=hit;
            *distance=d;
            normal->setNeg<4>(output.m_normalInA);
            return true;
        }
    }
    return false;
}
}   // namespace ns_hknpConvexShapeUtil_getClosestPoints_hkcdVertex
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x140068530  Havok/physics/physics/collide/shape/convex/hknpConvexShapeUtil.inl:328
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpConvexShapeUtil_getClosestPointsWithScale {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkcdVertex : public hkVector4f {};
class hknpShape;
class hknpShapeKeyMask;

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffffu, hknpBodyIdBaseDiscriminant> hknpBodyId;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpBody
{
public:
    const hknpBodyId& getId() const { return m_id; }

private:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_shapeState[0x10];
    hknpBodyId m_id;
};

struct hknpShapeKeyPath
{
    hknpShapeKey getKey() const { return m_key; }

    hknpShapeKey m_key;
    int m_numBits;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<hkReal> m_shapeConvexRadius;
    hkPadSpu<hkBool32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

namespace hknpCollisionQueryType
{
enum Enum { UNDEFINED = 0, CLOSEST_POINTS = 4 };
}

struct hknpCollisionResult
{
    struct BodyInfo
    {
        __forceinline void reset()
        {
            m_bodyId = hknpBodyId::invalid();
            m_shapeKey = ~hknpShapeKey(0);
            m_collisionFilterInfo = 0;
            m_userData = 0;
            m_materialId = hknpMaterialId::invalid();
        }

        __forceinline void set(const hknpShapeQueryInfo& shapeInfo, const hknpQueryFilterData& filterData)
        {
            const hknpBody* body = shapeInfo.m_body;
            const hknpBodyId& bodyId = body ? body->getId() : hknpBodyId::invalid();
            m_bodyId = bodyId;
            m_shapeKey = shapeInfo.m_shapeKeyPath.getKey();
            m_materialId = filterData.m_materialId;
            m_collisionFilterInfo = filterData.m_collisionFilterInfo;
            m_userData = filterData.m_userData;
        }

        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hknpShapeKey m_shapeKey;
        hkPadSpu<hkUint32> m_collisionFilterInfo;
        hkPadSpu<hkUlong> m_userData;
    };

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
enum GetClosestPointStatus { LAST_HIT_STATUS = 4 };

struct GetClosestPointInput
{
    hkTransformf m_bToA;
    hkBool32 m_computePenetration;
    hkSimdFloat32 m_maxDistance;
    hkReal m_toleranceScale;
};

struct Cache
{
    hkUint8 m_vertexIds[4];
    hkUint8 m_dimAndStatus;
};

struct GetClosestPointOutput
{
    hkSimdFloat32 m_distance;
    hkVector4f m_normalInA;
    hkVector4f m_pointInA;
};

GetClosestPointStatus getClosestPoint(const hkcdVertex* verticesA, int numVerticesA, const hkcdVertex* verticesB,
                                     int numVerticesB, const GetClosestPointInput& input, Cache* __restrict cache,
                                     GetClosestPointOutput& output);
}

struct hknpConvexShapeUtil
{
    static bool getClosestPointsWithScale(const hkcdVertex* queryVertices, int numQueryVertices,
                                          const hknpQueryFilterData& queryFilterData,
                                          const hknpShapeQueryInfo& queryShapeInfo,
                                          const hkcdVertex* targetVertices, int numTargetVertices,
                                          const hknpQueryFilterData& targetFilterData,
                                          const hknpShapeQueryInfo& targetShapeInfo,
                                          const hkTransformf& queryToTarget,
                                          hknpCollisionQueryCollector* __restrict collector);
};

extern const hkReal real_3fb33333;

namespace
{
template <class Index>
__forceinline void scaleVertices(hkcdVertex* scaledVertices, const hkcdVertex* vertices,
                                 int numVertices, const hknpShapeQueryInfo& shapeInfo)
{
    for (Index i = 0; i < numVertices; ++i) {
        hkcdVertex& output = scaledVertices[i];
        const hkcdVertex& vertex = vertices[i];
        hkVector4f scaled;
        scaled.setAddMul(shapeInfo.m_shapeScaleOffset, shapeInfo.m_shapeScale, vertex);
        // The fourth component encodes the vertex ID, not a position component.
        output.setXYZ_W(scaled, vertex);
    }
}

__forceinline void closestPointOnTriangle(const hkVector4f& point, const hkcdVertex* triangle,
                                          hkVector4f& closestPoint)
{
    hkVector4f minFraction, maxFraction;
    minFraction.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(), hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>());
    maxFraction.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkVector4f::getConstant<HK_QUADREAL_MAX>());
    hkVector4f edge0, edge1, edge2;
    edge0.setSub(triangle[1], triangle[0]);
    edge1.setSub(triangle[2], triangle[1]);
    edge2.setSub(triangle[0], triangle[2]);
    hkVector4f offset0, offset1, offset2;
    offset0.setSub(point, triangle[0]);
    offset1.setSub(point, triangle[1]);
    offset2.setSub(point, triangle[2]);

    hkVector4f normal, cross0, cross1, cross2;
    normal.setCross(edge0, edge1);
    cross0.setCross(edge0, offset0);
    cross1.setCross(edge1, offset1);
    cross2.setCross(edge2, offset2);

    hkVector4f side;
    hkVector4fUtil::dot3_3vs3(cross0, normal, cross1, normal, cross2, normal, side);
    if (side.greater(minFraction).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        hkSimdFloat32 fraction;
        fraction.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(normal.dot<3>(offset0), normal.lengthSquared<3>());
        closestPoint.setSubMul(point, normal, fraction);
    } else {
        // Project onto each segment, then choose the closest of the three edge points.
        hkVector4f lengthSquared, offsetDot, fractions;
        hkVector4fUtil::dot3_3vs3(edge0, edge0, edge1, edge1, edge2, edge2, lengthSquared);
        hkVector4fUtil::dot3_3vs3(offset0, edge0, offset1, edge1, offset2, edge2, offsetDot);
        fractions.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(offsetDot, lengthSquared);
        fractions.setClamped(fractions, minFraction, maxFraction);
        offset1.subMul(edge1, fractions.getComponent<1>());
        offset2.subMul(edge2, fractions.getComponent<2>());
        offset0.subMul(edge0, fractions.getComponent<0>());
        hkVector4f closest;
        closest = offset0;
        closest.setSelect(closest.lengthSquared<3>().less(offset1.lengthSquared<3>()), closest, offset1);
        closest.setSelect(closest.lengthSquared<3>().less(offset2.lengthSquared<3>()), closest, offset2);
        closestPoint.setSub(point, closest);
    }
}
}

// src: PC_PDB_2019 0x140068530
bool hknpConvexShapeUtil::getClosestPointsWithScale(const hkcdVertex* queryShapeVertices, int numQueryVertices,
                                                   const hknpQueryFilterData& queryShapeFilterData,
                                                   const hknpShapeQueryInfo& queryShapeInfo,
                                                   const hkcdVertex* targetShapeVertices, int numTargetShapeVertices,
                                                   const hknpQueryFilterData& targetShapeFilterData,
                                                   const hknpShapeQueryInfo& targetShapeInfo,
                                                   const hkTransformf& queryToTarget,
                                                   hknpCollisionQueryCollector* __restrict collector)
{
    if (queryShapeInfo.m_shapeIsScaled) {
        hkcdVertex* scaledVertices = hkAllocateStack<hkcdVertex>(numQueryVertices);
        scaleVertices<hkLong>(scaledVertices, queryShapeVertices, numQueryVertices, queryShapeInfo);
        queryShapeVertices = scaledVertices;
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        hkcdVertex* scaledVertices = hkAllocateStack<hkcdVertex>(numTargetShapeVertices);
        scaleVertices<int>(scaledVertices, targetShapeVertices, numTargetShapeVertices, targetShapeInfo);
        targetShapeVertices = scaledVertices;
    }

    hkReal queryRadiusValue, targetRadiusValue;
    targetRadiusValue = targetShapeInfo.m_shapeConvexRadius;
    queryRadiusValue = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 distance = collector->m_earlyOutThreshold;
    hkVector4f position, normal;
    normal.setZero();
    position.setZero();
    const hkSimdFloat32 targetRadius = hkSimdFloat32::fromFloat(targetRadiusValue);
    const hkSimdFloat32 radiusSum = hkSimdFloat32::fromFloat(queryRadiusValue) + targetRadius;
    bool hasHit;

    if (numQueryVertices == 1 && numTargetShapeVertices == 3) {
        hkVector4f point, pointOnTriangle, direction;
        point._setTransformedPos(queryToTarget, queryShapeVertices[0]);
        closestPointOnTriangle(point, targetShapeVertices, pointOnTriangle);
        direction.setSub(point, pointOnTriangle);
        const hkSimdFloat32 separation = direction.normalizeWithLength<3>() - radiusSum;
        if (separation.isLess(distance)) {
            normal = direction;
            distance = separation;
            hasHit = true;
            position.setAddMul(pointOnTriangle, direction, targetRadius);
        } else {
            hasHit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_toleranceScale = real_3fb33333;
        input.m_maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        input.m_computePenetration = 1;
        hkcdGsk::Cache cache = {{0, 0, 0, 0}, 0x41};
        input.m_bToA = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        const hkcdGsk::GetClosestPointStatus status = hkcdGsk::getClosestPoint(
            targetShapeVertices, numTargetShapeVertices, queryShapeVertices, numQueryVertices, input, &cache, output);
        hkSimdFloat32 separation;
        separation.setSub(output.m_distance, radiusSum);
        if (status <= hkcdGsk::LAST_HIT_STATUS && separation.isLess(distance)) {
            const hkVector4f& normalInA = output.m_normalInA;
            position = output.m_pointInA;
            hasHit = true;
            position.subMul(normalInA, targetRadius);
            distance = separation;
            normal.setNeg<4>(normalInA);
        } else {
            hasHit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(const_cast<hkcdVertex*>(targetShapeVertices), numTargetShapeVertices);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(const_cast<hkcdVertex*>(queryShapeVertices), numQueryVertices);
    }

    if (hasHit) {
        hknpCollisionResult hit;
        hit.m_fraction = distance.getReal();
        hit.m_queryType = hknpCollisionQueryType::CLOSEST_POINTS;
        hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, position);
        hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normal);
        hit.m_queryBodyInfo.set(queryShapeInfo, queryShapeFilterData);
        hit.m_hitBodyInfo.set(targetShapeInfo, targetShapeFilterData);
        collector->addHit(hit);
        return true;
    }
    return false;
}
}   // namespace ns_hknpConvexShapeUtil_getClosestPointsWithScale
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x140068f20  Havok/physics/physics/collide/query/collector/hknpAllHitsCollector.inl:37
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * hknpAllHitsCollector_getHits();
};

// hknpAllHitsCollector_getHits: returns the pointer stored at offset 0x20 of the object.
void * Object20::hknpAllHitsCollector_getHits()
{
    return this->unk20;
}

// @f4 0x140068f30  Havok/physics/physics/collide/query/collector/hknpFlippedGetClosestPointsQueryCollector.inl:33
namespace ns_hknpFlippedGetClosestPointsQueryCollector_getHits {
struct hknpFlippedGetClosestPointsQueryCollector;
struct hknpCollisionQueryCollector;

struct hknpFlippedGetClosestPointsQueryCollector
{
    uint8_t pad0[0x20];
    hknpCollisionQueryCollector* m_childCollector; // +0x20
};

struct hknpCollisionQueryCollector
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void hknpFlippedGetClosestPointsQueryCollector_getHits(const hknpFlippedGetClosestPointsQueryCollector* apArg1)
{
    apArg1->m_childCollector->vf6();
}
}   // namespace ns_hknpFlippedGetClosestPointsQueryCollector_getHits

// @f4 0x140068f40  Havok/common/base/math/matrix/hkRotationf.inl:11
extern unsigned char g_vectorfConstants_29_m128_f32_0[];

void* hkRotationf_getIdentity()
{
    return g_vectorfConstants_29_m128_f32_0;
}

// @f4 0x140068f50  Havok/common/base/container/freelistarray/hkfreelistarray.inl:297
namespace ns_hkFreeListArray_Iterator_getIndex {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned short m8; // +0x8
};

struct Object2
{
    unsigned short m0; // +0x0
};


Object2* hkFreeListArray_Iterator_getIndex(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m8;
    return apArg2;
}
}   // namespace ns_hkFreeListArray_Iterator_getIndex

// @f4 0x140068f60  Havok/common/base/math/vector/hkVector4f.inl:765
namespace ns_hkVector4f_getInt24W {
struct hkVector4f;

struct hkVector4f
{
    uint8_t pad0[0xc];
    int mc; // +0xc
    int getInt24W();
};


int hkVector4f::getInt24W()
{
    return mc & 0xc0ffffff;
}
}   // namespace ns_hkVector4f_getInt24W

// @f4 0x140068f70  Havok/physics/physics/hknptypes.inl:48
namespace ns_hknpShapeKeyPath_getKey {
struct hknpShapeKeyPath
{
    unsigned int getKey() const;

    unsigned int m_key;
    int m_size;
};

// src: PC_PDB_2019 0x140068f70
unsigned int hknpShapeKeyPath::getKey() const
{
    return m_key;
}
}   // namespace ns_hknpShapeKeyPath_getKey

// @f4 0x140068f80  Havok/physics/physics/collide/query/collector/hknpAllHitsCollector.inl:32
namespace ns_hknpAllHitsCollector_getNumHits {
// src: PC_PDB_2019 0x140068f80  hknpAllHitsCollector::getNumHits
struct hknpAllHitsCollector
{
    void** vtbl;              // 0x00
    uint8_t pad0[0x18];      // 0x08
    int numHits;              // 0x20
    virtual int getNumHits() const;
};

int hknpAllHitsCollector::getNumHits() const
{
    return numHits;
}
}   // namespace ns_hknpAllHitsCollector_getNumHits

// @f4 0x140068f90  Havok/physics/physics/collide/query/collector/hknpFlippedGetClosestPointsQueryCollector.inl:28
namespace ns_hknpFlippedGetClosestPointsQueryCollector_getNumHits {
struct hknpFlippedGetClosestPointsQueryCollector;
struct hknpCollisionQueryCollector;

struct hknpFlippedGetClosestPointsQueryCollector
{
    uint8_t pad0[0x20];
    hknpCollisionQueryCollector* m_childCollector; // +0x20
};

struct hknpCollisionQueryCollector
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hknpFlippedGetClosestPointsQueryCollector_getNumHits(const hknpFlippedGetClosestPointsQueryCollector* apArg1)
{
    apArg1->m_childCollector->vf5();
}
}   // namespace ns_hknpFlippedGetClosestPointsQueryCollector_getNumHits

// @f4 0x140068fa0  Havok/physics/physics/collide/shape/hknpShape.inl:190
namespace ns_hknpShape_getNumShapeKeyBits {
// src: PC_PDB_2019 0x140068fa0
class hknpShape {
public:
    unsigned char getNumShapeKeyBits() const;
};

unsigned char hknpShape::getNumShapeKeyBits() const
{
    return *(reinterpret_cast<const char*>(this) + 0x12);
}
}   // namespace ns_hknpShape_getNumShapeKeyBits

// @f4 0x140068fb0  Havok/common/base/math/matrix/hkTransformf.inl:37
namespace ns_hkTransformf_getRotation_HeightFieldCaster {
// src: PC_PDB_2019 0x140068fb0  hkTransformf::getRotation
struct hkRotationf;

struct hkTransformf
{
    void** vtbl;              // 0x00
    virtual hkRotationf& getRotation();
};

hkRotationf& hkTransformf::getRotation()
{
    return *(hkRotationf*)this;
}
}   // namespace ns_hkTransformf_getRotation_HeightFieldCaster

// @f4 0x140068fc0  Havok/common/base/math/matrix/hkTransformf.inl:42
namespace ns_hkTransformf_getRotation_HeightFieldCaster_2 {
// src: PC_PDB_2019 0x140068fc0  hkTransformf::getRotation const
struct hkRotationf;

struct hkTransformf
{
    void** vtbl;              // 0x00
    virtual const hkRotationf& getRotation() const;
};

const hkRotationf& hkTransformf::getRotation() const
{
    return *(const hkRotationf*)this;
}
}   // namespace ns_hkTransformf_getRotation_HeightFieldCaster_2

// @f4 0x140068fd0  Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance.inl:94
namespace ns_hknpShapeInstance_getScale {
// src: PC_PDB_2019 0x140068fd0
class hkVector4f;
class hknpShapeInstance {
public:
    class hkVector4f const & getScale() const;
};

class hkVector4f const & hknpShapeInstance::getScale() const
{
    return *reinterpret_cast<class hkVector4f const*>(reinterpret_cast<const char*>(this) + 0x40);
}
}   // namespace ns_hknpShapeInstance_getScale

// @f4 0x140068fe0  Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance.inl:99
namespace ns_hknpShapeInstance_getScaleMode {
// src: PC_PDB_2019 0x140068fe0
//
// hknpShapeInstance::getScaleMode: one bit of the instance's flag word chooses
// the scale mode, and the mode is the inverse of that bit.

class hknpShape
{
public:
	enum ScaleMode
	{
		kScaleMode_Uniform = 0
	};
};

struct hknpShapeInstance
{
	hknpShape::ScaleMode getScaleMode() const;
};

hknpShape::ScaleMode hknpShapeInstance::getScaleMode() const
{
	unsigned int uiFlags = *(unsigned int*)(this + 0xc);
	return (hknpShape::ScaleMode)((~(uiFlags >> 5)) & 1);
}
}   // namespace ns_hknpShapeInstance_getScaleMode

// @f4 0x140068ff0  Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance.inl:84
namespace ns_hknpShapeInstance_getShape {
class hknpShape;
struct hknpShapeInstance
{
    char pad[80];
    hknpShape* m_shape;
    const hknpShape* hknpShapeInstance_getShape();
};

const hknpShape* hknpShapeInstance::hknpShapeInstance_getShape()
{
    return m_shape;
}
}   // namespace ns_hknpShapeInstance_getShape

// @f4 0x140069000  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.inl:59
namespace ns_hknpCompoundShape_getShapeInstanceIterator {
// addr: 0x140069000
// src: PC_PDB_2019 0x140069000
// src: public symbol name, PC_PDB_2019 0x140069000

// hknpShapeInstance
struct LocalHknpShapeInstance
{
    char pad00[0x60];
    uint8_t m_empty;
    char pad61[0x1F];
};

// hkFreeListArray of shape instances
struct LocalHkFreeListArray
{
    LocalHknpShapeInstance* m_data;
    int m_size;
    int m_capacityAndFlags;
    int m_firstFree;

    bool isEmpty(short index) const { return m_data[index].m_empty != 0; }
};

// hkFreeListArray iterator
struct Iterator
{
    const LocalHkFreeListArray* m_array;
    int m_index;
    void init(const LocalHkFreeListArray& array)
    {
        int n = array.m_size;
        int* p = &m_index;
        *p = 0;
        m_array = &array;
        for (int i = 0; i < n; *p = i)
        {
            if (!m_array->isEmpty((short)*p))
            {
                return;
            }
            i = *p + 1;
        }
        *p = -1;
    }
};

// hknpCompoundShape
struct hknpCompoundShape
{
    char pad00[0x60];
    LocalHkFreeListArray m_instances;

    // getShapeInstanceIterator
    Iterator& hknpCompoundShape_getShapeInstanceIterator(Iterator& it) const;
};

Iterator& hknpCompoundShape::hknpCompoundShape_getShapeInstanceIterator(Iterator& it) const
{
    it.init(m_instances);
    return it;
}
}   // namespace ns_hknpCompoundShape_getShapeInstanceIterator

// @f4 0x140069050  Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance.inl:104
namespace ns_hknpShapeInstance_getShapeTag {
// NiMultiTargetTransformController is named by the game's RTTI. The shared
// headers do not define it yet, so only the layout this function reads is
// declared here, with the fields named by their offsets.
class NiObjectNET;
class NiTimeController;
class NiBlendTransformInterpolator;
class NiMultiTargetTransformController {
public:
    void* vtable;          // 0x00
    unsigned int m_uiRefCount;    // 0x08
    unsigned int unk0C;    // 0x0C
    void* unk10;           // 0x10
    void* unk18;           // 0x18
    void* unk20;           // 0x20
    void* unk28;           // 0x28
    void* unk30;           // 0x30
    NiObjectNET* m_pkTarget;           // 0x38
    NiTimeController* m_spNext_m_pObject;           // 0x40
    NiBlendTransformInterpolator* m_pkBlendInterps;           // 0x48
    void* m_ppkTargets;           // 0x50
    unsigned short m_usNumInterps;  // 0x58

    unsigned short hknpShapeInstance_getShapeTag();
};

static_assert(offsetof(NiMultiTargetTransformController, m_usNumInterps) == 0x58, "");

// Returns the 16-bit field at 0x58 (virtual slot 50).
unsigned short NiMultiTargetTransformController::hknpShapeInstance_getShapeTag()
{
    return m_usNumInterps;
}
}   // namespace ns_hknpShapeInstance_getShapeTag

// @f4 0x140069060  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkFreeListArrayElement_hknpShapeInstance_getSize {
// src: PC_PDB_2019 0x140069060  hkArrayBase::getSize
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkFreeListArrayElement_hknpShapeInstance_getSize

// @f4 0x140069070  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hknpCollisionResult_getSize {
// src: PC_PDB_2019 0x140069070  hkArrayBase::getSize
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpCollisionResult_getSize

// @f4 0x140069080  Havok/common/base/container/relarray/hkrelarray.inl:42
namespace ns_hkRelArray_hkcdVertex_getSize {
// src: PC_PDB_2019 0x140069080  hkRelArray::getSize
struct hkRelArray
{
    unsigned short size;      // 0x00
    unsigned short getSize() const;
};

unsigned short hkRelArray::getSize() const
{
    return size;
}
}   // namespace ns_hkRelArray_hkcdVertex_getSize

// @f4 0x140069090  Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance.inl:89
// src: PC_PDB_2019 0x140069090  hknpShapeInstance::getTransform
struct hkTransformf;

struct hknpShapeInstance
{
    virtual const hkTransformf& getTransform() const;
};

const hkTransformf& hknpShapeInstance::getTransform() const
{
    return *(const hkTransformf*)this;
}

// @f4 0x1400690a0  Havok/common/base/math/matrix/hkTransformf.inl:131
namespace ns_hkTransformf_getTranslation_HeightFieldCaster {
// src: PC_PDB_2019 0x1400690a0
class hkVector4f;
class hkTransformf {
public:
    class hkVector4f & getTranslation();
};

class hkVector4f & hkTransformf::getTranslation()
{
    return *reinterpret_cast<class hkVector4f*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x30);
}
}   // namespace ns_hkTransformf_getTranslation_HeightFieldCaster

// @f4 0x1400690b0  Havok/common/base/math/matrix/hkTransformf.inl:136
namespace ns_hkTransformf_getTranslation_HeightFieldCaster_2 {
// src: PC_PDB_2019 0x1400690b0
class hkVector4f;
class hkTransformf {
public:
    class hkVector4f const & getTranslation() const;
};

class hkVector4f const & hkTransformf::getTranslation() const
{
    return *reinterpret_cast<class hkVector4f const*>(reinterpret_cast<const char*>(this) + 0x30);
}
}   // namespace ns_hkTransformf_getTranslation_HeightFieldCaster_2

// @f4 0x1400690c0  Havok/common/base/container/freelistarray/hkfreelistarray.inl:303
struct Container
{
    void** data;
    int16_t index;
};

void* hkFreeListArray_Iterator_getValue(Container* container)
{
    int64_t index = container->index;
    void** data = container->data;
    return (uint8_t*)*data + (index << 7);
}

// @f4 0x1400690d0  Havok/physics/physics/collide/shape/convex/hknpConvexShape.h:154
// A record whose payload begins after the leading descriptor fields.
struct RecordData {
    uint8_t descriptor[0x30];
    uint32_t payload;
};

// Return the address of the payload held in the record.
uint32_t* hknpConvexShape_getVertices(RecordData* self) {
    return &self->payload;
}

// @f4 0x1400690e0  Havok/common/base/math/vector/sse/hkssevector4.inl:205
namespace ns_hkVector4f_greater {
class hkVector4fComparison {
public:
    __m128 m_mask;
};
class hkVector4f {
public:
    const hkVector4fComparison greater(const hkVector4f& a) const;
    __m128 m_quad;
};

// src: PC_PDB_2019 0x1400690e0
const hkVector4fComparison hkVector4f::greater(const hkVector4f& a) const {
    hkVector4fComparison ret;
    ret.m_mask = _mm_cmplt_ps(a.m_quad, m_quad);
    return ret;
}
}   // namespace ns_hkVector4f_greater

// @f4 0x1400690f0  Havok/physics/physics/collide/query/collector/hknpAllHitsCollector.inl:27
namespace ns_hknpAllHitsCollector_hasHit {
// src: PC_PDB_2019 0x1400690f0
// Shared/Havok/HeightFieldCaster.cpp

struct hknpCollisionResult;

// Collects every hit of a query into an in-place array.
class hknpAllHitsCollector {
public:
    virtual ~hknpAllHitsCollector();
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual void unusedSlot03();
    virtual bool hasHit() const;

    uint8_t pad08[0x18];
    hknpCollisionResult* m_hitsData;   // m_hits (hkInplaceArray) data
    int m_hitsSize;                    // m_hits size
};

// Whether the query found anything.
bool hknpAllHitsCollector::hasHit() const
{
    return m_hitsSize ? true : false;
}
}   // namespace ns_hknpAllHitsCollector_hasHit

// @f4 0x140069100  Havok/physics/physics/collide/query/collector/hknpFlippedGetClosestPointsQueryCollector.inl:23
namespace ns_hknpFlippedGetClosestPointsQueryCollector_hasHit {
struct hknpFlippedGetClosestPointsQueryCollector;
struct hknpCollisionQueryCollector;

struct hknpFlippedGetClosestPointsQueryCollector
{
    uint8_t pad0[0x20];
    hknpCollisionQueryCollector* m_childCollector; // +0x20
};

struct hknpCollisionQueryCollector
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void hknpFlippedGetClosestPointsQueryCollector_hasHit(const hknpFlippedGetClosestPointsQueryCollector* apArg1)
{
    apArg1->m_childCollector->vf4();
}
}   // namespace ns_hknpFlippedGetClosestPointsQueryCollector_hasHit

// @f4 0x140069620  Havok/physics/physics/collide/query/collector/hknpAllHitsCollector.inl:21
namespace ns_hknpAllHitsCollector_reset {
extern const __m128 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector {
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();

    __m128 m_earlyOut;
};

class hknpCollisionResult;
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    virtual void reset();

    hknpCollisionResult* m_hitsData;
    int m_hitsSize;
    int m_hitsCapacityAndFlags;
};

// src: PC_PDB_2019 0x140069620
void hknpAllHitsCollector::reset() {
    _mm_store_ps(reinterpret_cast<float*>(&m_earlyOut), g_vectorfConstants_34_m128_f32_0);
    m_hitsSize = 0;
}
}   // namespace ns_hknpAllHitsCollector_reset

// @f4 0x140069640  Havok/physics/physics/collide/query/collector/hknpFlippedGetClosestPointsQueryCollector.inl:18
namespace ns_hknpFlippedGetClosestPointsQueryCollector_reset {
struct hknpFlippedGetClosestPointsQueryCollector;
struct hknpCollisionQueryCollector;

struct hknpFlippedGetClosestPointsQueryCollector
{
    uint8_t pad0[0x20];
    hknpCollisionQueryCollector* m_childCollector; // +0x20
};

struct hknpCollisionQueryCollector
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void hknpFlippedGetClosestPointsQueryCollector_reset(hknpFlippedGetClosestPointsQueryCollector* apArg1)
{
    apArg1->m_childCollector->vf2();
}
}   // namespace ns_hknpFlippedGetClosestPointsQueryCollector_reset

// @f4 0x140069650  Havok/physics/physics/hknptypes.inl:13
struct IndexedResult {
    int32_t index;
    uint32_t value;
};

// src: reasoned name; restores an invalid index and an empty associated value.
void ResetIndexedResult(IndexedResult* result)
{
    result->index = -1;
    result->value = 0;
}

// @f4 0x1400696c0  Havok/common/base/math/vector/hkSimdFloat32.inl:55
// src: Havok hkVector4
struct LocalHkVector4
{
    void hkSimdFloat32_setAdd(const LocalHkVector4& a, const LocalHkVector4& b); // setAdd
    __m128 quad;
};

void LocalHkVector4::hkSimdFloat32_setAdd(const LocalHkVector4& a, const LocalHkVector4& b)
{
    quad = _mm_add_ps(a.quad, b.quad);
}

// @f4 0x1400696d0  Havok/common/base/math/vector/sse/hkssevector4.inl:126
// A four-lane float vector.
struct Vector4 {
    void hkVector4f_setAdd(const Vector4& first, const Vector4& second);

    __m128 quad;
};

// Sets the vector to the lane-wise sum of the two given vectors.
void Vector4::hkVector4f_setAdd(const Vector4& first, const Vector4& second)
{
    quad = _mm_add_ps(first.quad, second.quad);
}

// @f4 0x1400696e0  Havok/common/base/math/vector/sse/hkssevector4.inl:161
// src: reasoned — component-wise multiplication followed by vector addition.
void AddVectorProductSIMD(__m128* result, const __m128* base,
                          const __m128* left, const __m128* right)
{
    *result = _mm_add_ps(_mm_mul_ps(*left, *right), *base);
}

// @f4 0x1400696f0  Havok/common/base/math/vector/sse/hkssevector4.inl:55
void hkVector4f_setAll(__m128* destination, const __m128* source)
{
    *destination = *source;
}

// @f4 0x140069700  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpSphereShape_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x1429a2e90  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HeightFieldCaster();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HeightFieldCaster()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HeightFieldCaster);
}

// @f4 0x1429a2ea0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HeightFieldCaster {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HeightFieldCaster();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HeightFieldCaster()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HeightFieldCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HeightFieldCaster

// @f4 0x1429a2eb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HeightFieldCaster {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HeightFieldCaster();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HeightFieldCaster()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HeightFieldCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HeightFieldCaster

// @f4 0x1429a2ec0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HeightFieldCaster {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HeightFieldCaster();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HeightFieldCaster()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HeightFieldCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HeightFieldCaster

// @f4 0x1429a2ed0  shared/havok/HeightFieldCaster.cpp:371
void atexit_CellsWithHiRes();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_CellsWithHiRes()
{
    return atexit_atonexit(atexit_CellsWithHiRes);
}

// @f4 0x1429a2ee0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HeightFieldCaster[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HeightFieldCaster()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HeightFieldCaster, 0);
}

// @f4 0x1429a2ef0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HeightFieldCaster {
extern float fHk2BSScaleSC_HeightFieldCaster;
extern float fBS2HkScaleSC_HeightFieldCaster;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_HeightFieldCaster()
{
    fBS2HkScaleSC_HeightFieldCaster = 1.0f / fHk2BSScaleSC_HeightFieldCaster;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HeightFieldCaster

// @f4 0x1429a2f10  shared/havok/HeightFieldCaster.cpp:52
extern float fstepC;
extern float fsphereRadC;

// Derives one global setting from another at startup.
void init_fsphereRadC()
{
    fsphereRadC = fstepC * 0.5f;
}

// @f4 0x1429a2f30  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_HeightFieldCaster;
extern "C" float vBS2HkScaleSC_HeightFieldCaster;
extern "C" float vBS2HkScaleSC_m128_f32_1_HeightFieldCaster;
extern "C" float vBS2HkScaleSC_m128_f32_2_HeightFieldCaster;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_HeightFieldCaster()
{
    float v = fBS2HkScaleSC_HeightFieldCaster;
    vBS2HkScaleSC_HeightFieldCaster = v;
    vBS2HkScaleSC_m128_f32_1_HeightFieldCaster = v;
    vBS2HkScaleSC_m128_f32_2_HeightFieldCaster = v;
}

// @f4 0x1429a2f60  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HeightFieldCaster {
extern "C" float fHk2BSScaleSC_HeightFieldCaster;
extern "C" float vHk2BSScaleSC_HeightFieldCaster;
extern "C" float vHk2BSScaleSC_m128_f32_1_HeightFieldCaster;
extern "C" float vHk2BSScaleSC_m128_f32_2_HeightFieldCaster;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_HeightFieldCaster()
{
    float v = fHk2BSScaleSC_HeightFieldCaster;
    vHk2BSScaleSC_HeightFieldCaster = v;
    vHk2BSScaleSC_m128_f32_1_HeightFieldCaster = v;
    vHk2BSScaleSC_m128_f32_2_HeightFieldCaster = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HeightFieldCaster

// @f4 0x142b52a10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HeightFieldCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HeightFieldCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HeightFieldCaster

// @f4 0x142b52a20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HeightFieldCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HeightFieldCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HeightFieldCaster

// @f4 0x142b52a30
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HeightFieldCaster()
{
}

// @f4 0x142b52a40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HeightFieldCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HeightFieldCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HeightFieldCaster

// @f4 0x142b52a50
namespace ns_atexit_CellsWithHiRes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CellsWithHiRes_at_8;
void BSTScatterTableBase_dtor_TESObjectCELL_BSTSetKeyValuePolicy(void *object);

void atexit_CellsWithHiRes() { BSTScatterTableBase_dtor_TESObjectCELL_BSTSetKeyValuePolicy(&CellsWithHiRes_at_8); }
}   // namespace ns_atexit_CellsWithHiRes
