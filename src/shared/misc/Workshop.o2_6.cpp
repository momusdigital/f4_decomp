// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "shared/ChildBounds.h"
#include "shared/ChildCollection.h"
#include "shared/ChildData.h"
#include "shared/ChildListener.h"
#include "shared/ChildShape.h"
#include "shared/Filter.h"
#include "shared/Shape.h"
#include "shared/Walker.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "hkAabb16.h"
#include "shared/hknpCollisionQueryContext.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpCollisionQuery.h"
#include "TESObjectREFR.h"
#include "enums/BSContainer.h"

// @f4 0x1401f9000  shared/misc/Workshop.cpp:15154
uint64_t Workshop_GetSelectedWorkshopMenuNode(uint32_t, uint64_t);
uint64_t BGSListForm_QSizeOfArray(uint64_t);

extern uint16_t Workshop_uiCurrentRow;

bool Workshop_GetSelectedItemHasVariants()
{
    uint32_t uicolumn;
    bool result;
    const uint16_t value41 = Workshop_uiCurrentRow;
    uicolumn = 0;
    const uint64_t callResult241 = Workshop_GetSelectedWorkshopMenuNode(static_cast<uint32_t>(value41), reinterpret_cast<uintptr_t>(&uicolumn));
    if (!(callResult241 == 0)) {
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(callResult241 + 0x28);
        if (!(value341 == 0)) {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value341 + 0x60);
            const uint8_t value471 = *reinterpret_cast<const uint8_t*>(value431 + 0x1a);
            if (!(value471 != 0x5e)) {
                const uint64_t callResult531 = BGSListForm_QSizeOfArray(value431);
                result = static_cast<uint32_t>(callResult531) != 0;
            } else {
                result = static_cast<bool>(0);
            }
        } else {
            result = static_cast<bool>(0);
        }
    } else {
        result = static_cast<bool>(0);
    }
    return result;
}

// @f4 0x1401f9060  shared/misc/Workshop.cpp:17541
void* Workshop_QSource_Workshop_ItemScrappedEvent();
void BSTEventSource_Workshop_ItemScrappedEvent_Notify(void* manager, void** object);

void Workshop_SendItemScrappedEvent()
{
    void* object;
    void* manager = Workshop_QSource_Workshop_ItemScrappedEvent();
    BSTEventSource_Workshop_ItemScrappedEvent_Notify(manager, &object);
}

// @f4 0x1401f9300  shared/misc/Workshop.cpp:390
extern "C" void* BGSNavmeshableObject_GetAsNavmeshableObject(void* self);
extern "C" void BGSNavmeshableObject_GetEmbeddedNavmesh(void* self, void* arg);

extern "C" void Workshop_GetEmbeddedNavmesh(TESObjectREFR* apRef, void* arspOUTEmbeddedNavmesh)
{
    if (apRef == nullptr) {
        return;
    }
    void* p = apRef->data.pObjectReference;
    if (p != nullptr) {
        void* r = BGSNavmeshableObject_GetAsNavmeshableObject(p);
        if (r != nullptr) {
            BGSNavmeshableObject_GetEmbeddedNavmesh(r, arspOUTEmbeddedNavmesh);
        }
    }
}

// @f4 0x1401f9350  game/ai/AIProcess.h:1380
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Workshop_lambda_a75b792d_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}

// @f4 0x1401f9380  game/ai/AIProcess.h:1395
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Workshop_lambda_8038b3df_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}

// @f4 0x1401f93a0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:151
// Same code as 0x140043a30 (matched). Original name unknown.

void notImplementedClosestPoints_Workshop()
{
}

// @f4 0x1401f93b0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:162
// Same code as 0x140043a30 (matched). Original name unknown.

void nopClosestPoints_Workshop()
{
}

// @f4 0x1401f93c0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:173
// Same code as 0x140043a30 (matched). Original name unknown.

void notImplementedShapeCast_Workshop()
{
}

// @f4 0x1401f93d0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:184
// Same code as 0x140043a30 (matched). Original name unknown.

void nopShapeCast_Workshop()
{
}

// @f4 0x1401f93e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:450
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


class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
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


namespace anon {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1401f93e0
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

// @f4 0x1401f9d40  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:467
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpCompressedMeshShapeUtil_getClosestPointsToConvex(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsCompressedMesh_Workshop(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped)
{
	hknpCompressedMeshShapeUtil_getClosestPointsToConvex(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped);
}

// @f4 0x1401f9d60  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:482
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpExternMeshShapeUtil_getClosestPointsToConvex(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsExternMesh_Workshop(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped)
{
	hknpExternMeshShapeUtil_getClosestPointsToConvex(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped);
}

// @f4 0x1401f9d80  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:497
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpHeightFieldShape_getClosestPointsImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsHeightField_Workshop(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped)
{
	hknpHeightFieldShape_getClosestPointsImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped);
}

// @f4 0x1401f9da0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:512
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpStaticCompoundShape_getClosestPointsImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsStaticCompound_Workshop(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped)
{
	hknpStaticCompoundShape_getClosestPointsImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped);
}

// @f4 0x1401f9dc0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:527
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpDynamicCompoundShape_getClosestPointsImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsDynamicCompound_Workshop(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped)
{
	hknpDynamicCompoundShape_getClosestPointsImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped);
}

// @f4 0x1401f9de0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:542
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpCompressedMeshShapeUtil_getClosestPointsToCompressedMesh(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_compressedMeshVsCompressedMesh_Workshop(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped)
{
	hknpCompressedMeshShapeUtil_getClosestPointsToCompressedMesh(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped);
}

// @f4 0x1401f9e00  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:557
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_heightFieldVsCompressedMesh_Workshop(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped)
{
	hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped);
}

// @f4 0x1401f9e20  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:572
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpHeightFieldShape_getClosestPointsToHeightfieldImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_heightFieldVsHeightfield_Workshop(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped)
{
	hknpHeightFieldShape_getClosestPointsToHeightfieldImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped);
}

// @f4 0x1401f9e40  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:588
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath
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
struct Query
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context
{
    Context(const Context& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, Query* query, Context* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_Workshop(Walker* queryContext, const Query* query, const Context* queryShapeInfo,
                   const Filter* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    Shape* shape = (Shape*)query->shape;
    ChildCollection* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData triangleVertices;
        children->GetChild(i, &triangleVertices);
        ChildShape* child = queryContext->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(child, &triangleVertices, &bounds.lower, &bounds.upper);
        child->filterInfo = targetShape->filterInfo;

        Context triangleShapeInfo(*queryShapeInfo);
        triangleShapeInfo.path.Append(i, shape->keyBits);

        Query childQuery = *query;
        childQuery.shape = child;

        if (queryContext->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            queryContext->listener->OnChild(childKey, 4, queryShapeInfo->unk00, queryShapeInfo->unk08, shape, triangleShapeInfo.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext->dispatcher, queryContext, &childQuery, &triangleShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
