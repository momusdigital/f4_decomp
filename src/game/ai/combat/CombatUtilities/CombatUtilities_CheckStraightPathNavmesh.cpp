#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include <math.h>
#include <xmmintrin.h>
#include "shared/FindMatchingEdgeFunctorUseHandles.h"

extern const __m128 DirectX_g_XMInfinity;
// Each blocked ray reloads the distance limit.
extern const float real_7f7fffff;

namespace DirectX {
struct __declspec(align(16)) XMVECTORI32 {
    union {
        int i[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;
} // namespace DirectX

struct PackedFloat4 {
    __m128 value;
    PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
    operator __m128() const { return value; }
};

template <int order> static __forceinline __m128 permute(PackedFloat4 v) { return _mm_shuffle_ps(v, v, order); }

// The vector loads and stores require 16-byte alignment.
inline __m128 Load(const NiPoint3A& p) { return _mm_load_ps(&p.x); }
inline void Store(NiPoint3A& p, __m128 a) { _mm_store_ps(&p.x, a); }
inline __m128 LoadA(const NiPoint3& p)
{
    __declspec(align(16)) NiPoint3A a;
    a = p;
    return Load(a);
}
inline NiPoint3A ToPoint(__m128 v)
{
    NiPoint3A a;
    Store(a, v);
    return a;
}
inline NiPoint3A Scale(const NiPoint3A& v, float f) { return ToPoint(_mm_mul_ps(_mm_set1_ps(f), Load(v))); }
inline NiPoint3A Add(const NiPoint3A& a, const NiPoint3A& b) { return ToPoint(_mm_add_ps(Load(a), Load(b))); }
inline NiPoint3A Sub(const NiPoint3A& a, const NiPoint3A& b) { return ToPoint(_mm_sub_ps(Load(a), Load(b))); }
inline NiPoint3A Add(const NiPoint3A& a, const NiPoint3& b)
{
    NiPoint3A r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
// a + b + c, the middle sum in an aligned temporary (the game loads it with movaps).
inline NiPoint3A Add(const NiPoint3A& a, const NiPoint3& b, const NiPoint3A& c)
{
    __declspec(align(16)) NiPoint3A ab = Add(a, b);
    return Add(ab, c);
}
// Q14: Subtract the lateral offset in Y, X, Z order.
static inline NiPoint3 OffsetPoint(const NiPoint3& location, const NiPoint3& offset)
{
    NiPoint3 result;
    result.y = location.y - offset.y;
    result.x = location.x - offset.x;
    result.z = location.z - offset.z;
    return result;
}
inline void Unitize(NiPoint3A& p)
{
    __m128 direction = Load(p);
    PackedFloat4 squares = _mm_mul_ps(direction, direction);
    PackedFloat4 yz = permute<0x99>(squares);
    PackedFloat4 sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    __m128 length = _mm_sqrt_ps(permute<0>(sum));
    __m128 unit = _mm_div_ps(direction, length);
    unit = _mm_and_ps(unit, _mm_cmpneq_ps(length, _mm_setzero_ps()));
    Store(p, _mm_and_ps(unit, _mm_cmpneq_ps(length, DirectX_g_XMInfinity)));
}
inline __m128 Cross(const NiPoint3A& p, const NiPoint3& pt)
{
    __m128 b = LoadA(pt);
    __m128 a = Load(p);
    __m128 t1 = _mm_shuffle_ps(a, a, 0xc9);
    __m128 t2 = _mm_shuffle_ps(b, b, 0xd2);
    __m128 result = _mm_mul_ps(t1, t2);
    t1 = _mm_shuffle_ps(t1, t1, 0xc9);
    t2 = _mm_shuffle_ps(t2, t2, 0xd2);
    t1 = _mm_mul_ps(t1, t2);
    result = _mm_sub_ps(result, t1);
    return _mm_and_ps(result, DirectX::g_XMMask3);
}

inline float NiMax(float a, float b)
{
    if (a > b)
        return a;
    return b;
}
inline float NiMin(float a, float b)
{
    if (a < b)
        return a;
    return b;
}

class BSNavmeshInfo;

extern unsigned char Actor_GetTraversalFlags(const Actor*);  // Actor::GetTraversalFlags
extern bool Actor_FightsInWater(const Actor*);  // Actor::FightsInWater
extern bool Actor_GoesOverWater(const Actor*);  // Actor::GoesOverWater
extern float Actor_GetFloatHeight(const Actor*);  // Actor::GetFloatHeight

static inline Actor* AsActor(TESObjectREFR* ref)
{
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : nullptr;
}

// The traversal test calls slot 90 through the actor's primary virtual table.
static inline bool IsFlyer(const Actor* actor)
{
    typedef bool (*FlyerTest)(const Actor*);
    return (*reinterpret_cast<FlyerTest const* const*>(actor))[90](actor);
}
extern float Actor_GetForwardLength(Actor const* self);          // Actor::GetForwardLength
extern float TESObjectREFR_GetModelBoundSize(TESObjectREFR const* self);  // TESObjectREFR::GetModelBoundXYSize
extern float Actor_GetWidth(Actor const* self);          // Actor::GetActorWidthOrRefDiameter (virtual, called directly)

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short triangles[3];
    float height;
    unsigned int triangleFlags;
    char traversalFlags;
};

class BSNavmesh {
public:
    char meshData[0x28];
    BSNavmeshTriangle* triangles;
    bool ComputeTriangleZForLocation(unsigned short ausTriangleIndex, const NiPoint3& arLocation, float& arfRetZCoord) const;
};
extern BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh const* self);  // BSNavmesh::QNavmeshInfo

class BSNavmeshInfo {
public:
    char infoData[0x40];
    BSNavmesh* navmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* navmesh;
    unsigned short triangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 location;
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Check() = 0;
};

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
    float fMaxHeight;
    float fMinHeight;
    unsigned char flags;
    FindTriangleForLocationTraversableFilter(unsigned char aFlags, float a, float b);
    virtual bool Check();
};

// The path queries construct, assign and destroy locations through out-of-line calls.
extern void BSPathingLocation_ctor(BSPathingLocation*);
extern void BSPathingLocation_ctor_2(BSPathingLocation*, const BSPathingLocation&);
// The triangle constructor returns the new location for the following assignment.
extern BSPathingLocation* BSPathingLocation_ctor_ushort(BSPathingLocation*, const NiPoint3&, const BSNavmeshInfo*, unsigned short);
extern void BSPathingLocation_ctor_NiPoint3(BSPathingLocation*, const NiPoint3&, const BSPathingLocation&);
extern void BSPathingLocation_dtor(BSPathingLocation*);
extern BSPathingLocation& BSPathingLocation_operator_assign(BSPathingLocation*, const BSPathingLocation&);
extern bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(BSPathingLocation*, FindTriangleForLocationFilter&);  // ResolveNavMeshInfo
extern bool BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation*);  // ResolveNavMeshInfo
extern bool BSPathingLocation_GetFastNavMeshTriLocation(const BSPathingLocation*, BSFastNavmeshTriLocation&);  // GetFastNavMeshTriLocation
extern float BSPathingLocation_GetNavMeshHeightOffset(BSPathingLocation*);  // GetNavMeshHeightOffset
extern bool BSPathingLocation_HasNavMeshData(const BSPathingLocation*);  // HasNavMeshData

static inline bool IsWithinHeight(BSPathingLocation& location, float maxHeight)
{
    return BSPathingLocation_GetNavMeshHeightOffset(&location) < maxHeight;
}

class PathingLocation {
public:
    BSPathingLocation value;
    PathingLocation() { BSPathingLocation_ctor(&value); }
    PathingLocation(const PathingLocation& other) { BSPathingLocation_ctor_2(&value, other.value); }
    PathingLocation(const NiPoint3& at, const BSPathingLocation& base) { BSPathingLocation_ctor_NiPoint3(&value, at, base); }
    ~PathingLocation() { BSPathingLocation_dtor(&value); }
};

// Both MakePathingLocation overloads return a location in caller storage.
// The caller destroys that temporary after copying it.
class Pathing {
public:
    PathingLocation MakePathingLocation(const Actor*);
    PathingLocation MakePathingLocation(const NiPoint3&, TESObjectREFR*);
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};
extern TES* tes_2;

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
    BSFastNavmeshEdgeLocation() {}
};


class CombatNavmeshSearch;
class CombatPathingRequest;
class CombatPathingSearchPolicyStandard {
public:
    CombatNavmeshSearch* a;
    CombatPathingRequest* b;
    bool c0;
    bool c1;
    bool d;
    bool e;
    bool f;
    CombatPathingSearchPolicyStandard() : a(0), b(0), c0(false), c1(false), d(true), e(false), f(false) {}
    void Setup(Actor* apActor);
};

namespace CombatNavmeshUtilities {
class CheckStraightPathLineOfSightFilter {
public:
    CombatPathingSearchPolicyStandard policy;
    CheckStraightPathLineOfSightFilter(TESObjectREFR* apRef) { policy.Setup(AsActor(apRef)); }
};
struct CheckNavmeshLineOfSightFilter : FindMatchingEdgeFunctorUseHandles {
};
}

struct BSNavmeshRaycast {
    const BSFastNavmeshEdgeLocation& rStartLocation;
    const NiPoint3& rGoalLocation;
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& s, const NiPoint3& g) : rStartLocation(s), rGoalLocation(g) {}
};
extern bool BSNavmeshRaycast_Cast_CheckStraightPathLineOfSightFilter(BSNavmeshRaycast* self, FindMatchingEdgeFunctorUseHandles& arFindMatchingEdgeFunctor,
                          const CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter& arTraverseFunctor,
                          BSFastNavmeshEdgeLocation& arOutLocation);
extern bool BSNavmeshRaycast_Cast_CheckNavmeshLineOfSightFilter(BSNavmeshRaycast* self, FindMatchingEdgeFunctorUseHandles& arFindMatchingEdgeFunctor,
                          const CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter& arTraverseFunctor,
                          BSFastNavmeshEdgeLocation& arOutLocation);

static inline bool Cast(BSNavmeshRaycast& r, FindMatchingEdgeFunctorUseHandles& m,
                        const CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter& f, BSFastNavmeshEdgeLocation& o)
{
    return BSNavmeshRaycast_Cast_CheckStraightPathLineOfSightFilter(&r, m, f, o);
}
static inline bool Cast(BSNavmeshRaycast& r, FindMatchingEdgeFunctorUseHandles& m,
                        const CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter& f, BSFastNavmeshEdgeLocation& o)
{
    return BSNavmeshRaycast_Cast_CheckNavmeshLineOfSightFilter(&r, m, f, o);
}

namespace CombatNavmeshUtilities {
// All five queries include the full traversal test.
template <class Filter>
__forceinline bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arIntersection,
                                           const Filter& arFilter, FindMatchingEdgeFunctorUseHandles& arMatcher)
{
    bool clear = false;
    if (BSPathingLocation_ResolveNavMeshInfo(&arStart) && BSPathingLocation_HasNavMeshData(&arStart)) {
        BSFastNavmeshEdgeLocation start;
        start.navmesh = arStart.pNavMesh->navmesh;
        start.triangle = arStart.usTriangle;
        start.location = arStart.Location;
        BSNavmeshRaycast raycast(start, arEnd);
        start.edge = -1;
        BSFastNavmeshEdgeLocation hit;
        clear = Cast(raycast, arMatcher, arFilter, hit);
        if (hit.navmesh->triangles[hit.triangle].traversalFlags & 4) {
            hit.location.z = NiMax(hit.location.z, NiMin(arEnd.z, tes_2->GetWaterHeight(hit.location)));
        } else if (!clear) {
            hit.navmesh->ComputeTriangleZForLocation(hit.triangle, hit.location, hit.location.z);
        }
        BSPathingLocation location;
        BSPathingLocation_operator_assign(&arIntersection, *BSPathingLocation_ctor_ushort(&location, hit.location, BSNavmesh_QNavmeshInfo(hit.navmesh), hit.triangle));
        BSPathingLocation_dtor(&location);
    } else {
        BSPathingLocation_operator_assign(&arIntersection, arStart);
    }
    return clear;
}
__forceinline bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arIntersection,
                                           const CheckStraightPathLineOfSightFilter& arFilter)
{
    FindMatchingEdgeFunctorUseHandles matcher;
    return CheckNavmeshLineOfSight(arStart, arEnd, arIntersection, arFilter, matcher);
}
__forceinline bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arIntersection)
{
    CheckNavmeshLineOfSightFilter filter;
    return CheckNavmeshLineOfSight(arStart, arEnd, arIntersection, filter, filter);
}
}

// A clear path has no finite distance limit.
static __forceinline float GetLineOfSightDistanceSq(BSPathingLocation& arStart, const NiPoint3& arEnd,
                                                    BSPathingLocation& arIntersection,
                                                    const CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter& arFilter)
{
    float fDistanceSq = real_7f7fffff;
    if (!CombatNavmeshUtilities::CheckNavmeshLineOfSight(arStart, arEnd, arIntersection, arFilter)) {
        fDistanceSq = (arStart.Location - arIntersection.Location).SqrXYLength();
    }
    return fDistanceSq;
}
// The side lines end at a point built in SSE registers and passed by reference: it goes through an aligned
// temporary.
static __forceinline float GetLineOfSightDistanceSq(BSPathingLocation& arStart, __m128 end, BSPathingLocation& arIntersection,
                                                    const CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter& arFilter)
{
    __declspec(align(16)) NiPoint3A endLocation;
    Store(endLocation, end);
    return GetLineOfSightDistanceSq(arStart, endLocation, arIntersection, arFilter);
}
// A side line's start: a point built in SSE registers (stored aligned, as above) with the center start's navmesh data.
static inline PathingLocation MakeSidePathingLocation(__m128 location, const BSPathingLocation& arBase)
{
    __declspec(align(16)) NiPoint3A point;
    Store(point, location);
    return PathingLocation(point, arBase);
}

extern float fCombatPathingStraightPathRadiusMin_uValue_str;
extern float fCombatPathingStraightPathSideStartOffsetMult_uValue_str;
extern float fCombatPathingStraightPathSideEndOffsetMult_uValue_str;

class CombatUtilities {
public:
    static bool CheckStraightPathNavmesh(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation,
                                         float afMinDistance);
};

// src: PC_PDB_2019 0x1410b4a90
bool CombatUtilities::CheckStraightPathNavmesh(TESObjectREFR* apRef, const NiPoint3& arStartLocation,
                                               NiPoint3& arEndLocation, float afMinDistance)
{
    Actor* pActor = AsActor(apRef);
    PathingLocation startPathingLocation((pActor && pActor->data.Location == arStartLocation)
                                             ? BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor)
                                             : BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(arStartLocation, apRef));
    __declspec(align(16)) NiPoint3A moveVector;
    moveVector = arEndLocation - arStartLocation;
    moveVector.z = 0.0f;
    Unitize(moveVector);
    float fRadius = NiMax(pActor ? Actor_GetForwardLength(pActor) : TESObjectREFR_GetModelBoundSize(apRef), fCombatPathingStraightPathRadiusMin_uValue_str);
    float fWidth = NiMax(pActor ? Actor_GetWidth(pActor) * 0.5f : fRadius, fCombatPathingStraightPathRadiusMin_uValue_str);
    bool bResult = false;
    __declspec(align(16)) NiPoint3A extendedEndLocation = Add(Scale(moveVector, fRadius), arEndLocation);
    FindTriangleForLocationTraversableFilter filter(pActor ? Actor_GetTraversalFlags(pActor) : 3,
                                                    (pActor && IsFlyer(pActor)) ? real_7f7fffff : 180.0f, 64.0f);
    BSFastNavmeshTriLocation startTriangleLocation;
    if (BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&startPathingLocation.value, filter) && BSPathingLocation_GetFastNavMeshTriLocation(&startPathingLocation.value, startTriangleLocation) &&
        IsWithinHeight(startPathingLocation.value, filter.fMaxHeight)) {
        if (!(startTriangleLocation.navmesh->triangles[startTriangleLocation.triangle].traversalFlags & 4) ||
            (pActor && (Actor_FightsInWater(pActor) || Actor_GoesOverWater(pActor)))) {
            float fMinDistanceSq = afMinDistance < 0.0f ? real_7f7fffff
                                   : afMinDistance > 0.0f ? (fRadius + afMinDistance) * (fRadius + afMinDistance)
                                                          : 0.0f;
            PathingLocation intersection;
            PathingLocation intersectionLeft;
            PathingLocation intersectionRight;
            CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter losFilter(apRef);
            float fDistanceSq = GetLineOfSightDistanceSq(startPathingLocation.value, extendedEndLocation, intersection.value, losFilter);
            if (fDistanceSq >= fMinDistanceSq) {
                __declspec(align(16)) NiPoint3A vec;
                vec = arEndLocation - arStartLocation;
                vec = Cross(vec, NiPoint3::UNIT_Z);
                Unitize(vec);
                vec = Scale(vec, fWidth);
                __declspec(align(16)) NiPoint3A startOffset = Scale(Scale(moveVector, fRadius), fCombatPathingStraightPathSideStartOffsetMult_uValue_str);
                __declspec(align(16)) NiPoint3A endOffset = Scale(Scale(moveVector, fRadius), fCombatPathingStraightPathSideEndOffsetMult_uValue_str);
                PathingLocation startPathingLocationLeft =
                    MakeSidePathingLocation(
                        _mm_add_ps(LoadA(OffsetPoint(startPathingLocation.value.Location, vec)), Load(startOffset)),
                        startPathingLocation.value);
                float fDistanceLeftSq = GetLineOfSightDistanceSq(startPathingLocationLeft.value, Load(Sub(Sub(extendedEndLocation, vec), endOffset)),
                                                                 intersectionLeft.value, losFilter);
                if (fDistanceLeftSq >= fMinDistanceSq) {
                    PathingLocation startPathingLocationRight =
                        MakeSidePathingLocation(Load(Add(vec, startPathingLocation.value.Location, startOffset)), startPathingLocation.value);
                    float fDistanceRightSq = GetLineOfSightDistanceSq(startPathingLocationRight.value, Load(Sub(Add(extendedEndLocation, vec), endOffset)),
                                                                      intersectionRight.value, losFilter);
                    if (fDistanceRightSq >= fMinDistanceSq) {
                        float fDistanceSqMin = NiMin(NiMin(fDistanceSq, fDistanceLeftSq), fDistanceRightSq);
                        if (fDistanceSqMin < real_7f7fffff)
                            arEndLocation = Add(Scale(moveVector, NiMax(sqrtf(fDistanceSqMin) - fRadius, 0.0f)), arStartLocation);
                        PathingLocation intersection2;
                        bResult = CombatNavmeshUtilities::CheckNavmeshLineOfSight(intersection.value, arEndLocation, intersection2.value);
                        if (!bResult)
                            bResult = CombatNavmeshUtilities::CheckNavmeshLineOfSight(startPathingLocation.value, arEndLocation, intersection2.value);
                        arEndLocation = intersection2.value.Location;
                        arEndLocation.z += pActor ? Actor_GetFloatHeight(pActor) : 0.0f;
                    }
                }
            }
        }
    } else {
        bResult = true;
    }
    return bResult;
}
