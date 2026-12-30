// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSReadWriteLock.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <emmintrin.h>
#include <new>
#include <cstdint>
#include "NiObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BaseFormComponent.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <atomic>
#include <utility>
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/CFilter.h"
#include "shared/CollisionDetector.h"
#include "shared/CollisionQuery.h"
#include "shared/ContainerObject.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/Member10_Object.h"
#include "shared/PairArg.h"
#include "shared/PointerList.h"
#include "shared/QueryFilterData.h"
#include "shared/ReadWriteLock.h"
#include "shared/RefObj.h"
#include "shared/ScatterTableCounts.h"
#include "shared/SearchValue.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "shared/VtableObject.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "NiAVObject.h"
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorValueStorage.h"
#include "BSExtraData.h"
#include "shared/BSTArrayIterator.h"
#include "shared/TESModel.h"
#include "shared/BGSObjectInstance.h"
#include "AIProcess.h"
#include "shared/hknpShapeKeyPath.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/ListNode.h"
#include "shared/Visitor.h"
#include "NiPointer.h"
#include "shared/ReferenceEffectController.h"
#include "BSTArray_inst.h"
#include "shared/BSTArrayConstIterator.h"
#include "OBJ_REFR.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/HandleManager.h"
#include "fields/NiNode.h"
#include "fields/NiAVObject.h"
#include "types/BGSKeyword.h"
#include "types/BaseExtraList.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/TESObject.h"
#include "types/TBO_InstanceData.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BSAnimationGraphEvent.h"
#include "NiPoint3A.h"
#include "types/BGSKeywordForm.h"
#include "types/ExtraDataList.h"
#include "types/BGSInventoryItem.h"
#include "types/BGSOutfit.h"
#include "types/ExtraOutfitItem.h"
#include "types/TESContainer.h"
#include "types/NiRTTI.h"
#include "types/BGSEquipSlot.h"
#include "types/MagicCaster.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpShapeKeyMask.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiControllerSequence.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSClothExtraData.h"
#include "types/NiCollisionObject.h"
#include "types/NiTimeController.h"
#include "types/ModelReferenceEffect.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/TaskQueueInterface.h"
#include "enums/BIPED_OBJECT.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "enums/EXTRA_DATA_TYPE.h"
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"

// @f4 0x140414390  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:785
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCastShapeFuncs_castShapeConvex_TESObjectREFR {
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

// src: PC_PDB_2019 0x140414390
void hknpCastShapeFuncs_castShapeConvex_TESObjectREFR(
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
}   // namespace ns_hknpCastShapeFuncs_castShapeConvex_TESObjectREFR
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x140414f70  game/ai/AIProcess.h:1380
namespace ns_TESObjectREFR_lambda_fe7c0dff_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObjectREFR_lambda_fe7c0dff_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_fe7c0dff_operator_call

// @f4 0x140414fa0  game/ai/AIProcess.h:1395
namespace ns_TESObjectREFR_lambda_ce4f15c5_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObjectREFR_lambda_ce4f15c5_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_ce4f15c5_operator_call

// @f4 0x140414fc0  shared/tesforms/world/TESObjectREFR.cpp:349
namespace ns_GetWorldAABB {
// src: PC_PDB_2019 0x140414fc0

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator=(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; return *this; }
    NiPoint3 operator+(const NiPoint3& arRhs) const { return NiPoint3(x + arRhs.x, y + arRhs.y, z + arRhs.z); }
    NiPoint3 operator-(const NiPoint3& arRhs) const { return NiPoint3(x - arRhs.x, y - arRhs.y, z - arRhs.z); }
};

struct NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};

struct WorldBoundData
{
    uint8_t pad00[0xd0];
    NiPoint3 m_kCenter;
    uint8_t padDC[0x460];
    float m_fRadius;
};

struct NiAVObject
{
    uint8_t pad00[0xb0];
    NiBound m_kWorldBound;
};

struct TESObjectREFR
{
    void** vtbl;
};

typedef WorldBoundData* (*GetWorldBoundFn)(const TESObjectREFR* self);
typedef NiAVObject* (*Get3DFn)(const TESObjectREFR* self);

// src: PC_PDB_2019 0x140414fc0
void GetWorldAABB(const TESObjectREFR* apRef, NiPoint3& arOutWorldAABBMin, NiPoint3& arOutWorldAABBMax)
{
    if (!apRef)
        return;

    WorldBoundData* pBound = ((GetWorldBoundFn)apRef->vtbl[0xb3])(apRef);
    if (pBound)
    {
        float r = pBound->m_fRadius;
        NiPoint3 kExt(r, r, r);
        arOutWorldAABBMin = pBound->m_kCenter - kExt;
        arOutWorldAABBMax = pBound->m_kCenter + kExt;
    }
    else if (((Get3DFn)apRef->vtbl[0x8c])(apRef))
    {
        const NiBound& rBound = ((Get3DFn)apRef->vtbl[0x8c])(apRef)->m_kWorldBound;
        float r = rBound.m_fRadius;
        NiPoint3 kExt(r, r, r);
        arOutWorldAABBMin = rBound.m_kCenter - kExt;
        arOutWorldAABBMax = rBound.m_kCenter + kExt;
    }
}
}   // namespace ns_GetWorldAABB

// @f4 0x1404150e0  shared/tesforms/world/TESObjectREFR.cpp:391
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Activation_QEventSource {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_TESObjectREFR;
extern uint32_t S23_TESObjectREFR;
extern void atexit_Activation_anonymous_namespace_QEventSource_evtSource();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Activation_QEventSource()
{
    const uint32_t initialized = 1;
    if ((S23_TESObjectREFR & initialized) == 0) {
        S23_TESObjectREFR |= initialized;
        evtSource_TESObjectREFR.Initialize();
        atexit_atonexit(&atexit_Activation_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_TESObjectREFR;
}
}   // namespace ns_Activation_QEventSource
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140415180  shared/tesforms/world/TESObjectREFR.cpp:408
namespace ns_Activation_NotifyOfActivation {
uint64_t Activation_QEventSource();
void BSTEventSource_Activation_Event_Notify(uint64_t object, uint64_t* values);

void Activation_NotifyOfActivation(uint64_t apActivator, uint64_t apObjectActivated)
{
    uint64_t values[2] = { apActivator, apObjectActivated };
    uint64_t object = Activation_QEventSource();
    BSTEventSource_Activation_Event_Notify(object, values);
}
}   // namespace ns_Activation_NotifyOfActivation

// @f4 0x140415210  shared/tesforms/world/TESObjectREFR.cpp:2775
namespace ns_TESObjectREFR_lambda_5e79b155_operator_call {
// Reference-counted base of the scene graph objects: vtable, then the count.
class NiRefObject
{
public:
    virtual void Unused();      // 00
    virtual void DeleteThis();  // 08

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    long DecRefCount() { return _InterlockedDecrement(&refCount); }

    long refCount;  // 08
};


// Shared header of the scene graph objects.
class NiObjectNET : public NiRefObject
{
public:
    void* name;                       // 10
    NiRefObject* controller;          // 18
    NiExtraDataContainer* extraData;  // 20
};

class NiAVObject : public NiObjectNET
{
public:
    NiAVObject* parent;  // 28
};

struct BIPOBJECT
{
    unsigned char pad00[0x30];
    NiAVObject* partClone;  // 30
};

struct BIPED_OBJECT;

// Growable arena of scene-graph pointers, N elements per page.
class BSTObjectArena
{
public:
    struct Page
    {
        NiAVObject* buffer[32];  // 000
        Page* pNext;             // 100

        char* Begin() { return reinterpret_cast<char*>(buffer); }
        char* End() { return reinterpret_cast<char*>(&pNext); }
    };

    struct Iterator
    {
        NiAVObject** pCurrPos;  // 00
        Page* pCurrPage;        // 08

        Iterator() : pCurrPos(nullptr), pCurrPage(nullptr) {}
        Iterator(NiAVObject** a_pos, Page* a_page) : pCurrPos(a_pos), pCurrPage(a_page) {}
    };

    // A position that leaves the current page is moved onto the next page.
    static char* NormalizePos(Page* pPage, char* pPos)
    {
        if (pPage != nullptr && pPos >= pPage->End()) {
            Page* pNext = pPage->pNext;
            if (pNext != nullptr)
                pPos = pNext->Begin();
        }
        return pPos;
    }

    // An empty arena has nothing to walk, so it yields the end position.
    Iterator Begin()
    {
        return pCurrHeadPos == pCurrAddPos
                   ? Iterator(reinterpret_cast<NiAVObject**>(NormalizePos(pCurr, pCurrAddPos)), nullptr)
                   : Iterator(pHead != nullptr ? reinterpret_cast<NiAVObject**>(pCurrHeadPos) : nullptr, pHead);
    }

    Iterator End()
    {
        return Iterator(reinterpret_cast<NiAVObject**>(NormalizePos(pCurr, pCurrAddPos)), nullptr);
    }

    // Index of the first slot that holds the object, -1 when it is not in the arena.
    __forceinline int FindIndex(NiAVObject* a_object)
    {
        int index = 0;
        Iterator it = Begin();
        Iterator itEnd = End();
        for (; it.pCurrPos != itEnd.pCurrPos;) {
            if (*it.pCurrPos == a_object)
                return index;
            ++it.pCurrPos;
            ++index;
            if (it.pCurrPos >= reinterpret_cast<NiAVObject**>(it.pCurrPage->End())) {
                it.pCurrPage = it.pCurrPage->pNext;
                if (it.pCurrPage != nullptr)
                    it.pCurrPos = reinterpret_cast<NiAVObject**>(it.pCurrPage->Begin());
            }
        }
        return -1;
    }

    void* scrapHeap;         // 00
    Page* pHead;             // 08
    Page** ppTail;           // 10
    Page* pCurr;             // 18
    Page* pAvail;            // 20
    char* pCurrAddPos;       // 28
    char* pCurrHeadPos;      // 30
    unsigned int Size;       // 38
};

NiAVObject** BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(BSTObjectArena* pArena);

// Adds the parent node of a part clone to the arena unless it is already in it.
// src: PC_PDB_2019 0x140415210
char TESObjectREFR_lambda_5e79b155_operator_call(const BSTObjectArena** a_arenaRef, const BIPED_OBJECT* a_biped, const BIPOBJECT* arObject)
{
    NiAVObject* pPart = arObject->partClone;
    if (pPart == nullptr)
        return 1;

    NiAVObject* pNode = pPart->parent;
    if (pNode == nullptr)
        return 1;
    pNode->IncRefCount();

    BSTObjectArena* pArena = const_cast<BSTObjectArena*>(*a_arenaRef);
    int index = pArena->FindIndex(pNode);

    if (index == -1) {
        NiAVObject** pSlot = BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(pArena);
        if (pSlot != nullptr) {
            *pSlot = pNode;
            pNode->IncRefCount();
            *pSlot = pNode;
        }
    }

    if (pNode->DecRefCount() == 0)
        pNode->DeleteThis();
    return 1;
}
}   // namespace ns_TESObjectREFR_lambda_5e79b155_operator_call

// @f4 0x140415340  shared/tesforms/world/TESObjectREFR.cpp:2919
extern uint8_t IAnimationGraphManagerHolder_HasAnimationGraphManager(void *component);
// src: reasoned — stores an object's component query result and returns its
// truth value.
uint32_t StoreComponentQueryResult(uint8_t **output, void *object) {
  **output = IAnimationGraphManagerHolder_HasAnimationGraphManager(static_cast<uint8_t *>(object) + 0x48);
  return **output != 0;
}

// @f4 0x140415390  shared/tesforms/world/TESObjectREFR.cpp:2934
namespace ns_TESObjectREFR_lambda_175eca6d_operator_call {
typedef uint64_t (*MemberCallback_19)(uint64_t);
uint64_t bhkNPCollisionObject_ResetSim(uint64_t, uint8_t);
uint64_t NiAVObject_Update(uint64_t, uint64_t);

uint32_t TESObjectREFR_lambda_175eca6d_operator_call(uint64_t self, uint64_t apRefr)
{
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(self);
    if (!(apRefr == value91)) {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(apRefr);
        const uint64_t callResult251 = (*reinterpret_cast<const MemberCallback_19*>(value141 + 0x460))(apRefr);
        if (!(callResult251 == 0)) {
            bhkNPCollisionObject_ResetSim(callResult251, 1);
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(self + 0x8);
            NiAVObject_Update(callResult251, value491);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_175eca6d_operator_call

// @f4 0x1404153f0  shared/tesforms/world/TESObjectREFR.cpp:3201
namespace ns_GatherHavokSaveData {
// src: PC_PDB_2019 0x1404153f0

class bhkCharacterController;

class bhkNPCollisionObject
{
public:
	static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
};

class TESObjectREFR
{
public:
	virtual void vf000();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void vf005();
	virtual void vf006();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void vf050();
	virtual void vf051();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void vf076();
	virtual void vf077();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void vf112();
	virtual void vf113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual void vf139();
	virtual NiAVObject* Get3D() const;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned char unk18;
	unsigned char unk19;
	unsigned char ucFormType;  // 1a
};

class Actor : public TESObjectREFR
{
public:
	bhkCharacterController* GetCharController() const;
};

class BGSHavokSaveData
{
public:
	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	const TESObjectREFR* pRefr;  // 40
	NiAVObject* pNode;  // 48
	bhkNPCollisionObject* pCollision;  // 50
	unsigned long long unk58;
	unsigned int uiCount60;
	unsigned int uiCount64;
	unsigned int uiCount68;
	unsigned int uiCount6c;
	unsigned char ucFlags;  // 70
};

struct GatherLambdaB
{
	BGSHavokSaveData* pData;
	unsigned int* puiCount;
};

struct GatherLambdaA
{
	bhkNPCollisionObject** ppFound;
	GatherLambdaB* pB;
};

struct GatherLambdaC
{
	GatherLambdaB* pB;
	BGSHavokSaveData* pData;
};

void BSVisit_TraverseScenegraphAVObjects_lambda_6f3742e5(NiAVObject* apNode, const GatherLambdaA& arFunctor);
void BSVisit_TraverseScenegraphNPCollision_lambda_caabe569(bhkNPCollisionObject* apFound, const GatherLambdaC& arFunctor);

void GatherHavokSaveData(const TESObjectREFR& arRefr, BGSHavokSaveData& arHavokSaveData)
{
	NiAVObject* pNode = arRefr.Get3D();
	if (!pNode)
		return;
	arHavokSaveData.pRefr = &arRefr;
	arHavokSaveData.pNode = pNode;
	arHavokSaveData.pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(pNode);

	bhkNPCollisionObject* pdismemberedLimbsRoot = 0;
	unsigned int numPhysicsBodiesBehaviorTargets = 0;
	GatherLambdaB gatherColObjSaveData = { &arHavokSaveData, &numPhysicsBodiesBehaviorTargets };
	{
		GatherLambdaA kA = { &pdismemberedLimbsRoot, &gatherColObjSaveData };
		BSVisit_TraverseScenegraphAVObjects_lambda_6f3742e5(pNode, kA);
	}
	{
		GatherLambdaC kC = { &gatherColObjSaveData, &arHavokSaveData };
		BSVisit_TraverseScenegraphNPCollision_lambda_caabe569(pdismemberedLimbsRoot, kC);
	}

	if (arHavokSaveData.uiCount60 && arHavokSaveData.uiCount64)
		arHavokSaveData.ucFlags |= 4;
	else if (arHavokSaveData.uiCount60)
		arHavokSaveData.ucFlags |= 1;
	if (arHavokSaveData.uiCount68 || numPhysicsBodiesBehaviorTargets)
		arHavokSaveData.ucFlags |= 4;
	if (arHavokSaveData.uiCount6c > 0)
		arHavokSaveData.ucFlags |= 0x20;
	const Actor* pActor = arRefr.ucFormType == 0x41 ? static_cast<const Actor*>(&arRefr) : 0;
	if (pActor && pActor->GetCharController())
		arHavokSaveData.ucFlags |= 0x10;
}
}   // namespace ns_GatherHavokSaveData

// @f4 0x140415510  shared/tesforms/world/TESObjectREFR.cpp:3220
namespace ns_TESObjectREFR_lambda_4d9bb533_operator_call {
struct Entry {
    uint16_t unk00;
    uint8_t unk02[0x16];
    uint16_t flags18;
    uint8_t unk1a[0x26];
    uint8_t flags40;
};

struct Owner {
    uint8_t unk00[0x50];
    Entry* unk50;
    uint8_t unk58[0x08];
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint8_t unk6c[0x04];
    uint8_t flags70;
};

int* bhkNPCollisionObject_GetBodyId(Entry* entry, void* out);
void* BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(Owner* owner);
Entry* bhkNPCollisionObject_GetBody(Entry* entry);

void TESObjectREFR_lambda_4d9bb533_operator_call(uint8_t* context, Entry* arColObj)
{
    uint32_t limitOut;
    int* limit = bhkNPCollisionObject_GetBodyId(arColObj, &limitOut);
    if (*limit == 0x7fffffff)
        return;

    Owner* owner = *(Owner**)context;
    void* slot = BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(owner);
    if (slot != 0)
        *(Entry**)slot = arColObj;

    Entry* resolved = bhkNPCollisionObject_GetBody(arColObj);

    owner = *(Owner**)context;
    if (arColObj == owner->unk50)
        owner->flags70 |= 2;

    if (resolved->flags40 & 8) {
        ++(*(Owner**)context)->unk60;
    } else {
        ++(*(Owner**)context)->unk64;
    }

    if (resolved->flags40 & 4)
        ++(*(Owner**)context)->unk68;

    uint16_t bits = arColObj->flags18;
    if ((uint8_t)((bits >> 10) & 1))
        ++**(uint32_t**)(context + 8);
}
}   // namespace ns_TESObjectREFR_lambda_4d9bb533_operator_call

// @f4 0x1404155c0  shared/tesforms/world/TESObjectREFR.cpp:3252
namespace ns_TESObjectREFR_lambda_6f3742e5_operator_call {
struct Object
{
    char pad00[0x10];
    void* type;                 // 0x10
};

struct Context
{
    Object** found;   // 0x00
    void* collection;           // 0x08
};

extern void* FixedStrings_strLimbNodeName;

void* bhkNPCollisionObject_GetbhkNPCollisionObject(Object* object);
void TESObjectREFR_lambda_4d9bb533_operator_call(void* collection, void* item);

int TESObjectREFR_lambda_6f3742e5_operator_call(Context* context, Object* apObj)
{
    if (apObj->type == FixedStrings_strLimbNodeName)
    {
        *context->found = apObj;
        return BSVisit::SkipChildren;
    }
    void* item = bhkNPCollisionObject_GetbhkNPCollisionObject(apObj);
    if (item)
        TESObjectREFR_lambda_4d9bb533_operator_call(context->collection, item);
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_6f3742e5_operator_call

// @f4 0x140415630  shared/tesforms/world/TESObjectREFR.cpp:3273
namespace ns_TESObjectREFR_lambda_caabe569_operator_call {
uint64_t TESObjectREFR_lambda_4d9bb533_operator_call(uint64_t);

uint32_t TESObjectREFR_lambda_caabe569_operator_call(uint64_t self, uint64_t apColObj)
{
    if (apColObj == 0) {
        return BSVisit::Continue;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    TESObjectREFR_lambda_4d9bb533_operator_call(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint32_t*>(value3 + 0x6c) = (*reinterpret_cast<const uint32_t*>(value3 + 0x6c) + 1);
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_caabe569_operator_call

// @f4 0x140415660  shared/tesforms/world/TESObjectREFR.cpp:4082
// src: PDB 1.10.155 (the function's name, in the comment above it, and its parameter and local names)
// src: PDB 1.10.155 (class, member and enumeration names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for float 0x1400088c0 and for unsigned char 0x140043f00, SaveSimpleData<float> 0x1400086d0 and
// <unsigned char> 0x1400419d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned char), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};


void SequenceSaveGame(const NiControllerSequence& arSequence, BGSSaveGameBuffer* apSaveGameBuffer, float afTime);

// `anonymous namespace'::SequenceSaveGame (src: PDB 1.10.155), a function of TESObjectREFR.cpp's anonymous namespace:
// its decorated name is unique to that file, so it keeps its placeholder name here (ruling 27.1).
// Saves a playing sequence: its offset moved by the given time, its state, the last time and weighted last time it
// ran, and the frame it heads for. The metadata argument is unused by these writes and the game's code shows no value
// for it: written 0.
void SequenceSaveGame(const NiControllerSequence& arSequence, BGSSaveGameBuffer* apSaveGameBuffer, float afTime)
{
    float foffset = afTime + arSequence.m_fOffset;
    apSaveGameBuffer->SaveData(&foffset, sizeof(foffset), 0);
    unsigned char cstate = static_cast<unsigned char>(arSequence.m_eState);
    apSaveGameBuffer->SaveData(&cstate, sizeof(cstate), 0);
    float fsave = arSequence.m_fLastTime;
    apSaveGameBuffer->SaveData(&fsave, sizeof(fsave), 0);
    fsave = arSequence.m_fWeightedLastTime;
    apSaveGameBuffer->SaveData(&fsave, sizeof(fsave), 0);
    fsave = arSequence.m_fDestFrame;
    apSaveGameBuffer->SaveData(&fsave, sizeof(fsave), 0);
}

// @f4 0x140415770  shared/tesforms/world/TESObjectREFR.cpp:4101
namespace ns_SequenceLoadGame {

class NiControllerSequence
{
public:
    enum AnimState { INACTIVE = 0 };
    void SetupSequenceFromLoadedData(float afA, float afB, float afC, float afD, const AnimState& aeState);
    char pad00[0x6c];
    float m_fOffset;            // 0x6c
};

namespace {

// src: PC_PDB_2019 0x140415770
void SequenceLoadGame(NiControllerSequence& arSequence, BGSLoadGameBuffer* apLoadGameBuffer, float afTime)
{
    float foffset = 0.0f;
    apLoadGameBuffer->LoadDataEndian(&foffset, 4, 4);
    uint8_t cstate = 0;
    arSequence.m_fOffset = foffset - afTime;
    apLoadGameBuffer->LoadDataEndian(&cstate, 1, 1);
    float flastTime;
    apLoadGameBuffer->LoadDataEndian(&flastTime, 4, 4);
    float fweightedLastTime;
    apLoadGameBuffer->LoadDataEndian(&fweightedLastTime, 4, 4);
    float fdestFrame;
    apLoadGameBuffer->LoadDataEndian(&fdestFrame, 4, 4);
    if (afTime > -FLT_MAX)
    {
        NiControllerSequence::AnimState state = (NiControllerSequence::AnimState)cstate;
        arSequence.SetupSequenceFromLoadedData(afTime, flastTime, fweightedLastTime, fdestFrame, state);
    }
}

}
}   // namespace ns_SequenceLoadGame

// @f4 0x140415890  shared/tesforms/world/TESObjectREFR.cpp:4663
namespace ns_TESObjectREFR_lambda_a7805508_operator_call {
class TESForm;

class ObjectRefHandle
{
public:
    ObjectRefHandle() {}
    uint32_t handle;
};

class ExtraDataList
{
public:
    ObjectRefHandle ExtraDataList_GetOriginalReferenceHandle();
};

struct InventoryStack
{
    const void* const* vtable;
    uint32_t unk08;
    uint32_t unk0C;
    InventoryStack* nextStack;
    ExtraDataList* extra;
};

struct InventoryItem
{
    TESForm* object;
    InventoryStack* stackData;
};

class InventoryOwner;

struct StackIndexFinder
{
    InventoryOwner* owner;
    const uint32_t* handle;
    int* index;

    int TESObjectREFR_lambda_a7805508_operator_call(const InventoryItem& item) const;
};

// Records the position of the stack whose extra data refers to the handle; returns 1 while still searching.
int StackIndexFinder::TESObjectREFR_lambda_a7805508_operator_call(const InventoryItem& arItem) const
{
    if (arItem.object == *reinterpret_cast<TESForm* const*>(reinterpret_cast<const uint8_t*>(owner) + 0xE0)) {
        const uint32_t& key = *handle;
        int& result = *index;
        int position = 0;
        InventoryStack* stack = arItem.stackData;
        do {
            if (!stack)
                break;
            if (stack->extra->ExtraDataList_GetOriginalReferenceHandle().handle == key)
                result = position;
            else
                ++position;
            stack = stack->nextStack;
        } while (result == -1);
    }
    return *index == -1;
}
}   // namespace ns_TESObjectREFR_lambda_a7805508_operator_call

// @f4 0x140415950  shared/tesforms/world/TESObjectREFR.cpp:4668
namespace ns_TESObjectREFR_lambda_e49b2a42_operator_call {
// Stand-in for the extra-data list node whose original-reference handle is tested.
struct ExtraDataNode
{
    unsigned __int64 field00;
    unsigned __int64 field08;
    unsigned __int64 field10;
    void* pExtraData;
};

// Captured state of the inventory stack visitor.
struct StackVisitor
{
    int* pRefCount;
    int* pResult;
    int* pCounter;

    int TESObjectREFR_lambda_e49b2a42_operator_call(ExtraDataNode* pNode);
};

struct ReferenceHandle
{
    int iBits;
};

// ExtraDataList::GetOriginalReferenceHandle  // src: PDB 1.10.155
ReferenceHandle* ExtraDataList_GetOriginalReferenceHandle(void* pExtraData, ReferenceHandle* pOutHandle);

// <lambda_e49b2a423839891195d279590112f581>::operator()  // src: PDB 1.10.155
int StackVisitor::TESObjectREFR_lambda_e49b2a42_operator_call(ExtraDataNode* arStack)
{
    void* pExtraData = arStack->pExtraData;
    int* pRefCount = this->pRefCount;
    ReferenceHandle handle;
    if (ExtraDataList_GetOriginalReferenceHandle(pExtraData, &handle)->iBits == *pRefCount)
    {
        *pResult = *pCounter;
    }
    else
    {
        ++*pCounter;
    }
    return *pResult == -1;
}
}   // namespace ns_TESObjectREFR_lambda_e49b2a42_operator_call

// @f4 0x1404159b0  shared/tesforms/world/TESObjectREFR.cpp:5676
struct ChainParent;

// A node in a chain of parents (+0x40); the walk stops at the first node that neither has flag bit 5 set nor answers
// the query at virtual slot 0x27.
struct ChainNode
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void* Query();

	unsigned long long m_word08;
	unsigned short m_flag0 : 1;
	unsigned short m_flag1 : 1;
	unsigned short m_flag2 : 1;
	unsigned short m_flag3 : 1;
	unsigned short m_flag4 : 1;
	unsigned short m_passThrough : 1;
	unsigned short m_flag6 : 1;
	unsigned short m_flag7 : 1;
	unsigned short m_bits08 : 8;
	unsigned short m_word12;
	unsigned int m_word14;
	unsigned long long m_word18;
	unsigned long long m_word20;
	unsigned long long m_word28;
	unsigned long long m_word30;
	unsigned long long m_word38;
	ChainParent* m_parent;

	bool PassesThrough() const { return m_passThrough; }
};

// The same walk for the parent's type; the linker folded its identical code into this function's.
bool CheckTimeControllers(ChainParent* a_node, bool a_walk);

bool CheckTimeControllers(ChainNode* a_node, bool a_walk)
{
	if (a_node)
	{
		if (a_walk)
		{
			if (a_node->PassesThrough() || a_node->Query())
				return CheckTimeControllers(a_node->m_parent, a_walk);
		}
		return true;
	}
	return false;
}

// @f4 0x140415a30  shared/tesforms/world/TESObjectREFR.cpp:5715
namespace ns_TESObjectREFR_lambda_d871e172_operator_call {
struct NiRTTI;

extern NiRTTI NiBillboardNode_ms_RTTI;
extern NiRTTI NiMultiTargetTransformController_ms_RTTI;

struct NiTimeController
{
    virtual void v0();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const; // +0x10
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Start();
    virtual void Stop();
    virtual void Update();
    virtual void SetTarget();
    virtual bool IsRelevant() const; // +0x160

    uint8_t unk08[0x38];
    NiTimeController* next; // +0x40
};

struct NiAVObject
{
    virtual void v0();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const; // +0x10

    uint64_t unk08;
    uint64_t m_kName_pData;
    NiTimeController* controllers; // +0x18
};

struct CheckAnimatedFunctor
{
    bool* found;

    uint32_t TESObjectREFR_lambda_d871e172_operator_call(NiAVObject* ap3D) const;
};

uint32_t CheckAnimatedFunctor::TESObjectREFR_lambda_d871e172_operator_call(NiAVObject* ap3D) const
{
    if (ap3D && ap3D->GetRTTI() == &NiBillboardNode_ms_RTTI)
    {
        *found = true;
    }
    else
    {
        for (NiTimeController* ctrl = ap3D->controllers; ctrl && !*found; ctrl = ctrl->next)
        {
            *found = ctrl->IsRelevant() || ctrl->GetRTTI() == &NiMultiTargetTransformController_ms_RTTI;
        }
    }
    return *found ? 1u : 0u;
}
}   // namespace ns_TESObjectREFR_lambda_d871e172_operator_call

// @f4 0x140415b10  shared/tesforms/world/TESObjectREFR.cpp:6904
namespace ns_TESObjectREFR_lambda_1f41b6ff_operator_call {
// The state word that carries the forwarding flag.  src: reasoned name
struct StateFlags {
    uint32_t low : 19;      // bits 0..18
    uint32_t forward : 1;   // bit 19
    uint32_t high : 12;     // bits 20..31
};

// The object whose state decides whether the notification is forwarded.  src: reasoned name
struct StateObject {
    char pad00[0x1a];
    uint8_t kind;      // +0x1a
    char pad1b[0x2a8 - 0x1b];
    StateFlags flags;  // +0x2a8
    char pad2ac[0x2e0 - 0x2ac];
    void* handler;     // +0x2e0
};

// The two values handed to the handler.  src: reasoned name
struct CallContext {
    void* first;     // +0x00
    void* second;    // +0x08
};

extern "C" void BGSMod_Attachment_Mod_Queue_BGSMod_Object(void* handler, void* first, void* second, int zero);

// Forwards the notification carried by the object, if it is the kind that has one.
int TESObjectREFR_lambda_1f41b6ff_operator_call(CallContext* ctx, StateObject** arItem)
{
    StateObject* object = *arItem;
    bool forward = object->flags.forward;
    if (object->kind == 0x2b
        && forward
        && object->handler != NULL)
    {
        BGSMod_Attachment_Mod_Queue_BGSMod_Object(object->handler, ctx->first, ctx->second, 0);
    }

    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_1f41b6ff_operator_call

// @f4 0x140415b80  shared/tesforms/world/TESObjectREFR.cpp:6923
namespace ns_TESObjectREFR_lambda_e4ebf25c_operator_call {
uint64_t TESObjectREFR_AttachEmbeddedWeapon(uint64_t, uint64_t, uint64_t);

uint32_t TESObjectREFR_lambda_e4ebf25c_operator_call(uint64_t self, uint64_t arItem)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arItem);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (value2 != 0x2b) {
        return BSContainer::Continue;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1 + 0x2a8);
    if ((static_cast<uint8_t>((value3 >> 0x13)) & 1) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x2e0);
    if (value4 == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5);
    TESObjectREFR_AttachEmbeddedWeapon(value6, value1, value7);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_e4ebf25c_operator_call

// @f4 0x140415bd0  shared/tesforms/world/TESObjectREFR.cpp:6940
// src: PC_PDB_2019 0x140415bd0
const char* GetNodeSuffix(const char* apNodeName)
{
    const char* pSuffix = strrchr(apNodeName, '|');
    if (pSuffix) {
        ++pSuffix;
        if (pSuffix && *pSuffix && !pSuffix[1]) {
            char* pend = 0;
            _strtoui64(pSuffix, &pend, 10);
            if (!pend || *pend)
                pSuffix = 0;
        }
    }
    return pSuffix;
}

// @f4 0x140415c60  shared/tesforms/world/TESObjectREFR.cpp:6996
namespace ns_TESObjectREFR_lambda_cbf364f3_operator_call {
// src: PC_PDB_2019 0x140415c60
// <lambda>::operator() in TESObjectREFR.cpp: detaches the biped 3D of a geometry
// tagged with the matching object-mod extra data.

class NiExtraData;
class TESObjectREFR;

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle);

    Handle kHandle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class NiObjectNET
{
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void* IsGeometry();

    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

class NiAVObject : public NiObjectNET
{
public:
    char pad08[0x108 - 8];
    unsigned __int64 uiFlags;
};

class NiExtraData
{
public:
    char pad00[0x28];
    unsigned int uiModID;
    unsigned char ucAttachIndex;
};

namespace BGSMod { namespace Attachment { class Mod; } }

class BGSObjectInstanceExtra
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(unsigned int auiID);
};

class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();
};

struct ModOwner
{
    char pad00[0x2e0];
    BGSMod::Attachment::Mod* pMod;
};

class TaskQueueInterface
{
public:
    void QueueBiped3DDetach(ObjectRefHandle aRef, NiAVObject* __restrict apObject, bool abRemove);
};

extern BSFixedString BSConnectPoint_ChildOrigin_TagS;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct DetachCaptures
{
    unsigned char* pAttachIndex;
    ModOwner** ppOwner;
    TESObjectREFR* pRef;
    NiAVObject** ppRoot;
};

unsigned int TESObjectREFR_lambda_cbf364f3_operator_call(const DetachCaptures* apCaptures, NiAVObject* apObject)
{
    if (apObject && apObject->IsGeometry())
    {
        NiExtraData* pExtra = apObject->GetExtraData(BSConnectPoint_ChildOrigin_TagS);
        if (pExtra)
        {
            unsigned int uiModID = pExtra->uiModID;
            if (uiModID)
            {
                unsigned char ucIndex = *apCaptures->pAttachIndex;
                if (ucIndex != 0xff && pExtra->ucAttachIndex != ucIndex)
                    return BSContainer::Continue;
                if (BGSObjectInstanceExtra::GetModFromID(uiModID) == (*apCaptures->ppOwner)->pMod)
                {
                    TaskQueueInterface* pQueue = TaskQueueInterface_pInstance;
                    pQueue->QueueBiped3DDetach(apCaptures->pRef->GetHandle(), apObject, true);
                    (*apCaptures->ppRoot)->uiFlags &= ~0x40000000ull;
                    return BSContainer::Stop;
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_cbf364f3_operator_call

// @f4 0x140415da0  shared/tesforms/world/TESObjectREFR.cpp:7502
namespace ns_TESObjectREFR_lambda_4a6cf03d_operator_call {
struct MemoryManager;
struct SceneNode;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
SceneNode* BSXFlags_ctor_int(void* storage, uint32_t type);

SceneNode* TESObjectREFR_lambda_4a6cf03d_operator_call()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (storage)
        return BSXFlags_ctor_int(storage, 2);
    return 0;
}
}   // namespace ns_TESObjectREFR_lambda_4a6cf03d_operator_call

// @f4 0x140415e00  shared/tesforms/world/TESObjectREFR.cpp:7504
namespace ns_TESObjectREFR_lambda_4a6cf03d_helper_func_cdecl {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void* BSXFlags_ctor_int(void* object, uint32_t kind);

// Allocates a 0x20-byte object from the memory manager and constructs it with kind 2.
void* TESObjectREFR_lambda_4a6cf03d_helper_func_cdecl()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
	if (memory)
		return BSXFlags_ctor_int(memory, 2);
	return NULL;
}
}   // namespace ns_TESObjectREFR_lambda_4a6cf03d_helper_func_cdecl

// @f4 0x140415e80  shared/tesforms/world/TESObjectREFR.cpp:7765
namespace ns_TESObjectREFR_lambda_6afb665b_operator_call {
struct Object;
struct Inner;

Inner* bhkNPCollisionObject_GetbhkNPCollisionObject(Object* object);
bool bhkNPCollisionObject_IsBodyStatic(Inner* inner);
void BSVisit_TraverseScenegraphGeometries_lambda_428baf66(Object* object, uint8_t* out);

class Functor
{
public:
    int TESObjectREFR_lambda_6afb665b_operator_call(Object* object);

    bool* flag;
};

int Functor::TESObjectREFR_lambda_6afb665b_operator_call(Object* apNode)
{
    Inner* inner = bhkNPCollisionObject_GetbhkNPCollisionObject(apNode);
    *flag = inner && !bhkNPCollisionObject_IsBodyStatic(inner);
    if (*flag)
    {
        uint8_t out[1] = {};
        BSVisit_TraverseScenegraphGeometries_lambda_428baf66(apNode, out);
    }
    return *flag ? 2 : 0;
}
}   // namespace ns_TESObjectREFR_lambda_6afb665b_operator_call

// @f4 0x140415ef0  shared/tesforms/world/TESObjectREFR.cpp:7777
namespace ns_TESObjectREFR_lambda_428baf66_operator_call {
extern uint8_t BSLightingShaderProperty_ms_RTTI;

struct NiObject
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void* GetRTTI();
};

struct HandlerHost
{
    uint8_t unk00[0x138];
    NiObject* handler;
};

struct HandlerTarget
{
    uint8_t unk00[0xe2];
    uint16_t flag;
};

int TESObjectREFR_lambda_428baf66_operator_call(HandlerHost* unused, HandlerTarget* apGeometry)
{
    HandlerHost* owner = reinterpret_cast<HandlerHost*>(apGeometry);
    NiObject* query = owner->handler;
    if (query != 0)
    {
        void* typeInfo = query->GetRTTI();
        if (typeInfo == &BSLightingShaderProperty_ms_RTTI)
        {
            HandlerTarget* target = reinterpret_cast<HandlerTarget*>(owner->handler);
            target->flag = 1;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_428baf66_operator_call

// @f4 0x140415f40  shared/tesforms/world/TESObjectREFR.cpp:7777
namespace ns_TESObjectREFR_lambda_428baf66_helper_func_cdecl {
extern "C" void* BSLightingShaderProperty_ms_RTTI;

struct BSGeometry {
    uint8_t unk00[0x138];
    void* ptr138;
};

extern "C" uint32_t TESObjectREFR_lambda_428baf66_helper_func_cdecl(BSGeometry* apGeometry)
{
    void* p = apGeometry->ptr138;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn)(void*);
        void* result = reinterpret_cast<Fn>(vtbl[2])(p);
        if (result == &BSLightingShaderProperty_ms_RTTI) {
            void* q = apGeometry->ptr138;
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(q) + 0xE2) = 1;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_428baf66_helper_func_cdecl

// @f4 0x140415fb0  shared/tesforms/world/TESObjectREFR.cpp:9456
namespace ns_TESObjectREFR_lambda_7ac7f0f8_operator_call {
class BSScrapArrayAllocator;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<void*, BSScrapArrayAllocator> ScrapPointerArray;

uint32_t AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(ScrapPointerArray* entries, void* const& entry);

// src: the shared callee searches the scrap array and appends only missing pointers.
int CollectUniquePointer(ScrapPointerArray* const& entries, void* apKeyword)
{
    if (apKeyword)
        AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(entries, apKeyword);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_7ac7f0f8_operator_call

// @f4 0x140416000  shared/tesforms/world/TESObjectREFR.cpp:9621
namespace ns_TESObjectREFR_lambda_a4994c7e_operator_call {
struct TESObjectREFR {
    virtual void v0();
    virtual bool Accepts(void* form, void* extra);
};

struct Context {
    char pad[0x50];
    TESObjectREFR filter;
};

struct Source {
    char pad[0x100];
    void* data;
};

struct Form {
    char pad[0x18];
    uint16_t low : 5;
    uint16_t flaggedBit : 1;
};

bool ExtraDataList_QAttractionKeywordIgnored(void* data);

struct Lambda {
    Source& source;
    Context& context;
    Form*& out;
    int TESObjectREFR_lambda_a4994c7e_operator_call(Form* form);
};

int Lambda::TESObjectREFR_lambda_a4994c7e_operator_call(Form* apKey)
{
    int result = 1;
    if (apKey) {
        bool flagged = apKey->flaggedBit;
        if (flagged) {
            void* data = source.data;
            if (!ExtraDataList_QAttractionKeywordIgnored(data) && context.filter.Accepts(apKey, 0)) {
                result = 0;
                out = apKey;
            }
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_lambda_a4994c7e_operator_call

// @f4 0x140416140  shared/tesforms/world/TESObjectREFR.cpp:9998
namespace ns_TESObjectREFR_lambda_6436565b_operator_call {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
extern uint8_t BSValueNode_ms_RTTI[];
extern uint64_t BSShaderManager_St;
void ShadowSceneNode_RemoveLight_NiLight(uint64_t, uint64_t);

uint64_t TESObjectREFR_lambda_6436565b_operator_call(uint64_t self,int64_t *apObj)

{

  int64_t value1;

  if (apObj != (int64_t *)0x0) {

    for (value1 = (*reinterpret_cast<const StoredCallback1*>((*apObj + 0x10)))((uint64_t)(apObj)); value1 != 0;

        value1 = *(int64_t *)(value1 + 8)) {

      if (value1 == reinterpret_cast<uintptr_t>(BSValueNode_ms_RTTI)) {

        return BSVisit::SkipChildren;

      }

    }

    value1 = (*reinterpret_cast<const StoredCallback2*>((*apObj + 0xa0)))((uint64_t)(apObj));

    if (value1 != 0) {

      ShadowSceneNode_RemoveLight_NiLight((uint64_t)(BSShaderManager_St),(uint64_t)(value1));

    }

  }

  return BSVisit::Continue;

}
}   // namespace ns_TESObjectREFR_lambda_6436565b_operator_call

// @f4 0x1404161b0  shared/tesforms/world/TESObjectREFR.cpp:10013
namespace ns_TESObjectREFR_lambda_6436565b_helper_func_cdecl {
extern char BSValueNode_ms_RTTI;
extern void* BSShaderManager_St;

void ShadowSceneNode_RemoveLight_NiLight(void* owner, void* value);


// Interface whose third virtual slot yields the list head and whose twenty-first
// virtual slot yields the value handed to the notification routine.
struct NiAVObject {
    virtual void slot00() = 0;
    virtual void DeleteThis() = 0;
    virtual ListNode* getFirstNode() = 0;   // vtable +0x10
    virtual void slot18() = 0;
    virtual void slot20() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void* getValue() = 0;           // vtable +0xa0
};

extern "C" int TESObjectREFR_lambda_6436565b_helper_func_cdecl(NiAVObject* apObj)
{
    if (!apObj)
        return BSVisit::Continue;

    ListNode* node = apObj->getFirstNode();
    while (node) {
        if (node == (ListNode*)&BSValueNode_ms_RTTI)
            return BSVisit::SkipChildren;
        node = node->next;
    }

    void* value = apObj->getValue();
    if (value)
        ShadowSceneNode_RemoveLight_NiLight(BSShaderManager_St, value);
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_6436565b_helper_func_cdecl

// @f4 0x140416260  shared/tesforms/world/TESObjectREFR.cpp:10742
namespace ns_TESObjectREFR_lambda_a0a352cc_operator_call {
class NiObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t TaskQueueInterface_QueueNodeDetach(uint64_t, uint64_t);
uint64_t Actor_GetBodyPartData(uint64_t);
uint64_t AIProcess_StoreNodes(uint64_t, uint64_t, uint64_t);

extern uint64_t FixedStrings_strLimbNodeName;
extern uint64_t TaskQueueInterface_pInstance;

uint32_t TESObjectREFR_lambda_a0a352cc_operator_call(uint64_t self, uint64_t apChild)
{
    const uint64_t callResult1 = reinterpret_cast<NiObject*>(apChild)->Invoke();
    if (!(callResult1 == 0)) {
        const uint64_t value3 = FixedStrings_strLimbNodeName;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(apChild + 0x10);
        if (!(value4 != value3)) {
            const uint64_t value5 = TaskQueueInterface_pInstance;
            TaskQueueInterface_QueueNodeDetach(value5, apChild);
            const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self);
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value7);
            if (!(value8 == 0)) {
                const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8 + 0x300);
                if (!(value9 == 0)) {
                    const uint64_t callResult3 = Actor_GetBodyPartData(value8);
                    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value11);
                    AIProcess_StoreNodes(value9, value12, callResult3);
                    return BSContainer::Stop;
                }
                return BSContainer::Stop;
            }
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_a0a352cc_operator_call

// @f4 0x1404162f0  shared/tesforms/world/TESObjectREFR.cpp:12399
namespace ns_TESObjectREFR_lambda_e7c79164_operator_call {

// bhkNPCollisionObject; flag word at +0x18  // src: PDB 1.10.155
struct bhkNPCollisionObject
{
    char Reserved[0x18];
    unsigned short m_uFlags_Flags;
};

extern unsigned char BSClothExtraData_ExtraDataStr[];

// bhkNPCollisionObject::GetbhkNPCollisionObject  // src: PDB 1.10.155
bhkNPCollisionObject* bhkNPCollisionObject_GetbhkNPCollisionObject(NiAVObject* apObj);

// bhkNPCollisionObject::ReleaseSystemInstance  // src: PDB 1.10.155
void bhkNPCollisionObject_ReleaseSystemInstance(bhkNPCollisionObject* apObj);

// NiObjectNET::GetExtraData  // src: PDB 1.10.155
BSClothExtraData* NiObjectNET_GetExtraData(NiAVObject* apObj, const unsigned char* arType);

// BSClothExtraData::SetWorld  // src: PDB 1.10.155
void BSClothExtraData_SetWorld(BSClothExtraData* apExtraData, void* apWorld);

__int64 TESObjectREFR_lambda_e7c79164_operator_call(void* aThis, NiAVObject* apObj)
{
    bhkNPCollisionObject* collision = bhkNPCollisionObject_GetbhkNPCollisionObject(apObj);
    if (collision != nullptr)
    {
        bhkNPCollisionObject_ReleaseSystemInstance(collision);
        collision->m_uFlags_Flags |= 0x80;
    }
    BSClothExtraData* extraData = NiObjectNET_GetExtraData(apObj, BSClothExtraData_ExtraDataStr);
    if (extraData != nullptr)
        BSClothExtraData_SetWorld(extraData, nullptr);
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_e7c79164_operator_call

// @f4 0x140416350  shared/tesforms/world/TESObjectREFR.cpp:12412
namespace ns_TESObjectREFR_lambda_e7c79164_helper_func_cdecl {
extern "C" void* bhkNPCollisionObject_GetbhkNPCollisionObject(void* self);
extern "C" void bhkNPCollisionObject_ReleaseSystemInstance(void* self);
extern "C" void* NiObjectNET_GetExtraData(void* self, void* name);
extern "C" void BSClothExtraData_SetWorld(void* self, uint32_t flags);
extern "C" void* BSClothExtraData_ExtraDataStr;

struct Cls {
    uint8_t unk00[0x18];
    uint16_t flags18;
};

extern "C" uint32_t TESObjectREFR_lambda_e7c79164_helper_func_cdecl(void* apObj)
{
    void* obj = bhkNPCollisionObject_GetbhkNPCollisionObject(apObj);
    if (obj != nullptr) {
        bhkNPCollisionObject_ReleaseSystemInstance(obj);
        reinterpret_cast<Cls*>(obj)->flags18 |= 0x80;
    }
    void* found = NiObjectNET_GetExtraData(apObj, &BSClothExtraData_ExtraDataStr);
    if (found != nullptr) {
        BSClothExtraData_SetWorld(found, 0);
    }
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_e7c79164_helper_func_cdecl

// @f4 0x1404163c0  shared/tesforms/world/TESObjectREFR.cpp:12478
namespace ns_DoAttachedModsHavePhysicsRec {
struct NiObject;
struct SceneNode;
struct Geometry;

struct NiObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    virtual void GetType();
    virtual void AsObject();
    virtual SceneNode* AsNode();
};

struct SceneNode
{
    unsigned char sceneState[0x128];
    NiObject** children;
    uint16_t capacity;
    uint16_t childLimit;
};

extern char BSConnectPoint_Children_TagS;
void* NiObjectNET_GetExtraData(NiObject* object, const void* type);
Geometry* bhkNPCollisionObject_GetbhkNPCollisionObject(NiObject* object);
bool bhkNPCollisionObject_IsCompoundBody(Geometry* geometry);

bool DoAttachedModsHavePhysicsRec(NiObject* arObj, bool aUnderModChild)
{
    const bool includeGeometry = aUnderModChild || (arObj && NiObjectNET_GetExtraData(arObj, &BSConnectPoint_Children_TagS));
    Geometry* geometry = bhkNPCollisionObject_GetbhkNPCollisionObject(arObj);
    if (includeGeometry && geometry && !bhkNPCollisionObject_IsCompoundBody(geometry))
        return true;

    bool found = false;
    SceneNode* node = arObj->AsNode();
    if (node)
    {
        unsigned visitResult = 1;
        uint32_t index = 0;
        do
        {
            if (index >= node->childLimit)
                break;
            NiObject* child = node->children[index];
            if (child)
            {
                found = DoAttachedModsHavePhysicsRec(child, includeGeometry);
                visitResult = found ? 0 : 1;
            }
            ++index;
        }
        while (visitResult == 1);
    }
    return found;
}
}   // namespace ns_DoAttachedModsHavePhysicsRec

// @f4 0x1404164c0  shared/tesforms/world/TESObjectREFR.cpp:12491
namespace ns_TESObjectREFR_lambda_c3ffef73_operator_call {
extern "C" uint8_t DoAttachedModsHavePhysicsRec(void* self, uint8_t value);

struct TESObjectREFR_lambda_c3ffef73_operator_call_Struct {
    uint8_t* unk00;
    uint8_t* unk08;
};

extern "C" bool TESObjectREFR_lambda_c3ffef73_operator_call(TESObjectREFR_lambda_c3ffef73_operator_call_Struct* self, void* apChild)
{
    if (apChild != nullptr) {
        uint8_t* p = self->unk08;
        uint8_t result = DoAttachedModsHavePhysicsRec(apChild, *p);
        *self->unk00 = result;
    }
    return *self->unk00 == 0;
}
}   // namespace ns_TESObjectREFR_lambda_c3ffef73_operator_call

// @f4 0x140416530  shared/tesforms/world/TESObjectREFR.cpp:12533
extern "C" uint32_t TESObjectREFR_lambda_a848c772_operator_call(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** slot = *reinterpret_cast<void***>(p);
    if (*slot == nullptr) {
        *slot = arg;
    }
    uint32_t* counter = *reinterpret_cast<uint32_t**>(p + 8);
    ++(*counter);
    void** vtable = *reinterpret_cast<void***>(arg);
    void* ctx = **reinterpret_cast<void***>(p + 0x10);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtable[0x168 / 8]);
    fn(arg, ctx);
    return 0;
}

// @f4 0x140416590  shared/tesforms/world/TESObjectREFR.cpp:12550
namespace ns_TESObjectREFR_lambda_4bdac7d4_operator_call {
// src: PC_PDB_2019 0x140416590

class bhkWorld;
class NiAVObject {
public:
    char pad00[0x28];
    NiAVObject* m_next;
    char pad30[0xd0];
    NiCollisionObject* m_body;
};

struct EntryHolder {
    char pad00[0x10];
    NiAVObject* m_instance;
};

class bhkNPCollisionObject : public EntryHolder {
public:
    bool IsCompoundBody() const;
};

namespace bhkUtilFunctions {
    void SyncInstanceTo3d(NiAVObject&, bhkWorld*);
}

bool HasWantedEntry(EntryHolder*);

typedef struct : BSScrapArrayAllocator, BSTArrayBase {
} ScrapArray;

typedef struct {
    bhkWorld* world;
} WorldHolder;

typedef struct {
    WorldHolder* worldHolder;
    BSSimpleList<bhkNPCollisionObject*>* first;
    BSSimpleList<NiAVObject*>* stop;
    ScrapArray* array;
} Callback;

typedef struct {
    void* result;
    bhkNPCollisionObject* object;
} ArrayEntry;

extern "C" int TESObjectREFR_lambda_4bdac7d4_operator_call(Callback* self, bhkNPCollisionObject* apColObj)
{
    bhkWorld* world = self->worldHolder->world;
    bhkUtilFunctions::SyncInstanceTo3d(*apColObj->m_instance, world);

    if (apColObj != self->first->m_item && !HasWantedEntry(apColObj) && !apColObj->IsCompoundBody()) {
    void* result = 0;
    NiAVObject* current = apColObj->m_instance->m_next;
    while (current) {
        if (current == self->stop->m_item->m_next)
            break;
        if (result)
            break;
        void* body = current->m_body;
        if (body) {
            result = reinterpret_cast<NiObject*>(body)->IsbhkNPCollisionObject();
        }
        current = current->m_next;
    }
    if (!result)
        result = self->first->m_item;

    {
        ScrapArray* array = self->array;
        uint32_t index = ((BSTArrayBase*)((char*)array + 0x18))->AddUninitialized(
            (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(
                array)), array->capacity, 0x10);
        ArrayEntry* item = (ArrayEntry*)array->data + index;
        if (item) {
            item->result = result;
            item->object = apColObj;
        }
    }
    }
    return false;
}
}   // namespace ns_TESObjectREFR_lambda_4bdac7d4_operator_call

// @f4 0x140416710  shared/tesforms/world/TESObjectREFR.cpp:13495
// src: PC_PDB_2019 0x140416710 (declaration types; members are read and written at byte offsets)

extern uint64_t BSShaderManager_St;
bool TESObjectREFR_ShouldAttachLightsFor3D(uint8_t*);
uint8_t* ShadowSceneNode_AddLight_NiLight(uint8_t*, uint8_t*, bool);

uint32_t TESObjectREFR_lambda_d7f8d49d_operator_call(uint64_t self, uint8_t* apObj)
{
    uint8_t* v0;
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    bool shouldAttachLightsFor3D;
    uint64_t t4;
    uint8_t* niLight;
    if (((uint64_t)apObj != (uint64_t)0)) {
        t0 = *(uint64_t*)(apObj);
        r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0xa0))(apObj);
        t2 = *(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0xa0);
        if ((r1 != (uint64_t)0)) {
            if (((uint8_t)(*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self)) + 0xc2) & (uint8_t)0x1) != (uint8_t)0x0)) {
                ((uint64_t (*)(uint64_t, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)r1) + 0x168))(r1, (uint8_t)0x1);
                return 0;
            } else {
                shouldAttachLightsFor3D = TESObjectREFR_ShouldAttachLightsFor3D(apObj);
                if (((uint8_t)shouldAttachLightsFor3D != (uint8_t)0x0)) {
                    t4 = BSShaderManager_St;
                    niLight = ShadowSceneNode_AddLight_NiLight((uint8_t*)t4, (uint8_t*)r1, true);
                    v0 = niLight;
                } else {
                    v0 = 0;
                }
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

// @f4 0x1404167b0  shared/tesforms/world/TESObjectREFR.cpp:13570
namespace ns_TESObjectREFR_lambda_5c5ea8f4_operator_call {
class NiAVObject {
public:
    virtual void B0();
    virtual void B1();
    virtual void B2();
    virtual void B3();
    virtual void B4();
    virtual void B5();
    virtual void B6();
    virtual void B7();
    virtual void B8();
    virtual void B9();
    virtual void B10();
    virtual void B11();
    virtual void B12();
    virtual void B13();
    virtual void B14();
    virtual void B15();
    virtual void B16();
    virtual void B17();
    virtual void B18();
    virtual void B19();
    virtual void B20();
    virtual void B21();
    virtual void B22();
    virtual void B23();
    virtual void B24();
    virtual void B25();
    virtual void B26();
    virtual void B27();
    virtual void B28();
    virtual void B29();
    virtual void B30();
    virtual void B31();
    virtual void B32();
    virtual void B33();
    virtual void B34();
    virtual void B35();
    virtual void B36();
    virtual void B37();
    virtual void B38();
    virtual void B39();
    virtual void B40();
    virtual void B41();
    virtual void B42();
    virtual void B43();
    virtual void B44();
    virtual void Apply(int value);          // 0x168
};

class NiObject {
public:
    virtual void A0();
    virtual void A1();
    virtual void A2();
    virtual void A3();
    virtual void A4();
    virtual void A5();
    virtual void A6();
    virtual void A7();
    virtual void A8();
    virtual void A9();
    virtual void A10();
    virtual void A11();
    virtual void A12();
    virtual void A13();
    virtual void A14();
    virtual void A15();
    virtual void A16();
    virtual void A17();
    virtual void A18();
    virtual void A19();
    virtual NiAVObject* GetInner();    // 0xa0
};

struct Manager;
extern Manager* BSShaderManager_St;

void ShadowSceneNode_AddLight_NiLight(Manager* manager, NiAVObject* inner, bool flag);

struct Handler {
    int TESObjectREFR_lambda_5c5ea8f4_operator_call(NiObject* outer);
};

int Handler::TESObjectREFR_lambda_5c5ea8f4_operator_call(NiObject* apObj)
{
    if (apObj) {
        NiAVObject* inner = apObj->GetInner();
        if (inner) {
            inner->Apply(0);
            ShadowSceneNode_AddLight_NiLight(BSShaderManager_St, inner, true);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_5c5ea8f4_operator_call

// @f4 0x140416810  shared/tesforms/world/TESObjectREFR.cpp:13580
namespace ns_TESObjectREFR_lambda_5c5ea8f4_helper_func_cdecl {
struct Part;

// The owning object's virtual interface: slot 0x14 returns its part.  src: reasoned name
struct OwnerVtable {
    void* unused00[0x14];
    Part* (*getPart)(void* self);  // +0xa0
};

// An object that hands out its part.  src: reasoned name
struct NiAVObject {
    OwnerVtable* vtable;  // +0x00
};

// The part's virtual interface: slot 0x2d configures it.  src: reasoned name
struct PartVtable {
    void* unused00[0x2d];
    void (*configure)(Part* self, uint32_t value);  // +0x168
};

// A part owned by another object.  src: reasoned name
struct Part {
    PartVtable* vtable;  // +0x00
};

extern "C" void* BSShaderManager_St;
extern "C" void ShadowSceneNode_AddLight_NiLight(void* manager, Part* part, bool flag);

// Resets the owner's part and reports it to the manager.  src: reasoned name
int ResetPart(NiAVObject* apObj)
{
    if (apObj != NULL) {
        Part* part = apObj->vtable->getPart(apObj);
        if (part != NULL) {
            part->vtable->configure(part, 0);
            ShadowSceneNode_AddLight_NiLight(BSShaderManager_St, part, true);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_5c5ea8f4_helper_func_cdecl

// @f4 0x140416880  shared/tesforms/world/TESObjectREFR.cpp:13716
namespace ns_TESObjectREFR_lambda_6ff0289a_operator_call {
extern void *BSShaderManager_St;
extern void ShadowSceneNode_RemoveLight_NiLight(void *manager, void *resource);
// src: reasoned — processes an optional object's virtual resource and returns
// zero.
uint32_t ProcessOptionalVirtualResource(void *context, void *apObj) {
  (void)context;
  if (apObj) {
    typedef void *(*GetResource)(void *);
    GetResource *methods = *static_cast<GetResource **>(apObj);
    void *resource = methods[20](apObj);
    if (resource)
      ShadowSceneNode_RemoveLight_NiLight(BSShaderManager_St, resource);
  }
  return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_6ff0289a_operator_call

// @f4 0x1404168c0  shared/tesforms/world/TESObjectREFR.cpp:13723
namespace ns_TESObjectREFR_lambda_6ff0289a_helper_func_cdecl {
class NiObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t IsLight() = 0;
};
uint64_t ShadowSceneNode_RemoveLight_NiLight(uint64_t, uint64_t);

extern uint64_t BSShaderManager_St;

uint32_t TESObjectREFR_lambda_6ff0289a_helper_func_cdecl(uint64_t apObj)
{
    if (apObj == 0) {
        return BSVisit::Continue;
    }
    const uint64_t callResult1 = reinterpret_cast<NiObject*>(apObj)->IsLight();
    if (callResult1 == 0) {
        return BSVisit::Continue;
    }
    const uint64_t value3 = BSShaderManager_St;
    ShadowSceneNode_RemoveLight_NiLight(value3, callResult1);
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_6ff0289a_helper_func_cdecl

// @f4 0x140416920  shared/tesforms/world/TESObjectREFR.cpp:13924
namespace ns_TESObjectREFR_lambda_d05fcb48_operator_call {
struct NiObject;
struct Object2;
struct Object3;

struct NiObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void* IsLight(NiObject*);
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};


unsigned int TESObjectREFR_lambda_d05fcb48_operator_call(Object2* apArg1, NiObject* apObj)
{
    void* value2;
    if (apObj != 0)
    {
        void* result = apObj->IsLight(apObj);
        value2 = result;
    }
    else
    {
        value2 = 0;
    }
    apArg1->m0->m0 = value2;
    return (apArg1->m0->m0 != 0);
}
}   // namespace ns_TESObjectREFR_lambda_d05fcb48_operator_call

// @f4 0x140416970  shared/tesforms/world/TESObjectREFR.cpp:13936
class TESObjectREFR_lambda_5ec7cd0a_operator_call_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetState(bool value); // 0x168
};

// Reasoned: clears the object's state (virtual 0x168, false); returns 0 (the owner is not used).
struct TESObjectREFR_lambda_5ec7cd0a_operator_call_Owner
{
    uint32_t TESObjectREFR_lambda_5ec7cd0a_operator_call(TESObjectREFR_lambda_5ec7cd0a_operator_call_Object* object);
};

uint32_t TESObjectREFR_lambda_5ec7cd0a_operator_call_Owner::TESObjectREFR_lambda_5ec7cd0a_operator_call(TESObjectREFR_lambda_5ec7cd0a_operator_call_Object* object)
{
    object->SetState(false);
    return 0;
}

// @f4 0x140416990  shared/tesforms/world/TESObjectREFR.cpp:13940
// Reasoned: calls virtual 0x168 with false; returns 0.
class TESObjectREFR_lambda_5ec7cd0a_helper_func_cdecl_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetState(bool value); // 0x168

    uint32_t TESObjectREFR_lambda_5ec7cd0a_helper_func_cdecl();
};

uint32_t TESObjectREFR_lambda_5ec7cd0a_helper_func_cdecl_Object::TESObjectREFR_lambda_5ec7cd0a_helper_func_cdecl()
{
    SetState(false);
    return 0;
}

// @f4 0x1404169d0  shared/tesforms/world/TESObjectREFR.cpp:13948
extern "C" uint32_t TESObjectREFR_lambda_f3a0daef_operator_call(void** self, void* obj)
{
    void* result;
    if (obj != nullptr) {
        void** vtable = *static_cast<void***>(obj);
        typedef void* (__fastcall *Fn)(void*);
        result = reinterpret_cast<Fn>(vtable[0x14])(obj);
    } else {
        result = nullptr;
    }
    void** slot = static_cast<void**>(*self);
    *slot = result;
    void** slot2 = static_cast<void**>(*self);
    return (*slot2 != nullptr) ? 1U : 0U;
}

// @f4 0x140416a20  shared/tesforms/world/TESObjectREFR.cpp:13970
class TESObjectREFR_lambda_8968cc37_operator_call_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetState(bool value); // 0x168
};

// Reasoned: sets the object's state (virtual 0x168, true); returns 0 (the owner is not used).
struct TESObjectREFR_lambda_8968cc37_operator_call_Owner
{
    uint32_t TESObjectREFR_lambda_8968cc37_operator_call(TESObjectREFR_lambda_8968cc37_operator_call_Object* object);
};

uint32_t TESObjectREFR_lambda_8968cc37_operator_call_Owner::TESObjectREFR_lambda_8968cc37_operator_call(TESObjectREFR_lambda_8968cc37_operator_call_Object* object)
{
    object->SetState(true);
    return 0;
}

// @f4 0x140416a40  shared/tesforms/world/TESObjectREFR.cpp:13974
// Reasoned: calls virtual 0x168 with true; returns 0.
class TESObjectREFR_lambda_8968cc37_helper_func_cdecl_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetState(bool value); // 0x168

    uint32_t TESObjectREFR_lambda_8968cc37_helper_func_cdecl();
};

uint32_t TESObjectREFR_lambda_8968cc37_helper_func_cdecl_Object::TESObjectREFR_lambda_8968cc37_helper_func_cdecl()
{
    SetState(true);
    return 0;
}

// @f4 0x140416b50  shared/tesforms/world/TESObjectREFR.cpp:14657
namespace ns_StartLoopingSoundOnRefr {
class ActorValueInfo;
class TESObjectCELL;
class BGSInventoryList;

// Only the TESForm base is used here.
class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
};


// src: PC_PDB_2019 (NiPoint3A: a 16-byte aligned NiPoint3)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float w;
};

// src: PC_PDB_2019 (OBJ_REFR)
struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A Angle;                     // 0x00
    NiPoint3A Location;                  // 0x10
    TESBoundObject* pObjectReference;    // 0x20
};

class BSSoundHandle
{
public:
    BSSoundHandle() : uiID((unsigned int)-1), bAssumeSuccess(false), eState(0) {}

    bool BSSoundHandle_IsValid() const;   // BSSoundHandle::GetSoundType (no map name)
    bool IsPlaying() const;
    bool IsPaused() const;
    bool Release(bool abWaitForStop);
    bool SetPosition(const NiPoint3& arPos);
    bool SetBeamEnd(const NiPoint3& arPos);
    void SetObjectToFollow(NiAVObject* apObject);
    bool FadeInPlay(unsigned short ausFadeMS);

    unsigned int uiID;      // 0x0
    bool bAssumeSuccess;    // 0x4
    char eState;            // 0x5
};

class ExtraDataList
{
public:
    bool GetSound(BSSoundHandle& arHandle) const;
    void SetSound(const BSSoundHandle& arHandle);
};

// src: PC_PDB_2019 (BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// Only the sound descriptor base at +0x20 is modelled.
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

class BSAudioManager
{
public:
    static BSAudioManager& QInstance();   // BSAudioManager::QPlatformInstance (no map name)
    float GetListenerDistance(const NiPoint3& arPos) const;
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

// src: PC_PDB_2019 inheritance and vtable size, with unresolved slots retained
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual bool IsDismembermentExempt() const; // src: reasoned from the dismemberment exclusion
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual void UnresolvedSlot103();
    virtual void UnresolvedSlot104();
    virtual void UnresolvedSlot105();
    virtual void UnresolvedSlot106();
    virtual void UnresolvedSlot107();
    virtual void UnresolvedSlot108();
    virtual void UnresolvedSlot109();
    virtual void UnresolvedSlot110();
    virtual void UnresolvedSlot111();
    virtual void UnresolvedSlot112();
    virtual void UnresolvedSlot113();
    virtual void UnresolvedSlot114();
    virtual void UnresolvedSlot115();
    virtual void UnresolvedSlot116();
    virtual void UnresolvedSlot117();
    virtual void UnresolvedSlot118();
    virtual void UnresolvedSlot119();
    virtual void UnresolvedSlot120();
    virtual void UnresolvedSlot121();
    virtual void UnresolvedSlot122();
    virtual void UnresolvedSlot123();
    virtual void UnresolvedSlot124();
    virtual void UnresolvedSlot125();
    virtual void UnresolvedSlot126();
    virtual void UnresolvedSlot127();
    virtual void UnresolvedSlot128();
    virtual void UnresolvedSlot129();
    virtual void UnresolvedSlot130();
    virtual void UnresolvedSlot131();
    virtual void UnresolvedSlot132();
    virtual void UnresolvedSlot133();
    virtual void UnresolvedSlot134();
    virtual void UnresolvedSlot135();
    virtual void UnresolvedSlot136();
    virtual void UnresolvedSlot137();
    virtual void UnresolvedSlot138();
    virtual void UnresolvedSlot139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460), reasoned name
    virtual void UnresolvedSlot141();
    virtual void UnresolvedSlot142();
    virtual void UnresolvedSlot143();
    virtual void UnresolvedSlot144();
    virtual void UnresolvedSlot145();
    virtual void UnresolvedSlot146();
    virtual void UnresolvedSlot147();
    virtual void UnresolvedSlot148();
    virtual void UnresolvedSlot149();
    virtual void UnresolvedSlot150();
    virtual void UnresolvedSlot151();
    virtual void UnresolvedSlot152();
    virtual void UnresolvedSlot153();
    virtual void UnresolvedSlot154();
    virtual void UnresolvedSlot155();
    virtual void UnresolvedSlot156();
    virtual void UnresolvedSlot157();
    virtual void UnresolvedSlot158();
    virtual void UnresolvedSlot159();
    virtual void UnresolvedSlot160();
    virtual void UnresolvedSlot161();
    virtual void UnresolvedSlot162();
    virtual void UnresolvedSlot163();
    virtual void UnresolvedSlot164();
    virtual void UnresolvedSlot165();
    virtual void UnresolvedSlot166();
    virtual void UnresolvedSlot167();
    virtual void UnresolvedSlot168();
    virtual void UnresolvedSlot169();
    virtual void UnresolvedSlot170();
    virtual void UnresolvedSlot171();
    virtual void UnresolvedSlot172();
    virtual void UnresolvedSlot173();
    virtual void UnresolvedSlot174();
    virtual void UnresolvedSlot175();
    virtual void UnresolvedSlot176();
    virtual void UnresolvedSlot177();
    virtual void UnresolvedSlot178();
    virtual void UnresolvedSlot179();
    virtual void UnresolvedSlot180();
    virtual void UnresolvedSlot181();
    virtual void UnresolvedSlot182();
    virtual void UnresolvedSlot183();
    virtual void UnresolvedSlot184();
    virtual void UnresolvedSlot185();
    virtual void UnresolvedSlot186();
    virtual void UnresolvedSlot187();
    virtual void UnresolvedSlot188();
    virtual void UnresolvedSlot189();
    virtual void UnresolvedSlot190();
    virtual void UnresolvedSlot191();
    virtual bool IsDead(bool countEssentialDown) const; // src: PC_PDB_2019 0x14040f520
    virtual void UnresolvedSlot193();
    virtual void UnresolvedSlot194();
    virtual void UnresolvedSlot195();
    virtual void UnresolvedSlot196();
    virtual void UnresolvedSlot197();

public:
    TESObjectCELL* pParentCell;                   // 0xb8
    OBJ_REFR data;                                // 0xc0
    LOADED_REF_DATA* pLoadedData;                 // 0xf0
    BGSInventoryList* pInventoryList;             // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList;   // 0x100
    unsigned short usRefScale;                    // 0x108
    unsigned char eModelState;                    // 0x10a
    bool bPredestroyed;                           // 0x10b
};

class TESSound
{
public:
    static bool CalcBeamData(const TESObjectREFR& arRef, NiPoint3A& arStart, NiPoint3A& arEnd);
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO (no map name)

const BGSSoundDescriptorForm* GetSoundForBaseObj(const TESObjectREFR& arRef);   // `anonymous namespace'::GetSoundForBaseObj

namespace
{
// src: PC_PDB_2019 0x140416b50
void StartLoopingSoundOnRefr(TESObjectREFR& arRef, unsigned short aFadeMS)
{
    BSSoundHandle hcurrSound;
    if (arRef.spExtraList->GetSound(hcurrSound) && hcurrSound.BSSoundHandle_IsValid() && (hcurrSound.IsPlaying() || hcurrSound.IsPaused()))
        return;

    const BGSSoundDescriptorForm* pSound = GetSoundForBaseObj(arRef);
    if (pSound)
    {
        hcurrSound.Release(true);
        float offset = BSAudioManager::QInstance().GetListenerDistance(arRef.data.Location);
        const ENUM_FORM_ID eBaseType = (ENUM_FORM_ID)arRef.data.pObjectReference->cFormType;
        BSAudioManager::QInstance().GetSoundHandle(hcurrSound, *pSound, offset, 0, 0);

        NiPoint3A beamPos[2];
        beamPos[0] = NiPoint3_ZERO;
        beamPos[1] = NiPoint3_ZERO;
        hcurrSound.bAssumeSuccess = true;
        if (TESSound::CalcBeamData(arRef, beamPos[0], beamPos[1]))
        {
            hcurrSound.SetPosition(beamPos[0]);
            hcurrSound.SetBeamEnd(beamPos[1]);
        }
        else
        {
            hcurrSound.SetPosition(arRef.data.Location);
        }
        if (eBaseType == 0x22)   // a light (LIGH) follows its reference's 3D
            hcurrSound.SetObjectToFollow(arRef.Get3D());
        hcurrSound.FadeInPlay(aFadeMS);
        arRef.spExtraList->SetSound(hcurrSound);
    }
}
}
}   // namespace ns_StartLoopingSoundOnRefr

// @f4 0x140416d10  shared/tesforms/world/TESObjectREFR.cpp:14701
namespace ns_StopLoopingSoundOnRefr {

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Handle
{
    uint32_t id;
    uint8_t flags0;
    uint8_t flags1;
};

struct BaseExtraList
{
    bool BaseExtraList_RemoveExtra_uchar(uint8_t id) throw();
};

struct ExtraDataList
{
    uint8_t pad00[8];
    BaseExtraList set;          // 0x08
    uint8_t pad[0x20 - 0x09];
    BSReadWriteLock lock;       // 0x20
};

bool ExtraDataList_GetSound(ExtraDataList* list, Handle* out) throw();
bool BSSoundHandle_IsValid(Handle* h) throw();
bool BSSoundHandle_IsEnvelopeLoop(Handle* h) throw();
void BSSoundHandle_Release(Handle* h, int v) throw();
void BSSoundHandle_FadeOutAndRelease(Handle* h, uint16_t v) throw();

struct Owner
{
    uint8_t pad[0x100];
    ExtraDataList* list;

    void StopLoopingSoundOnRefr(uint16_t value);
};

void Owner::StopLoopingSoundOnRefr(uint16_t aFadeMS)
{
    Handle h;
    h.id = 0xffffffff;
    h.flags0 = 0;
    h.flags1 = 0;
    if (ExtraDataList_GetSound(list, &h))
    {
        if (BSSoundHandle_IsValid(&h))
        {
            if (BSSoundHandle_IsEnvelopeLoop(&h))
                BSSoundHandle_Release(&h, 0);
            else
                BSSoundHandle_FadeOutAndRelease(&h, aFadeMS);
        }
        ExtraDataList* l = list;
        BSAutoWriteLock guard(&l->lock);
        l->set.BaseExtraList_RemoveExtra_uchar(0x4e);
    }
}
}   // namespace ns_StopLoopingSoundOnRefr

// @f4 0x140416e90  shared/tesforms/world/TESObjectREFR.cpp:14846
extern "C" void TESObjectREFR_lambda_95acb38f_operator_call(uint32_t param_rcx, uint32_t* param_rdx, void* param_r8, void* param_r9);

void TESObjectREFR_lambda_95acb38f_helper_func_cdecl(void* aRefHndl, void* arEntry, void* arRemove)
{
    uint32_t param_rcx_val = *(uint32_t*)aRefHndl;
    void* param_r9_val = arRemove;
    uint32_t out_val = param_rcx_val;

    TESObjectREFR_lambda_95acb38f_operator_call(0, &out_val, arEntry, param_r9_val);
}

// @f4 0x140416ed0  shared/tesforms/world/TESObjectREFR.cpp:14856
namespace ns_TESObjectREFR_lambda_d477fbaf_operator_call {
class TESObjectREFR;

// The handle-refcount base's virtual table; slot 1 releases it.
// src: reasoned name
struct BaseVTable {
    void* m_pad000;
    void (*m_pMethod1)(void* self);   // +0x08
};

// src: reasoned name
struct Base {
    BaseVTable* m_pVTable;      // +0x00
    volatile long m_refCount;   // +0x08
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR {
public:
    uint8_t m_pad000[0x20];
    Base m_handleRef;           // +0x20
};

// src: reasoned name
class Handle {
public:
    uint32_t m_uValue;          // +0x00
};

// src: shared NiPointer
template <class T>
class NiPointer {
public:
    T* m_pObject;               // +0x00
    NiPointer() : m_pObject(0) {}
};

// bool GetSmartPointer(handle, NiPointer&).  src: traced callee 0x14000ab60
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle& aHandle, NiPointer<TESObjectREFR>& apResult);

// The object's per-frame update with a 16-bit flag.  src: traced callee 0x140416d10
extern "C" void StopLoopingSoundOnRefr(TESObjectREFR* apObject, unsigned short auiFlags);

// src: PC_PDB_2019 0x140416ed0 (<lambda_d477fbaf...>::operator())
struct Lambda {
    int operator()(Handle& aRefHndl, unsigned int auiExtra) const;
};

// Resolves the reference, runs its update and releases the handle reference.
//
// The second parameter is unused in the body, but it is load-bearing: a lambda
// operator() with two declared parameters makes cl reserve the incoming r8
// home slot, which is what moves the `spref` local from rsp+0x40 to the game's
// rsp+0x48.  With one declared parameter the whole body is identical except
// that the local sits one slot lower.
int Lambda::operator()(Handle& aRefHndl, unsigned int auiExtra) const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(aRefHndl, spref);

    TESObjectREFR* p = spref.m_pObject;
    if (p)
    {
        StopLoopingSoundOnRefr(p, 0);

        Base* b = &p->m_handleRef;
        if ((_InterlockedDecrement(&b->m_refCount) & 0x3ff) == 0)
            b->m_pVTable->m_pMethod1(b);
    }

    return 1;
}
}   // namespace ns_TESObjectREFR_lambda_d477fbaf_operator_call

// @f4 0x140417320  shared/tesforms/world/TESObjectREFR.cpp:17096
namespace ns_TESObjectREFR_lambda_6ec201c2_operator_call {
struct Form {
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01B[0x1dd];
    Form* linkedForm;
};

struct ExtraData {
    uint8_t unk00[0x60];
    Form* form;
};

struct BGSInventoryItem {
    Form* pObject;
    void* spStackData;
};

struct BGSInventoryList {
    uint8_t unk00[0x58];
    BGSInventoryItem* DataA_pBuffer;
    uint8_t unk60[0x8];
    uint32_t DataA_iSize;
};

struct TESObjectREFR {
    uint8_t unk000[0xf8];
    BGSInventoryList* pInventoryList;
};

struct FormList;

struct Context {
    FormList* list;
    TESObjectREFR* reference;
};

bool TESContainer_ContainerCanHoldForm(Form* form);
uint32_t BGSInventoryList_FindItemIndex(BGSInventoryList* inventory, Form* form);
void TESObjectREFR_AddInventoryItem(TESObjectREFR* reference, Form* form, void** extra, uint32_t count,
                   void* arg5, void* arg6, void* arg7);
BGSInventoryItem* TESObjectREFR_GetInventoryItem(TESObjectREFR* reference, Form* form);
ExtraData* BGSInventoryItem_GetInstanceData(BGSInventoryItem* item, uint32_t index);
void TESObjectREFR_lambda_f5aeb87c_operator_call(FormList* list, Form* form);

// Adds a form to the list; for other kinds the reference gets one first, and type 0x2B adds its linked form.
uint32_t TESObjectREFR_lambda_6ec201c2_operator_call(Context* context, Form* form)
{
    if (form && TESContainer_ContainerCanHoldForm(form)) {
        if (form->formType == 0x38) {
            TESObjectREFR_lambda_f5aeb87c_operator_call(context->list, form);
        } else {
            TESObjectREFR* reference = context->reference;
            BGSInventoryItem* item = nullptr;
            if (reference->pInventoryList) {
                uint32_t index = BGSInventoryList_FindItemIndex(reference->pInventoryList, form);
                BGSInventoryList* inventory = reference->pInventoryList;
                if (index < inventory->DataA_iSize)
                    item = &inventory->DataA_pBuffer[index];
            }
            if (!item) {
                void* extra = nullptr;
                TESObjectREFR_AddInventoryItem(context->reference, form, &extra, 1, nullptr, nullptr, nullptr);
                item = TESObjectREFR_GetInventoryItem(context->reference, form);
            }
            if (form->formType == 0x2b) {
                ExtraData* extra;
                if (item && (extra = BGSInventoryItem_GetInstanceData(item, 0)) != nullptr)
                    TESObjectREFR_lambda_f5aeb87c_operator_call(context->list, extra->form);
                else
                    TESObjectREFR_lambda_f5aeb87c_operator_call(context->list, form->linkedForm);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_6ec201c2_operator_call

// @f4 0x140417420  shared/tesforms/world/TESObjectREFR.cpp:17315
namespace ns_TESObjectREFR_lambda_c68653e8_operator_call {
uint64_t BGSInventoryItem_GetInventoryValue(uint64_t, uint8_t);

uint32_t TESObjectREFR_lambda_c68653e8_operator_call(uint64_t self, uint64_t arItem)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult1 = BGSInventoryItem_GetInventoryValue(arItem, 1);
    *reinterpret_cast<uint32_t*>(value1) = (*reinterpret_cast<const uint32_t*>(value1) + static_cast<uint32_t>(callResult1));
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_c68653e8_operator_call

// @f4 0x140417470  shared/tesforms/world/TESObjectREFR.cpp:17860
namespace ns_TESObjectREFR_lambda_aa46ac5a_operator_call {
extern "C" void* BGSKeywordForm_GetFormAsKeywordForm(void* self);
extern "C" void BGSInventoryItem_ForEachStack_lambda_aac15f3f(void* self, void* a);

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Ctx {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

extern "C" int TESObjectREFR_lambda_aa46ac5a_operator_call(Cls* self, void** arg)
{
    void* rcx = *arg;
    uint32_t flag = 0;
    void* r = BGSKeywordForm_GetFormAsKeywordForm(rcx);
    Ctx ctx;
    ctx.unk00 = arg;
    ctx.unk08 = *reinterpret_cast<void**>(self);
    ctx.unk10 = &r;
    ctx.unk18 = reinterpret_cast<void*>(self->unk08);
    ctx.unk20 = reinterpret_cast<void*>(self->unk10);
    ctx.unk28 = reinterpret_cast<void*>(self->unk18);
    ctx.unk30 = &flag;
    BGSInventoryItem_ForEachStack_lambda_aac15f3f(arg, &ctx);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_aa46ac5a_operator_call

// @f4 0x140417540  shared/tesforms/world/TESObjectREFR.cpp:17864
namespace ns_TESObjectREFR_lambda_aac15f3f_operator_call {
// src: PC_PDB_2019 0x140417540 (declaration types; members are read and written at byte offsets)

bool ExtraDataList_HasQuestObjectAlias(uint8_t*);
int32_t BGSInventoryItemUtils_GetInventoryValue(uint8_t*, uint8_t*);
uint32_t BSTArray_unsigned_int_BSScrapArrayAllocator_Add(uint8_t*, uint8_t*);
uint8_t* ExtraDataList_GetInstanceData(uint8_t*);
void BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45(uint64_t, uint8_t*);
void BSScrapArrayAllocator_Deallocate(uint8_t*);

uint32_t TESObjectREFR_lambda_aac15f3f_operator_call(uint64_t self, uint8_t* arStack)
{
    uint64_t l28[4];
    uint8_t h8;
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* v7;
    uint8_t* v8;
    uint8_t* v9;
    uint8_t* v10;
    uint8_t* v11;
    uint8_t* v12;
    uint8_t* v13;
    uint8_t* v14;
    uint8_t* v15;
    uint64_t t0;
    uint8_t* instanceData;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t r5;
    uint64_t t6;
    bool hasQuestObjectAlias;
    uint64_t t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t t11;
    uint64_t t12;
    uint64_t r13;
    uint64_t t14;
    uint64_t t15;
    uint64_t t16;
    int32_t inventoryValue;
    uint64_t t18;
    uint64_t t19;
    uint64_t t20;
    uint64_t t21;
    uint64_t t22;
    uint64_t t23;
    uint64_t t24;
    int32_t inventoryValue2;
    uint64_t t26;
    uint64_t t27;
    uint64_t t28;
    uint64_t t29;
    uint64_t t30;
    uint64_t t31;
    uint64_t t32;
    int32_t inventoryValue3;
    uint64_t t34;
    uint64_t t35;
    uint64_t t36;
    uint64_t t37;
    t0 = *(uint64_t*)(arStack + 0x18);
    instanceData = ExtraDataList_GetInstanceData((uint8_t*)t0);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)self);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
    r5 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0xe8))(t3, instanceData);
    if (((uint8_t)r5 != (uint8_t)0x0)) {
        t6 = *(uint64_t*)(arStack + 0x18);
        hasQuestObjectAlias = ExtraDataList_HasQuestObjectAlias((uint8_t*)t6);
        if (((uint8_t)hasQuestObjectAlias == (uint8_t)0x0)) {
            t8 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x8);
            t9 = *(uint64_t*)((uint8_t*)(uint8_t*)t8);
            if ((t9 != (uint64_t)0)) {
                t10 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x10);
                t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t10);
                if ((t11 != (uint64_t)0)) {
                    t12 = *(uint64_t*)((uint8_t*)(uint8_t*)t11 + 0x8);
                    r13 = ((uint64_t (*)(uint64_t, uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t12 + 0x8))((t11 + (uint64_t)8), t9, instanceData);
                    if (((uint8_t)r13 == (uint8_t)0x0)) {
                        t14 = *(uint64_t*)((uint8_t*)(uint8_t*)self);
                        t15 = *(uint64_t*)(arStack + 0x18);
                        t16 = *(uint64_t*)((uint8_t*)(uint8_t*)t14);
                        inventoryValue = BGSInventoryItemUtils_GetInventoryValue((uint8_t*)t16, (uint8_t*)t15);
                        if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18)) != (uint64_t)0)) {
                            if (((int32_t)inventoryValue <= (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x20)))) {
                                if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18)) == *(uint64_t*)((uint8_t*)(uint8_t*)self))) {
                                    if (((uint32_t)inventoryValue == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x20)))) {
                                        t18 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28);
                                        *(uint64_t*)(l28) = *(uint64_t*)((uint8_t*)(uint8_t*)self);
                                        *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
                                        h8 = (uint8_t)0x1;
                                        *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)arStack;
                                        BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45(t18, ((uint8_t*)l28));
                                        if ((h8 != (uint8_t)0x0)) {
                                            BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x30));
                                        }
                                    }
                                }
                                v0 = arStack;
                            } else {
                                t19 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28);
                                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t19 + 0x8) != (uint64_t)0)) {
                                    BSScrapArrayAllocator_Deallocate((uint8_t*)t19);
                                    *(uint32_t*)((uint8_t*)(uint8_t*)t19 + 0x18) = 0;
                                }
                                *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)self);
                                BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x30));
                                *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x20)) = (uint32_t)inventoryValue;
                                v0 = (uint8_t*)t19;
                            }
                            v1 = v0;
                        } else {
                            t20 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28);
                            t21 = *(uint64_t*)((uint8_t*)(uint8_t*)t20 + 0x8);
                            if ((t21 != (uint64_t)0)) {
                                BSScrapArrayAllocator_Deallocate((uint8_t*)t20);
                                *(uint32_t*)((uint8_t*)(uint8_t*)t20 + 0x18) = 0;
                            }
                            *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)self);
                            BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x30));
                            *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x20)) = (uint32_t)inventoryValue;
                            v1 = (uint8_t*)t20;
                        }
                        v2 = (uint8_t*)inventoryValue;
                        v3 = v1;
                    } else {
                        v2 = instanceData;
                        v3 = arStack;
                    }
                    v6 = v2;
                    v7 = v3;
                } else {
                    t22 = *(uint64_t*)((uint8_t*)(uint8_t*)self);
                    t23 = *(uint64_t*)(arStack + 0x18);
                    t24 = *(uint64_t*)((uint8_t*)(uint8_t*)t22);
                    inventoryValue2 = BGSInventoryItemUtils_GetInventoryValue((uint8_t*)t24, (uint8_t*)t23);
                    if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18)) != (uint64_t)0)) {
                        if (((int32_t)inventoryValue2 <= (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x20)))) {
                            if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18)) == *(uint64_t*)((uint8_t*)(uint8_t*)self))) {
                                if (((uint32_t)inventoryValue2 == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x20)))) {
                                    t26 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28);
                                    *(uint64_t*)(l28) = *(uint64_t*)((uint8_t*)(uint8_t*)self);
                                    *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
                                    h8 = (uint8_t)0x1;
                                    *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)arStack;
                                    BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45(t26, ((uint8_t*)l28));
                                    if ((h8 != (uint8_t)0x0)) {
                                        BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x30));
                                    }
                                }
                            }
                            v4 = arStack;
                        } else {
                            t27 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28);
                            if ((*(uint64_t*)((uint8_t*)(uint8_t*)t27 + 0x8) != (uint64_t)0)) {
                                BSScrapArrayAllocator_Deallocate((uint8_t*)t27);
                                *(uint32_t*)((uint8_t*)(uint8_t*)t27 + 0x18) = 0;
                            }
                            *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)self);
                            BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x30));
                            *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x20)) = (uint32_t)inventoryValue2;
                            v4 = (uint8_t*)t27;
                        }
                        v5 = v4;
                    } else {
                        t28 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28);
                        t29 = *(uint64_t*)((uint8_t*)(uint8_t*)t28 + 0x8);
                        if ((t29 != (uint64_t)0)) {
                            BSScrapArrayAllocator_Deallocate((uint8_t*)t28);
                            *(uint32_t*)((uint8_t*)(uint8_t*)t28 + 0x18) = 0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)self);
                        BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x30));
                        *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x20)) = (uint32_t)inventoryValue2;
                        v5 = (uint8_t*)t28;
                    }
                    v6 = (uint8_t*)inventoryValue2;
                    v7 = v5;
                }
                v10 = v6;
                v11 = v7;
            } else {
                t30 = *(uint64_t*)((uint8_t*)(uint8_t*)self);
                t31 = *(uint64_t*)(arStack + 0x18);
                t32 = *(uint64_t*)((uint8_t*)(uint8_t*)t30);
                inventoryValue3 = BGSInventoryItemUtils_GetInventoryValue((uint8_t*)t32, (uint8_t*)t31);
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18)) != (uint64_t)0)) {
                    if (((int32_t)inventoryValue3 <= (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x20)))) {
                        if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18)) == *(uint64_t*)((uint8_t*)(uint8_t*)self))) {
                            if (((uint32_t)inventoryValue3 == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x20)))) {
                                t34 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28);
                                *(uint64_t*)(l28) = *(uint64_t*)((uint8_t*)(uint8_t*)self);
                                *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
                                h8 = (uint8_t)0x1;
                                *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)arStack;
                                BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45(t34, ((uint8_t*)l28));
                                if ((h8 != (uint8_t)0x0)) {
                                    BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x30));
                                }
                            }
                        }
                        v8 = arStack;
                    } else {
                        t35 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28);
                        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t35 + 0x8) != (uint64_t)0)) {
                            BSScrapArrayAllocator_Deallocate((uint8_t*)t35);
                            *(uint32_t*)((uint8_t*)(uint8_t*)t35 + 0x18) = 0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)self);
                        BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x30));
                        *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x20)) = (uint32_t)inventoryValue3;
                        v8 = (uint8_t*)t35;
                    }
                    v9 = v8;
                } else {
                    t36 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28);
                    t37 = *(uint64_t*)((uint8_t*)(uint8_t*)t36 + 0x8);
                    if ((t37 != (uint64_t)0)) {
                        BSScrapArrayAllocator_Deallocate((uint8_t*)t36);
                        *(uint32_t*)((uint8_t*)(uint8_t*)t36 + 0x18) = 0;
                    }
                    *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)self);
                    BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x30));
                    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x20)) = (uint32_t)inventoryValue3;
                    v9 = (uint8_t*)t36;
                }
                v10 = (uint8_t*)inventoryValue3;
                v11 = v9;
            }
            v12 = v10;
            v13 = v11;
        } else {
            v12 = instanceData;
            v13 = arStack;
        }
        v14 = v12;
        v15 = v13;
    } else {
        v14 = instanceData;
        v15 = arStack;
    }
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x30)) = (*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x30)) + 1);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_aac15f3f_operator_call

// @f4 0x1404176b0  shared/tesforms/world/TESObjectREFR.cpp:17881
namespace ns_TESObjectREFR_lambda_ba60dd45_operator_call {
struct Object;

struct Flag
{
    uint8_t value;
};

struct Capture
{
    void* m0;
    Flag* volatile m8;
    int64_t m10;
    uint8_t pad8[0x8];

    uint32_t TESObjectREFR_lambda_ba60dd45_operator_call(uint32_t stackIndex);
};

Object* BGSInventoryItem_GetStackAt(void*, uint32_t) throw();
uint64_t ExtraDataList_CompareListForUI(int64_t firstArg, int64_t secondArg) throw();

uint32_t Capture::TESObjectREFR_lambda_ba60dd45_operator_call(uint32_t auiStackID)
{
    char compareResult;
    Object* stack;
    uint32_t result;
    uint64_t listBase;
    int64_t firstArg;
    int64_t secondArg;

    stack = BGSInventoryItem_GetStackAt(m0, auiStackID);
    if (0 == stack)
        goto noStack;

    listBase = m10;
    secondArg = (int64_t)*(uint64_t*)((uint8_t*)stack + 0x18);
    auto t1 = *(uint64_t*)(listBase + 0x18);
    firstArg = (int64_t)t1;
    compareResult = (uint8_t)ExtraDataList_CompareListForUI(firstArg, secondArg);
    if (compareResult == '\0')
    {
        result = 1u;
        goto storeResult;
    }

noStack:
    result = 0;

storeResult:
    m8->value = (uint8_t)result;
    return (&m8->value)[0] != 0;
}
}   // namespace ns_TESObjectREFR_lambda_ba60dd45_operator_call

// @f4 0x140417710  shared/tesforms/world/TESObjectREFR.cpp:18089
extern "C" void BSGeometrySegmentData_EnableAllSegments(void* self);

extern "C" int TESObjectREFR_lambda_d3abe230_operator_call(void* self, void* obj)
{
    void* r = (*(void*(**)(void*))(*(uintptr_t*)obj + 0x40))(obj);
    if (r != nullptr) {
        void* r2 = (*(void*(**)(void*))(*(uintptr_t*)r + 0x1d8))(r);
        if (r2 != nullptr) {
            BSGeometrySegmentData_EnableAllSegments(r2);
        }
    }
    return 1;
}

// @f4 0x140417750  shared/tesforms/world/TESObjectREFR.cpp:18101
namespace ns_TESObjectREFR_lambda_d3abe230_helper_func_cdecl {
struct ObjectResource;
struct NiAVObject;
struct ResourceOwnerTable {
  const void *unknown[8];
  ObjectResource *(*GetObject)(NiAVObject *owner);
};
struct NiAVObject {
  const ResourceOwnerTable *vtable;
};
struct ObjectResourceTable {
  const void *unknown[59];
  void *(*GetResource)(ObjectResource *object);
};
struct ObjectResource {
  const ObjectResourceTable *vtable;
};
extern void BSGeometrySegmentData_EnableAllSegments(void *resource);
// src: reasoned release of a resource obtained through two optional interfaces.
uint32_t ReleaseOptionalObjectResource(NiAVObject *apChild) {
  ObjectResource *object = apChild->vtable->GetObject(apChild);
  if (object) {
    void *resource = object->vtable->GetResource(object);
    if (resource)
      BSGeometrySegmentData_EnableAllSegments(resource);
  }
  return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_d3abe230_helper_func_cdecl

// @f4 0x1404177c0  shared/tesforms/world/TESObjectREFR.cpp:18219
namespace ns_TESObjectREFR_lambda_ea0d1a46_operator_call {
struct TESObjectREFR {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual __int64 s145();
};

struct TBO_InstanceData {
    virtual void s0(int);
};

struct BGSEquipIndex {
    volatile int iIndex;
};

struct Lambda {
    volatile __int64 m0;
    volatile __int64 m8;
};

extern unsigned char BGSEquipIndex_DEFAULT[];
__int64 BGSEquipType_GetEquipSlot_uint(__int64, unsigned int) throw();
void BipedAnim_SetBipedTorch(__int64, __int64, int);
__int64 BGSEquipSlot_GetBaseSlot(__int64, int);
__int64 AIProcess_GetEquippedItem(__int64, __int64, __int64);
void AIProcess_SetEquippedItem(__int64, __int64, __int64, __int64);

int TESObjectREFR_lambda_ea0d1a46_operator_call(Lambda* self, unsigned int aSlotIndex)
{
    struct { __int64 q[2]; } lframe;
    Lambda* v1006;
    __int64 v1007;
    BGSEquipIndex v_lh0;
    __int64 v1008;
    __int64 uint;
    __int64 v1022;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1031;
    __int64 v1040;
    unsigned int v1041;
    __int64 v1042;
    __int64 baseSlot;
    unsigned int v1056;
    unsigned int v1057;
    __int64 v1058;
    __int64 v1060;
    unsigned int v1059;
    __int64 v1061;
    __int64 v1062;
    unsigned int v1063;
    __declspec(align(16)) int v_lh2;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    __int64 v1067;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    __int64 v1004;
    __int64 v1087;
    __int64 v1088;
    __int64 equippedItem;
    __int64 v1102;
    __int64 v1103;
    unsigned char v1104;
    __int64 v1105;
    unsigned int v1107;
    __int64 v1121;
    __int64 v1122;
    __int64 v1123;
    __int64 v1124;
    unsigned char t24;
    __int64 t27;
    int t29;
    v1006 = self;
    v1007 = 0;
    v_lh0.iIndex = 0;
    v1008 = self->m0;
    uint = BGSEquipType_GetEquipSlot_uint(v1008, aSlotIndex);
    v1022 = v1006->m8;
    v1023 = *(int*)BGSEquipIndex_DEFAULT;
    v1024 = *(__int64*)v1022;
    v1025 = uint;
    if (uint != 0) {
        v1031 = ((TESObjectREFR*)v1024)->s145();
        v1040 = v1031;
        if (v1031 != 0) {
            v1041 = 0;
            v1042 = v1025;
            baseSlot = BGSEquipSlot_GetBaseSlot(v1042, v1041);
            v1056 = *(int*)(v1040 + 1512);
            v1057 = (unsigned int)-1;
            v1058 = baseSlot;
            v1059 = (unsigned int)v1007;
            if (v1056 != 0) {
                v1060 = (unsigned int)v1007;
                LocalL:;
                if (v1057 == (unsigned int)-1) {
                    v1061 = *(__int64*)(v1040 + 1496);
                    if (*(__int64*)(v1060 + v1061) == v1058) {
                        v1057 = v1059;
                    }
                    v1059 = v1059 + 1;
                    v1060 = v1060 + 16;
                    if (v1059 < v1056) goto LocalL;
                }
            }
            v_lh0.iIndex = (int)v1057;
            v1062 = (__int64)&v_lh0;
        } else {
            v1063 = *(int*)BGSEquipIndex_DEFAULT;
            v_lh2 = (int)v1063;
            v1062 = (__int64)&v_lh2;
        }
        v1023 = *(int*)v1062;
    }
    v1064 = v1006->m8;
    v1065 = v1006->m0;
    v1066 = *(__int64*)(v1064 + 8);
    v1067 = *(__int64*)v1066;
    BipedAnim_SetBipedTorch(v1067, *(__int64*)v1065, (int)v1023);
    v1081 = v1006->m8;
    v1082 = v1007;
    (&*(unsigned char*)(v1081 + 33))[0] = 1;
    v1083 = v1006->m8;
    v1084 = *(__int64*)v1083;
    v1085 = (*(unsigned char*)(v1084 + 26) == 65) ? v1084 : v1082;
    if (v1085 != 0) {
        v1086 = *(__int64*)(v1085 + 768);
        if (v1086 != 0) {
            v1004 = v1006->m0;
            v1087 = (__int64)&lframe;
            v1088 = v1025;
            v1007 = 1;
            equippedItem = AIProcess_GetEquippedItem(v1086, v1087, v1088);
            v1102 = *(__int64*)equippedItem;
            if (*(__int64*)v1004 == v1102) {
                v1103 = *(__int64*)(equippedItem + 8);
                if (*(__int64*)(v1004 + 8) == v1103) goto LCopy;
            }
            v1104 = (unsigned char)v1007;
            goto LType;
        }
    }
    LCopy:;
    v1104 = 0;
    LType:;
    t24 = (unsigned char)v1007 & 1;
    if (t24 != 0) {
        v1105 = *(__int64*)((char*)&lframe + 8);
        if (v1105 != 0) {
            t27 = (__int64)&*(int*)(v1105 + 8);
            t29 = (int)_InterlockedDecrement((long*)t27);
            if (t29 == 0) {
                v1107 = 1;
                ((TBO_InstanceData*)v1105)->s0(v1107);
            }
        }
    }
    if (v1104 != 0) {
        v1121 = v1006->m0;
        v1122 = *(__int64*)(v1085 + 768);
        v1123 = v1025;
        v1124 = v1085;
        AIProcess_SetEquippedItem(v1122, v1124, v1121, v1123);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_ea0d1a46_operator_call

// @f4 0x140417960  shared/tesforms/world/TESObjectREFR.cpp:18236
namespace ns_TESObjectREFR_lambda_cd15dccd_operator_call {
struct TESObjectREFR {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual __int64 s145();
};

struct TBO_InstanceData {
    virtual void s0(int);
};

struct BGSEquipIndex {
    volatile int iIndex;
};

struct Lambda {
    volatile __int64 m0;
    volatile __int64 m8;
};

extern unsigned char BGSEquipIndex_DEFAULT[];
__int64 BGSEquipType_GetEquipSlot_uint(__int64, unsigned int) throw();
void BipedAnim_SetBipedWeapon(__int64, __int64, int);
__int64 BGSEquipSlot_GetBaseSlot(__int64, int);
__int64 AIProcess_GetEquippedItem(__int64, __int64, __int64);
void AIProcess_SetEquippedItem(__int64, __int64, __int64, __int64);

int TESObjectREFR_lambda_cd15dccd_operator_call(Lambda* self, unsigned int aSlotIndex)
{
    struct { __int64 q[2]; } lframe;
    Lambda* v1006;
    __int64 v1007;
    BGSEquipIndex v_lh0;
    __int64 v1008;
    __int64 uint;
    __int64 v1022;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1031;
    __int64 v1040;
    unsigned int v1041;
    __int64 v1042;
    __int64 baseSlot;
    unsigned int v1056;
    unsigned int v1057;
    __int64 v1058;
    __int64 v1060;
    unsigned int v1059;
    __int64 v1061;
    __int64 v1062;
    unsigned int v1063;
    __declspec(align(16)) int v_lh2;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    __int64 v1067;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    __int64 v1004;
    __int64 v1087;
    __int64 v1088;
    __int64 equippedItem;
    __int64 v1102;
    __int64 v1103;
    unsigned char v1104;
    __int64 v1105;
    unsigned int v1107;
    __int64 v1121;
    __int64 v1122;
    __int64 v1123;
    __int64 v1124;
    unsigned char t24;
    __int64 t27;
    int t29;
    v1006 = self;
    v1007 = 0;
    v_lh0.iIndex = 0;
    v1008 = self->m0;
    uint = BGSEquipType_GetEquipSlot_uint(v1008, aSlotIndex);
    v1022 = v1006->m8;
    v1023 = *(int*)BGSEquipIndex_DEFAULT;
    v1024 = *(__int64*)v1022;
    v1025 = uint;
    if (uint != 0) {
        v1031 = ((TESObjectREFR*)v1024)->s145();
        v1040 = v1031;
        if (v1031 != 0) {
            v1041 = 0;
            v1042 = v1025;
            baseSlot = BGSEquipSlot_GetBaseSlot(v1042, v1041);
            v1056 = *(int*)(v1040 + 1512);
            v1057 = (unsigned int)-1;
            v1058 = baseSlot;
            v1059 = (unsigned int)v1007;
            if (v1056 != 0) {
                v1060 = (unsigned int)v1007;
                LocalL:;
                if (v1057 == (unsigned int)-1) {
                    v1061 = *(__int64*)(v1040 + 1496);
                    if (*(__int64*)(v1060 + v1061) == v1058) {
                        v1057 = v1059;
                    }
                    v1059 = v1059 + 1;
                    v1060 = v1060 + 16;
                    if (v1059 < v1056) goto LocalL;
                }
            }
            v_lh0.iIndex = (int)v1057;
            v1062 = (__int64)&v_lh0;
        } else {
            v1063 = *(int*)BGSEquipIndex_DEFAULT;
            v_lh2 = (int)v1063;
            v1062 = (__int64)&v_lh2;
        }
        v1023 = *(int*)v1062;
    }
    v1064 = v1006->m8;
    v1065 = v1006->m0;
    v1066 = *(__int64*)(v1064 + 8);
    v1067 = *(__int64*)v1066;
    BipedAnim_SetBipedWeapon(v1067, v1065, (int)v1023);
    v1081 = v1006->m8;
    v1082 = v1007;
    (&*(unsigned char*)(v1081 + 33))[0] = 1;
    v1083 = v1006->m8;
    v1084 = *(__int64*)v1083;
    v1085 = (*(unsigned char*)(v1084 + 26) == 65) ? v1084 : v1082;
    if (v1085 != 0) {
        v1086 = *(__int64*)(v1085 + 768);
        if (v1086 != 0) {
            v1004 = v1006->m0;
            v1087 = (__int64)&lframe;
            v1088 = v1025;
            v1007 = 1;
            equippedItem = AIProcess_GetEquippedItem(v1086, v1087, v1088);
            v1102 = *(__int64*)equippedItem;
            if (*(__int64*)v1004 == v1102) {
                v1103 = *(__int64*)(equippedItem + 8);
                if (*(__int64*)(v1004 + 8) == v1103) goto LCopy;
            }
            v1104 = (unsigned char)v1007;
            goto LType;
        }
    }
    LCopy:;
    v1104 = 0;
    LType:;
    t24 = (unsigned char)v1007 & 1;
    if (t24 != 0) {
        v1105 = *(__int64*)((char*)&lframe + 8);
        if (v1105 != 0) {
            t27 = (__int64)&*(int*)(v1105 + 8);
            t29 = (int)_InterlockedDecrement((long*)t27);
            if (t29 == 0) {
                v1107 = 1;
                ((TBO_InstanceData*)v1105)->s0(v1107);
            }
        }
    }
    if (v1104 != 0) {
        v1121 = v1006->m0;
        v1122 = *(__int64*)(v1085 + 768);
        v1123 = v1025;
        v1124 = v1085;
        AIProcess_SetEquippedItem(v1122, v1124, v1121, v1123);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_cd15dccd_operator_call

// @f4 0x140417af0  shared/tesforms/world/TESObjectREFR.cpp:18983
namespace ns_TESObjectREFR_lambda_3fa7211a_operator_call {
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BGSInventoryItem_dtor(__int64);
unsigned char BGSInventoryItem_HasExtra(__int64, int);
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);

int TESObjectREFR_lambda_3fa7211a_operator_call(__int64 obj, __int64 aeItem)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr;
    __int64 value;
    unsigned int value2;
    __int64 value3;
    __int64 value4;
    __int64 ptr2;
    if (BGSInventoryItem_HasExtra(aeItem, EXTRA_OUTFIT_ITEM) != 0) {
        ptr = *(__int64*)obj;
        value = (__int64)&locals;
        value2 = *(int*)(ptr + 0x10);
        value3 = ptr + 24;
        value4 = *(__int64*)aeItem;
        locals.first = (__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        locals.second = ptr;
        ptr2 = *(__int64*)(ptr + 8) + ((__int64)(unsigned int)BSTArrayBase_AddUninitialized(value3, value, value2, 8) << 3);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = value4;
        }
    }
    BGSInventoryItem_dtor(aeItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_3fa7211a_operator_call

// @f4 0x140417b90  shared/tesforms/world/TESObjectREFR.cpp:18991
namespace ns_TESObjectREFR_lambda_178f5321_operator_call {
struct QueryContext;
struct QueryEntry;
struct QueryOutput;
struct QueryFilter {};
struct QueryTarget;

struct QueryDispatch
{
    void (*otherOperations[109])();
    void (*visit)(QueryTarget* target, const QueryFilter& filter, QueryOutput& output);
};

struct QueryTarget
{
    const QueryDispatch* dispatch;
};

struct QueryOwner
{
    QueryTarget* target;
};

struct InlineStorage
{
    uint32_t capacity : 31;
    uint32_t usingInlineStorage : 1;

    InlineStorage() : capacity(0), usingInlineStorage(1) {}
    union
    {
        QueryEntry* heapEntries;
        uint64_t inlineEntries[2];
    };
};

struct QueryOutput
{
    InlineStorage storage;
    uint32_t count;
    QueryContext* context;
    size_t contextCount;
    __m128i selection;
    QueryEntry* current;
};

void BSTArrayBase_ctor(uint32_t* count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(InlineStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);

int TESObjectREFR_lambda_178f5321_operator_call(QueryOwner* owner, QueryContext* apObj)
{
    QueryOutput data;
    BSTArrayBase_ctor(&data.count);
    data.context = apObj;
    data.contextCount = 1;
    data.selection = _mm_setzero_si128();
    data.current = 0;

    QueryFilter filter;
    QueryTarget* target = owner->target;
    target->dispatch->visit(target, filter, data);
    if (data.storage.usingInlineStorage || data.storage.heapEntries)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&data.storage);
        data.count = 0;
    }
    BSTArrayBase_dtor(&data.count);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_178f5321_operator_call

// @f4 0x140417c60  shared/tesforms/world/TESObjectREFR.cpp:19227
extern "C" bool BGSInventoryItem_Stack_IsUIEqual(void* self, void* other);

struct TESObjectREFR_lambda_7f190115_operator_call_Struct {
    void** unk00;
    uint8_t* unk08;
};

extern "C" bool TESObjectREFR_lambda_7f190115_operator_call(TESObjectREFR_lambda_7f190115_operator_call_Struct* self, void* other)
{
    void* inner = *self->unk00;
    if (inner != other && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(other) + 0x20) != 0) {
        if (BGSInventoryItem_Stack_IsUIEqual(inner, other)) {
            *self->unk08 = 0;
        }
    }
    return *self->unk08 != 0;
}

// @f4 0x140417cd0  shared/tesforms/world/TESObjectREFR.cpp:19246
namespace ns_TESObjectREFR_lambda_2deb3095_operator_call {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Type2_8
{
	unsigned int u0;
};

unsigned char BGSInventoryItem_Stack_operator_eq(unsigned __int64, unsigned __int64);

unsigned int TESObjectREFR_lambda_2deb3095_operator_call(Object* apThis, unsigned __int64 arStack)
{
	unsigned char r0 = BGSInventoryItem_Stack_operator_eq(arStack, apThis->p0->u0);
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	return BSContainer::Stop;
	}
	++apThis->p8->u0;
	return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_2deb3095_operator_call

// @f4 0x140417d20  shared/tesforms/world/TESObjectREFR.cpp:20031
namespace ns_TESObjectREFR_lambda_78f18ee2_operator_call {
void* ExtraDataList_GetInstanceData(void* key);

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t flags;
    uint32_t unk04;
    void** items;
    uint8_t unk10[N - 8];
    BSTArrayBase array;
};

static __forceinline void** GetItems(BSTSmallArrayHeapAllocator<0x200>* collection)
{
    if (collection->flags & 0x80000000u)
        return (void**)(&collection->items);
    return collection->items;
}

typedef BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x200>> AllocatorFunctor;

struct Holder
{
    BSTSmallArrayHeapAllocator<0x200>* collection;
};

struct Context
{
    uint8_t unk00[0x18];
    void* key;
};

static __forceinline void PushBack(BSTSmallArrayHeapAllocator<0x200>* collection, void* entry)
{
    uint32_t capacity = collection->flags & 0x7fffffffu;
    AllocatorFunctor allocator(collection);
    uint32_t added = collection->array.AddUninitialized(allocator, capacity, sizeof(void*));
    if (added != UINT32_MAX)
    {
        void** slot = GetItems(collection) + added;
        if (slot != 0)
            *slot = entry;
    }
}

// src: PC_PDB_2019 0x140417d20
int TESObjectREFR_lambda_78f18ee2_operator_call(Holder* holder, const Context* arStack)
{
    void* entry = ExtraDataList_GetInstanceData(arStack->key);
    BSTSmallArrayHeapAllocator<0x200>* collection = holder->collection;

    uint32_t found = UINT32_MAX;
    uint32_t count = collection->array.size;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (GetItems(collection)[index] == entry)
            found = index;
    }
    if (found == UINT32_MAX)
        PushBack(collection, entry);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_78f18ee2_operator_call

// @f4 0x140417e20  shared/tesforms/world/TESObjectREFR.cpp:20034
namespace ns_TESObjectREFR_lambda_cabe194b_operator_call {
struct Reference;
struct TBO_InstanceData
{
    virtual ~TBO_InstanceData();
    long uiRefCount;
};
struct VisitContext
{
    Reference* reference;
    TBO_InstanceData* data;
};
struct InventoryScoringFunctor
{
    virtual uint32_t Visit(Reference** reference, VisitContext* context);
};
struct VisitOperation
{
    InventoryScoringFunctor* callback;
    Reference** reference;
};

VisitContext* BGSObjectInstance_ctor_TESForm(VisitContext* context, Reference* reference, TBO_InstanceData* data);

uint32_t TESObjectREFR_lambda_cabe194b_operator_call(VisitOperation* operation, TBO_InstanceData* apInstanceData)
{
    VisitContext context;
    Reference* reference = *operation->reference;
    uint32_t result = operation->callback->Visit(operation->reference,
        BGSObjectInstance_ctor_TESForm(&context, reference, apInstanceData));
    TBO_InstanceData* retained = context.data;
    if (retained && _InterlockedDecrement(&retained->uiRefCount) == 0)
        delete retained;
    return result;
}
}   // namespace ns_TESObjectREFR_lambda_cabe194b_operator_call

// @f4 0x140417eb0  shared/tesforms/world/TESObjectREFR.cpp:20307
namespace ns_TESObjectREFR_lambda_8c8cb381_operator_call {
// src: PC_PDB_2019 0x140417eb0 (declaration types; members are read and written at byte offsets)

struct LocalTESForm
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (formType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

struct TESBoundObject : LocalTESForm
{
};

struct TESObjectMISC : TESBoundObject
{
    enum { kFormType = 0x23 };

    uint8_t unk1b[0x158 - 0x1b];
    void* componentData;  // 158: BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>*
};

struct ComponentArray;  // BSTArray<TESForm*, BSScrapArrayAllocator>

// BGSTypedFormValuePair::GetFormValue
uint32_t BGSTypedFormValuePair_GetFormValue(void* array, const LocalTESForm* form);
// AddUnique<TESForm*, BSScrapArrayAllocator>
uint32_t AddUnique_TESForm_BSScrapArrayAllocator(ComponentArray& array, LocalTESForm* const& form);

// Lambda: collect every misc item that has the captured component.
struct CollectItemsWithComponent
{
    LocalTESForm*& component;
    ComponentArray& result;

    uint32_t TESObjectREFR_lambda_8c8cb381_operator_call(TESBoundObject* const& item);
};

uint32_t CollectItemsWithComponent::TESObjectREFR_lambda_8c8cb381_operator_call(TESBoundObject* const& arItem)
{
    LocalTESForm* form = arItem;
    TESObjectMISC* misc = (form && form->formType == TESObjectMISC::kFormType)
        ? form->As<TESObjectMISC>() : 0;
    if (misc && BGSTypedFormValuePair_GetFormValue(misc->componentData, component)) {
        AddUnique_TESForm_BSScrapArrayAllocator(result, arItem);
    }
    return BSContainer::Continue;  // continue
}
}   // namespace ns_TESObjectREFR_lambda_8c8cb381_operator_call

// @f4 0x140417f40  shared/tesforms/world/TESObjectREFR.cpp:20340
namespace ns_TESObjectREFR_lambda_254f362c_operator_call {
struct Form;

struct FormDispatch
{
    void (*formOperations[0x170 / sizeof(void*)])();
    bool (*isCountable)(Form*);
};

struct Form
{
    FormDispatch* dispatch;
    uint32_t flags;
    uint32_t id;
    uint64_t fileState;
    uint16_t fileIndex;
    uint8_t type;
};

struct CountVisitor
{
    uint32_t* total;
    void* inventory;
    const uint8_t* filter;
};

uint32_t TESObjectREFR_GetKeywordItemCount(void* inventory, Form* form, void* extra, bool includeEquipped, void* context);
uint32_t TESObjectREFR_GetComponentItemCount(void* inventory, Form* form, uint8_t filter);
uint32_t TESObjectREFR_GetInventoryObjectCount(void* inventory, Form* form);

uint32_t TESObjectREFR_lambda_254f362c_operator_call(CountVisitor* visitor, Form* apForm)
{
    if (apForm->type == 4) {
        *visitor->total += TESObjectREFR_GetKeywordItemCount(visitor->inventory, apForm, 0, false, 0);
    } else if (apForm->type == 8) {
        *visitor->total += TESObjectREFR_GetComponentItemCount(visitor->inventory, apForm, *visitor->filter);
    } else if (apForm->dispatch->isCountable(apForm)) {
        *visitor->total += TESObjectREFR_GetInventoryObjectCount(visitor->inventory, apForm);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_254f362c_operator_call

// @f4 0x140417ff0  shared/tesforms/world/TESObjectREFR.cpp:20368
namespace ns_TESObjectREFR_lambda_dbe25038_operator_call {
extern "C" int BGSInventoryItem_SumStackCounts(void* self);

struct TESObjectREFR_lambda_dbe25038_operator_call_Inner {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct TESObjectREFR_lambda_dbe25038_operator_call_Outer {
    uint8_t unk00[0xf8];
    uint64_t unkf8;
};

struct TESObjectREFR_lambda_dbe25038_operator_call_Self {
    TESObjectREFR_lambda_dbe25038_operator_call_Outer* unk00;
    int* unk08;
};

extern "C" int TESObjectREFR_lambda_dbe25038_operator_call(TESObjectREFR_lambda_dbe25038_operator_call_Self* self, TESObjectREFR_lambda_dbe25038_operator_call_Inner** arItem)
{
    if (self->unk00->unkf8 == 0 && (*arItem)->unk1a == 0x38) {
        return BSContainer::Continue;
    }
    int* counter = self->unk08;
    int result = BGSInventoryItem_SumStackCounts(arItem);
    *counter += result;
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_dbe25038_operator_call

// @f4 0x140418060  shared/tesforms/world/TESObjectREFR.cpp:20387
namespace ns_TESObjectREFR_lambda_15f9e00c_operator_call {
// src: PC_PDB_2019 0x140418060 (declaration types; members are read and written at byte offsets)

struct LocalTESForm
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (formType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

struct TESBoundObject : LocalTESForm
{
};

struct TESObjectMISC : TESBoundObject
{
    enum { kFormType = 0x23 };

    uint8_t unk1b[0x158 - 0x1b];
    void* componentData;  // 158: BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>*
};

struct LocalBGSInventoryItem
{
    TESBoundObject* object;  // 00
    void* stackData;                  // 08

    // BGSInventoryItem::SumStackCounts
    uint32_t BGSInventoryItem_SumStackCounts() const;
};

// BGSTypedFormValuePair::GetFormValue
uint32_t BGSTypedFormValuePair_GetFormValue(void* array, const LocalTESForm* form);

// Lambda: add up how many of the captured component the inventory's misc items hold.
struct CountComponent
{
    LocalTESForm*& component;
    bool& countAll;
    uint32_t& total;

    uint32_t TESObjectREFR_lambda_15f9e00c_operator_call(const LocalBGSInventoryItem& item);
};

uint32_t CountComponent::TESObjectREFR_lambda_15f9e00c_operator_call(const LocalBGSInventoryItem& arItem)
{
    LocalTESForm* form = arItem.object;
    TESObjectMISC* misc = (form && form->formType == TESObjectMISC::kFormType)
        ? form->As<TESObjectMISC>() : 0;
    if (misc) {
        uint32_t value = BGSTypedFormValuePair_GetFormValue(misc->componentData, component);
        uint32_t count = countAll ? value : (value < 1 ? value : 1);
        total += arItem.BGSInventoryItem_SumStackCounts() * count;
    }
    return BSContainer::Continue;  // continue
}
}   // namespace ns_TESObjectREFR_lambda_15f9e00c_operator_call

// @f4 0x1404180e0  shared/tesforms/world/TESObjectREFR.cpp:22565
namespace ns_GetActorValueStorage {
// src: PC_PDB_2019 0x1404180e0
// `anonymous namespace'::GetActorValueStorage


class BSExtraData {
public:
    void* vtable;
    BSExtraData* pNext;
    void* field10;
    ActorValueStorage storage;
};


struct LockRef {
    BSReadWriteLock* pLock;
    void ReadLock() const { pLock->LockForRead(); }
    void ReadUnlock() const { if (pLock) pLock->UnlockRead(); }
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    char entries[0x18];
};

class ExtraDataList {
public:
    void* vtable;
    BaseExtraList base;
    BSReadWriteLock lock;
};

class TESObjectREFR {
public:
    char earlierFields[0x100];
    ExtraDataList* spExtraList;
};

ActorValueStorage* GetActorValueStorage(const TESObjectREFR& arReference)
{
    ExtraDataList* pExtraList = arReference.spExtraList;
    LockRef ref = { &pExtraList->lock };
    ref.ReadLock();
    BSExtraData* pExtra = pExtraList->base.GetExtraData(0xc2);
    ref.ReadUnlock();
    return pExtra ? &pExtra->storage : nullptr;
}
}   // namespace ns_GetActorValueStorage

// @f4 0x140418290  shared/tesforms/world/TESObjectREFR.cpp:22855
namespace ns_HasSafeLinkData {

struct BSAutoReadLock
{
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock)
    {
        pLock = &arLock;
        pLock->LockForRead();
    }

    void Leave()
    {
        if (pLock)
            pLock->UnlockRead();
    }
};


struct LinkedRefEntry
{
    BGSKeyword* pKeyword;
    uint64_t pRef;
};

struct LinkedRefArray
{
    uint32_t uiCapacityAndFlags;
    uint32_t uiPad04;
    union
    {
        LinkedRefEntry* pHeap;
        LinkedRefEntry aLocal[1];
    };
    uint32_t uiSize;

    LinkedRefEntry* begin()
    {
        if (!uiSize)
            return 0;
        if (uiCapacityAndFlags & 0x80000000u)
            return aLocal;
        return pHeap;
    }

    LinkedRefEntry* end()
    {
        if (!uiSize)
            return 0;
        LinkedRefEntry* pBase = (uiCapacityAndFlags & 0x80000000u) ? aLocal : pHeap;
        return pBase + uiSize;
    }
};


class ExtraLinkedRef : public BSExtraData
{
public:
    LinkedRefArray kLinkedRefs;
};


class ExtraDataList
{
public:
    uint64_t unk00;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;

    bool HasType(uint8_t acType) const
    {
        BSAutoReadLock kLock;
        kLock.Enter(ExtraRWLock);
        bool bHas = ExtraData.HasExtra(acType);
        kLock.Leave();
        return bHas;
    }

    BSExtraData* GetByType(uint8_t acType) const
    {
        BSAutoReadLock kLock;
        kLock.Enter(ExtraRWLock);
        BSExtraData* pExtra = ExtraData.GetExtraData(acType);
        kLock.Leave();
        return pExtra;
    }
};

struct SafeLinkVisitor
{
    bool* pRetval;
    BGSKeyword** ppLodLink;
};

struct SafeLinkVisitContext
{
    SafeLinkVisitor* pVisitor;
    ExtraLinkedRef* pExtra;
    bool* pContinue;
};

void BSTArray_ForEach_lambda_e4761c29(LinkedRefArray* apArray, SafeLinkVisitContext* apContext);

extern BGSKeyword* LODLinkDO_pForm;

namespace {

// src: PC_PDB_2019 0x140418290
bool HasSafeLinkData(const ExtraDataList& arExtra)
{
    bool bretval = true;
    if (!arExtra.HasType(0x50) && !arExtra.HasType(0x51))
        return bretval;

    BGSKeyword* plodlink = LODLinkDO_pForm;
    if (plodlink)
    {
        SafeLinkVisitor kVisitor = { &bretval, &plodlink };
        ExtraLinkedRef* pLinkedRef = static_cast<ExtraLinkedRef*>(arExtra.GetByType(0x50));
        if (pLinkedRef)
        {
            bool bContinue = true;
            SafeLinkVisitContext kContext = { &kVisitor, pLinkedRef, &bContinue };
            BSTArray_ForEach_lambda_e4761c29(&pLinkedRef->kLinkedRefs, &kContext);
        }

        if (bretval)
        {
            ExtraLinkedRef* pLinkedRefChildren = static_cast<ExtraLinkedRef*>(arExtra.GetByType(0x51));
            if (pLinkedRefChildren)
            {
                LinkedRefEntry* it = pLinkedRefChildren->kLinkedRefs.begin();
                LinkedRefEntry* end = pLinkedRefChildren->kLinkedRefs.end();
                for (; it != end; ++it)
                {
                    if (it->pKeyword != plodlink)
                    {
                        bretval = false;
                        break;
                    }
                }
            }
        }
    }
    else
    {
        bretval = false;
    }

    return bretval;
}

} // namespace
}   // namespace ns_HasSafeLinkData

// @f4 0x140418490  shared/tesforms/world/TESObjectREFR.cpp:23014
namespace ns_TESObjectREFR_lambda_1c3e61f1_operator_call {
class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

class NiTimeController;
class NiSwitchNode;
class NiTriStrips;
class BSTriShape;
class NiParticles;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void* IsNode();
    virtual const void* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeom();
    virtual void* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        for (const NiRTTI* rtti = GetRTTI(); rtti; rtti = rtti->pBaseRTTI)
        {
            if (rtti == apRTTI)
                return true;
        }
        return false;
    }

    unsigned int m_uiRefCount;
};

class NiExtraDataContainer;
class NiObjectNET : public NiObject
{
public:
    bool HasControllers() const
    {
        bool bResult = false;
        if (m_spControllers)
            bResult = true;
        return bResult;
    }

    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiProperty : public NiObjectNET
{
};

class NiAVObject : public NiObjectNET
{
};

class BSTriShape : public NiAVObject
{
public:
    char pad28[0x130 - 0x28];
    NiProperty* spProperties[2];
};

extern const NiRTTI NiBillboardNode_ms_RTTI;

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

inline bool NiIsKindOf(const NiRTTI* apRTTI, const NiObject* apObject)
{
    return apObject && apObject->IsKindOf(apRTTI);
}

struct HideCheckClosure
{
    bool& bCanHide;
    bool& bHasTriShape;
};

// <lambda_1c3e61f1d25eb475644b6bdcfd859f32>::operator() in TESObjectREFR.cpp
BSVisit::BSVisitControl TESObjectREFR_lambda_1c3e61f1_operator_call(HideCheckClosure* closure, NiAVObject* ap3D)
{
    closure->bCanHide = closure->bCanHide && !ap3D->IsParticlesGeom();
    closure->bCanHide = closure->bCanHide && !ap3D->IsSwitchNode();
    closure->bCanHide = closure->bCanHide && !NiIsKindOf(&NiBillboardNode_ms_RTTI, ap3D);
    closure->bCanHide = closure->bCanHide && !ap3D->m_spControllers;

    BSTriShape* triShape = ap3D->IsTriShape();
    if (closure->bCanHide && triShape)
    {
        closure->bHasTriShape |= true;
        NiProperty* effect = triShape->spProperties[1];
        if (effect)
            closure->bCanHide = !effect->HasControllers();
        if (closure->bCanHide)
        {
            NiProperty* shader = triShape->spProperties[0];
            if (shader)
                closure->bCanHide = !shader->HasControllers();
        }
    }

    closure->bHasTriShape = closure->bHasTriShape || ap3D->IsTriShape();

    return closure->bCanHide ? BSVisit::BSVISIT_CONTINUE : BSVisit::BSVISIT_STOP;
}
}   // namespace ns_TESObjectREFR_lambda_1c3e61f1_operator_call

// @f4 0x1404185f0  shared/tesforms/world/TESObjectREFR.cpp:23278
namespace ns_UpdateLightVisibility {
extern "C" bool BSPreCulledObjects_QEnabled(void* self);
extern "C" void BSLight_ClearRenderPasses(void* self);

struct Obj {
    uint8_t unk00[0x17C];
    uint8_t unk17C;
};

extern "C" void UpdateLightVisibility(Obj* apLight, uint8_t abShow)
{
    if (apLight == nullptr) {
        return;
    }
    if (BSPreCulledObjects_QEnabled(apLight)) {
        if (apLight->unk17C == abShow) {
            BSLight_ClearRenderPasses(apLight);
            apLight->unk17C = (abShow == 0) ? 1 : 0;
        }
    }
}
}   // namespace ns_UpdateLightVisibility

// @f4 0x140418650  shared/tesforms/world/TESObjectREFR.cpp:23489
namespace ns_TESObjectREFR_lambda_81a942c8_operator_call {
extern "C" bool TESContainer_IsGold(void* self);
extern "C" uint32_t BGSInventoryItem_SumStackCounts(void* self);

extern "C" uint32_t TESObjectREFR_lambda_81a942c8_operator_call(uint32_t** out, void* arItem)
{
    void* obj = *reinterpret_cast<void**>(arItem);
    if (TESContainer_IsGold(obj)) {
        uint32_t value = BGSInventoryItem_SumStackCounts(arItem);
        *(*out) = value;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_81a942c8_operator_call

// @f4 0x1404186c0  shared/tesforms/world/TESObjectREFR.cpp:23707
namespace ns_TESObjectREFR_lambda_9011be17_operator_call {
struct NameHolder
{
    const char* unk00;
};

struct TESObjectREFR
{
    virtual void unk00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void unk28(); virtual void unk30(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void unk190(); virtual void unk198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID();

    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
};

struct Context
{
    NameHolder* unk00;
    TESObjectREFR* field08;
};

struct Object
{
    char unk00[0x100];
    const char* unk100;
    uint32_t unk108;
};

struct Object2
{
    const char* unk00;
};

extern char str_empty;
extern char str_s_on_s_08X;

int BSStringT_char_256_FixedLengthMemoryManagementPol_SPrintF(Object* buffer, const char* format, ...);
Object2* BSFixedString_operator_shl(Object2* str, const char* text);

void TESObjectREFR_lambda_9011be17_operator_call(Context* context, Object2* arsStringOut)
{
    Object buffer;
    buffer.unk100 = 0;
    buffer.unk108 = 0;

    TESObjectREFR* provider = context->field08;
    const uint32_t value = provider->iFormID;
    const char* name = provider->GetFormEditorID();

    const char* subject = context->unk00->unk00;

    BSStringT_char_256_FixedLengthMemoryManagementPol_SPrintF(&buffer, &str_s_on_s_08X, subject, name, value);

    const char* text = buffer.unk100 != 0 ? buffer.unk100 : &str_empty;
    BSFixedString_operator_shl(arsStringOut, text);
}
}   // namespace ns_TESObjectREFR_lambda_9011be17_operator_call

// @f4 0x140418760  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectREFR_lambda_e1433b15_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_lambda_e1433b15_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_lambda_e1433b15_operator_call

// @f4 0x1404187e0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_lambda_c964a0fa_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140418860  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectREFR_lambda_a4709694_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_lambda_a4709694_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_lambda_a4709694_operator_call

// @f4 0x1404188e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectREFR_lambda_0b82fa52_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_lambda_0b82fa52_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiTexture(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTextureDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_lambda_0b82fa52_operator_call

// @f4 0x140418960  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectREFR_lambda_b75995e4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_Streamer_RescheduleEntry_BSShaderData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_lambda_b75995e4_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSMaterialDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_lambda_b75995e4_operator_call

// @f4 0x1404189f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_lambda_d1e38f93_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESObjectREFR_lambda_d1e38f93_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectREFR_lambda_d1e38f93_operator_call

// @f4 0x140418a40  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectREFR_lambda_d1e38f93_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140418ac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_lambda_c40806e9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectREFR_lambda_c40806e9_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectREFR_lambda_c40806e9_operator_call

// @f4 0x140418ae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_lambda_c40806e9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESObjectREFR_lambda_c40806e9_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectREFR_lambda_c40806e9_helper_func_cdecl

// @f4 0x140418b70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_lambda_705518d7_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESObjectREFR_lambda_705518d7_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectREFR_lambda_705518d7_operator_call

// @f4 0x140418bc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_lambda_705518d7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectREFR_lambda_705518d7_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectREFR_lambda_705518d7_helper_func_cdecl

// @f4 0x140418c20  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool TESObjectREFR_lambda_93352f54_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x140418c40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_lambda_93352f54_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TESObjectREFR_lambda_93352f54_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectREFR_lambda_93352f54_helper_func_cdecl

// @f4 0x140418c70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_lambda_670e8130_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool TESObjectREFR_lambda_670e8130_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectREFR_lambda_670e8130_operator_call

// @f4 0x140418c90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_lambda_670e8130_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TESObjectREFR_lambda_670e8130_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectREFR_lambda_670e8130_helper_func_cdecl

// @f4 0x140418d30  game/ai/AIProcess.h:1441
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}

// @f4 0x140418d70  game/ai/AIProcess.h:1453
namespace ns_TESObjectREFR_lambda_c7f26deb_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESObjectREFR_lambda_c7f26deb_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_c7f26deb_operator_call

// @f4 0x140418db0  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_TESObjectREFR_lambda_d1d17f16_operator_call {
struct InventoryItem;
struct InventoryCandidate
{
    uint32_t quantity;
    InventoryItem* item;
};

struct InventoryCriteria
{
    void* filter;
    InventoryCriteria* next;
    void* fallbackFilter;
    void* owner;
    uint32_t quantity;
};

struct InventorySearch
{
    InventoryItem* item;
    InventoryCriteria* criteria;
};

struct InventoryResult
{
    void* reference;
    void* match;
    uint32_t status;
};

struct InventoryVisitor
{
    InventorySearch* search;
    InventoryResult* result;
};

void BGSInventoryItem_ForEachExtraList_FindTextDataFunctor(InventorySearch* search, InventoryResult* result);

uint32_t TESObjectREFR_lambda_d1d17f16_operator_call(InventoryVisitor* visitor, const InventoryCandidate* apContObj)
{
    uint32_t status = 1;
    if (apContObj)
    {
        InventorySearch* search = visitor->search;
        InventoryItem* item = apContObj->item;
        const uint32_t quantity = apContObj->quantity;
        search->item = item;
        InventoryCriteria* criteria = search->criteria;
        if (criteria)
            criteria->quantity = quantity < status ? status : quantity;

        InventoryResult* result = visitor->result;
        BGSInventoryItem_ForEachExtraList_FindTextDataFunctor(visitor->search, result);
        status = result->status;
    }
    return status;
}
}   // namespace ns_TESObjectREFR_lambda_d1d17f16_operator_call

// @f4 0x140418e80  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_TESObjectREFR_lambda_be24b7a4_operator_call {
struct MemoryManager;
struct BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSXFlags* BSXFlags_ctor(void* storage);

BSXFlags* TESObjectREFR_lambda_be24b7a4_operator_call()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
    return storage ? BSXFlags_ctor(storage) : 0;
}
}   // namespace ns_TESObjectREFR_lambda_be24b7a4_operator_call

// @f4 0x140418ee0  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_TESObjectREFR_lambda_be24b7a4_helper_func_cdecl {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* TESObjectREFR_lambda_be24b7a4_helper_func_cdecl()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_TESObjectREFR_lambda_be24b7a4_helper_func_cdecl

// @f4 0x140418f70  shared/tesforms/world/TESObjectREFR.h:1015
extern "C" uint8_t BGSInventoryItem_ForEachExtraList_FindOutfitFunctor(int64_t a1, int64_t *a2);

static inline void Help_1(uint64_t * slot, uint64_t form, uint32_t count, uint32_t result)
{
    int64_t node;
        *slot = form;
        node = (int64_t)slot[1];
        if (node != 0) {
            if (count < result)
                count = result;
            *(uint32_t *)(node + 0x20) = count;
        }
}

uint32_t TESObjectREFR_lambda_78193e8b_operator_call(int64_t *self, int *apContObj)
{
    uint32_t result = 1;
    if (apContObj != (int *)0x0) {
        {
          uint64_t form = *(uint64_t *)(apContObj + 2);
          uint64_t *slot = (uint64_t *)*self;
          {
            uint32_t count = (uint32_t)*apContObj;

            Help_1(slot, form, count, result);
          }
        }
        int64_t *item = (int64_t *)*self;
        int64_t owner = self[1];
        if (*((int64_t *)((int64_t *)(owner + 8))) == 0 || *((int64_t *)((int64_t *)(owner + 8))) == *item) {
            BGSInventoryItem_ForEachExtraList_FindOutfitFunctor((int64_t)item, (((int64_t *)owner)));
        }
        result = (*(uint8_t *)(owner + 0x10) == 0);
    }
    return result;
}

// @f4 0x140419010  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_TESObjectREFR_lambda_d0eca752_operator_call {
struct StreamState {
    uint8_t unk00[0x20];
    uint32_t windowBits;
};

struct StreamHeader {
    void* buffer;
    StreamState* state;
};

struct StreamSource {
    uint32_t windowBits;
    uint32_t pad04;
    void* buffer;
};

struct StreamEngine {
    uint64_t unk00;
    uint64_t pending;
    StreamHeader* header;
    uint32_t used;
};

void BGSInventoryItem_ForEachStack_TESObjectREFR_FindLeveledItemObjectFunctor(StreamHeader* header, StreamEngine* engine);

struct StreamPair {
    int32_t TESObjectREFR_lambda_d0eca752_operator_call(const StreamSource* source);

    StreamHeader* header;
    StreamEngine* engine;
};

// Resets the stream from source; returns whether nothing is pending.
int32_t StreamPair::TESObjectREFR_lambda_d0eca752_operator_call(const StreamSource* apContObj) {
    int32_t result = 1;
    if (apContObj) {
        StreamHeader* current = header;
        void* buffer = apContObj->buffer;
        uint32_t bits = apContObj->windowBits;
        current->buffer = buffer;
        if (current->state) {
            current->state->windowBits = bits < 1 ? 1 : bits;
        }
        StreamHeader* h = header;
        StreamEngine* e = engine;
        e->header = h;
        e->used = 0;
        BGSInventoryItem_ForEachStack_TESObjectREFR_FindLeveledItemObjectFunctor(h, e);
        result = e->pending == 0;
    }
    return result;
}
}   // namespace ns_TESObjectREFR_lambda_d0eca752_operator_call

// @f4 0x1404190b0  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_TESObjectREFR_lambda_c493f158_operator_call {
struct ContainerItem {
    uint32_t count;
    uint32_t pad04;
    void* object;
};

struct Stack {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t count;
};

class TESBoundObject;
class BGSInventoryItem {
public:
    void* object;
    Stack* stackData;

    void Set(void* apObject, uint32_t auiCount) {
        object = apObject;
        if (stackData) {
            stackData->count = (auiCount < 1) ? 1 : auiCount;
        }
    }

    int32_t GetInventoryValue(bool abIncludeMods) const;
};

struct TotalValueCapture {
    int32_t& totalValue;
};

struct InventoryValueFunctor {
    BGSInventoryItem& item;
    TotalValueCapture* capture;

    uint32_t TESObjectREFR_lambda_c493f158_operator_call(const ContainerItem* containerItem) const;
};

// src: reasoned
uint32_t InventoryValueFunctor::TESObjectREFR_lambda_c493f158_operator_call(const ContainerItem* apContObj) const {
    if (apContObj) {
        item.Set(apContObj->object, apContObj->count);
        BGSInventoryItem& invItem = item;
        int32_t& total = capture->totalValue;
        total += invItem.GetInventoryValue(true);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_c493f158_operator_call

// @f4 0x140419130  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_TESObjectREFR_lambda_e2729010_operator_call {
bool BGSInventoryItem_IsEquipped_uint(void* item, int flags);
int FindEquippedObjectFunctor_operator_call(void* container, void* item);

int TESObjectREFR_lambda_e2729010_operator_call(void** container, void* arItem)
{
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0))
        return FindEquippedObjectFunctor_operator_call(*container, arItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_e2729010_operator_call

// @f4 0x140419190  shared/misc/BGSInventoryList.h:155
namespace ns_TESObjectREFR_lambda_30569f16_operator_call {
void BGSInventoryItem_Unequip_CompletelyRemoveWornFunctor(void*, void*);

int TESObjectREFR_lambda_30569f16_operator_call(void* apArg1, void* arItem)
{
    BGSInventoryItem_Unequip_CompletelyRemoveWornFunctor(arItem, *(void**)apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_30569f16_operator_call

// @f4 0x1404191e0  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_TESObjectREFR_lambda_6f174649_operator_call {
struct TESForm {
    virtual void v00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void v05(); virtual void v06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void v50(); virtual void v51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual uint32_t GetFlags();

    uint8_t pad8[0x12];
    uint8_t cFormType;
};

struct Node {
    uint8_t pad0[0x20];
    uint32_t count;
};

struct Slot {
    TESForm* form;
    Node* node;
};

struct Src {
    uint32_t count;
    uint8_t pad4[0x4];
    TESForm* form;
};

struct Ctx {
    Slot* slot;
    uint32_t* out;
};

bool BGSInventoryItem_IsEquipped_uint(Slot* a, int b);

uint32_t TESObjectREFR_lambda_6f174649_operator_call(Ctx* ctx, Src* apContObj)
{
    if (apContObj) {
        Slot* slot = ctx->slot;
        uint32_t count = apContObj->count;
        slot->form = apContObj->form;
        Node* node = slot->node;
        if (node) {
            if (count < 1)
                count = 1;
            node->count = count;
        }
        Slot* s = ctx->slot;
        uint32_t* out = ctx->out;
        if (s->form) {
            if (BGSInventoryItem_IsEquipped_uint(s, 0)) {
                TESForm* form = s->form;
                uint32_t type = form->cFormType;
                if (type != 0x22 && (uint32_t)(type - 0x2b) > 1) {
                    *out |= form->GetFlags();
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_6f174649_operator_call

// @f4 0x140419310  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_TESObjectREFR_lambda_ee2581b6_operator_call {
struct ItemForm;
struct Inventory;
struct StackData;

struct ItemStack
{
    void* vtable;
    StackData* extraData;
    ItemStack* next;
    uint32_t stackId;
    uint32_t stackFlags;
    uint32_t count;
};

struct InventoryItem
{
    ItemForm* form;
    ItemStack* stack;

    void Set(ItemForm* itemForm, uint32_t count)
    {
        form = itemForm;
        if (stack)
        {
            stack->count = count < 1 ? 1 : count;
        }
    }
};

struct InventoryTarget
{
    bool includeFlaggedStacks;
    Inventory* inventory;
};

struct ItemVisitor
{
    InventoryItem* item;
    InventoryTarget* target;
};

struct ItemRecord
{
    uint32_t count;
    ItemForm* form;
};

bool BGSInventoryItem_IsEquipped_uint(InventoryItem* item, uint32_t stackIndex);
void BGSInventoryList_AddItem_BGSInventoryItem(Inventory* inventory, InventoryItem* item);

uint32_t TESObjectREFR_lambda_ee2581b6_operator_call(ItemVisitor* visitor, const ItemRecord* apContObj)
{
    if (apContObj)
    {
        visitor->item->Set(apContObj->form, apContObj->count);
        InventoryTarget* target = visitor->target;
        InventoryItem* item = visitor->item;
        if (target->includeFlaggedStacks || !BGSInventoryItem_IsEquipped_uint(item, 0))
        {
            BGSInventoryList_AddItem_BGSInventoryItem(target->inventory, item);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_ee2581b6_operator_call

// @f4 0x1404193b0  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_TESObjectREFR_lambda_1c5ee9a3_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int BGSInventoryList_CanUnequipObjectFunctor_operator_call(void*, void*);
int TESObjectREFR_lambda_1c5ee9a3_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return BGSInventoryList_CanUnequipObjectFunctor_operator_call(*self, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_1c5ee9a3_operator_call

// @f4 0x140419410  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_TESObjectREFR_lambda_e6747353_operator_call {
// Linked entry with three type bits at +0x24.
struct ListNode {
    void* unk00;
    void* unk08;
    ListNode* next;  // +0x10
    void* unk18;
    uint32_t unk20;
    uint8_t flags;   // +0x24
};

// Keyed item holding a list of entries.
struct KeyedItem {
    void* key;
    ListNode* entries;  // +0x08
};

bool BGSInventoryItem_IsEquipped_uint(KeyedItem* item, bool strict);

// Search state: the key, how many entries to skip (-1 = any) and whether a typed entry was found.
struct EntrySearch {
    void* key;
    int32_t skip;
    bool found;  // +0x0C
};

struct EntrySearchVisitor {
    EntrySearch* search;

    int TESObjectREFR_lambda_e6747353_operator_call(KeyedItem* item);
};

// Visits an item: for the searched key, walks its entries counting down skip, then records whether the entry is typed.
int EntrySearchVisitor::TESObjectREFR_lambda_e6747353_operator_call(KeyedItem* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, false)) {
        EntrySearch* state = search;
        int result = 1;
        if (arItem->key == state->key) {
            ListNode* node = arItem->entries;
            int last;
            do {
                if (!node)
                    break;
                int visit = 1;
                bool any = state->skip == -1;
                if (!any && state->skip != 0) {
                    --state->skip;
                } else {
                    state->found = (node->flags & 7) != 0;
                    if (state->found || !any)
                        visit = 0;
                }
                last = visit;
                node = node->next;
            } while (last == 1);
            result = 0;
        }
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_e6747353_operator_call

// @f4 0x1404194d0  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_TESObjectREFR_lambda_3b7d2ebb_operator_call {
struct Arg1;
struct Object;
struct Type2_0;
struct Type3_8;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Object
{
	Type2_0* p0;
	unsigned __int64 u8;
};

struct Type2_0
{
	unsigned __int64 u0;
	Type3_8* p8;
};

struct Type3_8
{
	char pad00[0x20];
	unsigned int u20;
};

void BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(Type2_0*, unsigned __int64, Type2_0*, unsigned int);

unsigned int TESObjectREFR_lambda_3b7d2ebb_operator_call(Object* apThis, Arg1* apContObj)
{
	if (apContObj)
	{
	Type2_0* v0 = apThis->p0;
	unsigned int v1 = apContObj->u0;
	apThis->p0->u0 = apContObj->u8;
	Type3_8* v2 = v0->p8;
	unsigned int v3;
	v3 = v1;
	if (v2)
	{
	v2->u20 = v1 < 1 ? 1 : v1;
	v3 = v1 < 1 ? 1 : v1;
	}
	BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(apThis->p0, apThis->u8, v0, v3);
	return BSContainer::Continue;
	}
	return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_3b7d2ebb_operator_call

// @f4 0x140419550  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_TESObjectREFR_lambda_63fc9b83_operator_call {
// Real name: <lambda_63fc9b834b1d800de286947d5b4937f8>::operator()  // src: PC_PDB_2019 0x140419550
// Field and parameter names from the PDB 1.10.155 decompilation of TESObjectREFR.cpp.
// Copies the referenced form into the inventory item, clamps the stack count to at
// least one, and walks the item's extra lists when the two forms are identical.

struct StackData
{
    uint8_t pad[0x20];
    uint32_t uiCount;
};

struct InventoryItem
{
    void* pObject;
    StackData* spStackData;
};

struct FindRefFunctor
{
    struct RefData
    {
        uint8_t pad[0xe0];
        void* pObjectReference;
    }* rRef;
};

struct FindRefLambda
{
    InventoryItem* ritem;
    FindRefFunctor* arFunctor;
};

class TESBoundObject;
struct ContainerObject
{
    uint32_t i_count;
    uint8_t pad[4];
    TESBoundObject* pObj;
};

void BGSInventoryItem_ForEachExtraList_TESObjectREFR_FindRefFunctor(InventoryItem* item, FindRefFunctor* functor);

uint32_t TESObjectREFR_lambda_63fc9b83_operator_call(FindRefLambda* closure, ContainerObject* apContObj)
{
    uint32_t result = 1;
    do
    {
        if (apContObj == nullptr)
            break;

        InventoryItem* ritem = closure->ritem;
        void* form = apContObj->pObj;
        uint32_t i_count = apContObj->i_count;
        ritem->pObject = form;

        StackData* pPtr = ritem->spStackData;
        if (pPtr != nullptr)
        {
            if (i_count < 1)
                i_count = 1;
            pPtr->uiCount = i_count;
        }

        InventoryItem* current = closure->ritem;
        if (current->pObject == closure->arFunctor->rRef->pObjectReference)
        {
            BGSInventoryItem_ForEachExtraList_TESObjectREFR_FindRefFunctor(current, closure->arFunctor);
            result = 0;
        }
    } while (0);
    return result;
}
}   // namespace ns_TESObjectREFR_lambda_63fc9b83_operator_call

// @f4 0x140419640  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_TESObjectREFR_lambda_bc8a8526_operator_call {
struct Stack
{
    char pad00[0x20];
    uint32_t value;         // 0x20
};

class TESBoundObject;
struct BGSInventoryItem
{
    void* pObject;          // 0x00
    Stack* spStackData; // 0x08
};

struct Source
{
    uint32_t count;         // 0x00
    uint32_t pad04;
    void* pointer;          // 0x08
};

struct Temp
{
    char pad[0x10];
};

struct Result;
Result* BGSInventoryItem_ctor(Temp* out, BGSInventoryItem* target);
int TESObjectREFR_lambda_3fa7211a_operator_call(void* owner, Result* result);

struct Holder
{
    BGSInventoryItem* target;   // 0x00
    void* owner;                // 0x08

    int TESObjectREFR_lambda_bc8a8526_operator_call(Source* src);
};

int Holder::TESObjectREFR_lambda_bc8a8526_operator_call(Source* apContObj)
{
    int result = 1;
    if (apContObj)
    {
        BGSInventoryItem* t = target;
        uint32_t count = apContObj->count;
        t->pObject = apContObj->pointer;
        if (t->spStackData)
            t->spStackData->value = count < 1 ? 1 : count;
        Temp tmp;
        result = TESObjectREFR_lambda_3fa7211a_operator_call(owner, BGSInventoryItem_ctor(&tmp, target));
    }
    return result;
}
}   // namespace ns_TESObjectREFR_lambda_bc8a8526_operator_call

// @f4 0x1404196c0  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_TESObjectREFR_lambda_4f497865_operator_call {
bool HasIndexedStackActivity(const void* stack, uint32_t index);

struct Node
{
    char pad00[0x10];
    Node* next;       // 0x10
    char pad18[0x24 - 0x18];
    uint32_t flags;             // 0x24
};

struct Entry
{
    void* key;                  // 0x00
    Node* node;       // 0x08
};

struct Search
{
    void* key;                  // 0x00
    uint32_t index;             // 0x08
    uint32_t counter;           // 0x0c
};

struct Visitor
{
    Search* search;   // 0x00

    int TESObjectREFR_lambda_4f497865_operator_call(Entry* entry);
};

int Visitor::TESObjectREFR_lambda_4f497865_operator_call(Entry* arItem)
{
    if (HasIndexedStackActivity(arItem, 0)) {
        Search* s = search;
        int result = 1;
        if (arItem->key == s->key) {
            Node* node = arItem->node;
            do {
                if (!node) break;
                if (node->flags & 7)
                    s->index = s->counter;
                else
                    ++s->counter;
                node = node->next;
            } while (s->index == 0xffffffff);
            result = 0;
        }
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_4f497865_operator_call

// @f4 0x140419760  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_TESObjectREFR_lambda_31b7cbe8_operator_call {
struct Inner
{
    uint8_t pad[0x20];
    uint32_t value;
};

struct Key
{
    uint8_t pad[0x14];
    uint32_t id;
};

struct Ctx
{
    Key* key;
    Inner* inner;
};

struct Node
{
    uint32_t id;
    uint8_t flag;
    uint8_t done;
};

struct Args
{
    Ctx* ctx;
    Node* node;
};

struct Elem
{
    uint32_t count;
    Key* key;
};

void BGSInventoryItem_ForEachExtraList_FindFormIDFunctor(Ctx* ctx, Node* node);

int TESObjectREFR_lambda_31b7cbe8_operator_call(Args* args, Elem* apContObj)
{
    int result = 1;
    if (apContObj)
    {
        Ctx* ctx = args->ctx;
        Key* key = apContObj->key;
        uint32_t count = apContObj->count;
        ctx->key = key;
        if (ctx->inner)
            ctx->inner->value = count < 1 ? 1 : count;
        Node* node = args->node;
        ctx = args->ctx;
        if (ctx->key->id == node->id)
        {
            node->done = 1;
        }
        else if (node->flag == 0)
        {
            BGSInventoryItem_ForEachExtraList_FindFormIDFunctor(ctx, node);
        }
        result = node->done == 0;
    }
    return result;
}
}   // namespace ns_TESObjectREFR_lambda_31b7cbe8_operator_call

// @f4 0x140419810  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_TESObjectREFR_lambda_1ebd4f6f_operator_call {
// src: PDB 1.10.155
struct TESBoundObject {
    char pad0[0x1a];
    unsigned char cFormType;
};

struct ContainerItemExtra;

struct ContainerObject {
    int count;
    TESBoundObject* obj;
    ContainerItemExtra* itemExtra;
};

struct CountInventoryFunctor {
    TESBoundObject* pObject;
    unsigned int uiCount;
    bool bOnlyCountPlayable;
    bool bOnlyCountEquipped;
};

struct BGSInventoryItem {
    struct Stack {
        char pad0[0x20];
        unsigned int uiCount;
    };

    TESBoundObject* pObject;
    Stack* spStackData;
};

int BGSInventoryItem_ForEachStack_CountInventoryFunctor(BGSInventoryItem* item, CountInventoryFunctor* functor);

// Counts one container object's single stack into the shared count functor.
// src: PC_PDB_2019 0x140419810 (<lambda_1ebd4f6f68f7d468a14da7caac5dc4b8>::operator())
struct ForEachContainerObjectLambda {
    BGSInventoryItem* ritem;
    CountInventoryFunctor* arFunctor;

    int operator()(ContainerObject* apContObj);
};

int ForEachContainerObjectLambda::operator()(ContainerObject* apContObj)
{
    if (apContObj) {
        BGSInventoryItem* item = this->ritem;
        TESBoundObject* object = apContObj->obj;
        unsigned int count = apContObj->count;
        item->pObject = object;
        BGSInventoryItem::Stack* stack = item->spStackData;
        if (stack != nullptr) {
            if (count < 1)
                count = 1;
            stack->uiCount = count;
        }

        BGSInventoryItem* stackItem = this->ritem;
        CountInventoryFunctor* functor = this->arFunctor;
        object = stackItem->pObject;
        if (object->cFormType != 56) {
            functor->pObject = object;
            BGSInventoryItem_ForEachStack_CountInventoryFunctor(stackItem, functor);
            functor->pObject = nullptr;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_TESObjectREFR_lambda_1ebd4f6f_operator_call

// @f4 0x140419920  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_TESObjectREFR_lambda_674b5da7_operator_call {
struct Arg1;
struct Object;
struct Type2_0;
struct Type3_8;
struct Type4_8;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Object
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Type2_0
{
	unsigned __int64 u0;
	Type3_8* p8;
};

struct Type3_8
{
	char pad00[0x20];
	unsigned int u20;
};

struct Type4_8
{
	unsigned char u0;
};

unsigned char BGSInventoryItem_HasExtra(Type2_0*, unsigned int, Type2_0*, unsigned int);

unsigned int TESObjectREFR_lambda_674b5da7_operator_call(Object* apThis, Arg1* apContObj)
{
	unsigned int v6;
	v6 = 1;
	if (apContObj)
	{
	Type2_0* v0 = apThis->p0;
	unsigned int v1 = apContObj->u0;
	apThis->p0->u0 = apContObj->u8;
	Type3_8* v2 = v0->p8;
	unsigned int v3;
	v3 = v1;
	if (v2)
	{
	v2->u20 = v1 < 1 ? 1 : v1;
	v3 = v1 < 1 ? 1 : v1;
	}
	Type4_8* v4 = apThis->p8;
	unsigned char hasExtra = BGSInventoryItem_HasExtra(apThis->p0, 0x88, v0, v3);
	unsigned int v5;
	v5 = 1;
	if ((unsigned char)hasExtra)
	{
	v4->u0 = 1;
	v5 = 0;
	}
	v6 = v5;
	}
	return v6;
}
}   // namespace ns_TESObjectREFR_lambda_674b5da7_operator_call

// @f4 0x140419be0  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_TESObjectREFR_lambda_a989d63b_operator_call {
// src: PC_PDB_2019 0x140419be0 (declaration types; members are read and written at byte offsets)

struct LocalTESForm
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (formType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

struct TESBoundObject : LocalTESForm
{
};

struct TESObjectMISC : TESBoundObject
{
    enum { kFormType = 0x23 };

    uint8_t unk1b[0x158 - 0x1b];
    void* componentData;  // 158: BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>*
};

struct ComponentArray;  // BSTArray<TESForm*, BSScrapArrayAllocator>

// BGSTypedFormValuePair::GetFormValue
uint32_t BGSTypedFormValuePair_GetFormValue(void* array, const LocalTESForm* form);
// AddUnique<TESForm*, BSScrapArrayAllocator>
uint32_t AddUnique_TESForm_BSScrapArrayAllocator(ComponentArray& array, LocalTESForm* const& form);

// TESContainer::ContainerObject
struct LocalContainerObject
{
    uint32_t count;                 // 00
    TESBoundObject* obj;   // 08
};

struct CountHolder
{
    uint8_t unk00[0x20];
    uint32_t count;  // 20
};

// The object currently visited and where its count goes.
struct CurrentItem
{
    TESBoundObject* obj;  // 00
    CountHolder* holder;  // 08

    void Set(TESBoundObject* object, uint32_t count)
    {
        obj = object;
        if (holder) {
            holder->count = count < 1 ? 1 : count;
        }
    }
};

// Inner lambda: collect every misc item that has the captured component.
struct CollectItemsWithComponent
{
    LocalTESForm*& component;
    ComponentArray& result;

    uint32_t operator()(TESBoundObject* const& item)
    {
        LocalTESForm* form = item;
        TESObjectMISC* misc = (form && form->formType == TESObjectMISC::kFormType)
            ? form->As<TESObjectMISC>() : 0;
        if (misc && BGSTypedFormValuePair_GetFormValue(misc->componentData, component)) {
            AddUnique_TESForm_BSScrapArrayAllocator(result, item);
        }
        return 1;  // continue
    }
};

// Lambda over container entries: record the entry, then run the collector on its object.
struct VisitContainerObject
{
    CurrentItem& current;
    CollectItemsWithComponent& collect;

    uint32_t TESObjectREFR_lambda_a989d63b_operator_call(LocalContainerObject* entry);
};

uint32_t VisitContainerObject::TESObjectREFR_lambda_a989d63b_operator_call(LocalContainerObject* apContObj)
{
    if (apContObj) {
        current.Set(apContObj->obj, apContObj->count);
        collect(current.obj);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_a989d63b_operator_call

// @f4 0x140419cb0  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_TESObjectREFR_lambda_12f4dc6f_operator_call {
extern "C" uint32_t BGSInventoryItem_SumStackCounts(void* obj);

struct LambdaStackForm {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct LambdaStackCount {
    uint8_t pad00[0x20];
    uint32_t count;
};

struct LambdaStackEntry {
    uint32_t count;
    LambdaStackForm* form;
};

struct LambdaHolder {
    LambdaStackForm* form;
    LambdaStackCount* count;
};

struct LambdaGuard {
    uint8_t pad00[0xf8];
    uint64_t value;
};

struct LambdaCounterBlock {
    LambdaGuard* guard;
    uint32_t* counter;
};

struct LambdaContext {
    LambdaHolder* holder;
    LambdaCounterBlock* counterBlock;
};

// src: PC_PDB_2019 0x140419cb0
uint32_t TESObjectREFR_lambda_12f4dc6f_operator_call(LambdaContext* context, LambdaStackEntry* apContObj)
{
    if (apContObj) {
        LambdaHolder* holder = context->holder;
        LambdaStackForm* form = apContObj->form;
        uint32_t count = apContObj->count;
        holder->form = form;
        LambdaStackCount* stackCount = holder->count;
        if (stackCount) {
            if (count < 1) {
                count = 1;
            }
            stackCount->count = count;
        }
        LambdaCounterBlock* block = context->counterBlock;
        LambdaHolder* holderAgain = context->holder;
        if (block->guard->value != 0 || holderAgain->form->formType != 0x38) {
            uint32_t* counter = block->counter;
            *counter += BGSInventoryItem_SumStackCounts(holderAgain);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_12f4dc6f_operator_call

// @f4 0x140419dc0  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_TESObjectREFR_lambda_e6a68d6b_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object3* m0;
    Object5* m8;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object3
{
    void* m0;
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    int m0;
};

unsigned char TESContainer_IsGold(void*);
unsigned int BGSInventoryItem_SumStackCounts(void*);

int TESObjectREFR_lambda_e6a68d6b_operator_call(Object* apArg1, Object2* apContObj)
{
    int value7 = 1;
    if (apContObj != 0)
    {
        Object3* value = apArg1->m0;
        int value2 = apContObj->m0;
        value->m0 = apContObj->m8;
        if (value->m8 != 0)
        {
            value->m8->m20 = ((unsigned int)value2 < 1 ? 1 : value2);
        }
        Object3* value3 = apArg1->m0;
        Object5* value4 = apArg1->m8;
        int value6 = 1;
        if ((TESContainer_IsGold(value3->m0)) != 0)
        {
            unsigned int result = BGSInventoryItem_SumStackCounts(value3);
            (&value4->m0)[0]->m0 = (int)result;
            value6 = 0;
        }
        value7 = value6;
    }
    return value7;
}
}   // namespace ns_TESObjectREFR_lambda_e6a68d6b_operator_call

// @f4 0x140419ea0  game/ai/AIProcess.h:1441
namespace ns_TESObjectREFR_lambda_c4e6530a_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESObjectREFR_lambda_c4e6530a_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_c4e6530a_operator_call

// @f4 0x140419fa0  shared/extradata/ExtraDataObjects.h:1304
namespace ns_TESObjectREFR_lambda_e4761c29_operator_call {
extern "C" void ExtraLinkedRef_GetReferenceFromData(void* self, void* arg, uint8_t flag);

struct Outer {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Inner {
    uint8_t* unk00;
    uint8_t* unk08;
};

extern "C" uint8_t TESObjectREFR_lambda_e4761c29_operator_call(Outer* self, void** arData)
{
    uint8_t* p = static_cast<uint8_t*>(self->unk10);
    ExtraLinkedRef_GetReferenceFromData(self->unk08, arData, *p);
    Inner* inner = static_cast<Inner*>(self->unk00);
    uint8_t** slot = reinterpret_cast<uint8_t**>(inner->unk08);
    uint8_t* target = *slot;
    uint8_t* flagPtr = inner->unk00;
    *flagPtr = (*arData == target) ? 1 : 0;
    return (*inner->unk00 != 0) ? 1 : 0;
}
}   // namespace ns_TESObjectREFR_lambda_e4761c29_operator_call

// @f4 0x14041a090  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSAnimationGraphEvent {
struct Base_A { char pad[0x68]; };
struct Base_B { char pad[8]; };
struct BShkbAnimationGraph : Base_A, Base_B {};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;

    Base_B*& operator[](uint32_t i) { return ((Base_B**)data)[i]; }
};

uint32_t BSTArray_Add_BSAnimationGraphEvent(ScrapArray* array, BShkbAnimationGraph* aP0)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        Base_B** slot = &(*array)[index];
        if (slot)
            *slot = aP0;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSAnimationGraphEvent

// @f4 0x14041a110  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_HandleOutfitItemsFunctor {
class TESBoundObject;

namespace TESObjectREFR {
namespace HandleOutfitItemsFunctor {
union SecondData {
    void* pExtra;
    unsigned int uiStackID;
};
}
}

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase {
    template <class T1, class T2>
    uint32_t Add(T1 aP0, T2 aP1);
};

// src: PC_PDB_2019 0x14041a110
template <class T, class Allocator>
template <class T1, class T2>
uint32_t BSTArray<T, Allocator>::Add(T1 aP0, T2 aP1)
{
    BSTArrayAllocatorFunctor<Allocator> functor(static_cast<Allocator*>(this));
    uint32_t index = BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    if (index != -1) {
        BSTTuple<T1, T2> tuple = { aP0, aP1 };
        T* item = (T*)data + index;
        if (item) {
            *item = tuple;
        }
    }
    return index;
}

template struct BSTArray<BSTTuple<TESBoundObject*, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>;
template uint32_t BSTArray<BSTTuple<TESBoundObject*, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>::Add<TESBoundObject*, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>(TESBoundObject*, TESObjectREFR::HandleOutfitItemsFunctor::SecondData);
}   // namespace ns_BSTArray_Add_HandleOutfitItemsFunctor

// @f4 0x14041a180  bscore/bstarrayalg.h:351
namespace ns_AddUnique_TBO_InstanceData_BSTSmallArrayHeapAllocator_512 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// BSTSmallArray<uint64_t, 64>: inline storage while bit 31 of capacity is set.
struct KeyArray : BSTSmallArrayHeapAllocator<0x200>, BSTArrayBase
{
    uint32_t Find(const uint64_t& key)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i)
        {
            const uint64_t* items = (capacity & 0x80000000) ? reinterpret_cast<const uint64_t*>(local) : static_cast<const uint64_t*>(heap);
            if (items[i] == key)
                index = i;
        }
        return index;
    }

    uint32_t BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Add(const uint64_t& key);
    uint32_t AddUnique_TBO_InstanceData_BSTSmallArrayHeapAllocator_512(const uint64_t& key);
};

// Returns the index of key, adding it when it is not present yet.
uint32_t KeyArray::AddUnique_TBO_InstanceData_BSTSmallArrayHeapAllocator_512(const uint64_t& arValue)
{
    uint32_t index = Find(arValue);
    if (index == 0xFFFFFFFF)
        index = BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Add(arValue);
    return index;
}
}   // namespace ns_AddUnique_TBO_InstanceData_BSTSmallArrayHeapAllocator_512

// @f4 0x14041a1f0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_TESForm_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_TESForm_BSScrapArrayAllocator(FunctorArray* arArray, ScriptFunctor* const& arValue)
{
    uint32_t found = arArray->Find(arValue);
    if (found == UINT32_MAX)
        found = arArray->Append(arValue);
    return found;
}
}   // namespace ns_AddUnique_TESForm_BSScrapArrayAllocator

// @f4 0x14041a2a0  bscore/bstarrayalg.h:351
struct Array
{
    char pad00[8];
    void** data;      // 0x08
    char pad10[8];
    uint32_t size;    // 0x18

    int BSTArray_Add_BipedAnim(void** item) throw();   // push back
    int AddUnique_BipedAnim(void** item);
};

int Array::AddUnique_BipedAnim(void** item)
{
    int found = -1;
    for (uint32_t i = 0; i < size && found == -1; ++i)
    {
        if (data[i] == *item)
            found = i;
    }
    int result = found;
    if (found == -1)
        result = BSTArray_Add_BipedAnim(item);
    return result;
}

// @f4 0x14041a300  bscore/bstarrayalg.h:364
namespace ns_AddUnique_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32 {



extern "C" uint32_t Find_NiAVObject_BSTObjectArenaScrapAlloc(void* self, const NiPointer<NiAVObject>* item, uint32_t* out);

template <class T, class Alloc, uint32_t N>
class BSTObjectArena {
private:
    void* Reserve();

public:
    uint8_t pad00[0x38];
    uint32_t count;

    uint32_t AddUnique(const T& item) {
        uint32_t dummy;
        uint32_t idx = Find_NiAVObject_BSTObjectArenaScrapAlloc(this, &item, &dummy);
        if (idx == static_cast<uint32_t>(-1)) {
            idx = count;
            void* slot = Reserve();
            if (slot) {
                new (slot) T(item);
            }
        }
        return idx;
    }
};

uint32_t AddUnique_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>* arObjectArena, const NiPointer<NiAVObject>& arValue) {
    return arObjectArena->AddUnique(arValue);
}
}   // namespace ns_AddUnique_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32

// @f4 0x14041a360  bsdevices/BSInputEnableManager.h:157
// vftable of BSInputEnableManager::DebugNameFunctor<lambda>.  src: RTTI
extern const void* const BSInputEnableManager_DebugNameFunctor_lambda_9011be17_vftable[];

// src: RTTI - BSInputEnableManager::DebugNameFunctor<lambda>: the lambda's capture.
struct LocalDebugNameFunctor {
    const void* const* vftable;   // 00
    void* capture;                // 08
};
void BSInputEnableManager_AllocateNewLayerImpl(void* a, void* b, LocalDebugNameFunctor* functor);

void BSInputEnableManager_AllocateNewLayer_lambda_9011be17(void* a, void* b, void* capture)
{
    LocalDebugNameFunctor functor;
    functor.vftable = BSInputEnableManager_DebugNameFunctor_lambda_9011be17_vftable;
    functor.capture = capture;
    BSInputEnableManager_AllocateNewLayerImpl(a, b, &functor);
}

// @f4 0x14041a3a0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_unsigned_short_TESObjectREFR {
// BSCRC32_CRC_unsigned_short_TESObjectREFR: hashes a 16-bit key with a given seed through the engine's hash of a 32-bit value. The key is a
// private stand-in in own words.

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

struct ShortKey
{
    uint32_t BSCRC32_CRC_unsigned_short_TESObjectREFR(uint32_t seed) const;

    uint16_t value;
};

uint32_t ShortKey::BSCRC32_CRC_unsigned_short_TESObjectREFR(uint32_t aInitialValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, value, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_unsigned_short_TESObjectREFR

// @f4 0x14041a3c0  bscore/BSCRC32.h:79
namespace ns_BSCRC32_CRC_unsigned_short_BSIntToType {
// Builds a lookup key from an id and a mode.  src: reasoned name
void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t id, uint32_t mode);

// Object whose first word is the id.  src: reasoned name
struct IdHolder {
    uint16_t id;    // +0
};

// Returns the lookup key for the holder's id.  src: reasoned name
uint32_t BSCRC32_CRC_unsigned_short_BSIntToType(IdHolder* holder, uint32_t aInitialValue)
{
    uint32_t key;
    BSCRC32_GenerateCRC_2(&key, holder->id, aInitialValue);
    return key;
}
}   // namespace ns_BSCRC32_CRC_unsigned_short_BSIntToType

// @f4 0x14041a410  bscore/BSTScatterTable.h:606
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableKernel_DestructEntry_TESObjectREFR(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableKernel_DestructEntry_TESObjectREFR(entry);
                    } else {
                        BSTScatterTableKernel_DestructEntry_TESObjectREFR(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}

// @f4 0x14041a870  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_ColObjSaveLoad {
struct RecordPoint {
    float x, y, z;
    RecordPoint(const RecordPoint& point) : x(point.x), y(point.y), z(point.z) {}
};

struct Entry {
    RecordPoint position, direction;
    void* object;
    unsigned char kind, flags, mode, state;
};

class ScrapHeap;
struct EntryStorage {
    ScrapHeap* heap;
    Entry* entries;
};

// src: reasoned from scrap array insertion
void ConstructScrapArrayEntries(EntryStorage* storage, unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = storage->entries + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_ColObjSaveLoad

// @f4 0x14041ac80  bscore/bstarrayalg.h:197
namespace ns_Find_ActorValueEvents_ActorValueChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkActorValueEvents_ActorValueChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkActorValueEvents_ActorValueChangedEvent* a, const BSTEventSinkActorValueEvents_ActorValueChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_ActorValueEvents_ActorValueChangedEvent_ArrayEqualFunctor(BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray& arArray, BSTEventSinkActorValueEvents_ActorValueChangedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkActorValueEvents_ActorValueChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkActorValueEvents_ActorValueChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ActorValueEvents_ActorValueChangedEvent_ArrayEqualFunctor

// @f4 0x14041acd0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ActorValueEvents_ActorValueChangedEvent {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_ActorValueEvents_ActorValueChangedEvent(BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray& arArray, BSTEventSinkActorValueEvents_ActorValueChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorValueEvents_ActorValueChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ActorValueEvents_ActorValueChangedEvent

// @f4 0x14041ad20  bscore/bstarrayalg.h:197
namespace ns_Find_BSAnimationGraphEvent_ArrayEqualFunctor {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent>*, BSTEventSink<BSAnimationGraphEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSAnimationGraphEventEqualFunctor {
    bool operator()(const BSTEventSinkBSAnimationGraphEvent* a, const BSTEventSinkBSAnimationGraphEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BSAnimationGraphEvent_ArrayEqualFunctor(BSTEventSinkBSAnimationGraphEventPtrArray& arArray, BSTEventSinkBSAnimationGraphEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBSAnimationGraphEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSAnimationGraphEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSAnimationGraphEvent_ArrayEqualFunctor

// @f4 0x14041ad70  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSAnimationGraphEvent {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BSAnimationGraphEvent(BSTEventSinkBSAnimationGraphEventPtrArray& arArray, BSTEventSinkBSAnimationGraphEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSAnimationGraphEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSAnimationGraphEvent

// @f4 0x14041adc0  bscore/bstarrayalg.h:197
namespace ns_Find_InventoryInterface_CountChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTEventSink<InventoryInterface::CountChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryInterface_CountChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryInterface_CountChangedEvent* a, const BSTEventSinkInventoryInterface_CountChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_InventoryInterface_CountChangedEvent_ArrayEqualFunctor(BSTEventSinkInventoryInterface_CountChangedEventPtrArray& arArray, BSTEventSinkInventoryInterface_CountChangedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkInventoryInterface_CountChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_InventoryInterface_CountChangedEvent_ArrayEqualFunctor

// @f4 0x14041ae10  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_InventoryInterface_CountChangedEvent {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_InventoryInterface_CountChangedEvent(BSTEventSinkInventoryInterface_CountChangedEventPtrArray& arArray, BSTEventSinkInventoryInterface_CountChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_InventoryInterface_CountChangedEvent

// @f4 0x14041ae60  bscore/bstarrayalg.h:197
namespace ns_Find_Activation_Event_ArrayEqualFunctor {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Activation::Event>*, BSTEventSink<Activation::Event>*>: tells whether two items are the same.
struct BSTEventSinkActivation_EventEqualFunctor {
    bool operator()(const BSTEventSinkActivation_Event* a, const BSTEventSinkActivation_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Activation_Event_ArrayEqualFunctor(BSTEventSinkActivation_EventPtrArray& arArray, BSTEventSinkActivation_Event*& arValue, uint32_t aiStartIndex, BSTEventSinkActivation_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkActivation_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Activation_Event_ArrayEqualFunctor

// @f4 0x14041aeb0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_Activation_Event {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_Activation_Event(BSTEventSinkActivation_EventPtrArray& arArray, BSTEventSinkActivation_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActivation_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Activation_Event

// @f4 0x14041af00  bscore/bstarrayalg.h:197
uint32_t Find_TBO_InstanceData(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 520);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}

// @f4 0x14041af60  bscore/bstarrayalg.h:220
namespace ns_Find_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_TBO_InstanceData {
typedef uint64_t Elem;
struct SmallArr {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        Elem inlineBuf[1];
        Elem* heapPtr;
    };
    uint8_t pad10[0x1f8];
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            Elem* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey(SmallArr* arArray, const uint64_t* arValue) {
    return arArray->Find(arValue);
}
}   // namespace ns_Find_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_TBO_InstanceData

// @f4 0x14041afc0  bscore/bstarrayalg.h:220
namespace ns_Find_TESForm_BSScrapArrayAllocator_TESForm {
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_TESForm_BSScrapArrayAllocator_TESForm(PointerArray* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->items + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_TESForm_BSScrapArrayAllocator_TESForm

// @f4 0x14041b010  bscore/bstarrayalg.h:197
namespace ns_Find_TESObjectREFR {
struct SearchEntry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_TESObjectREFR(SearchArray* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    for (; aiStartIndex < count; ++aiStartIndex)
    {
        if (result != -1)
            break;
        if (arArray->entries[aiStartIndex].value == arValue->value)
            result = (int)aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_TESObjectREFR

// @f4 0x14041b060  bscore/bstarrayalg.h:220
namespace ns_Find_EquipSlotData_BSTArrayHeapAllocator_BGSEquipSlot_TESObjectREFR {
struct Entry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_EquipSlotData_BSTArrayHeapAllocator_BGSEquipSlot_TESObjectREFR(SearchArray* arArray, SearchValue* arValue)
{
    int found = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (arArray->entries[i].value == arValue->value)
            found = (int)i;
    }
    return found;
}
}   // namespace ns_Find_EquipSlotData_BSTArrayHeapAllocator_BGSEquipSlot_TESObjectREFR

// @f4 0x14041b0b0  bscore/bstarrayalg.h:197
int32_t Find_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x14041b100  bscore/bstarrayalg.h:220
namespace ns_Find_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(PointerArray* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->items + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x14041b150  bscore/bstarrayalg.h:226
namespace ns_Find_NiAVObject_BSTObjectArenaScrapAlloc {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedPointerArray* arObjectArena, void* const* arValue)
{
    int index = 0;
    SegmentIterator it = arObjectArena->Begin();
    void** end = arObjectArena->Normalize(arObjectArena->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *arValue)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_NiAVObject_BSTObjectArenaScrapAlloc

// @f4 0x14041b230  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_HeadPart {
struct Item;
struct Context;

uint32_t HeadPart_HideHeadPartFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_HeadPart(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = HeadPart_HideHeadPartFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_HeadPart

// @f4 0x14041b2a0  shared/extradata/ExtraInitActions.h:77
namespace ns_InitActionI_ForEach_lambda_0f865b12 {
struct InitActionI {
    void* vtable;
    InitActionI* upNext;
};

extern "C" void InitActionI_ForEach_lambda_0f865b12(InitActionI* node, void** arFunc)
{
    if (node == nullptr)
        return;
    do {
        void* vtable = node->vtable;
        void* arg = *arFunc;
        typedef void (*Func)(void*, void*);
        Func func = reinterpret_cast<Func>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 8));
        func(node, arg);
        node = node->upNext;
    } while (node != nullptr);
}
}   // namespace ns_InitActionI_ForEach_lambda_0f865b12

// @f4 0x14041b2f0  bscore/BSTArray.h:712
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x14041b2f0 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, struct, enumeration, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (cFormType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }

    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (base, the size, 0xa8)
class BGSComponent : public TESBoundObject
{
public:
    uint8_t unknown068[0x40];
};

namespace BGSTypedFormValuePair
{
    // src: PDB 1.10.155 (union)
    union SharedVal
    {
        unsigned int i;
        float f;
    };
}

template <class T, class TAllocator>
class BSTArray;

// src: PDB 1.10.155 (struct)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

// src: PC_PDB_2019 0x140154f60 (GetFormValue, with its parameters apPairs and apForm); src: PDB 1.10.155 (the namespace)
namespace BGSTypedFormValuePair
{
    unsigned int GetFormValue(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs, const TESForm* apForm);
}

// src: PDB 1.10.155 (class template, member, the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (members, the nested class Stack with its member uiCount; the size, 0x10)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        uint8_t unknown000[0x20];
        unsigned int uiCount;   // 20
        unsigned short usFlags; // 24
    };

    // src: PC_PDB_2019 0x1401a61d0 (SumStackCounts)
    unsigned int SumStackCounts() const;

    TESBoundObject* pObject; // 00
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData; // 08
};

// src: PDB 1.10.155 (base, members; the size, 0x168)
class TESObjectMISC : public TESBoundObject
{
public:
    enum { kFormType = 0x23 };

    uint8_t unknown068[0xf0];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentDataA; // 158
    unsigned char* pDisplayIndexA; // 160
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of TESObjectREFR::GetComponentItemCount, at namespace scope; its call operator runs inside the BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c instance below.
// src: PDB 1.10.155 (the captured locals' names and kinds)
struct ComponentCountVisit
{
    BGSComponent*& apComponent;
    bool& abCountComponents;
    unsigned int& uicount;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        TESBoundObject* form = arItem.pObject;
        TESObjectMISC* misc = (form && form->cFormType == TESObjectMISC::kFormType) ? form->As<TESObjectMISC>() : 0;
        if (misc)
        {
            BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apPairs = misc->pComponentDataA; // Q14: the misc item's component value array, kept for the bytes (the PDB lists no such local; read at its use instead, the target DIFFERs)
            unsigned int uiValue = BGSTypedFormValuePair::GetFormValue(apPairs, apComponent);
            unsigned int uiClamped = abCountComponents ? uiValue : (uiValue < 1 ? uiValue : 1);
            uicount += arItem.SumStackCounts() * uiClamped;
        }
        return BSContainer::Continue;
    }
};


// src: PDB 1.10.155 (class template over the kit's allocator and base: begin, end and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    void* QBuffer() { return TAllocator::QBuffer(); }
    const void* QBuffer() const { return TAllocator::QBuffer(); }

    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(QBuffer())[aiIndex]; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : &(*this)[0]); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : &(*this)[0] + size); }
};

// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_15f9e00c4028d9157d840fec7e58663e> > (functor)
// (src: PDB 1.10.155 0x14041b2f0): the one instance this unit defines; the shared map has no name for it, so it is
// written under its FUN_ name.
BSContainer::ForEachResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c(const BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>& arArray,
                                         const ComponentCountVisit& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArrayConstIterator<BGSInventoryItem> iter = arArray.begin(), iterEnd = arArray.end(); iter != iterEnd; ++iter)
    {
        eResult = functor(*iter);
        if (eResult != BSContainer::Continue) break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14041b3b0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_15f9e00c {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_15f9e00c(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_15f9e00c(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_15f9e00c

// @f4 0x14041b400  bscore/BSTArray.h:700
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_178f5321 {
class Item;

class ItemVisitor
{
public:
    uint32_t TESObjectREFR_lambda_178f5321_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_178f5321(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_178f5321(ItemVisitor* functor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = functor->TESObjectREFR_lambda_178f5321_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_178f5321

// @f4 0x14041b470  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1c5ee9a3 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_uint(Element* element, int flags);
extern int BGSInventoryList_CanUnequipObjectFunctor_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_uint(element, 0)) {
        return BGSInventoryList_CanUnequipObjectFunctor_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1c5ee9a3(ElementList* list, void** functor) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, functor);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1c5ee9a3

// @f4 0x14041b500  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_1c5ee9a3 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_1c5ee9a3(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1c5ee9a3(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1c5ee9a3 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_1c5ee9a3(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1c5ee9a3(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_1c5ee9a3

// @f4 0x14041b550  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f41b6ff {
struct Inner;

struct Form
{
    char pad00[0x1a];
    uint8_t formType;                 // 0x1a
    char pad1b[0x2a8 - 0x1b];
    uint32_t flags;                   // 0x2a8
    char pad2ac[0x2e0 - 0x2ac];
    Inner* inner;           // 0x2e0

    bool IsFlagged() const { return (flags >> 19) & 1; }
};

struct Args
{
    void* a;                          // 0x00
    void* b;                          // 0x08
};

void BGSMod_Attachment_Mod_Queue_BGSMod_Object(Inner* inner, void* a, void* b, uint32_t c);

struct Entry
{
    Form* form;             // 0x00
    void* extra;                      // 0x08
};

struct Holder
{
    Entry* data;            // 0x00
    char pad08[8];
    uint32_t size;                    // 0x10

    Entry* begin() const { return size == 0 ? 0 : data; }
    Entry* end() const { return size == 0 ? 0 : data + size; }

    int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f41b6ff(Args* args);
};

int Holder::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f41b6ff(Args* functor)
{
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
    {
        Form* form = it->form;
        if (form->formType == 0x2b && form->IsFlagged() && form->inner)
            BGSMod_Attachment_Mod_Queue_BGSMod_Object(form->inner, functor->a, functor->b, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f41b6ff

// @f4 0x14041b5d0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_1f41b6ff {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_1f41b6ff(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f41b6ff(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f41b6ff on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_1f41b6ff(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f41b6ff(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_1f41b6ff

// @f4 0x14041b620  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_30569f16 {
struct Element
{
    unsigned char unknown000[0x10];
};

struct ElementArray
{
    Element* begin;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BGSInventoryItem_Unequip_CompletelyRemoveWornFunctor(Element* element, const void* source);

uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_30569f16(const ElementArray* array, const void* const& functor)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
        BGSInventoryItem_Unequip_CompletelyRemoveWornFunctor(element, functor);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_30569f16

// @f4 0x14041b810  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_3fa7211a {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_3fa7211a(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_3fa7211a(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_3fa7211a

// @f4 0x14041b860  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_413693db {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_3884ac29_lambda_f047127a(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_413693db(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_3884ac29_lambda_f047127a(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_413693db

// @f4 0x14041b8e0  shared/extradata/ExtraInitActions.h:77
namespace ns_InitActionI_ForEach_lambda_4ddae766 {
struct InitActionI {
    InitActionI* next;
    uint8_t unk08[8];
};

extern "C" void InitActionI_ForEach_lambda_4ddae766(InitActionI* self, void* arFunc)
{
    if (self == nullptr) {
        return;
    }
    do {
        void** vtable = *reinterpret_cast<void***>(self);
        void* a = *reinterpret_cast<void**>(arFunc);
        typedef void (*Fn)(InitActionI*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[2]);
        fn(self, a);
        InitActionI* nxt = reinterpret_cast<InitActionI*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8));
        self = nxt;
    } while (self != nullptr);
}
}   // namespace ns_InitActionI_ForEach_lambda_4ddae766

// @f4 0x14041b930  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865 {
class TESBoundObject;

// One stack of an inventory item.  src: modding community (BGSInventoryItem::Stack layout)
struct Stack {
    enum { EquipStateMask = 7 };

    bool IsEquipped() const { return (flags & EquipStateMask) != 0; }

    uint64_t unk00;
    uint64_t unk08;
    Stack* nextStack;
    uint64_t unk18;
    uint32_t uiCount;
    uint32_t flags;
};

// An object in an inventory with its stacks.  src: modding community
struct BGSInventoryItem {
    bool BGSInventoryItem_IsEquipped_uint(uint32_t unk) const;

    TESBoundObject* object;
    Stack* stackData;
};

// What the search looks for and what it has found so far.
struct FindEquippedObjFunctor {
    TESBoundObject* object;
    int32_t uiFoundStack;
    int32_t uiCurrentStack;
};

// Finds the first equipped stack of the searched object and stops the walk at that object.
struct FindEquippedStack {
    uint32_t operator()(const BGSInventoryItem& item) const
    {
        if (!item.BGSInventoryItem_IsEquipped_uint(0)) {
            return 1;
        }
        FindEquippedObjFunctor& state = *search;
        uint32_t result = 1;
        if (item.object == state.object) {
            Stack* stack = item.stackData;
            do {
                if (!stack) {
                    break;
                }
                if (stack->IsEquipped()) {
                    state.uiFoundStack = state.uiCurrentStack;
                } else {
                    ++state.uiCurrentStack;
                }
                stack = stack->nextStack;
            } while (state.uiFoundStack == -1);
            result = 0;
        }
        return result;
    }

    FindEquippedObjFunctor* search;
};

// The items of an inventory, laid out as the engine's dynamic array.
struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BGSInventoryItem* begin() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
    BGSInventoryItem* end() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }

    uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865(FindEquippedStack& functor);
};

// Calls the functor for each item until it answers something other than 1 (go on); returns the last answer.
uint32_t InventoryItemArray::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865(FindEquippedStack& functor)
{
    uint32_t result = 1;
    BGSInventoryItem* item = begin();
    BGSInventoryItem* last = end();
    for (; item != last; ++item) {
        result = functor(*item);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865

// @f4 0x14041b9f0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_4f497865 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_4f497865(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_4f497865(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_4f497865

// @f4 0x14041ba40  bscore/BSTArray.h:700
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_6ec201c2 {
struct Item;
struct Context;

uint32_t TESObjectREFR_lambda_6ec201c2_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_6ec201c2(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = TESObjectREFR_lambda_6ec201c2_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_6ec201c2

// @f4 0x14041bb20  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8 {

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BGSInventoryItem
{
    TESObject* pObject;         // 0x00
    void* spStackData;          // 0x08
    uint32_t SumStackCounts() const throw();
};

bool TESContainer_IsGold(const TESObject* apObject) throw();     // TESContainer::IsGold

struct GoldCountFunctor
{
    uint32_t* pCount;
    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (TESContainer_IsGold(item.pObject))
        {
            *pCount = item.SumStackCounts();
            result = BSContainer::kStop;
        }
        return result;
    }
};

struct ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    const BGSInventoryItem* begin() const { return size == 0 ? 0 : (const BGSInventoryItem*)data; }
    const BGSInventoryItem* end() const { return size == 0 ? 0 : (const BGSInventoryItem*)data + size; }

    BSContainer::ForEachResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8(const GoldCountFunctor& functor) const;
};

BSContainer::ForEachResult ItemArray::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8(const GoldCountFunctor& functor) const
{
    const BGSInventoryItem* it = begin();
    const BGSInventoryItem* last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8

// @f4 0x14041bbc0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_81a942c8 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_81a942c8(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_81a942c8(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_81a942c8

// @f4 0x14041bd40  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_8c8cb381 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_8c8cb381(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8c8cb381(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8c8cb381 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_8c8cb381(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8c8cb381(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_8c8cb381

// @f4 0x14041bd90  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_a4994c7e {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESBoundObject;
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRHS) const { return pEntry != arRHS.pEntry; }
    private:
        const T* pEntry;
    };

    const_iterator begin() const { return const_iterator(!size ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(!size ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    // bit 5 of the in-game form flags (name guessed: the keyword is skipped without it)
    bool QInGameFlag5() const { return (usInGameFormFlags >> 5) & 1; }

    TESFileArray* pSourceFiles;          // 08
    uint32_t uiFormFlags;        // 10
    uint32_t uiFormID;           // 14
    uint16_t usInGameFormFlags;  // 18
    uint8_t ucFormType;          // 1A
};

class BGSKeyword : public TESForm {
};

class ExtraDataList {
public:
    bool QAttractionKeywordIgnored(const BGSKeyword* apKeyword) const;
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};





class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};




class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    TESObjectCELL* pParentCell;                  // B8
    OBJ_REFR kData;                              // C0
    LOADED_REF_DATA* pLoadedData;                // F0
    BGSInventoryList* pInventoryList;            // F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // 100
};

// The closure of the lambda in TESObjectREFR.cpp that looks for the first keyword the extra source
// does not ignore and the keyword source has.
struct KeywordFinder {
    TESObjectREFR& rExtraSource;
    TESObjectREFR& rKeywordSource;
    const BGSKeyword*& rpFoundKeyword;

    BSContainer::ForEachResult operator()(const BGSKeyword* apKeyword) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apKeyword && apKeyword->QInGameFlag5()) {
            if (!rExtraSource.spExtraList->QAttractionKeywordIgnored(apKeyword)) {
                if (rKeywordSource.HasKeyword(apKeyword, 0)) {
                    eResult = BSContainer::kStop;
                    rpFoundKeyword = apKeyword;
                }
            }
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x14041bd90
template <>
template <>
BSContainer::ForEachResult BSTArray<const BGSKeyword*, BSScrapArrayAllocator>::ForEach<KeywordFinder>(const KeywordFinder& functor) const {
    const_iterator item = begin();
    const_iterator last = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; item != last; ++item) {
        eResult = functor(*item);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_a4994c7e

// @f4 0x14041be80  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_e4761c29 {
struct FormResolver;

struct FormEntry
{
    Form* form;
    uintptr_t value;
};

void* ExtraLinkedRef_GetReferenceFromData(FormResolver* resolver, FormEntry* entry, bool resolve);

struct FormMatch
{
    bool* matched;
    Form* const* target;

    void Apply(const FormEntry& entry)
    {
        *matched = entry.form == *target;
    }
};

struct FormVisitor
{
    FormMatch* match;
    FormResolver* resolver;
    const bool* resolve;

    uint32_t Visit(FormEntry& entry)
    {
        ExtraLinkedRef_GetReferenceFromData(resolver, &entry, *resolve);
        FormMatch* predicate = match;
        predicate->Apply(entry);
        return *predicate->matched ? 1u : 0u;
    }
};

struct FormArray
{
    uint32_t capacityAndFlags;
    union
    {
        FormEntry inlineEntry;
        FormEntry* allocatedEntries;
    };
    uint32_t count;

    FormEntry* IteratorAt(uint32_t index)
    {
        if (!count)
            return 0;
        FormEntry* entries = capacityAndFlags & 0x80000000u ? &inlineEntry : allocatedEntries;
        return entries + index;
    }

    uint32_t BSTArray_ForEach_lambda_e4761c29(FormVisitor& visitor);
};

uint32_t FormArray::BSTArray_ForEach_lambda_e4761c29(FormVisitor& functor)
{
    FormEntry* entry = IteratorAt(0);
    FormEntry* end = IteratorAt(count);
    uint32_t status = 1;
    for (; entry != end; ++entry)
    {
        status = functor.Visit(*entry);
        if (status != 1)
            break;
    }
    return status;
}
}   // namespace ns_BSTArray_ForEach_lambda_e4761c29

// @f4 0x14041bf50  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t TESObjectREFR_lambda_a7805508_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = TESObjectREFR_lambda_a7805508_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508

// @f4 0x14041bfc0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_a7805508 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_a7805508(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_a7805508(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_a7805508

// @f4 0x14041c010  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aa46ac5a {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESBoundObject : public TESForm {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

class BGSInventoryItem {
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* entry) : pEntry(entry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
    private:
        const T* pEntry;
    };

    const_iterator begin() const {
        if (!size) return const_iterator(0);
        return const_iterator(static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        if (!size) return const_iterator(0);
        return const_iterator(static_cast<const T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

typedef BSTArray<unsigned int, BSScrapArrayAllocator> StackIndices;

// Capture names inferred from the stack visitor's keyword and inventory value checks.
struct lambda_aac15f3f0eb51315cf55832b00da3185 {
    const BGSInventoryItem& item;
    const BGSKeyword*& excludedKeyword;
    BGSKeywordForm*& keywordForm;
    const BGSInventoryItem*& bestItem;
    int& bestValue;
    StackIndices& indices;
    unsigned int& stackIndex;
};

BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_aac15f3f(const BGSInventoryItem* item,
    const lambda_aac15f3f0eb51315cf55832b00da3185& functor);

struct lambda_aa46ac5a19399fc874b078246864fa45 {
    const BGSKeyword*& excludedKeyword;
    const BGSInventoryItem*& bestItem;
    int& bestValue;
    StackIndices& indices;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const {
        unsigned int stackIndex = 0;
        BGSKeywordForm* keywordForm = BGSKeywordForm::GetFormAsKeywordForm(item.pObject);
        lambda_aac15f3f0eb51315cf55832b00da3185 visit = {
            item, excludedKeyword, keywordForm, bestItem, bestValue, indices, stackIndex
        };
        BGSInventoryItem_ForEachStack_lambda_aac15f3f(&item, visit);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x14041c010
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor) const {
    const_iterator item = begin();
    const_iterator last = end();
    for (; item != last; ++item) {
        if (functor(*item) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult
BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(const lambda_aa46ac5a19399fc874b078246864fa45&) const;
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aa46ac5a

// @f4 0x14041c0d0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_aa46ac5a {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_aa46ac5a(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aa46ac5a(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aa46ac5a on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_aa46ac5a(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aa46ac5a(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_aa46ac5a

// @f4 0x14041c120  bscore/BSTArray.h:700
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}


template <class T>
class BSTSmartPointer {
public:
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        BSTSmartPointer<ExtraDataList> spExtra;   // 18
    };
    const Stack* GetStackAt(uint32_t auiIndex) const;
};


class BSScrapArrayAllocator {
public:
    ScrapHeap* pHeap;        // 00
    void* pBuffer;           // 08
    uint32_t uiBufferSize;   // 10
};

// The functor of the stack search: flags whether the stack at an index differs from the reference stack.
struct FindDifferentStackFunctor {
    BSContainer::ForEachResult operator()(const uint32_t& auiIndex) const {
        const BGSInventoryItem::Stack* pStack = pItem->GetStackAt(auiIndex);
        *pbDifferent = pStack && !pReference->spExtra->CompareListForUI(*pStack->spExtra);
        return *pbDifferent ? BSContainer::kContinue : BSContainer::kStop;
    }
    const BGSInventoryItem* pItem;             // 00
    bool* pbDifferent;                         // 08
    const BGSInventoryItem::Stack* pReference; // 10
};

class ScrapIndexArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    class iterator {
    public:
        explicit iterator(uint32_t* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        uint32_t& operator*() const { return *pItem; }
        uint32_t* pItem;
    };
    iterator begin() const { return iterator(size == 0 ? 0 : static_cast<uint32_t*>(pBuffer)); }
    iterator end() const { return iterator(size == 0 ? 0 : static_cast<uint32_t*>(pBuffer) + size); }

    BSContainer::ForEachResult BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45(const FindDifferentStackFunctor& arFunctor) const;
};

BSContainer::ForEachResult ScrapIndexArray::BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45(const FindDifferentStackFunctor& functor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45

// @f4 0x14041c1e0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c68653e8 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};


// The lambda in TESObjectREFR.cpp that adds up the value of the inventory.
class lambda_c68653e89c518e8054d2831584be46f5
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        riValue += arItem.GetInventoryValue(true);
        return BSContainer::Continue;
    }

    int& riValue;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x14041c1e0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<lambda_c68653e89c518e8054d2831584be46f5>(const lambda_c68653e89c518e8054d2831584be46f5& functor) const;
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c68653e8

// @f4 0x14041c260  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_c68653e8 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_c68653e8(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c68653e8(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c68653e8 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_c68653e8(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c68653e8(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_c68653e8

// @f4 0x14041c3a0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038 {
struct Node
{
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Element
{
    Node* object;
    uint64_t unk08;
};

struct TESObjectREFR
{
    uint8_t unk00[0xf8];
    uint64_t pInventoryList;
};

struct Context
{
    TESObjectREFR* settings;
    int32_t* total;
};

struct Object
{
    Element* data;
    uint8_t unk08[8];
    uint32_t count;
};

int BGSInventoryItem_SumStackCounts(Element* element);

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038(Object* array, Context* functor)
{
    Element* end = 0;
    Element* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (Element* element = begin; element != end; ++element)
    {
        if (functor->settings->pInventoryList != 0 || element->object->type != 0x38)
            *functor->total += BGSInventoryItem_SumStackCounts(element);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038

// @f4 0x14041c430  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_dbe25038 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_dbe25038(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_dbe25038(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_dbe25038

// @f4 0x14041c480  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e2729010 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_uint(Element* element, int flags);
extern int FindEquippedObjectFunctor_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_uint(element, 0)) {
        return FindEquippedObjectFunctor_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e2729010(ElementList* list, void** functor) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, functor);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e2729010

// @f4 0x14041c510  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_e2729010 {

struct RegistryArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;
    void* allocator;
};

struct BGSInventoryList
{
    RegistryArray mLock;
    RegistryArray pPendingRegistersA;
    void* context;
    void* owner;
    uint64_t generation;
    RegistryArray DataA;
    ReadWriteLock recordsLock;
    void ForEach(Visitor* visitor);
};


void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e2729010(RegistryArray* records, Visitor* visitor);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* readLock)
    {
        lock = readLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void BGSInventoryList::ForEach(Visitor* arFunctor)
{
    ReadScope scope;
    scope.Enter(&recordsLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e2729010(&DataA, arFunctor);
    scope.Leave();
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_e2729010

// @f4 0x14041c560  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4ebf25c {
struct Object
{
    uint8_t unk00[0x1a];
    uint8_t kind;
    uint8_t unk1b[0x28d];
    uint32_t flags;
    uint8_t unk2ac[0x34];
    void* target;
};

struct Object2
{
    Object* object;
    uint64_t unk08;
};

struct EntryArray
{
    Object2* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct Context
{
    void* unk00;
    void** unk08;
};

void TESObjectREFR_AttachEmbeddedWeapon(void* first, Object* object, void* third);

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4ebf25c(EntryArray* array, Context* functor)
{
    Object2* end = 0;
    Object2* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (Object2* entry = begin; entry != end; ++entry)
    {
        Object* object = entry->object;
        if (object->kind == 0x2b &&
            ((uint8_t)(object->flags >> 0x13) & 1) != 0 &&
            object->target != 0)
        {
            TESObjectREFR_AttachEmbeddedWeapon(functor->unk00, object, *functor->unk08);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4ebf25c

// @f4 0x14041c5e0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_e4ebf25c {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_e4ebf25c(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4ebf25c(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4ebf25c on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_e4ebf25c(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4ebf25c(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_e4ebf25c

// @f4 0x14041c630  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e6747353 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t TESObjectREFR_lambda_e6747353_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e6747353(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = TESObjectREFR_lambda_e6747353_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e6747353

// @f4 0x14041c6a0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_e6747353 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_e6747353(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e6747353(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e6747353 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_e6747353(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e6747353(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_e6747353

// @f4 0x14041c6f0  bscore/BSTArray.h:688
struct Elem88 {  // src: reasoned
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

int32_t AddCalcedObjectToInventoryFunctor_operator_call(void* visitor, const Elem88* elem);

struct ElemArray {  // src: reasoned
    uint64_t unk00;
    Elem88* data;
    uint32_t capacity;
    uint32_t unk14;
    uint32_t count;

    int32_t BSTArray_ForEach_CALCED_OBJECT(void* visitor) const;  // src: reasoned
};

int32_t ElemArray::BSTArray_ForEach_CALCED_OBJECT(void* visitor) const {
    const Elem88* last = nullptr;
    const Elem88* it = nullptr;
    if (count != 0) {
        it = data;
        last = it + count;
    }
    int32_t res = 1;
    for (; it != last; ++it) {
        res = AddCalcedObjectToInventoryFunctor_operator_call(visitor, it);
        if (res != 1) {
            break;
        }
    }
    return res;
}

// @f4 0x14041c760  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_AddOutfitFunctor {
struct Item;
struct Context;

uint32_t TESObjectREFR_AddOutfitFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_AddOutfitFunctor(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = TESObjectREFR_AddOutfitFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_AddOutfitFunctor

// @f4 0x14041c7d0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_CollectUsedUniqueIDsVisitor {
// One 0x10-byte element of the array.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x10];
};

// The array: the data pointer at +0x00 and the count at +0x10.
// src: reasoned name
struct ElementArray {
    Element* m_pData;      // +0x00
    uint8_t m_pad08[0x08]; // +0x08
    uint32_t m_uiCount;    // +0x10
};

// Applies the visitor to one element.  src: reasoned name
extern "C" void BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(Element* pElement, void* pArg);

// Visits every element and returns true.  src: reasoned name
int32_t BSTArray_ForEach_CollectUsedUniqueIDsVisitor(ElementArray* pArray, void* functor)
{
    Element* pEnd = NULL;
    Element* pBegin = NULL;

    if (pArray->m_uiCount != 0)
        pBegin = pArray->m_pData;
    if (pArray->m_uiCount != 0)
        pEnd = pArray->m_pData + pArray->m_uiCount;

    for (Element* p = pBegin; p != pEnd; ++p)
        BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(p, functor);

    return true;
}
}   // namespace ns_BSTArray_ForEach_CollectUsedUniqueIDsVisitor

// @f4 0x14041c8c0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_CopyToListFunctor {
// One entry of the list.
struct Entry {
    uint64_t storage[2];
};

struct Collector;
bool BGSInventoryItem_IsEquipped_uint(Entry* entry, uint32_t flags);
void BGSInventoryList_AddItem_BGSInventoryItem(Collector* collector, Entry* entry);

// What decides which entries are collected, and where they go.
struct CopyToListFunctor {
    bool bWornItems;
    Collector* rTargetCopy;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    Entry* begin()
    {
        Entry* result = 0;
        if (size) {
            result = static_cast<Entry*>(data);
        }
        return result;
    }
    Entry* end()
    {
        Entry* result = 0;
        if (size) {
            result = static_cast<Entry*>(data) + size;
        }
        return result;
    }

    uint32_t BSTArray_ForEach_CopyToListFunctor(CopyToListFunctor* request);
};

// Gives the collector every entry, or only those BGSInventoryItem_IsEquipped_uint rejects when not all are asked for.
uint32_t EntryArray::BSTArray_ForEach_CopyToListFunctor(CopyToListFunctor* functor)
{
    Entry* entry = begin();
    Entry* last = end();
    for (; entry != last; ++entry) {
        if (functor->bWornItems || !BGSInventoryItem_IsEquipped_uint(entry, 0)) {
            BGSInventoryList_AddItem_BGSInventoryItem(functor->rTargetCopy, entry);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_CopyToListFunctor

// @f4 0x14041c930  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_CopyToListFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_CopyToListFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_CopyToListFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_CopyToListFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_CopyToListFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_CopyToListFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_CopyToListFunctor

// @f4 0x14041c980  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_CountInventoryFunctor {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};


// src: PC_PDB_2019 (TESForm: form type at 0x1a)
class TESFormLayout
{
public:
    char cData[0x1a];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, extra data at 0x18, count at 0x20, flags at 0x24)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
        unsigned short usFlags;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Counts the items of an inventory (only playable or only equipped ones if asked).  src: PC_PDB_2019 (CountInventoryFunctor, 16 bytes)
class CountInventoryFunctor
{
public:
    bool IsPlayable(TESBoundObject* apObject, const TBO_InstanceData* apInstanceData);

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
    {
        if ((!bOnlyCountPlayable || IsPlayable(pObject, arStack.spExtra->GetInstanceData())) && (!bOnlyCountEquipped || (arStack.usFlags & 7)))
            uiCount += arStack.iCount < 1 ? 1 : arStack.iCount;
        return BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        if (reinterpret_cast<const TESFormLayout*>(arItem.pObject)->cFormType != 0x38)
        {
            pObject = arItem.pObject;
            arItem.ForEachStack(*this);
            pObject = 0;
        }
        return BSContainer::Continue;
    }

    TESBoundObject* pObject;
    unsigned int uiCount;
    bool bOnlyCountPlayable;
    bool bOnlyCountEquipped;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x14041c980
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<CountInventoryFunctor>(CountInventoryFunctor& functor) const;
}   // namespace ns_BSTArray_ForEach_CountInventoryFunctor

// @f4 0x14041ca50  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_CountInventoryFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_CountInventoryFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_CountInventoryFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_CountInventoryFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_CountInventoryFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_CountInventoryFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_CountInventoryFunctor

// @f4 0x14041caa0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_FindFormIDFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t formID;  // src: modding community (TESForm, +0x14)
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<FindFormIDFunctor>  // src: modding community (Buffout 4 PDB)
    void ForEachExtraList(struct FindFormIDFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds an item by form id, in the items or in their extra data.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct FindFormIDFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if (item.object->formID == formID) {
            found = true;
        } else if (!objectsOnly) {
            item.ForEachExtraList(*this);
        }
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint32_t formID;
    bool objectsOnly;  // src: reasoned (+0x4)
    bool found;        // src: reasoned (+0x5)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindFormIDFunctor>(FindFormIDFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_FindFormIDFunctor

// @f4 0x14041cb40  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_FindFormIDFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_FindFormIDFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_FindFormIDFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_FindFormIDFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_FindFormIDFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_FindFormIDFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_FindFormIDFunctor

// @f4 0x14041cb90  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_FindLeveledItemObjectFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

class TESBoundObject;

// src: PC_PDB_2019 (class and member names).  Reasoned layout of a stack.
class BGSInventoryItem {
public:
    class Stack {
    public:
        enum {
            kFlag_EquippedMask = 7
        };

        bool IsEquippedInSlot(unsigned int auiSlot) const { return (usFlags & (1 << auiSlot)) != 0; }

        uint8_t unk00[0x10];
        Stack* pNextStack;
        ExtraDataList* pExtra;
        unsigned int uiCount;
        uint16_t usFlags;
    };

    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};


class TESObjectREFR {
public:
    // src: PC_PDB_2019 (class and field names)
    class FindLeveledItemObjectFunctor {
    public:
        BSContainer::ForEachResult VisitStack(const BGSInventoryItem::Stack& arStack)
        {
            if (arStack.pExtra->GetExtraLevelItemFormID() == iLevItemFormID) {
                pFoundObj = pCurrentItem->pObject;
                uiCount = arStack.uiCount;
                return BSContainer::Stop;
            }
            ++uiStackID;
            pFoundObj = nullptr;
            uiCount = 0;
            return BSContainer::Continue;
        }

        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
        {
            pCurrentItem = &arItem;
            uiStackID = 0;
            BSContainer::ForEachResult eStackResult = BSContainer::Continue;
            BGSInventoryItem::Stack* pStack = arItem.pStackData;
            while (eStackResult == BSContainer::Continue) {
                if (!pStack) {
                    break;
                }
                eStackResult = VisitStack(*pStack);
                pStack = pStack->pNextStack;
            }
            return pFoundObj ? BSContainer::Stop : BSContainer::Continue;
        }

        unsigned int iLevItemFormID;
        TESBoundObject* pFoundObj;
        const BGSInventoryItem* pCurrentItem;
        unsigned int uiStackID;
        unsigned int uiCount;
    };
};

// src: PC_PDB_2019 0x14041cb90
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(TESObjectREFR::FindLeveledItemObjectFunctor&) const;
}   // namespace ns_BSTArray_ForEach_FindLeveledItemObjectFunctor

// @f4 0x14041cc60  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_TESObjectREFR_FindLeveledItemObjectFunctor {
void BSReadWriteLock_LockForRead(void* lock) throw();
void BSReadWriteLock_UnlockRead(void* lock) throw();
void BSTArray_ForEach_FindLeveledItemObjectFunctor(void* sub, void* arg) throw();

struct AutoLock {  // src: reasoned
    void* lock;

    explicit AutoLock(void* l) throw() : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }

    ~AutoLock() throw() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct BGSInventoryList {  // src: reasoned
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t DataA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t RWLock;

    void BGSInventoryList_ForEach_TESObjectREFR_FindLeveledItemObjectFunctor(void* arg);  // src: reasoned
};

void BGSInventoryList::BGSInventoryList_ForEach_TESObjectREFR_FindLeveledItemObjectFunctor(void* arFunctor) {
    AutoLock guard(&RWLock);
    BSTArray_ForEach_FindLeveledItemObjectFunctor(&DataA_pBuffer, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_TESObjectREFR_FindLeveledItemObjectFunctor

// @f4 0x14041ccb0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_FindOutfitFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<FindOutfitFunctor>  // src: modding community (Buffout 4 PDB)
    void ForEachExtraList(struct FindOutfitFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds an outfit item in the extra data of the items (of one object when one is given).  src: modding community
// (Buffout 4 PDB, name); layout src: reasoned
struct FindOutfitFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if (!object || object == item.object) {
            item.ForEachExtraList(*this);
        }
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint8_t pad00[0x8];
    TESForm* object;  // src: reasoned (+0x8)
    bool found;       // src: reasoned (+0x10)
};


// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindOutfitFunctor>(FindOutfitFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_FindOutfitFunctor

// @f4 0x14041cd40  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_FindOutfitFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_FindOutfitFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_FindOutfitFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_FindOutfitFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_FindOutfitFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_FindOutfitFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_FindOutfitFunctor

// @f4 0x14041cd90  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_FindRefFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};


// A reference.  src: RTTI
class TESObjectREFR {
public:
    struct FindRefFunctor;

    uint8_t pad000[0xe0];
    TESForm* baseObject;  // src: modding community (TESObjectREFR, +0xe0)
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<TESObjectREFR::FindRefFunctor>  // src: modding community (Buffout 4 PDB)
    void ForEachExtraList(TESObjectREFR::FindRefFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds the inventory item of a reference's base object, and looks in its extra data.  src: modding community (Buffout
// 4 PDB, name); layout src: reasoned
struct TESObjectREFR::FindRefFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (item.object == ref->baseObject) {
            item.ForEachExtraList(*this);
            result = BSContainer::kStop;
        }
        return result;
    }

    TESObjectREFR* ref;
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<TESObjectREFR::FindRefFunctor>(TESObjectREFR::FindRefFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_FindRefFunctor

// @f4 0x14041ce30  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_TESObjectREFR_FindRefFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_TESObjectREFR_FindRefFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_FindRefFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_FindRefFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_TESObjectREFR_FindRefFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_FindRefFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_TESObjectREFR_FindRefFunctor

// @f4 0x14041ce80  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_FindTextDataFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<FindTextDataFunctor>  // src: modding community (Buffout 4 PDB)
    void ForEachExtraList(struct FindTextDataFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds the text data of an item in its extra data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct FindTextDataFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        item.ForEachExtraList(*this);
        return result;
    }

    uint8_t pad00[0x10];
    BSContainer::ForEachResult result;  // src: reasoned (+0x10)
};


// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindTextDataFunctor>(FindTextDataFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_FindTextDataFunctor

// @f4 0x14041cf00  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_FindTextDataFunctor {
struct InventoryStackVisitor;

struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase size;
};

struct InventoryEventSource
{
    BSSpinLock sinkLock;
    HeapArray sinks;
    HeapArray pendingRegistrations;
    HeapArray pendingRemovals;
    uint8_t notifying;
};


struct BGSInventoryList
{
    InventoryEventSource mLock;
    HeapArray DataA;
    float fCachedWeight;
    uint32_t hOwner;
    ReadWriteLock lock;

    void BGSInventoryList_ForEach_FindTextDataFunctor(InventoryStackVisitor* visitor);
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);
uint32_t BSTArray_ForEach_FindTextDataFunctor(HeapArray* items, InventoryStackVisitor* visitor);

struct InventoryReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock& inventoryLock)
    {
        lock = &inventoryLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

static_assert(offsetof(BGSInventoryList, DataA) == 0x58, "inventory items offset");
static_assert(offsetof(BGSInventoryList, lock) == 0x78, "inventory lock offset");

void BGSInventoryList::BGSInventoryList_ForEach_FindTextDataFunctor(InventoryStackVisitor* arFunctor)
{
    InventoryReadScope scope;
    scope.Enter(lock);
    BSTArray_ForEach_FindTextDataFunctor(&DataA, arFunctor);
    scope.Leave();
}
}   // namespace ns_BGSInventoryList_ForEach_FindTextDataFunctor

// @f4 0x14041cf50  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_GetBestAmmoFunctor {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t InventoryScoringFunctor_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_GetBestAmmoFunctor(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = InventoryScoringFunctor_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetBestAmmoFunctor

// @f4 0x14041cfc0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_GetBestAmmoFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetBestAmmoFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetBestAmmoFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetBestAmmoFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_GetBestAmmoFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetBestAmmoFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_GetBestAmmoFunctor

// @f4 0x14041d010  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_GetBestArmorFunctor {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t InventoryScoringFunctor_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_GetBestArmorFunctor(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = InventoryScoringFunctor_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetBestArmorFunctor

// @f4 0x14041d080  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_GetBestArmorFunctor {
struct DispatchVisitor;

struct DispatchEntry;
struct DispatchEntries
{
    DispatchEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
};

struct DispatchList
{
    DispatchEntries storage;
    uint32_t count;
};

struct BSReadWriteLock
{
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

struct BGSInventoryList
{
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    DispatchList DataA;
    uint64_t unknown70;
    BSReadWriteLock RWLock;
    void ForEach(DispatchVisitor* visitor);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
int BSTArray_ForEach_GetBestArmorFunctor(DispatchList* list, DispatchVisitor* visitor);

struct ReadGuard
{
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void BGSInventoryList::ForEach(DispatchVisitor* arFunctor)
{
    ReadGuard guard;
    guard.Enter(&RWLock);
    BSTArray_ForEach_GetBestArmorFunctor(&DataA, arFunctor);
    guard.Leave();
}
}   // namespace ns_BGSInventoryList_ForEach_GetBestArmorFunctor

// @f4 0x14041d0d0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_GetBestLightFunctor {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}  // namespace BSContainer

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0)
        {
            p = static_cast<T*>(data);
        }
        return p;
    }
    T* end() const
    {
        T* p = nullptr;
        if (size != 0)
        {
            p = static_cast<T*>(data) + size;
        }
        return p;
    }
};

struct TESBoundObject;  // src: PDB 1.10.155


// src: PDB 1.10.155
struct GetBestLightFunctor
{
};

// InventoryScoringFunctor::operator()  // src: PDB 1.10.155
BSContainer::ForEachResult InventoryScoringFunctor_operator_call(GetBestLightFunctor* functor, const BGSInventoryItem* item);

// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<GetBestLightFunctor>  // src: PDB 1.10.155
BSContainer::ForEachResult BSTArray_ForEach_GetBestLightFunctor(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>* inventoryArray,
                                        GetBestLightFunctor* functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem* it = inventoryArray->begin(), *itEnd = inventoryArray->end(); it != itEnd; ++it)
    {
        result = InventoryScoringFunctor_operator_call(functor, it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetBestLightFunctor

// @f4 0x14041d140  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_GetBestLightFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetBestLightFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetBestLightFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetBestLightFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_GetBestLightFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetBestLightFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_GetBestLightFunctor

// @f4 0x14041d190  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_GetBestWeaponFunctor {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t InventoryScoringFunctor_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_GetBestWeaponFunctor(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = InventoryScoringFunctor_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetBestWeaponFunctor

// @f4 0x14041d200  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_GetBestWeaponFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetBestWeaponFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetBestWeaponFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetBestWeaponFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_GetBestWeaponFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetBestWeaponFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_GetBestWeaponFunctor

// @f4 0x14041d250  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_GetKeywordItemCountFunctor {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t GetKeywordItemCountFunctor_operator_call_TESObjectREFR(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_GetKeywordItemCountFunctor(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = GetKeywordItemCountFunctor_operator_call_TESObjectREFR(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetKeywordItemCountFunctor

// @f4 0x14041d2c0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_GetKeywordItemCountFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetKeywordItemCountFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetKeywordItemCountFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetKeywordItemCountFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_GetKeywordItemCountFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetKeywordItemCountFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_GetKeywordItemCountFunctor

// @f4 0x14041d310  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_GetWornMaskVisitor {
struct Form;
struct InventoryStack;

typedef uint32_t (*GetSlotMask)(const Form* form);

struct Form
{
    const GetSlotMask* virtualMethods;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t type;

    uint32_t GetFilledSlots() const
    {
        const size_t getFilledSlotsIndex = 0x47;
        return virtualMethods[getFilledSlotsIndex](this);
    }
};

struct InventoryItem
{
    Form* form;
    InventoryStack* stacks;
};

struct InventoryItems
{
    InventoryItem* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    InventoryItem* At(uint32_t index) const
    {
        InventoryItem* item = 0;
        if (count)
            item = entries + index;
        return item;
    }
};

bool BGSInventoryItem_IsEquipped_uint(const InventoryItem* item, uint32_t stackIndex);

uint32_t BSTArray_ForEach_GetWornMaskVisitor(const InventoryItems* inventory, uint32_t* functor)
{
    const uint8_t light = 0x22;
    const uint8_t weapon = 0x2B;
    const uint8_t ammo = 0x2C;

    InventoryItem* item = inventory->At(0);
    InventoryItem* end = inventory->At(inventory->count);
    for (; item != end; ++item)
    {
        if (!item->form || !BGSInventoryItem_IsEquipped_uint(item, 0))
            continue;

        Form* form = item->form;
        const uint32_t type = form->type;
        if (type != light && type - weapon > ammo - weapon)
            *functor |= form->GetFilledSlots();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_GetWornMaskVisitor

// @f4 0x14041d3a0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_GetWornMaskVisitor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetWornMaskVisitor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetWornMaskVisitor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetWornMaskVisitor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_GetWornMaskVisitor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetWornMaskVisitor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_GetWornMaskVisitor

// @f4 0x14041d3f0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_HandleOutfitItemsFunctor {
struct Element
{
    uint8_t unknown000[0x10];
};

class HandleOutfitItemsFunctor
{
public:
    virtual uint32_t unknown000(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_HandleOutfitItemsFunctor(HandleOutfitItemsFunctor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_HandleOutfitItemsFunctor(HandleOutfitItemsFunctor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->unknown000(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_HandleOutfitItemsFunctor

// @f4 0x14041d460  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_HasAliasedObjectFunctor {
struct Entry {
    void* a;
    void* b;
};

struct EntryArray {
    Entry* entries;
    uint32_t capacity;
    uint32_t pad;
    uint32_t count;
};

bool BGSInventoryItem_HasExtra(Entry* entry, uint32_t flag);

inline int VisitEntry(Entry* entry, bool* found) {
    int result = 1;
    if (BGSInventoryItem_HasExtra(entry, EXTRA_ALIAS_INSTANCE_ARRAY)) {
        *found = true;
        result = 0;
    }
    return result;
}

int BSTArray_ForEach_HasAliasedObjectFunctor(EntryArray* array, bool* functor) {
    Entry* it = array->count == 0 ? 0 : array->entries;
    Entry* end = array->count == 0 ? 0 : array->entries + array->count;
    int result = 1;
    for (; it != end; ++it) {
        result = VisitEntry(it, functor);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_HasAliasedObjectFunctor

// @f4 0x14041d500  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_HasAliasedObjectFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_HasAliasedObjectFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_HasAliasedObjectFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_HasAliasedObjectFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_HasAliasedObjectFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_HasAliasedObjectFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_HasAliasedObjectFunctor

// @f4 0x14041d550  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_HasQuestObjectFunctor {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

class TESBoundObject;

class BGSInventoryItem {
public:
    class Stack {
    public:
        uint8_t storage[0x10];
        Stack* nextStack;
        ExtraDataList* extra;
    };

    TESBoundObject* object;
    Stack* stackData;
};

class HasQuestObjectFunctor {
public:
    bool bFound;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        const BGSInventoryItem::Stack* stack = item.stackData;
        while (result == BSContainer::Continue && stack) {
            result = BSContainer::Continue;
            if (stack->extra->HasQuestObjectAlias()) {
                bFound = true;
                result = BSContainer::Stop;
            }
            stack = stack->nextStack;
        }
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }
};


template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    template<class F> BSContainer::ForEachResult ForEach(F& functor) const;
};

// src: PC_PDB_2019 0x14041d550
template<class T, class Allocator> template<class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(HasQuestObjectFunctor&) const;
}   // namespace ns_BSTArray_ForEach_HasQuestObjectFunctor

// @f4 0x14041d610  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_HasQuestObjectFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_HasQuestObjectFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_HasQuestObjectFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_HasQuestObjectFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_HasQuestObjectFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_HasQuestObjectFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_HasQuestObjectFunctor

// @f4 0x14041d660  bscore/BSTArray.h:688
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;  // src: modding community (TESForm, +0x1a)
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject : public TESForm {
};

// src: RTTI
class TESAmmo : public TESBoundObject {
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kARMO = 0x1d,
    kLIGH = 0x22,
    kWEAP = 0x2b,
    kAMMO = 0x2c
};

struct InitWornFunctor;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachStack<InitWornFunctor>  // src: modding community (Buffout 4 PDB)
    void ForEachStack(InitWornFunctor& functor);

    TESBoundObject* object;
    void* stacks;
};

// The parts an actor wears.  src: RTTI
class BipedAnim {
public:
    // BipedAnim::SetBipedAmmo  // src: modding community (Buffout 4 PDB)
    void SetBipedAmmo(TESAmmo* ammo);
};

// Sets up the worn items of an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct InitWornFunctor {
    // InitWornFunctor::ItemQualifies  // src: modding community (Buffout 4 PDB)
    bool ItemQualifies(BGSInventoryItem& item);

    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if (ItemQualifies(item)) {
            ammoSet = false;
            object = item.object;
            if (object) {
                switch (object->formType) {
                case kARMO:
                case kLIGH:
                case kWEAP:
                    formType = object->formType;
                    item.ForEachStack(*this);
                    break;
                case kAMMO:
                    (*biped)->SetBipedAmmo(static_cast<TESAmmo*>(object));
                    ammoSet = true;
                    break;
                }
            }
        }
        return BSContainer::kContinue;
    }

    uint8_t pad00[0x8];
    BipedAnim** biped;        // src: reasoned (+0x8)
    uint8_t pad10[0x4];
    uint32_t formType;        // src: reasoned (+0x14)
    TESBoundObject* object;   // src: reasoned (+0x18)
    uint8_t pad20[0x1];
    bool ammoSet;             // src: reasoned (+0x21)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<InitWornFunctor>(InitWornFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor

// @f4 0x14041d710  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_InitWornFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_InitWornFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_InitWornFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_InitWornFunctor

// @f4 0x14041d760  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_RemoveOutfitItemsFunctor {
struct Form;
struct InventoryStack;

struct InventoryItem
{
    Form* form;
    InventoryStack* stacks;
};

enum InventoryVisitResult : uint32_t
{
    ContinueTraversal = 1
};

struct RemoveOutfitItemsFunctor
{
    virtual ~RemoveOutfitItemsFunctor();
    virtual InventoryVisitResult Visit(const InventoryItem& item) = 0;
};

struct InventoryItems
{
    InventoryItem* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    const InventoryItem* At(uint32_t index) const
    {
        const InventoryItem* item = 0;
        if (count)
            item = entries + index;
        return item;
    }
};

InventoryVisitResult BSTArray_ForEach_RemoveOutfitItemsFunctor(const InventoryItems* inventory, RemoveOutfitItemsFunctor* functor)
{
    const InventoryItem* current = inventory->At(0);
    const InventoryItem* end = inventory->At(inventory->count);
    InventoryVisitResult result = ContinueTraversal;
    for (; current != end; ++current)
    {
        result = functor->Visit(*current);
        if (result != ContinueTraversal)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_RemoveOutfitItemsFunctor

// @f4 0x14041d7d0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_RemoveOutfitItemsFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_RemoveOutfitItemsFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_RemoveOutfitItemsFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_RemoveOutfitItemsFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_RemoveOutfitItemsFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_RemoveOutfitItemsFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_RemoveOutfitItemsFunctor

// @f4 0x14041da80  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_SetUnlockedBoneConstraintsEnabledFunctor {
struct InventoryVisitor;

struct BSAnimationGraphManager
{
    virtual ~BSAnimationGraphManager();
    long uiRefCount;
};

struct InventoryReference
{
    BSAnimationGraphManager* inventory;

    InventoryReference() : inventory(0) {}

    void Release()
    {
        BSAnimationGraphManager* value = inventory;
        if (value && _InterlockedDecrement(&value->uiRefCount) == 0)
        {
            delete value;
        }
    }
};

struct IAnimationGraphManagerHolder
{
    virtual ~IAnimationGraphManagerHolder();
    virtual void* GetOwner();
    virtual void* GetContext();
    virtual bool HasInventory();
    virtual bool GetInventory(InventoryReference& inventory);

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_SetUnlockedBoneConstraintsEnabledFunctor(InventoryVisitor* visitor);
};

void BSAnimationGraphManager_ForEachAnimationGraph_SetUnlockedBoneConstraintsEnabledFunctor(BSAnimationGraphManager* inventory, InventoryVisitor* visitor);

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_SetUnlockedBoneConstraintsEnabledFunctor(InventoryVisitor* arFunctor)
{
    InventoryReference spmanager;
    if (GetInventory(spmanager))
    {
        BSAnimationGraphManager_ForEachAnimationGraph_SetUnlockedBoneConstraintsEnabledFunctor(spmanager.inventory, arFunctor);
    }
    spmanager.Release();
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_SetUnlockedBoneConstraintsEnabledFunctor

// @f4 0x14041dad0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_3884ac29_lambda_f047127a {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_3884ac29_lambda_f047127a(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_3884ac29_lambda_f047127a(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_3884ac29_lambda_f047127a

// @f4 0x14041dba0  shared/misc/BipedAnim.h:189
namespace ns_BipedAnim_ForEachBipedObject_lambda_5e79b155 {
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> class BSTSmartPointer {
public:
    T* pPtr;
};
template <class TObject>
class NiPointer
{
public:
    NiPointer(TObject& object) : m_pObject(&object) { m_pObject = Acquire(object); }
    static TObject* Acquire(TObject& object)
    {
        object.IncRefCount();
        return &object;
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
private:
    TObject* m_pObject;
};


class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiNode;

class NiAVObject : public NiObjectNET
{
public:
    NiNode* GetParent() { return m_pkParent; }
    const NiNode* GetParent() const { return m_pkParent; }

    NiNode* m_pkParent;

};

class NiNode : public NiAVObject
{
};

class WeaponAnimationGraphManagerHolder;
class TESObjectARMA;
class BGSTextureSet;


namespace BSModelDB
{
    class HandleList;

    class HandleListHead
    {
    public:
        HandleList* pHead;
    };
}

struct BIPOBJECT
{
    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    BSModelDB::HandleListHead HandleList;
    BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spObjectGraphManager;
    NiPointer<ModelReferenceEffect> spHitEffect;
    bool bSkinned;
};

typedef NiPointer<NiAVObject> ParentBonePointer;

struct ObjectPage
{
    ParentBonePointer entries[32];
    ObjectPage* next;
};

struct ObjectIterator
{
    ParentBonePointer* position;
    ObjectPage* page;

};

struct ParentBoneArena
{
    class ScrapHeap* allocator;
    ObjectPage* firstPage;
    ObjectPage** tailLink;
    ObjectPage* lastPage;
    ObjectPage* freePages;
    ParentBonePointer* end;
    ParentBonePointer* begin;
    uint32_t size;

    ParentBonePointer* EndPosition() const
    {
        ParentBonePointer* position = end;
        if (lastPage && position >= lastPage->entries + 32 && lastPage->next)
            position = lastPage->next->entries;
        return position;
    }

};

void* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(ParentBoneArena* arena);

struct CullBoneHelperVisit {
    ParentBoneArena& parentBones;
};

class BipedAnim : public BSIntrusiveRefCounted {
public:
    void ForEachBipedObject(const CullBoneHelperVisit& visitor) const;
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hActorRef;
};

void BipedAnim::ForEachBipedObject(const CullBoneHelperVisit& visitor) const
{
    for (unsigned int i = 0; i < 44; ++i)
    {
        const BIPOBJECT& slot = object[i];
        if (slot.spPartClone.getPtr() && slot.spPartClone->GetParent())
        {
            NiAVObject* parent = slot.spPartClone->GetParent();
            parent->IncRefCount();
            ParentBoneArena& parents = visitor.parentBones;
            int foundIndex = -1;
            int index = 0;
            ObjectIterator front;
            ObjectIterator back;
            const ObjectIterator* first;
            if (parents.begin == parents.end)
            {
                back.position = parents.EndPosition();
                back.page = 0;
                first = &back;
            }
            else
            {
                ObjectPage* page = parents.firstPage;
                front.position = page ? parents.begin : 0;
                front.page = page;
                first = &front;
            }
            ParentBonePointer* position = first->position;
            ObjectPage* page = first->page;
            ParentBonePointer* limit = parents.EndPosition();
            while (position != limit)
            {
                if (position->getPtr() == parent)
                {
                    foundIndex = index;
                    break;
                }
                ParentBonePointer* pageEnd = page->entries + 32;
                ++position;
                ++index;
                if (position >= pageEnd)
                {
                    page = page->next;
                    if (page)
                        position = page->entries;
                }
            }
            if (foundIndex == -1)
            {
                void* storage = BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(&parents);
                if (storage)
                    new (storage) NiPointer<NiAVObject>(*parent);
            }
            parent->DecRefCount();
        }
    }
}
}   // namespace ns_BipedAnim_ForEachBipedObject_lambda_5e79b155

// @f4 0x14041dcf0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_c3ffef73 {
struct Condition;

struct NiNode {
    uint8_t conditionState[0x128];
    Condition** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};

struct ConditionVisit {
    bool* matched;
    const uint8_t* mode;
};

extern bool DoAttachedModsHavePhysicsRec(Condition* condition, uint8_t mode);

uint32_t NiNode_ForEachChild_lambda_c3ffef73(const NiNode* conditions, const ConditionVisit* aFunctor) {
    uint32_t index = 0;
    uint32_t status = 1;
    do {
        if (index >= conditions->m_kChildren_m_usSize)
            break;
        Condition* condition = conditions->m_kChildren_m_pBase[index];
        if (condition) {
            *aFunctor->matched = DoAttachedModsHavePhysicsRec(condition, *aFunctor->mode);
            status = *aFunctor->matched ? 0 : 1;
        }
        ++index;
    } while (status == 1);
    return status;
}
}   // namespace ns_NiNode_ForEachChild_lambda_c3ffef73

// @f4 0x14041dd70  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_a0a352cc {
// Walks a node's children, forwarding a matching body-part node to the task
// queue and refreshing the actor's AI process with the remaining node tree.
// src: PC_PDB_2019 0x14041dd70

class NiAVObject;
class NiNode;
class BGSBodyPartData;
class Actor;

extern void* FixedStrings_strLimbNodeName;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

class NiAVObject {
public:
    virtual void* FirstVirtual() = 0;
    virtual void* SecondVirtual() = 0;
    virtual void* ThirdVirtual() = 0;
    virtual void* FourthVirtual() = 0;
    virtual void* GetMatchingNode() = 0;

    void* m_unused;
    void* m_typeTag;
};

class NiNode {
public:
    char m_padding[0x128];
    NiAVObject** m_children;
    char m_padding2[2];
    uint16_t m_childCount;
};

class BGSBodyPartData {};

class Actor {
public:
    char m_padding[0x300];
    AIProcess* m_process;
};


void TaskQueueInterface_QueueNodeDetach(TaskQueueInterface* queue, NiAVObject* node);
BGSBodyPartData* Actor_GetBodyPartData(Actor* actor);
void AIProcess_StoreNodes(AIProcess* process, NiNode* node, BGSBodyPartData* parts);

struct Functor {
    Actor** m_actor;
    NiNode** m_node;
};

int NiNode_ForEachChild_lambda_a0a352cc(const NiNode* node, const Functor& aFunctor) {
    int result = 1;
    unsigned int i = 0;
    while (result == 1) {
        unsigned int count = node->m_childCount;
        if (i >= count)
            break;
        NiAVObject* child = node->m_children[i];
        if (child) {
            if (child->GetMatchingNode() && child->m_typeTag == FixedStrings_strLimbNodeName) {
                TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, child);
                Actor* actor = *aFunctor.m_actor;
                if (actor) {
                    AIProcess* process = actor->m_process;
                    if (process) {
                        AIProcess_StoreNodes(process, *aFunctor.m_node, Actor_GetBodyPartData(actor));
                    }
                }
                result = 0;
            } else {
                result = 1;
            }
        }
        ++i;
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_a0a352cc

// @f4 0x14041de40  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_cbf364f3 {
struct NiAVObject {
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void* IsGeometry() = 0;
};

struct Info {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t flags;
    uint8_t byteValue;
};

struct BigObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t flags108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    void* expected2e0;
};

struct NiNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    NiAVObject** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};

struct Context {
    uint8_t* value;
    BigObject** target;
    void* lookupContext;
    BigObject** flagTarget;
};

extern char BSConnectPoint_ChildOrigin_TagS;
extern void* TaskQueueInterface_pInstance;

Info* NiObjectNET_GetExtraData(NiAVObject* node, const char* name);
void* BGSObjectInstanceExtra_GetModFromID(uint32_t flags, const uint8_t* data, uint8_t value);
void* TESObjectREFR_GetHandle(void* context, uint64_t* out);
void TaskQueueInterface_QueueBiped3DDetach(void* manager, void* item, NiAVObject* node, bool flag);

int NiNode_ForEachChild_lambda_cbf364f3(NiNode* self, Context* aFunctor)
{
    int result = 1;
    uint32_t index = 0;
    for (; result == 1; ++index)
    {
        if (index >= self->m_kChildren_m_usSize)
            break;
        NiAVObject* node = self->m_kChildren_m_pBase[index];
        if (node == 0)
            continue;
        result = 1;
        if (node->IsGeometry() == 0)
            continue;
        Info* info = NiObjectNET_GetExtraData(node, &BSConnectPoint_ChildOrigin_TagS);
        if (info == 0)
            continue;
        uint32_t flags = info->flags;
        if (flags == 0)
            continue;
        uint8_t* valuePtr = aFunctor->value;
        uint8_t value = *valuePtr;
        if (value != 0xff && info->byteValue != value)
            continue;
        void* found = BGSObjectInstanceExtra_GetModFromID(flags, valuePtr, value);
        if (found != aFunctor->target[0]->expected2e0)
            continue;
        void* manager = TaskQueueInterface_pInstance;
        uint64_t scratch;
        void* item = TESObjectREFR_GetHandle(aFunctor->lookupContext, &scratch);
        TaskQueueInterface_QueueBiped3DDetach(manager, item, node, true);
        aFunctor->flagTarget[0]->flags108 &= 0xffffffffbfffffffULL;
        result = 0;
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_cbf364f3

// @f4 0x14041df40  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_d3abe230 {
typedef uint64_t code_t(...);

void BSGeometrySegmentData_EnableAllSegments(void*);

static bool HasNext(void* node, uint32_t index)
{
    return index < *(uint16_t*)((uint8_t*)node + 0x132) && node != 0;
}

int NiNode_ForEachChild_lambda_d3abe230(void* node)
{
    uint32_t i = 0;
    while (HasNext(node, i))
    {
        void** children = *(void** *)&((fields::NiNode *)node)->m_kChildren_m_pBase;
        void* child = children[i];
        if (child != 0)
        {
            void* step = (void*)((code_t**)*(void**)child)[8](child);
            if (step != 0)
            {
                uint64_t result = ((code_t**)*(void**)step)[0x1d8 / 8](step);
                if (result != 0)
                {
                    BSGeometrySegmentData_EnableAllSegments((void*)result);
                }
            }
        }
        ++i;
    }
    return BSContainer::Continue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_d3abe230

// @f4 0x14041dfb0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_9301049b {
// Walks a list of entries in order: each entry present becomes the target's current object (with its count, at
// least 1, passed to the target's helper when it has one) and is handed to the context's step. The walk ends
// early when a step answers other than 1; returns the last answer, or 1.

typedef unsigned int uint32_t;

class Object;
class Context;

struct ContainerObject
{
    uint32_t count;
    Object* object;
};

struct Stack
{
    unsigned char unknown000[0x20];
    uint32_t count;
};

struct BGSInventoryItem
{
    void SetCurrent(Object* object, uint32_t count)
    {
        pObject = object;
        if (helper)
            helper->count = count < 1 ? 1 : count;
    }

    Object* pObject;
    Stack* helper;
};

uint32_t GetKeywordItemCountFunctor_operator_call_TESObjectREFR(Context* context, BGSInventoryItem* target);  // one step

struct StepArguments
{
    uint32_t Visit(ContainerObject* entry) const
    {
        uint32_t result = 1;
        if (entry)
        {
            target->SetCurrent(entry->object, entry->count);
            result = GetKeywordItemCountFunctor_operator_call_TESObjectREFR(context, target);
        }
        return result;
    }

    BGSInventoryItem* target;
    Context* context;
};


class TESContainer
{
public:
    uint32_t TESContainer_ForEachContainerObject_lambda_9301049b(const StepArguments& arguments);

    unsigned char unknown000[8];
    ContainerObject** pContainerObjectsA;
    uint32_t count;
};

uint32_t TESContainer::TESContainer_ForEachContainerObject_lambda_9301049b(const StepArguments& arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < count; ++index)
    {
        result = arFunc.Visit(pContainerObjectsA[index]);
        if (result != 1)
            index = count;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_9301049b

// @f4 0x14041e040  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_12f4dc6f {
namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

class TESBoundObject
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

struct ContainerObject
{
    uint32_t count;
    uint32_t pad04;
    TESBoundObject* obj;
};

struct Stack
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t count;
};

class BGSInventoryItem
{
public:
    TESBoundObject* object;
    Stack* stackData;

    uint32_t SumStackCounts() const;
};

class BGSInventoryList;

struct CountOwner
{
    TESObjectREFR* ref;
    uint32_t* total;
};

struct ContainerVisitor
{
    BGSInventoryItem* item;
    CountOwner* owner;

    BSContainer::ForEachResult operator()(ContainerObject* entry) const
    {
        uint32_t count = entry->count;
        BGSInventoryItem* localItem = item;
        localItem->object = entry->obj;
        if (localItem->stackData)
        {
            localItem->stackData->count = count < 1 ? 1 : count;
        }
        CountOwner* localOwner = owner;
        BGSInventoryItem* itemArg = item;
        if (localOwner->ref->pInventoryList || itemArg->object->formType != 0x38)
        {
            *localOwner->total += itemArg->SumStackCounts();
        }
        return BSContainer::kContinue;
    }
};

class TESContainer
{
public:
    uint64_t baseFormComponent;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    BSContainer::ForEachResult ForEachContainerObject(const ContainerVisitor& arFunc);
};

// src: PC_PDB_2019 0x14041e040
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const ContainerVisitor& arFunc)
{
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* entry = pContainerObjectsA[i];
        if (entry)
        {
            if (arFunc(entry) == BSContainer::kAbort)
            {
                return BSContainer::kAbort;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_12f4dc6f

// @f4 0x14041e0f0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_1ebd4f6f {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

struct Stack
{
	unsigned char pad[0x20];
	unsigned int value;
};

struct BGSInventoryItem;

class TESBoundObject;
struct CountInventoryFunctor
{
	TESBoundObject* current;
};

struct BGSInventoryItem
{
	TESBoundObject* form;
	Stack* stack;

	BSContainer::ForEachResult ForEachStack(CountInventoryFunctor& functor);
};


struct ContainerObject
{
	unsigned int i_count;
	unsigned int pad;
	TESBoundObject* form;
};

struct Closure
{
	BGSInventoryItem* item;
	CountInventoryFunctor* functor;
};

struct TESContainer
{
	unsigned char pad[8];
	ContainerObject** pContainerObjectsA;
	unsigned int uiNumContainerObjects;
};

BSContainer::ForEachResult TESContainer_ForEachContainerObject_lambda_1ebd4f6f(TESContainer* self, Closure* arFunc)
{
	for (unsigned int i = 0; i < self->uiNumContainerObjects; ++i)
	{
		ContainerObject* entry = self->pContainerObjectsA[i];
		if (!entry)
			continue;

		BGSInventoryItem* item = arFunc->item;
		CountInventoryFunctor* functor = arFunc->functor;
		unsigned int amount = entry->i_count;
		item->form = entry->form;
		if (item->stack)
		{
			if (amount < 1u)
				amount = 1u;
			item->stack->value = amount;
		}

		item = arFunc->item;
		functor = arFunc->functor;
		if (((Form*)item->form)->formType != 0x38)
		{
			functor->current = item->form;
			item->ForEachStack(*functor);
			functor->current = 0;
		}
	}
	return BSContainer::kContinue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_1ebd4f6f

// @f4 0x14041e1a0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_31b7cbe8 {
// src: PC_PDB_2019 0x14041e1a0 (TESContainer::ForEachContainerObject<lambda>, Shared/TESForms/World/TESObjectREFR.cpp)
// Walks the container's objects. The lambda (modelled as a named functor; the real one is an anonymous lambda)
// fills a temporary inventory item from each object and runs FindFormIDFunctor on it; the walk stops once found.

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    char unk00[0x14];
    uint32_t formID;   // 14
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (ContainerObject)
struct ContainerObject
{
    int32_t count;              // 00
    TESBoundObject* pObject;    // 08
};

class FindFormIDFunctor;

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack
    {
    public:
        char unk00[0x20];
        uint32_t uiCount;   // 20
    };

    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& arFunc) const;

    void SetFromContainerObject(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->uiCount = auiCount < 1 ? 1 : auiCount;
    }

    TESBoundObject* pObject;   // 00
    Stack* pStackData;         // 08
};

// src: PC_PDB_2019 (FindFormIDFunctor)
class FindFormIDFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        if (arItem.pObject->formID == uiFormID)
            bFound = true;
        else if (!bSkipExtraLists)
            arItem.ForEachExtraList(*this);
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint32_t uiFormID;       // 00
    bool bSkipExtraLists;    // 04
    bool bFound;             // 05
};

// The lambda of the caller: captures the temporary item and the functor by reference.  Reasoned name.
struct ForEachContainerObjectFindFormID
{
    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apObject)
        {
            rItem.SetFromContainerObject(apObject->pObject, apObject->count);
            eResult = rFunctor(rItem);
        }
        return eResult;
    }

    BGSInventoryItem& rItem;
    FindFormIDFunctor& rFunctor;
};

// src: PC_PDB_2019 (TESContainer)
class TESContainer
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachContainerObject(const T& arFunc);

    void* vtable;                           // 00 BaseFormComponent
    ContainerObject** pContainerObjectsA;   // 08
    uint32_t uiNumContainerObjects;         // 10
};

template <class T>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const T& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        eResult = arFunc(pObject);
        if (eResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<ForEachContainerObjectFindFormID>(const ForEachContainerObjectFindFormID&);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_31b7cbe8

// @f4 0x14041e260  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_3b7d2ebb {
extern "C" void BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(void* a, void* b);

struct TESContainer {
    uint8_t unk00[8];
    void** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
    uint32_t unk14;
};

struct Node {
    uint32_t unk00;
    uint8_t unk04[4];
    void* unk08;
};

struct List {
    void* head;
    void* unk08;
};

struct Item {
    uint8_t unk00[0x20];
    uint32_t unk20;
};

extern "C" uint32_t TESContainer_ForEachContainerObject_lambda_3b7d2ebb(TESContainer* self, List* arFunc)
{
    uint32_t ebx = 0;
    uint32_t ebp = 1;
    if (self->uiNumContainerObjects > ebx) {
        do {
            Node* node = static_cast<Node*>(self->pContainerObjectsA[ebx]);
            if (node != nullptr) {
                void* rcx = arFunc->head;
                uint32_t edx = node->unk00;
                void* rax = node->unk08;
                void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 8);
                *reinterpret_cast<void**>(rcx) = rax;
                if (r8 != nullptr) {
                    if (edx < ebp) {
                        edx = ebp;
                    }
                    reinterpret_cast<Item*>(r8)->unk20 = edx;
                }
                BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(arFunc->head, arFunc->unk08);
            }
            ++ebx;
        } while (ebx < self->uiNumContainerObjects);
        return ebp;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_3b7d2ebb

// @f4 0x14041e2f0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_63fc9b83 {
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}

struct ContainerObject
{
    uint32_t count;
    uint32_t pad04;
    TESBoundObject* item;
};

struct Stack
{
    uint8_t unk00[0x20];
    uint32_t uiCount;
};

struct BGSInventoryItem
{
    TESBoundObject* object;
    Stack* stackData;
};

struct TESBoundObject
{
    uint8_t unk00[0xe0];
    void* form;
};

struct FindRefFunctor
{
    TESBoundObject* ref;
};

BSContainer::ForEachResult BGSInventoryItem_ForEachExtraList_TESObjectREFR_FindRefFunctor(BGSInventoryItem* item, FindRefFunctor* functor);

struct Lambda_63fc9b834b1d800de286947d5b4937f8
{
    BGSInventoryItem* item;
    FindRefFunctor* functor;

    BSContainer::ForEachResult operator()(ContainerObject* entry) const
    {
        BSContainer::ForEachResult result = BSContainer::FOR_EACH_CONTINUE;
        if (entry)
        {
            uint32_t count = entry->count;
            BGSInventoryItem* curItem = item;
            curItem->object = entry->item;
            Stack* stack = curItem->stackData;
            if (stack)
            {
                if (count < 1)
                {
                    count = 1;
                }
                stack->uiCount = count;
            }
            result = BSContainer::FOR_EACH_CONTINUE;
            if (item->object == functor->ref->form)
            {
                BGSInventoryItem_ForEachExtraList_TESObjectREFR_FindRefFunctor(item, functor);
                result = BSContainer::FOR_EACH_STOP;
            }
        }
        return result;
    }
};

class TESContainer
{
public:
    void* vtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    BSContainer::ForEachResult TESContainer_ForEachContainerObject_lambda_63fc9b83(Lambda_63fc9b834b1d800de286947d5b4937f8 const& arFunc);
};

// src: PC_PDB_2019 0x14041e2f0
BSContainer::ForEachResult TESContainer::TESContainer_ForEachContainerObject_lambda_63fc9b83(Lambda_63fc9b834b1d800de286947d5b4937f8 const& arFunc)
{
    BSContainer::ForEachResult result = BSContainer::FOR_EACH_CONTINUE;
    for (uint32_t index = 0; index < uiNumContainerObjects; ++index)
    {
        result = arFunc(pContainerObjectsA[index]);
        if (result != BSContainer::FOR_EACH_CONTINUE)
        {
            index = uiNumContainerObjects;
        }
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_63fc9b83

// @f4 0x14041e3a0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_674b5da7 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

enum EXTRA_DATA_TYPE
{
    EXTRA_DATA_TYPE_ALIAS_INSTANCE_ARRAY = 0x88,
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    bool HasExtra(EXTRA_DATA_TYPE aeType) const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// The lambda of TESObjectREFR::HasAliasedObject: stops at the first item that is in a quest alias.
struct HasAliasedObjectFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        bool& rbResult = rbAliased;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arItem.HasExtra(EXTRA_DATA_TYPE_ALIAS_INSTANCE_ARRAY))
        {
            rbResult = true;
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    bool& rbAliased;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the functor.
class lambda_674b5da7f809830817d51aab7b5088d5
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
            eResult = Functor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    const HasAliasedObjectFunctor Functor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x14041e3a0
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_674b5da7f809830817d51aab7b5088d5>(const lambda_674b5da7f809830817d51aab7b5088d5& arFunc);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_674b5da7

// @f4 0x14041e450  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_6f174649 {
struct TESBoundObject
{
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unk190();
    virtual void unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual uint32_t GetFilledSlots();

    uint64_t SourceFiles;
    uint64_t field10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct Stack
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint32_t unk20;
};

struct ContainerObject
{
    uint32_t count;
    uint32_t unk04;
    TESBoundObject* form;
};

struct BGSInventoryItem
{
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ArFunc
{
    BGSInventoryItem* capture;
    uint32_t* flags;
};

struct TESContainer
{
    void* unk00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
    uint32_t unk14;
};

bool BGSInventoryItem_IsEquipped_uint(const void* object, uint32_t index);

// src: PC_PDB_2019 0x14041e450
uint32_t TESContainer_ForEachContainerObject_lambda_6f174649(TESContainer* container, ArFunc* arFunc)
{
    uint32_t index = 0;

    for (; index < container->uiNumContainerObjects; ++index)
    {
        ContainerObject* object = container->pContainerObjectsA[index];
        if (object == 0)
            continue;

        uint32_t objectCount = object->count;
        BGSInventoryItem* captureForStore = arFunc->capture;
        TESBoundObject* form = object->form;
        captureForStore->pObject = form;

        Stack* weight = captureForStore->spStackData;
        if (weight != 0)
        {
            if (objectCount < 1u)
                objectCount = 1u;
            weight->unk20 = objectCount;
        }

        BGSInventoryItem* capture = arFunc->capture;
        uint32_t* flags = arFunc->flags;
        if (capture->pObject == 0)
            continue;

        if (!BGSInventoryItem_IsEquipped_uint(capture, 0))
            continue;

        TESBoundObject* currentForm = capture->pObject;
        uint32_t kind = currentForm->cFormType;
        if (kind == 0x22)
            continue;

        uint32_t code = kind - 0x2b;
        if (code <= 1u)
            continue;

        *flags |= currentForm->GetFilledSlots();
    }

    return BSContainer::Continue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_6f174649

// @f4 0x14041e520  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_78193e8b {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESBoundObject {};
class ExtraDataList;

class BGSInventoryItem {
public:
    class Stack {
    public:
        unsigned int uiUnknown0;   // meaning unknown
        unsigned int uiUnknown4;   // meaning unknown
        unsigned int uiUnknown8;   // meaning unknown
        unsigned int uiUnknownC;   // meaning unknown
        unsigned int uiUnknown10;  // meaning unknown
        unsigned int uiUnknown14;  // meaning unknown
        unsigned int uiUnknown18;  // meaning unknown
        unsigned int uiUnknown1C;  // meaning unknown
        unsigned int uiCount;
    };

    TESBoundObject* pObject;
    Stack* pStackData;

    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& arFunc) const;
};

// Layout guessed from the one use site.
class FindOutfitFunctor {
public:
    void* pUnknown0;               // meaning unknown
    TESBoundObject* pFilterObject;  // guess
    bool bFound;                    // guess

    BSContainer::ForEachResult operator()(const BGSInventoryItem& current)
    {
        if (!pFilterObject || pFilterObject == current.pObject)
            current.ForEachExtraList(*this);
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};


class ContainerObject {
public:
    unsigned int uiCount;
    TESBoundObject* pObject;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;

    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);
};

struct lambda_78193e8b5be37364e6f477ea2835835e {
    BGSInventoryItem& item;
    FindOutfitFunctor& functor;

    BSContainer::ForEachResult operator()(const ContainerObject* entry) const {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (entry) {
            unsigned int count = entry->uiCount;
            BGSInventoryItem& current = item;
            current.pObject = entry->pObject;
            if (current.pStackData)
                current.pStackData->uiCount = count < 1 ? 1 : count;
            result = functor(item);
        }
        return result;
    }
};

// src: PC_PDB_2019 0x14041e520
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    using namespace BSContainer;
    ForEachResult result = kContinue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        result = arFunc(pContainerObjectsA[i]);
        if (result != kContinue)
            i = uiNumContainerObjects;
    }
    return result;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject(const lambda_78193e8b5be37364e6f477ea2835835e&);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_78193e8b

// @f4 0x14041e5d0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_7c1f6f0a {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t limit;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t InventoryScoringFunctor_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->limit = count < 1 ? 1 : count;
        result = InventoryScoringFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_7c1f6f0a(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_7c1f6f0a

// @f4 0x14041e660  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_94c0e5ce {
bool ExtraDataList_HasQuestObjectAlias(void* item);

// A list node; the head node also carries a use count.
struct Stack
{
    char pad00[0x10];
    Stack* next;       // 0x10
    void* item;                 // 0x18
    uint32_t useCount;          // 0x20
};

struct BGSInventoryItem
{
    uint64_t value;
    Stack* spStackData;       // 0x08
};

struct ContainerObject
{
    uint32_t useCount;
    uint64_t value;             // 0x08
};

// Stores an entry into the context, then looks for a list item that passes ExtraDataList_HasQuestObjectAlias.
struct Visitor
{
    BGSInventoryItem* context;
    bool* found;                // 0x08

    int operator()(ContainerObject* entry)
    {
        BGSInventoryItem* target = context;
        uint32_t useCount = entry->useCount;
        target->value = entry->value;
        if (Stack* head = target->spStackData)
            head->useCount = useCount < 1 ? 1 : useCount;
        bool* result = found;
        int status = 1;
        for (Stack* node = context->spStackData; status == 1 && node; node = node->next)
        {
            status = 1;
            if (ExtraDataList_HasQuestObjectAlias(node->item))
            {
                *result = true;
                status = 0;
            }
        }
        return *result == false;
    }
};

struct TESContainer
{
    void* allocator;
    ContainerObject** pContainerObjectsA;  // 0x08
    uint32_t uiNumContainerObjects;             // 0x10
};

// Visits every non-null entry until the visitor stops; returns 1 when all were visited, 0 when stopped.
int TESContainer_ForEachContainerObject_lambda_94c0e5ce(TESContainer* array, Visitor& arFunc)
{
    int result = 1;
    for (uint32_t i = 0; i < array->uiNumContainerObjects; ++i)
    {
        ContainerObject* entry = array->pContainerObjectsA[i];
        int status = 1;
        if (entry)
            status = arFunc(entry);
        result = status;
        if (status != 1)
            i = array->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_94c0e5ce

// @f4 0x14041e750  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_9b7a32b3 {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t limit;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t InventoryScoringFunctor_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->limit = count < 1 ? 1 : count;
        result = InventoryScoringFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_9b7a32b3(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_9b7a32b3

// @f4 0x14041e950  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_ac7e0394 {
// src: PC_PDB_2019 0x14041e950 (Shared/TESForms/World/TESObjectREFR.cpp)
// BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda>(const lambda& arFunc), instantiated for the
// worn-item initialisation lambda: each container object is loaded into a scratch inventory item (count at least 1)
// and handed to an InitWornFunctor, whose call operator is inlined. The lambda type is compiler-named and cannot be
// bound, so the instantiation is written as a FUN_ member taking an equivalent named functor.

namespace BSContainer
{
// src: PC_PDB_2019
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class TESAmmo;

// src: PC_PDB_2019 (TESForm, reduced)
class TESFileArray;
class TESForm
{
public:
    enum FORM_TYPE
    {
        kARMO = 29,
        kBOOK = 34,
        kLIGH = 43,
        kAMMO = 44
    };

    virtual ~TESForm();

    TESFileArray* pSourceFiles;               // 08
    unsigned int iFormFlags;          // 10
    unsigned int iFormID;             // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BipedAnim)
class BipedAnim
{
public:
    void SetBipedAmmo(TESAmmo* apAmmo);
};

class InitWornFunctor;

// src: PC_PDB_2019 (BGSInventoryItem, reduced)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack, reduced)
    class Stack
    {
    public:
        virtual ~Stack();

        void* pNextStack;           // 08
        void* pExtra;               // 10
        void* pReserved;            // 18
        unsigned int iCount;        // 20
    };

    template <class T>
    BSContainer::ForEachResult ForEachStack(T& arFunctor) const;

    // Reasoned name: points a scratch item at an object and gives its stack the count (at least one).
    void SetObject(TESBoundObject* apObject, unsigned int aiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->iCount = aiCount < 1 ? 1 : aiCount;
    }

    TESBoundObject* pObject;        // 00
    Stack* pStackData;              // 08
};

// src: PC_PDB_2019 (InitWornFunctor, reduced)
class InitWornFunctor
{
public:
    virtual ~InitWornFunctor();

    bool ItemQualifies(const BGSInventoryItem& arItem);

    __forceinline void operator()(const BGSInventoryItem& arItem)
    {
        if (ItemQualifies(arItem))
        {
            bAmmoEquipped = false;
            pItemForm = arItem.pObject;
            if (pItemForm)
            {
                switch (pItemForm->cFormType)
                {
                case TESForm::kARMO:
                case TESForm::kBOOK:
                case TESForm::kLIGH:
                    eItemType = pItemForm->cFormType;
                    arItem.ForEachStack(*this);
                    break;
                case TESForm::kAMMO:
                    (*ppBiped)->SetBipedAmmo((TESAmmo*)pItemForm);
                    bAmmoEquipped = true;
                    break;
                }
            }
        }
    }

    BipedAnim** ppBiped;            // 08
    unsigned int uiSlotMask;        // 10
    unsigned int eItemType;         // 14
    TESBoundObject* pItemForm;      // 18
    bool bFirstPerson;              // 20
    bool bAmmoEquipped;             // 21
};

// src: PC_PDB_2019 (TESContainer::ContainerObject, reduced)
struct ContainerObject
{
    unsigned int iCount;            // 00
    TESBoundObject* pObj;           // 08
};

// The worn-item lambda: its captures, by reference.
struct InitWornContainerObject
{
    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        rItem.SetObject(apObject->pObj, apObject->iCount);
        rFunctor(rItem);
        return BSContainer::kContinue;
    }

    BGSInventoryItem& rItem;
    InitWornFunctor& rFunctor;
};

// src: PC_PDB_2019 (TESContainer, reduced)
class TESContainer
{
public:
    virtual ~TESContainer();

    BSContainer::ForEachResult ForEachContainerObject(const InitWornContainerObject& arFunc);

    ContainerObject** pContainerObjectsA;   // 08
    unsigned int uiNumContainerObjects;     // 10
};

BSContainer::ForEachResult TESContainer::ForEachContainerObject(const InitWornContainerObject& arFunc)
{
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        if (pObject)
        {
            if (arFunc(pObject) == BSContainer::kStop)
                return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_ac7e0394

// @f4 0x14041ea50  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_b3ff7820 {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t limit;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t InventoryScoringFunctor_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->limit = count < 1 ? 1 : count;
        result = InventoryScoringFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_b3ff7820(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_b3ff7820

// @f4 0x14041ec10  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_c493f158 {
struct TESContainer {
    uint8_t unk00[8];
    void** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Elem {
    uint32_t unk00;
    uint8_t unk04[4];
    void* unk08;
};

struct Outer {
    void* unk00;
    void* unk08;
};

extern "C" uint32_t BGSInventoryItem_GetInventoryValue(void* self, uint8_t flag);

extern "C" uint32_t TESContainer_ForEachContainerObject_lambda_c493f158(TESContainer* self, Outer* arFunc)
{
    uint32_t ebx = 0;
    if (self->uiNumContainerObjects > ebx) {
        uint32_t ebp = ebx + 1;
        do {
            Elem* elem = static_cast<Elem*>(self->pContainerObjectsA[ebx]);
            if (elem != nullptr) {
                uint32_t edx = elem->unk00;
                void* rcx = arFunc->unk00;
                void* rax = elem->unk08;
                *static_cast<void**>(rcx) = rax;
                void* rax2 = *reinterpret_cast<void**>(static_cast<uint8_t*>(rcx) + 8);
                if (rax2 != nullptr) {
                    if (edx < ebp) {
                        edx = ebp;
                    }
                    *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(rax2) + 0x20) = edx;
                }
                void* rdx = arFunc->unk08;
                void* rcx2 = arFunc->unk00;
                uint32_t* rdi = *reinterpret_cast<uint32_t**>(rdx);
                uint32_t eax = BGSInventoryItem_GetInventoryValue(rcx2, static_cast<uint8_t>(ebp));
                *rdi += eax;
            }
            ++ebx;
        } while (ebx < self->uiNumContainerObjects);
        return ebp;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_c493f158

// @f4 0x14041ecb0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_d0eca752 {
// Result of one visit in a for-each walk: stop the walk or go on to the next element.
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct ExtraDataList;

// Reads a 32-bit value from one kind of extra data in the list (0 when the list has none).
uint32_t ExtraDataList_GetExtraLevelItemFormID(ExtraDataList* extra);

// One stack of an inventory item: a singly linked list of stacks, each with its own extra data and count.
struct Stack {
    void* unk00;            // 00
    void* unk08;            // 08
    Stack* spNextStack;   // 10
    ExtraDataList* extra;   // 18
    uint32_t count;         // 20
};

// An inventory item: the object and its first stack.
class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* object;               // 00
    Stack* firstStack;  // 08
};

// One entry of a container: how many of which object.
struct ContainerObject {
    uint32_t count;  // 00
    TESBoundObject* object;    // 08
};

// Finds the stack whose extra data value equals the key.
struct FindLeveledItemObjectFunctor {
    uint32_t iLevItemFormID;          // 00
    void* foundObject;     // 08
    BGSInventoryItem* item;   // 10
    uint32_t uiStackID;   // 18
    uint32_t uiCount;   // 1C
};

// What each container entry is visited with: a scratch item to fill and the search to run on it.
struct EntryVisitor {
    BGSInventoryItem* item;   // 00
    FindLeveledItemObjectFunctor* search;   // 08
};

// A container's entry list.
struct TESContainer {
    void* unk00;               // 00
    ContainerObject** pContainerObjectsA;  // 08
    uint32_t uiNumContainerObjects;       // 10
};

// Loads each container entry into the visitor's item (at least one in its first stack) and runs the stack search
// on it; the walk stops at the first entry for which the search finds a stack.
ForEachResult TESContainer_ForEachContainerObject_lambda_d0eca752(TESContainer* container, EntryVisitor* arFunc)
{
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < container->uiNumContainerObjects; ++i) {
        ContainerObject* entry = container->pContainerObjectsA[i];
        ForEachResult visit = kContinue;
        if (entry) {
            uint32_t count = entry->count;
            BGSInventoryItem* item = arFunc->item;
            item->object = entry->object;
            if (item->firstStack) {
                item->firstStack->count = count < 1 ? 1 : count;
            }
            FindLeveledItemObjectFunctor* search = arFunc->search;
            search->item = arFunc->item;
            search->uiStackID = 0;
            ForEachResult step = kContinue;
            Stack* stack = search->item->firstStack;
            while (step == kContinue && stack) {
                if (ExtraDataList_GetExtraLevelItemFormID(stack->extra) == search->iLevItemFormID) {
                    search->foundObject = search->item->object;
                    search->uiCount = stack->count;
                    step = kStop;
                } else {
                    ++search->uiStackID;
                    search->foundObject = NULL;
                    search->uiCount = 0;
                    step = kContinue;
                }
                stack = stack->spNextStack;
            }
            visit = search->foundObject == NULL ? kContinue : kStop;
        }
        result = visit;
        if (result != kContinue) {
            i = container->uiNumContainerObjects;
        }
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_d0eca752

// @f4 0x14041edc0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_d1d17f16 {
class TESBoundObject;
struct ContainerObject
{
    uint32_t quantity;
    void* object;
};

struct Stack
{
    void* vtable;
    void* owner;
    void* object;
    void* extraData;
    uint32_t quantity;
};

struct BGSInventoryItem
{
    void* object;
    Stack* display;

    void SetEntry(void* newObject, uint32_t quantity)
    {
        object = newObject;
        if (display)
        {
            display->quantity = quantity < 1 ? 1 : quantity;
        }
    }
};

class ExtraTextDisplayData;
struct FindTextDataFunctor
{
    void* rExtraRef;
    ExtraTextDisplayData* pExtraTextDisplayData;
    uint32_t result;
};

void BGSInventoryItem_ForEachExtraList_FindTextDataFunctor(BGSInventoryItem* selection, FindTextDataFunctor* processor);

struct EntryVisitor
{
    BGSInventoryItem* selection;
    FindTextDataFunctor* processor;

    uint32_t Visit(const ContainerObject* entry)
    {
        uint32_t result = 1;
        if (entry)
        {
            selection->SetEntry(entry->object, entry->quantity);
            FindTextDataFunctor* currentProcessor = processor;
            BGSInventoryItem_ForEachExtraList_FindTextDataFunctor(selection, currentProcessor);
            result = currentProcessor->result;
        }
        return result;
    }
};

struct TESContainer
{
    void* owner;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

uint32_t TESContainer_ForEachContainerObject_lambda_d1d17f16(const TESContainer* list, EntryVisitor& arFunc)
{
    const uint32_t continueVisiting = 1;
    uint32_t result = continueVisiting;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index)
    {
        result = arFunc.Visit(list->pContainerObjectsA[index]);
        if (result != continueVisiting)
        {
            index = list->uiNumContainerObjects;
        }
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_d1d17f16

// @f4 0x14041ee60  shared/formcomponents/TESContainer.h:183
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESContainer_ForEachContainerObject_lambda_d6ae7bb7 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x14041ee60 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, struct, enumeration, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    template <class T>
    T* As()
    {
        if (cFormType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }

    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (base, the size, 0xa8)
class BGSComponent : public TESBoundObject
{
public:
    uint8_t unknown068[0x40];
};

namespace BGSTypedFormValuePair
{
    // src: PDB 1.10.155 (union)
    union SharedVal
    {
        unsigned int i;
        float f;
    };
}


// src: PDB 1.10.155 (struct)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

// src: PC_PDB_2019 0x140154f60 (GetFormValue, with its parameters apPairs and apForm); src: PDB 1.10.155 (the namespace)
namespace BGSTypedFormValuePair
{
    unsigned int GetFormValue(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs, const TESForm* apForm);
}

// src: PDB 1.10.155 (class template, member, the dereference and GetPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (members, the nested class Stack with its member uiCount; the size, 0x10)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        uint8_t unknown008[0x18];
        unsigned int uiCount;    // 20
        unsigned short usFlags;  // 24
        uint8_t unknown026[0x2];
    };

    void SetBaseObject(TESBoundObject* apObject, unsigned int auiCount)
    {
        pObject = apObject;
        if (spStackData.GetPtr())
            spStackData->uiCount = auiCount < 1 ? 1 : auiCount;
    }

    // src: PC_PDB_2019 0x1401a61d0 (SumStackCounts)
    unsigned int SumStackCounts() const;

    TESBoundObject* pObject; // 00
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData; // 08
};

// src: PDB 1.10.155 (base, members; the size, 0x168)
class TESObjectMISC : public TESBoundObject
{
public:
    enum
    {
        kFormType = 0x23
    };

    uint8_t unknown068[0xf0];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentDataA; // 158
    unsigned char* pDisplayIndexA; // 160
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of TESObjectREFR::GetComponentItemCount, at namespace scope; its call operator runs inside the ForEachContainerObject instance below.
// src: PDB 1.10.155 (the captured locals' names and kinds)
struct ComponentCountVisit
{
    BGSComponent*& apComponent;
    bool& abCountComponents;
    unsigned int& uicount;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        TESBoundObject* pForm = arItem.pObject;
        TESObjectMISC* pMisc = (pForm && pForm->cFormType == TESObjectMISC::kFormType) ? pForm->As<TESObjectMISC>() : 0;
        if (pMisc)
        {
            BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponents = pMisc->pComponentDataA; // Q14: the component-data array pointer, kept for the bytes (the PDB lists no such local; read at its use instead, the target DIFFERs)
            unsigned int uiValue = BGSTypedFormValuePair::GetFormValue(pComponents, apComponent);
            unsigned int uiClamped = abCountComponents ? uiValue : (uiValue < 1 ? uiValue : 1);
            uicount += arItem.SumStackCounts() * uiClamped;
        }
        return BSContainer::Continue;
    }
};

class ContainerItemExtra;

// src: PDB 1.10.155 (members; the size, 0x18)
struct ContainerObject
{
    int i_count;                  // 00
    TESBoundObject* pObj;         // 08
    ContainerItemExtra* pItemExtra; // 10
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of TESObjectREFR::ForEachInventoryItem, at namespace scope; its call operator runs inside the ForEachContainerObject instance below.
// src: PDB 1.10.155 (the captured locals' names and kinds)
struct ContainerItemVisit
{
    BGSInventoryItem& ritem;
    const ComponentCountVisit& arFunctor;

    BSContainer::ForEachResult operator()(ContainerObject* apContObj) const
    {
        if (apContObj)
        {
            ritem.SetBaseObject(apContObj->pObj, apContObj->i_count);
            arFunctor(ritem);
        }
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (class, base, members and the member template ForEachContainerObject; the size, 0x18)
class TESContainer : public BaseFormComponent
{
public:
    template <class TFunctor>
    BSContainer::ForEachResult ForEachContainerObject(const TFunctor& arFunc);

    // TESContainer::ForEachContainerObject<<lambda_d6ae7bb7702d96b56d9ec64ca8e16014> > (arFunc) (src: PDB 1.10.155 0x14041ee60): the one instance
    // this unit defines; the shared map has no name for it, so it is written under its FUN_ name.
    BSContainer::ForEachResult ForEachContainerObject(const ContainerItemVisit& arFunc);

    ContainerObject** pContainerObjectsA;   // 08
    unsigned int uiNumContainerObjects;     // 10
};

// src: PDB 1.10.155 0x14041ee60
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const ContainerItemVisit& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int uiIndex = 0; uiIndex < uiNumContainerObjects; ++uiIndex)
    {
        eResult = arFunc(pContainerObjectsA[uiIndex]);
        if (eResult != BSContainer::Continue) break;
    }
    return eResult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_d6ae7bb7
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14041ef50  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_d70e6a83 {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t limit;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t TESObjectREFR_lambda_a7805508_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->limit = count < 1 ? 1 : count;
        result = TESObjectREFR_lambda_a7805508_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_d70e6a83(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_d70e6a83

// @f4 0x14041efe0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_de77710d {
class TESBoundObject;
struct ContainerObject
{
	uint32_t count;
	TESBoundObject* item;
};

struct Stack
{
	uint8_t unk00[0x20];
	uint32_t count;
};

struct BGSInventoryItem
{
	TESBoundObject* item;
	Stack* extra;
};

class RemoveOutfitItemsFunctor
{
public:
	virtual ~RemoveOutfitItemsFunctor();
	virtual uint32_t Visit(BGSInventoryItem* cursor);
};

struct ItemVisitor
{
	BGSInventoryItem* cursor;
	RemoveOutfitItemsFunctor* functor;
};

struct TESContainer
{
	void* unk00;
	ContainerObject** pContainerObjectsA;
	uint32_t uiNumContainerObjects;
};

// Visits every entry, stopping as soon as the functor does not ask to continue (1).
uint32_t TESContainer_ForEachContainerObject_lambda_de77710d(TESContainer* entries, ItemVisitor* arFunc)
{
	uint32_t result = 1;
	for (uint32_t i = 0; i < entries->uiNumContainerObjects; ++i)
	{
		uint32_t visit = 1;
		ContainerObject* entry = entries->pContainerObjectsA[i];
		if (entry)
		{
			uint32_t count = entry->count;
			BGSInventoryItem* cursor = arFunc->cursor;
			cursor->item = entry->item;
			if (cursor->extra)
				cursor->extra->count = count < 1 ? 1 : count;
			visit = arFunc->functor->Visit(arFunc->cursor);
		}
		result = visit;
		if (result != 1)
			i = entries->uiNumContainerObjects;
	}
	return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_de77710d

// @f4 0x14041f080  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_e6a68d6b {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}



struct Stack
{
    uint64_t vtable;
    uint64_t nextStack;
    uint64_t extra;
    uint64_t pad18;
    uint32_t uiCount;
};

struct BGSInventoryItem
{
    TESObject* pObject;
    Stack* spStackData;

    void Set(TESObject* object, uint32_t count)
    {
        pObject = object;
        if (spStackData)
            spStackData->uiCount = count < 1 ? 1 : count;
    }

    uint32_t SumStackCounts() const;
};

struct ContainerObject
{
    uint32_t uiCount;
    TESObject* pObject;
};

struct GoldCountVisitor
{
    uint32_t& goldCount;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const;
};

struct ContainerGoldCountVisitor
{
    BGSInventoryItem& item;
    GoldCountVisitor& functor;

    BSContainer::ForEachResult operator()(ContainerObject& entry) const
    {
        item.Set(entry.pObject, entry.uiCount);
        return functor(item);
    }
};

struct TESContainer : BaseFormComponent
{
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    static bool IsGold(const TESObject* object);

    BSContainer::ForEachResult ForEachContainerObject(const ContainerGoldCountVisitor& arFunc);
};

inline BSContainer::ForEachResult GoldCountVisitor::operator()(const BGSInventoryItem& item) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (TESContainer::IsGold(item.pObject))
    {
        goldCount = item.SumStackCounts();
        result = BSContainer::kStop;
    }
    return result;
}

BSContainer::ForEachResult TESContainer::ForEachContainerObject(const ContainerGoldCountVisitor& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        BSContainer::ForEachResult eObjectResult = BSContainer::kContinue;
        if (pContainerObjectsA[i])
            eObjectResult = arFunc(*pContainerObjectsA[i]);
        eResult = eObjectResult;
        if (eObjectResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_e6a68d6b

// @f4 0x14041f160  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_ee2581b6 {
// src: PC_PDB_2019 0x14041f160 (TESContainer::ForEachContainerObject<lambda>, Shared/TESForms/World/TESObjectREFR.cpp)
// Walks the container's objects. The lambda (modelled as a named functor; the real one is an anonymous lambda)
// fills a temporary inventory item from each object and adds it to an inventory list, skipping equipped items
// unless they are wanted too.

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (ContainerObject)
struct ContainerObject
{
    int32_t count;              // 00
    TESBoundObject* pObject;    // 08
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack
    {
    public:
        char unk00[0x20];
        uint32_t uiCount;   // 20
    };

    bool IsEquipped(uint32_t auiStackIndex) const;

    void SetFromContainerObject(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->uiCount = auiCount < 1 ? 1 : auiCount;
    }

    TESBoundObject* pObject;   // 00
    Stack* pStackData;         // 08
};

// src: modding community (BGSInventoryList)
class BGSInventoryList
{
public:
    void AddItem(const BGSInventoryItem& arItem);
};

// The owner of the lambda (captured as this): whether equipped items are copied too, and the list to fill.
struct InventoryListFiller
{
    bool bIncludeEquipped;          // 00
    BGSInventoryList* pList;        // 08
};

// The lambda of the caller: captures the temporary item by reference and its owner.  Reasoned name.
struct ForEachContainerObjectAddToList
{
    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apObject)
        {
            rItem.SetFromContainerObject(apObject->pObject, apObject->count);
            const InventoryListFiller* pFiller = pOwner;
            const BGSInventoryItem& rObjectItem = rItem;
            if (pFiller->bIncludeEquipped || !rObjectItem.IsEquipped(0))
                pFiller->pList->AddItem(rObjectItem);
        }
        return eResult;
    }

    BGSInventoryItem& rItem;
    const InventoryListFiller* pOwner;
};

// src: PC_PDB_2019 (TESContainer)
class TESContainer
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachContainerObject(const T& arFunc);

    void* vtable;                           // 00 BaseFormComponent
    ContainerObject** pContainerObjectsA;   // 08
    uint32_t uiNumContainerObjects;         // 10
};

template <class T>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const T& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        eResult = arFunc(pObject);
        if (eResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<ForEachContainerObjectAddToList>(const ForEachContainerObjectAddToList&);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_ee2581b6

// @f4 0x14041f220  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_fe945bdb {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t limit;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t InventoryScoringFunctor_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->limit = count < 1 ? 1 : count;
        result = InventoryScoringFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_fe945bdb(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_fe945bdb

// @f4 0x14041f2b0  shared/formcomponents/TESContainer.h:158
namespace ns_TESContainer_ForEachContainerObject_AddAliasContainerListFunctor {
struct Form;
struct ExtraData;
struct InventoryEntry
{
    int32_t quantity;
    Form* item;
    ExtraData* extras;
};

struct InventoryTransfer
{
    Form* owner;
    InventoryEntry** entries;
    uint32_t count;
};

void AddAliasContainerListFunctor_AddAliasContainerObject(InventoryTransfer* destination, Form* item, int32_t quantity,
                   ExtraData* extras, InventoryEntry** existing, uint32_t existingCount,
                   void* filter);

uint32_t TESContainer_ForEachContainerObject_AddAliasContainerListFunctor(const InventoryTransfer* source, InventoryTransfer* arFunc)
{
    for (uint32_t index = 0; index < source->count; ++index)
    {
        const InventoryEntry* entry = source->entries[index];
        AddAliasContainerListFunctor_AddAliasContainerObject(arFunc, entry->item, entry->quantity, entry->extras,
                       arFunc->entries, arFunc->count, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_AddAliasContainerListFunctor

// @f4 0x14041f4f0  shared/misc/BGSInventoryEquipSlots.h:80
namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_e407fc68 {
struct TBO_InstanceData
{
    virtual ~TBO_InstanceData();
    long uiRefCount;
};

struct AttachmentResult
{
    void* data;
    TBO_InstanceData* owner;

    void Release()
    {
        TBO_InstanceData* object = owner;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
        {
            delete object;
        }
    }
};

class TESForm;
struct BGSObjectInstance
{
    TESForm* pObject;
};

struct AttachmentTarget;
typedef void (*AttachmentMethod)(AttachmentTarget*, const AttachmentResult&, void*);

struct AttachmentTarget
{
    AttachmentMethod* dispatch;
};

struct AttachmentVisitor
{
    AttachmentTarget** target;
    BGSObjectInstance* source;
};

void* BGSEquipType_GetEquipSlot_uint(BGSObjectInstance* source, uint32_t index);
void BGSObjectInstance_ctor_TESForm(AttachmentResult* result, void* data, uint32_t flags);

struct BGSInventoryEquipSlots
{
    uint32_t uiSlots;
    uint32_t BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_e407fc68(const AttachmentVisitor& visitor);
};

uint32_t BGSInventoryEquipSlots::BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_e407fc68(const AttachmentVisitor& arFunctor)
{
    uint32_t slot = 0;
    uint32_t mask = 1;
    do
    {
        if (uiSlots & mask)
        {
            void* sourceData = arFunctor.source->pObject;
            void* entry = BGSEquipType_GetEquipSlot_uint(arFunctor.source, slot);
            AttachmentTarget** target = arFunctor.target;
            AttachmentResult result;
            BGSObjectInstance_ctor_TESForm(&result, sourceData, 0);
            AttachmentTarget* object = *target;
            object->dispatch[118](object, result, entry);
            result.Release();
        }
        mask = _rotl(mask, 1);
    }
    while (++slot < 3);
    return BSContainer::Continue;
}
}   // namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_e407fc68

// @f4 0x14041f770  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_BGSInventoryList {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t BGSInventoryList_CanUnequipObjectFunctor_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* arFunctor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (BGSInventoryList_CanUnequipObjectFunctor_operator_call(arFunctor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_BGSInventoryList

// @f4 0x14041f820  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_FindEquippedObjFunctor {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865(void* self, void* param);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

class BGSInventoryList;
struct TESObjectREFR
{
    uint8_t unk00[0xf8];
    BGSInventoryList* pInventoryList;
};

extern "C" void TESObjectREFR_ForEachEquippedItem_FindEquippedObjFunctor(TESObjectREFR* self, void* arFunctor)
{
    void* p = self->pInventoryList;
    if (p != nullptr)
    {
        void* rbx = (uint8_t*)p + 0x78;
        void* local = arFunctor;
        BSReadWriteLock_LockForRead(rbx);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865((uint8_t*)p + 0x58, &local);
        if (rbx != nullptr)
        {
            BSReadWriteLock_UnlockRead(rbx);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_FindEquippedObjFunctor

// @f4 0x14041f870  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_FindEquippedObjectFunctor {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t FindEquippedObjectFunctor_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* arFunctor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (FindEquippedObjectFunctor_operator_call(arFunctor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_FindEquippedObjectFunctor

// @f4 0x14041f920  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_IsObjectStackEquippedFunctor {
class TESBoundObject;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}



template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        explicit const_iterator(const T* apCur) : pCur(apCur) {}
        bool operator!=(const const_iterator& arOther) const { return pCur != arOther.pCur; }
        const_iterator& operator++() { ++pCur; return *this; }
        const T& operator*() const { return *pCur; }
        const T* operator->() const { return pCur; }

        const T* pCur;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

struct BGSInventoryItem
{
    struct Stack
    {
        void* pVtable;
        uint32_t uiRefCount;
        uint32_t uiPad0C;
        Stack* pNextStack;
        void* pExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    bool IsEquipped(uint32_t auiStackID) const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

extern "C" bool BGSInventoryItem_IsEquipped_uint(const BGSInventoryItem* apItem, uint32_t auiStackID);

struct BGSInventoryListEventSource
{
    void* pVtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

class BGSInventoryList
{
public:
    BGSInventoryListEventSource kEventSource;
    BSTArray<BGSInventoryItem> aData;
    uint32_t uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

struct TESObjectREFRBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
};

class TESObjectREFR
{
public:
    class IsObjectStackEquippedFunctor
    {
    public:
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack)
        {
            BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
            bool bAnyStack = uiStackID == (unsigned int)-1;
            if (!bAnyStack && uiStackID)
            {
                --uiStackID;
            }
            else
            {
                bEquipped = (apStack->usFlags & 7) != 0;
                if (bEquipped || !bAnyStack)
                    eResult = BSContainer::FER_STOP;
            }
            return eResult;
        }

        TESBoundObject* pObject;
        unsigned int uiStackID;
        bool bEquipped;
    };

    template <class T>
    void ForEachEquippedItem(T& arFunctor) const;

    TESObjectREFRBase kBase;
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x14041f920
template <class T>
void TESObjectREFR::ForEachEquippedItem(T& arFunctor) const
{
    BGSInventoryList* pList = pInventoryList;
    if (!pList)
        return;

    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pList->rwLock);
    BSTArray<BGSInventoryItem>::const_iterator it = pList->aData.begin();
    BSTArray<BGSInventoryItem>::const_iterator itEnd = pList->aData.end();
    for (; it != itEnd; ++it)
    {
        if (BGSInventoryItem_IsEquipped_uint(&*it, 0) && it->pObject == arFunctor.pObject)
        {
            BGSInventoryItem::Stack* pStack = it->pStackData;
            BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
            for (; eResult == BSContainer::FER_CONTINUE && pStack; pStack = pStack->pNextStack)
                eResult = arFunctor(pStack);
            break;
        }
    }
}

template void TESObjectREFR::ForEachEquippedItem<TESObjectREFR::IsObjectStackEquippedFunctor>(TESObjectREFR::IsObjectStackEquippedFunctor&) const;
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_IsObjectStackEquippedFunctor

// @f4 0x14041fa30  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor {

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int aData, unsigned int aSeed);
}



template <class Key>
struct BSTScatterTableDefaultHashPolicy;


template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel;

template <class Traits>
struct BSTScatterTableBase {
    typedef typename Traits::entry_type entry_type;
    uint32_t unk08;
    uint32_t uiSize0C;
    uint32_t uiFree10;
    uint32_t uiLastFree14;
    void* pSentinel18;
    uint64_t unk20;
    entry_type* pEntries28;
private:
    void Rehash();
    friend struct BSTScatterTableKernel<Traits>;
};

template <class Traits>
struct BSTScatterTableKernel : public BSTScatterTableBase<Traits> {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int aHash, const key_type& aKey, const value_type& aValue, F& arFunctor);

    static unsigned int CalcHash(const key_type& aKey) { unsigned int h; BSCRC32::GenerateCRC(h, aKey, 0); return h; }

    void Insert(const key_type& aKey, const value_type& aValue) {
        unsigned int hash = CalcHash(aKey);
        NoOpPreviousValueFunctor f;
        while (!SetAt(this->pEntries28, hash, aKey, aValue, f))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<unsigned short, bool, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned short>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, BSTScatterTableDefaultKVStorage> >, 8> UsedIDTraits;

struct BSTHashMap_U16Bool {
    uint64_t unk00;
    BSTScatterTableKernel<UsedIDTraits> kTable;
};

class CollectUsedUniqueIDsVisitor {
public:
    BSTHashMap_U16Bool UsedIDMap;

    bool operator()(const ExtraDataList* apList) {
        unsigned int baseID = 0;
        unsigned short id = 0;
        apList->GetUniqueID(id, baseID);
        if (id != 0)
            UsedIDMap.kTable.Insert(id, true);
        return true;
    }
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESBoundObject;

class BGSInventoryItem {
public:
    struct Stack {
        void* vtbl00;
        uint32_t uiRefCount08;
        uint32_t unk0C;
        Stack* pNextStack;
        ExtraDataList* pExtra;
    };
    TESBoundObject* pObject;
    Stack* spStackData;

    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& arFunctor) const;
};

// src: PC_PDB_2019 0x14041fa30
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<CollectUsedUniqueIDsVisitor>(CollectUsedUniqueIDsVisitor& arFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const Stack* pStack = spStackData;
    while (eResult == BSContainer::kContinue && pStack) {
        eResult = arFunctor(pStack->pExtra) ? BSContainer::kContinue : BSContainer::kStop;
        pStack = pStack->pNextStack;
    }
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor

// @f4 0x14041fb30  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_FindFormIDFunctor {

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->bits = 0; }
    void Get(struct SmartPtr& sp) const throw();
};

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOriginalReferenceHandle() const throw();
};

struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct LocalTESObjectREFR
{
    char pad00[0x14];
    uint32_t formID;                  // 0x14
    char pad18[8];
    NiRefObject handleRefObject;   // 0x20
};

struct SmartPtr
{
    LocalTESObjectREFR* ptr;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);

template <class T, class H>
inline void BSPointerHandle<T, H>::Get(SmartPtr& sp) const throw()
{
    sp.ptr = 0;
    ResolveHandle(&this->bits, sp);
}

struct Stack
{
    char pad00[0x10];
    Stack* next;         // 0x10
    ExtraDataList* list;              // 0x18
};

struct FindFormIDFunctor
{
    uint32_t uiSearchForID;                      // 0x00
    char bSkipRefHandleCheck;
    uint8_t bFound;                    // 0x05
};

struct BGSInventoryItem
{
    char pad00[8];
    Stack* spStackData;         // 0x08

    int BGSInventoryItem_ForEachExtraList_FindFormIDFunctor(FindFormIDFunctor* query);
};

int BGSInventoryItem::BGSInventoryItem_ForEachExtraList_FindFormIDFunctor(FindFormIDFunctor* arFunctor)
{
    int result = 1;
    Stack* node = spStackData;
    do
    {
        if (!node)
            break;
        SmartPtr sp;
        node->list->GetOriginalReferenceHandle().Get(sp);
        LocalTESObjectREFR* refr = sp.ptr;
        if (refr && refr->formID == arFunctor->uiSearchForID)
            arFunctor->bFound = 1;
        result = arFunctor->bFound == 0;
        if (refr)
        {
            NiRefObject* o = &refr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
        node = node->next;
    } while (result == 1);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_FindFormIDFunctor

// @f4 0x14041fbd0  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_FindOutfitFunctor {
namespace BSContainer { enum ForEachResult { kContinue = 0, kStop = 1 }; }
class BSExtraData { public: char unk00[0x18]; unsigned int iID; };
class ExtraDataList { public: char unk00[8]; BaseExtraList extraData; BSReadWriteLock extraRWLock; };
struct FindOutfitFunctor { const BGSOutfit* rOutfit; void* pTargetObj; unsigned char bFound; };
struct Stack { char unk00[0x10]; Stack* spNext; ExtraDataList* spExtra; };
BSExtraData* GetOutfitItemExtraData(const ExtraDataList* apList) throw();
class TESBoundObject;
class BGSInventoryItem
{
public:
    TESBoundObject* pObject;
    Stack* spStackData;
    template <class F> BSContainer::ForEachResult ForEachExtraList(F& arFunctor) const;
};
// src: PC_PDB_2019 0x14041fbd0
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<FindOutfitFunctor>(FindOutfitFunctor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kStop;
    Stack* pStack = spStackData;
    while (pStack)
    {
        ExtraDataList* pExtra = pStack->spExtra;
        BSReadWriteLock* pLock = &pExtra->extraRWLock;
        pLock->LockForRead();
        bool bHas = pExtra->extraData.HasExtra(0x8e);
        if (pLock)
            pLock->UnlockRead();
        int bFound;
        unsigned int uiID;
        if (bHas && (uiID = arFunctor.rOutfit->iFormID, GetOutfitItemExtraData(pExtra)->iID == uiID))
            bFound = true;
        else
            bFound = false;
        arFunctor.bFound = (unsigned char)bFound;
        pStack = pStack->spNext;
        eResult = ((unsigned char)bFound != 0) ? BSContainer::kContinue : BSContainer::kStop;
        if (eResult == BSContainer::kStop)
            continue;
        break;
    }
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_FindOutfitFunctor

// @f4 0x14041fc80  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_TESObjectREFR_FindRefFunctor {
class TESObjectREFR;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    bool operator==(BSUntypedPointerHandle arOther) const { return iHandle == arOther.iHandle; }
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(T* apPtr);
};

extern "C" BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;


template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPtr);
};

class TESObjectREFR
{
public:
    class FindRefFunctor;

    uint8_t pad00[0x28];
    uint32_t uiRefCount;   // +0x28
};

inline BSPointerHandle<TESObjectREFR> MakeRefHandle(TESObjectREFR* apPtr)
{
    if (apPtr && (apPtr->uiRefCount & 0x3FF) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apPtr);
}

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

class TESObjectREFR::FindRefFunctor
{
public:
    BSContainer::ForEachResult operator()(ExtraDataList* apList)
    {
        BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
        if (apList->GetOriginalReferenceHandle() == MakeRefHandle(&rRef))
        {
            bFound = true;
            eResult = BSContainer::FER_STOP;
        }
        else
        {
            ++uiStackID;
        }
        return eResult;
    }

    TESObjectREFR& rRef;
    bool bFound;
    unsigned int uiStackID;
};

class TESBoundObject;
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t pad00[0x10];
        Stack* pNextStack;            // +0x10
        ExtraDataList* pExtra;        // +0x18
    };

    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& arFunctor) const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 0x14041fc80
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<TESObjectREFR::FindRefFunctor>(TESObjectREFR::FindRefFunctor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (Stack* pStack = pStackData; eResult == BSContainer::FER_CONTINUE && pStack; pStack = pStack->pNextStack)
        eResult = arFunctor(pStack->pExtra);
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_TESObjectREFR_FindRefFunctor

// @f4 0x14041fd20  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_FindTextDataFunctor {
// src: PC_PDB_2019 0x14041fd20
extern unsigned BSUntypedPointerHandle_21_5_hNull;
struct Handle { explicit Handle(TESObjectREFR* ref); unsigned id; Handle() : id(BSUntypedPointerHandle_21_5_hNull) {} Handle(const Handle& h) : id(h.id) {} };
Handle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR*);
inline Handle fromRef(TESObjectREFR* ref) {
    if (ref && !(ref->m_uiRefCount & 1023)) return Handle();
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
}
class ExtraDataList { public: Handle GetOriginalReferenceHandle() const; };
class BSExtraData;
BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList*);
namespace BSContainer { enum ForEachResult { Stop,Continue }; }
class FindTextDataFunctor {
public:
    TESObjectREFR* reference;
    BSExtraData* text;
    BSContainer::ForEachResult result;
    BSContainer::ForEachResult operator()(ExtraDataList* list) {
        unsigned target = fromRef(reference).id;
        if (list->GetOriginalReferenceHandle().id == target) {
            text = GetTextDisplayDataExtraData(list);
            result = BSContainer::Stop;
        }
        return result;
    }
};
class TESBoundObject;
class BGSInventoryItem {
    struct Stack { char state[16]; Stack* next; ExtraDataList* extra; };
    TESBoundObject* form;
    Stack* stack;
public:
    template<class F> BSContainer::ForEachResult ForEachExtraList(F&) const;
};
template<> BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList(FindTextDataFunctor& arFunctor) const {
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (Stack* node=stack; result == BSContainer::Continue && node; node=node->next) result = arFunctor(node->extra);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_FindTextDataFunctor

// @f4 0x14041fdc0  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_TESObjectREFR_HandleOutfitItemsFunctor {
class TESBoundObject;
class TESObjectREFR;

// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};



// src: f4decomp_symbols.json (GetOutfitItemExtraData)
BSExtraData* GetOutfitItemExtraData(const ExtraDataList* apList);

// A pair of values.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
class BSTTuple {
public:
    BSTTuple(const T1& first, const T2& second) : first(first), second(second) {}

    T1 first;
    T2 second;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 TESObjectREFR::HandleOutfitItemsFunctor (field type)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class A0, class A1>
    void Add(A0 a0, A1 a1)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(a0, a1);
        }
    }
};

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR {
public:
    // Collects the items of one outfit with their stack.  src: PC_PDB_2019 TESObjectREFR::HandleOutfitItemsFunctor
    class HandleOutfitItemsFunctor {
    public:
        // src: PC_PDB_2019 TESObjectREFR::HandleOutfitItemsFunctor::SecondData
        union SecondData {
            ExtraDataList* pExtra;
            uint32_t uiStackID;
        };

        virtual ~HandleOutfitItemsFunctor();

        BSContainer::ForEachResult operator()(ExtraDataList* apList)
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            BSExtraData* pExtra = GetOutfitItemExtraData(apList);
            if (pExtra && static_cast<ExtraOutfitItem*>(pExtra)->iID == uiOutfitID) {
                SecondData kData;
                SetSecondDataFn(apList, uiStackIndex, kData);
                OutfitObjectCollectionA.Add(pCurrentObject, kData);
                result = BSContainer::kStop;
            } else {
                ++uiStackIndex;
            }
            return result;
        }

        BSTArray<BSTTuple<TESBoundObject*, SecondData> > OutfitObjectCollectionA;
        uint32_t uiStackIndex;
        uint32_t uiOutfitID;
        TESBoundObject* pCurrentObject;
        TESObjectREFR& rInventoryOwner;
        void (*SetSecondDataFn)(ExtraDataList* apList, uint32_t auiStackIndex, SecondData& arData);
    };
};

// An item in an inventory.  src: PC_PDB_2019 BGSInventoryItem
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack {
    public:
        virtual ~Stack();

        uint32_t uiRefCount;
        Stack* spNextStack;
        ExtraDataList* spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    // Visits the extra list of every stack.  src: PC_PDB_2019 0x14041fdc0
    BSContainer::ForEachResult ForEachExtraList(TESObjectREFR::HandleOutfitItemsFunctor& arFunctor) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList(TESObjectREFR::HandleOutfitItemsFunctor& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Stack* pStack = spStackData; result == BSContainer::kContinue && pStack; pStack = pStack->spNextStack) {
        result = arFunctor(pStack->spExtra);
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_TESObjectREFR_HandleOutfitItemsFunctor

// @f4 0x14041fea0  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_HasQuestObjectFunctor {
uint64_t ExtraDataList_HasQuestObjectAlias(uint64_t);

uint32_t BGSInventoryItem_ForEachExtraList_HasQuestObjectFunctor(uint64_t self, uint64_t arFunctor)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    uint64_t loopValue9_1 = value151;
    uint32_t loopValue9_2 = 1;
    while (!(loopValue9_1 == 0)) {
        const uint64_t value371 = *reinterpret_cast<const uint64_t*>(loopValue9_1 + 0x18);
        loopValue9_2 = 1;
        const uint64_t callResult461 = ExtraDataList_HasQuestObjectAlias(value371);
        if (!(static_cast<uint8_t>(callResult461) == 0)) {
            *reinterpret_cast<uint8_t*>(arFunctor) = static_cast<uint8_t>(loopValue9_2);
            loopValue9_2 = 0;
        }
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(loopValue9_1 + 0x10);
        loopValue9_1 = value601;
        if (loopValue9_2 == 1) {
            continue;
        } else {
            return loopValue9_2;
        }
    }
    return loopValue9_2;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_HasQuestObjectFunctor

// @f4 0x14041ff00  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_254f362c {
enum ENUM_FORM_ID
{
    kNONE = 0,
    kKYWD = 4,
    kCMPO = 8,
};

class BGSComponent;
class TESBoundObject;

template <class T>
class BSScrapArray;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void Unk05();
    virtual void Unk06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial();
    virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType();
    virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform();
    virtual bool IsBoundObject() const;      // slot 46

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    char pad08[0x1a - 0x08];
    unsigned char cFormType;                 // +1A
};

BaseFormComponent* TESForm_GetFormComponent_2(TESForm* apForm, unsigned int auiComponentType);   // TESForm::GetFormComponent


class BGSInventoryList
{
public:
    unsigned int GetCount(const TESBoundObject* apObject) const;
};

class TESObjectREFR
{
public:
    unsigned int GetKeywordItemCount(const BGSKeyword* apKeyword, ENUM_FORM_ID aeType, bool abUnk, BSScrapArray<TESForm*>* apFoundItems) const;
    unsigned int GetComponentItemCount(BGSComponent* apComponent, bool abUnk) const;

    char pad00[0xe0];
    TESForm* pObjectReference;               // +E0 (data.pObjectReference)
    char padE8[0xf8 - 0xe8];
    BGSInventoryList* pInventoryList;        // +F8
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator {
        iterator(T* apCurrent) : pCurrent(apCurrent) {}
        T& operator*() const { return *pCurrent; }
        iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        T* pCurrent;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

// The lambda's captures (all by reference)
struct CountItemsInListFunctor
{
    __forceinline void operator()(TESForm* apForm) const
    {
        if (apForm->GetFormType() == kKYWD)
        {
            ruiCount += rRef.GetKeywordItemCount(reinterpret_cast<BGSKeyword*>(apForm), kNONE, false, 0);
        }
        else if (apForm->GetFormType() == kCMPO)
        {
            ruiCount += rRef.GetComponentItemCount(reinterpret_cast<BGSComponent*>(apForm), rbFlag);
        }
        else if (apForm->IsBoundObject())
        {
            unsigned int uiItemCount = 0;
            if (rRef.pInventoryList)
            {
                uiItemCount = rRef.pInventoryList->GetCount(reinterpret_cast<TESBoundObject*>(apForm));
            }
            else if (rRef.pObjectReference)
            {
                const TESContainer* pContainer = reinterpret_cast<TESContainer*>(TESForm_GetFormComponent_2(rRef.pObjectReference, 'TNCC'));
                if (pContainer)
                    uiItemCount = pContainer->GetObjectCount(reinterpret_cast<TESObject*>(apForm));
            }
            ruiCount += uiItemCount;
        }
    }

    unsigned int& ruiCount;
    TESObjectREFR& rRef;
    bool& rbFlag;
};

class BGSListForm
{
public:
    char pad00[0x20];
    BSTArray<TESForm*> ArrayOfForms;         // +20
public:
    void ForEachInList(const CountItemsInListFunctor& arFunc);
};

// src: BGSListForm::ForEachInList<lambda> (PC_PDB_2019 0x14041ff00)
void BGSListForm::ForEachInList(const CountItemsInListFunctor& arFunc)
{
    for (TESForm* pForm : ArrayOfForms)
        arFunc(pForm);
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_254f362c

// @f4 0x140420010  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_15f9e00c {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_d6ae7bb7(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_lambda_15f9e00c(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_lambda_15f9e00c(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_d6ae7bb7(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_15f9e00c

// @f4 0x1404200c0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_3fa7211a {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_bc8a8526(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_lambda_3fa7211a(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_lambda_3fa7211a(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_bc8a8526(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_3fa7211a

// @f4 0x140420170  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_81a942c8 {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_e6a68d6b(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_lambda_81a942c8(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_lambda_81a942c8(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_e6a68d6b(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_81a942c8

// @f4 0x140420220  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_8c8cb381 {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8c8cb381(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_a989d63b(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_lambda_8c8cb381(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_lambda_8c8cb381(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8c8cb381(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_a989d63b(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_8c8cb381

// @f4 0x1404202d0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_a7805508 {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_d70e6a83(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_lambda_a7805508(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_lambda_a7805508(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_d70e6a83(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_a7805508

// @f4 0x140420380  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_c68653e8 {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c68653e8(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_c493f158(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_lambda_c68653e8(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_lambda_c68653e8(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c68653e8(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_c493f158(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_c68653e8

// @f4 0x140420430  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_dbe25038 {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_12f4dc6f(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_lambda_dbe25038(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_lambda_dbe25038(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_12f4dc6f(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_dbe25038

// @f4 0x1404204e0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_CollectUsedUniqueIDsVisitor {
class TESBoundObject;
class BGSInventoryList;
struct TESObjectREFR
{
    uint8_t pad0[0xe0]; // +0x0
    TESBoundObject* data_pObjectReference; // +0xe0
    uint8_t pade8[0x10]; // +0xe8
    BGSInventoryList* pInventoryList; // +0xf8
    void ForEachInventoryItem(void* apArg2, bool abSkipIfOriginalContainer);
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern "C" void BGSInventoryList_ForEach_CollectUsedUniqueIDsVisitor(void*, void*);
extern "C" void* TESForm_GetFormComponent_2(void*, int);
void* BGSInventoryItem_GetScratchItem() throw();
extern "C" void TESContainer_ForEachContainerObject_lambda_3b7d2ebb(void*, void*);

static inline void ProcessOriginal(void* container, void* functor)
{
    void* result = TESForm_GetFormComponent_2(container, 0x544e4343);
    if (result != 0)
    {
        StackObj20 tmp;
        tmp.m0 = BGSInventoryItem_GetScratchItem();
        tmp.m8 = functor;
        TESContainer_ForEachContainerObject_lambda_3b7d2ebb(result, &tmp);
    }
}

void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer)
{
    void* inventoryList = pInventoryList;
    if (inventoryList != 0)
    {
        BGSInventoryList_ForEach_CollectUsedUniqueIDsVisitor(inventoryList, arFunctor);
    }
    else if (!abSkipIfOriginalContainer && data_pObjectReference != 0)
    {
        ProcessOriginal(data_pObjectReference, arFunctor);
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_CollectUsedUniqueIDsVisitor

// @f4 0x140420560  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_CopyToListFunctor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_CopyToListFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_ee2581b6(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_CopyToListFunctor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_CopyToListFunctor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_CopyToListFunctor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_ee2581b6(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_CopyToListFunctor

// @f4 0x140420610  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_CountInventoryFunctor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_CountInventoryFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_1ebd4f6f(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_CountInventoryFunctor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_CountInventoryFunctor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_CountInventoryFunctor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_1ebd4f6f(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_CountInventoryFunctor

// @f4 0x1404206c0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_FindFormIDFunctor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_FindFormIDFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_31b7cbe8(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_FindFormIDFunctor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_FindFormIDFunctor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_FindFormIDFunctor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_31b7cbe8(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_FindFormIDFunctor

// @f4 0x140420770  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_FindLeveledItemObjectFunctor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_FindLeveledItemObjectFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_d0eca752(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_FindLeveledItemObjectFunctor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_FindLeveledItemObjectFunctor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_FindLeveledItemObjectFunctor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_d0eca752(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_FindLeveledItemObjectFunctor

// @f4 0x140420820  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_FindOutfitFunctor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_FindOutfitFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_78193e8b(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_FindOutfitFunctor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_FindOutfitFunctor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_FindOutfitFunctor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_78193e8b(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_FindOutfitFunctor

// @f4 0x1404208d0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_TESObjectREFR_FindRefFunctor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_FindRefFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_63fc9b83(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_TESObjectREFR_FindRefFunctor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_TESObjectREFR_FindRefFunctor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_FindRefFunctor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_63fc9b83(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_TESObjectREFR_FindRefFunctor

// @f4 0x140420980  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_FindTextDataFunctor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_FindTextDataFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_d1d17f16(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_FindTextDataFunctor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_FindTextDataFunctor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_FindTextDataFunctor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_d1d17f16(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_FindTextDataFunctor

// @f4 0x140420a30  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestAmmoFunctor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_GetBestAmmoFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_7c1f6f0a(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_GetBestAmmoFunctor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_GetBestAmmoFunctor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_GetBestAmmoFunctor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_7c1f6f0a(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestAmmoFunctor

// @f4 0x140420ae0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestArmorFunctor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_GetBestArmorFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_b3ff7820(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_GetBestArmorFunctor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_GetBestArmorFunctor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_GetBestArmorFunctor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_b3ff7820(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestArmorFunctor

// @f4 0x140420b90  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestLightFunctor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_GetBestLightFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_fe945bdb(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* subF8;

    void TESObjectREFR_ForEachInventoryItem_GetBestLightFunctor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_GetBestLightFunctor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_GetBestLightFunctor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_fe945bdb(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestLightFunctor

// @f4 0x140420c40  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestWeaponFunctor {
// BSReadWriteLock (write side used here).
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t uiWriterThread;
    volatile uint32_t lockCount;
};

// Holds the write lock for its scope.
struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Item;

struct ItemList
{
    void BSTArray_ForEach_GetBestWeaponFunctor(Item* item) throw();
};

struct BGSInventoryList
{
    char pad00[0x58];
    ItemList DataA;           // 0x58
    char pad59[0x78 - 0x59];
    BSReadWriteLock RWLock;     // 0x78
};

struct PendingItem
{
    void* owner;
    Item* item;
};

struct Component
{
    void TESContainer_ForEachContainerObject_lambda_9b7a32b3(PendingItem* pending);
};

Component* TESForm_GetFormComponent_2(void* form, uint32_t type);    // finds a component by type
void* BGSInventoryItem_GetScratchItem();

class TESBoundObject;
class TESObjectREFR
{
public:
    void TESObjectREFR_ForEachInventoryItem_GetBestWeaponFunctor(Item* item, bool runtimeOnly);

    char pad00[0xE0];
    TESBoundObject* data_pObjectReference;                     // 0xE0
    char padE8[0xF8 - 0xE8];
    BGSInventoryList* pInventoryList;     // 0xF8
};

// Adds the item to the runtime list under its lock; without runtime data, queues it on the base form's 'CCNT' component.
void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_GetBestWeaponFunctor(Item* arFunctor, bool abSkipIfOriginalContainer)
{
    BGSInventoryList* data = pInventoryList;
    if (data)
    {
        BSAutoWriteLock guard(&data->RWLock);
        data->DataA.BSTArray_ForEach_GetBestWeaponFunctor(arFunctor);
    }
    else if (!abSkipIfOriginalContainer && data_pObjectReference)
    {
        Component* component = TESForm_GetFormComponent_2(data_pObjectReference, 'TNCC');
        if (component)
        {
            PendingItem pending = { BGSInventoryItem_GetScratchItem(), arFunctor };
            component->TESContainer_ForEachContainerObject_lambda_9b7a32b3(&pending);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestWeaponFunctor

// @f4 0x140420cf0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_GetKeywordItemCountFunctor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_GetKeywordItemCountFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_9301049b(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_GetKeywordItemCountFunctor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_GetKeywordItemCountFunctor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_GetKeywordItemCountFunctor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_9301049b(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GetKeywordItemCountFunctor

// @f4 0x140420da0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_GetWornMaskVisitor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_GetWornMaskVisitor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_6f174649(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_GetWornMaskVisitor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_GetWornMaskVisitor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_GetWornMaskVisitor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_6f174649(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GetWornMaskVisitor

// @f4 0x140420e50  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_HasAliasedObjectFunctor {
// BSReadWriteLock (write side used here).
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t uiWriterThread;
    volatile uint32_t lockCount;
};

// Holds the write lock for its scope.
struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Item;

struct ItemList
{
    void BSTArray_ForEach_HasAliasedObjectFunctor(Item* item) throw();
};

struct BGSInventoryList
{
    char pad00[0x58];
    ItemList DataA;           // 0x58
    char pad59[0x78 - 0x59];
    BSReadWriteLock RWLock;     // 0x78
};

struct PendingItem
{
    void* owner;
    Item* item;
};

struct Component
{
    void TESContainer_ForEachContainerObject_lambda_674b5da7(PendingItem* pending);
};

Component* TESForm_GetFormComponent_2(void* form, uint32_t type);    // finds a component by type
void* BGSInventoryItem_GetScratchItem();

class TESBoundObject;
class TESObjectREFR
{
public:
    void TESObjectREFR_ForEachInventoryItem_HasAliasedObjectFunctor(Item* item, bool runtimeOnly);

    char pad00[0xE0];
    TESBoundObject* data_pObjectReference;                     // 0xE0
    char padE8[0xF8 - 0xE8];
    BGSInventoryList* pInventoryList;     // 0xF8
};

// Adds the item to the runtime list under its lock; without runtime data, queues it on the base form's 'CCNT' component.
void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_HasAliasedObjectFunctor(Item* arFunctor, bool abSkipIfOriginalContainer)
{
    BGSInventoryList* data = pInventoryList;
    if (data)
    {
        BSAutoWriteLock guard(&data->RWLock);
        data->DataA.BSTArray_ForEach_HasAliasedObjectFunctor(arFunctor);
    }
    else if (!abSkipIfOriginalContainer && data_pObjectReference)
    {
        Component* component = TESForm_GetFormComponent_2(data_pObjectReference, 'TNCC');
        if (component)
        {
            PendingItem pending = { BGSInventoryItem_GetScratchItem(), arFunctor };
            component->TESContainer_ForEachContainerObject_lambda_674b5da7(&pending);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_HasAliasedObjectFunctor

// @f4 0x140420f00  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_HasQuestObjectFunctor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_HasQuestObjectFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_94c0e5ce(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_HasQuestObjectFunctor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_HasQuestObjectFunctor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_HasQuestObjectFunctor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_94c0e5ce(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_HasQuestObjectFunctor

// @f4 0x140420fb0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_InitWornFunctor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_ac7e0394(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_InitWornFunctor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_InitWornFunctor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_ac7e0394(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_InitWornFunctor

// @f4 0x140421060  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_RemoveOutfitItemsFunctor {
struct BGSInventoryList {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t DataA_pBuffer;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_RemoveOutfitItemsFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_de77710d(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESBoundObject;
struct TESObjectREFR {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    TESBoundObject* data_pObjectReference;
    uint64_t ue8, uf0;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_ForEachInventoryItem_RemoveOutfitItemsFunctor(void* arg, bool skip);
};

void TESObjectREFR::TESObjectREFR_ForEachInventoryItem_RemoveOutfitItemsFunctor(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* s = pInventoryList;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_RemoveOutfitItemsFunctor(&s->DataA_pBuffer, arFunctor);
    } else if (!abSkipIfOriginalContainer && data_pObjectReference) {
        void* p = TESForm_GetFormComponent_2(data_pObjectReference, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arFunctor;
            TESContainer_ForEachContainerObject_lambda_de77710d(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_RemoveOutfitItemsFunctor

// @f4 0x140421120  shared/formcomponents/BGSKeywordForm.h:64
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_7ac7f0f8_TESObjectREFR {
struct BGSKeyword;
struct BSScrapArrayKeyword;
struct BGSKeywordForm;

// AddUnique<BGSKeyword const *, BSScrapArrayAllocator>  // src: PDB 1.10.155
void AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(BSScrapArrayKeyword* pArray, const BGSKeyword** ppKeyword);

struct BGSKeywordFormVtbl // src: PDB 1.10.155
{
    void* dtr_BaseFormComponent;
    void* GetFormComponentType;
    void* InitializeDataComponent;
    void* ClearDataComponent;
    void* InitComponent;
    void* CopyComponent;
    void* CopyComponent2;
    BGSKeyword* (*GetDefaultKeyword)(BGSKeywordForm* pForm);
};

struct BGSKeywordForm // src: PDB 1.10.155
{
    BGSKeywordFormVtbl* vtable;
    void* keywordFormBase;
    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

struct CollectAllKeywordsFunctor // src: PDB 1.10.155
{
    BSScrapArrayKeyword* arOutKeywordA;
};

// BGSKeywordForm::ForEachKeyword<CollectAllKeywordsFunctor>  // src: PDB 1.10.155
void BGSKeywordForm_ForEachKeyword_lambda_7ac7f0f8_TESObjectREFR(BGSKeywordForm* pForm, CollectAllKeywordsFunctor* arFunc)
{
    const BGSKeyword* keyword;
    unsigned int i = 0;
    for (; i < pForm->uiNumKeywords; ++i)
    {
        keyword = pForm->pKeywordsA[i];
        if (keyword != nullptr)
            AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(arFunc->arOutKeywordA, &keyword);
    }

    if (BGSKeyword* defaultKeyword = pForm->vtable->GetDefaultKeyword(pForm))
    {
        keyword = defaultKeyword;
        AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(arFunc->arOutKeywordA, &keyword);
    }
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_7ac7f0f8_TESObjectREFR

// @f4 0x1404211a0  shared/formcomponents/BGSKeywordForm.h:81
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_7ac7f0f8_TESObjectREFR_2 {
// Release one slot owned by the holder.  The slot holds a pointer that the
// holder consumes (it is passed by address so it can be cleared).
extern "C" void AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(void* holder, void** slot);

// A container of pointers whose trailing block is obtained through its
// vtable (slot 7).  src: reasoned name -- destructor-like release helper.
struct BGSKeywordForm {
    virtual void* vt0() = 0;
    virtual void* vt1() = 0;
    virtual void* vt2() = 0;
    virtual void* vt3() = 0;
    virtual void* vt4() = 0;
    virtual void* vt5() = 0;
    virtual void* vt6() = 0;
    virtual void* tail() = 0;   // vtable + 0x38

    void* reserved;             // 0x8
    void** pKeywordsA;                // 0x10
    uint32_t uiNumKeywords;              // 0x18
    void ForEachKeyword(void** holder);
};

// BGSKeywordForm_ForEachKeyword_lambda_7ac7f0f8_TESObjectREFR_2: release every element of the array, then its trailing block.
void BGSKeywordForm::ForEachKeyword(void** arFunc)
{
    void* slot;
    for (uint32_t i = 0; i < uiNumKeywords; ++i) {
        slot = pKeywordsA[i];
        if (slot)
            AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(*arFunc, &slot);
    }
    void* tail = this->tail();
    if (tail) {
        slot = tail;
        AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(*arFunc, &slot);
    }
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_7ac7f0f8_TESObjectREFR_2

// @f4 0x140421310  shared/extradata/ExtraDataObjects.h:1302
namespace ns_ExtraLinkedRef_ForEachPair_lambda_9109c88b {
struct ExtraLinkedRef
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
    void ForEachPair(void* source, uint8_t flag);
};

struct CallArgs
{
    void* unknown000;
    void* unknown008;
    uint8_t* flagPtr;
};

void BSTArray_ForEach_lambda_e4761c29(void* object, CallArgs* args);

void ExtraLinkedRef::ForEachPair(void* arFunc, uint8_t abWarn)
{
    CallArgs args;
    args.unknown000 = arFunc;
    args.unknown008 = this;
    args.flagPtr = &abWarn;
    BSTArray_ForEach_lambda_e4761c29(&unknown018, &args);
}
}   // namespace ns_ExtraLinkedRef_ForEachPair_lambda_9109c88b

// @f4 0x140421340  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_2deb3095 {
// The stack state.  src: PC_PDB_2019
class InventoryStackState
{
public:
    char pad000[0x10];
};

// One inventory stack.  src: PC_PDB_2019
class Stack : public InventoryStackState
{
public:
    Stack* m_pNext;   // 0x10
};

// The inventory item.  src: PC_PDB_2019
class TESBoundObject;
class BGSInventoryItem
{
public:
    TESBoundObject* pObject;       // 0x00
    Stack* spStackData;  // 0x08
};

// The lambda's captures.  src: reasoned
struct Functor
{
    InventoryStackState const** m_ppState;   // 0x00
    int* m_pCounter;                         // 0x08
};

// Compares two stack states.  src: PC_PDB_2019
extern "C" bool BGSInventoryItem_Stack_operator_eq(InventoryStackState const* a1, InventoryStackState const* a2);

// Visits every stack.  src: PC_PDB_2019 0x140421340
int BGSInventoryItem_ForEachStack_lambda_2deb3095(BGSInventoryItem const* self, Functor const* arFunctor)
{
    int result = 1;
    Stack* p = self->spStackData;
    while (p != NULL)
    {
        if (BGSInventoryItem_Stack_operator_eq(p, *arFunctor->m_ppState))
            result = 0;
        else
        {
            ++(*arFunctor->m_pCounter);
            result = 1;
        }
        p = p->m_pNext;
        if (result == 1)
            continue;
        break;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_2deb3095

// @f4 0x1404214a0  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_7f190115 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A form.  src: RTTI

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI


// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_7f190115afd2b238b8f037e066b1602c_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_7f190115(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_7f190115afd2b238b8f037e066b1602c_: finds out whether no other stack has the same data as one stack (its type
// has no name in C++).
struct UniqueStack7f190115 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if (self != &stack && stack.count != 0 && self->HaveEquivalentStackData(&stack)) {
            unique = false;
        }
        return unique ? BSContainer::kContinue : BSContainer::kStop;
    }

    const InventoryStackState*& self;
    bool& unique;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_lambda_7f190115<UniqueStack7f190115>(UniqueStack7f190115& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_7f190115

// @f4 0x1404216e0  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_e49b2a42 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A form.  src: RTTI

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI

// src: RTTI

// A handle to a game object: an index and a use count in 32 bits.  src: modding community (CommonLibF4); layout src:
// reasoned
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of one type.  src: modding community (CommonLibF4)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    bool operator==(const BSPointerHandle& other) const { return untyped.handle == other.untyped.handle; }

    Handle untyped;
};

// src: RTTI
class ExtraDataList {
public:
    // src: modding community (Buffout 4 PDB)
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_e49b2a423839891195d279590112f581_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_e49b2a42(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_e49b2a423839891195d279590112f581_: finds the index of the stack whose original reference is one reference
// (its type has no name in C++).
struct FindRefStackE49b2a42 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        const BSPointerHandle<TESObjectREFR>& wanted = handle;
        if (stack.extra->GetOriginalReferenceHandle() == wanted) {
            found = index;
        } else {
            ++index;
        }
        return found == -1 ? BSContainer::kContinue : BSContainer::kStop;
    }

    const BSPointerHandle<TESObjectREFR>& handle;
    int32_t& found;
    int32_t& index;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_lambda_e49b2a42<FindRefStackE49b2a42>(FindRefStackE49b2a42& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_e49b2a42

// @f4 0x140421870  shared/misc/BGSInventoryItem.h:256
namespace ns_BGSInventoryItem_ForEachStack_CountInventoryFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A form.  src: RTTI

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI


// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// Counts the items of an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct CountInventoryFunctor {
    // CountInventoryFunctor::IsPlayable  // src: modding community (Buffout 4 PDB)
    bool IsPlayable(TESBoundObject* object, TBO_InstanceData* instance);

    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if (!playableOnly || IsPlayable(object, stack.extra->GetInstanceData())) {
            if (!equippedOnly || (stack.flags & 7) != 0) {
                uint32_t n = stack.count;
                count += n < 1 ? 1 : n;
            }
        }
        return BSContainer::kContinue;
    }

    TESBoundObject* object;
    int32_t count;      // src: reasoned (+0x8)
    bool playableOnly;  // src: reasoned (+0xc)
    bool equippedOnly;  // src: reasoned (+0xd)
};

// Calls the functor on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<CountInventoryFunctor>(CountInventoryFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_CountInventoryFunctor

// @f4 0x140421930  shared/misc/BGSInventoryItem.h:256
namespace ns_BGSInventoryItem_ForEachStack_TESObjectREFR_FindLeveledItemObjectFunctor {
// src: reasoned
struct Stack {
    uint64_t unknown00;
    uint64_t unknown08;
    Stack* spNextStack;
    void* spExtra;
    uint32_t uiCount;
};

// src: reasoned
struct BGSInventoryItem {
    uint64_t pObject;
    Stack* spStackData;
};

// What the search is looking for, and what it found.  src: reasoned
struct FindLeveledItemObjectFunctor {
    uint32_t iLevItemFormID;
    uint32_t unknown04;
    void* pFoundObj;
    void** pCurrentItem;
    uint32_t uiStackID;
    uint32_t uiCount;
};

uint32_t ExtraDataList_GetExtraLevelItemFormID(void* form);

int BGSInventoryItem_ForEachStack_TESObjectREFR_FindLeveledItemObjectFunctor(BGSInventoryItem* list, FindLeveledItemObjectFunctor* arFunctor)
{
    int result = 1;
    Stack* node = list->spStackData;
    do {
        if (!node)
            break;
        if (ExtraDataList_GetExtraLevelItemFormID(node->spExtra) == arFunctor->iLevItemFormID) {
            arFunctor->pFoundObj = *arFunctor->pCurrentItem;
            arFunctor->uiCount = node->uiCount;
            result = 0;
        } else {
            ++arFunctor->uiStackID;
            arFunctor->pFoundObj = 0;
            arFunctor->uiCount = 0;
            result = 1;
        }
        node = node->spNextStack;
    } while (result == 1);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_TESObjectREFR_FindLeveledItemObjectFunctor

// @f4 0x1404219a0  shared/misc/BGSInventoryItem.h:256
namespace ns_BGSInventoryItem_ForEachStack_GetKeywordItemCountFunctor {
struct Stack {
    char pad00[0x10];
    Stack* spNextStack;       // 0x10
    char pad18[8];
    uint32_t uiCount;            // 0x20
    uint32_t flags;             // 0x24
};

struct GetKeywordItemCountFunctor {
    void* pOutObjectsA;               // 0x00
    void* pBaseKeywords;                 // 0x08
    void* pKeyword;                 // 0x10
    char field18[8];            // 0x18
    uint32_t uiCount;             // 0x20
    char pad24[4];
    uint8_t bEquippedOnly;           // 0x28
};

bool BGSInventoryItem_Stack_HasKeyword(Stack* node, void* a, void* b) throw();
void AddUnique_TESForm_BSScrapArrayAllocator(void* target, void* field) throw();

struct BGSInventoryItem {
    char pad00[8];
    Stack* spStackData;       // 0x08
    int BGSInventoryItem_ForEachStack_GetKeywordItemCountFunctor(GetKeywordItemCountFunctor* context);
};

int BGSInventoryItem::BGSInventoryItem_ForEachStack_GetKeywordItemCountFunctor(GetKeywordItemCountFunctor* arFunctor)
{
    Stack* node = spStackData;
    bool done = false;
    while (!done)
    {
        if (!node)
            done = true;
        else
        {
            if (!arFunctor->bEquippedOnly || (node->flags & 7))
            {
                if (BGSInventoryItem_Stack_HasKeyword(node, arFunctor->pKeyword, arFunctor->pBaseKeywords))
                {
                    arFunctor->uiCount += node->uiCount;
                    if (arFunctor->pOutObjectsA)
                        AddUnique_TESForm_BSScrapArrayAllocator(arFunctor->pOutObjectsA, arFunctor->field18);
                }
            }
            node = node->spNextStack;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_GetKeywordItemCountFunctor

// @f4 0x140421c00  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopic_BGSScene_TESObjectREFR {
// One 24-byte slot of the hash table's bucket array.
struct Entry {
    uint64_t m_key;             // +0x00
    uint64_t m_value;           // +0x08
    Entry* m_next;    // +0x10
};

// Stand-in for the hash table head (Q5 flagged until include/ has the class).
struct Table {
    uint32_t unk00;             // +0x00
    uint32_t m_bucketCount;     // +0x04
    void* unk08;                // +0x08
    Entry* m_end;     // +0x10

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopic_BGSScene_TESObjectREFR(Entry* buckets, uint32_t hash, const uint64_t* key, uint64_t* out);
};

// Looks up key in the bucket chain of the bucket array and copies the
// matched entry's value into out. Returns whether an entry was found.
bool Table::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopic_BGSScene_TESObjectREFR(Entry* apTable, uint32_t auiHashValue,
                                     const uint64_t* aKey, uint64_t* aValue)
{
    Entry* found = 0;
    if (apTable != 0) {
        Entry* e = &apTable[auiHashValue & (m_bucketCount - 1)];
        if (e != 0 && e->m_next != 0) {
            uint64_t k = *aKey;
            for (;;) {
                if (e->m_key == k) {
                    found = e;
                    break;
                }
                e = e->m_next;
                if (e != 0 && e != m_end)
                    continue;
                break;
            }
        }
    }
    bool ok = (found != 0);
    if (ok)
        *aValue = found->m_value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopic_BGSScene_TESObjectREFR

// @f4 0x140421c70  bscore/BSTScatterTable.h:342
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_RefrAudioUtils_RefrLoopingSoundEntry_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}

// @f4 0x140421d40  shared/animation/animationsystemmanagerutils.h:92
// AnimationSystemUtils::GetEventSourcePointersFromGraph<BSAnimationGraphEvent> // src: PDB 1.10.155

extern "C" void BSAnimationGraphManager_ForEachAnimationGraph_BSAnimationGraphEvent(void* pGraphManager, void* pFunctor);

bool AnimationSystemUtils_GetEventSourcePointersFromGraph_BSAnimationGraphEvent_BSTSmartPointer(void** aspGraphManager, void* arpEventSourceA)
{
    void* pPtr = *aspGraphManager;
    if (pPtr != nullptr) {
        struct {
            void* rEventSourceA;
            bool bSuccessful;
        } functor;
        functor.rEventSourceA = arpEventSourceA;
        functor.bSuccessful = false;
        BSAnimationGraphManager_ForEachAnimationGraph_BSAnimationGraphEvent(pPtr, &functor);
        return functor.bSuccessful;
    }
    return false;
}

// @f4 0x140421f00  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_4a6cf03d {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_4a6cf03d(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag() {
        etMemContextS = prev;
    }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_4a6cf03d(subMap, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_4a6cf03d

// @f4 0x140422040  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_be24b7a4 {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_be24b7a4(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_be24b7a4(subMap, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_be24b7a4

// @f4 0x140422300  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ActorValueEvents_ActorValueChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkActorValueEvents_ActorValueChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkActorValueEvents_ActorValueChangedEvent* a, const BSTEventSinkActorValueEvents_ActorValueChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_ActorValueEvents_ActorValueChangedEvent_ArrayEqualFunctor(BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray& arArray, BSTEventSinkActorValueEvents_ActorValueChangedEvent*& arValue, BSTEventSinkActorValueEvents_ActorValueChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkActorValueEvents_ActorValueChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ActorValueEvents_ActorValueChangedEvent_ArrayEqualFunctor

// @f4 0x140422360  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ActorValueEvents_ActorValueChangedEvent {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_ActorValueEvents_ActorValueChangedEvent(BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray& arArray, BSTEventSinkActorValueEvents_ActorValueChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorValueEvents_ActorValueChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ActorValueEvents_ActorValueChangedEvent

// @f4 0x1404223c0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSAnimationGraphEvent_ArrayEqualFunctor {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent>*, BSTEventSink<BSAnimationGraphEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSAnimationGraphEventEqualFunctor {
    bool operator()(const BSTEventSinkBSAnimationGraphEvent* a, const BSTEventSinkBSAnimationGraphEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BSAnimationGraphEvent_ArrayEqualFunctor(BSTEventSinkBSAnimationGraphEventPtrArray& arArray, BSTEventSinkBSAnimationGraphEvent*& arValue, BSTEventSinkBSAnimationGraphEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSAnimationGraphEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSAnimationGraphEvent_ArrayEqualFunctor

// @f4 0x140422420  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSAnimationGraphEvent {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BSAnimationGraphEvent(BSTEventSinkBSAnimationGraphEventPtrArray& arArray, BSTEventSinkBSAnimationGraphEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSAnimationGraphEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSAnimationGraphEvent

// @f4 0x140422480  bscore/bstarrayalg.h:305
namespace ns_IsInArray_InventoryInterface_CountChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTEventSink<InventoryInterface::CountChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryInterface_CountChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryInterface_CountChangedEvent* a, const BSTEventSinkInventoryInterface_CountChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_InventoryInterface_CountChangedEvent_ArrayEqualFunctor(BSTEventSinkInventoryInterface_CountChangedEventPtrArray& arArray, BSTEventSinkInventoryInterface_CountChangedEvent*& arValue, BSTEventSinkInventoryInterface_CountChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_InventoryInterface_CountChangedEvent_ArrayEqualFunctor

// @f4 0x1404224e0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_InventoryInterface_CountChangedEvent {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_InventoryInterface_CountChangedEvent(BSTEventSinkInventoryInterface_CountChangedEventPtrArray& arArray, BSTEventSinkInventoryInterface_CountChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_InventoryInterface_CountChangedEvent

// @f4 0x140422540  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Activation_Event_ArrayEqualFunctor {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Activation::Event>*, BSTEventSink<Activation::Event>*>: tells whether two items are the same.
struct BSTEventSinkActivation_EventEqualFunctor {
    bool operator()(const BSTEventSinkActivation_Event* a, const BSTEventSinkActivation_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Activation_Event_ArrayEqualFunctor(BSTEventSinkActivation_EventPtrArray& arArray, BSTEventSinkActivation_Event*& arValue, BSTEventSinkActivation_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkActivation_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Activation_Event_ArrayEqualFunctor

// @f4 0x1404225a0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Activation_Event {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_Activation_Event(BSTEventSinkActivation_EventPtrArray& arArray, BSTEventSinkActivation_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActivation_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Activation_Event

// @f4 0x140422600  bscore/bstarrayalg.h:315
namespace ns_IsInObjectArena_NiPointer {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedPointerArray_Contains(SegmentedPointerArray* arObjectArena, void* const* arValue)
{
    SegmentIterator it = arObjectArena->Begin();
    void** end = arObjectArena->Normalize(arObjectArena->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *arValue)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return false;
}
}   // namespace ns_IsInObjectArena_NiPointer

// @f4 0x1404226e0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_TESObjectREFR {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_TESObjectREFR(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                aFunctor(entry, entry + 2);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESObjectREFR
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1404227a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_RefrAudioUtils_RefrLoopingSoundEntry {
void MemoryManager_Deallocate(void*,void*,bool);
void MemoryManager_UpdateInitState(void*,int*);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct RefrLoopingSoundEntry {
    long uiRefCount;
};

struct CacheEntry {
    uint32_t key;
    uint32_t unk04;
    RefrLoopingSoundEntry* shared;
    int64_t handle;
};

struct CacheTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    CacheEntry* entries;
};

typedef void (*ReleaseCallback)(uint32_t* key, RefrLoopingSoundEntry** shared);

int BSTScatterTableBase_KillTable_RefrAudioUtils_RefrLoopingSoundEntry(CacheTable* self, ReleaseCallback aFunctor, bool abFreeMemory)
{
    CacheEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->handle != 0)
            {
                uint32_t key = entry->key;
                aFunctor(&key, &entry->shared);
                RefrLoopingSoundEntry* shared = entry->shared;
                entry->handle = 0;
                if (shared != nullptr)
                {
                    if (_InterlockedDecrement(&shared->uiRefCount) == 0)
                    {
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shared, false);
                    }
                }
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            CacheEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, released, false);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_RefrAudioUtils_RefrLoopingSoundEntry

// @f4 0x1404229e0  game/savegame/buffers/BGSSaveGameBuffer.h:147
namespace ns_BGSSaveGameBuffer_SaveSimpleData_NiQuaternion {
struct BGSSaveGameBuffer;
struct Arg1;
struct Blob2;

struct BGSSaveGameBuffer
{
	char pad00[0x8];
	unsigned __int64 Buffer;
	unsigned int iBufferSize;
	unsigned int u14;
    unsigned int SaveSimpleData(Arg1* apArg1);
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Blob2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer*, unsigned int);

unsigned int BGSSaveGameBuffer::SaveSimpleData(Arg1* aData)
{
	unsigned int v0 = u14 + 0x10;
	if ((v0) > iBufferSize)
	{
	BGSSaveGameBuffer_ExpandBuffer(this, v0);
	}
	Blob2* u142 = (Blob2*)(Buffer + (unsigned __int64)u14);
	(*(Blob2*)(Buffer + (unsigned __int64)u14)).u0 = aData->u0;
	u142->u4 = aData->u4;
	u142->u8 = aData->u8;
	unsigned int v2 = aData->uc;
	u142->uc = v2;
	u14 = v0;
	return v2;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_NiQuaternion

// @f4 0x140422a40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_ushort_bool_NoOpPreviousValueFunctor {
// src: PC_PDB_2019 0x140422a40

struct Entry {
    uint16_t key;
    bool     value;
    uint8_t  pad03[5];
    Entry* next;
};

struct Table {
    uint32_t uiUnknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
};

namespace BSCRC32 { void GenerateCRC(uint32_t& auiResult, uint32_t auiKey, uint32_t auiMode); }
extern "C" Entry* BSTScatterTableKernel_GetNewEntry_ushort_bool(Table* apThis, Entry* apTable);

bool BSTScatterTableKernel_SetAt_ushort_bool_NoOpPreviousValueFunctor(Table* apThis, Entry* apTable, uint32_t auiHashValue, uint16_t const& aKey, bool const& aValue, void* arPreviousValueHandler)
{
    (void)arPreviousValueHandler;
    bool result = false;
    if (apTable)
    {
        uint32_t uiIndex = (apThis->uiSize - 1) & auiHashValue;
        Entry* pEntry = &apTable[uiIndex];
        uint16_t wanted = aKey;

        if (!pEntry->next)
        {
            Entry* pOld = pEntry;
            Entry* pTerm = apThis->pTerminator;
            pOld->key = wanted;
            pOld->value = aValue;
            pOld->next = pTerm;
            --apThis->uiFree;
            result = true;
        }
        else
        {
            Entry* pCur = pEntry;
            Entry* pFound = 0;
            do
            {
                if (pCur->key == wanted)
                {
                    pFound = pCur;
                    break;
                }
                pCur = pCur->next;
            } while (pCur != apThis->pTerminator);

            if (pFound)
            {
                pFound->value = aValue;
                result = true;
            }
            else
            {
            Entry* pNew = BSTScatterTableKernel_GetNewEntry_ushort_bool(apThis, apTable);
            if (pNew)
            {
                uint32_t crc;
                BSCRC32::GenerateCRC(crc, pEntry->key, 0);
                uint32_t uiNewIndex = (apThis->uiSize - 1) & crc;
                Entry* pNewEntry = &apTable[uiNewIndex];

                if (pEntry == pNewEntry)
                {
                    Entry* pOld = pEntry;
                    Entry* pNext = pOld->next;
                    pNew->key = aKey;
                    pNew->value = aValue;
                    pNew->next = pNext;
                    pOld->next = pNew;
                }
                else
                {
                    Entry* pPrev = pNewEntry;
                    while (pPrev->next != pEntry)
                        pPrev = pPrev->next;

                    memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
                    pPrev->next = pNew;
                    Entry* pOld = pEntry;
                    uint16_t k = aKey;
                    Entry* pTerm = apThis->pTerminator;
                    pOld->key = k;
                    pOld->value = aValue;
                    pOld->next = pTerm;
                }
                result = true;
            }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ushort_bool_NoOpPreviousValueFunctor

// @f4 0x140422bd0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);

}

struct SmartPtr {
    RefObj* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RefrAudioUtils(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool BSTScatterTableKernel_SetAt_TESObjectREFR(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x140422bd0
bool ScatterTable::BSTScatterTableKernel_SetAt_TESObjectREFR(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RefrAudioUtils(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR

// @f4 0x140422db0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_ushort_bool_BSTScatterTableKernel {
// BSTScatterTableBase_SetAtImpl_ushort_bool_BSTScatterTableKernel: inserts a key and its value into a scatter table keyed by 16-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.


void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint16_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 16-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_ushort_bool_NoOpPreviousValueFunctor(Entry* table, uint32_t hash, const uint16_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_ushort_bool();  // grows the table
    void BSTScatterTableBase_SetAtImpl_ushort_bool_BSTScatterTableKernel(const uint16_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_ushort_bool_BSTScatterTableKernel(const uint16_t& aKey, const TableValue& aValue, bool& arPreviousValue)
{
    uint32_t hash = HashKey(aKey);
    while (!BSTScatterTableKernel_SetAt_ushort_bool_NoOpPreviousValueFunctor(entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_ushort_bool();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ushort_bool_BSTScatterTableKernel

// @f4 0x140422e40  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESObjectREFR(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RefrAudioUtils(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectREFR(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESObjectREFR(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_RefrAudioUtils(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR

// @f4 0x140422fc0  shared/tesforms/world/TESObjectREFR.cpp:2726
namespace ns_TraverseAttachReferences_lambda_df62b8da {
// src: PDB 1.10.155 -- TESObjectREFR::FinishLoadGame traversal lambda
enum BSVisitControl {
    kVisitContinue = 0,
    kVisitStop = 1,
    kVisitSkip = 2
};

class NiRefObject {
public:
    virtual void Unknown0();
    virtual void DeleteThis();

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

class ChildEntry {
public:
    virtual void Unknown0();
    ChildEntry* next;
};

class ExtraDataList;
class TESObjectREFR {
public:
    virtual void Unknown0();
    char pad08[0x18];
    NiRefObject handleRef;
    char pad30[0x18];
    char graphHolder[0xb8];
    ExtraDataList* spExtraList;
};

struct VisitVisitor {
    unsigned char* active;
};

struct SmartPtr {
    TESObjectREFR* m_pObject;
};

bool IAnimationGraphManagerHolder_HasAnimationGraphManager(void* graphHolder);
ChildEntry* ExtraDataList_GetAttachRefChildren(void* extraList);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ChildEntry* entry, SmartPtr* child);

// Walks a node and its attached children depth first until the visitor stops.
int TraverseAttachReferences_lambda_df62b8da(TESObjectREFR* apRefr, VisitVisitor* arFunc)
{
    if (apRefr != nullptr) {
        TESObjectREFR* child;
        ChildEntry* link;
        SmartPtr spattachChild;
        unsigned int active = IAnimationGraphManagerHolder_HasAnimationGraphManager(apRefr->graphHolder);
        *arFunc->active = static_cast<unsigned char>(active);
        int result = *arFunc->active != NVAPI_INACTIVE;
        if (result == kVisitSkip)
            return BSVisit::Continue;

        link = ExtraDataList_GetAttachRefChildren(apRefr->spExtraList);
        while (link != nullptr) {
            if (result == kVisitStop)
                break;
            spattachChild.m_pObject = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(link, &spattachChild);

            // The smart-pointer copy is sequenced before reading its object.
            SmartPtr resolved = spattachChild;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            child = resolved.m_pObject;

            if (child != nullptr)
                result = TraverseAttachReferences_lambda_df62b8da(child, arFunc);
            link = link->next;
            if (child != nullptr)
                child->handleRef.DecRef();
        }
        return result;
    }
    return BSVisit::Continue;
}
}   // namespace ns_TraverseAttachReferences_lambda_df62b8da

// @f4 0x1404230b0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_1c3e61f1 {
struct TraversalVisitor;

int TESObjectREFR_lambda_1c3e61f1_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_1c3e61f1(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = TESObjectREFR_lambda_1c3e61f1_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_1c3e61f1(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_1c3e61f1

// @f4 0x140423180  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_4ae5afbd {
struct TraversalVisitor;

int TESObjectREFR_lambda_4ae5afbd_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_4ae5afbd(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = TESObjectREFR_lambda_4ae5afbd_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_4ae5afbd(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_4ae5afbd

// @f4 0x140423250  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_5c5ea8f4 {
struct Node;
struct Leaf;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual Leaf* IsLight();
};

struct Leaf {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(int arg);
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

extern void* BSShaderManager_St;

void ShadowSceneNode_AddLight_NiLight(void* manager, Leaf* leaf, bool flag);

int BSVisit_TraverseScenegraphAVObjects_lambda_5c5ea8f4(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->IsLight()) {
            leaf->SetAppCulled(0);
            ShadowSceneNode_AddLight_NiLight(BSShaderManager_St, leaf, true);
        }
        if (Node* node = apAVObject->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_5c5ea8f4(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_5c5ea8f4

// @f4 0x140423330  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_5ec7cd0a {
struct Node;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(int arg);
};

struct Node {
    uint8_t field00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

int BSVisit_TraverseScenegraphAVObjects_lambda_5ec7cd0a(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        apAVObject->SetAppCulled(0);
        Node* node = apAVObject->unk20();
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_5ec7cd0a(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_5ec7cd0a

// @f4 0x1404233e0  bsmain/bsnodevisitation.h:431
struct TraversalVisitor;

int TESObjectREFR_lambda_6436565b_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_6436565b(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = TESObjectREFR_lambda_6436565b_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_6436565b(child, visitor);
                }
            }
        }
    }
    return result;
}

// @f4 0x1404234b0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_6ff0289a {
struct Child;

struct Node
{
	virtual void v00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void v03();
	virtual Node* GetOwner();   // slot 4 (+0x20)
	virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
	virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
	virtual void* GetKey();               // slot 20 (+0xa0)
	char pad[0x128 - 8];
	Node** children;            // +0x128
	char pad2[0x132 - 0x130];
	uint16_t childCount;                  // +0x132
};

extern void* BSShaderManager_St;
void ShadowSceneNode_RemoveLight_NiLight(void* a, void* b);

int BSVisit_TraverseScenegraphAVObjects_lambda_6ff0289a(Node* apAVObject, void* visitor)
{
	int result = 0;
	if (apAVObject) {
		void* key = apAVObject->GetKey();
		if (key)
			ShadowSceneNode_RemoveLight_NiLight(BSShaderManager_St, key);
		Node* owner = apAVObject->GetOwner();
		if (owner) {
			uint32_t n = owner->childCount;
			uint32_t i = 0;
			if (n != 0) {
				uint64_t offset = i;
				do {
					if (result == 1)
						break;
					Node* child = *(Node**)(offset + (char*)owner->children);
					result = BSVisit_TraverseScenegraphAVObjects_lambda_6ff0289a(child, visitor);
					++i;
					offset += 8;
				} while (i < n);
			}
		}
	}
	return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_6ff0289a

// @f4 0x140423580  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_6f3742e5 {
class NiNode;
class bhkNPCollisionObject;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)
    // overloaded virtuals: Visual C++ lays them out in reverse order, so this gives const at +0x18, non-const at +0x20
    virtual NiNode* IsNode();                // slot 4 (+0x20)
    virtual const NiNode* IsNode() const;    // slot 3 (+0x18)
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;   // 0x10
    char pad18[0x28 - 0x18];
};

class NiAVObject : public NiObjectNET
{
public:
    char pad28[0x120 - 0x28];
};


template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);   // src: PC_PDB_2019 0x141d7f370
};

extern BSFixedString FixedStrings_strLimbNodeName;

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1,
        BSVISIT_SKIP_CHILDREN = 2
    };
}

// Stand-ins for the two lambdas of TESObjectREFR.cpp: the inner one (0x140415510) takes each collision object,
// the outer one finds the named node and passes the collision objects on.
struct CollisionLambda
{
    void TESObjectREFR_lambda_4d9bb533_operator_call(bhkNPCollisionObject* apCollision) const;
};

struct FindNodeLambda
{
    NiAVObject*& rpFound;
    const CollisionLambda& rCollisionFunctor;

    BSVisit::BSVisitControl operator()(NiAVObject* apAVObject) const
    {
        BSVisit::BSVisitControl eResult = BSVisit::BSVISIT_CONTINUE;
        if (apAVObject->m_kName.pData == FixedStrings_strLimbNodeName.pData)
        {
            rpFound = apAVObject;
            eResult = BSVisit::BSVISIT_SKIP_CHILDREN;
        }
        else
        {
            bhkNPCollisionObject* pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apAVObject);
            if (pCollision)
                rCollisionFunctor.TESObjectREFR_lambda_4d9bb533_operator_call(pCollision);
        }
        return eResult;
    }
};

namespace BSVisit
{
    // src: PC_PDB_2019 0x140423580
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apAVObject, const FindNodeLambda& visitor)
    {
        BSVisitControl eResult = BSVISIT_CONTINUE;
        if (apAVObject)
        {
            eResult = visitor(apAVObject);
            if (eResult == BSVISIT_SKIP_CHILDREN)
            {
                eResult = BSVISIT_CONTINUE;
            }
            else
            {
                NiNode* pNode = apAVObject->IsNode();
                if (pNode)
                {
                    const unsigned int uiCount = pNode->m_kChildren.GetSize();
                    for (unsigned int i = 0; i < uiCount && eResult != BSVISIT_STOP; ++i)
                        eResult = TraverseScenegraphAVObjects(pNode->m_kChildren.GetAt(i), visitor);
                }
            }
        }
        return eResult;
    }
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_6f3742e5

// @f4 0x140423650  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d05fcb48 {
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void* v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void* IsLight();

    int BSVisit_TraverseScenegraphAVObjects_lambda_d05fcb48(void*** arg);
};

int NiAVObject::BSVisit_TraverseScenegraphAVObjects_lambda_d05fcb48(void*** visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (this) {
        **visitor = this->IsLight();
        result = (**visitor != nullptr);
        if (result == 2) {
            result = 0;
        } else {
            void* inner = this->v4();
            if (inner) {
                uint32_t count = *(uint16_t*)((uint8_t*)inner + 0x132);
                if (count != 0) {
                    do {
                        if (result == 1) {
                            break;
                        }
                        NiAVObject* child = *(NiAVObject**)(*(uint8_t**)((uint8_t*)inner + 0x128) + (uint64_t)i * 8);
                        result = child->BSVisit_TraverseScenegraphAVObjects_lambda_d05fcb48(visitor);
                        ++i;
                    } while (i < count);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d05fcb48

// @f4 0x140423710  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d7f8d49d {
struct TraversalVisitor;

int TESObjectREFR_lambda_d7f8d49d_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_d7f8d49d(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = TESObjectREFR_lambda_d7f8d49d_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_d7f8d49d(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d7f8d49d

// @f4 0x1404237e0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d871e172 {
struct TraversalVisitor;

int TESObjectREFR_lambda_d871e172_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_d871e172(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = TESObjectREFR_lambda_d871e172_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_d871e172(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d871e172

// @f4 0x1404238b0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_e7c79164 {
struct FlagHolder {
    char pad00[0x18];
    uint16_t flags;
};

struct EntryNode {
    char pad00[0x128];
    EntryNode **children;
    char pad130[2];
    uint16_t childCount;
};

struct EntryVtbl {
    char pad00[0x20];
    EntryNode *(__fastcall *getNode)(void *self);
};

struct EntryObj {
    EntryVtbl *vptr;
};

extern FlagHolder *bhkNPCollisionObject_GetbhkNPCollisionObject(void *self);
extern void bhkNPCollisionObject_ReleaseSystemInstance(FlagHolder *holder);
extern void *NiObjectNET_GetExtraData(void *self, const char *name);
extern void BSClothExtraData_SetWorld(void *target, int value);
extern char BSClothExtraData_ExtraDataStr;

int BSVisit_TraverseScenegraphAVObjects_lambda_e7c79164(void *self, void *context);

int BSVisit_TraverseScenegraphAVObjects_lambda_e7c79164(void *apAVObject, void *visitor)
{
    int result = 0;

    if (apAVObject) {
        FlagHolder *holder = bhkNPCollisionObject_GetbhkNPCollisionObject(apAVObject);
        if (holder) {
            bhkNPCollisionObject_ReleaseSystemInstance(holder);
            holder->flags |= 0x80;
        }

        void *found = NiObjectNET_GetExtraData(apAVObject, &BSClothExtraData_ExtraDataStr);
        if (found)
            BSClothExtraData_SetWorld(found, 0);

        EntryNode *node = ((EntryObj *)apAVObject)->vptr->getNode(apAVObject);
        if (node) {
            unsigned int count = node->childCount;
            unsigned int i = 0;
            while (i < count && result != 1) {
                EntryNode *child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_e7c79164(child, visitor);
                ++i;
            }
        }
    }

    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_e7c79164

// @f4 0x140423990  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_f3a0daef {
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void* v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void* IsLight();

    int BSVisit_TraverseScenegraphAVObjects_lambda_f3a0daef(void*** arg);
};

int NiAVObject::BSVisit_TraverseScenegraphAVObjects_lambda_f3a0daef(void*** visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (this) {
        **visitor = this->IsLight();
        result = (**visitor != nullptr);
        if (result == 2) {
            result = 0;
        } else {
            void* inner = this->v4();
            if (inner) {
                uint32_t count = *(uint16_t*)((uint8_t*)inner + 0x132);
                if (count != 0) {
                    do {
                        if (result == 1) {
                            break;
                        }
                        NiAVObject* child = *(NiAVObject**)(*(uint8_t**)((uint8_t*)inner + 0x128) + (uint64_t)i * 8);
                        result = child->BSVisit_TraverseScenegraphAVObjects_lambda_f3a0daef(visitor);
                        ++i;
                    } while (i < count);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_f3a0daef

// @f4 0x140423a50  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_CurrentPlaneCollector {
class NiNode;

// src: RTTI (NiAVObject); only the virtual function used here is named.
class NiAVObject
{
public:
    virtual void    Unk00();
    virtual void    DeleteThis();
    virtual void    GetRTTI();
    virtual void    Unk03();
    virtual NiNode* IsNode();
};

// src: modding community (NiTObjectArray)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T GetAt(uint32_t index) const { return data[index]; }

    T*       data;     // 0x08
    uint16_t capacity; // 0x10
    uint16_t count;    // 0x12
    uint16_t used;
    uint16_t growBy;
};

// src: RTTI (NiNode); layout src: modding community.
class NiNode : public NiAVObject
{
public:
    uint8_t                     unk008[0x118];
    NiTObjectArray<NiAVObject*> children; // 0x120
};

struct SceneVisitor;

uint32_t CurrentPlaneCollector_operator_call(SceneVisitor* visitor, NiAVObject* object);

// Visits the object and then its children, depth first. The visitor returns 2 to skip an object's subtree and
// 1 to stop the whole traversal.
uint32_t BSVisit_TraverseScenegraphAVObjects_CurrentPlaneCollector(NiAVObject* apAVObject, SceneVisitor* visitor)
{
    uint32_t result = 0;
    if (apAVObject)
    {
        result = CurrentPlaneCollector_operator_call(visitor, apAVObject);
        if (result == 2)
        {
            result = 0;
        }
        else
        {
            NiNode* node = apAVObject->IsNode();
            if (node)
            {
                uint32_t count = node->children.count;
                for (uint32_t index = 0; index < count; ++index)
                {
                    if (result == 1)
                        break;
                    result = BSVisit_TraverseScenegraphAVObjects_CurrentPlaneCollector(node->children.GetAt(index), visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_CurrentPlaneCollector

// @f4 0x140423b20  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_428baf66 {
extern char BSLightingShaderProperty_ms_RTTI;

enum BSVisitControl
{
    kContinue = 0,
    kStop = 1
};

struct Property
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual const void* GetRTTI();

    char field08[0xda];
    unsigned short unkE2;
};

struct Geometry
{
    char unk000[0x138];
    Property* mpProperty;
};

struct Node;

struct NiAVObject
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Geometry* IsGeometry();
};

struct ChildPointer
{
    operator NiAVObject*() const { return mpObject; }

    NiAVObject* mpObject;
};

struct ChildArray
{
    const ChildPointer& operator[](unsigned int auiIndex) const { return mpBase[auiIndex]; }

    ChildPointer* mpBase;
    unsigned short musCapacity;
    unsigned short musSize;
};

struct Node
{
    char unk000[0x128];
    ChildArray mChildren;
};

struct Visitor
{
    BSVisitControl operator()(Geometry* apGeometry) const
    {
        if (apGeometry->mpProperty && apGeometry->mpProperty->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
        {
            apGeometry->mpProperty->unkE2 = 1;
        }
        return kContinue;
    }
};

// src: PC_PDB_2019 0x140423b20
BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_428baf66(NiAVObject* apAVObject, const Visitor& visitor)
{
    BSVisitControl result = kContinue;
    if (apAVObject)
    {
        Geometry* geometry = apAVObject->IsGeometry();
        if (geometry)
        {
            result = visitor(geometry);
        }
        else
        {
            Node* node = apAVObject->unk20();
            if (node)
            {
                const unsigned int size = node->mChildren.musSize;
                for (unsigned int i = 0; i < size; ++i)
                {
                    if (result == kStop)
                    {
                        break;
                    }
                    result = BSVisit_TraverseScenegraphGeometries_lambda_428baf66(node->mChildren[i], visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_428baf66

// @f4 0x140423c10  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4bdac7d4 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int TESObjectREFR_lambda_4bdac7d4_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_4bdac7d4(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = TESObjectREFR_lambda_4bdac7d4_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_4bdac7d4(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4bdac7d4

// @f4 0x140423cf0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_65fa405f {
// Whether a scene graph walk goes on or stops.
enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};

// The physics data a collision object points at; the walk marks it.
struct CollisionData {
    uint8_t pad00[0x20];
    bool bMarked;
};

class CollisionObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();

    uint8_t pad08[0x18];
    CollisionData* pData;
};

class Node;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();

    uint8_t pad08[0x100 - 0x08];
    CollisionObject* m_spCollisionObject;
    uint8_t pad108[0x120 - 0x108];
};

class Node : public NiAVObject {
public:
    void* childrenVtable;
    NiAVObject** children;
    uint16_t capacity;
    uint16_t size;
};

// The visitor: marks the physics data of each collision object it reaches.
struct Visitor {
    BSVisitControl operator()(CollisionObject* collision) const
    {
        if (collision->IsbhkNPCollisionObject() && collision->pData)
            collision->pData->bMarked = true;
        return kContinue;
    }
};

// src: PC_PDB_2019 0x140423cf0
BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_65fa405f(NiAVObject* apAVObject, const Visitor& visitor)
{
    BSVisitControl result = kContinue;
    if (apAVObject) {
        CollisionObject* collision = apAVObject->m_spCollisionObject;
        if (collision)
            result = visitor(collision);
        Node* node = apAVObject->unk20();
        if (node) {
            uint32_t count = node->size;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == kStop)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphNPCollision_lambda_65fa405f(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_65fa405f

// @f4 0x140423db0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_caabe569 {
struct Node;
struct Leaf;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

struct Visitor {
    void* unk00;
    void* visited;
};

struct Counter {
    uint8_t unk00[0x6c];
    int count;
};

void TESObjectREFR_lambda_4d9bb533_operator_call(void* target, void* source);

int BSVisit_TraverseScenegraphNPCollision_lambda_caabe569(NiAVObject* apAVObject, Visitor* visitor)
{
    int result = 0;
    if (apAVObject) {
        NiAVObject* owner = *(NiAVObject* *)&((fields::NiAVObject *)apAVObject)->m_spCollisionObject_m_pObject;
        if (owner) {
            if (owner->IsbhkNPCollisionObject()) {
                TESObjectREFR_lambda_4d9bb533_operator_call(visitor->unk00, owner);
                ++((Counter*)visitor->visited)->count;
                result = 0;
            }
        }
        if (Node* node = apAVObject->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphNPCollision_lambda_caabe569(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_caabe569

// @f4 0x140423e80  bsmain/bsnodevisitation.h:241
int BSVisit_TraverseScenegraphNPCollision_lambda_a848c772(__int64, __int64);

int BSVisit_TraverseScenegraphNPCollision_lambda_a848c772(__int64 apAVObject, __int64 visitor)
{
    uint32_t v1005;
    __int64 v1006;
    int v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;

    __int64 v1024;

    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1044;
    __int64 v1045;
    __int64 v1050;
    __int64 v_lh2;
    unsigned int v1059;
    int v_lh0;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(apAVObject));
    v1007 = (int)(v1005);
    __int64 v1015;
    if ((__int64)(apAVObject) != (__int64)0) {
        __int64 v1025;
        v1008 = (__int64)(*(__int64*)((char*)((__int64)(apAVObject)) + 256));
        if (v1008 != (__int64)0) {
            v1009 = (__int64)(*(__int64*)((char*)(v1008)));
            v1010 = (__int64)(v1008);
            v1015 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1009) + 200)))((__int64)(v1010));
            if (v1015 != (__int64)0) {
                v1024 = (__int64)((__int64)(visitor));
                v1025 = (__int64)(*(__int64*)((char*)(v1024)));
                if ((__int64)*(__int64*)((char*)(v1025)) == (__int64)(v1007)) {
                    *(__int64*)((char*)(v1025)) = (__int64)(v1008);
                }
                v1026 = (__int64)(*(__int64*)((char*)(v1024) + 8));
                *(int*)((char*)(v1026)) += (int)1;
                v1027 = (__int64)(*(__int64*)((char*)(v1024) + 16));
                v1028 = (__int64)(*(__int64*)((char*)(v1008)));
                v1029 = (__int64)(*(__int64*)((char*)(v1027)));
                v1030 = (__int64)(v1008);
                ((void (*)(__int64, __int64))(*(__int64*)((char*)(v1028) + 360)))((__int64)(v1030), (__int64)(v1029));
            }
        }
        v1044 = (__int64)(*(__int64*)((char*)(v1006)));
        v1045 = (__int64)(v1006);
        v1050 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1044) + 32)))((__int64)(v1045));
        v_lh2 = (__int64)(v1050);
        if (v1050 != (__int64)0) {
            v1059 = (unsigned int)(*(unsigned short*)((char*)(v1050) + 306));
            v_lh0 = (int)(v1059);
            if (v1059 != (unsigned int)0) {
                v1060 = (__int64)((__int64)(visitor));
                v1061 = (__int64)(v1005);
                LocalL:;
                if (v1007 != (int)1) {
                    v1062 = (__int64)(*(__int64*)((char*)(v1050) + 296));
                    v1063 = (__int64)(v1060);
                    v1064 = (__int64)(*(__int64*)((char*)(v1061) + v1062));
                    v1007 = (int)(BSVisit_TraverseScenegraphNPCollision_lambda_a848c772((__int64)(v1064), (__int64)(v1063)));
                    v1005 = v1005 + (uint32_t)1;
                    v1061 = (__int64)(v1061 + (__int64)8);
                    v1050 = (__int64)(v_lh2);
                    if (v1005 < (uint32_t)(v_lh0)) goto LocalL;
                }
            }
        }
    }
    return v1007;
}

// @f4 0x140423f60  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c4262e3a {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace BSVisit
{
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1,
    kSkipChildren = 2
};
}

class NiNode;
class bhkNPCollisionObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void CollisionReserved00();
    virtual void CollisionReserved01();
    virtual void CollisionReserved02();
    virtual void CollisionReserved03();
    virtual void CollisionReserved04();
    virtual void CollisionReserved05();
    virtual void CollisionReserved06();
    virtual void CollisionReserved07();
    virtual void CollisionReserved08();
    virtual void CollisionReserved09();
    virtual void CollisionReserved10();
    virtual void CollisionReserved11();
    virtual void CollisionReserved12();
    virtual void CollisionReserved13();
    virtual void CollisionReserved14();
    virtual void CollisionReserved15();
    virtual void CollisionReserved16();
    virtual void CollisionReserved17();
    virtual void CollisionReserved18();
    virtual void CollisionReserved19();
    virtual void CollisionReserved20();
    virtual void CollisionReserved21();
    virtual void CollisionReserved22();
    virtual void CollisionReserved23();
    virtual bhkNPCollisionObject* AsbhkNPCollisionObject();
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void ObjectReserved01();
    virtual void ObjectReserved02();
    virtual void ObjectReserved03();
    virtual NiNode* IsNode();

    uint8_t ucObjectData[0xF8];
    NiCollisionObject* m_spCollisionObject;
};

class NiTObjectArray
{
public:
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;

    uint16_t GetSize() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    uint8_t ucNodeData[0x20];
    NiTObjectArray m_children;
};

// Visitor that records the first collision object it is shown and stops the traversal there.
struct FindNPCollisionVisitor
{
    NiCollisionObject** ppCollisionObject;

    BSVisit::BSVisitControl operator()(NiCollisionObject* apCollisionObject) const
    {
        *ppCollisionObject = apCollisionObject;
        return *ppCollisionObject != 0 ? BSVisit::kStop : BSVisit::kContinue;
    }
};

// src: PC_PDB_2019 0x140424040
// BSVisit::TraverseScenegraphNPCollision<<lambda_cdd2bb87b239c9bcd6ebe5cfff6b9008> > in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): BSVisit::TraverseScenegraphNPCollision<<lambda_cdd2bb87b239c9bcd6ebe5cfff6)
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_c4262e3a(NiAVObject* apAVObject, const FindNPCollisionVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    if (apAVObject)
    {
        NiCollisionObject* pCollisionObject = apAVObject->m_spCollisionObject;
        if (pCollisionObject && pCollisionObject->AsbhkNPCollisionObject())
        {
            eResult = visitor(pCollisionObject);
        }
        if (eResult == BSVisit::kSkipChildren)
        {
            eResult = BSVisit::kContinue;
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                uint32_t uiCount = pNode->m_children.GetSize();
                for (uint32_t i = 0; i < uiCount && eResult != BSVisit::kStop; ++i)
                {
                    eResult = BSVisit_TraverseScenegraphNPCollision_lambda_c4262e3a(pNode->m_children.GetAt(i), visitor);
                }
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c4262e3a

// @f4 0x140424040  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_cdd2bb87 {
namespace BSVisit
{
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1,
    kSkipChildren = 2
};
}

class NiNode;
class bhkNPCollisionObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void CollisionReserved00();
    virtual void CollisionReserved01();
    virtual void CollisionReserved02();
    virtual void CollisionReserved03();
    virtual void CollisionReserved04();
    virtual void CollisionReserved05();
    virtual void CollisionReserved06();
    virtual void CollisionReserved07();
    virtual void CollisionReserved08();
    virtual void CollisionReserved09();
    virtual void CollisionReserved10();
    virtual void CollisionReserved11();
    virtual void CollisionReserved12();
    virtual void CollisionReserved13();
    virtual void CollisionReserved14();
    virtual void CollisionReserved15();
    virtual void CollisionReserved16();
    virtual void CollisionReserved17();
    virtual void CollisionReserved18();
    virtual void CollisionReserved19();
    virtual void CollisionReserved20();
    virtual void CollisionReserved21();
    virtual void CollisionReserved22();
    virtual void CollisionReserved23();
    virtual bhkNPCollisionObject* AsbhkNPCollisionObject();
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void ObjectReserved01();
    virtual void ObjectReserved02();
    virtual void ObjectReserved03();
    virtual NiNode* IsNode();

    uint8_t ucObjectData[0xF8];
    NiCollisionObject* m_spCollisionObject;
};

class NiTObjectArray
{
public:
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;

    uint16_t GetSize() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    uint8_t ucNodeData[0x20];
    NiTObjectArray m_children;
};

// Visitor that records the first collision object it is shown and stops the traversal there.
struct FindNPCollisionVisitor
{
    NiCollisionObject** ppCollisionObject;

    BSVisit::BSVisitControl operator()(NiCollisionObject* apCollisionObject) const
    {
        *ppCollisionObject = apCollisionObject;
        return *ppCollisionObject != 0 ? BSVisit::kStop : BSVisit::kContinue;
    }
};

// src: PC_PDB_2019 0x140424040
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_cdd2bb87(NiAVObject* apAVObject, const FindNPCollisionVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    if (apAVObject)
    {
        NiCollisionObject* pCollisionObject = apAVObject->m_spCollisionObject;
        if (pCollisionObject && pCollisionObject->AsbhkNPCollisionObject())
        {
            eResult = visitor(pCollisionObject);
        }
        if (eResult == BSVisit::kSkipChildren)
        {
            eResult = BSVisit::kContinue;
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                uint32_t uiCount = pNode->m_children.GetSize();
                for (uint32_t i = 0; i < uiCount && eResult != BSVisit::kStop; ++i)
                {
                    eResult = BSVisit_TraverseScenegraphNPCollision_lambda_cdd2bb87(pNode->m_children.GetAt(i), visitor);
                }
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_cdd2bb87

// @f4 0x140424120  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_6afb665b {
// BSVisit_TraverseScenegraphNodes_lambda_6afb665b: walks a scene graph depth first. Each node is handed to TESObjectREFR_lambda_6afb665b_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};


uint32_t TESObjectREFR_lambda_6afb665b_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_6afb665b(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = TESObjectREFR_lambda_6afb665b_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_6afb665b(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_6afb665b

// @f4 0x1404241e0  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_8968cc37 {
struct NiAVObject;
struct SceneNode;
struct TraversalContext;

struct SceneObjectVtable
{
    typedef void (*Operation)();
    Operation objectOperations[4];
    SceneNode* (*asNode)(NiAVObject* object);
    Operation nodeOperations[40];
    void (*prepareChildren)(SceneNode* node, bool recursive);
};

struct NiAVObject
{
    const SceneObjectVtable* vtable;
};

struct SceneNode : NiAVObject
{
    uint8_t sceneObjectState[0x120];
    NiAVObject** children;
    uint16_t childCapacity;
    uint16_t childLimit;
    uint16_t childCount;
    uint16_t growthIncrement;
};

uint32_t BSVisit_TraverseScenegraphNodes_lambda_8968cc37(NiAVObject* ap3D, TraversalContext* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        SceneNode* node = ap3D->vtable->asNode(ap3D);
        if (node)
        {
            node->vtable->prepareChildren(node, true);
            uint32_t count = node->childLimit;
            for (uint32_t index = 0; index < count && result != 1; ++index)
            {
                NiAVObject* child = node->children[index];
                if (child)
                {
                    result = BSVisit_TraverseScenegraphNodes_lambda_8968cc37(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_8968cc37

// @f4 0x1404242b0  bsmain/bsnodevisitation.h:55
namespace ns_BSVisit_TraverseScenegraphNodes_CullAddonsFunctor {
struct Node;

struct NiAVObject
{
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual Node* CastToNode();
};

// The node's child array (an object array at +0x120 of the node).
struct ChildArray
{
    const void* const* vtable;
    NiAVObject** data;
    uint16_t capacity;
    uint16_t count;
};

struct Node : NiAVObject
{
    ChildArray& GetChildren() { return *reinterpret_cast<ChildArray*>(reinterpret_cast<uint8_t*>(this) + 0x120); }
};

struct CullAddonsFunctor
{
    int CullAddonsFunctor_operator_call(NiAVObject* object);
};

// Visits a node and, unless the visitor skips or stops, every child below it.
int BSVisit_TraverseScenegraphNodes_CullAddonsFunctor(NiAVObject* ap3D, CullAddonsFunctor* visitor)
{
    int result = 0;
    if (ap3D)
    {
        Node* node = ap3D->CastToNode();
        if (node)
        {
            result = visitor->CullAddonsFunctor_operator_call(node);
            if (result == 2)
                result = 0;
            else
            {
                ChildArray& children = node->GetChildren();
                uint32_t count = children.count;
                for (uint32_t i = 0; i < count; ++i)
                {
                    if (result == 1)
                        break;
                    NiAVObject* child = children.data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_CullAddonsFunctor(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_CullAddonsFunctor

// @f4 0x140424370  shared/misc/BGSInventoryItem.h:577
namespace ns_BGSInventoryItem_Unequip_CompletelyRemoveWornFunctor {
struct TESBoundObject;
struct Stack;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;
};

struct BGSObjectInstance
{
    TESForm* object;
    TBO_InstanceData* instanceData;
};

struct BGSInventoryEquipSlots
{
    BGSInventoryEquipSlots(unsigned int slots) : uiSlots(slots) {}
    bool QSlot(unsigned int index) const { return (uiSlots & (1u << index)) != 0; }

    unsigned int uiSlots;
};

struct Stack
{
    void* vtable;
    unsigned int uiRefCount;
    int unk0C;
    Stack* spNextStack;
    ExtraDataList* spExtra;
    uint32_t uiCount;
    uint16_t usFlags;
    uint16_t unk26;

    BGSInventoryEquipSlots GetEquipSlots() const { return BGSInventoryEquipSlots(usFlags & 7); }
};


struct BGSInventoryItem
{
    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(false), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject* apObject, Stack* apStack);

        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };

    class ClearEquipFlagsFunctor : public StackDataWriteFunctor
    {
    public:
        virtual void WriteDataImpl(TESBoundObject* apObject, Stack* apStack);
    };

    TESBoundObject* pObject;
    Stack* spStackData;

    void MergeStacks();

    template <class T>
    void Unequip(T& arPostProcessFunc);
};

struct CompletelyRemoveWornFunctor
{
    TESObjectREFR* rRef;
};

extern "C" TBO_InstanceData* ExtraDataList_GetInstanceData(ExtraDataList* list);
extern "C" void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* result, TESForm* object, TBO_InstanceData* instanceData);
extern "C" const BGSEquipSlot* BGSEquipType_GetEquipSlot_uint(const BGSObjectInstance& object, uint32_t index);
extern "C" void BGSInventoryItem_StackDataWriteFunctor_WriteData(BGSInventoryItem::StackDataWriteFunctor* functor, TESBoundObject* object, Stack* stack);

// src: PC_PDB_2019 0x140424370
template <>
void BGSInventoryItem::Unequip<CompletelyRemoveWornFunctor>(CompletelyRemoveWornFunctor& arPostProcessFunc)
{
    Stack* stack = spStackData;
    while (stack)
    {
        if (stack->usFlags & 7)
        {
            TESForm* itemObject = (TESForm*)pObject;
            BGSObjectInstance object;
            BGSObjectInstance_ctor_TESForm(&object, itemObject, ExtraDataList_GetInstanceData(stack->spExtra));
            BGSInventoryEquipSlots equipSlots = stack->GetEquipSlots();
            for (unsigned int i = 0; i < 3; ++i)
            {
                if (equipSlots.QSlot(i))
                {
                    TESForm* equipObject = object.object;
                    const BGSEquipSlot* equipSlot = BGSEquipType_GetEquipSlot_uint(object, i);
                    BGSObjectInstance equipInstance;
                    BGSObjectInstance_ctor_TESForm(&equipInstance, equipObject, 0);

                    void** vtable = *(void***)arPostProcessFunc.rRef;
                    ((void (*)(void*, BGSObjectInstance*, const BGSEquipSlot*))vtable[0x3b0 / 8])(
                        arPostProcessFunc.rRef, &equipInstance, equipSlot);

                    TBO_InstanceData* shared = equipInstance.instanceData;
                    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
                        delete shared;
                }
            }

            ClearEquipFlagsFunctor clearFlags;
            clearFlags.bShouldSplitStacks = true;
            BGSInventoryItem_StackDataWriteFunctor_WriteData(&clearFlags, pObject, stack);

            TBO_InstanceData* shared = object.instanceData;
            if (shared && _InterlockedDecrement(&shared->refCount) == 0)
                delete shared;
        }
        stack = stack->spNextStack;
    }

    MergeStacks();
}
}   // namespace ns_BGSInventoryItem_Unequip_CompletelyRemoveWornFunctor

// @f4 0x140424560  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectREFR {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_compoundVsShape_TESObjectREFR(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectREFR(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_compoundVsShape_TESObjectREFR(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectREFR

// @f4 0x1404246e0  Havok/common/base/types/hkSignalSlots.hxx:90
void* hkSignal_find(void* a, void* b, const void* data, uint32_t size);

bool hkSignal2_hasSubscription(void* a, void* b, void* value)
{
    return hkSignal_find(a, b, &value, sizeof(value)) != NULL;
}

// @f4 0x140424750  Havok/common/base/types/hkSignalSlots.hxx:77
namespace ns_hkSignal2_subscribe_hknpEventHandlerInput_hknpEvent {
// src: PDB 1.10.155 - hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::subscribe<void (*)(hknpEventHandlerInput const &,hknpEvent const &)>

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char hkSlot_vftable[]; // hkSlot::`vftable'
extern const unsigned char hkSignal2_GlobalSlot_void_cdecl_hknpEventHandlerInput_hknpEvent_vftable[]; // GlobalSlot vftable
extern unsigned hkMemoryRouter_s_memoryRouter;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    unsigned __int64 owner;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe_hknpEventHandlerInput_hknpEvent(Signal* signal, const void* method)
{
    void** router = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = hkSlot_vftable;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->owner = 0;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = hkSignal2_GlobalSlot_void_cdecl_hknpEventHandlerInput_hknpEvent_vftable;
        return slot;
    }
    return nullptr;
}
}   // namespace ns_hkSignal2_subscribe_hknpEventHandlerInput_hknpEvent

// @f4 0x1404247f0
namespace ns_BGSObjectInstanceT_TESObjectARMO_ctor_TESObjectREFR {
void BGSObjectInstance_ctor(void* apThis);

void* BGSObjectInstanceT_TESObjectARMO_ctor_TESObjectREFR(void* apThis)
{
	BGSObjectInstance_ctor(apThis);
	return apThis;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectARMO_ctor_TESObjectREFR

// @f4 0x140424810
namespace ns_BGSObjectInstanceT_TESObjectWEAP_ctor_TESObjectREFR {
void BGSObjectInstance_ctor(void* apThis);

void* BGSObjectInstanceT_TESObjectWEAP_ctor_TESObjectREFR(void* apThis)
{
	BGSObjectInstance_ctor(apThis);
	return apThis;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectWEAP_ctor_TESObjectREFR

// @f4 0x140424830  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_BSTEventSource_BSAnimationGraphEvent_ctor_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_BSTEventSource_BSAnimationGraphEvent_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_BSTEventSource_BSAnimationGraphEvent_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1404248a0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_NiAVObject_ctor_TESObjectREFR {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_NiAVObject_ctor_TESObjectREFR();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_NiAVObject_ctor_TESObjectREFR()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_NiAVObject_ctor_TESObjectREFR

// @f4 0x1404248d0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_TESBoundObject_ctor_TESObjectREFR {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_TESBoundObject_ctor_TESObjectREFR();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_TESBoundObject_ctor_TESObjectREFR()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_TESBoundObject_ctor_TESObjectREFR

// @f4 0x140424900  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 16);
    return storage;
}
}   // namespace ns_BSScrapArray_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424970  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_ColObjSaveLoad_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ColObjSaveLoad_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 40);
    return storage;
}
}   // namespace ns_BSScrapArray_ColObjSaveLoad_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1404249e0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ctor_TESObjectREFR {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ctor_TESObjectREFR();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ctor_TESObjectREFR()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ctor_TESObjectREFR

// @f4 0x140424a10  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_ctor_BipedAnim {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor_BipedAnim(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_ctor_BipedAnim
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424ac0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ActorValueEvents {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ActorValueEvents(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ActorValueEvents

// @f4 0x140424ae0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140424b00  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_ctor_uint {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_ctor_uint(ScrapArray* array, uint32_t aiReserveSize)
{
    array->allocator.pScrapHeap = 0;
    array->allocator.pBuffer = 0;
    array->allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_ctor_uint

// @f4 0x140424b70  bscore/BSTArray.inl:43
namespace ns_BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_ctor

// @f4 0x140424b90  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_ctor_TESObjectREFR {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_NiAVObject_BSScrapArrayAllocator_ctor_TESObjectREFR();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_NiAVObject_BSScrapArrayAllocator_ctor_TESObjectREFR()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_ctor_TESObjectREFR

// @f4 0x140424bc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint32_t unk_field_65;
};

TargetObject* BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_ctor(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x208);
    return self;
}
}   // namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_ctor

// @f4 0x140424bf0  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_TESObjectREFR {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_TESObjectREFR();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_TESObjectREFR()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_TESObjectREFR

// @f4 0x140424c20  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESBoundObject {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESBoundObject(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESBoundObject

// @f4 0x140424c40  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_ctor_BSTTuple_bhkNPCollisionObject {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_BSTTuple_bhkNPCollisionObject(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 16);
    return storage;
}
}   // namespace ns_BSTArray_ctor_BSTTuple_bhkNPCollisionObject
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424cb0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 40);
    return storage;
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424d20  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESObjectREFR {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_TESObjectREFR();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_TESObjectREFR()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR

// @f4 0x140424d50  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_ctor_BipedAnim {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_BipedAnim(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_ctor_BipedAnim
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424fd0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ActorValueEvents_ActorValueChangedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140425040  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Activation_Event_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_Activation_Event_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Activation_Event_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140425130  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1404252e0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_TBO_InstanceData_64_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint32_t unk_field_65;
};

TargetObject* BSTSmallArray_TBO_InstanceData_64_ctor(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x208);
    return self;
}
}   // namespace ns_BSTSmallArray_TBO_InstanceData_64_ctor

// @f4 0x1404254c0  gamebryo/corelibs/nimain/nitmap.h:66
namespace ns_NiTMap_ctor_TESObjectREFR {
class TESObjectREFR;
template <int A, int B> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_uint64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_uint64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@V?$BSPointerHandle@VTESObjectREFR@@V?$BSUntypedPointerHandle@$0BF@$04@@@@V1@@@6B@)
template <>
NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> >, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >>(hashSize)
{
}
}   // namespace ns_NiTMap_ctor_TESObjectREFR

// @f4 0x140425520  gamebryo/corelibs/nimain/nitmapbase.inl:21
namespace ns_NiTMapBase_ctor_TESObjectREFR {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_DFALL;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor_TESObjectREFR(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor_TESObjectREFR(unsigned int uiHashSize)
{
    this->bucketCount = uiHashSize;
    this->vtable = &NiTMapBase_vftable_DFALL;
    this->size = 0;

    void *table = NiMalloc_uint64(uiHashSize * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_ctor_TESObjectREFR

// @f4 0x1404255e0  shared/misc/BGSDecalManager.h:497
namespace ns_BGSDecalGroup_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Decals placed together.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSDecalGroup {
public:
    BGSDecalGroup(bool permanent, bool skinned);

    bool permanent;
    bool skinned;
    BSTArray decals;
    BSTArray geometry;
};

// src: modding community (Buffout 4 PDB)
BGSDecalGroup::BGSDecalGroup(bool permanent, bool skinned) : permanent(permanent), skinned(skinned)
{
}
}   // namespace ns_BGSDecalGroup_ctor

// @f4 0x140425630  shared/tesforms/world/TESObjectREFR.cpp:3145
namespace ns_BGSHavokSaveData_ctor {
struct BGSHavokSaveData;

struct BGSHavokSaveData
{
    uint8_t pad0[0x8];
    void* TraversedCollisionObjectsA_pHead; // +0x8
    void* TraversedCollisionObjectsA_ppTail; // +0x10
    void* TraversedCollisionObjectsA_pCurr; // +0x18
    void* __restrict m20; // +0x20
    void* TraversedCollisionObjectsA_pCurrAddPos; // +0x28
    void* TraversedCollisionObjectsA_pCurrHeadPos; // +0x30
    uint32_t TraversedCollisionObjectsA_Size; // +0x38
    char pad3c[0x4];
    void* pRef; // +0x40
    void* pObj3D; // +0x48
    void* __restrict m50; // +0x50
    void* pSaveLoadBuffer; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    char Flags; // +0x70
};

void BSTObjectArenaScrapAllocBase_ctor(void*) throw();
void* BGSHavokSaveData_ctor(BGSHavokSaveData* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    apArg1->TraversedCollisionObjectsA_pHead = 0;
    (&apArg1->TraversedCollisionObjectsA_pCurr)[0] = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->TraversedCollisionObjectsA_pCurrAddPos)[0] = 0;
    (&apArg1->TraversedCollisionObjectsA_pCurrHeadPos)[0] = 0;
    (&apArg1->TraversedCollisionObjectsA_Size)[0] = 0;
    (&apArg1->TraversedCollisionObjectsA_ppTail)[0] = &apArg1->TraversedCollisionObjectsA_pHead;
    apArg1->pRef = 0;
    apArg1->pObj3D = 0;
    apArg1->m50 = 0;
    apArg1->pSaveLoadBuffer = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->Flags = 0;
    return apArg1;
}
}   // namespace ns_BGSHavokSaveData_ctor

// @f4 0x1404256f0  shared/tesforms/world/TESObjectREFR.cpp:6269
extern uint8_t BSTextureExtra_vftable[];
void NiExtraData_ctor();

uint64_t * BSTextureExtra_ctor(uint64_t *self,int64_t apTexture)

{
  NiExtraData_ctor();
  *self = (uint64_t)BSTextureExtra_vftable;
  self[3] = apTexture;
  if (apTexture != 0) {
        _InterlockedIncrement((long *)((int *)(apTexture + 8)));
  }
  return self;
}

// @f4 0x140425750  shared/misc/BGSInventoryList.h:112
namespace ns_BGSInventoryList_CanUnequipObjectFunctor_ctor {
// Initialises the base object.  src: reasoned name
extern "C" void BGSObjectInstance_ctor(void* aSelf, void* a2);

// The value passed by value.  src: reasoned name
struct BGSInventoryEquipSlotIndex
{
    int uiSlotIndex;
};

// The object being initialised.  src: reasoned name
struct CanUnequipObjectFunctor
{
    char pad000[0x10];
    int SlotIndex;             // 0x10
    unsigned char bOK;  // 0x14
};

// Initialises the object and marks it ready.
// src: reasoned name
CanUnequipObjectFunctor* BGSInventoryList_CanUnequipObjectFunctor_ctor(CanUnequipObjectFunctor* self, void* arObject, BGSInventoryEquipSlotIndex aSlotIndex)
{
    BGSObjectInstance_ctor(self, arObject);
    self->SlotIndex = aSlotIndex.uiSlotIndex;
    self->bOK = 1;
    return self;
}
}   // namespace ns_BGSInventoryList_CanUnequipObjectFunctor_ctor

// @f4 0x140425930  shared/tesforms/world/TESObjectREFR.cpp:7186
namespace ns_CurrentPlaneCollector_ctor {
void* BSTArrayBase_ctor(BSTArrayBase* base);

struct NiAVObject
{
    char pad00[0x08];
    long m_uiRefCount;
};

struct CurrentPlaneCollector
{
    void* PlanesA_pScrapHeap;
    void** PlanesA_pBuffer;
    uint32_t PlanesA_uiAllocSize;
    uint32_t unk14;
    BSTArrayBase base;
    NiAVObject* spRoot;
};

CurrentPlaneCollector* CurrentPlaneCollector_ctor(CurrentPlaneCollector* self, NiAVObject* apObject)
{
    self->PlanesA_pScrapHeap = 0;
    self->PlanesA_pBuffer = 0;
    self->PlanesA_uiAllocSize = 0;
    BSTArrayBase_ctor(&self->base);
    self->spRoot = apObject;
    if (apObject != 0)
        _InterlockedIncrement(&apObject->m_uiRefCount);
    return self;
}
}   // namespace ns_CurrentPlaneCollector_ctor

// @f4 0x1404259b0  shared/tesforms/world/TESObjectREFR.cpp:17466
namespace ns_FindEquippedObjectFunctor_ctor {
struct FindEquippedObjectFunctor;

struct FindEquippedObjectFunctor
{
	unsigned __int64 pObject;
	unsigned int eBodyPart;
	unsigned int eFormType;
	Member10_Object k10;
};

void BGSObjectInstance_ctor_TESForm(void*, unsigned int, unsigned int);

FindEquippedObjectFunctor* FindEquippedObjectFunctor_ctor(FindEquippedObjectFunctor* apThis, unsigned __int64 apObject, unsigned int aeBodyPart, unsigned int aeFormType)
{
	apThis->pObject = apObject;
	apThis->eBodyPart = (unsigned int)aeBodyPart;
	apThis->eFormType = (unsigned int)aeFormType;
	BGSObjectInstance_ctor_TESForm(&apThis->k10, 0, 0);
	return apThis;
}
}   // namespace ns_FindEquippedObjectFunctor_ctor

// @f4 0x140425af0  shared/tesforms/world/TESObjectREFR.cpp:20140
namespace ns_GetBestAmmoFunctor_ctor {
// vftables bound by the shared symbol map (src: RTTI).
extern char InventoryScoringFunctor_vftable;
extern char GetBestAmmoFunctor_vftable;

void BGSObjectInstance_ctor_TESForm(void* object, void* first, void* second);

// src: RTTI (GetBestAmmoFunctor vftable reference in this function).
class TESForm;
class TBO_InstanceData;
struct GetBestAmmoFunctor {
    void* vftable;
    void* source;
    TESForm* boundObject;
    TBO_InstanceData* handle;
    int index;
    float bestScore;

    GetBestAmmoFunctor(void* source);
};

GetBestAmmoFunctor::GetBestAmmoFunctor(void* apUser) {
    this->source = apUser;
    this->vftable = &InventoryScoringFunctor_vftable;
    BGSObjectInstance_ctor_TESForm(&this->boundObject, 0, 0);
    this->index = 0;
    this->vftable = &GetBestAmmoFunctor_vftable;
    this->bestScore = -3.4028234663852886e38f;
}
}   // namespace ns_GetBestAmmoFunctor_ctor

// @f4 0x140425b40  shared/tesforms/world/TESObjectREFR.cpp:20155
namespace ns_GetBestArmorFunctor_ctor {
// src: PC_PDB_2019 0x140425b40 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance();

    uint8_t data[0x10];
};

class InventoryScoringFunctor
{
public:
    InventoryScoringFunctor(void* aunk08) : pUser(aunk08), uiBestCandidateCount(0), fBestScore((uint32_t)0xff7fffff), m10(0, 0) {}
    virtual ~InventoryScoringFunctor();

    void* pUser;   // 08
    BGSObjectInstance m10;   // 10
    uint32_t uiBestCandidateCount;   // 20
    uint32_t fBestScore;   // 24
};

enum BIPED_OBJECT {};

class GetBestArmorFunctor : public InventoryScoringFunctor
{
public:
    GetBestArmorFunctor(TESForm const*, BIPED_OBJECT, bool);

    BIPED_OBJECT eBipedObject;   // 28 BIPED_OBJECT
    bool bUseCannotWear;   // 2C
};

GetBestArmorFunctor::GetBestArmorFunctor(TESForm const* apUser, BIPED_OBJECT aeBipedObject, bool abUseCannotWear)
    : InventoryScoringFunctor((void*)apUser), eBipedObject((BIPED_OBJECT)(uint32_t)aeBipedObject), bUseCannotWear(abUseCannotWear)
{
}
}   // namespace ns_GetBestArmorFunctor_ctor

// @f4 0x140425bb0  shared/tesforms/world/TESObjectREFR.cpp:20188
namespace ns_GetBestLightFunctor_ctor {
extern "C" void* InventoryScoringFunctor_vftable;
extern "C" void* GetBestLightFunctor_vftable;
extern "C" void BGSObjectInstance_ctor_TESForm(void* self, uint64_t a, uint64_t b);

class TESForm;
struct GetBestLightFunctor {
    void* vtable;
    void* pUser;
    uint64_t BestCandidate_pObject;
    uint64_t BestCandidate_spInstanceData;
    uint32_t uiBestCandidateCount;
    uint32_t fBestScore;
};

extern "C" GetBestLightFunctor* GetBestLightFunctor_ctor(GetBestLightFunctor* self, void* apUser)
{
    self->pUser = apUser;
    self->vtable = &InventoryScoringFunctor_vftable;
    BGSObjectInstance_ctor_TESForm(reinterpret_cast<uint8_t*>(self) + 0x10, 0, 0);
    self->uiBestCandidateCount = 0;
    self->vtable = &GetBestLightFunctor_vftable;
    self->fBestScore = 0xFF7FFFFF;
    return self;
}
}   // namespace ns_GetBestLightFunctor_ctor

// @f4 0x140425c00  shared/tesforms/world/TESObjectREFR.cpp:20082
namespace ns_GetBestWeaponFunctor_ctor {
// InventoryScoringFunctor vftable, then GetBestWeaponFunctor vftable.
extern const unsigned char InventoryScoringFunctor_vftable[];
extern const unsigned char GetBestWeaponFunctor_vftable[];
// BIPED_OBJECT values indexed by WEAPON_TYPE.
extern const int weaponToBipedObject[];

extern "C" void BGSObjectInstance_ctor_TESForm(void* pInstance, void* pArg2, void* pArg3);



// GetBestWeaponFunctor  // src: PDB 1.10.155
struct GetBestWeaponFunctor {
    const unsigned char* __vftable;
    const TESForm* pUser;
    BGSObjectInstance BestCandidate;
    unsigned int uiBestCandidateCount;
    float fBestScore;
    int eCombatWeaponType;
    int eWeaponType;
    int eBipedObject;
};

// GetBestWeaponFunctor::GetBestWeaponFunctor  // src: PDB 1.10.155
GetBestWeaponFunctor* GetBestWeaponFunctor_ctor(GetBestWeaponFunctor* pThis,
                                    const TESForm* apUser,
                                    int aeCWType,
                                    int aeWType,
                                    bool abUseCannotWear)
{
    pThis->pUser = apUser;
    pThis->__vftable = InventoryScoringFunctor_vftable;
    BGSObjectInstance_ctor_TESForm(&pThis->BestCandidate, nullptr, nullptr);
    pThis->__vftable = GetBestWeaponFunctor_vftable;
    pThis->uiBestCandidateCount = 0;
    pThis->fBestScore = -3.402823466e38f;
    pThis->eCombatWeaponType = aeCWType;
    pThis->eWeaponType = aeWType;
    pThis->eBipedObject = BO_NONE;
    if (abUseCannotWear) {
        pThis->eBipedObject = (static_cast<unsigned int>(aeWType) <= 0xB)
                                 ? weaponToBipedObject[aeWType]
                                 : 0x20;
    }
    return pThis;
}
}   // namespace ns_GetBestWeaponFunctor_ctor

// @f4 0x140425cd0  shared/tesforms/world/TESObjectREFR.h:1218
namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);

// The engine's dynamic array; the two parts are set up by their own out-of-line constructors.  The count part
// starts at its only member, which is how its address is taken here.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&size));
    }
};

class ExtraDataList;
class TESBoundObject;

class TESObjectREFR {
public:
    // Visits the inventory items that belong to an outfit.
    class HandleOutfitItemsFunctor {
    public:
        union SecondData {
            unsigned int uiStackIndex;
            void* pData;
        };
        typedef void (*SetSecondDataFunction)(ExtraDataList& arExtra, unsigned int auiIndex, SecondData& arData);

        HandleOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR& arInventoryOwner);
        virtual ~HandleOutfitItemsFunctor();

        static void SetSecondDataAsStackIndex(ExtraDataList& arExtra, unsigned int auiIndex, SecondData& arData);

        BSTArray<void*> m_Items;
        unsigned int m_uiItemCount;
        unsigned int m_uiOutfitID;
        TESBoundObject* m_pCurrentObject;
        TESObjectREFR* m_pInventoryOwner;
        SetSecondDataFunction m_pfnSetSecondData;
    };
};

// src: PC_PDB_2019 0x140425cd0
TESObjectREFR::HandleOutfitItemsFunctor::HandleOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR& arInventoryOwner)
    : m_uiItemCount(0), m_uiOutfitID(auiOutfitID), m_pCurrentObject(0), m_pInventoryOwner(&arInventoryOwner),
      m_pfnSetSecondData(SetSecondDataAsStackIndex)
{
}
}   // namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_ctor

// @f4 0x140425dd0  shared/tesforms/world/TESObjectREFR.cpp:20024
namespace ns_InventoryScoringFunctor_ctor {
struct InventoryScoringFunctor;

struct BGSObjectInstance
{
	char data[0x10];
};

struct InventoryScoringFunctor
{
	void** pVtable;
	unsigned __int64 pUser;
	BGSObjectInstance BestCandidate;
	unsigned int uiBestCandidateCount;
	unsigned int fBestScore;
};

extern void* InventoryScoringFunctor_vftable[];
void BGSObjectInstance_ctor_TESForm(void*, unsigned int, unsigned int);

InventoryScoringFunctor* InventoryScoringFunctor_ctor(InventoryScoringFunctor* apThis, unsigned __int64 apUser)
{
	apThis->pUser = apUser;
	apThis->pVtable = InventoryScoringFunctor_vftable;
	BGSObjectInstance_ctor_TESForm(&apThis->BestCandidate, 0, 0);
	apThis->uiBestCandidateCount = 0;
	apThis->fBestScore = 0xff7fffff;
	return apThis;
}
}   // namespace ns_InventoryScoringFunctor_ctor

// @f4 0x140425e50  game/magic/NonActorMagicCaster.h:45
namespace ns_NonActorMagicCaster_ctor_TESObjectREFR {
// NonActorMagicCaster's constructor: builds the BSExtraData base, installs both vtables, records the
// reference that owns the caster and clears the following state word.
// src: RTTI (??_7NonActorMagicCaster@@6B@)

class BSExtraData;

void ExtraMagicCaster_ctor(BSExtraData* caster);   // BSExtraData's constructor

class __declspec(novtable) BSExtraData {
public:
    BSExtraData() { ExtraMagicCaster_ctor(this); }
    virtual ~BSExtraData();

    BSExtraData* next;      // +0x08
    uint16_t usFlags;
    uint8_t type;
};


struct CasterState {
    CasterState() : value(0) {}

    uint32_t value;
};

class NonActorMagicCaster : public BSExtraData, public MagicCaster {
public:
    NonActorMagicCaster(TESObjectREFR* ref);
    virtual ~NonActorMagicCaster();

    TESObjectREFR* ref;   // +0x60
    CasterState unk68;   // +0x68
};

NonActorMagicCaster::NonActorMagicCaster(TESObjectREFR* ref) : ref(ref)
{
}
}   // namespace ns_NonActorMagicCaster_ctor_TESObjectREFR

// @f4 0x140425ef0  game/magic/ReferenceEffectControllers.h:199


class TESEffectShader;
class BGSArtObject;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* out, TESObjectREFR* ref) throw();


class OwnedController : public ReferenceEffectController
{
public:
    OwnedController(TESObjectREFR* apTarget, TESEffectShader* apShader, TESObjectREFR* apFacingTarget, NiAVObject* apAttachRootOverride);
    virtual void v0();
    void SetTargetReference(TESObjectREFR* apTarget) throw();
    void UpdateAttachRootOverride() throw();

    TESEffectShader* pShader;           // 0x08
    BGSArtObject* pArt;                 // 0x10
    NiPointer<NiAVObject> spAttachRootOverride;   // 0x18
    uint32_t hTarget;                   // 0x20
    uint32_t hFacingTarget;             // 0x24
};

// src: PC_PDB_2019 0x140425ef0
OwnedController::OwnedController(TESObjectREFR* apTarget, TESEffectShader* apShader, TESObjectREFR* apFacingTarget, NiAVObject* apAttachRootOverride)
    : pShader(apShader), pArt(0), spAttachRootOverride(apAttachRootOverride), hTarget(0), hFacingTarget(0)
{
    if (apFacingTarget && (apFacingTarget->m_uiRefCount & 0x3ff) == 0)
        hFacingTarget = BSUntypedPointerHandle_21_5_hNull;
    else {
        uint32_t out;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&out, apFacingTarget);
        hFacingTarget = out;
    }
    SetTargetReference(apTarget);
    UpdateAttachRootOverride();
}

// @f4 0x140426010  shared/tesforms/world/TESObjectREFR.cpp:16689
extern char RemoveOutfitItemsFunctor_vftable;

void TESObjectREFR_HandleOutfitItemsFunctor_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* RemoveOutfitItemsFunctor_ctor(VtableObject* object)
{
    TESObjectREFR_HandleOutfitItemsFunctor_ctor(object);
    object->vtable = &RemoveOutfitItemsFunctor_vftable;
    return object;
}

// @f4 0x140426050  shared/tesforms/world/TESObjectREFR.cpp:331
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char TESObjectREFRFactory_vftable[];

uint64_t TESObjectREFRFactory_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TESObjectREFRFactory_vftable);
    IFormFactory_RegisterFormFactory(0x40, self);
    return self;
}

// @f4 0x140426080  bshavok/bhkWorld.h:748
namespace ns_bhkPickData_ctor_float {
// The startup initializer computes this translation unit's fBS2HkScaleSC.
extern float fHk2BSScaleSC_TESObjectREFR;
static const float fBS2HkScaleSC_TESObjectREFR = 1.0f / fHk2BSScaleSC_TESObjectREFR;

// src: PC_PDB_2019 0x14005b300 and 0x14027bd40 (world base classes)
class hknpWorld : public hkReferencedObject
{
};

class hknpBSWorld : public hknpWorld
{
};
class hknpCollisionQueryCollector;

// src: PC_PDB_2019 0x1415e8300 (ray fields)
struct hkcdRay
{
    void setOriginDirection(const hkVector4f& origin, const hkVector4f& direction, const hkSimdFloat32& fraction);

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// @f4-second-body 0x14042fcf0
inline void hkcdRay::setOriginDirection(const hkVector4f& origin, const hkVector4f& direction,
    const hkSimdFloat32& fraction)
{
    hkVector4f rayDirection;
    rayDirection.setXYZ_W(direction, fraction);
    rayDirection.zeroIfTrue(rayDirection.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(rayDirection);
    invDirection.setInt24W(rayDirection.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    m_direction = rayDirection;
    m_invDirection = invDirection;
    m_origin = origin;
}

// Material handle type and tag are named in the PC PDB.
struct hknpMaterialIdBaseDiscriminant;


// src: PC_PDB_2019 0x140828ed0
struct hknpQueryFilterData
{
    hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};

struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        uiUnknown00 = 0;
        ucUnknown18 = 0;
    }

    uint64_t uiUnknown00;  // meaning unknown
    hknpQueryFilterData filterData;  // name is a guess, from its type
    uint8_t ucUnknown18;   // meaning unknown
};

struct hkcdRayQueryFlags
{
    enum Enum {};
};

// src: PC_PDB_2019 0x1415227b0
struct hknpRayCastQuery : hknpCollisionQuery
{
    hknpRayCastQuery()
    {
        m_flags.clear();
    }

    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        kUnknown0 = 0  // name is a guess
    };
};

// src: PC_PDB_2019 0x14062f7a0


// src: PC_PDB_2019 0x1402515c0 (result fields)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId uiUnknown00;  // meaning unknown
        hknpMaterialId uiUnknown04;  // meaning unknown
        uint32_t uiUnknown08;  // meaning unknown
        uint32_t uiUnknown0C;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
    };

    hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = hknpCollisionQueryType::kUnknown0;
        m_hitResult = 0;
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.uiUnknown00 = hknpBodyId::invalid();
        m_queryBodyInfo.uiUnknown08 = 0xffffffff;
        m_queryBodyInfo.uiUnknown04 = hknpMaterialId::invalid();
        m_queryBodyInfo.uiUnknown0C = 0;
        m_queryBodyInfo.uiUnknown10 = 0;
        m_hitBodyInfo.uiUnknown00 = hknpBodyId::invalid();
        m_hitBodyInfo.uiUnknown08 = 0xffffffff;
        m_hitBodyInfo.uiUnknown04 = hknpMaterialId::invalid();
        m_hitBodyInfo.uiUnknown0C = 0;
        m_hitBodyInfo.uiUnknown10 = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<uint32_t> m_hitResult;
};

struct hknpRayCastQueryResult : hknpCollisionResult
{
};

class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        kUnknown3 = 3  // name is a guess
    };

    bhkPickData(CFilter aiFilter, const NiPoint3& arStart, const NiPoint3& arDir, float afLen);

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

// src: PC_PDB_2019 0x140426080
bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3& arStart, const NiPoint3& arDir, float afLen)
    : CustomCollideLayers(0), pnpCollector(0), eCollectorType(kUnknown3),
      IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false)
{
    hkVector4f start;
    start(0) = arStart.x * fBS2HkScaleSC_TESObjectREFR;
    start(1) = arStart.y * fBS2HkScaleSC_TESObjectREFR;
    start(2) = arStart.z * fBS2HkScaleSC_TESObjectREFR;
    start(3) = 0.0f;

    hkVector4f dir;
    dir(0) = arDir.x;
    dir(1) = arDir.y;
    dir(2) = arDir.z;
    dir(3) = 0.0f;

    npCastQuery.m_ray.setOriginDirection(start, dir, hkSimdFloat32(afLen * fBS2HkScaleSC_TESObjectREFR));
    npCastQuery.filterData.m_collisionFilterInfo = aiFilter.uiFilter;
}
}   // namespace ns_bhkPickData_ctor_float

// @f4 0x140426240  shared/misc/handletypes.h:126
namespace ns_HandleDetail_AsKeyStorage_dtor_RefrAudioUtils {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Shared heap block whose first field is its reference count.
struct RefrLoopingSoundEntry
{
    long uiRefCount;
};

// Holder of a reference to a shared block.
struct SharedBlockHolder
{
    uint64_t header;
    RefrLoopingSoundEntry* block;  // 0x08

    void HandleDetail_AsKeyStorage_dtor_RefrAudioUtils();
};

// Drops the reference; the last one returns the block to the game heap.
void SharedBlockHolder::HandleDetail_AsKeyStorage_dtor_RefrAudioUtils()
{
    RefrLoopingSoundEntry* shared = block;
    if (shared && _InterlockedDecrement(&shared->uiRefCount) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_RefrAudioUtils

// @f4 0x140426290
namespace ns_BSScrapArray_BSTEventSource_BSAnimationGraphEvent_dtor {
struct BSTEventSourceBSAnimationGraphEvent;  // BSTEventSource<BSAnimationGraphEvent>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTEventSource<BSAnimationGraphEvent>*, BSScrapArrayAllocator>
struct BSTEventSourceBSAnimationGraphEventPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTEventSource_BSAnimationGraphEvent_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTEventSourceBSAnimationGraphEventPtrArrayScrap::BSScrapArray_BSTEventSource_BSAnimationGraphEvent_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTEventSource_BSAnimationGraphEvent_dtor

// @f4 0x1404262c0
namespace ns_BSScrapArray_NiAVObject_dtor {
struct NiAVObject;  // NiAVObject
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<NiAVObject*, BSScrapArrayAllocator>
struct NiAVObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_NiAVObject_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NiAVObjectPtrArrayScrap::BSScrapArray_NiAVObject_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_NiAVObject_dtor

// @f4 0x1404262f0
namespace ns_BSScrapArray_TESBoundObject_dtor {
struct TESBoundObject;  // TESBoundObject
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESBoundObject*, BSScrapArrayAllocator>
struct TESBoundObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESBoundObject_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESBoundObjectPtrArrayScrap::BSScrapArray_TESBoundObject_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESBoundObject_dtor

// @f4 0x140426320
namespace ns_BSScrapArray_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject_dtor {
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObject;  // BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>, BSScrapArrayAllocator>
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap::BSScrapArray_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject_dtor

// @f4 0x140426350
namespace ns_BSScrapArray_ColObjSaveLoad_dtor {
struct Anonymous_namespace_ColObjSaveLoad;  // `anonymous_namespace'::ColObjSaveLoad
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::ColObjSaveLoad, BSScrapArrayAllocator>
struct Anonymous_namespace_ColObjSaveLoadArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_ColObjSaveLoad_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_ColObjSaveLoadArrayScrap::BSScrapArray_ColObjSaveLoad_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_ColObjSaveLoad_dtor

// @f4 0x140426380
namespace ns_BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap::BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor

// @f4 0x1404263b0
namespace ns_BSScrapArray_dtor_BipedAnim {
void BSTArray_Clear_BipedAnim(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor_BipedAnim(void* apArg1)
{
    BSTArray_Clear_BipedAnim(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSScrapArray_dtor_BipedAnim
