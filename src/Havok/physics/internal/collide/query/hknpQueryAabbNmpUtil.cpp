// Functions of Havok/physics/internal/collide/query/hknpQueryAabbNmpUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "types/hknpQueryAabbNmpUtil.h"

// @f4 0x1417c4590  Havok/physics/internal/collide/query/hknpQueryAabbNmpUtil.cpp:28
namespace ns_hknpQueryAabbNmpUtil_resetNmp {
extern __m128 g_vectorfConstants_33_m128_f32_0;

struct hkAabb {
    __m128 unk00;
    __m128 unk10;
};

void hknpQueryAabbNmpUtil_resetNmp(hkAabb* nmp) {
    __m128 a = g_vectorfConstants_33_m128_f32_0;
    __m128i mask = _mm_setzero_si128();
    nmp->unk10 = a;
    mask = _mm_insert_epi16(mask, 0x8000, 1);
    __m128 b = _mm_castsi128_ps(_mm_shuffle_epi32(mask, 0));
    nmp->unk00 = _mm_xor_ps(b, nmp->unk10);
}
}   // namespace ns_hknpQueryAabbNmpUtil_resetNmp

// @f4 0x1417c45c0  Havok/physics/internal/collide/query/hknpQueryAabbNmpUtil.cpp:45
struct Bounds
{
    float lower[4];
    float upper[4];
};

bool hknpQueryAabbNmpUtil_checkNmpStillValid(const Bounds* inner, const Bounds* outer, uint8_t* counter)
{
    __m128 innerUpper = _mm_load_ps(inner->upper);
    __m128 outerLower = _mm_load_ps(outer->lower);
    uint32_t count = *counter;
    __m128 upperOk = _mm_cmple_ps(innerUpper, _mm_load_ps(outer->upper));
    __m128 lowerOk = _mm_cmple_ps(outerLower, _mm_load_ps(inner->lower));
    __m128 combined = _mm_and_ps(upperOk, lowerOk);

    if ((_mm_movemask_ps(combined) & 7) == 7 && count != 0)
    {
        uint8_t remaining = (uint8_t)count;
        --remaining;
        *counter = remaining;
        return true;
    }

    *counter = 0xff;
    return false;
}

// @f4 0x1417c4600  Havok/physics/internal/collide/query/hknpQueryAabbNmpUtil.cpp:33
// src: PC_PDB_2019 0x1417c4600


unsigned int hknpQueryAabbNmpUtil::checkOverlapWithNmp(const hkAabb& queryAabb, const hkAabb& targetAabb, hkAabb* nmpInOut)
{
	return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(targetAabb, *nmpInOut);
}

// @f4 0x1417c4670  Havok/physics/internal/collide/query/hknpQueryAabbNmpUtil.cpp:23
extern __m128 g_vectorfConstants_33_m128_f32_0;

void hknpQueryAabbNmpUtil_clearNmp(__m128* out)
{
    __m128 v = g_vectorfConstants_33_m128_f32_0;
    __m128i mask = _mm_setzero_si128();
    out[0] = v;
    mask = _mm_insert_epi16(mask, 0x8000, 1);
    __m128 shuffled = _mm_castsi128_ps(_mm_shuffle_epi32(mask, 0));
    out[1] = _mm_xor_ps(shuffled, out[0]);
}

// @f4 0x1417c46a0  Havok/physics/internal/collide/query/hknpQueryAabbNmpUtil.cpp:38
namespace ns_hknpQueryAabbNmpUtil_calcTIMWithNmp {
struct Vec
{
    __m128 first;
    __m128 second;
};

__m128* hknpQueryAabbNmpUtil_calcTIMWithNmp(__m128* result, const Vec* innerAabb, const Vec* nmpOuterAabb)
{
    __m128* out = result;
    __m128 xmm0 = nmpOuterAabb->second;
    __m128 xmm2 = innerAabb->first;
    xmm0 = _mm_sub_ps(xmm0, innerAabb->second);
    xmm2 = _mm_sub_ps(xmm2, nmpOuterAabb->first);
    xmm2 = _mm_min_ps(xmm2, xmm0);
    __m128 xmm1 = xmm2;
    __m128 xmm0copy = xmm2;
    xmm1 = _mm_shuffle_ps(xmm1, xmm2, 0x55);
    xmm0copy = _mm_shuffle_ps(xmm0copy, xmm2, 0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xaa);
    xmm1 = _mm_min_ps(xmm1, xmm0copy);
    xmm2 = _mm_min_ps(xmm2, xmm1);
    *out = xmm2;
    return out;
}
}   // namespace ns_hknpQueryAabbNmpUtil_calcTIMWithNmp

// @f4 0x1417c46e0  Havok/common/base/types/geometry/aabb/hkAabbUtil.inl:173
namespace ns_hkAabbUtil_calcMinGap {
struct Vec
{
    __m128 first;
    __m128 second;
};

__m128* hkAabbUtil_calcMinGap(__m128* result, const Vec* innerAabb, const Vec* outerAabb)
{
    __m128* out = result;
    __m128 ma = outerAabb->second;
    __m128 xmm2 = innerAabb->first;
    ma = _mm_sub_ps(ma, innerAabb->second);
    xmm2 = _mm_sub_ps(xmm2, outerAabb->first);
    xmm2 = _mm_min_ps(xmm2, ma);
    __m128 xmm1 = xmm2;
    __m128 xmm0copy = xmm2;
    xmm1 = _mm_shuffle_ps(xmm1, xmm2, 0x55);
    xmm0copy = _mm_shuffle_ps(xmm0copy, xmm2, 0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xaa);
    xmm1 = _mm_min_ps(xmm1, xmm0copy);
    xmm2 = _mm_min_ps(xmm2, xmm1);
    *out = xmm2;
    return out;
}
}   // namespace ns_hkAabbUtil_calcMinGap
