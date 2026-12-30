// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "BSTArray_inst.h"
#include "havok_base.h"
#include <new>
#include "shared/CFilter.h"
#include "hknpCollisionTypes.h"

// @f4 0x14027bd40  shared/nvflex/utility.cpp:1839
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NVFlex_ValidateSpawnLocation {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class bhkPickData;
class bhkWorld {
public:
    bool PickObject(bhkPickData&);
};

class hknpBSWorld : public hkReferencedObject {
public:
    char worldData[0x6c0];
    void* m_userData;
    bhkWorld* GetWorld() const { return static_cast<bhkWorld*>(m_userData); }
};

struct hknpRayCastQueryResult {
    hkVector4 m_position;
    hkVector4 m_normal;
    char hitData[0x40];
};

class hknpCollisionQueryCollector;
class bhkPickData {
public:
    char npCastQuery[0x60];
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    unsigned int eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;

    bhkPickData(CFilter, const NiPoint3&, const NiPoint3&);
    __forceinline void GetNormal(NiPoint3& normal) const {
        normal.x = npResult.m_normal.getComponent(0).getReal();
        normal.y = npResult.m_normal.getComponent(1).getReal();
        normal.z = npResult.m_normal.getComponent(2).getReal();
    }
    float GetHitFraction() const;
};

namespace NVFlex {
namespace timer { class CPU; }

template <class Clock>
class Timer {
    const char* name;
    double start;
    bool paused;
public:
    Timer(const char*);
    ~Timer();
};

// src: PC_PDB_2019 0x14027bd40
void ValidateSpawnLocation(const hknpBSWorld* apWorld, NiPoint3 origin, NiPoint3& pos, NiPoint3& n)
{
    Timer<timer::CPU> t("PickObject");
    bhkWorld* world = apWorld ? apWorld->GetWorld() : 0;
    if (!world)
        return;

    CFilter filter = { 0x60000 };
    bhkPickData pd(filter, origin + n, pos);
    pd.CustomCollideLayers = 0x606;
    if (world->PickObject(pd)) {
        NiPoint3 hit = pd.GetHitFraction() * (pos - origin);
        NiPoint3 remaining;
        if (pd.GetHitFraction() > 0.75f)
            remaining = (pos - origin) * 0.25f;
        else
            remaining = (1.0f - pd.GetHitFraction()) * (pos - origin);

        NiPoint3 normal;
        pd.GetNormal(normal);
        NiPoint3 reflected = remaining - 2.0f * normal.Dot(remaining) * normal;
        pos = hit + reflected;
        n = reflected;
        n.Unitize();
        if (normal.Dot(n) < 0.2)
            n = normal;
    }
}
}
}   // namespace ns_NVFlex_ValidateSpawnLocation
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14027c150  shared/nvflex/utility.cpp:314
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_NVFlex_getMeshShape {
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility

namespace hknpShapeType
{
enum Enum : int;
}
struct FlexTriangleMesh;

static inline void SetPoint(NiPoint4& out, float x, float y, float z, float w)
{
    out.v.x = x;
    out.v.y = y;
    out.v.z = z;
    out.v.w = w;
}
static inline void CopyPoint(NiPoint4& out, const NiPoint4& src)
{
    SetPoint(out, src.v.x, src.v.y, src.v.z, src.v.w);
}

// One collision primitive as the solver takes it.
union FlexCollisionGeometry {
    struct
    {
        FlexTriangleMesh* mesh;
        float scale;
    } triangleMesh;
};

extern const float fHk2BSScaleSC_utility;

template <class T, class Allocator> static __forceinline T& At(BSTArray<T, Allocator>& array, uint32_t index)
{
    return static_cast<T*>(array.data)[index];
}
template <class T, class Allocator> static __forceinline void Add(BSTArray<T, Allocator>& array)
{
    BSTArrayAllocatorFunctor<Allocator> functor(&array);
    uint32_t index = array.AddUninitialized(functor, array.capacity, sizeof(T));
    if (index != 0xFFFFFFFF)
        new (&At(array, index)) T;
}

namespace NVFlex
{

namespace timer
{
class CPU;
}

// Measures the time spent in a scope.
template <class Clock> class Timer
{
  public:
    Timer(const char* name);
    ~Timer();

    char data[0x18];
};

class PinnedArrayAllocator
{
  public:
    void* data;
    uint32_t capacity;
};

struct Quaternion
{
    Quaternion() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    void Set(float a, float b, float c, float d)
    {
        x = a;
        y = b;
        z = c;
        w = d;
    }
    float x, y, z, w;
};

// Each collision object owns a range of bodies and a range of geometries.
struct CollisionObjectInfo
{
    int numGeometries;  // 00
    int numBodies;      // 04
    int geometryOffset; // 08
    int bodyOffset;     // 0C
};

static __forceinline void ConvertTransform(const hkTransformf& trans, NiPoint4& position,
                                           Quaternion& rotation)
{
    hkQuaternionf q;
    q.set(trans.getRotation());
    NiPoint3 centerPoint;
    centerPoint.x = trans.getTranslation().getComponent(0).getReal() * fHk2BSScaleSC_utility;
    centerPoint.y = trans.getTranslation().getComponent(1).getReal() * fHk2BSScaleSC_utility;
    centerPoint.z = trans.getTranslation().getComponent(2).getReal() * fHk2BSScaleSC_utility;
    SetPoint(position, centerPoint.x, centerPoint.y, centerPoint.z, 1.0f);
    rotation.Set(q.m_vec(0), q.m_vec(1), q.m_vec(2), q.m_vec(3));
    float inv = 1.0f / sqrtf(rotation.w * rotation.w + rotation.x * rotation.x + rotation.y * rotation.y +
                             rotation.z * rotation.z);
    rotation.x *= inv;
    rotation.y *= inv;
    rotation.z *= inv;
    rotation.w *= inv;
}

// src: PC_PDB_2019 0x14027c150
void getMeshShape(const hknpShape& s, FlexTriangleMesh* mesh, const hkTransformf& trans, float scale,
                  bool bodyIsInCache, CollisionObjectInfo& objectInfo,
                  BSTArray<FlexCollisionGeometry, PinnedArrayAllocator>& geometries,
                  BSTArray<NiPoint4, PinnedArrayAllocator>& aabbMins,
                  BSTArray<NiPoint4, PinnedArrayAllocator>& aabbMaxs,
                  BSTArray<NiPoint4, PinnedArrayAllocator>& positions,
                  BSTArray<Quaternion, PinnedArrayAllocator>& rotations,
                  BSTArray<NiPoint4, PinnedArrayAllocator>& prevPositions,
                  BSTArray<Quaternion, PinnedArrayAllocator>& prevRotations,
                  BSTArray<int, PinnedArrayAllocator>& offsets, BSTArray<int, PinnedArrayAllocator>& flags)
{
    Timer<timer::CPU> t("NVFlex::getMeshShape");

    int bodyIndex = objectInfo.bodyOffset + objectInfo.numBodies;
    int geometryIndex = objectInfo.geometryOffset + objectInfo.numGeometries;

    if (!bodyIsInCache)
    {
        Add(aabbMins);
        Add(aabbMaxs);
        Add(offsets);
        Add(positions);
        Add(rotations);
        Add(prevPositions);
        Add(prevRotations);
        At(offsets, bodyIndex) = geometryIndex;
    }

    NiPoint4 position;
    Quaternion rotation;
    ConvertTransform(trans, position, rotation);
    hkAabb aabb;
    s.calcAabb(trans, aabb);
    const hkQuadReal low = aabb.m_min.m_quad;
    const hkQuadReal high = aabb.m_max.m_quad;
    NiPoint3 lowerPoint, upperPoint;
    lowerPoint.x = hkVector4f(low).getComponent(0).getReal() * fHk2BSScaleSC_utility;
    lowerPoint.y = hkVector4f(low).getComponent(1).getReal() * fHk2BSScaleSC_utility;
    lowerPoint.z = hkVector4f(low).getComponent(2).getReal() * fHk2BSScaleSC_utility;
    upperPoint.x = hkVector4f(high).getComponent(0).getReal() * fHk2BSScaleSC_utility;
    upperPoint.y = hkVector4f(high).getComponent(1).getReal() * fHk2BSScaleSC_utility;
    upperPoint.z = hkVector4f(high).getComponent(2).getReal() * fHk2BSScaleSC_utility;
    SetPoint(At(aabbMins, bodyIndex), lowerPoint.x, lowerPoint.y, lowerPoint.z, 0.0f);
    SetPoint(At(aabbMaxs, bodyIndex), upperPoint.x, upperPoint.y, upperPoint.z, 0.0f);
    objectInfo.numBodies++;

    if (bodyIsInCache)
    {
        CopyPoint(At(prevPositions, bodyIndex), At(positions, bodyIndex));
        At(prevRotations, bodyIndex) = At(rotations, bodyIndex);
        CopyPoint(At(positions, bodyIndex), position);
        At(rotations, bodyIndex).Set(rotation.x, rotation.y, rotation.z, rotation.w);
    }
    else
    {
        Add(geometries);
        Add(flags);
        objectInfo.numGeometries++;

        FlexCollisionGeometry g;
        g.triangleMesh.mesh = mesh;
        g.triangleMesh.scale = scale;
        At(geometries, geometryIndex) = g;
        At(flags, bodyIndex) = 3;

        CopyPoint(At(positions, bodyIndex), position);
        CopyPoint(At(prevPositions, bodyIndex), position);
        At(rotations, bodyIndex) = rotation;
        At(prevRotations, bodyIndex) = rotation;
    }
}

} // namespace NVFlex
}   // namespace ns_NVFlex_getMeshShape
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
