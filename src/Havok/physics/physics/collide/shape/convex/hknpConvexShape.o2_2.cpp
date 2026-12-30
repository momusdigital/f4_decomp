// Functions of Havok/physics/physics/collide/shape/convex/hknpConvexShape in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpConvexShape
#include "f4_common.h"
#include "hkcdRay.h"

// @f4 0x141653830  Havok/geometry/internal/algorithms/raycast/hkcdraycastconvex.inl:18
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpConvexShape

// HK_QUADINT_0123, the four consecutive plane indices of the first batch.
extern __declspec(align(16)) const hkIntVector g_intVectorConstants_5_0;

// Only the inside-hit flag is used while clipping against convex planes.
struct hkcdRayQueryFlags
{
    enum Enum : int
    {
        ENABLE_INSIDE_HITS = 1 << 2
    };

    // Turns one flag into a comparison: all lanes set when it is present.
    static void extractFlag(unsigned int flags, Enum flag, hkVector4fComparison& out)
    {
        const unsigned int mask = (0u - (flags & flag)) >> 4 & 0xf;
        out.set((hkVector4ComparisonMask::Mask)mask);
    }
};

// Outcome of a ray cast: zero on a miss, otherwise a hit with an inside-hit bit.
struct hkcdRayCastResult
{
    unsigned int m_value;

    explicit hkcdRayCastResult(unsigned int value) : m_value(value) {}

    static hkcdRayCastResult create(hkVector4fComparison isHit, hkVector4fComparison isInsideHit)
    {
        return hkcdRayCastResult(isHit.getMask() & ((isInsideHit.getMask() & 4) | 2));
    }

    static hkcdRayCastResult createMiss()
    {
        return hkcdRayCastResult(0);
    }
};

static_assert(sizeof(hkcdRayCastResult) == 4, "Ray result");
static_assert(sizeof(hkcdRay) == 48, "Ray with inverse direction");
static_assert(sizeof(hkFlags<hkcdRayQueryFlags::Enum, unsigned int>) == 4, "Ray flags");

// Clip against the last four planes first, then the forward batches.
// src: PC_PDB_2019 0x141653830
hkcdRayCastResult hkcdRayCastConvex(
    const hkcdRay& ray,
    const hkVector4f* __restrict planeEquations,
    int numPlaneEquations,
    const hkSimdFloat32& shiftPlanes,
    hkSimdFloat32* __restrict fractionInOut,
    hkVector4f* __restrict normalOut,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> flags)
{
    hkVector4fComparison insideHits;
    hkcdRayQueryFlags::extractFlag(flags.get(), hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

    hkIntVector bestNrm0;
    bestNrm0.setZero();
    hkIntVector bestNrm1;
    bestNrm1.setZero();
    hkVector4f vLambda0;
    hkVector4f vLambda1;
    vLambda0.setConstant<HK_QUADREAL_MINUS1>();
    vLambda1.setConstant<HK_QUADREAL_2>();

    // w is one so the plane equations are evaluated as dot products in four dimensions.
    hkVector4f vFrom;
    hkVector4f vTo;
    {
        const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        vFrom.setXYZ_W(ray.m_origin, one);
        vTo.setAddMul(ray.m_origin, ray.m_direction, *fractionInOut);
        vTo.setXYZ_W(vTo, one);
    }

    // The main loop reads four planes at a time, so the leftovers are done first.
    hkIntVector crtIdx;
    hkVector4f planes0;
    hkVector4f planes1;
    hkVector4f planes2;
    hkVector4f planes3;
    {
        int n = numPlaneEquations - 4;
        crtIdx.set(n, n + 1, n + 2, n + 3);

        planes0 = planeEquations[n + 0];
        planes1 = planeEquations[n + 1];
        planes2 = planeEquations[n + 2];
        planes3 = planeEquations[n + 3];
    }

    hkIntVector nextIdx = g_intVectorConstants_5_0;

    const int lastBatchIndex = numPlaneEquations - 4;
    int batchIndex = 0;
    while (true)
    {
        // Distances from the ray start and end to the four planes.
        hkVector4f dStart;
        hkVector4f dEnd;
        hkVector4Util::dot4_1vs4(vFrom, planes0, planes1, planes2, planes3, dStart);
        hkVector4Util::dot4_1vs4(vTo, planes0, planes1, planes2, planes3, dEnd);

        dStart.setSub(dStart, shiftPlanes);
        dEnd.setSub(dEnd, shiftPlanes);

        // Intersection fraction with each plane; a zero denominator is expected.
        hkVector4f vLambda;
        vLambda.setSub(dStart, dEnd);
        vLambda.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(dStart, vLambda);

        const hkVector4fComparison ds_ge_0 = dStart.greaterEqualZero();
        const hkVector4fComparison de_ge_0 = dEnd.greaterEqualZero();

        hkVector4fComparison notColliding;
        notColliding.setAnd(ds_ge_0, de_ge_0);
        if (notColliding.anyIsSet())
        {
            return hkcdRayCastResult::createMiss();
        }

        // Entry fraction
        {
            hkVector4fComparison cmp;
            cmp.setAnd(ds_ge_0, vLambda0.less(vLambda));
            cmp.setAndNot(cmp, de_ge_0);

            vLambda0.setSelect(cmp, vLambda, vLambda0);
            bestNrm0.setSelect(cmp, crtIdx, bestNrm0);
        }

        // Exit fraction
        {
            hkVector4fComparison cmp;
            cmp.setAnd(de_ge_0, vLambda1.greater(vLambda));
            cmp.setAndNot(cmp, ds_ge_0);

            vLambda1.setSelect(cmp, vLambda, vLambda1);
            bestNrm1.setSelect(cmp, crtIdx, bestNrm1);
        }

        if (batchIndex >= lastBatchIndex)
            break;

        planes0 = planeEquations[batchIndex + 0];
        planes1 = planeEquations[batchIndex + 1];
        planes2 = planeEquations[batchIndex + 2];
        planes3 = planeEquations[batchIndex + 3];

        hkIntVector four;
        four.splatImmediate32<4>();
        crtIdx = nextIdx;
        nextIdx.setAddU32(nextIdx, four);
        batchIndex += 4;
    }

    const hkSimdFloat32 lambda0 = vLambda0.horizontalMax<4>();
    const hkSimdFloat32 lambda1 = vLambda1.horizontalMin<4>();

    const hkVector4fComparison isInside = lambda0.lessZero();
    hkVector4fComparison pathSelect;
    pathSelect.setAnd(isInside, insideHits);

    hkSimdFloat32 lambda;
    lambda.setSelect(pathSelect, lambda1, lambda0);
    hkIntVector bestNrm;
    bestNrm.setSelect(pathSelect, bestNrm1, bestNrm0);

    fractionInOut->mul(lambda);

    // Select the entering plane, or the exit plane for an enabled inside hit.
    {
        hkVector4f nvLambda1;
        nvLambda1.setNeg<4>(vLambda1);
        hkVector4f vLambda;
        vLambda.setSelect(pathSelect, nvLambda1, vLambda0);
        const int bestNrmIndex = bestNrm.getComponentAtVectorMax(vLambda);
        *normalOut = planeEquations[bestNrmIndex];
    }

    // A hit needs lambda1 >= lambda0 >= 0 outside, or a selected exit fraction inside.
    hkVector4fComparison inter0;
    inter0.setAnd(lambda1.greaterEqual(lambda0), lambda0.greaterEqualZero());
    const hkVector4fComparison inter1 = lambda1.notEqual(hkSimdFloat32::getConstant<HK_QUADREAL_2>());

    hkVector4fComparison inter;
    inter.setSelect(pathSelect, inter1, inter0);
    return hkcdRayCastResult::create(inter, pathSelect);
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")
