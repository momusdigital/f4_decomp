// Functions of shared/camera/CameraCaster in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <utility>
#include "NiPoint2.h"
#include "Setting.h"
#include "havok_base.h"
#include "shared/ChildBounds.h"
#include "shared/ChildCollection.h"
#include "shared/ChildData.h"
#include "shared/ChildListener.h"
#include "shared/ChildShape.h"
#include "shared/CollisionDetector.h"
#include "shared/CollisionQuery.h"
#include "shared/DispatchField.h"
#include "shared/DispatchSource.h"
#include "shared/Filter.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/QueryFilterData.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/Shape.h"
#include "shared/Walker.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "shared/hknpShapeQueryInfo.h"
#include "enums/BSContainer.h"

// @f4 0x140822cf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CameraCaster_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CameraCaster_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CameraCaster_lambda_3917b636_operator_call

// @f4 0x140822d40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CameraCaster_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CameraCaster_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CameraCaster_lambda_4b841932_operator_call

// @f4 0x1408245b0  shared/camera/CameraCaster.cpp:155
// src: reasoned — constant 9
int CameraCaster_GetCollisionGroup()
{
    return 9;
}

// @f4 0x1408245c0  shared/camera/CameraCaster.cpp:709
void* CameraCollisionRig_ctor(void** self) { *self = NULL; return self; }

// @f4 0x1408245e0  shared/camera/CameraCaster.cpp:713
namespace ns_CameraCollisionRig_dtor {
class OwnedHeldObject;

void CameraCollisionRigImpl_scalar_deleting_dtor(OwnedHeldObject* object, uint32_t flags);  // the object's deleting destructor

// src: reasoned name. A holder owning one object.
struct CameraCollisionRig {
    OwnedHeldObject* pImpl;  // 00
};

// src: reasoned name (one instance of a template). Deletes the held object when there is one and forgets it.
void CameraCollisionRig_dtor(CameraCollisionRig* holder)
{
    if (holder->pImpl) {
        CameraCollisionRigImpl_scalar_deleting_dtor(holder->pImpl, 1);
    }
    holder->pImpl = 0;
}
}   // namespace ns_CameraCollisionRig_dtor

// @f4 0x140824610  shared/camera/CameraCaster.cpp:719
namespace ns_CameraCollisionRig_Init {
struct CameraCollisionRig;

struct CameraCollisionRig
{
	unsigned __int64 pImpl;
    void Init();
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 CameraCollisionRigImpl_ctor(unsigned __int64);

void CameraCollisionRig::Init()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x220, 0, false);
	if (r1)
	{
	unsigned __int64 r2 = CameraCollisionRigImpl_ctor(r1);
	pImpl = r2;
	return;
	}
	pImpl = 0;
}
}   // namespace ns_CameraCollisionRig_Init

// @f4 0x140824680  shared/camera/CameraCaster.cpp:725
namespace ns_CameraCollisionRig_Destroy {
class OwnedHeldObject;

void CameraCollisionRigImpl_scalar_deleting_dtor(OwnedHeldObject* object, uint32_t flags);  // the object's deleting destructor

// src: reasoned name. A holder owning one object.
struct CameraCollisionRig {
    OwnedHeldObject* pImpl;  // 00
    void Destroy();
};

// src: reasoned name (one instance of a template). Deletes the held object when there is one and forgets it.
void CameraCollisionRig::Destroy()
{
    if (pImpl) {
        CameraCollisionRigImpl_scalar_deleting_dtor(pImpl, 1);
    }
    pImpl = 0;
}
}   // namespace ns_CameraCollisionRig_Destroy

// @f4 0x1408246b0  shared/camera/CameraCaster.cpp:734
void CameraCollisionRigImpl_SamplePoints(void* apObject);

void CameraCollisionRig_SamplePoints(void** apThis)
{
	if (*apThis)
		CameraCollisionRigImpl_SamplePoints(*apThis);
}

// @f4 0x1408246d0  shared/camera/CameraCaster.cpp:743
namespace ns_CameraCollisionRig_CalculateAdjustment {
extern uint64_t NiPoint2_ZERO;  // the current time stamp

// src: reasoned name. What the object hands back the stamp through.
struct StampScratch {
    uint64_t value;  // 00
};

class StampedThing;
const uint64_t* CameraCollisionRigImpl_CalculateAdjustment(StampedThing* thing, StampScratch* scratch);  // the thing's stamp

// src: reasoned name. A handle holding the thing (may be empty).
struct StampedThingHandle {
    StampedThing* thing;  // 00
};

// src: reasoned name. The held thing's stamp, or now when there is none.
uint64_t* CameraCollisionRig_CalculateAdjustment(StampedThingHandle* handle, uint64_t* stamp)
{
    StampedThing* thing = handle->thing;
    *stamp = NiPoint2_ZERO;
    if (thing) {
        StampScratch scratch;
        *stamp = *CameraCollisionRigImpl_CalculateAdjustment(thing, &scratch);
    }
    return stamp;
}
}   // namespace ns_CameraCollisionRig_CalculateAdjustment

// @f4 0x140824710  shared/camera/CameraCaster.cpp:754
// src: reasoned name. An object with a packed word at +0x204: the low half and a 16-bit value in the high half.
struct PackedWordOwner {
    char unk000[0x204];
    union {
        uint32_t packed;  // 204
        struct {
            uint16_t low;   // 204
            uint16_t high;  // 206
        } halves;
    };
};

// src: reasoned name. A handle holding the object (may be empty).
struct PackedWordHandle {
    PackedWordOwner* object;  // 00
};

// src: reasoned name. Sets the high half of the held object's packed word, if there is an object.
void CameraCollisionRig_SetCollisionGroup(PackedWordHandle* handle, uint32_t value)
{
    PackedWordOwner* object = handle->object;
    if (object) {
        object->halves.high = 0;
        object->packed |= value << 16;
    }
}

// @f4 0x140824740  shared/camera/CameraCaster.cpp:762
namespace ns_CameraCollisionRig_Reset {
extern uint64_t NiPoint2_ZERO;  // the current time stamp

// src: reasoned name. An object with two stamps at +0x1f0/+0x1f8 and a rate at +0x200.
struct CameraCollisionRigImpl {
    char unk000[0x1f0];
    uint64_t AdjustmentSpring_Position;   // 1F0
    uint64_t AdjustmentSpring_Velocity;  // 1F8
    float AdjustmentSpring_fSpringConstant;       // 200
};

// src: reasoned name. A handle holding the object (may be empty).
struct CameraCollisionRig {
    CameraCollisionRigImpl* pImpl;  // 00
    void Reset();
};

// src: reasoned name. Restarts the held object's stamps at now with a rate of one.
void CameraCollisionRig::Reset()
{
    CameraCollisionRigImpl* object = pImpl;
    if (object) {
        object->AdjustmentSpring_Position = NiPoint2_ZERO;
        object->AdjustmentSpring_Velocity = NiPoint2_ZERO;
        object->AdjustmentSpring_fSpringConstant = 1.0f;
    }
}
}   // namespace ns_CameraCollisionRig_Reset

// @f4 0x140824780  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:151
namespace ns_notImplementedClosestPoints_CameraCaster {
// Does nothing (an empty override or callback).
void notImplementedClosestPoints_CameraCaster()
{
}
}   // namespace ns_notImplementedClosestPoints_CameraCaster

// @f4 0x140824790  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:162
namespace ns_nopClosestPoints_CameraCaster {
// Does nothing (an empty override or callback).
void nopClosestPoints_CameraCaster()
{
}
}   // namespace ns_nopClosestPoints_CameraCaster

// @f4 0x1408247a0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:173
// Does nothing (an empty override or callback).
void notImplementedShapeCast_CameraCaster()
{
}

// @f4 0x1408247b0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:184
namespace ns_nopShapeCast_CameraCaster {
// Does nothing (an empty override or callback).
void nopShapeCast_CameraCaster()
{
}
}   // namespace ns_nopShapeCast_CameraCaster

// @f4 0x1408247c0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:450
namespace ns_hknpClosestPointFuncs_convexVsConvex_CameraCaster {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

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

// src: PC_PDB_2019 0x1408247c0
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
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_CameraCaster

// @f4 0x140825120  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:467
namespace ns_hknpClosestPointFuncs_convexVsCompressedMesh_CameraCaster {
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpCompressedMeshShapeUtil_getClosestPointsToConvex(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsCompressedMesh_CameraCaster(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped)
{
	hknpCompressedMeshShapeUtil_getClosestPointsToConvex(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped);
}
}   // namespace ns_hknpClosestPointFuncs_convexVsCompressedMesh_CameraCaster

// @f4 0x140825140  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:482
namespace ns_hknpClosestPointFuncs_convexVsExternMesh_CameraCaster {
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpExternMeshShapeUtil_getClosestPointsToConvex(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsExternMesh_CameraCaster(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped)
{
	hknpExternMeshShapeUtil_getClosestPointsToConvex(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped);
}
}   // namespace ns_hknpClosestPointFuncs_convexVsExternMesh_CameraCaster

// @f4 0x140825160  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:497
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpHeightFieldShape_getClosestPointsImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsHeightField_CameraCaster(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpHeightFieldShape_getClosestPointsImpl(apA, apB, apC, apD, apE, apF, apG, abH);
}

// @f4 0x140825180  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:512
namespace ns_hknpClosestPointFuncs_convexVsStaticCompound_CameraCaster {
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpStaticCompoundShape_getClosestPointsImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsStaticCompound_CameraCaster(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped)
{
	hknpStaticCompoundShape_getClosestPointsImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped);
}
}   // namespace ns_hknpClosestPointFuncs_convexVsStaticCompound_CameraCaster

// @f4 0x1408251a0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:527
namespace ns_hknpClosestPointFuncs_convexVsDynamicCompound_CameraCaster {
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpDynamicCompoundShape_getClosestPointsImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsDynamicCompound_CameraCaster(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped)
{
	hknpDynamicCompoundShape_getClosestPointsImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped);
}
}   // namespace ns_hknpClosestPointFuncs_convexVsDynamicCompound_CameraCaster

// @f4 0x1408251c0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:542
namespace ns_hknpClosestPointFuncs_compressedMeshVsCompressedMesh_CameraCaster {
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpCompressedMeshShapeUtil_getClosestPointsToCompressedMesh(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_compressedMeshVsCompressedMesh_CameraCaster(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped)
{
	hknpCompressedMeshShapeUtil_getClosestPointsToCompressedMesh(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped);
}
}   // namespace ns_hknpClosestPointFuncs_compressedMeshVsCompressedMesh_CameraCaster

// @f4 0x1408251e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:557
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_heightFieldVsCompressedMesh_CameraCaster(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(apA, apB, apC, apD, apE, apF, apG, abH);
}

// @f4 0x140825200  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:572
namespace ns_hknpClosestPointFuncs_heightFieldVsHeightfield_CameraCaster {
// Same code as 0x1414c2f30 (matched). Original name unknown.

void hknpHeightFieldShape_getClosestPointsToHeightfieldImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_heightFieldVsHeightfield_CameraCaster(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped)
{
	hknpHeightFieldShape_getClosestPointsToHeightfieldImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped);
}
}   // namespace ns_hknpClosestPointFuncs_heightFieldVsHeightfield_CameraCaster

// @f4 0x140825220  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:588
namespace ns_hknpClosestPointFuncs_externMeshVsShape_CameraCaster {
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

void hknpClosestPointFuncs_externMeshVsShape_CameraCaster(Walker* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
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
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_CameraCaster

// @f4 0x140825460  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:635
namespace ns_hknpClosestPointFuncs_compoundVsShape_CameraCaster {
class hknpCollisionQueryCollector;
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransformf {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransformf& a, const hkTransformf& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4 g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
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
    hkVector4 m_scale;                  // 40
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

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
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
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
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
void hknpClosestPointFuncs_compoundVsShape_CameraCaster(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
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
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_CameraCaster

// @f4 0x1408257a0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:694
namespace ns_hknpClosestPointFuncs_compoundVsCompound_CameraCaster {
struct hknpCollisionQueryContext;
void hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_CameraCaster(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_CameraCaster(hknpCollisionQueryContext* queryContext, DispatchSource* query, void* queryShapeInfo, DispatchField* targetShape, uint64_t targetShapeFilterData, uint64_t targetShapeInfo, uint64_t queryToTarget, bool queryAndTargetSwapped, uint64_t collector)
{
    if (query->unknown020->unknown012 > targetShape->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    else
        hknpClosestPointFuncs_compoundVsShape_CameraCaster(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_CameraCaster

// @f4 0x140825810  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:785
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCastShapeFuncs_castShapeConvex_CameraCaster {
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

// src: PC_PDB_2019 0x140825810
void hknpCastShapeFuncs_castShapeConvex_CameraCaster(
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
}   // namespace ns_hknpCastShapeFuncs_castShapeConvex_CameraCaster
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1408263f0  game/ai/AIProcess.h:1380
namespace ns_CameraCaster_lambda_4f119525_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t CameraCaster_lambda_4f119525_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_CameraCaster_lambda_4f119525_operator_call

// @f4 0x140826420  game/ai/AIProcess.h:1395
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t CameraCaster_lambda_218c895b_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return 1;
}

// @f4 0x140826440  shared/camera/CameraCaster.cpp:66
namespace ns_IsValidCollision {
struct Handle {
    uint32_t value;
};

struct NiRefObject {
    virtual void unk00();
    virtual void Release();
    long m_uiRefCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x1a];
    uint8_t cFormType;
    uint8_t unk1b[5];
    NiRefObject counter;
    uint8_t unk30[0xa0];
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct NiAVObject {
    uint8_t unk00[0xb8];
    uint32_t z;
    float m_kWorldBound_m_fRadius;
    uint8_t unkc0[0x48];
    uint8_t flag108;
};

struct NiPoint3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct ShapeCastResult {
    uint8_t unk00[0x4c];
    int32_t flags;
};

struct bhkWorld {};
struct Camera {};
struct Global {
    uint8_t unk00[0x40];
    uint32_t flag;
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern Global* BSTSingletonSDMBase_pinstanceS_VATS;
extern Camera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern float fActorFadeOutBoundMax_uValue_str;

TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* av);
bool PlayerCamera_QCameraEquals(Camera* camera, uint32_t value);
Handle* TESObjectREFR_GetHandle(TESObjectREFR* ref, Handle* out);
void HK2NI_NiPoint3(NiPoint3* point, ShapeCastResult* result);
bool bhkUtilFunctions_IsShapecastResultBackfaceHit(ShapeCastResult* result, bhkWorld* world);

static inline void AddRef(TESObjectREFR* ref)
{
    if (ref)
        _InterlockedIncrement(&ref->counter.m_uiRefCount);
}

static inline void ReleaseRef(TESObjectREFR* ref)
{
    NiRefObject* counter = &ref->counter;
    if ((_InterlockedDecrement(&counter->m_uiRefCount) & 0x3ff) == 0)
        counter->Release();
}

// src: PC_PDB_2019 0x140826440 (anonymous namespace)::IsValidCollision
bool IsValidCollision(ShapeCastResult* arShapeCastResult,
                   bhkWorld* apWorld,
                   NiAVObject* apAv,
                   Handle* ahCameraTarget,
                   Handle* ahCameraTargetFurniture,
                   TESObjectREFR** apClosestActor,
                   NiAVObject** apClosestActorAV,
                   NiPoint3* aClosestActorCollisionPt)
{
    int32_t type = arShapeCastResult->flags & 0x7f;
    bool valid = true;

    if (type != 0x11 && (!apAv || (apAv->flag108 & 1)))
        valid = false;
    else
    {
        switch (type)
        {
        case 5: case 8: case 0x13: case 0x14: case 0x19: case 0x1e:
        case 0x20: case 0x21: case 0x23:
            if (apAv)
            {
                TESObjectREFR* ref = TESObjectREFR_FindReferenceFor3D(apAv);
                if (ref)
                {
                    AddRef(ref);
                    TESObjectREFR* checkRef = (ref->cFormType == 0x41) ? ref : 0;
                    if (checkRef)
                    {
                        if (ref == TESObjectREFR_pPlayerRefr)
                        {
                            valid = false;
                        }
                        else
                        {
                            if (BSTSingletonSDMBase_pinstanceS_VATS->flag == 1 || PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12))
                            {
                                Handle handle1;
                                Handle* found = TESObjectREFR_GetHandle(ref, &handle1);
                                if (found->value == ahCameraTarget->value)
                                    valid = false;
                            }
                            if (type != 0x20)
                            {
                                if (*apClosestActor == 0)
                                {
                                    *apClosestActor = ref;
                                    *apClosestActorAV = apAv;
                                    if (!(fActorFadeOutBoundMax_uValue_str >= apAv->m_kWorldBound_m_fRadius))
                                    {
                                        aClosestActorCollisionPt->x = ref->x;
                                        aClosestActorCollisionPt->y = ref->y;
                                        aClosestActorCollisionPt->z = ref->z;
                                        aClosestActorCollisionPt->z = apAv->z;
                                    }
                                    else
                                    {
                                        HK2NI_NiPoint3(aClosestActorCollisionPt, arShapeCastResult);
                                    }
                                }
                                valid = false;
                            }
                        }
                    }
                    ReleaseRef(ref);
                }
            }
            break;

        case 1:
            if (apAv)
            {
                TESObjectREFR* ref = TESObjectREFR_FindReferenceFor3D(apAv);
                if (ref)
                    AddRef(ref);
                if (PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12))
                {
                    if (ref)
                    {
                        Handle handle1;
                        Handle* found = TESObjectREFR_GetHandle(ref, &handle1);
                        if (found->value == ahCameraTarget->value)
                            valid = false;
                    }
                }
                if (ref)
                {
                    Handle handle2;
                    Handle* found = TESObjectREFR_GetHandle(ref, &handle2);
                    if (found->value == ahCameraTargetFurniture->value)
                        valid = false;
                    ReleaseRef(ref);
                }
            }
            if (bhkUtilFunctions_IsShapecastResultBackfaceHit(arShapeCastResult, apWorld))
                valid = false;
            break;

        default:
            break;
        }
    }

    return valid;
}
}   // namespace ns_IsValidCollision

// @f4 0x1408266d0  shared/camera/CameraCaster.cpp:163
namespace ns_GetCameraTargets {
struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;             // 0x08
};

struct TESObjectREFR
{
    char unk00[0x20];
    NiRefObject handleRef; // 0x20
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct ObjectHandle;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ObjectHandle* handle, TESObjectREFR* reference);

// A handle to a reference: the invalid handle when the reference has no handle count yet.
struct ObjectHandle
{
    uint32_t value;

    ObjectHandle(TESObjectREFR* reference)
    {
        if (reference && !(reference->handleRef.m_uiRefCount & 0x3ff))
            value = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(this, reference);
    }
};

// Owning pointer to a reference: Release drops the handle count it holds.
struct ReferencePtr
{
    TESObjectREFR* pointer;

    void Release()
    {
        if (pointer) {
            NiRefObject* object = &pointer->handleRef;
            if ((_InterlockedDecrement(&object->m_uiRefCount) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
};

struct RefCounted
{
    virtual ~RefCounted();

    char unk08[0x08];
    long refCount;             // 0x10
    char unk14[0x0c];
    int type;                  // 0x20
    char unk24[0x15c];
    TESObjectREFR* target;         // 0x180
};

struct PlayerCamera
{
    char unk00[0x28];
    RefCounted* spCurrentState;       // 0x28
};

struct VATS
{
    char unk00[0x40];
    int eMode;                  // 0x40
    char unk44[0x4c];
    TESObjectREFR* spVATSTarget;       // 0x90
};

struct VATSCommand
{
    char unk00[0x08];
    uint32_t hTarget;           // 0x08
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern TESObjectREFR* pPlayer_2;

bool PlayerCamera_QCameraEquals(PlayerCamera* owner, uint32_t kind);
void PlayerCamera_GetCameraTarget(PlayerCamera* owner, ReferencePtr* reference);
bool VATS_GetCurrentAction(VATS* controller, VATSCommand** selection);
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSCommand* selection);
uint32_t* Actor_GetInteractionHandle(TESObjectREFR* reference, uint32_t* handle);

// src: PC_PDB_2019 0x1408266d0
void GetCameraTargets(ObjectHandle* hrCameraTarget, uint32_t* hrCameraTargetFurniture)
{
    bool controlled = BSTSingletonSDMBase_pinstanceS_VATS->eMode == 1;
    bool hasKind = PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0xc);
    ReferencePtr spcameraTarget;
    spcameraTarget.pointer = 0;
    PlayerCamera_GetCameraTarget(BSTSingletonSDMBase_pinstanceS_PlayerCamera, &spcameraTarget);
    *hrCameraTarget = ObjectHandle(spcameraTarget.pointer);

    if (controlled) {
        VATSCommand* spcurrentVATSAction = 0;
        if (VATS_GetCurrentAction(BSTSingletonSDMBase_pinstanceS_VATS, &spcurrentVATSAction))
            hrCameraTarget->value = spcurrentVATSAction->hTarget;
        else
            *hrCameraTarget = ObjectHandle(BSTSingletonSDMBase_pinstanceS_VATS->spVATSTarget);
        if (!hrCameraTarget->value)
            *hrCameraTarget = ObjectHandle(pPlayer_2);
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(spcurrentVATSAction);
    } else if (hasKind) {
        // Take a count on the current object, then build the handle from it.
        RefCounted* current = BSTSingletonSDMBase_pinstanceS_PlayerCamera->spCurrentState;
        RefCounted* object = BSTSingletonSDMBase_pinstanceS_PlayerCamera->spCurrentState;
        if (current)
            _InterlockedIncrement(&current->refCount);
        if (object) {
            if (object->type == 0xc)
                *hrCameraTarget = ObjectHandle(object->target);
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    } else {
        uint32_t handle;
        *hrCameraTargetFurniture = *Actor_GetInteractionHandle(pPlayer_2, &handle);
    }
    spcameraTarget.Release();
}
}   // namespace ns_GetCameraTargets

// @f4 0x1408268f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CameraCaster_lambda_7092d318_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CameraCaster_lambda_7092d318_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CameraCaster_lambda_7092d318_operator_call

// @f4 0x140826970  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CameraCaster_lambda_1182435e_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CameraCaster_lambda_1182435e_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CameraCaster_lambda_1182435e_operator_call

// @f4 0x140826a00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CameraCaster_lambda_6da7e401_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CameraCaster_lambda_6da7e401_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CameraCaster_lambda_6da7e401_operator_call

// @f4 0x140826a20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool CameraCaster_lambda_6da7e401_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x140826a70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CameraCaster_lambda_346b8658_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CameraCaster_lambda_346b8658_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CameraCaster_lambda_346b8658_operator_call

// @f4 0x140826ac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CameraCaster_lambda_346b8658_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CameraCaster_lambda_346b8658_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CameraCaster_lambda_346b8658_helper_func_cdecl

// @f4 0x140826b60  game/ai/AIProcess.h:1441
namespace ns_CameraCaster_lambda_6d8ae5cd_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int CameraCaster_lambda_6d8ae5cd_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_CameraCaster_lambda_6d8ae5cd_operator_call

// @f4 0x140826ba0  game/ai/AIProcess.h:1453
namespace ns_CameraCaster_lambda_ac35425d_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t CameraCaster_lambda_ac35425d_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return BSContainer::Continue;
}
}   // namespace ns_CameraCaster_lambda_ac35425d_operator_call

// @f4 0x140826be0  game/ai/AIProcess.h:1441
namespace ns_CameraCaster_lambda_7d5d5e28_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int CameraCaster_lambda_7d5d5e28_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_CameraCaster_lambda_7d5d5e28_operator_call

// @f4 0x140826c10  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:72
struct EventKey
{
    uint16_t type;
    uint32_t id;
    void* source;
};

struct EventData
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
};

struct EventInfo
{
    EventKey key;
    EventData data;
    void* target;

    EventInfo(const EventKey& eventKey, const EventData& eventData, void* eventTarget)
    {
        key.type = eventKey.type;
        key.id = eventKey.id;
        key.source = eventKey.source;
        data.unk00 = eventData.unk00;
        data.unk08 = eventData.unk08;
        data.unk10 = eventData.unk10;
        data.unk18 = eventData.unk18;
        target = eventTarget;
    }
};

struct EventHandler
{
    virtual ~EventHandler();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool Handle(uint32_t kind, bool enabled, const EventInfo& current, const EventInfo& previous);
};

struct EventSender
{
    EventHandler* handler;
    EventKey key;
    void* unk18;
    void* target;

    bool isCollisionEnabled_2_hknpShapeCastQuery_CameraCaster(const EventData& data, void* otherTarget, const EventKey& otherKey, const EventData& otherData, bool disabled);
};

// Passes both event records to the handler; with no handler the event counts as handled.
bool EventSender::isCollisionEnabled_2_hknpShapeCastQuery_CameraCaster(const EventData& data, void* otherTarget, const EventKey& otherKey, const EventData& otherData, bool disabled)
{
    if (handler)
    {
        EventInfo current(key, data, target);
        EventInfo previous(otherKey, otherData, otherTarget);
        if (!handler->Handle(2, !disabled, current, previous))
            return false;
    }
    return true;
}

// @f4 0x140826cf0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:72
struct Object;
struct Localm78;
struct Arg1;
struct Arg3;
struct Arg4;
class Type5_0;

struct Object
{
	Type5_0* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
	unsigned __int64 u10;
	char pad18[0x8];
	unsigned __int64 u20;
};

struct Localm78
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x2];
	unsigned int u3c;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg3
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};

struct Arg4
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

class Type5_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned char V5(unsigned int, unsigned char, void*, void*);
};

unsigned char isCollisionEnabled_4_hknpClosestPointsQuery_CameraCaster(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4, unsigned char auiArg5)
{
	Localm78 kLocalm78;
	Type5_0* v0 = apThis->p0;
	if (v0)
	{
	kLocalm78.u38 = (unsigned short)apThis->u8;
	kLocalm78.u3c = apThis->uc;
	kLocalm78.u40 = apThis->u10;
	kLocalm78.u48 = apArg1->u0;
	kLocalm78.u50 = apArg1->u8;
	kLocalm78.u58 = apArg1->u10;
	kLocalm78.u60 = apArg1->u18;
	kLocalm78.u68 = apThis->u20;
	kLocalm78.u0 = (unsigned short)apArg3->u0;
	kLocalm78.u4 = apArg3->u4;
	kLocalm78.u8 = apArg3->u8;
	kLocalm78.u10 = apArg4->u0;
	kLocalm78.u18 = apArg4->u8;
	kLocalm78.u20 = apArg4->u10;
	kLocalm78.u28 = apArg4->u18;
	kLocalm78.u30 = auiArg2;
	unsigned char r0 = v0->V5(4, !(unsigned char)auiArg5, &kLocalm78.u38, &kLocalm78);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}

// @f4 0x140826dd0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
void hknpCompressedMeshShape_castShapeImpl(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_CameraCaster(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* unused7, bool queryAndTargetSwapped, void* collector,
                   void* startCollector)
{
    hknpCompressedMeshShape_castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryAndTargetSwapped, collector, startCollector);
}

// @f4 0x140826e20  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_CameraCaster {
void hknpDynamicCompoundShape_castShapeImpl(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_CameraCaster(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, void* collector,
                   void* startCollector)
{
    hknpDynamicCompoundShape_castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryAndTargetSwapped, collector, startCollector);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_CameraCaster

// @f4 0x140826e70  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_CameraCaster {
void hknpExternMeshShape_castShapeImpl(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_CameraCaster(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, void* collector,
                   void* startCollector)
{
    hknpExternMeshShape_castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryAndTargetSwapped, collector, startCollector);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_CameraCaster

// @f4 0x140826ec0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_CameraCaster {
void hknpHeightFieldShape_castShapeImpl(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_CameraCaster(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, void* collector,
                   void* startCollector)
{
    hknpHeightFieldShape_castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryAndTargetSwapped, collector, startCollector);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_CameraCaster

// @f4 0x140826f10  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
void hknpStaticCompoundShape_castShapeImpl(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_CameraCaster(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* unused7, bool queryAndTargetSwapped, void* collector,
                   void* startCollector)
{
    hknpStaticCompoundShape_castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryAndTargetSwapped, collector, startCollector);
}

// @f4 0x140826f60  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster {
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

void hknpClosestPointFuncs_compoundVsShape_CameraCaster(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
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

    hknpClosestPointFuncs_compoundVsShape_CameraCaster(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster

// @f4 0x1408270e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_CameraCaster {
struct Shape;
struct ShapeInfo;
struct TriangleShape;
struct Hit;

// A four-float SIMD vector.
struct hkVector4f
{
    // Negates all four components by flipping their sign bits.
    void SetNeg(const hkVector4f& source)
    {
        quad = _mm_xor_ps(source.quad,
            _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_castps_si128(_mm_setzero_ps()), 0x8000, 1), _MM_SHUFFLE(0, 0, 0, 0))));
    }

    __m128 quad;
};

// Three column vectors.
struct hkRotationf
{
    void SetTranspose(const hkRotationf& source)
    {
        __m128 first = source.column0.quad;
        __m128 second = source.column1.quad;
        __m128 third = source.column2.quad;

        __m128 low = _mm_unpacklo_ps(first, second);
        __m128 last = _mm_shuffle_ps(_mm_unpackhi_ps(first, second), third, _MM_SHUFFLE(3, 2, 1, 0));
        first = _mm_movelh_ps(low, third);
        second = _mm_shuffle_ps(_mm_movehl_ps(first, low), third, _MM_SHUFFLE(3, 1, 1, 0));
        third = last;

        column0.quad = first;
        column1.quad = second;
        column2.quad = third;
    }

    hkVector4f column0;
    hkVector4f column1;
    hkVector4f column2;
};

// A rotation and a translation.
struct hkTransformf
{
    // Rotates a direction by the rotation's columns.
    static __m128 RotateDirection(const hkRotationf& rotation, const hkVector4f& direction)
    {
        const __m128 x = _mm_shuffle_ps(direction.quad, direction.quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 y = _mm_shuffle_ps(direction.quad, direction.quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 z = _mm_shuffle_ps(direction.quad, direction.quad, _MM_SHUFFLE(2, 2, 2, 2));
        const __m128 scaled0 = _mm_mul_ps(rotation.column0.quad, x);
        const __m128 scaled1 = _mm_mul_ps(rotation.column1.quad, y);
        const __m128 scaled2 = _mm_mul_ps(rotation.column2.quad, z);
        return _mm_add_ps(_mm_add_ps(scaled0, scaled1), scaled2);
    }

    // Inverts a rigid transform: transposed rotation, and the negated translation rotated by it.
    void SetInverse(const hkTransformf& source)
    {
        rotation.SetTranspose(source.rotation);
        hkVector4f negated;
        negated.SetNeg(source.translation);
        translation.quad = RotateDirection(rotation, negated);
    }

    hkRotationf rotation;
    hkVector4f translation;
};

// Material and filter values of one shape in a query.
struct hknpQueryFilterData
{
    hknpQueryFilterData& operator=(const hknpQueryFilterData& other)
    {
        materialId = other.materialId;
        collisionFilterInfo = other.collisionFilterInfo;
        userData = other.userData;
        return *this;
    }

    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

// A closest-points query for one shape.
class hknpCollisionFilter;
class hknpBody;
struct hknpClosestPointsQuery
{
    hknpCollisionFilter* unk00;
    hknpQueryFilterData filterData;
    uint64_t unk18;
    const Shape* shape;
    uint64_t unk28;
    hknpBody* unk30;
};

// Scratch state shared by the query functions.
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
struct hknpCollisionQueryContext
{
    hknpCollisionQueryDispatcherBase* unk00;
    hknpShapeTagCodec* unk08;
    TriangleShape* queryTriangle;
    TriangleShape* targetTriangle;
};

// The largest hit fraction; collectors start with it.
extern const __m128 g_vectorfConstants_34_m128_f32_0;

// Receives the hits of a query.
struct hknpCollisionQueryCollector
{
    hknpCollisionQueryCollector() : hints(0)
    {
        earlyOutHitFraction = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void unk00(const Hit& hit) = 0;

    int hints;
    __m128 earlyOutHitFraction;
};

// Forwards hits to another collector with query and target exchanged.  src: RTTI
class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector) : child(childCollector)
    {
        hints = child->hints;
        earlyOutHitFraction = child->earlyOutHitFraction;
    }

    virtual void unk00(const Hit& hit);

    hknpCollisionQueryCollector* child;
};

void hknpCompressedMeshShapeUtil_getClosestPointsToConvex(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const ShapeInfo& queryShapeInfo,
                   const Shape* targetShape, const hknpQueryFilterData& targetShapeFilterData,
                   const ShapeInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

static inline void SwapTriangles(TriangleShape*& first, TriangleShape*& second)
{
    TriangleShape* held = first;
    first = second;
    second = held;
}

// Runs a closest-points query with the query shape and the target shape exchanged,
// reporting the hits through a collector that exchanges them back.
void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_CameraCaster(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const ShapeInfo& queryShapeInfo,
                   const Shape* targetShape, const hknpQueryFilterData& targetShapeFilterData,
                   const ShapeInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    targetToQuery.SetInverse(queryToTarget);

    hknpClosestPointsQuery flippedQuery = query;
    flippedQuery.shape = targetShape;
    flippedQuery.filterData = targetShapeFilterData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    SwapTriangles(queryContext->queryTriangle, queryContext->targetTriangle);
    hknpCompressedMeshShapeUtil_getClosestPointsToConvex(queryContext, flippedQuery, targetShapeInfo, query.shape, query.filterData, queryShapeInfo,
                  targetToQuery, !queryAndTargetSwapped, &flippedCollector);
    SwapTriangles(queryContext->queryTriangle, queryContext->targetTriangle);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_CameraCaster

// @f4 0x140827260  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_CameraCaster {
// src: PC_PDB_2019 0x140827260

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

extern "C" void hknpDynamicCompoundShape_getClosestPointsImpl(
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

void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_CameraCaster(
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

    hknpDynamicCompoundShape_getClosestPointsImpl(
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
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_CameraCaster

// @f4 0x1408273e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_CameraCaster {
// src: PC_PDB_2019 0x1408273e0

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

extern "C" void hknpExternMeshShapeUtil_getClosestPointsToConvex(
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

void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_CameraCaster(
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

    hknpExternMeshShapeUtil_getClosestPointsToConvex(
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
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_CameraCaster

// @f4 0x140827560  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_CameraCaster {
// src: PC_PDB_2019 0x140827560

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

extern "C" void hknpHeightFieldShape_getClosestPointsImpl(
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

void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_CameraCaster(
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

    hknpHeightFieldShape_getClosestPointsImpl(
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
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_CameraCaster

// @f4 0x1408276e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_CameraCaster {
template <class T> inline void Swap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// Rotation columns followed by the translation.
struct hkTransformf {
    __m128 rotation[3];
    __m128 translation;

    // Stores the inverse of a rigid transform: transposed rotation and the
    // negated translation rotated by it.
    void SetToInverse(const hkTransformf& other)
    {
        const __m128 col0 = other.rotation[0];
        const __m128 col1 = other.rotation[1];
        const __m128 col2 = other.rotation[2];
        const __m128 low = _mm_unpacklo_ps(col0, col1);
        rotation[2] = _mm_shuffle_ps(_mm_unpackhi_ps(col0, col1), col2, 0xe4);
        rotation[0] = _mm_movelh_ps(low, col2);
        rotation[1] = _mm_shuffle_ps(_mm_movehl_ps(rotation[0], low), col2, 0xd4);

        __m128i signBits = _mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0);
        __m128 negated = _mm_xor_ps(other.translation, _mm_castsi128_ps(signBits));
        __m128 x = _mm_shuffle_ps(negated, negated, 0x00);
        __m128 y = _mm_shuffle_ps(negated, negated, 0x55);
        __m128 z = _mm_shuffle_ps(negated, negated, 0xaa);
        translation = _mm_add_ps(_mm_add_ps(_mm_mul_ps(rotation[0], x), _mm_mul_ps(rotation[1], y)),
                                 _mm_mul_ps(rotation[2], z));
    }
};

class hknpShape;  // src: RTTI

// src: RTTI (template argument of hkSignal1)
struct hknpMaterialId {
    uint16_t value;

    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        value = other.value;
        return *this;
    }
};

// Material, collision filter info and user data attached to one side of a query.
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

class hknpCollisionFilter;
class hknpBody;
struct hknpClosestPointsQuery {
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    void* unk18;
    const hknpShape* m_shape;
    void* unk28;
    hknpBody* m_body;
};

struct ShapeInfo;

// Vector of the largest float the physics code uses, the default distance limit.
extern __m128 g_vectorfConstants_34_m128_f32_0;

// src: RTTI
class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() : flags(0) { distanceLimit = g_vectorfConstants_34_m128_f32_0; }

    virtual void* Destroy(unsigned int mode);
    virtual void Unk01();
    virtual void reset(const void* hit);
    virtual bool addHit() const;
    virtual int hasHit() const;
    virtual const void* getNumHits() const;
    virtual void getHits();

    uint32_t flags;
    __m128 distanceLimit;
};

// src: RTTI
// Wraps the caller's collector for a query run with its two shapes exchanged.
class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) : childCollector(child)
    {
        flags = childCollector->flags;
        distanceLimit = childCollector->distanceLimit;
    }

    virtual void* Destroy(unsigned int mode);
    virtual void Unk01();
    virtual void reset(const void* hit);
    virtual bool addHit() const;
    virtual int hasHit() const;
    virtual const void* getNumHits() const;
    virtual void getHits();

    hknpCollisionQueryCollector* childCollector;
};

// Per-query scratch state with one buffer for each side of the query.
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
};

void hknpStaticCompoundShape_getClosestPointsImpl(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query, const ShapeInfo& queryShapeInfo,
                   const hknpShape* targetShape, const hknpQueryFilterData& targetFilterData,
                   const ShapeInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool swapped,
                   hknpCollisionQueryCollector* collector);

// Runs the closest-points query with the query and target shapes exchanged: the
// query is rebuilt around the target shape, the transform inverted, the context's
// side buffers swapped for the call, and hits go through a flipping collector.
void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_CameraCaster(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const ShapeInfo& queryShapeInfo,
                   const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData,
                   const ShapeInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
                   hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    targetToQuery.SetToInverse(queryToTarget);

    hknpClosestPointsQuery flippedQuery = query;
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData = targetShapeFilterData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    Swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hknpStaticCompoundShape_getClosestPointsImpl(queryContext, flippedQuery, targetShapeInfo, query.m_shape, query.m_filterData, queryShapeInfo,
                  targetToQuery, !queryAndTargetSwapped, &flippedCollector);
    Swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_CameraCaster

// @f4 0x140827860  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_CameraCaster {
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

void hknpClosestPointFuncs_externMeshVsShape_CameraCaster(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_CameraCaster(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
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

    hknpClosestPointFuncs_externMeshVsShape_CameraCaster(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_CameraCaster

// @f4 0x1408279e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_CameraCaster {
// src: PC_PDB_2019 0x1408279e0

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

extern "C" void hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(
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

void hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_CameraCaster(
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

    hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(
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
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_CameraCaster

// @f4 0x140828600  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:276
namespace ns_unwrapLodShapeClosestPointsFunc_1_CameraCaster {
class hknpBody;
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hkRefCountedProperties;
class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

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
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<1>.
// src: PC_PDB_2019 0x140828600
static const int UNWRAP = 1;
void unwrapLodShapeClosestPointsFunc_1_CameraCaster(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(targetShape);
    int lod = hkMath::min2((int)query.m_levelOfDetail, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = UNWRAP ? &updatedTargetShapeInfo : &updatedQueryShapeInfo;
    lodInfo->m_shapeKeyPath.appendSubKey(lod, lodShape->m_numShapeKeyBits);
    const hknpShape* childShape = lodShape->m_shapes[lod];
    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = updatedQuery.m_shape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = childShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = childShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_closestPointsFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        childShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_unwrapLodShapeClosestPointsFunc_1_CameraCaster

// @f4 0x1408288d0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:276
namespace ns_unwrapLodShapeClosestPointsFunc_2_CameraCaster {
class hknpBody;
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hkRefCountedProperties;
class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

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
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<2>.
// src: PC_PDB_2019 0x1408288d0
void unwrapLodShapeClosestPointsFunc_2_CameraCaster(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* queryLodShape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    int queryLod = hkMath::min2((int)updatedQuery.m_levelOfDetail, queryLodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* queryLodInfo = &updatedQueryShapeInfo;
    queryLodInfo->m_shapeKeyPath.appendSubKey(queryLod, queryLodShape->m_numShapeKeyBits);
    const hknpShape* queryChild = queryLodShape->m_shapes[queryLod];
    updatedQuery.m_shape = queryChild;

    const hknpLodShape* targetLodShape = static_cast<const hknpLodShape*>(targetShape);
    int targetLod = hkMath::min2((int)query.m_levelOfDetail, targetLodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* targetLodInfo = &updatedTargetShapeInfo;
    targetLodInfo->m_shapeKeyPath.appendSubKey(targetLod, targetLodShape->m_numShapeKeyBits);
    const hknpShape* targetChild = targetLodShape->m_shapes[targetLod];
    const ClosestPointsFunc (*funcs)[11] = queryContext->m_dispatcher->m_closestPointsFuncs;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = queryChild;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = targetChild;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryShapeType = updatedQuery.m_shape->getType();
    int queryType = queryContext->m_dispatcher->m_baseTypeMap[queryShapeType];
    int targetShapeType = targetChild->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    funcs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetChild, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_unwrapLodShapeClosestPointsFunc_2_CameraCaster

// @f4 0x140828c00  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:276
namespace ns_unwrapLodShapeClosestPointsFunc_0_CameraCaster {
class hknpBody;
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hkRefCountedProperties;
class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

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
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<0>.
// src: PC_PDB_2019 0x140828c00
static const int UNWRAP = 0;
void unwrapLodShapeClosestPointsFunc_0_CameraCaster(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    int lod = hkMath::min2((int)updatedQuery.m_levelOfDetail, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = UNWRAP ? &updatedTargetShapeInfo : &updatedQueryShapeInfo;
    lodInfo->m_shapeKeyPath.appendSubKey(lod, lodShape->m_numShapeKeyBits);
    const hknpShape* childShape = lodShape->m_shapes[lod];
    updatedQuery.m_shape = childShape;
    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = childShape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = targetShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = targetShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_closestPointsFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_unwrapLodShapeClosestPointsFunc_0_CameraCaster

// @f4 0x140829860  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:212
namespace ns_unwrapMaskedShapeClosestPointsFunc_1_CameraCaster {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

template <int MASKED_SIDE>
void unwrapMaskedShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                        const hknpQueryFilterData& targetShapeFilterData,
                                        const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x140829860
template <>
void unwrapMaskedShapeClosestPointsFunc<1>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                           const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                           const hknpQueryFilterData& targetShapeFilterData,
                                           const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                           bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpMaskedShape* maskedShape = static_cast<const hknpMaskedShape*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);
    updatedTargetShapeInfo.m_shapeKeyMask = maskedShape->m_mask;
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery,
                                updatedQueryShapeInfo, maskedShape->m_shape, targetShapeFilterData, updatedTargetShapeInfo,
                                queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace ns_unwrapMaskedShapeClosestPointsFunc_1_CameraCaster

// @f4 0x140829af0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:212
namespace ns_unwrapMaskedShapeClosestPointsFunc_2_CameraCaster {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

template <int MASKED_SIDE>
void unwrapMaskedShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                        const hknpQueryFilterData& targetShapeFilterData,
                                        const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x140829af0
template <>
void unwrapMaskedShapeClosestPointsFunc<2>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                           const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                           const hknpQueryFilterData& targetShapeFilterData,
                                           const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                           bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpMaskedShape* maskedQueryShape = static_cast<const hknpMaskedShape*>(query.m_shape.val());
    const hknpMaskedShape* maskedTargetShape = static_cast<const hknpMaskedShape*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);
    updatedQueryShapeInfo.m_shapeKeyMask = maskedQueryShape->m_mask;
    updatedQuery.m_shape = maskedQueryShape->m_shape;
    updatedTargetShapeInfo.m_shapeKeyMask = maskedTargetShape->m_mask;
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery,
                                updatedQueryShapeInfo, maskedTargetShape->m_shape, targetShapeFilterData, updatedTargetShapeInfo,
                                queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace ns_unwrapMaskedShapeClosestPointsFunc_2_CameraCaster

// @f4 0x14082a820  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:354
namespace ns_unwrapScaledConvexShapeClosestPointsFunc_1_CameraCaster {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_SHAPE_CAST = 2, QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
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

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
    DispatchTable<ShapeCastFunc> m_shapeCastDispatchTable;
};

// A convex shape drawn with a non-uniform scale and an offset.
class hknpScaledConvexShapeBase : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

__forceinline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                             hknpCollisionQueryCollector* startCollector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_SHAPE_CAST,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template <int SCALED_SIDE>
void unwrapScaledConvexShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x14082a820
template <>
void unwrapScaledConvexShapeClosestPointsFunc<1>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpScaledConvexShapeBase* scaledShape = static_cast<const hknpScaledConvexShapeBase*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo queryShapeInfoWithScale(queryShapeInfo);
    hknpShapeQueryInfo targetShapeInfoWithScale(targetShapeInfo);
    targetShapeInfoWithScale.m_shapeConvexRadius = scaledShape->m_convexRadius;
    if (!scaledShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        targetShapeInfoWithScale.m_shapeIsScaled = 1;
        targetShapeInfoWithScale.m_shapeScale = scaledShape->m_scale;
        targetShapeInfoWithScale.m_shapeScaleOffset = scaledShape->m_translation;
    }
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery, queryShapeInfoWithScale,
        scaledShape->m_childShape, targetShapeFilterData, targetShapeInfoWithScale, queryToTarget,
        queryAndTargetSwapped, collector);
}
}
}   // namespace ns_unwrapScaledConvexShapeClosestPointsFunc_1_CameraCaster

// @f4 0x14082aae0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:354
namespace ns_unwrapScaledConvexShapeClosestPointsFunc_2_CameraCaster {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_SHAPE_CAST = 2, QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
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

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
    DispatchTable<ShapeCastFunc> m_shapeCastDispatchTable;
};

// A convex shape drawn with a non-uniform scale and an offset.
class hknpScaledConvexShapeBase : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

__forceinline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                             hknpCollisionQueryCollector* startCollector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_SHAPE_CAST,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template <int SCALED_SIDE>
void unwrapScaledConvexShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x14082aae0
template <>
void unwrapScaledConvexShapeClosestPointsFunc<2>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpScaledConvexShapeBase* scaledTargetShape = static_cast<const hknpScaledConvexShapeBase*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo queryShapeInfoWithScale(queryShapeInfo);
    hknpShapeQueryInfo targetShapeInfoWithScale(targetShapeInfo);
    const hknpScaledConvexShapeBase* scaledQueryShape = static_cast<const hknpScaledConvexShapeBase*>(updatedQuery.m_shape.val());
    queryShapeInfoWithScale.m_shapeConvexRadius = scaledQueryShape->m_convexRadius;
    if (!scaledQueryShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        queryShapeInfoWithScale.m_shapeIsScaled = 1;
        queryShapeInfoWithScale.m_shapeScale = scaledQueryShape->m_scale;
        queryShapeInfoWithScale.m_shapeScaleOffset = scaledQueryShape->m_translation;
    }
    updatedQuery.m_shape = scaledQueryShape->m_childShape;
    targetShapeInfoWithScale.m_shapeConvexRadius = scaledTargetShape->m_convexRadius;
    if (!scaledTargetShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        targetShapeInfoWithScale.m_shapeIsScaled = 1;
        targetShapeInfoWithScale.m_shapeScale = scaledTargetShape->m_scale;
        targetShapeInfoWithScale.m_shapeScaleOffset = scaledTargetShape->m_translation;
    }
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery, queryShapeInfoWithScale,
        scaledTargetShape->m_childShape, targetShapeFilterData, targetShapeInfoWithScale, queryToTarget,
        queryAndTargetSwapped, collector);
}
}
}   // namespace ns_unwrapScaledConvexShapeClosestPointsFunc_2_CameraCaster

// @f4 0x14082ba50  shared/camera/CameraCaster.cpp:457
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_CameraCollisionRigImpl_ctor {
#define HK_DISABLE_MATH_CONSTRUCTORS
namespace hknpCollisionDispatchType {
enum Enum { CONVEX = 1 };
}
class __declspec(align(16)) hknpShape : public hkReferencedObject {
  public:
    enum FlagsEnum { ConvexShape = 1, SinglePointManifold = 16, SmallFaceIndices = 256 };
    struct Header {
        hkUint16 m_flags;
        hkUint8 m_numShapeKeyBits;
        hkUint8 m_dispatchType;
    };
    // The base initializes the whole dispatch word. The sphere replaces just the flag bits.
    union {
        Header m_header;
        hkUint32 m_shapeInfo;
    };
    hkReal m_convexRadius;
    hkUlong m_userData;
    class hkRefCountedProperties *m_properties;
    hknpShape(hknpCollisionDispatchType::Enum dispatchType, float radius) : m_convexRadius(radius) {
        m_shapeInfo = ConvexShape | (static_cast<hkUint32>(dispatchType) << 24);
        m_properties = 0;
        m_userData = 0;
    }
};
template <class T> struct hkRelArray {
    hkUint16 m_size, m_offset;
    T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
};
class hkcdVertex : public hkVector4f {
  public:
    void setPosition(const hkVector4f &pos) { hkVector4f::operator=(pos); }
    void setId(int id) { setInt24W(id); }
};
class hknpConvexShape : public hknpShape {
  public:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
    hknpConvexShape(int numVertices, float radius) : hknpShape(hknpCollisionDispatchType::CONVEX, radius) {
        m_vertices.m_offset = static_cast<hkUint16>(hkGetByteOffset(&m_vertices, this + 1));
        m_vertices.m_size = static_cast<hkUint16>(numVertices);
    }
    hkcdVertex *getVertices() { return m_vertices.begin(); }
};
class hknpSphereShape : public hknpConvexShape {
  public:
    hknpSphereShape(const hkVector4f &center, float radius) : hknpConvexShape(4, radius) {
        m_header.m_flags = ConvexShape | SinglePointManifold | SmallFaceIndices;
        hkcdVertex *v = getVertices();
        v[0].setPosition(center);
        v[1].setPosition(center);
        v[2].setPosition(center);
        v[3].setPosition(center);
        v[0].setId(0);
        v[1].setId(0);
        v[2].setId(0);
        v[3].setId(0);
    }
    static __forceinline hknpSphereShape *createInPlace(const hkVector4f &center, float radius,
                                                        unsigned char *buffer, int bufferSize) {
        hknpSphereShape *sphere = new (buffer) hknpSphereShape(center, radius);
        sphere->setMemorySizeAndFlags(0);
        return sphere;
    }
};
struct bhkCollisionQueryResultHandle {
    unsigned __int64 ullData;
    bhkCollisionQueryResultHandle() : ullData(~0ull) {}
};
extern const NiPoint2 NiPoint2_ZERO;
namespace BSSpring {
template <class T> struct SpringState {
    T position, velocity;
    float scale;
    SpringState() : position(NiPoint2_ZERO), velocity(NiPoint2_ZERO), scale(1.0f) {}
    void Reset() {
        position = NiPoint2_ZERO;
        velocity = NiPoint2_ZERO;
        scale = 1.0f;
    }
};
} // namespace BSSpring
class CFilter {
  public:
    union {
        unsigned value;
        struct {
            unsigned short layer, group;
        };
    };
    CFilter() {}
    explicit CFilter(unsigned data) : value(data) {}
};
class Actor;
// The member call passes the actor first and the filter result address second.
extern CFilter *Actor_GetCollisionFilter(const Actor *actor, CFilter *result);
extern Actor *pPlayer_2;
extern const float fHk2BSScaleSC_CameraCaster;
static const float fBS2HkScaleSC_CameraCaster = 1.0f / fHk2BSScaleSC_CameraCaster;
extern SettingT<INISettingCollection> fCameraCollisionRigSphereRadius;
class CameraCollisionRigImpl {
  public:
    __declspec(align(16)) unsigned char QueryShapeBuffer[256];
    bhkCollisionQueryResultHandle SampleQueries[4][5];
    float SampleHitFractions[4][5];
    BSSpring::SpringState<NiPoint2> AdjustmentSpring;
    CFilter QueryFilter;
    hknpSphereShape *pQueryShape;
    float fSphereRadius;
    enum SAMPLE_STATE { Idle };
    SAMPLE_STATE eSampleState;
    CameraCollisionRigImpl();
};
// src: PC_PDB_2019 0x14082ba50
CameraCollisionRigImpl::CameraCollisionRigImpl() : QueryFilter(0), eSampleState(Idle) {
    fSphereRadius = fCameraCollisionRigSphereRadius.Float();
    pQueryShape = hknpSphereShape::createInPlace(hkVector4f::getZero(), fSphereRadius * fBS2HkScaleSC_CameraCaster,
                                                 QueryShapeBuffer, sizeof(QueryShapeBuffer));
    AdjustmentSpring.Reset();
    CFilter filter;
    QueryFilter.value = (static_cast<unsigned>(Actor_GetCollisionFilter(pPlayer_2, &filter)->group) << 16) | 0x27;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 5; ++j) {
            SampleQueries[i][j].ullData = ~0ull;
            SampleHitFractions[i][j] = -1.0f;
        }
    }
}
}   // namespace ns_CameraCollisionRigImpl_ctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14082bca0  shared/camera/CameraCaster.cpp:476
namespace ns_CameraCollisionRigImpl_dtor {
// src: reasoned name. One 8-byte cell of the grid, built by 0x141dbcde0.
class TESObjectCELL;
struct GridCell {
    TESObjectCELL* value;  // 00
};

void bhkCollisionQuery_CancelQuery(GridCell* cell);  // the cell's constructor

// src: reasoned name. An object with a 4 by 5 grid of cells at +0x100 and a word at +0x208.
class hknpSphereShape;
struct CameraCollisionRigImpl {
    char unk000[0x100];
    GridCell cells[4][5];  // 100
    char unk1A0[0x68];
    hknpSphereShape* pQueryShape;           // 208
};

// src: reasoned name (the grid member's construction, written out). Builds every cell and clears the word at +0x208.
void CameraCollisionRigImpl_dtor(CameraCollisionRigImpl* owner)
{
    GridCell* cell = owner->cells[0];
    for (uint64_t row = 4; row; --row) {
        for (uint64_t column = 5; column; --column) {
            bhkCollisionQuery_CancelQuery(cell);
            ++cell;
        }
    }
    owner->pQueryShape = 0;
}
}   // namespace ns_CameraCollisionRigImpl_dtor

// @f4 0x14082bd00  bshavok/bhkCollisionQuery.h:121
// src: reasoned name. An object with a 16-bit use count in the low half of the word at +8 (the high half at +0xA
// says whether counting is live); virtual slot 3 deletes it.
class HalfCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // 03 (reasoned name)

    union {
        volatile long countWord;  // 08
        struct {
            uint16_t count;       // 08
            uint16_t live;        // 0A
        };
    };
};

// src: reasoned name. An owner holding a counted object at +0x38.
struct HalfCountedHolder38 {
    char unk00[0x38];
    HalfCountedObject* object;  // 38
};

// src: reasoned name (one instance of a template). Drops the holder's use of the object (deleting it with the last
// use) and forgets it.
void bhkCollisionQueryRequest_dtor(HalfCountedHolder38* holder)
{
    HalfCountedObject* object = holder->object;
    if (object && object->live) {
        long old;
        long updated;
        do {
            old = object->countWord;
            updated = (old & 0xffff0000) | ((old - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->countWord, updated, old) != old);
        if ((updated & 0xffff) == 0) {
            object->DeleteThis();
        }
    }
    holder->object = 0;
}

// @f4 0x14082bd70
namespace ns_CameraCollisionRigImpl_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct BSTextureSlot;
void bhkCollisionQuery_CancelQuery(BSTextureSlot* slot);

struct CameraCollisionRigImpl {
    __forceinline void Clear() {
        BSTextureSlot** slot = slots[0];
        for (uint64_t row = 4; row; --row) {
            for (uint64_t column = 5; column; --column) {
                bhkCollisionQuery_CancelQuery(reinterpret_cast<BSTextureSlot*>(slot));
                ++slot;
            }
        }
        pQueryShape = 0;
    }

    uint8_t unk00[0x100];
    BSTextureSlot* slots[4][5];
    uint8_t unk1a0[0x68];
    uint64_t pQueryShape;
};

// Clears the slots and frees the set when requested.
CameraCollisionRigImpl* CameraCollisionRigImpl_scalar_deleting_dtor(CameraCollisionRigImpl* set, uint32_t flags) {
    set->Clear();
    if (flags & 1) {
        GetMemoryManager()->Deallocate(set, false);
    }
    return set;
}
}   // namespace ns_CameraCollisionRigImpl_scalar_deleting_dtor

// @f4 0x14082be20  shared/camera/CameraCaster.cpp:586
namespace ns_CameraCollisionRigImpl_CalculateAdjustment {
struct NiPoint2 {
  float x, y;
};
struct DampedPoint {
  NiPoint2 position;
  NiPoint2 velocity;
  float stiffness;
};
struct CameraCollisionRigImpl {
  unsigned char queryState[0x100];
  unsigned __int64 queries[4][5];
  float fractions[4][5];
  DampedPoint filter;
  unsigned queryStatus[4];
  unsigned eSampleState;
  NiPoint2 CameraCollisionRigImpl_CalculateAdjustment();
};

extern const NiPoint2 NiPoint2_ZERO;
extern float CameraCollisionRigImpl_fRowSpreadRad, CameraCollisionRigImpl_fColSpreadRad, CameraCollisionRigImpl_fStartRowOffsetRad, CameraCollisionRigImpl_fStartColOffsetRad;
extern float fCameraCollisionRigSpring_uValue_str, appTimer_fRealTimeDelta;
extern void CameraCollisionRigImpl_ProcessSamples(CameraCollisionRigImpl *);
extern void BSSpring_SpringState_NiPoint2_Simulate(DampedPoint *, float, const NiPoint2 &);

NiPoint2 CameraCollisionRigImpl::CameraCollisionRigImpl_CalculateAdjustment() {
  CameraCollisionRigImpl_ProcessSamples(this);
  if (eSampleState == 2) {
    NiPoint2 adjustment = NiPoint2_ZERO;
    float count = 0.0f;
    for (unsigned row = 0; row < 4; ++row) {
      for (unsigned column = 0; column < 5; ++column) {
        if (!(fractions[row][column] < 1.0f)) {
          adjustment.x += CameraCollisionRigImpl_fStartColOffsetRad + CameraCollisionRigImpl_fColSpreadRad * column;
          adjustment.y += CameraCollisionRigImpl_fStartRowOffsetRad + CameraCollisionRigImpl_fRowSpreadRad * row;
          count += 1.0f;
        }
      }
    }
    if (count > 0.0f) {
      float scale = 1.0f / count;
      adjustment.x *= scale;
      adjustment.y *= scale;
    }
    filter.stiffness = fCameraCollisionRigSpring_uValue_str;
    BSSpring_SpringState_NiPoint2_Simulate(&filter, appTimer_fRealTimeDelta, adjustment);
    eSampleState = 0;
  }
  return filter.position;
}
}   // namespace ns_CameraCollisionRigImpl_CalculateAdjustment

// @f4 0x14082c280  shared/camera/CameraCaster.cpp:638
#pragma push_macro("g_vectorfConstants")
namespace ns_CameraCollisionRigImpl_ProcessSamples {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpCollisionResult {
  struct BodyInfo {
    unsigned m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned m_shapeKey;
    unsigned m_shapeCollisionFilterInfo;
    unsigned __int64 m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
};
class hknpCollisionQueryCollector {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
  hknpClosestHitCollector() {
        reset();
  }
  void reset() {
    m_hit.m_queryType = 0;
    m_hit.m_hitResult = 0;
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    m_hit.m_position.setZero();
    m_hit.m_normal.setZero();
    m_hit.m_fraction = 3.40282e38f;
    m_hit.m_queryBodyInfo.m_bodyId = 0x7fffffff;
    m_hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    m_hit.m_queryBodyInfo.m_shapeMaterialId = 0xffff;
    m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hit.m_queryBodyInfo.m_shapeUserData = 0;
    m_hit.m_hitBodyInfo.m_bodyId = 0x7fffffff;
    m_hit.m_hitBodyInfo.m_shapeKey = 0xffffffff;
    m_hit.m_hitBodyInfo.m_shapeMaterialId = 0xffff;
    m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hit.m_hitBodyInfo.m_shapeUserData = 0;
    m_hasHit = false;
  }
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
};

struct bhkCollisionQueryResultHandle {
  unsigned __int64 ullData;
};
struct bhkCollisionQueryResult {
  hknpCollisionResult *pCollisionResultA;
  unsigned uiResultSize, eQueryType;
  bhkCollisionQueryResult()
      : pCollisionResultA(0), uiResultSize(0), eQueryType(7) {}
  bool HasHit() const;
  bool FillCollector(hknpClosestHitCollector &arHitCollector) const;
};
class bhkCollisionQueryRequest;
extern int bhkCollisionQuery_GetResults(const bhkCollisionQueryResultHandle &arRequestHandle,
                         bhkCollisionQueryResult &arResults,
                         bhkCollisionQueryRequest *apOriginalRequest);

class hknpSphereShape;
class CameraCollisionRigImpl {
public:
  unsigned char QueryShapeBuffer[256];
  bhkCollisionQueryResultHandle SampleQueries[4][5];
  float SampleHitFractions[4][5];
  char AdjustmentSpring[20];
  unsigned QueryFilter;
  hknpSphereShape* pQueryShape;
  float fSphereRadius;
  unsigned eSampleState;

private:
  void ProcessSamples();
};

// src: PC_PDB_2019 0x14082c280
void CameraCollisionRigImpl::ProcessSamples() {
  bool allValid = true;
  bool pending = false;
  bhkCollisionQueryResult sampleResult;
  for (unsigned i = 0; i < 4; ++i) {
    for (unsigned j = 0; j < 5; ++j) {
      bhkCollisionQueryResultHandle &handle = SampleQueries[i][j];
      if (handle.ullData != ~0ULL) {
        int state = bhkCollisionQuery_GetResults(handle, sampleResult, 0);
        if (state == 1) {
          if (sampleResult.HasHit()) {
            hknpClosestHitCollector closestHit;
            sampleResult.FillCollector(closestHit);
            SampleHitFractions[i][j] = closestHit.m_hit.m_fraction;
          } else {
            SampleHitFractions[i][j] = 1.0f;
          }
          handle.ullData = ~0ULL;
        } else if (state == 2) {
          pending = true;
        } else {
          handle.ullData = ~0ULL;
        }
      }
      allValid = allValid && !(SampleHitFractions[i][j] < 0.0f);
    }
  }
  eSampleState = pending ? 1 : (allValid ? 2 : 0);
}
}   // namespace ns_CameraCollisionRigImpl_ProcessSamples
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14082cc90  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:107
namespace ns_dispatchClosestPointsQuery_CameraCaster {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId(const hknpMaterialId& other) : m_value(other.m_value) {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    float m_shapeConvexRadius;
    hkUint32 m_shapeIsScaled;
    hkUint32 m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[1];
};

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

namespace
{
// src: PC_PDB_2019 0x14082cc90
void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace ns_dispatchClosestPointsQuery_CameraCaster

// @f4 0x14082ce30  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:129
namespace ns_dispatchShapeCastQuery_CameraCaster {
class hknpShape
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual unsigned int GetType();
};

struct Key
{
    uint16_t a;
    uint32_t b;
    uint64_t c;
};

struct Transform
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint32_t d;
};

struct Info
{
    Info(const Key& k, const Transform& t, hknpShape* s) throw()
    {
        key.a = k.a;
        key.b = k.b;
        key.c = k.c;
        transform.a = t.a;
        transform.b = t.b;
        transform.c = t.c;
        transform.d = t.d;
        shape = s;
    }

    Key key;
    Transform transform;
    hknpShape* shape;
};

class hknpCollisionFilter
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual bool Check(int mode, bool flag, const Info* a, const Info* b);
};

struct Body
{
    hknpCollisionFilter* filter;
    Key key;
    uint64_t pad18;
    hknpShape* shape;
};

struct Context
{
    int* typeIndex;
};

typedef bool (*CollideFn)(Context* ctx, Body* a, const Transform* ta,
    hknpShape* shapeB, const Key* keyB, const Transform* tb,
    void* p8, bool p9, void* p10, void* p11);

struct Dispatcher
{
    CollideFn fns[1];
};

void dispatchShapeCastQuery_Workshop(Dispatcher* dispatchTable, Context* queryContext, Body* query,
    const Transform* queryShapeInfo, hknpShape* targetShape, const Key* targetShapeFilterData,
    const Transform* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, void* collector, void* startCollector)
{
    if (query->filter)
    {
        Info infoA(query->key, *queryShapeInfo, query->shape);
        Info infoB(*targetShapeFilterData, *targetShapeInfo, targetShape);
        if (!query->filter->Check(2, !queryAndTargetSwapped, &infoA, &infoB))
            return;
    }
    int typeA = queryContext->typeIndex[(int)query->shape->GetType()];
    dispatchTable->fns[queryContext->typeIndex[(int)targetShape->GetType()] + typeA * 11](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}
}   // namespace ns_dispatchShapeCastQuery_CameraCaster

// @f4 0x14082d090  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:1009
namespace ns_initializeGetClosestPoints_CameraCaster {
// Fills a square table of handler pointers: defaults first, then entries enabled by the type mask.
struct HandlerTable {
    void* entry[11][11];
};

extern char notImplementedClosestPoints_CameraCaster;
extern char hknpClosestPointFuncs_convexVsCompressedMesh_CameraCaster;
extern char hknpClosestPointFuncs_convexVsExternMesh_CameraCaster;
extern char hknpClosestPointFuncs_convexVsStaticCompound_CameraCaster;
extern char hknpClosestPointFuncs_convexVsDynamicCompound_CameraCaster;
extern char hknpClosestPointFuncs_convexVsHeightField_CameraCaster;
extern char hknpClosestPointFuncs_compressedMeshVsCompressedMesh_CameraCaster;
extern char hknpClosestPointFuncs_heightFieldVsCompressedMesh_CameraCaster;
extern char hknpClosestPointFuncs_heightFieldVsHeightfield_CameraCaster;
extern char nopClosestPoints_CameraCaster;
extern char hknpClosestPointFuncs_convexVsConvex_CameraCaster;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_CameraCaster;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_CameraCaster;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_CameraCaster;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_CameraCaster;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_CameraCaster;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_CameraCaster;
extern char hknpClosestPointFuncs_externMeshVsShape_CameraCaster;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_CameraCaster;
extern char hknpClosestPointFuncs_compoundVsShape_CameraCaster;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster;
extern char hknpClosestPointFuncs_compoundVsCompound_CameraCaster;
extern char unwrapMaskedShapeClosestPointsFunc_0_CameraCaster;
extern char unwrapMaskedShapeClosestPointsFunc_1_CameraCaster;
extern char unwrapLodShapeClosestPointsFunc_0_CameraCaster;
extern char unwrapLodShapeClosestPointsFunc_1_CameraCaster;
extern char unwrapScaledConvexShapeClosestPointsFunc_0_CameraCaster;
extern char unwrapScaledConvexShapeClosestPointsFunc_1_CameraCaster;
extern char unwrapMaskedShapeClosestPointsFunc_2_CameraCaster;
extern char unwrapLodShapeClosestPointsFunc_2_CameraCaster;
extern char unwrapScaledConvexShapeClosestPointsFunc_2_CameraCaster;

inline void RegisterEntry(unsigned int mask, HandlerTable* table, int a, int b, void* fn)
{
    int bits = (1 << a) | (1 << b);
    if ((mask & bits) == bits) {
        table->entry[a][b] = fn;
    }
}

void initializeGetClosestPoints_CameraCaster(unsigned int shapeMask, HandlerTable* dispatchTable)
{
    for (int row = 0; row < 11; ++row) {
        for (int column = 0; column < 11; ++column) {
            RegisterEntry(0xFFFFFFFFu, dispatchTable, row, column, &notImplementedClosestPoints_CameraCaster);
        }
        dispatchTable->entry[row][0] = &nopClosestPoints_CameraCaster;
        dispatchTable->entry[0][row] = &nopClosestPoints_CameraCaster;
    }
    RegisterEntry(shapeMask, dispatchTable, 1, 1, &hknpClosestPointFuncs_convexVsConvex_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 1, 2, &hknpClosestPointFuncs_convexVsCompressedMesh_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 2, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 1, 3, &hknpClosestPointFuncs_convexVsExternMesh_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 3, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 1, 4, &hknpClosestPointFuncs_convexVsStaticCompound_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 4, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 1, 5, &hknpClosestPointFuncs_convexVsDynamicCompound_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 5, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 1, 6, &hknpClosestPointFuncs_convexVsHeightField_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 6, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 2, 2, &hknpClosestPointFuncs_compressedMeshVsCompressedMesh_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 6, 2, &hknpClosestPointFuncs_heightFieldVsCompressedMesh_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 2, 6, &hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 6, 6, &hknpClosestPointFuncs_heightFieldVsHeightfield_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 3, 3, &hknpClosestPointFuncs_externMeshVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 3, 2, &hknpClosestPointFuncs_externMeshVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 2, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 3, 6, &hknpClosestPointFuncs_externMeshVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 6, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 4, 2, &hknpClosestPointFuncs_compoundVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 2, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 4, 3, &hknpClosestPointFuncs_compoundVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 3, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 4, 6, &hknpClosestPointFuncs_compoundVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 6, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 4, 4, &hknpClosestPointFuncs_compoundVsCompound_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 4, 5, &hknpClosestPointFuncs_compoundVsCompound_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 5, 2, &hknpClosestPointFuncs_compoundVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 2, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 5, 3, &hknpClosestPointFuncs_compoundVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 3, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 5, 4, &hknpClosestPointFuncs_compoundVsCompound_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 5, 5, &hknpClosestPointFuncs_compoundVsCompound_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 5, 6, &hknpClosestPointFuncs_compoundVsShape_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 6, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster);
    for (int index = 0; index < 11; ++index) {
        RegisterEntry(shapeMask, dispatchTable, 8, index, &unwrapMaskedShapeClosestPointsFunc_0_CameraCaster);
        RegisterEntry(shapeMask, dispatchTable, index, 8, &unwrapMaskedShapeClosestPointsFunc_1_CameraCaster);
        RegisterEntry(shapeMask, dispatchTable, 7, index, &unwrapLodShapeClosestPointsFunc_0_CameraCaster);
        RegisterEntry(shapeMask, dispatchTable, index, 7, &unwrapLodShapeClosestPointsFunc_1_CameraCaster);
        RegisterEntry(shapeMask, dispatchTable, 9, index, &unwrapScaledConvexShapeClosestPointsFunc_0_CameraCaster);
        RegisterEntry(shapeMask, dispatchTable, index, 9, &unwrapScaledConvexShapeClosestPointsFunc_1_CameraCaster);
    }
    RegisterEntry(shapeMask, dispatchTable, 8, 8, &unwrapMaskedShapeClosestPointsFunc_2_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 7, 7, &unwrapLodShapeClosestPointsFunc_2_CameraCaster);
    RegisterEntry(shapeMask, dispatchTable, 9, 9, &unwrapScaledConvexShapeClosestPointsFunc_2_CameraCaster);
}
}   // namespace ns_initializeGetClosestPoints_CameraCaster

// @f4 0x14082d460  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:1090
namespace ns_initializeShapeCast_CameraCaster {
extern "C" {
void notImplementedShapeCast_CameraCaster();
void nopShapeCast_CameraCaster();
void hknpCastShapeFuncs_castShapeConvex_CameraCaster();
void hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_CameraCaster();
void hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_CameraCaster();
void hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_CameraCaster();
void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_CameraCaster();
void hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_CameraCaster();
void hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_CameraCaster();
void hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_CameraCaster();
void hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_CameraCaster();
void hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_CameraCaster();
void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_CameraCaster();
void unwrapMaskedShapeShapeCastFunc_0_CameraCaster();
void unwrapMaskedShapeShapeCastFunc_1_CameraCaster();
void unwrapLodShapeShapeCastFunc_0_CameraCaster();
void unwrapLodShapeShapeCastFunc_1_CameraCaster();
void unwrapScaledConvexShapeShapeCastFunc_0_CameraCaster();
void unwrapScaledConvexShapeShapeCastFunc_1_CameraCaster();
void unwrapMaskedShapeShapeCastFunc_2_CameraCaster();
void unwrapLodShapeShapeCastFunc_2_CameraCaster();
void unwrapScaledConvexShapeShapeCastFunc_2_CameraCaster();
}

typedef void (*DispatchFn)();

struct DispatchTable {
    DispatchFn entries[11][11];

    inline void set(int mask, int a, int b, DispatchFn fn) {
        int req = (1 << a) | (1 << b);
        if ((mask & req) == req) {
            entries[a][b] = fn;
        }
    }

    inline void setSymmetric(int mask, int a, int b, DispatchFn fnAB, DispatchFn fnBA) {
        set(mask, a, b, fnAB);
        set(mask, b, a, fnBA);
    }
};

static __forceinline void SetCastBlock(int shapeMask, DispatchTable& table, int col, DispatchFn fnPair1, DispatchFn fnCol) {
    int bit = 1 << col;
    if (shapeMask & bit) {
        for (int i = 0; i < 10; ++i) {
            if (i == 1) {
                table.set(shapeMask, col, 1, fnPair1);
            }
            table.set(shapeMask, i, col, fnCol);
        }
    }
}

// Initializes the 11x11 Havok shape-cast dispatch table from the enabled shape type bitmask.
// src: reasoned name
void InitializeCastShapeFunctions(int shapeMask, DispatchTable& dispatchTable) {
    for (int i = 0; i < 11; ++i) {
        for (int j = 0; j < 11; ++j) {
            dispatchTable.set(-1, i, j, notImplementedShapeCast_CameraCaster);
        }
        dispatchTable.set(-1, i, 0, nopShapeCast_CameraCaster);
        dispatchTable.set(-1, 0, i, nopShapeCast_CameraCaster);
    }
    dispatchTable.set(shapeMask, 1, 1, hknpCastShapeFuncs_castShapeConvex_CameraCaster);

    SetCastBlock(shapeMask, dispatchTable, 6, hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_CameraCaster, hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_CameraCaster);
    SetCastBlock(shapeMask, dispatchTable, 2, hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_CameraCaster, hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_CameraCaster);
    SetCastBlock(shapeMask, dispatchTable, 3, hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_CameraCaster, hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_CameraCaster);
    SetCastBlock(shapeMask, dispatchTable, 4, hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_CameraCaster, hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_CameraCaster);
    SetCastBlock(shapeMask, dispatchTable, 5, hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_CameraCaster, hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_CameraCaster);

    for (int i = 0; i < 11; ++i) {
        dispatchTable.setSymmetric(shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_0_CameraCaster, unwrapMaskedShapeShapeCastFunc_1_CameraCaster);
        dispatchTable.setSymmetric(shapeMask, 7, i, unwrapLodShapeShapeCastFunc_0_CameraCaster, unwrapLodShapeShapeCastFunc_1_CameraCaster);
        dispatchTable.setSymmetric(shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_0_CameraCaster, unwrapScaledConvexShapeShapeCastFunc_1_CameraCaster);
    }
    dispatchTable.set(shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_2_CameraCaster);
    dispatchTable.set(shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_2_CameraCaster);
    dispatchTable.set(shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_2_CameraCaster);
}
}   // namespace ns_initializeShapeCast_CameraCaster

// @f4 0x14082d780  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:955
namespace ns_initializeUnwrapClosestPointsFunctions_CameraCaster {
class hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*);

void unwrapMaskedShapeClosestPointsFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ClosestPointsFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the closest-points dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x14082d780
void _initializeUnwrapClosestPointsFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeClosestPointsFunc_0_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeClosestPointsFunc_1_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeClosestPointsFunc_0_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeClosestPointsFunc_1_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeClosestPointsFunc_0_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeClosestPointsFunc_1_CameraCaster);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeClosestPointsFunc_2_CameraCaster);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeClosestPointsFunc_2_CameraCaster);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeClosestPointsFunc_2_CameraCaster);
}
}
}   // namespace ns_initializeUnwrapClosestPointsFunctions_CameraCaster

// @f4 0x14082d8b0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:983
namespace ns_initializeUnwrapShapeCastFunctions_CameraCaster {
class hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void unwrapMaskedShapeShapeCastFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x14082d8b0
void _initializeUnwrapShapeCastFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_0_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeShapeCastFunc_1_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeShapeCastFunc_0_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeShapeCastFunc_1_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_0_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeShapeCastFunc_1_CameraCaster);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_2_CameraCaster);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_2_CameraCaster);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_2_CameraCaster);
}
}
}   // namespace ns_initializeUnwrapShapeCastFunctions_CameraCaster

// @f4 0x142a6cbd0  shared/camera/CameraCaster.cpp:699
namespace ns_init_CameraCollisionRigImpl_fColSpreadRad {
extern float DEG_1_CameraCaster;
extern float CameraCollisionRigImpl_fColSpreadRad;

// Derives one global setting from another at startup.
void init_CameraCollisionRigImpl_fColSpreadRad()
{
    CameraCollisionRigImpl_fColSpreadRad = DEG_1_CameraCaster * 24.0f;
}
}   // namespace ns_init_CameraCollisionRigImpl_fColSpreadRad

// @f4 0x142a6cbf0  shared/camera/CameraCaster.cpp:698
namespace ns_init_CameraCollisionRigImpl_fRowSpreadRad {
extern float DEG_1_CameraCaster;
extern float CameraCollisionRigImpl_fRowSpreadRad;

// Derives one global setting from another at startup.
void init_CameraCollisionRigImpl_fRowSpreadRad()
{
    CameraCollisionRigImpl_fRowSpreadRad = DEG_1_CameraCaster * 15.0f;
}
}   // namespace ns_init_CameraCollisionRigImpl_fRowSpreadRad

// @f4 0x142a6cc10  shared/camera/CameraCaster.cpp:701
namespace ns_init_CameraCollisionRigImpl_fStartColOffsetRad {
extern float CameraCollisionRigImpl_fColSpreadRad;
extern float CameraCollisionRigImpl_fStartColOffsetRad;

float init_CameraCollisionRigImpl_fStartColOffsetRad()
{
    CameraCollisionRigImpl_fStartColOffsetRad = CameraCollisionRigImpl_fColSpreadRad * 4.0f * -0.5f;
    return CameraCollisionRigImpl_fColSpreadRad * 4.0f * -0.5f;
}
}   // namespace ns_init_CameraCollisionRigImpl_fStartColOffsetRad

// @f4 0x142a6cc40  shared/camera/CameraCaster.cpp:700
extern float CameraCollisionRigImpl_fRowSpreadRad;
extern float CameraCollisionRigImpl_fStartRowOffsetRad;

float init_CameraCollisionRigImpl_fStartRowOffsetRad()
{
    CameraCollisionRigImpl_fStartRowOffsetRad = CameraCollisionRigImpl_fRowSpreadRad * 3.0f * -0.5f;
    return CameraCollisionRigImpl_fRowSpreadRad * 3.0f * -0.5f;
}

// @f4 0x142a6cc70  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CameraCaster {
extern float DEG_1_CameraCaster;
extern float DEG_15_CameraCaster;

// Derives one global setting from another at startup.
void init_DEG_15_CameraCaster()
{
    DEG_15_CameraCaster = DEG_1_CameraCaster * 15.0f;
}
}   // namespace ns_init_DEG_15_CameraCaster

// @f4 0x142a6cc90  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CameraCaster {
extern float DEG_TO_RAD_CameraCaster;
extern float DEG_1_CameraCaster;

void init_DEG_1_CameraCaster()
{
    DEG_1_CameraCaster = DEG_TO_RAD_CameraCaster;
}
}   // namespace ns_init_DEG_1_CameraCaster

// @f4 0x142a6ccb0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CameraCaster[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CameraCaster()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CameraCaster, 0);
}

// @f4 0x142a6cda0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_CameraCaster; // game units per metre (69.99125)
extern float fBS2HkScaleSC_CameraCaster; // metres per game unit

// Start-up initialiser: stores the inverse of the units-per-metre scale.
void init_bhkConvert_fBS2HkScaleSC_CameraCaster()
{
    fBS2HkScaleSC_CameraCaster = 1.0f / fHk2BSScaleSC_CameraCaster;
}

// @f4 0x142a6cf80  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CameraCaster {
extern float DEG_15_CameraCaster;
extern float fMaxAngleToConsiderForwardC_CameraCaster;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CameraCaster()
{
    fMaxAngleToConsiderForwardC_CameraCaster = DEG_15_CameraCaster;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CameraCaster

// @f4 0x142a6cfa0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CameraCaster {
extern float DEG_15_CameraCaster;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CameraCaster;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CameraCaster()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CameraCaster = DEG_15_CameraCaster;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CameraCaster

// @f4 0x142a6cfc0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CameraCaster {
extern float DEG_1_CameraCaster;
extern float fSmallAngleS_CameraCaster;

void init_Movement_Constants_fSmallAngleS_CameraCaster()
{
    fSmallAngleS_CameraCaster = DEG_1_CameraCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CameraCaster

// @f4 0x142a6cfe0  bspathfinding/MovementDefines.h:208
extern float DEG_1_CameraCaster;
extern float fSmallAngleSpeedS_CameraCaster;

void init_Movement_Constants_fSmallAngleSpeedS_CameraCaster()
{
    fSmallAngleSpeedS_CameraCaster = DEG_1_CameraCaster;
}

// @f4 0x142a6d000  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CameraCaster {
extern float fBS2HkScaleSC_CameraCaster;
extern float vBS2HkScaleSC_CameraCaster;
extern float vBS2HkScaleSC_m128_f32_1_CameraCaster;
extern float vBS2HkScaleSC_m128_f32_2_CameraCaster;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_CameraCaster()
{
    vBS2HkScaleSC_CameraCaster = fBS2HkScaleSC_CameraCaster;
    vBS2HkScaleSC_m128_f32_1_CameraCaster = fBS2HkScaleSC_CameraCaster;
    vBS2HkScaleSC_m128_f32_2_CameraCaster = fBS2HkScaleSC_CameraCaster;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CameraCaster

// @f4 0x142a6d030  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CameraCaster {
extern float fHk2BSScaleSC_CameraCaster;
extern float vHk2BSScaleSC_CameraCaster;
extern float vHk2BSScaleSC_m128_f32_1_CameraCaster;
extern float vHk2BSScaleSC_m128_f32_2_CameraCaster;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_CameraCaster()
{
    vHk2BSScaleSC_CameraCaster = fHk2BSScaleSC_CameraCaster;
    vHk2BSScaleSC_m128_f32_1_CameraCaster = fHk2BSScaleSC_CameraCaster;
    vHk2BSScaleSC_m128_f32_2_CameraCaster = fHk2BSScaleSC_CameraCaster;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CameraCaster

// @f4 0x142bc2bc0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
