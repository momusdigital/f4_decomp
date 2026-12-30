// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCompressedMeshShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
extern "C"
{
    extern const __declspec(align(16)) int hkVector4fComparison_maskToComparison_hknpCompressedMeshShape[16 * 4];   // hkVector4fComparison_maskToComparison
}

// @f4 0x1415e7870  Havok/geometry/internal/algorithms/raycast/hkcdraycastcapsule.inl:24
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Comparison mask table of this object's Havok build: 16 entries of four lanes.

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCompressedMeshShape


// Ray query options (Havok 2014.1 hkcdRay.h).
// src: PDB 1.10.155
struct hkcdRayQueryFlags
{
    enum Enum
    {
        NO_FLAGS = 0,
        DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
        DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
        ENABLE_INSIDE_HITS = 1 << 2,
        ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 1 << 3
    };

    static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
    {
        // All lanes when the flag is set, none otherwise.
        out.set((hkVector4ComparisonMask::Mask)((hkUint32(-hkInt32(flags.get(flag))) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
    }
};

// Result of a ray cast: 0 for a miss, else a combination of the hit flags.
// src: PDB 1.10.155
struct hkcdRayCastResult
{
    enum Enum
    {
        NO_HIT = 0,
        BACK_FACE_HIT = 1,
        FRONT_FACE_HIT = 2,
        INSIDE_HIT = 4
    };

    __forceinline hkcdRayCastResult(hkUint32 value) : m_value(value) {}

    static __forceinline hkcdRayCastResult createMiss() { return hkcdRayCastResult(NO_HIT); }

    static __forceinline hkcdRayCastResult createOutsideHit() { return hkcdRayCastResult(FRONT_FACE_HIT); }
    static __forceinline hkcdRayCastResult createInsideHit() { return hkcdRayCastResult(INSIDE_HIT | BACK_FACE_HIT); }

    static __forceinline hkcdRayCastResult createSphereHit(hkVector4fComparisonParameter isInsideHit)
    {
        return hkcdRayCastResult((isInsideHit.getMask() & INSIDE_HIT) | BACK_FACE_HIT);
    }

    __forceinline hkBool32 isHit() const { return m_value; }

    hkUint32 m_value;
};

// src: PDB 1.10.155
enum hkcdRayCastCapsuleHitType
{
    HK_CD_RAY_CAPSULE_NONE = 0,
    HK_CD_RAY_CAPSULE_CAP0,
    HK_CD_RAY_CAPSULE_CAP1,
    HK_CD_RAY_CAPSULE_BODY
};

// Squared distance from a point to the segment [lineStart, lineEnd].
// src: PDB 1.10.155
__forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
    hkVector4f delta; delta.setSub(lineStart, lineEnd);
    hkVector4f origin; origin.setSub(lineStart, point);
    hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();

    // Clip the fraction (also handles a zero-length segment).
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection; projection.setSubMul(origin, delta, fraction);
    return projection.lengthSquared<3>();
}

// Parameters t and u of the closest points of the lines A + t * dA and B + u * dB.
// src: PDB 1.10.155
__forceinline hkBool32 hkcdClosestPointLineLine(hkVector4fParameter A, hkVector4fParameter dA, hkVector4fParameter B, hkVector4fParameter dB,
                                                hkSimdFloat32& t, hkSimdFloat32& u)
{
    hkVector4f d12; d12.setSub(B, A);
    hkSimdFloat32 R = dA.dot<3>(dB);

    hkSimdFloat32 S1 = dA.dot<3>(d12);
    hkSimdFloat32 S2 = dB.dot<3>(d12);

    hkSimdFloat32 D1 = dA.dot<3>(dA);
    hkSimdFloat32 D2 = dB.dot<3>(dB);

    hkSimdFloat32 numer = S1 * D2 - S2 * R;
    hkSimdFloat32 denom = D1 * D2 - R * R;

    hkSimdFloat32 epsilon = (D1 * D2 + R * R) * (hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>());

    // Parallel lines: t = 1.
    hkVector4fComparison mask = denom.greater(epsilon);
    t.setSelect(mask, numer / denom, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    u = (t * R - S2) / D2;

    return mask.anyIsSet();
}

// Ray against a sphere whose radius is in the w component of spherePosAndRadius.
// src: PDB 1.10.155
__forceinline hkcdRayCastResult hkcdRayCastSphere(const hkcdRay& ray, hkVector4fParameter spherePosAndRadius,
                                                  hkSimdFloat32* hitFractionInOut, hkVector4f* normalOut,
                                                  hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags)
{
    hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

    const hkVector4f& dir = ray.m_direction;
    hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
    hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

    hkSimdFloat32 a = dir.lengthSquared<3>();
    hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
    hkSimdFloat32 r2; r2.setMul(r, r);

    hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
    hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);

    hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
    hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

    hkSimdFloat32 d; d.setMul(-a, c);
    if (d.isLessZero())
    {
        return hkcdRayCastResult::createMiss();
    }

    hkSimdFloat32 dsqrt = d.sqrt();
    hkSimdFloat32 t0 = -dsqrt + offset;
    hkSimdFloat32 t1 = dsqrt + offset;

    hkVector4fComparison isInside = t0.lessZero();
    hkVector4fComparison pathSelect; pathSelect.setAnd(isInside, insideHits);

    hkSimdFloat32 t; t.setSelect(pathSelect, t1, t0);

    hkSimdFloat32 hitFraction = *hitFractionInOut;
    if (t.isLessZero() | t.isGreaterEqual(a * hitFraction))
    {
        return hkcdRayCastResult::createMiss();
    }

    t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
    hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
    hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
    n.normalize<3>();

    *normalOut = n;
    *hitFractionInOut = t;
    return hkcdRayCastResult::createSphereHit(pathSelect);
}

// src: PC_PDB_2019 0x1415e7870
hkcdRayCastResult hkcdRayCastCapsule(const hkcdRay& rayIn, hkVector4fParameter vertex0, hkVector4fParameter vertex1,
                                     hkSimdFloat32Parameter radius, hkSimdFloat32* __restrict fractionInOut,
                                     hkVector4f* __restrict normalOut, hkcdRayCastCapsuleHitType* __restrict hitTypeOut,
                                     hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags)
{
    hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);
    hkcdRay ray = rayIn;

    // A ray of zero length hits nothing.
    if (ray.m_direction.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
    {
        return hkcdRayCastResult::createMiss();
    }

    hkVector4f dB; dB.setSub(vertex1, vertex0);

    hkSimdFloat32 radiusSq = radius * radius;
    hkSimdFloat32 fraction = *fractionInOut;
    hkVector4fComparison isInverseRay; isInverseRay.set<hkVector4ComparisonMask::MASK_NONE>();
    hkSimdFloat32 invScale = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkVector4fComparison isInside;
    hkcdRayCastResult success = hkcdRayCastResult::createOutsideHit();

    {
        hkSimdFloat32 sToCylDistSq = hkcdPointSegmentDistanceSquared(ray.m_origin, vertex0, vertex1);
        isInside = sToCylDistSq.less(radiusSq);

        if (isInside.allAreSet())
        {
            // The origin is inside the capsule.
            success = hkcdRayCastResult::createInsideHit();
            if (!insideHits.allAreSet())
            {
                return hkcdRayCastResult::createMiss();
            }

            hkSimdFloat32 zero; zero.setZero();

            // Cast an inverted ray that ends at the original origin and starts outside the capsule.
            hkVector4f endPoint; endPoint.setAddMul(ray.m_origin, ray.m_direction, *fractionInOut);
            hkSimdFloat32 sToCylDistSq2 = hkcdPointSegmentDistanceSquared(endPoint, vertex0, vertex1);

            isInverseRay.set<hkVector4ComparisonMask::MASK_XYZW>();
            hkSimdFloat32 inRaySize = ray.m_direction.length<3>();

            hkSimdFloat32 invRayMaxSize = dB.length<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_4>() * radius;
            hkSimdFloat32 invRaySize; invRaySize.setMin(invRayMaxSize, inRaySize * (*fractionInOut));
            hkVector4fComparison isZeroLength = zero.equal(inRaySize);
            invScale.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(invRaySize, inRaySize);
            invScale.zeroIfTrue(isZeroLength);

            ray.m_direction.setMul(rayIn.m_direction, invScale);
            ray.m_direction.setNeg<3>(ray.m_direction);
            ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);

            fraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();

            // Both ray points are inside the capsule.
            if (sToCylDistSq2 < radiusSq)
            {
                return hkcdRayCastResult::createMiss();
            }
        }
    }

    // Closest points of the infinite ray and the infinite axis.
    hkSimdFloat32 infInfDistSquared;
    hkSimdFloat32 t, u;

    const hkVector4f dA = ray.m_direction;

    {
        hkcdClosestPointLineLine(ray.m_origin, dA, vertex0, dB, t, u);

        hkVector4f p, q;
        p.setAddMul(ray.m_origin, dA, t);
        q.setAddMul(vertex0, dB, u);
        hkVector4f diff; diff.setSub(p, q);
        infInfDistSquared = diff.lengthSquared<3>();

        if (infInfDistSquared > (radius * radius))
        {
            return hkcdRayCastResult::createMiss();
        }
    }

    hkSimdFloat32 axisLength;
    hkVector4f axis;
    hkSimdFloat32 ipT;
    {
        axis = dB;

        {
            hkSimdFloat32 axisLengthSqrd = axis.lengthSquared<3>();
            hkVector4fComparison mask = axisLengthSqrd.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());

            axisLength = axis.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
            axisLength.zeroIfFalse(mask);
            axis.zeroIfFalse(mask);
        }

        hkSimdFloat32 component = dA.dot<3>(axis);

        hkVector4f flatDir; flatDir.setAddMul(dA, axis, -component);

        hkSimdFloat32 flatDirLengthSquared3 = flatDir.lengthSquared<3>();

        // A ray parallel to the axis goes straight to the cap tests.
        hkVector4fComparison mask = flatDirLengthSquared3.equalZero();
        hkSimdFloat32 d = (radius * radius - infInfDistSquared) / flatDirLengthSquared3;

        ipT.setSelect(mask, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), t - d.sqrt());
    }

    if (ipT >= fraction)
    {
        return hkcdRayCastResult::createMiss();
    }

    hkSimdFloat32 ptHeight;
    hkSimdFloat32 pointAProj = vertex0.dot<3>(axis);

    hkVector4f intersectPt; intersectPt.setAddMul(ray.m_origin, ray.m_direction, ipT);

    hkSimdFloat32 ptProj = intersectPt.dot<3>(axis);
    ptHeight = ptProj - pointAProj;

    if (ipT.isGreaterEqualZero())
    {
        if (ptHeight.isGreaterZero() && ptHeight.isLess(axisLength))
        {
            hkVector4f projPtOnAxis;
            projPtOnAxis.setInterpolate(vertex0, vertex1, ptHeight / axisLength);
            hkVector4f normal; normal.setSub(intersectPt, projPtOnAxis);
            normal.normalize<3>();

            *normalOut = normal;

            hkSimdFloat32 invIpT; invIpT.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), ipT);
            invIpT.setMul(invIpT, invScale);
            fractionInOut->setSelect(isInverseRay, invIpT, ipT);

            *hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
            return success;
        }
    }

    // Cap tests
    {
        hkSimdFloat32 fromLocalProj = ray.m_origin.dot<3>(axis);
        hkSimdFloat32 projParam = fromLocalProj - pointAProj;

        hkVector4f fromPtProjAxis;
        fromPtProjAxis.setInterpolate(vertex0, vertex1, projParam / axisLength);

        hkVector4f axisToRayStart;
        axisToRayStart.setSub(ray.m_origin, fromPtProjAxis);

        if (ipT.isLessZero() && axisToRayStart.lengthSquared<3>().isGreater(radius * radius))
        {
            // The ray starts outside the infinite cylinder and points away from it.
            return hkcdRayCastResult::createMiss();
        }

        // The ray can hit only one cap: the side of the intersection point picks it.
        hkVector4f capEnd;
        hkVector4fComparison mask = ptHeight.lessEqualZero();
        capEnd.setSelect(mask, vertex0, vertex1);
        capEnd.setW(radius);

        if (hkcdRayCastSphere(ray, capEnd, &fraction, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
        {
            hkSimdFloat32 invFraction; invFraction.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), fraction);
            invFraction.setMul(invFraction, invScale);
            fractionInOut->setSelect(isInverseRay, invFraction, fraction);

            *hitTypeOut = mask.anyIsSet() ? HK_CD_RAY_CAPSULE_CAP0 : HK_CD_RAY_CAPSULE_CAP1;
            return success;
        }

        return hkcdRayCastResult::createMiss();
    }
}
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
