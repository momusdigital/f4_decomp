// Functions of Umbra/DepthBuffer/BlockSpan in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1428fec50
namespace ns_Umbra_DepthBuffer_BlockSpan_1_bitmaskTestAll16 {
// The lane bit of each of the four lanes of a block row.
extern const __m128i xmm_00000008000000040000000200000001;

// A four-lane vector.
struct Vector4
{
    __m128 m_kValue;
    Vector4() {}
    Vector4(__m128 v) : m_kValue(v) {}
};

// A four-lane integer vector.
struct Vector4i
{
    __m128i m_kValue;
    Vector4i() {}
    Vector4i(__m128i v) : m_kValue(v) {}
};

// One span of four row vectors of the depth buffer.
struct BlockSpanRows
{
    const Vector4* m_pRows;  // 0x00

    Vector4 Umbra_DepthBuffer_BlockSpan_1_bitmaskTestAll16(const Vector4& arThreshold, const Vector4i& arMask) const;
};

// The lanes of the four rows that lie below the threshold and whose lane bit the mask holds:
// for each row r, the lanes where ((laneBits << 4r) & mask) == 0 keep (rows[r] < threshold), the others are 0.
Vector4 BlockSpanRows::Umbra_DepthBuffer_BlockSpan_1_bitmaskTestAll16(const Vector4& arThreshold, const Vector4i& arMask) const
{
    const __m128i kMask = arMask.m_kValue;
    const Vector4 kThr = arThreshold;
    const __m128i kLaneBits = xmm_00000008000000040000000200000001;
    const __m128i kZero = _mm_setzero_si128();
    Vector4 kResult;

    kResult.m_kValue = _mm_or_ps(
        _mm_or_ps(
            _mm_or_ps(
                _mm_andnot_ps(
                    _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(kLaneBits, 4), kMask), kZero)),
                    _mm_cmplt_ps(m_pRows[1].m_kValue, kThr.m_kValue)),
                _mm_andnot_ps(
                    _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(kLaneBits, 0), kMask), kZero)),
                    _mm_cmplt_ps(m_pRows[0].m_kValue, kThr.m_kValue))),
            _mm_andnot_ps(
                _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(kLaneBits, 8), kMask), kZero)),
                _mm_cmplt_ps(m_pRows[2].m_kValue, kThr.m_kValue))),
        _mm_andnot_ps(
            _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(kLaneBits, 12), kMask), kZero)),
            _mm_cmplt_ps(m_pRows[3].m_kValue, kThr.m_kValue)));

    return kResult;
}
}   // namespace ns_Umbra_DepthBuffer_BlockSpan_1_bitmaskTestAll16

// @f4 0x1428fed00
namespace ns_Umbra_DepthBuffer_BlockSpan_1_bitmaskTestAny16 {
struct UmbraBool4
{
    __m128 m_mask;
};

struct UmbraBlockSpan
{
    const float *m_depth;              // +0x00
    UmbraBool4 Umbra_DepthBuffer_BlockSpan_1_bitmaskTestAny16(const __m128& depth, const __m128i& masks) const;
};

extern const __m128i xmm_00000008000000040000000200000001;

// src: PC_PDB_2019 0x1428fed00
UmbraBool4 UmbraBlockSpan::Umbra_DepthBuffer_BlockSpan_1_bitmaskTestAny16(const __m128& depth, const __m128i& masks) const
{
    const __m128i m = masks;
    const __m128 d = depth;
    const __m128i bitmask = _mm_load_si128(&xmm_00000008000000040000000200000001);
    const __m128i z = _mm_setzero_si128();
    __m128 r1 = _mm_cmple_ps(d, _mm_load_ps(m_depth + 0x4));
    r1 = _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(bitmask, 4), m), z)), r1);
    __m128 r0 = _mm_cmple_ps(d, _mm_load_ps(m_depth + 0x0));
    r0 = _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(bitmask, 0), m), z)), r0);
    r0 = _mm_or_ps(r0, r1);
    __m128 r3 = _mm_cmple_ps(d, _mm_load_ps(m_depth + 0xC));
    __m128 r2 = _mm_cmple_ps(d, _mm_load_ps(m_depth + 0x8));
    r2 = _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(bitmask, 8), m), z)), r2);
    r3 = _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(bitmask, 12), m), z)), r3);
    r0 = _mm_or_ps(r0, r2);
    r0 = _mm_or_ps(r0, r3);
    UmbraBool4 result;
    result.m_mask = r0;
    return result;
}
}   // namespace ns_Umbra_DepthBuffer_BlockSpan_1_bitmaskTestAny16

// @f4 0x142911ce0
// Lowers each component of the first quadruple block to the matching component
// of the second block.  // src: reasoned name from the componentwise float min
void Umbra_DepthBuffer_BlockSpan_2_combineMin(__m128** destOwner, __m128** sourceOwner)
{
    __m128* dest = *destOwner;
    __m128* source = *sourceOwner;

    dest[0] = _mm_min_ps(dest[0], source[0]);
    dest[1] = _mm_min_ps(dest[1], source[1]);
    dest[2] = _mm_min_ps(dest[2], source[2]);
    dest[3] = _mm_min_ps(dest[3], source[3]);
    dest[4] = _mm_min_ps(dest[4], source[4]);
    dest[5] = _mm_min_ps(dest[5], source[5]);
    dest[6] = _mm_min_ps(dest[6], source[6]);
    dest[7] = _mm_min_ps(dest[7], source[7]);
}
