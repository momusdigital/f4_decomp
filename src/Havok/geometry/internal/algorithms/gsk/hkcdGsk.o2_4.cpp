// Functions of Havok/geometry/internal/algorithms/gsk/hkcdGsk in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x1415165b0  Havok/geometry/internal/algorithms/gsk/hkcdGskImpl.inl:383
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PC_PDB_2019 0x1415165b0
#define HK_DISABLE_MATH_CONSTRUCTORS


// src: PC_PDB_2019 (class, members, offsets and size 0xc0)
class hkcdGskBase
{
protected:
    // src: REASONED, based on the three return values and simplex updates.
    enum NextCase
    {
        NEXT_POINT_TRIANGLE = 0,
        NEXT_PENETRATION = 1,
        NEXT_EDGE_EDGE = 2
    };

    // PDB signature uses PEIAVhkVector4f for the three restricted pointers.
    NextCase _processEdgeTriangle(hkVector4f* __restrict vertexA, hkVector4f* __restrict vertexB,
                                  unsigned int comingFromEdgeEdge, hkVector4f* __restrict supportOut);
    // src: REASONED, inline the common classification and simplex updates.
    __forceinline NextCase classifyEdgeTriangle(hkVector4f* __restrict vertexA, hkVector4f* __restrict vertexB,
                                                unsigned int comingFromEdgeEdge, hkVector4f* __restrict supportOut);

    hkVector4f m_checkTriangleDots;      // 0x00
    hkPadSpu<int> m_lastDimB;            // 0x10
    hkcdVertex m_verticesA[4];           // 0x20
    hkcdVertex m_verticesBinA[4];        // 0x60
    hkVector4f m_support;                // 0xa0
    hkVector4f m_closestPointOnEdgeA;    // 0xb0
};

// src: REASONED, compare the two changes relative to their old triangle dots.
template <int First, int Second>
static inline bool closerToFirstEdge(hkVector4Parameter oldDots, hkVector4Parameter newDots)
{
    const hkSimdReal oldDot0 = oldDots.getComponent<First>();
    const hkSimdReal oldDot1 = oldDots.getComponent<Second>();
    const hkSimdReal dd0 = newDots.getComponent<First>() - oldDot0;
    const hkSimdReal dd1 = newDots.getComponent<Second>() - oldDot1;
    return dd0 * oldDot1 > dd1 * oldDot0;
}

// src: SDK hkSimdFloat32::setClamped, including its behavior on unordered inputs.
static __forceinline void setClamped(hkSimdReal& result, hkSimdRealParameter x, hkSimdRealParameter lower, hkSimdRealParameter upper)
{
    const hkQuadFloat32 mask = _mm_cmplt_ps(x.m_real, upper.m_real);
    const hkQuadFloat32 capped = _mm_andnot_ps(mask, upper.m_real);
    const hkQuadFloat32 value = _mm_and_ps(mask, x.m_real);
    result.m_real = _mm_max_ps(lower.m_real, _mm_or_ps(capped, value));
}

static __forceinline hkSimdReal reciprocalDeterminant(hkSimdRealParameter arg)
{
    hkSimdReal value;
    value.m_real = hkMath::quadReciprocal(arg.m_real);
    return value;
}

static __forceinline hkSimdReal sumXYZ(hkVector4Parameter v)
{
    return v.horizontalAdd<3>();
}

// src: PC_PDB_2019 hkcdClosestPointSegmentSegment. Return the squared separation.
static __forceinline hkSimdReal hkcdClosestPointSegmentSegment(const hkVector4& A, const hkVector4& dA, const hkVector4& B, const hkVector4& dB)
{
    hkVector4 d12; d12.setSub(B, A);
    // Q14: Form the component products before reducing the three coordinates.
    hkVector4 prodR; prodR.setMul(dA, dB);
    const hkSimdReal R = sumXYZ(prodR);
    hkVector4 prodS1; prodS1.setMul(dA, d12);
    const hkSimdReal S1 = sumXYZ(prodS1);
    hkVector4 prodS2; prodS2.setMul(dB, d12);
    // Reduce (dB * d12) as (x + y) + z. The Y broadcast uses the same
    // aligned vector for both operands of the shuffle.
    const hkSimdReal S2 = hkSimdReal::convert(_mm_add_ps(
        _mm_add_ps(
            _mm_shuffle_ps(prodS2.m_quad, prodS2.m_quad, _MM_SHUFFLE(0, 0, 0, 0)),
            _mm_shuffle_ps(_mm_load_ps(prodS2.m_quad.m128_f32),
                           _mm_load_ps(prodS2.m_quad.m128_f32), _MM_SHUFFLE(1, 1, 1, 1))),
        _mm_shuffle_ps(prodS2.m_quad, prodS2.m_quad, _MM_SHUFFLE(2, 2, 2, 2))));
    hkVector4 prodD1; prodD1.setMul(dA, dA);
    const hkSimdReal D1 = sumXYZ(prodD1);
    hkVector4 prodD2; prodD2.setMul(dB, dB);
    const hkSimdReal D2 = sumXYZ(prodD2);
    const hkSimdReal eps = hkSimdReal::getConstant<HK_QUADREAL_EPS>();
    hkSimdReal denom = D1 * D2 - R * R;
    denom.setMax(denom, eps);
    const hkSimdReal invDenom = reciprocalDeterminant(denom);
    hkSimdReal invD2; invD2.setReciprocal(D2);
    hkSimdReal invD1; invD1.setReciprocal(D1);
    hkSimdReal rInvD1 = R; rInvD1.mul(invD1);
    hkSimdReal s1InvD1 = S1; s1InvD1.mul(invD1);
    hkSimdReal t = S1 * D2; t.subMul(S2, R);
    setClamped(t, t, hkSimdReal::getConstant<HK_QUADREAL_0>(), denom);
    t = t * invDenom;
    t.setSelect(denom.lessEqual(eps), hkSimdReal::getConstant<HK_QUADREAL_1>(), t);
    hkSimdReal u = t * (R * invD2); u.sub(S2 * invD2);
    u.setClampedZeroOne(u);
    t = u * rInvD1 + s1InvD1;
    t.setClampedZeroOne(t);
    hkVector4 closestA; closestA.setAddMul(A, dA, t);
    hkVector4 closestB; closestB.setAddMul(B, dB, u);
    hkVector4 diff; diff.setSub(closestA, closestB);
    return diff.dot<3>(diff);
}

__forceinline hkcdGskBase::NextCase hkcdGskBase::classifyEdgeTriangle(hkVector4f* __restrict vertexA, hkVector4f* __restrict vertexB,
                                                        unsigned int comingFromEdgeEdge,
                                                        hkVector4f* __restrict supportOut)
{
    hkVector4Parameter va0 = vertexA[0];
    if (comingFromEdgeEdge)
    {
        hkVector4 normal;
        const hkVector4 b2 = vertexB[2];
        hkVector4 edge0; edge0.setSub(vertexB[1], b2);
        hkVector4 edge1; edge1.setSub(vertexB[0], b2);
        normal.setCross(edge0, edge1);

        hkVector4 diff0; diff0.setSub(va0, vertexB[0]);
        hkVector4 diff1; diff1.setSub(vertexA[1], vertexB[0]);
        const hkSimdReal dot0 = diff0.dot<3>(normal);
        const hkSimdReal dot1 = diff1.dot<3>(normal);
        const hkSimdReal dot0Sqrd = dot0 * dot0;
        const hkSimdReal dot1Sqrd = dot1 * dot1;

        if ((dot0 * dot1).isLessZero())
        {
            const hkSimdReal a = dot0 / (dot0 - dot1);
            hkVector4 pointOnSurface; pointOnSurface.setInterpolate(va0, vertexA[1], a);

            hkVector4 ab; ab.setSub(vertexB[1], vertexB[0]);
            hkVector4 ac; ac.setSub(b2, vertexB[0]);
            hkVector4 n; n.setCross(ab, ac);
            hkVector4 pb; pb.setSub(vertexB[1], pointOnSurface);
            hkVector4 pa; pa.setSub(vertexB[0], pointOnSurface);
            hkVector4 pc; pc.setSub(vertexB[2], pointOnSurface);
            hkVector4 an, bn, cn;
            hkVector4Util::cross_3vs1(pa, pb, pc, n, an, bn, cn);
            hkVector4 dots;
            hkVector4Util::dot3_3vs3(cn, pb, an, pc, bn, pa, dots);
            hkVector4 zero; zero.setZero();
            if (dots.greater(zero).allAreSet(hkVector4ComparisonMask::MASK_XYZ))
            {
                return NEXT_PENETRATION;
            }
        }
        else
        {
            hkVector4 closerVertexA; closerVertexA.setSelect(dot0Sqrd.less(dot1Sqrd), va0, vertexA[1]);

            const hkVector4 vb1 = vertexB[1];
            const hkVector4 vb2 = vertexB[2];
            hkVector4 e0; e0.setSub(vb2, vb1);
            hkVector4 e1; e1.setSub(vertexB[0], vb2);
            hkVector4 e2; e2.setSub(vb1, vertexB[0]);
            normal.setCross(e0, e1);
            hkVector4 d0; d0.setSub(closerVertexA, vb1);
            hkVector4 d1; d1.setSub(closerVertexA, vb2);
            hkVector4 d2; d2.setSub(closerVertexA, vertexB[0]);
            hkVector4 c0; c0.setCross(d0, e0);
            hkVector4 c1; c1.setCross(d1, e1);
            hkVector4 c2; c2.setCross(d2, e2);
            hkVector4 checkDots;
            hkVector4Util::dot3_3vs3(c0, normal, c1, normal, c2, normal, checkDots);
            hkVector4 zero; zero.setZero();
            const int mask = checkDots.less(zero).getMask(hkVector4ComparisonMask::MASK_XYZ);

            if (mask == hkVector4ComparisonMask::MASK_XYZ)
            {
                hkVector4 aToB; aToB.setSub(m_verticesA[0], m_verticesBinA[0]);
                if (aToB.dot<3>(normal).isLessZero())
                {
                    normal.setNeg<4>(normal);
                    hkMath::swap(vertexB[0], vertexB[1]);
                    checkDots.setPermutation<hkVectorPermutation::YXZW>(checkDots);
                }
            }
            m_checkTriangleDots = checkDots;
            *supportOut = normal;
            if (mask == hkVector4ComparisonMask::MASK_XYZ)
            {
                vertexA[0] = closerVertexA;
                return NEXT_POINT_TRIANGLE;
            }
        }

        hkVector4 edgeA; edgeA.setSub(vertexA[1], va0);
        hkSimdReal distSqr0 = hkcdClosestPointSegmentSegment(va0, edgeA, b2, edge0);
        hkSimdReal distSqr1 = hkcdClosestPointSegmentSegment(va0, edgeA, b2, edge1);

        vertexB[0].setSelect(distSqr1.less(distSqr0), vertexB[0], vertexB[1]);
        vertexB[1] = b2;
        return NEXT_EDGE_EDGE;
    }

    hkVector4 normal = *supportOut;
    hkVector4 diff0; diff0.setSub(vertexA[0], vertexB[0]);
    hkVector4 diff1; diff1.setSub(vertexA[1], vertexB[0]);
    const hkVector4 oldDots = m_checkTriangleDots;
    const hkSimdReal dot0 = diff0.dot<3>(normal);
    const hkSimdReal dot1 = diff1.dot<3>(normal);
    if ((dot0 * dot1).isLessZero())
    {
        hkSimdReal denom; denom.setSub(dot0, dot1);
        hkSimdReal a = dot0; a.div(denom);
        hkVector4 pointOnSurface; pointOnSurface.setInterpolate(va0, vertexA[1], a);

        hkVector4 ab; ab.setSub(vertexB[1], vertexB[0]);
        hkVector4 ac; ac.setSub(vertexB[2], vertexB[0]);
        hkVector4 n; n.setCross(ab, ac);
        hkVector4 pb; pb.setSub(vertexB[1], pointOnSurface);
        hkVector4 pa; pa.setSub(vertexB[0], pointOnSurface);
        hkVector4 pc; pc.setSub(vertexB[2], pointOnSurface);
        hkVector4 an, bn, cn;
        hkVector4Util::cross_3vs1(pa, pb, pc, n, an, bn, cn);
        hkVector4 dots;
        hkVector4Util::dot3_3vs3(cn, pb, an, pc, bn, pa, dots);
        hkVector4 zero; zero.setZero();
        if (dots.greater(zero).allAreSet(hkVector4ComparisonMask::MASK_XYZ))
        {
            return NEXT_PENETRATION;
        }
    }

    const hkVector4 b1 = vertexB[1];
    const hkVector4 b2 = vertexB[2];
    hkVector4 e0; e0.setSub(b2, b1);
    hkVector4 e1; e1.setSub(vertexB[0], b2);
    hkVector4 e2; e2.setSub(b1, vertexB[0]);
    // Q14: Reuse each YZX edge permutation for the corresponding point-edge cross product.
    hkVector4 e0Rot; e0Rot.m_quad = _mm_shuffle_ps(e0.m_quad, e0.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 e1Rot; e1Rot.m_quad = _mm_shuffle_ps(e1.m_quad, e1.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 e2Rot; e2Rot.m_quad = _mm_shuffle_ps(e2.m_quad, e2.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 triangleNormal; triangleNormal.setCross(e0, e1);
    hkVector4 d0; d0.setSub(vertexA[1], b1);
    hkVector4 d1; d1.setSub(vertexA[1], b2);
    hkVector4 d2; d2.setSub(vertexA[1], vertexB[0]);
    hkVector4 d0Rot; d0Rot.m_quad = _mm_shuffle_ps(d0.m_quad, d0.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 c0; c0.setMul(d0, e0Rot);
    c0.subMul(e0, d0Rot);
    c0.m_quad = _mm_shuffle_ps(c0.m_quad, c0.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 d1Rot; d1Rot.m_quad = _mm_shuffle_ps(d1.m_quad, d1.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 c1; c1.setMul(d1, e1Rot);
    c1.subMul(e1, d1Rot);
    c1.m_quad = _mm_shuffle_ps(c1.m_quad, c1.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 d2Rot; d2Rot.m_quad = _mm_shuffle_ps(d2.m_quad, d2.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 c2; c2.setMul(d2, e2Rot);
    c2.subMul(e2, d2Rot);
    c2.m_quad = _mm_shuffle_ps(c2.m_quad, c2.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4Util::dot3_3vs3(c0, triangleNormal, c1, triangleNormal, c2, triangleNormal, m_checkTriangleDots);
    const hkVector4& newDots = m_checkTriangleDots;
    hkVector4 zero; zero.setZero();
    const int mask = newDots.less(zero).getMask(hkVector4ComparisonMask::MASK_XYZ);

    if (mask == hkVector4ComparisonMask::MASK_XYZ)
    {
        vertexA[0] = vertexA[1];
        return NEXT_POINT_TRIANGLE;
    }
    if (mask == hkVector4ComparisonMask::MASK_YZ)
    {
        vertexB[0] = vertexB[2];
    }
    else if (mask == hkVector4ComparisonMask::MASK_XZ)
    {
        // These cases share the same second-vertex update.
        goto replaceSecond;
    }
    else if (mask == hkVector4ComparisonMask::MASK_XY)
    {
        // Keep the current pair of B vertices.
    }
    else if (mask == hkVector4ComparisonMask::MASK_X)
    {
        const hkSimdReal oldDot0 = oldDots.getComponent<1>();
        const hkSimdReal oldDot1 = oldDots.getComponent<2>();
        const hkSimdReal dd0 = newDots.getComponent<1>() - oldDot0;
        const hkSimdReal dd1 = newDots.getComponent<2>() - oldDot1;
        if (!(dd0 * oldDot1 > dd1 * oldDot0))
        {
            vertexB[1] = vertexB[2];
        }
    }
    else if (mask == hkVector4ComparisonMask::MASK_Y)
    {
        const hkSimdReal oldDot0 = oldDots.getComponent<2>();
        const hkSimdReal oldDot1 = oldDots.getComponent<0>();
        const hkSimdReal dd0 = newDots.getComponent<2>() - oldDot0;
        const hkSimdReal dd1 = newDots.getComponent<0>() - oldDot1;
        if (dd0 * oldDot1 > dd1 * oldDot0)
        {
            vertexB[0] = vertexB[2];
        }
    }
    else if (mask == hkVector4ComparisonMask::MASK_Z)
    {
        if (closerToFirstEdge<0, 1>(oldDots, newDots))
        {
        replaceSecond:
            vertexB[1] = vertexB[2];
        }
        else
        {
            vertexB[0] = vertexB[2];
        }
    }
    else
    {
        vertexB[0] = vertexB[2];
    }
    return NEXT_EDGE_EDGE;
}

hkcdGskBase::NextCase hkcdGskBase::_processEdgeTriangle(hkVector4f* __restrict vertexA, hkVector4f* __restrict vertexB,
                                                      unsigned int comingFromEdgeEdge,
                                                      hkVector4f* __restrict supportOut)
{
    return classifyEdgeTriangle(vertexA, vertexB, comingFromEdgeEdge, supportOut);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
