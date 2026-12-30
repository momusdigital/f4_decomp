// Functions of Havok/common/base/types/geometry/aabb16/hkAabb16 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkAabb16.h"

// @f4 0x141915f10  Havok/common/base/types/geometry/aabb16/hkAabb16.cpp:16
struct Bounds16 {
    __m128i values;
};

void hkAabb16_setExtents(Bounds16* result, const Bounds16* aabbsIn, int numAabbsIn)
{
    __m128i minimum = aabbsIn[0].values;
    __m128i maximum = minimum;
    if (numAabbsIn > 1) {
        ++aabbsIn;
        uint64_t n = static_cast<uint32_t>(numAabbsIn - 1);
        do {
            minimum = _mm_min_epi16(minimum, aabbsIn->values);
            maximum = _mm_max_epi16(maximum, aabbsIn->values);
            ++aabbsIn;
        } while (--n != 0);
    }
    result->values = maximum;
    _mm_store_sd(reinterpret_cast<double*>(&result->values), _mm_castsi128_pd(minimum));
}

// @f4 0x141915f50  Havok/common/base/types/geometry/aabb16/hkAabb16.cpp:43
typedef uint16_t hkUint16;


// The center of a 16-bit AABB: (min + max) / 2 per coordinate, in the low four words.
static inline __m128i centerOf(const hkAabb16& aabb)
{
    const __m128i a = _mm_load_si128(reinterpret_cast<const __m128i*>(&aabb));
    return _mm_srli_epi16(_mm_adds_epu16(_mm_shuffle_epi32(a, 0xfe), a), 1);
}

// Sets this to the bounding box of the centers of the numAabbsIn boxes (at least one).
// src: PC_PDB_2019 0x141915f50
void hkAabb16::setExtentsOfCenters(const hkAabb16* aabbsIn, int numAabbsIn)
{
    __m128i mi = centerOf(aabbsIn[0]);
    __m128i ma = mi;
    for (int i = 1; i < numAabbsIn; i++)
    {
        const __m128i c = centerOf(aabbsIn[i]);
        mi = _mm_min_epi16(mi, c);
        ma = _mm_max_epi16(ma, c);
    }
    _mm_store_sd(reinterpret_cast<double*>(m_min), _mm_castsi128_pd(mi));
    _mm_store_sd(reinterpret_cast<double*>(m_max), _mm_castsi128_pd(ma));
}

// @f4 0x141915fb0  Havok/common/base/math/vector/sse/hksseintvector.inl:976
void hkIntVector_setPermutation_9011(__m128i* dest, const __m128i* v)
{
    __m128i value = _mm_shuffle_epi32(*v, 0xfe);
    _mm_store_si128(dest, value);
}

// @f4 0x141915fc0  Havok/common/base/math/vector/sse/hksseintvector.inl:812
void hkIntVector_setShiftRight16_1(__m128i* dest, const __m128i* a)
{
    __m128i value = _mm_load_si128(a);
    value = _mm_srli_epi16(value, 1);
    _mm_store_si128(dest, value);
}

// @f4 0x141915fd0  Havok/common/base/math/vector/sse/hksseintvector.inl:733
void hkIntVector_setAddSaturateU16(uint16_t* dest, const uint16_t* a, const uint16_t* b)
{
    __m128i va = _mm_load_si128((const __m128i*)a);
    __m128i vb = _mm_load_si128((const __m128i*)b);
    _mm_store_si128((__m128i*)dest, _mm_adds_epu16(va, vb));
}
