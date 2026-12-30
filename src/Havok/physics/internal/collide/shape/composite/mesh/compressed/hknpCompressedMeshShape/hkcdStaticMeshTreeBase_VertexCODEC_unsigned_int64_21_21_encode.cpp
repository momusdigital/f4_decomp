#include "f4_common.h"
#include "hkPlanarPrelude.h"

extern const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern const hkVector4f g_vectorfConstants_3_m128_f32_0;

// src: PC_PDB_2019 0x1415e3bd0
struct hkcdStaticMeshTreeBase
{
    template <typename T, int XBITS, int YBITS>
    struct VertexCODEC
    {
        static void encode(const hkAabb& aabb, const hkVector4f& vertex, T& output);
    };
};

template <typename T, int XBITS, int YBITS>
void hkcdStaticMeshTreeBase::VertexCODEC<T, XBITS, YBITS>::encode(const hkAabb& aabb, const hkVector4f& vertex, T& output)
{
    hkVector4f delta;
    delta.setSub(aabb.m_max, aabb.m_min);
    delta.setMax(delta, g_vectorfConstants_2_m128_f32_0);

    hkVector4f invDelta;
    invDelta.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(delta);

    hkVector4f offset;
    offset.setSub(vertex, aabb.m_min);

    hkVector4f fractions;
    fractions.setMul(offset, invDelta);
    {
        const __m128 one = g_vectorfConstants_3_m128_f32_0.m_quad;
        const __m128 lt = _mm_cmplt_ps(fractions.m_quad, one);
        const __m128 clamped = _mm_or_ps(_mm_and_ps(fractions.m_quad, lt), _mm_andnot_ps(lt, one));
        fractions.m_quad = _mm_max_ps(_mm_setzero_ps(), clamped);
    }

    hkVector4f p = fractions;
    const unsigned __int64 x = (unsigned __int64)(p(0) * float((1 << XBITS) - 1) + 0.5f);
    const unsigned __int64 y = (unsigned __int64)(p(1) * float((1 << YBITS) - 1) + 0.5f);
    const unsigned __int64 z = (unsigned __int64)(p(2) * float((1 << (64 - XBITS - YBITS)) - 1) + 0.5f);
    output = (((z << YBITS) | y) << XBITS) | x;
}

template void hkcdStaticMeshTreeBase::VertexCODEC<unsigned __int64, 21, 21>::encode(const hkAabb& aabb, const hkVector4f& vertex, unsigned __int64& output);
