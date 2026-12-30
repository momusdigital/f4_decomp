// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCompressedMeshShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415e8300  Havok/geometry/internal/algorithms/raycast/hkcdraycastsphere.inl:63
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_ACC_RAYCAST")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
// hkcdRayCastSphere  // src: PC_PDB_2019 0x1415e8300
// Written after the Havok 2014.1.0 SDK (Geometry/Internal/Algorithms/RayCast/hkcdRayCastSphere.h and .inl).
// Casts a ray against a sphere (centre and radius in one vector): solves the quadratic around the point of the ray line
// nearest to the sphere, picks the far hit instead of the near one when the ray starts inside and inside hits are
// enabled, rejects hits behind the origin or beyond the current hit fraction, and otherwise stores the hit fraction and
// the outward normal and reports a back-face hit (with the inside flag when it started inside).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCompressedMeshShape   // this unit's float comparison mask table, as the shared header asks
#define HKMASKALIGN_SPECIAL_MEMBERS   // the table is 16-byte aligned, as the SDK declares it

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h
#define HK_ACC_RAYCAST HK_ACC_MID

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h (the members used); a private stand-in until include/ has
// the methods
struct hkcdRay
{
    const hkVector4f& getDirection() const { return m_direction; }

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h; a private stand-in until include/ has the struct
struct hkcdRayQueryFlags
{
    enum Enum
    {
        NO_FLAGS = 0,
        DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
        DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
        ENABLE_INSIDE_HITS = 1 << 2,
        ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 1 << 3,
    };

    static void isFlagSet(hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
    {
        out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
    }
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h; a private stand-in until include/ has the struct
struct hkcdRayCastResult
{
    enum Enum
    {
        NO_HIT = 0,
        BACK_FACE_HIT = 1 << 0,
        FRONT_FACE_HIT = 1 << 1,
        INSIDE_HIT = 1 << 2
    };

    hkcdRayCastResult() {}
    hkcdRayCastResult(Enum e) { m_value = (hkUint32)e; }
    explicit hkcdRayCastResult(int i) { m_value = (hkUint32)i; }

    hkUint32 m_value;
};

hkcdRayCastResult hkcdRayCastSphere(const hkcdRay& ray, const hkVector4f& spherePosAndRadius, hkSimdReal* __restrict hitFractionInOut, hkVector4f* __restrict normalOut, hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags)
{
    hkVector4fComparison insideHits;
    hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

    const hkVector4f dir = ray.getDirection();
    hkVector4f rayToSphere;
    rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
    hkSimdReal offset = -dir.dot<3>(rayToSphere);

    hkSimdReal a = dir.lengthSquared<3>();
    hkSimdReal r = spherePosAndRadius.getComponent<3>();
    hkSimdReal r2;
    r2.setMul(r, r);

    hkSimdReal projFrac;
    projFrac.setDiv<HK_ACC_RAYCAST, HK_DIV_SET_MAX>(offset, a);
    hkVector4f projectedVector;
    projectedVector.setMul(dir, projFrac);

    hkVector4f cr;
    cr.setAdd(projectedVector, rayToSphere);
    hkSimdReal c;
    c.setSub(cr.lengthSquared<3>(), r2);

    hkSimdReal d;
    d.setMul(-a, c);
    if (d.isLessZero())
    {
        return hkcdRayCastResult::NO_HIT;
    }

    hkSimdReal dsqrt = d.sqrt();
    hkSimdReal t0 = -dsqrt + offset;
    hkSimdReal t1 = dsqrt + offset;

    hkVector4fComparison isInside = t0.lessZero();
    hkVector4fComparison isInsideHit;
    isInsideHit.setAnd(isInside, insideHits);

    hkSimdReal t;
    t.setSelect(isInsideHit, t1, t0);

    hkSimdReal hitFraction = *hitFractionInOut;
    if (t.isLessZero() | t.isGreaterEqual(a * hitFraction))
    {
        return hkcdRayCastResult::NO_HIT;
    }

    t.setDiv<HK_ACC_RAYCAST, HK_DIV_IGNORE>(t, a);
    hkVector4f hitPoint;
    hitPoint.setAddMul(ray.m_origin, ray.getDirection(), t);
    hkVector4f n;
    n.setSub(hitPoint, spherePosAndRadius);
    n.normalize<3>();

    *hitFractionInOut = t;
    *normalOut = n;
    int isInsideHitMask = isInsideHit.getMask();

    return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_ACC_RAYCAST")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
