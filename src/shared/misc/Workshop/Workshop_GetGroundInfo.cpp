#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Workshop
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <DirectXMath.h>
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "hkAabb16.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "Workshop_PlacementItemData.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/TESObjectCELL.h"

class hknpShape;

// src: PC_PDB_2019 fHk2BSScaleSC, file-local constant (one copy per source file)
static const float fHk2BSScaleSC_Workshop = 69.99124908447266f;
extern const float fBS2HkScaleSC_Workshop;   // fBS2HkScaleSC
extern const __m128 vBS2HkScaleSC_Workshop;  // vBS2HkScaleSC
extern float Workshop_fWorkshopThinItemCeilingCheckHeight_uValue_str;   // fWorkshopThinItemCeilingCheckHeight
extern float Workshop_fWorkshopSupportedItemRayCastStart_uValue_str;   // support ray start offset
extern float Workshop_fWorkshopSupportedItemRayCastLength_uValue_str;   // support ray length
extern float Workshop_fWorkshopSupportedItemBoundsMult_uValue_str;   // support ray footprint scale
extern const unsigned hknpBSCustomCollisionFilter_QueryFilterValueSC;
extern unsigned char Workshop_WorkshopPenetrationMaterialTypes[];
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;


typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

struct hknpMotionIdDiscriminant;
struct hknpBroadPhaseIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
struct hknpBodyQualityIdDiscriminant;

// Copied by its implicit memberwise copy constructor (non-trivial: the transform's vectors have their own).
class hknpBody {
public:
    hkTransformf m_transform;                                                  // 0x00
    unsigned int m_flags;                                                      // 0x40
    unsigned int m_collisionFilterInfo;                                        // 0x44
    const hknpShape* m_shape;                                                  // 0x48
    hkAabb16 m_aabb;                                                           // 0x50
    hknpBodyId m_id;                                                           // 0x60
    hknpBodyId m_nextAttachedBodyId;                                           // 0x64
    hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> m_motionId;      // 0x68
    hkHandle<hkUint32, 0x7fffffff, hknpBroadPhaseIdDiscriminant> m_broadPhaseId;  // 0x6c
    hknpMaterialId m_materialId;                                               // 0x70
    hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant> m_qualityId;       // 0x72
    hkUint8 m_timAngle;                                                        // 0x73
    hkUint16 m_maxTimDistance;                                                 // 0x74
    hkUint16 m_maxContactDistance;                                             // 0x76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;                       // 0x78
    hkHalf m_radiusOfComMotionSphere;                                          // 0x7c
    hkUint8 m_spuFlags;                                                        // 0x7e
    hkUint8 m_padding;                                                         // 0x7f
    hkUint64 m_motionToBodyRotation;                                           // 0x80
    hkUint64 m_userData;                                                       // 0x88
};

class hknpShape : public hkReferencedObject {
public:
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb(const hkTransformf& arTransform, hkAabb& arAabbOut) const;
};


class hknpBSWorld;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
class hknpCollisionQueryCollector;

void hknpBSWorld_markForRead(hknpBSWorld* apWorld);  // hknpBSWorld::markForRead
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);  // hknpBSWorld::unmarkForRead
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);  // hknpBSWorld::unmarkForWrite
void hknpWorld_castRay(const hknpBSWorld* apWorld, const hknpRayCastQuery& arQuery, hknpCollisionQueryCollector* apCollector);
void hknpWorld_castShape(const hknpBSWorld* apWorld, const hknpShapeCastQuery& arQuery, const hkRotationf& arOrientation,
                   hknpCollisionQueryCollector* apCollector, hknpCollisionQueryCollector* apStartCollector);

class hknpBSWorld {
public:
    // Q14: the world's unchecked body accessor (index into the body buffer); the read-access check is made by the caller
    const hknpBody& getBodyUnchecked(hknpBodyId aId) const { return m_bodies[(int)aId.value()]; }

    unsigned char pad_000[0x20];
    hknpBody* m_bodies;  // 0x20
    unsigned char pad_028[0x668];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// Q14: stand-in for the scoped read mark on the physics world (type and member names are our own words); holds read
// access for the length of a query
class BSPhysicsReadLock {
public:
    BSPhysicsReadLock(hknpBSWorld* apWorld) : pWorld(apWorld), iMode(0)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (pWorld)
                hknpBSWorld_markForRead(pWorld);
        } else {
            pWorld = nullptr;
            iMode = 2;
        }
    }
    ~BSPhysicsReadLock()
    {
        if (pWorld) {
            if (iMode == 0)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    int iMode;
};

class bhkWorld {
public:
    unsigned char pad_000[0x60];
    hknpBSWorld* spWorldNP;  // 0x60
};

bhkWorld* TESObjectCELL_GetbhkWorld(TESObjectCELL* apCell);                              // TESObjectCELL::GetbhkWorld
TESObjectREFR* TESHavokUtilities_FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);  // TESHavokUtilities::FindBodyIdRef
unsigned int bhkUtilFunctions_GetMaterialForShape(const hknpShape* apShape, unsigned int aShapeKey);   // bhkUtilFunctions::GetMaterialForShape
bool Workshop_IsMatchingMaterial(unsigned int aMaterial, unsigned char* apMaterialList);       // Workshop::IsMatchingMaterial


struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;

    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};

class hknpBSCustomCollisionFilter {
public:
    hknpBSCustomCollisionFilter()
        : m_memSizeAndRefCount(0xffff0001), m_type(4), CollideAgainstLayers(0x2002201e), IgnoreNoCollisionFlag(false)
    {
        uiFilter = 0x60000;
    }
    virtual bool isCollisionEnabled(int aQueryType, hknpBodyId aBodyIdA, hknpBodyId aBodyIdB) const;

    unsigned int m_memSizeAndRefCount;
    unsigned int m_reserved;
    unsigned char m_type;
    unsigned __int64 CollideAgainstLayers;
    unsigned int uiFilter;
    bool IgnoreNoCollisionFlag;
};

struct hknpCollisionQuery {
    hknpCollisionQuery()
    {
        m_filter = nullptr;
        m_levelOfDetail = 0;
    }

    const hknpBSCustomCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

// src: PC_PDB_2019 0x140027280 (parameters, the restrict ray pointer and the local invDirection); body proven against
// that kept copy; HK_FORCE_INLINE in the SDK
__forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction,
                                        hkcdRay* __restrict ray)
{
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.zeroIfTrue(dir.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    invDirection.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray->m_direction = dir;
    ray->m_invDirection = invDirection;
}

// Q14: hkcdRay::setOriginDirection and hkcdRay::setEndPoints are inline members in the SDK (HK_FORCE_INLINE); the
// shared hkcdRay.h is data only, so they are written as free helpers whose first parameter stands for the members'
// this pointer
// proven body, kept copy 0x14042fcf0
__forceinline void hkcdRay_setOriginDirection(hkcdRay* ray, hkVector4fParameter origin, hkVector4fParameter direction,
                                              hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, ray);
    ray->m_origin = origin;
}

// proven body, kept copy 0x140027460
__forceinline void hkcdRay_setEndPoints(hkcdRay* ray, hkVector4fParameter start, hkVector4fParameter end,
                                        hkSimdFloat32Parameter fraction)
{
    hkVector4f dir;
    dir.setSub(end, start);
    hkcdRay_setOriginDirection(ray, start, dir, fraction);
}

// Q14: hkcdRay::getEndPoint (no kept copy): the SDK's end point, origin plus direction times the fraction in w
__forceinline void hkcdRay_getEndPoint(const hkcdRay* ray, hkVector4f& vEndPoint)
{
    vEndPoint.setAddMul(ray->m_origin, ray->m_direction, ray->m_direction.getComponent<3>());
}

// Q14: hand-shaped inline copies. The four rays of this function run the same SDK code (setEndPoints above, with
// hkVector4f::setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX> inside). The operand order of the commutative compares and
// multiplies differs from ray to ray in the game, so three of them use a written-out copy with other temporaries or
// fewer inline levels. The calculation is the same in all of them; the shape-cast query uses the SDK form.
__forceinline void SetReciprocalMaxVec(__m128& self, hkVector4fParameter a)
{
    const __m128 equalsZero = _mm_cmpeq_ps(a.m_quad, _mm_setzero_ps());
    hkVector4f aNonZero = a;
    hkVector4f rb;
    rb.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(aNonZero);
    hkVector4f rbr;
    rbr.setMul(aNonZero, rb);
    hkVector4f d;
    d.setSub(*(const hkVector4f*)hkMath::hkSse_floatTwo, rbr);
    hkVector4f ev;
    ev.setMul(rb, d);
    const __m128 e = ev.m_quad;
    __m128 huge = _mm_set_ps1(3.40282e+38f);
    const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_quad),31),31);
    huge = _mm_xor_ps(huge, _mm_castsi128_ps(mask));
    self = _mm_or_ps(_mm_and_ps(equalsZero, huge), _mm_andnot_ps(equalsZero, e));
}

__forceinline void SetReciprocalMaxQuad(__m128& self, hkVector4fParameter a)
{
    const __m128 equalsZero = _mm_cmpeq_ps(a.m_quad, _mm_setzero_ps());
    const __m128 rb = _mm_rcp_ps(a.m_quad);
    const __m128 rbr = _mm_mul_ps(a.m_quad, rb);
    const __m128 d = _mm_sub_ps(*(const __m128*)hkMath::hkSse_floatTwo, rbr);
    const __m128 e = _mm_mul_ps(rb, d);
    __m128 huge = _mm_set_ps1(3.40282e+38f);
    const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_quad), 31), 31);
    huge = _mm_xor_ps(huge, _mm_castsi128_ps(mask));
    self = _mm_or_ps(_mm_and_ps(equalsZero, huge), _mm_andnot_ps(equalsZero, e));
}

__forceinline void hkcdRay_setDirectionQuad(hkVector4fParameter direction, hkSimdFloat32Parameter fraction,
                                         hkcdRay* __restrict ray)
{
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.zeroIfTrue(dir.equalZero());
    hkVector4f invDirection;
    SetReciprocalMaxQuad(invDirection.m_quad, dir);
    invDirection.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray->m_direction = dir;
    ray->m_invDirection = invDirection;
}

__forceinline void hkcdRay_setOriginDirectionQuad(hkcdRay* ray, hkVector4fParameter origin,
                                                  hkVector4fParameter direction,
                                              hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirectionQuad(direction, fraction, ray);
    ray->m_origin = origin;
}

__forceinline void hkcdRay_setEndPointsQuad(hkcdRay* ray, hkVector4fParameter start, hkVector4fParameter end,
                                         hkSimdFloat32Parameter fraction)
{
    hkVector4f dir;
    dir.setSub(end, start);
    hkcdRay_setOriginDirectionQuad(ray, start, dir, fraction);
}

__forceinline void hkcdRay_setEndPointsFlatVec(hkcdRay* __restrict ray, hkVector4fParameter start,
                                               hkVector4fParameter end,
                                         hkSimdFloat32Parameter fraction)
{
    hkVector4f dir;
    dir.setSub(end, start);
    dir.setXYZ_W(dir, fraction);
    dir.zeroIfTrue(dir.equalZero());
    hkVector4f invDirection;
    SetReciprocalMaxVec(invDirection.m_quad, dir);
    invDirection.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray->m_direction = dir;
    ray->m_invDirection = invDirection;
    ray->m_origin = start;
}

__forceinline void hkcdRay_setEndPointsFlatQuad(hkcdRay* __restrict ray, hkVector4fParameter start,
                                                hkVector4fParameter end,
                                         hkSimdFloat32Parameter fraction)
{
    hkVector4f dir;
    dir.setSub(end, start);
    dir.setXYZ_W(dir, fraction);
    dir.zeroIfTrue(dir.equalZero());
    hkVector4f invDirection;
    SetReciprocalMaxQuad(invDirection.m_quad, dir);
    invDirection.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray->m_direction = dir;
    ray->m_invDirection = invDirection;
    ray->m_origin = start;
}

struct hknpRayCastQuery : hknpCollisionQuery {
    // proven body, kept copy 0x14001fa50; the queries below are default-constructed and then given their end
    // points: the (start, end) constructor's own kept copy 0x140237980 sets m_flags after the ray, which does not
    // give this function's code
    hknpRayCastQuery()
    {
        m_flags = 0;
    }

    hkcdRay m_ray;
    unsigned int m_flags;
};

struct hknpShapeCastQuery : hknpCollisionQuery {
    // proven body, kept copy 0x140065000
    hknpShapeCastQuery(const hknpShape* shape, hkVector4fParameter start, hkVector4fParameter end)
        : m_shape(shape), m_accuracy(0.001f)
    {
        m_body = nullptr;
        m_startTolerance = 0.0f;
        m_hitTolerance = 0.0f;
        hkcdRay_setEndPoints(&m_ray, start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }

    const hknpShape* m_shape;
    hkcdRay m_ray;
    float m_accuracy;
    float m_startTolerance;
    float m_hitTolerance;
    const hknpBody* m_body;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        unsigned int m_shapeKey;
        unsigned int m_shapeCollisionFilterInfo;
        unsigned __int64 m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    unsigned int m_hitResult;
};

class hknpCollisionQueryCollector {
public:
    virtual void reset() { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); }
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const { return m_hasHit; }
    virtual int getNumHits() const { return m_hasHit ? 1 : 0; }
    virtual const hknpCollisionResult* getHits() const { return &m_hit; }
    hknpCollisionResult m_hit;
    hkBool m_hasHit;
};

namespace Workshop {

class hknpWorkshopCastCollector : public hknpClosestHitCollector {
public:
    hknpWorkshopCastCollector(const hknpBSWorld& arWorld, bool abCheckHitReference, const TESObjectREFR* apIgnoreRef,
                              bool abAllStaticsStackable, bool abIgnoreFrustumCheck);

    // Q14: the collector's inline reset, written from the stores the game makes
    virtual void reset()
    {
        pSettledRef = nullptr;
        m_hit.m_queryType = 0;
        m_hit.m_hitResult = 0;
        m_hit.m_fraction = 3.40282e+38f;
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hit.m_position.setZero();
        m_hit.m_normal.setZero();
        m_hit.m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hit.m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
        m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hit.m_queryBodyInfo.m_shapeUserData = 0;
        m_hit.m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hit.m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hit.m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
        m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hit.m_hitBodyInfo.m_shapeUserData = 0;
        m_hasHit = false;
    }

    const hknpBSWorld* pPhysicsWorld;
    const TESObjectREFR* pIgnoreRef;
    TESObjectREFR* pSettledRef;
    hknpBodyId SettledCombinedObjectBody;
    bool bCheckHitReference;
    bool AllStaticsStackable;
    bool IgnoreFrustumCheck;
};

struct GroundInfo {
    void Clear() {
        GroundHeight = -FLT_MAX;
        GroundHeightAtCenter = -FLT_MAX;
        DepthSunk = -FLT_MAX;
        SinkValid = true;
        IsGround = false;
        Unsupported = false;
        Intersects = false;
        pSettledRef = nullptr;
        BoundHeight = 0.0f;
        BoundMaxZ = 0.0f;
        SettledBody = hknpBodyId::invalid();
        pCeilingRef = nullptr;
        CeilingHeight = -FLT_MAX;
        CeilingBody = hknpBodyId::invalid();
    }
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> SupportingRefsA;
    NiPoint3 ForwardClampPosWS;
    TESObjectREFR* pSettledRef;
    TESObjectREFR* pCeilingRef;
    float GroundHeight;
    float GroundHeightAtCenter;
    float CeilingHeight;
    float DepthSunk;
    float BoundHeight;
    float BoundMaxZ;
    hknpBodyId SettledBody;
    hknpBodyId CeilingBody;
    bool SinkValid;
    bool IsGround;
    bool Unsupported;
    bool Intersects;
};


void GetGroundInfo(GroundInfo& arInfo, const PlacementItemData& arItemData, TESObjectREFR* apRefr,
                   const NiTransform& arOriginTransform, const TESObjectREFR* apIgnoreRef, bool aRelativeToReference);

}  // namespace Workshop

// Checks the triangle of three local points against the world around the placed reference.
struct GroundInfoIntersectionCheck {
    const hknpBSWorld** pphysicsWorld;
    TESObjectREFR** apRefr;
    bhkWorld** pw;
    hkTransformf* intersectQueryTransfHK;
};
bool Workshop_lambda_e30d1162_operator_call(const GroundInfoIntersectionCheck* apCheck, const NiPoint3& arA,
                   const NiPoint3& arB, const NiPoint3& arC);
unsigned int AddUnique_TESObjectREFR_BSTArrayHeapAllocator(BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>& arArray, TESObjectREFR* const& arItem);

struct REFRVtbl {
    void* vfunc_000_458[0x460 / 8];
    void* (*Get3D)(const TESObjectREFR* apRefr);
    void* vfunc_468_490[6];
    NiPoint3* (*GetBoundMin)(const TESObjectREFR* apRefr, NiPoint3* apResult);
    NiPoint3* (*GetBoundMax)(const TESObjectREFR* apRefr, NiPoint3* apResult);
};

// Q14: access to the reference's virtual table (the shared header declares no virtuals)
static inline const REFRVtbl* GetREFRVtbl(const TESObjectREFR* apRefr)
{
    return *reinterpret_cast<REFRVtbl* const*>(apRefr);
}
// Q14: TESObjectREFR::GetBoundMin / GetBoundMax, virtuals returning the bound corner by value
static inline NiPoint3 GetBoundMin(const TESObjectREFR* apRefr)
{
    NiPoint3 kresult;
    GetREFRVtbl(apRefr)->GetBoundMin(apRefr, &kresult);
    return kresult;
}
static inline NiPoint3 GetBoundMax(const TESObjectREFR* apRefr)
{
    NiPoint3 kresult;
    GetREFRVtbl(apRefr)->GetBoundMax(apRefr, &kresult);
    return kresult;
}
class PlayerCharacter {
public:
    unsigned char pad_000[0xd0];
    NiPoint3 location;  // 0xd0
    uint32_t unk0dc;
    unsigned char pad_0e0[0xab0];
    float fEyeHeight;

    // Q14: the eye position (location raised by the eye height), our own accessor
    NiPoint3 GetEyeLocation() const { return NiPoint3(location.x, location.y, fEyeHeight + location.z); }
};
extern PlayerCharacter* pPlayer_2;  // the player

// Q14: game transform to Havok transform (rotation rows masked to three lanes, translation scaled to Havok units,
// w set to one)
static inline void ConvertTransform(const NiTransform& arTransform, hkTransformf& arOut)
{
    __m128 row0 = *reinterpret_cast<const __m128*>(&arTransform.m_Rotate.m_pEntry[0]);
    __m128 row1 = *reinterpret_cast<const __m128*>(&arTransform.m_Rotate.m_pEntry[1]);
    __m128 row2 = *reinterpret_cast<const __m128*>(&arTransform.m_Rotate.m_pEntry[2]);
    hkVector4f column0;
    hkVector4f column1;
    hkVector4f column2;
    column0.m_quad = DirectX::XMVectorAndInt(row0, DirectX::g_XMMask3.v);
    column1.m_quad = DirectX::XMVectorAndInt(row1, DirectX::g_XMMask3.v);
    column2.m_quad = DirectX::XMVectorAndInt(row2, DirectX::g_XMMask3.v);
    arOut.getRotation().setCols(column0, column1, column2);
    hkVector4f position;
    position.load<4, HK_IO_SIMD_ALIGNED>(&arTransform.m_Translate.x);
    __m128 scaledTranslation = _mm_mul_ps(position.m_quad, vBS2HkScaleSC_Workshop);
    __m128i translation = _mm_or_si128(_mm_castps_si128(scaledTranslation), _mm_castps_si128(DirectX::g_XMIdentityR3.v));
    _mm_store_si128(reinterpret_cast<__m128i*>(&arOut.getTranslation().m_quad), translation);
}


// Q14: game point to Havok vector (scaled, w zero)
static inline hkVector4f NiPoint3ToHkVector(NiPoint3 aPoint, float afScale)
{
    NiPoint3 kscaled = aPoint * afScale;
    hkVector4f kresult;
    kresult.m_quad.m128_f32[0] = kscaled.x;
    kresult.m_quad.m128_f32[1] = kscaled.y;
    kresult.m_quad.m128_f32[2] = kscaled.z;
    kresult.m_quad.m128_u32[3] = 0;
    return kresult;
}
// Q14: the engine assigns a transform row by row (four aligned 16-byte moves); the shared header has no such member.
static inline void AssignTransform(NiTransform& arDest, const NiTransform& arSource)
{
    _mm_store_ps(&arDest.m_Translate.x, _mm_load_ps(&arSource.m_Translate.x));
    _mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(arSource.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(arSource.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(arSource.m_Rotate.m_pEntry[2].m_pt));
}

// Q14: whether a sunk depth was measured and lies within the item's sink depth (our own helper name)
inline bool IsDepthSunkValid(const Workshop::GroundInfo& arInfo, const Workshop::PlacementItemData& arItemData)
{
    return arItemData.SinkDepth > 0.0f && arInfo.DepthSunk > -FLT_MAX && arInfo.DepthSunk <= arItemData.SinkDepth;
}

// src: PC_PDB_2019 0x1402058d0
void Workshop::GetGroundInfo(GroundInfo& arInfo, const PlacementItemData& arItemData, TESObjectREFR* apRefr,
                             const NiTransform& arOriginTransform, const TESObjectREFR* apIgnoreRef,
                             bool aRelativeToReference)
{
    arInfo.Clear();

    bhkWorld* pw;
    TESObjectCELL* pParentCell = apRefr->pParentCell;
    if (pParentCell)
        pw = TESObjectCELL_GetbhkWorld(pParentCell);
    else
        pw = nullptr;
    const hknpBSWorld* pphysicsWorld = pw ? pw->spWorldNP : nullptr;
    if (arItemData.DropProxyIndex < arItemData.BodyA.size && GetREFRVtbl(apRefr)->Get3D(apRefr) &&
        arItemData.DropProxyA.size != 0 && pphysicsWorld) {

    NiPoint3 kboundMin = GetBoundMin(apRefr);
    NiPoint3 kboundMax = GetBoundMax(apRefr);
    float boundHeight = kboundMax.z - kboundMin.z;

    NiPoint3 kbottom = arOriginTransform.m_Translate;
    if (arItemData.SinkDepth > 0.0f)
        kbottom.z -= arItemData.ZOffset;

    NiPoint3 ktop = kbottom;
    float castDepth = 128.0f;
    float zOffset;  // Q14: one offset variable, reused below for the extra sink depth of the support rays
    if (aRelativeToReference)
        zOffset = 0.0f;
    else if (boundHeight < castDepth)
        zOffset = boundHeight;
    else
        zOffset = castDepth;
    ktop.z = zOffset + kbottom.z;

    PlayerCharacter* pplayer = pPlayer_2;
    float playerEyeZ = pplayer->GetEyeLocation().z;

    hknpWorkshopCastCollector rayCollector(*pphysicsWorld, true, apIgnoreRef,
                                           arItemData.AnythingIsGround || aRelativeToReference, false);
    if (!aRelativeToReference) {
        const NiPoint3& kcheck = arItemData.ClampUp ? kbottom : ktop;
        if (playerEyeZ < kcheck.z && arItemData.SinkDepth <= 0.0f) {
            float fThinHeight = Workshop_fWorkshopThinItemCeilingCheckHeight_uValue_str;
            float rayStartZ = kbottom.z;
            if (arItemData.ClampUp || boundHeight < fThinHeight)
                rayStartZ = playerEyeZ;
            float fScale = fBS2HkScaleSC_Workshop;
            NiPoint3 kstart = kbottom;
            kstart.z = rayStartZ;
            hkVector4f rayBottomHK = NiPoint3ToHkVector(kstart, fScale);
            float checkHeight = boundHeight > fThinHeight ? boundHeight : fThinHeight;
            NiPoint3 kend = kbottom;
            kend.z = checkHeight + ktop.z;
            hkVector4f rayTopHK = NiPoint3ToHkVector(kend, fScale);

            hknpRayCastQuery rayQuery;
            hkcdRay_setEndPointsQuad(&rayQuery.m_ray, rayBottomHK, rayTopHK,
                hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            hknpBSCustomCollisionFilter customFilter;
            rayCollector.reset();
            rayQuery.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
            rayQuery.m_filter = &customFilter;
            {
                BSPhysicsReadLock lock(const_cast<hknpBSWorld*>(pphysicsWorld));
                hknpWorld_castRay(pphysicsWorld, rayQuery, &rayCollector);
            }
            if (rayCollector.hasHit()) {
                float hitZ = rayCollector.m_hit.m_position.getComponent(2).getReal() * fHk2BSScaleSC_Workshop;
                if (hitZ > playerEyeZ) {
                    arInfo.CeilingHeight = hitZ;
                    arInfo.pCeilingRef = rayCollector.pSettledRef;
                    arInfo.CeilingBody = rayCollector.SettledCombinedObjectBody;
                }
            }
        }
        if (ktop.z <= playerEyeZ)
            ktop.z = playerEyeZ;
    }

    if (arInfo.CeilingHeight > -FLT_MAX && ktop.z > arInfo.CeilingHeight)
        ktop.z = arInfo.CeilingHeight;

    if (arItemData.SinkDepth > 0.0f)
        castDepth = 0.0f;
    else if (arItemData.AnythingIsGround && !aRelativeToReference)
        castDepth = 32.0f;
    else if (aRelativeToReference)
        castDepth = 256.0f;
    kbottom.z -= castDepth;

    hknpWorkshopCastCollector collector(*pphysicsWorld, true, apIgnoreRef,
                                        arItemData.AnythingIsGround || aRelativeToReference, aRelativeToReference);

    hkVector4f bottom;
    bottom.m_quad.m128_f32[0] = kbottom.x * fBS2HkScaleSC_Workshop;
    bottom.m_quad.m128_f32[1] = kbottom.y * fBS2HkScaleSC_Workshop;
    bottom.m_quad.m128_f32[2] = fBS2HkScaleSC_Workshop * kbottom.z;
    bottom.m_quad.m128_u32[3] = 0;  // Q14: integer zero w

    hkTransformf queryTransfHK;
    NiTransform queryTransf;
    queryTransf.m_Rotate = arOriginTransform.m_Rotate;
    queryTransf.m_Translate.x = ktop.x;
    queryTransf.m_Translate.y = ktop.y;
    queryTransf.m_Translate.z = ktop.z;
    queryTransf.m_fScale = 1.0f;
    ConvertTransform(queryTransf, queryTransfHK);

    if (arInfo.CeilingHeight > -FLT_MAX) {
        const hknpShape* pdropProxy =
            static_cast<hknpShape* const*>(arItemData.DropProxyA.data)[arItemData.DropProxyIndex];
        hkAabb aabb;
        pdropProxy->calcAabb(queryTransfHK, aabb);
        float boundTop = aabb.m_max.getComponent<2>().getReal() * fHk2BSScaleSC_Workshop;
        if (boundTop > arInfo.CeilingHeight && boundTop > playerEyeZ) {
            float offset = (arInfo.CeilingHeight - boundTop) * fHk2BSScaleSC_Workshop;
            queryTransfHK.getTranslation().setComponent<2>(queryTransfHK.getTranslation().getComponent<2>() +
                                                        hkSimdFloat32(offset));
        }
    }

    collector.reset();
    hknpShapeCastQuery query(static_cast<hknpShape* const*>(arItemData.DropProxyA.data)[arItemData.DropProxyIndex],
                             queryTransfHK.getTranslation(), bottom);
    hknpBSCustomCollisionFilter customFilter;
    query.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
    query.m_filter = &customFilter;
    hkRotationf rot = queryTransfHK.getRotation();
    {
        BSPhysicsReadLock lock(const_cast<hknpBSWorld*>(pphysicsWorld));
        hknpWorld_castShape(pphysicsWorld, query, rot, &collector, nullptr);
    }
    hkVector4f groundCenterEnd;
    hkcdRay_getEndPoint(&query.m_ray, groundCenterEnd);
    if (collector.hasHit()) {

    // Q14: the scaled extents (max x, max y, min x, min y) are kept in an array
    float extentsA[4] = {
        arItemData.DropProxyExtents.m_max.getComponent(0).getReal() * fHk2BSScaleSC_Workshop,
        arItemData.DropProxyExtents.m_max.getComponent(1).getReal() * fHk2BSScaleSC_Workshop,
        arItemData.DropProxyExtents.m_min.getComponent(0).getReal() * fHk2BSScaleSC_Workshop,
        arItemData.DropProxyExtents.m_min.getComponent(1).getReal() * fHk2BSScaleSC_Workshop,
    };
    arInfo.GroundHeight = collector.m_hit.m_position.getComponent(2).getReal() * fHk2BSScaleSC_Workshop;
    float groundHeight = arInfo.GroundHeight;
    float fFootprint = Workshop_fWorkshopSupportedItemBoundsMult_uValue_str;
    float maxX = extentsA[0] * fFootprint;
    float maxY = extentsA[1] * fFootprint;
    float minX = extentsA[2] * fFootprint;
    float minY = extentsA[3] * fFootprint;
    NiPoint3 originsA[5] = {
        NiPoint3(minX, minY, 0.0f),
        NiPoint3(minX, maxY, 0.0f),
        NiPoint3(maxX, maxY, 0.0f),
        NiPoint3(maxX, minY, 0.0f),
        NiPoint3(0.0f, 0.0f, 0.0f),
    };
    float fRayOffset = Workshop_fWorkshopSupportedItemRayCastStart_uValue_str;
    // Q14: the support rays' extra depth goes into the early offset variable
    zOffset = arItemData.SinkDepth > 0.0f ? fRayOffset * 2.0f : 0.0f;
    float rayTop = fRayOffset + groundHeight + zOffset;

    bool checkSupport = !arItemData.ClampUp && !arItemData.ForwardCast &&
                        (arItemData.SinkDepth == 0.0f || !arItemData.AllowUnsupportedStacking);
    bool supported = true;
    if (checkSupport) {
        if (arInfo.SupportingRefsA.QBuffer()) {
            arInfo.SupportingRefsA.Deallocate();
            arInfo.SupportingRefsA.size = 0;
        }
        unsigned int supportCount = 0;
        for (int i = 0; i < 5; ++i) {
            NiPoint3 kpoint = arOriginTransform * originsA[i];
            NiPoint3 kend = kpoint;
            kend.z = rayTop - (Workshop_fWorkshopSupportedItemRayCastLength_uValue_str + zOffset);
            hkVector4f rayTopHK;
            hkVector4f rayBottomHK;
            rayTopHK.m_quad.m128_f32[0] = kpoint.x * fBS2HkScaleSC_Workshop;
            rayTopHK.m_quad.m128_f32[1] = kpoint.y * fBS2HkScaleSC_Workshop;
            rayTopHK.m_quad.m128_f32[2] = rayTop * fBS2HkScaleSC_Workshop;
            rayTopHK.m_quad.m128_u32[3] = 0;  // Q14: integer zero w
            rayBottomHK.m_quad.m128_f32[0] = kend.x * fBS2HkScaleSC_Workshop;
            rayBottomHK.m_quad.m128_f32[1] = kend.y * fBS2HkScaleSC_Workshop;
            rayBottomHK.m_quad.m128_f32[2] = kend.z * fBS2HkScaleSC_Workshop;
            rayBottomHK.m_quad.m128_u32[3] = 0;  // Q14: integer zero w
            hknpRayCastQuery rayQuery;
            hkcdRay_setEndPointsFlatVec(&rayQuery.m_ray, rayTopHK, rayBottomHK,
                hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            hknpBSCustomCollisionFilter customRayQueryFilter;
            rayQuery.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
            rayQuery.m_filter = &customRayQueryFilter;
            rayCollector.reset();
            {
                BSPhysicsReadLock lock(const_cast<hknpBSWorld*>(pphysicsWorld));
                hknpWorld_castRay(pphysicsWorld, rayQuery, &rayCollector);
            }
            if (rayCollector.hasHit()) {
                TESObjectREFR* phitref = TESHavokUtilities_FindBodyIdRef(*pphysicsWorld, rayCollector.m_hit.m_hitBodyInfo.m_bodyId);
                if (phitref)
                    AddUnique_TESObjectREFR_BSTArrayHeapAllocator(arInfo.SupportingRefsA, phitref);
                ++supportCount;
            }
        }
        supported = supportCount >= 3;
    }
    if (!apIgnoreRef)
        arInfo.Unsupported = !supported;

    NiTransform intersectQueryTransf;
    intersectQueryTransf.m_fScale = 1.0f;
    AssignTransform(intersectQueryTransf, arOriginTransform);
    intersectQueryTransf.m_Translate.z = rayTop;
    hkTransformf intersectQueryTransfHK;
    {
        GroundInfoIntersectionCheck checkIntersection;
        checkIntersection.pphysicsWorld = &pphysicsWorld;
        checkIntersection.apRefr = &apRefr;
        checkIntersection.pw = &pw;
        checkIntersection.intersectQueryTransfHK = &intersectQueryTransfHK;
        ConvertTransform(intersectQueryTransf, intersectQueryTransfHK);
        arInfo.Intersects = arItemData.IgnoreSimpleIntersection ? false :
                            (Workshop_lambda_e30d1162_operator_call(&checkIntersection, originsA[0], originsA[1], originsA[2]) ||
                             Workshop_lambda_e30d1162_operator_call(&checkIntersection, originsA[2], originsA[3], originsA[0]));
    }

    bool isGround;
    hknpBSWorld* pworld = const_cast<hknpBSWorld*>(pphysicsWorld);
    // Q14: the body look-up written out (id read first, then read access held around the index)
    hknpBodyId hitBodyId = collector.m_hit.m_hitBodyInfo.m_bodyId;
    pworld->m_threadSafetyCheck.acquireReadAccess();
    const hknpBody& rhitBody = pworld->getBodyUnchecked(hitBodyId);
    pworld->m_threadSafetyCheck.releaseReadAccess();
    hknpBody rbody(rhitBody);
    isGround = arItemData.AnythingIsGround;
    if (!isGround)
        isGround = (rbody.m_collisionFilterInfo & 0x7f) == 0x11;
    if (!isGround) {
        TESObjectREFR* phitRef = TESHavokUtilities_FindBodyIdRef(*pphysicsWorld, collector.m_hit.m_hitBodyInfo.m_bodyId);
        isGround = (phitRef ? reinterpret_cast<TESForm*>(phitRef->data.pObjectReference)->cFormType : 0) == 0x4b;
    }
    if (!isGround)
        isGround = Workshop_IsMatchingMaterial(bhkUtilFunctions_GetMaterialForShape(rbody.m_shape, collector.m_hit.m_hitBodyInfo.m_shapeKey), Workshop_WorkshopPenetrationMaterialTypes);
    arInfo.IsGround = isGround;

    float bottomZ = (arOriginTransform * kboundMin).z;
    float topZ = (arOriginTransform * kboundMax).z;
    arInfo.BoundHeight = boundHeight;
    arInfo.BoundMaxZ = topZ;
    if (arItemData.SinkDepth > 0.0f && isGround && bottomZ <= arInfo.GroundHeight && arInfo.GroundHeight <= topZ) {
        arInfo.DepthSunk = boundHeight - (topZ - arInfo.GroundHeight);
        arInfo.DepthSunk = arInfo.DepthSunk > 0.0f ? arInfo.DepthSunk : 0.0f;
    }
    arInfo.SinkValid = isGround && (arItemData.SinkDepth <= 0.0f || IsDepthSunkValid(arInfo, arItemData));
    if (!supported && arItemData.SinkDepth > 0.0f && arInfo.DepthSunk > Workshop_fWorkshopSupportedItemRayCastLength_uValue_str)
        arInfo.Unsupported = false;

    const hkVector4f groundStart = queryTransfHK.getTranslation();
    arInfo.pSettledRef = collector.pSettledRef;
    arInfo.SettledBody = collector.SettledCombinedObjectBody;

    rayCollector.reset();
    hknpRayCastQuery groundCenterRayQuery;
    hkcdRay_setEndPointsFlatQuad(&groundCenterRayQuery.m_ray, groundStart, groundCenterEnd,
        hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    hknpBSCustomCollisionFilter customGroundFilter;
    groundCenterRayQuery.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
    groundCenterRayQuery.m_filter = &customGroundFilter;
    {
        BSPhysicsReadLock lock(const_cast<hknpBSWorld*>(pphysicsWorld));
        hknpWorld_castRay(pphysicsWorld, groundCenterRayQuery, &rayCollector);
    }
    if (rayCollector.hasHit())
        arInfo.GroundHeightAtCenter = rayCollector.m_hit.m_position(2) * fHk2BSScaleSC_Workshop;
    else
        arInfo.GroundHeightAtCenter = arInfo.GroundHeight;
    } else {
        arInfo.SinkValid = false;
    }
    }
}

