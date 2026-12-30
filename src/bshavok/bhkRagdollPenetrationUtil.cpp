// Functions of bshavok/bhkRagdollPenetrationUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <intrin.h>
#include <new>
#include "havok_base.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include "shared/ArenaPage.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/ObjectArena.h"
#include "shared/Page.h"
#include "shared/Position.h"
#include "shared/Vector4.h"
#include "shared/hkSignal.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkbVariableValue.h"
#include "hknpCollisionTypes.h"
#include "Setting.h"
#include "shared/hkaNpRagdollRaycastInterface.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "shared/BSPrecisionTimer.h"
#include "NiAVObject.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/hkCachedHashMap.h"
#include "BSScrapArray.h"
#include "fields/bhkPhysicsSystem.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ScrapHeap.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/bhkNPCollisionObject.h"
#include "enums/BSContainer.h"
#include "types/hknpCollisionQueryType.h"

// @f4 0x141db5330  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_bhkRagdollPenetrationUtil(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x141db5350  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_bhkRagdollPenetrationUtil(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x141db5f70  bshavok/bhkRagdollPenetrationUtil.cpp:496
namespace ns_bhkRagdollPenetrationUtil_ResetSystems {
extern const float real_447a0000;
extern float BSPrecisionTimer_fFrequencyMS;
extern float bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec_uValue_str;

// src: PDB 1.10.155
struct RagdollDetector;

// src: PDB 1.10.155
struct RagdollConstrainedSystem {
    void* pRoot3d;
    void* spRagdollSystem;
    RagdollDetector* pDetectionUtil;
    char PenetratedBones[0x10];
    bool bPenetrating;
};

// Layout of the ActiveSystems member: src: PDB 1.10.155
struct ActiveSystemArray : BSTArrayHeapAllocator, BSTArrayBase {
};

extern void hkaNpRagdollPenetrationDetector_resetBoneStates(RagdollDetector* detector);
extern int64_t BSPrecisionTimer_GetTimer();

// src: PDB 1.10.155
class hknpBSWorld;
struct bhkRagdollPenetrationUtil {
    char BaseSubobjects[0x10];
    ActiveSystemArray ActiveSystems;
    const hknpBSWorld* pWorld;
    int64_t DetectionTimer_iStartTime;
    int64_t DetectionTimer_iTargetTime;

    // bhkRagdollPenetrationUtil::ResetSystems  // src: PDB 1.10.155
    void bhkRagdollPenetrationUtil_ResetSystems();
};

void bhkRagdollPenetrationUtil::bhkRagdollPenetrationUtil_ResetSystems()
{
    for (uint32_t i = 0; i < ActiveSystems.size; ++i) {
        ((RagdollConstrainedSystem**)ActiveSystems.data)[i]->bPenetrating = true;
        hkaNpRagdollPenetrationDetector_resetBoneStates(((RagdollConstrainedSystem**)ActiveSystems.data)[i]->pDetectionUtil);
    }

    float scaledUpdateTime = real_447a0000 * bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec_uValue_str;
    DetectionTimer_iStartTime = BSPrecisionTimer_GetTimer();
    DetectionTimer_iTargetTime = (int64_t)(BSPrecisionTimer_fFrequencyMS * scaledUpdateTime);
}
}   // namespace ns_bhkRagdollPenetrationUtil_ResetSystems

// @f4 0x141db6000  bshavok/bhkRagdollPenetrationUtil.cpp:451
#pragma push_macro("hkSse_floatTwo")
namespace ns_bhkRagdollPenetrationUtil_castRay {
// Bind the reciprocal constant to the copy used by this unit.
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo


class hknpCollisionFilter;

// src: reasoned from the world collision-filter lookup
class hknpModifierManager {
public:
    std::aligned_storage<0x5e8, 8>::type modifierState;
    const hknpCollisionFilter* m_collisionFilter;
};

// src: PC_PDB_2019
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess {
    public:
        __forceinline explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        __forceinline ~ScopedReadAccess()
        {
            m_check.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

// src: RTTI
class hknpBSWorld {
public:
    std::aligned_storage<0x150, 8>::type worldState;
    hknpModifierManager* m_modifierManager;
    std::aligned_storage<0x538, 8>::type simulationState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpCollisionFilter* getCollisionFilter() const
    {
        hknpThreadSafetyCheck::ScopedReadAccess access(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }
};





extern const hkVector4f g_vectorfConstants_3_m128_f32_0;

// src: reasoned from the material, collision filter and user-data fields
struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0)
    {}
};

// src: reasoned from the ray origin, direction and cached reciprocal
struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    __forceinline hkcdRay() {}

    __forceinline hkcdRay(const hkVector4f& from, const hkVector4f& to)
    {
        setEndPoints(from, to);
    }

    __forceinline void setEndPoints(const hkVector4f& from, const hkVector4f& to)
    {
        hkVector4f direction;
        direction.setSub(to, from);
        direction.setW(g_vectorfConstants_3_m128_f32_0);
        m_origin = from;
        direction.zeroIfTrue(direction.equalZero());
        m_direction = direction;

        hkVector4f inverse;
        inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
        const unsigned int positiveAxes =
            direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
        inverse.m_quad.m128_u32[3] = 0x3f000000 | positiveAxes;
        m_invDirection = inverse;
    }
};

// src: PC_PDB_2019 (query type)
struct hknpCollisionQuery {
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;

    __forceinline hknpCollisionQuery()
    {
        m_filter = 0;
    }
};

struct hknpRayCastQuery : hknpCollisionQuery {
    uint8_t m_flags;
    hkcdRay m_ray;
    uint32_t m_rayCastFlags;

    __forceinline hknpRayCastQuery(const hkVector4f& from, const hkVector4f& to)
        : m_flags(0)
    {
        m_ray = hkcdRay(from, to);
        m_rayCastFlags = 0;
    }
};

bool CastRay(const hknpBSWorld*, const hknpRayCastQuery&, hkVector4f&, hkVector4f&);

// src: PC_PDB_2019 0x141db6000
class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface, public BSIntrusiveRefCounted {
public:
    virtual hkBool castRay(const hkVector4f& arFromWS, const hkVector4f& arToWS,
                           hkVector4f& arHitPointWS, hkVector4f& arHitNormalWS);

private:
    struct ConstrainedSystem;
    BSTArray<ConstrainedSystem*, BSTArrayHeapAllocator> ActiveSystems;
    const hknpBSWorld* pWorld;
    BSPrecisionTimer DetectionTimer;
    int iGroup;
    unsigned int uiInitAttempts;
    bool bAttemptToInitializeNextUpdate;
};

// src: PC_PDB_2019 0x141db6000
hkBool bhkRagdollPenetrationUtil::castRay(const hkVector4f& arFromWS, const hkVector4f& arToWS,
                                      hkVector4f& arHitPointWS, hkVector4f& arHitNormalWS)
{
    bool hit = false;
    if (pWorld && arToWS.equal(arFromWS).getMask<hkVector4ComparisonMask::MASK_XYZ>() !=
                      hkVector4ComparisonMask::MASK_XYZ) {
        hknpRayCastQuery query(arFromWS, arToWS);
        query.m_filter = pWorld->getCollisionFilter();
        const uint32_t ragdollRayLayer = 0x20;
        query.m_filterData.m_collisionFilterInfo = (static_cast<uint32_t>(iGroup) << 16) | ragdollRayLayer;

        hit = CastRay(pWorld, query, arHitPointWS, arHitNormalWS);
        if (!hit) {
            query.m_ray = hkcdRay(arToWS, arFromWS);
            hit = CastRay(pWorld, query, arHitPointWS, arHitNormalWS);
        }
    }
    return hit;
}
}   // namespace ns_bhkRagdollPenetrationUtil_castRay
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141db64b0  bshavok/bhkRagdollPenetrationUtil.cpp:83
namespace ns_bhkRagdollPenetrationUtil_lambda_0feebe27_operator_call {
struct Result0;
struct Local18;
struct Result1;

struct Result0
{
	char pad00[0x40];
	unsigned int u40;
};

struct Local18
{
	char pad00[0x8];
};

struct Result1
{
	unsigned int u0;
};

Result0* bhkNPCollisionObject_GetBody(unsigned __int64);
Result1* bhkNPCollisionObject_GetBodyId(unsigned __int64, void*);
unsigned __int64 bhkNPCollisionObject_AccessWorld(unsigned __int64);
void hknpWorld_disableBodyFlags(unsigned __int64, unsigned int, unsigned int, unsigned int);

unsigned int bhkRagdollPenetrationUtil_lambda_0feebe27_operator_call(void*, unsigned __int64 arColObj)
{
	Local18 kLocal18;
	Result0* body = bhkNPCollisionObject_GetBody(arColObj);
	if ((body->u40 & 0x100))
	{
	Result1* bodyId = bhkNPCollisionObject_GetBodyId(arColObj, &kLocal18);
	unsigned __int64 accessWorld = bhkNPCollisionObject_AccessWorld(arColObj);
	hknpWorld_disableBodyFlags(accessWorld, bodyId->u0, 0x100, 0);
	}
	return BSContainer::Continue;
}
}   // namespace ns_bhkRagdollPenetrationUtil_lambda_0feebe27_operator_call

// @f4 0x141db6510  bshavok/bhkRagdollPenetrationUtil.cpp:87
namespace ns_bhkRagdollPenetrationUtil_lambda_0feebe27_helper_func_cdecl {
struct Result0;
struct Local10;
struct Result1;

struct Result0
{
	char pad00[0x40];
	unsigned int u40;
};

struct Local10
{
	char pad00[0x8];
};

struct Result1
{
	unsigned int u0;
};

Result0* bhkNPCollisionObject_GetBody();
Result1* bhkNPCollisionObject_GetBodyId(unsigned __int64, void*);
unsigned __int64 bhkNPCollisionObject_AccessWorld(unsigned __int64);
void hknpWorld_disableBodyFlags(unsigned __int64, unsigned int, unsigned int, unsigned int);

unsigned int bhkRagdollPenetrationUtil_lambda_0feebe27_helper_func_cdecl(unsigned __int64 arColObj)
{
	Local10 kLocal10;
	Result0* body = bhkNPCollisionObject_GetBody();
	if ((body->u40 & 0x100))
	{
	Result1* bodyId = bhkNPCollisionObject_GetBodyId(arColObj, &kLocal10);
	unsigned __int64 accessWorld = bhkNPCollisionObject_AccessWorld(arColObj);
	hknpWorld_disableBodyFlags(accessWorld, bodyId->u0, 0x100, 0);
	}
	return BSContainer::Continue;
}
}   // namespace ns_bhkRagdollPenetrationUtil_lambda_0feebe27_helper_func_cdecl

// @f4 0x141db6590  bshavok/bhkRagdollPenetrationUtil.cpp:128
namespace ns_bhkRagdollPenetrationUtil_lambda_f184a036_operator_call {
uint8_t bhkNPCollisionObject_IsBodyStaticOrKeyframed(void* source);

// Stores bhkNPCollisionObject_IsBodyStaticOrKeyframed's byte for the source into the byte the holder points to; answers whether it is 0.
bool bhkRagdollPenetrationUtil_lambda_f184a036_operator_call(uint8_t** holder, void* arColObj)
{
    **holder = bhkNPCollisionObject_IsBodyStaticOrKeyframed(arColObj);
    return **holder == 0;
}
}   // namespace ns_bhkRagdollPenetrationUtil_lambda_f184a036_operator_call

// @f4 0x141db65e0  bshavok/bhkRagdollPenetrationUtil.cpp:151
__int64 hkaPose_accessUnsyncedPoseModelSpace(__int64);
__int64 bhkNPCollisionObject_GetCollisionFilterInfo(__int64, __int64);
unsigned char bhkNPCollisionObject_IsAddedToWorld(__int64);

int bhkRagdollPenetrationUtil_lambda_b0ca7cc4_operator_call(__int64 obj, int value, __int64 value2)
{
    short idx;
    __int64 i;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value6;
    __m128 v;
    __int64 ptr4;
    __int64 value8;
    if (bhkNPCollisionObject_IsAddedToWorld(value2) != 0) {
        if (((unsigned char)((unsigned int)*(int*)bhkNPCollisionObject_GetCollisionFilterInfo(value2, (__int64)&value8) >> 14) & 1) == 0) return 1;
    }
    idx = *(short*)((char*)*(__int64*)((char*)*(__int64*)*(__int64*)obj + 0x18) + (__int64)value * 2);
    if (idx != -1) {
        i = idx;
        ptr = hkaPose_accessUnsyncedPoseModelSpace(*(__int64*)(obj + 8));
        ptr2 = ((i + (i << 1)) << 4) + *(__int64*)ptr;
        ptr3 = hkaPose_accessUnsyncedPoseModelSpace(*(__int64*)(obj + 8));
        value6 = (__int64)value + ((__int64)value << 1);
        v = *(__m128*)ptr2;
        ptr4 = (value6 << 4) + *(__int64*)ptr3;
        *(__m128*)ptr4 = v;
        *(__m128*)(ptr4 + 0x10) = *(__m128*)(ptr2 + 0x10);
        *(__m128*)(ptr4 + 0x20) = *(__m128*)(ptr2 + 0x20);
    }
    return 1;
}

// @f4 0x141db6a60  bshavok/bhkRagdollPenetrationUtil.cpp:311
namespace ns_bhkRagdollPenetrationUtil_lambda_831599da_operator_call {
// src: PC_PDB_2019 0x141db6a60

class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};


class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
};

extern const NiRTTI bhkRagdollSystem_ms_RTTI;

static __forceinline bool IsKindOf(const NiRTTI& arRTTI, const NiObject* apObject)
{
    if (apObject)
    {
        for (const NiRTTI* pRTTI = apObject->GetRTTI(); pRTTI; pRTTI = pRTTI->pBaseRTTI)
        {
            if (pRTTI == &arRTTI)
                return true;
        }
    }
    return false;
}

class bhkPhysicsSystem : public NiObject
{
};

class bhkRagdollSystem : public bhkPhysicsSystem
{
};

class bhkNPCollisionObject
{
public:
    char m_pad0[0x10];
    NiAVObject* m_pSceneObject;
    char m_pad18[0x8];
    bhkPhysicsSystem* spSystem;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Continue = 0,
        Stop = 1
    };
}



template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    struct iterator
    {
        iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++()
        {
            T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        T& operator*() const { return *pCurrent; }
        T* pCurrent;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();

    __forceinline iterator end() const
    {
        T* p = pEnd;
        if (pTail) {
            if (p >= pTail->aItems + N && pTail->pNext)
                p = pTail->pNext->aItems;
        }
        return iterator(p, 0);
    }

    __forceinline iterator begin() const
    {
        return pBegin == pEnd ? end() : iterator(pHead ? pBegin : 0, pHead);
    }

    __forceinline void Add(T aItem)
    {
        new (Reserve()) T(aItem);
    }

    __forceinline int Find(const T& arItem) const
    {
        int iIndex = 0;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++iIndex, ++it) {
            if (*it == arItem)
                return iIndex;
        }
        return -1;
    }

    Page* pHead;        // +08
    Page** ppTail;      // +10
    Page* pTail;        // +18
    Page* pFree;        // +20
    T* pEnd;            // +28
    T* pBegin;          // +30
    unsigned int uiSize; // +38

private:
    void* Reserve();
};

class lambda_831599da86f72e53b4a865b0c3cf2806
{
public:
    BSContainer::ForEachResult operator()(bhkNPCollisionObject* apColObj) const;

    BSTObjectArena<bhkRagdollSystem*, BSTObjectArenaScrapAlloc, 32>& rRagdollSystems;
    BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>& rRootObjects;
};

BSContainer::ForEachResult lambda_831599da86f72e53b4a865b0c3cf2806::operator()(bhkNPCollisionObject* apColObj) const
{
    if (apColObj->m_pSceneObject && apColObj->spSystem)
    {
        bhkRagdollSystem* pRagdoll = static_cast<bhkRagdollSystem*>(apColObj->spSystem);
        if (rRagdollSystems.Find(pRagdoll) == -1 && IsKindOf(bhkRagdollSystem_ms_RTTI, apColObj->spSystem))
        {
            rRagdollSystems.Add(static_cast<bhkRagdollSystem*>(apColObj->spSystem));
            rRootObjects.Add(apColObj->m_pSceneObject);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_bhkRagdollPenetrationUtil_lambda_831599da_operator_call

// @f4 0x141db6bc0  bshavok/bhkRagdollPenetrationUtil.cpp:417
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_CastRay {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

class hknpCollisionQueryCollector;
struct hknpRayCastQuery;
class hknpWorld;
class hknpBSWorld;

class hknpWorld
{
public:
    void castRay(const hknpRayCastQuery& arQuery, hknpCollisionQueryCollector* apCollector) const;
};

class hknpBSWorld : public hknpWorld
{
public:
    char _pad0[0x6d0];
    void* m_userData;
};

extern void hknpBSWorld_markForRead(hknpBSWorld* apWorld);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);

// The query-side pointer stored in the world's user data.
struct hknpBSWorldUserData
{
    char _pad0[0x60];
    hknpBSWorld* m_world;
};

struct BodyInfo
{
    int m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned int m_shapeKey;
    unsigned int m_shapeCollisionFilterInfo;
    unsigned long long m_shapeUserData;
};

struct hknpCollisionResult
{
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    unsigned int m_hitResult;
};

struct hknpRagdollPenetrationHitCollector
{
    void** __vftable;
    unsigned int m_hints;
    char _pad1[4];
    hkVector4f m_earlyOutThreshold;
    hknpCollisionResult m_hit;
    bool m_hasHit;
    char _pad3[15];
    hknpBSWorld* rWorld;
};

extern const hkVector4f g_vectorfConstants_34_m128_f32_0;
extern const float real_7f7fffee;
extern void* hknpRagdollPenetrationHitCollector_vftable[];
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;

// src: PC_PDB_2019 0x141db6bc0
bool CastRay(hknpBSWorld const& arWorld, hknpRayCastQuery const& arQuery, hkVector4f& arHitPointWS, hkVector4f& arHitNormalWS)
{
    hknpRagdollPenetrationHitCollector rayCollector;
    rayCollector.m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    rayCollector.__vftable = hknpRagdollPenetrationHitCollector_vftable;
    rayCollector.m_hit.m_fraction = real_7f7fffee;
    rayCollector.m_hit.m_position.setZero();
    rayCollector.m_hit.m_normal.setZero();
    rayCollector.m_hints = 0;
    rayCollector.rWorld = (hknpBSWorld*)&arWorld;
    rayCollector.m_hit.m_queryType = hknpCollisionQueryType::UNDEFINED;
    rayCollector.m_hit.m_hitResult = 0;
    rayCollector.m_hit.m_queryBodyInfo.m_bodyId = 0x7fffffff;
    rayCollector.m_hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    rayCollector.m_hit.m_queryBodyInfo.m_shapeMaterialId = 0xffff;
    rayCollector.m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    rayCollector.m_hit.m_queryBodyInfo.m_shapeUserData = 0;
    rayCollector.m_hit.m_hitBodyInfo.m_bodyId = 0x7fffffff;
    rayCollector.m_hit.m_hitBodyInfo.m_shapeKey = 0xffffffff;
    rayCollector.m_hit.m_hitBodyInfo.m_shapeMaterialId = 0xffff;
    rayCollector.m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    rayCollector.m_hit.m_hitBodyInfo.m_shapeUserData = 0;
    rayCollector.m_hasHit = false;

    int access = 0;
    hknpBSWorld* world;
    void* userData = &arWorld ? arWorld.m_userData : nullptr;
    if (bhkAutoWorldMark_UseEmptyMarks == 0)
    {
        if (userData != nullptr)
        {
            world = ((hknpBSWorldUserData*)userData)->m_world;
            if (world != nullptr)
                hknpBSWorld_markForRead(world);
        }
        else
        {
            world = nullptr;
        }
    }
    else
    {
        world = nullptr;
        access = 2;
    }

    arWorld.castRay(arQuery, (hknpCollisionQueryCollector*)&rayCollector);

    if (world != nullptr)
    {
        if (access == 0)
            hknpBSWorld_unmarkForRead(world);
        else
            hknpBSWorld_unmarkForWrite(world);
    }

    if (rayCollector.m_hasHit)
    {
        arHitPointWS = rayCollector.m_hit.m_position;
        arHitNormalWS = rayCollector.m_hit.m_normal;
        return true;
    }
    return false;
}
}   // namespace ns_CastRay
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141db6d50  bscore/BSTObjectArena.h:259
namespace ns_BSTObjectArena_CopyTo_bhkRagdollPenetrationUtil {
namespace bhkRagdollPenetrationUtil {
struct ConstrainedSystem;
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*,BSTArrayHeapAllocator>::SetSize)
    bool BSTArray_SetSize_bhkRagdollPenetrationUtil(uint32_t auiSize);

    uint32_t GetSize() const { return size; }
    void Add(bhkRagdollPenetrationUtil::ConstrainedSystem* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(bhkRagdollPenetrationUtil::ConstrainedSystem*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            bhkRagdollPenetrationUtil::ConstrainedSystem** pSlot = static_cast<bhkRagdollPenetrationUtil::ConstrainedSystem**>(data) + index;
            if (pSlot) {
                *pSlot = item;
            }
        }
    }
    bool SetAllocSize(uint32_t auiSize)
    {
        if (capacity < auiSize) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = this;
            return BSTArrayBase_SetAllocSize(this, functor, capacity, auiSize, sizeof(bhkRagdollPenetrationUtil::ConstrainedSystem*));
        }
        return true;
    }
    bhkRagdollPenetrationUtil::ConstrainedSystem*& operator[](uint32_t auiIndex) { return static_cast<bhkRagdollPenetrationUtil::ConstrainedSystem**>(data)[auiIndex]; }
};



// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x141db6d50
class Unknown_Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        bhkRagdollPenetrationUtil::ConstrainedSystem* cBuffer[32];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(bhkRagdollPenetrationUtil::ConstrainedSystem** apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        bhkRagdollPenetrationUtil::ConstrainedSystem* const& operator*() const { return *pPos; }
        const_iterator& operator++()
        {
            bhkRagdollPenetrationUtil::ConstrainedSystem** pEnd = pPage->cBuffer + 32;
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        bhkRagdollPenetrationUtil::ConstrainedSystem** pPos;
        Page* pPage;
    };

    const_iterator end() const
    {
        bhkRagdollPenetrationUtil::ConstrainedSystem** pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + 32) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    // Copies every object of the arena into arDestArray; false when arDestArray cannot grow.
    bool BSTObjectArena_CopyTo_bhkRagdollPenetrationUtil(Unknown_Array& arDestArray) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    bhkRagdollPenetrationUtil::ConstrainedSystem** pCurrAddPos;
    bhkRagdollPenetrationUtil::ConstrainedSystem** pCurrHeadPos;
    uint32_t Size;
};

bool Unknown_Arena::BSTObjectArena_CopyTo_bhkRagdollPenetrationUtil(Unknown_Array& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.GetSize() >= Size) {
        uint32_t i = 0;
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            arDestArray[i++] = *it;
        }
        arDestArray.BSTArray_SetSize_bhkRagdollPenetrationUtil(Size);
        bResult = true;
    } else if (arDestArray.SetAllocSize(Size)) {
        uint32_t i = 0;
        uint32_t uiOldSize = arDestArray.GetSize();
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            if (i < uiOldSize) {
                arDestArray[i++] = *it;
            } else {
                arDestArray.Add(*it);
            }
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSTObjectArena_CopyTo_bhkRagdollPenetrationUtil

// @f4 0x141db6fd0  bscore/bstarrayalg.h:226
namespace ns_Find_bhkRagdollPenetrationUtil {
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
}   // namespace ns_Find_bhkRagdollPenetrationUtil

// @f4 0x141db70b0  bscore/bstarrayalg.h:226
namespace ns_Find_bhkRagdollSystem {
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
}   // namespace ns_Find_bhkRagdollSystem

// @f4 0x141db7190  bshavok/bhkPhysicsSystem.h:124
namespace ns_bhkPhysicsSystem_ForEachBody_lambda_0feebe27 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

extern void hknpWorld_disableBodyFlags(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t bhkNPCollisionObject_Getbhk_hknpBSWorld(uint64_t, uint64_t);
extern uint64_t bhkNPCollisionObject_GetBody(uint64_t);
extern uint64_t bhkNPCollisionObject_GetBodyId(uint64_t, uint64_t);
extern uint64_t bhkNPCollisionObject_AccessWorld(uint64_t);

void bhkPhysicsSystem_ForEachBody_lambda_0feebe27(int64_t self)
{
  int64_t spSystemInstance_m_pntr2;
  uint64_t hknpBSWorld;
  int64_t value3;
  uint32_t * value4;
  uint64_t accessWorld;
  int value6;
  uint8_t buffer8 [8];

  spSystemInstance_m_pntr2 = *(int64_t *)&((fields::bhkPhysicsSystem *)self)->spSystemInstance_m_pntr;
  int64_t value1_copy = spSystemInstance_m_pntr2;
  if ((spSystemInstance_m_pntr2) && (value6 = 0, 0 < *(int *)(spSystemInstance_m_pntr2 + 0x28))) {
    do {
      uint64_t arg2 = (uint64_t)(*(int64_t *)(spSystemInstance_m_pntr2 + 0x20) + (int64_t)value6 * 4);
      uint64_t arg1 = *(uint64_t *)(*(int64_t *)&((fields::bhkPhysicsSystem *)self)->spSystemInstance_m_pntr + 0x18);
      hknpBSWorld = bhkNPCollisionObject_Getbhk_hknpBSWorld(arg1, arg2);
      if ((0 != hknpBSWorld) && (value3 = bhkNPCollisionObject_GetBody((uint64_t)(hknpBSWorld)), (*(uint32_t *)(value3 + 0x40) & 0x100) != 0)) {
        value4 = (uint32_t *)bhkNPCollisionObject_GetBodyId((uint64_t)(hknpBSWorld), (uint64_t)(buffer8));
        accessWorld = bhkNPCollisionObject_AccessWorld((uint64_t)(hknpBSWorld));
        hknpWorld_disableBodyFlags((uint64_t)(accessWorld), (uint64_t)(*value4), (uint64_t)(0x100), (uint64_t)(0));
      }
      value6 = value6 + 1;
    } while (value6 < *(int *)(spSystemInstance_m_pntr2 + 0x28));
  }
  return;
}
}   // namespace ns_bhkPhysicsSystem_ForEachBody_lambda_0feebe27

// @f4 0x141db7240  bshavok/bhkPhysicsSystem.h:124
namespace ns_bhkPhysicsSystem_ForEachBody_lambda_f184a036 {
class hknpPhysicsSystemData;
class hknpWorld;
struct hknpPhysicsSystem {
    void* unk00;
    void* unk08;
    hknpPhysicsSystemData* m_data;
    hknpWorld* m_world;
    uint32_t* m_bodyIds_m_data;
    int m_bodyIds_m_size;
};

struct bhkPhysicsSystem {
    void* unk00;
    void* unk08;
    hknpPhysicsSystemData* spSystemData;
    hknpPhysicsSystem* spSystemInstance;
};

struct Result {
    bool* value;
};

void* bhkNPCollisionObject_Getbhk_hknpBSWorld(void* lookup, uint32_t* element);
bool bhkNPCollisionObject_IsBodyStaticOrKeyframed(void* item);

void bhkPhysicsSystem_ForEachBody_lambda_f184a036(bhkPhysicsSystem* self, Result* arFunctor)
{
    hknpPhysicsSystem* container = self->spSystemInstance;
    if (!container)
        return;

    int proceed = 1;
    for (int index = 0; index < container->m_bodyIds_m_size && proceed == 1; ++index)
    {
        uint32_t* element = &container->m_bodyIds_m_data[index];
        void* lookup = self->spSystemInstance->m_world;
        void* item = bhkNPCollisionObject_Getbhk_hknpBSWorld(lookup, element);
        if (item)
        {
            *arFunctor->value = bhkNPCollisionObject_IsBodyStaticOrKeyframed(item);
            bool value = *arFunctor->value;
            proceed = value == 0;
        }
    }
}
}   // namespace ns_bhkPhysicsSystem_ForEachBody_lambda_f184a036

// @f4 0x141db72e0  bshavok/bhkPhysicsSystem.h:195
namespace ns_bhkRagdollSystem_ForEachBoneIdxAndBody_lambda_058319d3 {
struct hknpBSWorld;




struct ForEachBoneLambda
{
    bool operator()(int boneIdx, bhkNPCollisionObject* body) const;
};

extern "C" bhkNPCollisionObject* bhkNPCollisionObject_Getbhk_hknpBSWorld(
    const hknpBSWorld* apWorld, const hknpBodyId& aBodyId);

extern "C" int bhkRagdollPenetrationUtil_lambda_058319d3_operator_call(
    const ForEachBoneLambda* arFunctor, int boneIdx, bhkNPCollisionObject* body);

struct SystemView
{
    uint8_t pad00[0x18];
    hkRefPtr<hknpBSWorld> m_world;                               // 0x18
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;     // 0x20
    uint8_t pad30[0x18];
    hkArray<int, hkContainerHeapAllocator> m_boneIndices;        // 0x48
};

struct bhkRagdollSystem
{
    uint8_t pad00[0x18];
    hkRefPtr<SystemView> spSystemInstance;                       // 0x18
    void ForEachBoneIdxAndBody(bool aIncludeBodiesNotInSkeleton, const ForEachBoneLambda& arFunctor);
};

// src: PC_PDB_2019 0x141db72e0
void bhkRagdollSystem::ForEachBoneIdxAndBody(

    bool aIncludeBodiesNotInSkeleton,
    const ForEachBoneLambda& arFunctor)
{
    SystemView* system = spSystemInstance;
    if (system != 0) {
        int result = 1;
        int i = 0;
        if (system->m_bodyIds.getSize() > 0) {
            do {
                if (result != 1)
                    break;
                bhkNPCollisionObject* body = bhkNPCollisionObject_Getbhk_hknpBSWorld(
                    spSystemInstance->m_world,
                    system->m_bodyIds[i]);
                if (body != 0) {
                    const hknpBodyId bodyId = system->m_bodyIds[i];
                    hkArray<hknpBodyId, hkContainerHeapAllocator>& ids = system->m_bodyIds;
                    int bodyIdx = ids.indexOf(bodyId);
                    int boneIdx = bodyIdx != -1
                        ? system->m_boneIndices.indexOf(bodyIdx)
                        : -1;
                    if (boneIdx != -1 || aIncludeBodiesNotInSkeleton)
                        result = bhkRagdollPenetrationUtil_lambda_058319d3_operator_call(&arFunctor, boneIdx, body);
                }
                ++i;
            } while (i < system->m_bodyIds.getSize());
        }
    }
}
}   // namespace ns_bhkRagdollSystem_ForEachBoneIdxAndBody_lambda_058319d3

// @f4 0x141db7400  bshavok/bhkPhysicsSystem.h:195
namespace ns_bhkRagdollSystem_ForEachBoneIdxAndBody_lambda_b0ca7cc4 {
// twin propagate: copied from matched 0x141db72e0 (byte-identical normalised body), references renamed positionally

struct hknpBSWorld;




struct ForEachBoneLambda
{
    bool operator()(int boneIdx, bhkNPCollisionObject* body) const;
};

extern "C" bhkNPCollisionObject* bhkNPCollisionObject_Getbhk_hknpBSWorld(
    const hknpBSWorld* apWorld, const hknpBodyId& aBodyId);

extern "C" int bhkRagdollPenetrationUtil_lambda_b0ca7cc4_operator_call(
    const ForEachBoneLambda* arFunctor, int boneIdx, bhkNPCollisionObject* body);

struct SystemView
{
    uint8_t pad00[0x18];
    hkRefPtr<hknpBSWorld> m_world;                               // 0x18
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;     // 0x20
    uint8_t pad30[0x18];
    hkArray<int, hkContainerHeapAllocator> m_boneIndices;        // 0x48
};

struct bhkRagdollSystem
{
    uint8_t pad00[0x18];
    hkRefPtr<SystemView> spSystemInstance;                       // 0x18
    void ForEachBoneIdxAndBody(bool aIncludeBodiesNotInSkeleton, const ForEachBoneLambda& arFunctor);
};

// src: PC_PDB_2019 0x141db72e0
void bhkRagdollSystem::ForEachBoneIdxAndBody(

    bool aIncludeBodiesNotInSkeleton,
    const ForEachBoneLambda& arFunctor)
{
    SystemView* system = spSystemInstance;
    if (system != 0) {
        int result = 1;
        int i = 0;
        if (system->m_bodyIds.getSize() > 0) {
            do {
                if (result != 1)
                    break;
                bhkNPCollisionObject* body = bhkNPCollisionObject_Getbhk_hknpBSWorld(
                    spSystemInstance->m_world,
                    system->m_bodyIds[i]);
                if (body != 0) {
                    const hknpBodyId bodyId = system->m_bodyIds[i];
                    hkArray<hknpBodyId, hkContainerHeapAllocator>& ids = system->m_bodyIds;
                    int bodyIdx = ids.indexOf(bodyId);
                    int boneIdx = bodyIdx != -1
                        ? system->m_boneIndices.indexOf(bodyIdx)
                        : -1;
                    if (boneIdx != -1 || aIncludeBodiesNotInSkeleton)
                        result = bhkRagdollPenetrationUtil_lambda_b0ca7cc4_operator_call(&arFunctor, boneIdx, body);
                }
                ++i;
            } while (i < system->m_bodyIds.getSize());
        }
    }
}
}   // namespace ns_bhkRagdollSystem_ForEachBoneIdxAndBody_lambda_b0ca7cc4

// @f4 0x141db7520  bsmain/bsnodevisitation.h:241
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

int bhkRagdollPenetrationUtil_lambda_831599da_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_831599da(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkRagdollPenetrationUtil_lambda_831599da_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_831599da(item, context);
                }
            }
        }
    }
    return result;
}

// @f4 0x141db7600  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkaNpRagdollPenetrationDetector_BonePenetration {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;




namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}
namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

struct Elem
{
	hkaNpRagdollPenetrationDetector::BonePenetration m_data;
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkaNpRagdollPenetrationDetector_BonePenetration

// @f4 0x141db7650  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkRagdollPenetrationUtil: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkRagdollPenetrationUtil(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141db7670  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_bhkRagdollPenetrationUtil {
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

void* BSTObjectArena_ctor_bhkRagdollPenetrationUtil(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_bhkRagdollPenetrationUtil

// @f4 0x141db76b0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ctor {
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

void* BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x141db7900  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_bhkRagdollPenetrationUtil {
struct BhkRagdollPenetrationUtil_ConstrainedSystem;  // bhkRagdollPenetrationUtil::ConstrainedSystem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>
struct BhkRagdollPenetrationUtil_ConstrainedSystemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_bhkRagdollPenetrationUtil();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkRagdollPenetrationUtil_ConstrainedSystemPtrArray::BSTArray_dtor_bhkRagdollPenetrationUtil()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_bhkRagdollPenetrationUtil

// @f4 0x141db7940  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_bhkRagdollPenetrationUtil {
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_bhkRagdollPenetrationUtil(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_dtor_bhkRagdollPenetrationUtil

// @f4 0x141db7a60  bscore/BSTObjectArena.h:149
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}

// @f4 0x141db7ba0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_BonePenetration {
// src: PC_PDB_2019 0x141db7ba0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141db7ba0
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_dtor_BonePenetration

// @f4 0x141db7c40
namespace ns_hkaNpRagdollPenetrationDetector_Output_dtor {
// src: reasoned name unknown; kept as the placeholder.

struct BonePenetration;
void hkaNpRagdollPenetrationDetector_BonePenetration_dtor(BonePenetration* elem);

// Element of 0x30 bytes whose destructor is hkaNpRagdollPenetrationDetector_BonePenetration_dtor.
struct BonePenetration {
    uint8_t unk00[0x30];

    ~BonePenetration() { hkaNpRagdollPenetrationDetector_BonePenetration_dtor(this); }
};

// Global heap allocator; the fifth virtual frees a buffer of a given byte size.
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* p, int32_t numBytes);
    virtual void* BufAlloc(int32_t& reqNumBytes);
    virtual void BufFree(void* p, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Runs the destructors of count elements, last first.
template <typename T>
inline void DestructRange(T* t, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; i--) {
        t[i].~T();
    }
}

// Array with data pointer, signed count and capacity; the capacity's top bit marks memory it does not own.
struct Output {
    BonePenetration* m_penetrations_m_data;
    int32_t m_penetrations_m_size;
    int32_t m_penetrations_m_capacityAndFlags;

    void Clear()
    {
        DestructRange(m_penetrations_m_data, m_penetrations_m_size);
        m_penetrations_m_size = 0;
    }

    int32_t GetCapacity() const { return m_penetrations_m_capacityAndFlags & 0x3fffffff; }

    void ClearAndDeallocate(hkMemoryAllocator& alloc)
    {
        Clear();
        if ((m_penetrations_m_capacityAndFlags & 0x80000000) == 0) {
            alloc.BufFree(m_penetrations_m_data, GetCapacity() * (int32_t)sizeof(BonePenetration));
        }
        m_penetrations_m_data = 0;
        m_penetrations_m_capacityAndFlags = 0x80000000;
    }

    void hkaNpRagdollPenetrationDetector_Output_dtor();
};

void Output::hkaNpRagdollPenetrationDetector_Output_dtor()
{
    ClearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_Output_dtor

// @f4 0x141db7cf0  Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector.h:40
namespace ns_hkaNpRagdollPenetrationDetector_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkaNpRagdollPenetrationDetector_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_operator_new

// @f4 0x141db7d20  Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector.h:64
namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkaNpRagdollPenetrationDetector_BonePenetration_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x30);
    }
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_operator_delete

// @f4 0x141db7d60  bshavok/bhkRagdollPenetrationUtil.h:56
namespace ns_bhkRagdollPenetrationUtil_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkRagdollPenetrationUtil_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_bhkRagdollPenetrationUtil_operator_delete

// @f4 0x141db7da0  Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector.h:18
namespace ns_hkaNpRagdollRaycastInterface_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkaNpRagdollRaycastInterface_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hkaNpRagdollRaycastInterface_operator_delete

// @f4 0x141db7de0  bshavok/bhkRagdollPenetrationUtil.cpp:392
namespace ns_hknpRagdollPenetrationHitCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpRagdollPenetrationHitCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace ns_hknpRagdollPenetrationHitCollector_operator_delete

// @f4 0x141db7e20  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_bhkRagdollSystem_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x141db7f90
namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_scalar_deleting_dtor {
struct Result1;
class hkMemoryAllocator;

struct Result1
{
	char pad00[0x58];
	hkMemoryAllocator* p58;
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree(unsigned __int64, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
void hkaNpRagdollPenetrationDetector_BonePenetration_dtor();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 hkaNpRagdollPenetrationDetector_BonePenetration_scalar_deleting_dtor(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	hkaNpRagdollPenetrationDetector_BonePenetration_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->blockFree(auiArg0, 0x30);
	}
	}
	return auiArg0;
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_scalar_deleting_dtor

// @f4 0x141db7fe0
namespace ns_bhkRagdollPenetrationUtil_ConstrainedSystem_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkRagdollPenetrationUtil_ConstrainedSystem_dtor(void*, int);

void* bhkRagdollPenetrationUtil_ConstrainedSystem_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkRagdollPenetrationUtil_ConstrainedSystem_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkRagdollPenetrationUtil_ConstrainedSystem_scalar_deleting_dtor

// @f4 0x141db8040
namespace ns_bhkRagdollPenetrationUtil_scalar_deleting_dtor {
struct bhkRagdollPenetrationUtil;

struct bhkRagdollPenetrationUtil
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* ActiveSystems_pBuffer; // +0x10
    uint8_t pad18[0x8];
    int ActiveSystems_iSize; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char hkaNpRagdollRaycastInterface_vftable[];
extern unsigned char bhkRagdollPenetrationUtil_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* bhkRagdollPenetrationUtil_Clear(bhkRagdollPenetrationUtil*, int);

void* bhkRagdollPenetrationUtil_scalar_deleting_dtor(bhkRagdollPenetrationUtil* apArg1, int apArg2)
{
    apArg1->m0 = bhkRagdollPenetrationUtil_vftable;
    bhkRagdollPenetrationUtil_Clear(apArg1, apArg2);
    if (apArg1->ActiveSystems_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->ActiveSystems_pBuffer);
        apArg1->ActiveSystems_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->ActiveSystems_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->ActiveSystems_pBuffer);
    apArg1->m0 = hkaNpRagdollRaycastInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_bhkRagdollPenetrationUtil_scalar_deleting_dtor

// @f4 0x141db80e0
namespace ns_hkaNpRagdollRaycastInterface_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkaNpRagdollRaycastInterface_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkaNpRagdollRaycastInterface_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkaNpRagdollRaycastInterface_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkaNpRagdollRaycastInterface_scalar_deleting_dtor

// @f4 0x141db8120
namespace ns_hknpRagdollPenetrationHitCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpRagdollPenetrationHitCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xa0));
  }
  return argument1;
}
}   // namespace ns_hknpRagdollPenetrationHitCollector_scalar_deleting_dtor

// @f4 0x141db8170  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_bhkRagdollPenetrationUtil {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_ctor(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_dtor(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        BSTArrayBase_ctor(&size);
    }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return this->data[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&this->data[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = this->data + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.

namespace bhkRagdollPenetrationUtil {
    struct ConstrainedSystem;
}

// src: PC_PDB_2019 0x141db8170
template uint32_t BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>::Add(bhkRagdollPenetrationUtil::ConstrainedSystem* const&);
}   // namespace ns_BSTArray_Add_bhkRagdollPenetrationUtil

// @f4 0x141db81d0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_bhkRagdollPenetrationUtil {
extern uint64_t BSTObjectArena_Reserve_bhkRagdollPenetrationUtil(void);

int BSTObjectArena_Add_bhkRagdollPenetrationUtil(int64_t self,uint64_t *arElem)
{
  uint64_t *value1;

  value1 = (uint64_t *)BSTObjectArena_Reserve_bhkRagdollPenetrationUtil();
  if (value1 != (uint64_t *)0x0) {
    *value1 = *arElem;
  }
  return *(int *)(self + 0x38) + -1;
}
}   // namespace ns_BSTObjectArena_Add_bhkRagdollPenetrationUtil

// @f4 0x141db8200  bscore/BSTObjectArena.h:185
extern uint64_t BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(void);

int BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Add_bhkRagdollPenetrationUtil(int64_t self,uint64_t *amValue)
{
  uint64_t *value1;

  value1 = (uint64_t *)BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve();
  if (value1 != (uint64_t *)0x0) {
    *value1 = *amValue;
  }
  return *(int *)(self + 0x38) + -1;
}

// @f4 0x141db8230  bscore/BSTObjectArena.h:185
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Add {
extern uint64_t BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Reserve(void);

int BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Add(int64_t self,uint64_t *amValue)
{
  uint64_t *value1;

  value1 = (uint64_t *)BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Reserve();
  if (value1 != (uint64_t *)0x0) {
    *value1 = *amValue;
  }
  return *(int *)(self + 0x38) + -1;
}
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x141db8260  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_bhkRagdollPenetrationUtil(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x141db82a0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_bhkRagdollPenetrationUtil {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin_bhkRagdollPenetrationUtil() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin_bhkRagdollPenetrationUtil() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_Begin_bhkRagdollPenetrationUtil

// @f4 0x141db8310  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Begin {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Begin() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x141db8380  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_bhkRagdollPenetrationUtil {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear_bhkRagdollPenetrationUtil(BGSKeywordPtrArray* array, bool abFreeMemory)
{
    if (array->data) {
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkRagdollPenetrationUtil

// @f4 0x141db83b0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_bhkRagdollPenetrationUtil {
// Empties a paged object arena: drops every item, returns every page to the free list (or frees it), and when asked
// also frees the free list.

// src: PC_PDB_2019 (class name)
class ScrapHeap;
struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* memory) const;

    ScrapHeap* pScrapHeap;
};

namespace bhkRagdollPenetrationUtil
{
    struct ConstrainedSystem;
}

// Paged FIFO; each page holds PageSize items followed by the next-page link.  src: PC_PDB_2019 (class name)
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T items[PageSize];
        Page* next;
    };

    void RemoveHeadPage(bool freePage)
    {
        Page* next = head->next;
        Page* page = head;
        if (page == tail) {
            writeCursor = 0;
            readCursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readCursor = next->items;
        }
        if (freePage) {
            this->Deallocate(page);
            head = next;
        } else {
            head->next = freePages;
            freePages = head;
            head = next;
        }
    }

    void ClearFront(bool freePage)
    {
        ++readCursor;
        if (readCursor >= head->items + PageSize) {
            RemoveHeadPage(freePage);
        }
        --count;
    }

    void Clear(bool abFreeMemory);

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

// src: PC_PDB_2019 0x141db83b0
template <class T, class Allocator, unsigned int PageSize>
void BSTObjectArena<T, Allocator, PageSize>::Clear(bool abFreeMemory)
{
    while (count != 0) {
        ClearFront(abFreeMemory);
    }
    while (head) {
        RemoveHeadPage(abFreeMemory);
    }
    tail = 0;
    writeCursor = 0;
    readCursor = 0;
    tailLink = &head;
    if (abFreeMemory) {
        while (freePages) {
            Page* next = freePages->next;
            this->Deallocate(freePages);
            freePages = next;
        }
    }
}

template void BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
}   // namespace ns_BSTObjectArena_Clear_bhkRagdollPenetrationUtil

// @f4 0x141db8500  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Clear {
// Empties a paged object arena: drops every item, returns every page to the free list (or frees it), and when asked
// also frees the free list.

// src: PC_PDB_2019 (class name)
class ScrapHeap;
struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* memory) const;

    ScrapHeap* pScrapHeap;
};

class bhkRagdollSystem;

// Paged FIFO; each page holds PageSize items followed by the next-page link.  src: PC_PDB_2019 (class name)
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T items[PageSize];
        Page* next;
    };

private:
    void RemoveHeadPage(bool freePage)
    {
        Page* next = head->next;
        Page* page = head;
        if (page == tail) {
            writeCursor = 0;
            readCursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readCursor = next->items;
        }
        if (freePage) {
            this->Deallocate(page);
            head = next;
        } else {
            head->next = freePages;
            freePages = head;
            head = next;
        }
    }

public:
    void ClearFront(bool freePage)
    {
        ++readCursor;
        if (readCursor >= head->items + PageSize) {
            RemoveHeadPage(freePage);
        }
        --count;
    }

    void Clear(bool abFreeMemory);

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

// src: PC_PDB_2019 0x141db8500
template <class T, class Allocator, unsigned int PageSize>
void BSTObjectArena<T, Allocator, PageSize>::Clear(bool abFreeMemory)
{
    while (count != 0) {
        ClearFront(abFreeMemory);
    }
    while (head) {
        RemoveHeadPage(abFreeMemory);
    }
    tail = 0;
    writeCursor = 0;
    readCursor = 0;
    tailLink = &head;
    if (abFreeMemory) {
        while (freePages) {
            Page* next = freePages->next;
            this->Deallocate(freePages);
            freePages = next;
        }
    }
}

template void BSTObjectArena<bhkRagdollSystem*, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x141db8650  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_bhkRagdollPenetrationUtil {
// BSTObjectArena_ClearFront_bhkRagdollPenetrationUtil: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_bhkRagdollPenetrationUtil(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_bhkRagdollPenetrationUtil(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_bhkRagdollPenetrationUtil

// @f4 0x141db86e0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ClearFront(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x141db88c0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_bhkRagdollPenetrationUtil {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ConstrainedSystem
{
    uint8_t unknown000[0x100];
    ConstrainedSystem* unknown100;
};


struct Arena
{
    uint8_t unknown000[0x08];
    ConstrainedSystem* head;
    ConstrainedSystem** headLink;
    ConstrainedSystem* tail;
    ConstrainedSystem* unknown020;
    ConstrainedSystem* unknown028;
    ConstrainedSystem* unknown030;
};

void BSTObjectArena_RemoveHeadPage_bhkRagdollPenetrationUtil(Arena* arena, bool abFreeMemory)
{
    ConstrainedSystem** headLink = &arena->head;
    ConstrainedSystem* head = *headLink;
    ConstrainedSystem* next = head->unknown100;
    if (head == arena->tail)
    {
        arena->headLink = headLink;
        arena->unknown028 = NULL;
        arena->unknown030 = NULL;
        arena->tail = NULL;
    }
    else
    {
        arena->unknown030 = next;
    }
    if (abFreeMemory)
    {
        static_cast<const BSTObjectArenaScrapAlloc*>(static_cast<const void*>(arena))->Deallocate(head);
        *headLink = next;
    }
    else
    {
        head->unknown100 = arena->unknown020;
        ConstrainedSystem* previousHead = *headLink;
        *headLink = next;
        arena->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_bhkRagdollPenetrationUtil

// @f4 0x141db8940  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_bhkRagdollSystem {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ConstrainedSystem
{
    uint8_t unknown000[0x100];
    ConstrainedSystem* unknown100;
};


struct Arena
{
    uint8_t unknown000[0x08];
    ConstrainedSystem* head;
    ConstrainedSystem** headLink;
    ConstrainedSystem* tail;
    ConstrainedSystem* unknown020;
    ConstrainedSystem* unknown028;
    ConstrainedSystem* unknown030;
};

void BSTObjectArena_RemoveHeadPage_bhkRagdollSystem(Arena* arena, bool abFreeMemory)
{
    ConstrainedSystem** headLink = &arena->head;
    ConstrainedSystem* head = *headLink;
    ConstrainedSystem* next = head->unknown100;
    if (head == arena->tail)
    {
        arena->headLink = headLink;
        arena->unknown028 = NULL;
        arena->unknown030 = NULL;
        arena->tail = NULL;
    }
    else
    {
        arena->unknown030 = next;
    }
    if (abFreeMemory)
    {
        static_cast<const BSTObjectArenaScrapAlloc*>(static_cast<const void*>(arena))->Deallocate(head);
        *headLink = next;
    }
    else
    {
        head->unknown100 = arena->unknown020;
        ConstrainedSystem* previousHead = *headLink;
        *headLink = next;
        arena->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_bhkRagdollSystem

// @f4 0x141db89c0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_bhkRagdollPenetrationUtil {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x10];
    Object6* m10; // +0x10
    Object2* m18; // +0x18
    Object3* m20; // +0x20
    Object7* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object3
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object4
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void* BSTObjectArenaScrapAlloc_Allocate(Object*, int, void*);

void* BSTObjectArena_Reserve_bhkRagdollPenetrationUtil(Object* apArg1)
{
    void* value;
    void* result;
    Object5* sub;
    void* value6;
    Object7* value8;
    if (apArg1->m18 != 0)
    {
        if (apArg1->m28 != (void*)&apArg1->m18->m100)
        {
            goto L_72;
        }
    }
    Object4* value3;
    void* value4;
    if (apArg1->m20 != 0)
    {
        value = apArg1->m20;
        apArg1->m20 = (Object3*)apArg1->m20->m100;
        value3 = (Object4*)value;
        value4 = apArg1->m20->m100;
    }
    else
    {
        result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x108, apArg1->m20);
        value3 = (Object4*)result;
        value4 = result;
    }
    if (value3 != 0)
    {
        sub = (Object5*)&value3->m100;
        sub->m0 = 0;
        value6 = apArg1->m10;
        apArg1->m10->m0 = value3;
        apArg1->m10 = (Object6*)sub;
    }
    apArg1->m18 = (Object2*)value3;
    apArg1->m28 = (Object7*)value3;
    if (apArg1->m30 == 0)
    {
        apArg1->m30 = value3;
    }
    L_72: ;
    value8 = apArg1->m28;
    ++apArg1->m38;
    apArg1->m28 = (Object7*)&value8->m8;
    return value8;
}
}   // namespace ns_BSTObjectArena_Reserve_bhkRagdollPenetrationUtil

// @f4 0x141db8a50  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Reserve {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x10];
    Object6* m10; // +0x10
    Object2* m18; // +0x18
    Object3* m20; // +0x20
    Object7* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object3
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object4
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void* BSTObjectArenaScrapAlloc_Allocate(Object*, int, void*);

void* BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Reserve(Object* apArg1)
{
    void* value;
    void* result;
    Object5* sub;
    void* value6;
    Object7* value8;
    if (apArg1->m18 != 0)
    {
        if (apArg1->m28 != (void*)&apArg1->m18->m100)
        {
            goto L_72;
        }
    }
    Object4* value3;
    void* value4;
    if (apArg1->m20 != 0)
    {
        value = apArg1->m20;
        apArg1->m20 = (Object3*)apArg1->m20->m100;
        value3 = (Object4*)value;
        value4 = apArg1->m20->m100;
    }
    else
    {
        result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x108, apArg1->m20);
        value3 = (Object4*)result;
        value4 = result;
    }
    if (value3 != 0)
    {
        sub = (Object5*)&value3->m100;
        sub->m0 = 0;
        value6 = apArg1->m10;
        apArg1->m10->m0 = value3;
        apArg1->m10 = (Object6*)sub;
    }
    apArg1->m18 = (Object2*)value3;
    apArg1->m28 = (Object7*)value3;
    if (apArg1->m30 == 0)
    {
        apArg1->m30 = value3;
    }
    L_72: ;
    value8 = apArg1->m28;
    ++apArg1->m38;
    apArg1->m28 = (Object7*)&value8->m8;
    return value8;
}
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x141db8ae0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_bhkRagdollPenetrationUtil {
// src: PC_PDB_2019 0x141db8ae0

namespace bhkRagdollPenetrationUtil {
struct ConstrainedSystem;
}

bool BSTArrayBase_SetAllocSize(void* self, BSTArrayBase::IAllocatorFunctor const& functor,
                   uint32_t capacity, uint32_t allocSize, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetAllocSize(uint32_t aiAllocSize);
};

template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetAllocSize(uint32_t aiAllocSize) {
    Allocator* allocator = this;
    uint32_t capacity = allocator->capacity;
    BSTArrayAllocatorFunctor<Allocator> functor(allocator);
    return BSTArrayBase_SetAllocSize((char*)this + 0x10, functor, capacity, aiAllocSize, sizeof(T*));
}

template class BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_SetAllocSize_bhkRagdollPenetrationUtil

// @f4 0x141db8b20  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_bhkRagdollPenetrationUtil {

extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount,
                              uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    bool CommitSize(uint32_t count, bool succeeded)
    {
        if (succeeded)
            size = count;
        return succeeded;
    }
};

// src: PC_PDB_2019 0x141722490
template <>
bool BSTArray<hkbVariableValue*, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool success = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else
    {
        const uint32_t oldSize = size;
        if (aiNewSize == oldSize)
            success = true;
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
                success = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(hkbVariableValue*));
            else
                success = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, sizeof(hkbVariableValue*));
        }
    }

    return CommitSize(aiNewSize, success);
}
}   // namespace ns_BSTArray_SetSize_bhkRagdollPenetrationUtil

// @f4 0x141db8bb0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_BonePenetration {
// src: PC_PDB_2019 0x141db8bb0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141db8bb0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_BonePenetration

// @f4 0x141db8c40  bshavok/bhkRagdollPenetrationUtil.cpp:395
namespace ns_hknpRagdollPenetrationHitCollector_addHit {
class hknpBSWorld;

struct hknpCollisionFilterInfo
{
    uint32_t m_value;
    uint32_t getLayer() const { return m_value & 0x7f; }
    uint32_t getGroup() const { return m_value >> 16; }
};

struct hknpCollisionResult
{
    char pad00[0x40];
    hknpBodyId m_hitBodyId;         // 0x40
    char pad44[8];
    hknpCollisionFilterInfo m_hitFilterInfo;       // 0x4c
    char pad50[0x10];
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
    bool IsTrigger() const;
};

class hknpClosestHitCollector
{
public:
    virtual ~hknpClosestHitCollector();
    virtual void reset();
    virtual void v2();
    virtual void addHit(const hknpCollisionResult& hit);
    char data[0x80];
};

namespace {
class hknpRagdollPenetrationHitCollector : public hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& hit);
    char pad88[8];
    hknpBSWorld* m_pWorld;          // 0x90
};
}

// src: PC_PDB_2019 0x141db8c40
void hknpRagdollPenetrationHitCollector::addHit(const hknpCollisionResult& hit)
{
    hknpCollisionFilterInfo info = hit.m_hitFilterInfo;
    if (info.getLayer() == 8 || info.getLayer() - 0x20 <= 1 || info.getGroup() == 5 || info.getGroup() == 2)
        return;
    bhkNPCollisionObject* obj = bhkNPCollisionObject::Getbhk(m_pWorld, hit.m_hitBodyId);
    if (obj && obj->IsTrigger())
        return;
    hknpClosestHitCollector::addHit(hit);
}
}   // namespace ns_hknpRagdollPenetrationHitCollector_addHit

// @f4 0x141db8cb0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_bhkRagdollPenetrationUtil {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin_bhkRagdollPenetrationUtil(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_bhkRagdollPenetrationUtil

// @f4 0x141db8d20  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x141db8d90  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetration_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141db8d90
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkaNpRagdollPenetrationDetector { struct BonePenetration
{
    ~BonePenetration();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
}

template void hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::clear();
}   // namespace ns_hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetration_clear

// @f4 0x141db8df0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_BonePenetration {
// src: PC_PDB_2019 0x141db8df0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141db8df0
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_clearAndDeallocate_BonePenetration

// @f4 0x142af8590  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_bhkRagdollPenetrationUtil;
extern float fBS2HkScaleSC_bhkRagdollPenetrationUtil;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkRagdollPenetrationUtil()
{
    fBS2HkScaleSC_bhkRagdollPenetrationUtil = 1.0f / fHk2BSScaleSC_bhkRagdollPenetrationUtil;
}

// @f4 0x142af85b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkRagdollPenetrationUtil {
extern float fBS2HkScaleSC_bhkRagdollPenetrationUtil;
extern float vBS2HkScaleSC_bhkRagdollPenetrationUtil;
extern float vBS2HkScaleSC_m128_f32_1_bhkRagdollPenetrationUtil;
extern float vBS2HkScaleSC_m128_f32_2_bhkRagdollPenetrationUtil;

void init_bhkConvert_vBS2HkScaleSC_bhkRagdollPenetrationUtil()
{
	vBS2HkScaleSC_bhkRagdollPenetrationUtil = fBS2HkScaleSC_bhkRagdollPenetrationUtil;
	vBS2HkScaleSC_m128_f32_1_bhkRagdollPenetrationUtil = fBS2HkScaleSC_bhkRagdollPenetrationUtil;
	vBS2HkScaleSC_m128_f32_2_bhkRagdollPenetrationUtil = fBS2HkScaleSC_bhkRagdollPenetrationUtil;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkRagdollPenetrationUtil

// @f4 0x142c00370
namespace ns_atexit_bhkRagdollPenetrationUtil_fDesiredVel {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bhkRagdollPenetrationUtil_fDesiredVel;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDesiredVel:RagdollAnim" (the key of the setting at bhkRagdollPenetrationUtil_fDesiredVel)
void DestroyINISetting_fDesiredVel_RagdollAnim()
{
	bhkRagdollPenetrationUtil_fDesiredVel = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bhkRagdollPenetrationUtil_fDesiredVel));
	Setting_dtor(&bhkRagdollPenetrationUtil_fDesiredVel);
}
}   // namespace ns_atexit_bhkRagdollPenetrationUtil_fDesiredVel

// @f4 0x142c003b0
namespace ns_atexit_bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDetectionUpdateTimeSec:RagdollAnim" (the key of the setting at bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec)
void DestroyINISetting_fDetectionUpdateTimeSec_RagdollAnim()
{
	bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec));
	Setting_dtor(&bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec);
}
}   // namespace ns_atexit_bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec

// @f4 0x142c003f0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bhkRagdollPenetrationUtil_fImpulseLimit;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fImpulseLimit:RagdollAnim" (the key of the setting at bhkRagdollPenetrationUtil_fImpulseLimit)
void DestroyINISetting_fImpulseLimit_RagdollAnim()
{
	bhkRagdollPenetrationUtil_fImpulseLimit = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bhkRagdollPenetrationUtil_fImpulseLimit));
	Setting_dtor(&bhkRagdollPenetrationUtil_fImpulseLimit);
}
