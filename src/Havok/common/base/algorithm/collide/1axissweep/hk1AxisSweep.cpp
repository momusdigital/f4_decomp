// Functions of Havok/common/base/algorithm/collide/1axissweep/hk1AxisSweep in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "havok_base.h"
#include "types/hkKeyPair.h"

// @f4 0x1419842a0  Havok/common/base/algorithm/collide/1axissweep/hk1AxisSweep.cpp:368
extern __m128i simdSignBit;
extern __m128i simdOne;

void hk1AxisSweep_AabbInt_set(__m128i* out, const __m128i* in, uint32_t value)
{
    __m128i lo = _mm_load_si128(in);
    __m128i hi = _mm_load_si128(in + 1);

    __m128i signLo = _mm_srai_epi32(lo, 31);
    __m128i signHi = _mm_srai_epi32(hi, 31);

    signLo = _mm_or_si128(signLo, simdSignBit);
    signHi = _mm_or_si128(signHi, simdSignBit);

    lo = _mm_xor_si128(signLo, lo);
    hi = _mm_xor_si128(signHi, hi);

    lo = _mm_srli_epi32(lo, 1);
    hi = _mm_srli_epi32(hi, 1);

    hi = _mm_add_epi32(hi, simdOne);

    lo = _mm_insert_epi16(lo, (int)value, 6);
    value >>= 16;
    lo = _mm_insert_epi16(lo, (int)value, 7);

    _mm_store_si128(out, lo);
    _mm_store_si128(out + 1, hi);
}

// @f4 0x141984300  Havok/common/base/algorithm/collide/1axissweep/hk1AxisSweep.cpp:171
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hk1AxisSweep_collide_hkPadSpu {
// src: rebuilt from the listing and PDB layouts; hk1AxisSweep.h / hk1AxisSweep.inl in the Havok 2014 SDK (AabbInt::getKey, yzDisjoint HK_FORCE_INLINE at hk1AxisSweep.h:44-60 / 88-98)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hk1AxisSweep;
class hk1AxisSweep
{
public:
    struct AabbInt;
    struct AabbInt : public hkAabbUint32
    {
        const unsigned int& getKey() const
        {
            const unsigned int* minP = m_min;
            return minP[3];
        }
        static __forceinline unsigned int yzDisjoint(const hk1AxisSweep::AabbInt& aabb, const hk1AxisSweep::AabbInt& other)
        {
            unsigned int yab = aabb.m_max[1] - other.m_min[1];
            unsigned int yba = other.m_max[1] - aabb.m_min[1];
            unsigned int zab = aabb.m_max[2] - other.m_min[2];
            unsigned int zba = other.m_max[2] - aabb.m_min[2];
            unsigned int combined = (yab | yba) | (zab | zba);
            return combined & 0x80000000;
        }
    };
    static int collide(hk1AxisSweep::AabbInt const * pa, int numA, hk1AxisSweep::AabbInt const * pb, int numB, hkKeyPair * __restrict pairsOut, int maxNumPairs, hkPadSpu<int> & numPairsSkipped);
};

template<int flip>
__forceinline hkKeyPair* hk1AxisSweep_appendPair(const hk1AxisSweep::AabbInt& aabb0, const hk1AxisSweep::AabbInt& aabb1, hkKeyPair* __restrict pairOut, const hkKeyPair* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    if (pairOut < end)
    {
        if (!flip)
        {
            pairOut->m_keyA = aabb0.getKey();
            pairOut->m_keyB = aabb1.getKey();
        }
        else
        {
            pairOut->m_keyA = aabb1.getKey();
            pairOut->m_keyB = aabb0.getKey();
        }
        pairOut++;
    }
    else
    {
        numPairsSkipped = numPairsSkipped.val() + 1;
    }
    return pairOut;
}

template<int flipKeys>
__forceinline hkKeyPair* hk1AxisSweep_scanList(const hk1AxisSweep::AabbInt& query, const hk1AxisSweep::AabbInt* __restrict sxyz, hkKeyPair* __restrict pairsOut, const hkKeyPair* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    unsigned int maxX = query.m_max[0];
    while (sxyz->m_min[0] <= maxX)
    {
        int ov0 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[0]);
        int ov1 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[1]);
        int ov2 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[2]);
        int ov3 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[3]);

        if (!((ov0 & ov1) & (ov2 & ov3)))
        {
            {
                if (!ov0)
                {
                    pairsOut = hk1AxisSweep_appendPair<flipKeys>(query, sxyz[0], pairsOut, end, numPairsSkipped);
                }
                if (!ov1)
                {
                    if (sxyz[1].m_min[0] <= maxX)
                    {
                        pairsOut = hk1AxisSweep_appendPair<flipKeys>(query, sxyz[1], pairsOut, end, numPairsSkipped);
                    }
                }
            }

            {
                if (!ov2)
                {
                    if (sxyz[2].m_min[0] <= maxX)
                    {
                        pairsOut = hk1AxisSweep_appendPair<flipKeys>(query, sxyz[2], pairsOut, end, numPairsSkipped);
                    }
                }
                if (!ov3)
                {
                    if (sxyz[3].m_min[0] <= maxX)
                    {
                        pairsOut = hk1AxisSweep_appendPair<flipKeys>(query, sxyz[3], pairsOut, end, numPairsSkipped);
                    }
                }
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}

int hk1AxisSweep::collide(hk1AxisSweep::AabbInt const * pa, int numA, hk1AxisSweep::AabbInt const * pb, int numB, hkKeyPair * __restrict pairsOut, int maxNumPairs, hkPadSpu<int> & numPairsSkipped)
{
    hkKeyPair* end = pairsOut + maxNumPairs;
    hkKeyPair* __restrict pairs = pairsOut;
    numPairsSkipped = 0;

    while (true)
    {
        if (pa->m_min[0] > pb->m_min[0])
        {
            if (numB-- <= 0) { break; }
            const bool flipKeys = true;
            pairs = hk1AxisSweep_scanList<flipKeys>(*pb, pa, pairs, end, numPairsSkipped);
            pb++;
        }
        else
        {
            if (numA-- <= 0) { break; }
            const bool dontflipKeys = false;
            pairs = hk1AxisSweep_scanList<dontflipKeys>(*pa, pb, pairs, end, numPairsSkipped);
            pa++;
        }
    }
    return int(pairs - pairsOut);
}
}   // namespace ns_hk1AxisSweep_collide_hkPadSpu
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419846d0  Havok/common/base/algorithm/collide/1axissweep/hk1AxisSweep.cpp:207
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hk1AxisSweep_collide_hkArray_hkContainerHeapAllocator {
// src: Havok 2013.2 hk1AxisSweep.cpp:38-102,206-233 (hk1AxisSweep_arrayAppendPair, hk1AxisSweep_arrayScanList, hk1AxisSweep::collide)
// src: Havok 2013.2 hk1AxisSweep.h (AabbInt::getKey, AabbInt::yzDisjoint HK_FORCE_INLINE)
// src: PC_PDB_2019 0x1419846d0 (signature, unit flags)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hk1AxisSweep;
class hk1AxisSweep
{
public:
    struct AabbInt;
    struct AabbInt : public hkAabbUint32
    {
        const unsigned int& getKey() const
        {
            const unsigned int* minP = m_min;
            return minP[3];
        }
        static __forceinline unsigned int yzDisjoint(const hk1AxisSweep::AabbInt& aabb, const hk1AxisSweep::AabbInt& other)
        {
            unsigned int yab = aabb.m_max[1] - other.m_min[1];
            unsigned int yba = other.m_max[1] - aabb.m_min[1];
            unsigned int zab = aabb.m_max[2] - other.m_min[2];
            unsigned int zba = other.m_max[2] - aabb.m_min[2];
            unsigned int combined = (yab | yba) | (zab | zba);
            return combined & 0x80000000;
        }
    };
    static void collide(const AabbInt* pa, int numA, const AabbInt* pb, int numB, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut);
};

template<int flip>
__forceinline void hk1AxisSweep_arrayAppendPair(const hk1AxisSweep::AabbInt& aabb0, const hk1AxisSweep::AabbInt& aabb1, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut)
{
    hkKeyPair& pairOut = pairsOut.expandOne();

    if (!flip)
    {
        pairOut.m_keyA = aabb0.getKey();
        pairOut.m_keyB = aabb1.getKey();
    }
    else
    {
        pairOut.m_keyA = aabb1.getKey();
        pairOut.m_keyB = aabb0.getKey();
    }
}

template<int flipKeys>
__forceinline void hk1AxisSweep_arrayScanList(const hk1AxisSweep::AabbInt& query, const hk1AxisSweep::AabbInt* __restrict sxyz, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut)
{
    unsigned int maxX = query.m_max[0];
    while (sxyz->m_min[0] <= maxX)
    {
        int ov0 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[0]);
        int ov1 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[1]);
        int ov2 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[2]);
        int ov3 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[3]);

        if (!((ov0 & ov1) & (ov2 & ov3)))
        {
            if (!ov0)
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[0], pairsOut);
            }
            if (!ov1 && (sxyz[1].m_min[0] <= maxX))
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[1], pairsOut);
            }

            if (!ov2 && (sxyz[2].m_min[0] <= maxX))
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[2], pairsOut);
            }
            if (!ov3 && (sxyz[3].m_min[0] <= maxX))
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[3], pairsOut);
            }
        }

        sxyz += 4;
    }
}

void hk1AxisSweep::collide(const AabbInt* pa, int numA, const AabbInt* pb, int numB, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut)
{
    while (true)
    {
        if (pa->m_min[0] > pb->m_min[0])
        {
            if (numB-- <= 0) { break; }
            hk1AxisSweep_arrayScanList<true>(*pb, pa, pairsOut);
            pb++;
        }
        else
        {
            if (numA-- <= 0) { break; }
            hk1AxisSweep_arrayScanList<false>(*pa, pb, pairsOut);
            pa++;
        }
    }
}
}   // namespace ns_hk1AxisSweep_collide_hkArray_hkContainerHeapAllocator
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141984bb0  Havok/common/base/algorithm/collide/1axissweep/hk1AxisSweep.cpp:236
int64_t hk1AxisSweep_collide(int64_t pa,int numA,int *pairsOut,int maxNumPairs,int *numPairsSkipped)
{
  uint32_t *value1;
  int *value2;
  uint32_t value3;
  int value4;
  int value5;
  int value6;
  int value7;
  int *value8;
  int *value9;
  uint32_t value10;
  int *value11;
  uint32_t value12;
  uint32_t value13;
  uint32_t value14;

  numA = numA + -1;
  value2 = pairsOut + (int64_t)maxNumPairs * 2;
  *numPairsSkipped = 0;
  value8 = pairsOut;
  if (0 < numA) {
    value9 = (int *)(pa + 0x18);
    do {
      value3 = value9[-2];
      if ((uint32_t)value9[2] <= value3) {
        value11 = value9 + 0xb;
        do {
          value4 = *value9;
          value5 = value9[-1];
          value7 = value9[-5];
          value6 = value9[-4];
          value10 = (value5 - value11[-8] | value4 - value11[-7] | value11[-3] - value6 |
                    value11[-4] - value7) & 0x80000000;
          value13 = (value4 - value11[1] | value11[5] - value6 | value11[4] - value7 | value5 - *value11)
                    & 0x80000000;
          value12 = (value5 - value11[8] | value4 - value11[9] | value11[0xd] - value6 |
                     value11[0xc] - value7) & 0x80000000;
          value14 = (value5 - value11[0x10] | value4 - value11[0x11] | value11[0x15] - value6 |
                     value11[0x14] - value7) & 0x80000000;
          if ((value10 & value14 & value12 & value13) == 0) {
            if (value10 == 0) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[-6];
                value8 = value8 + 2;
              }
              else {
                *numPairsSkipped = *numPairsSkipped + 1;
              }
            }
            if ((value13 == 0) && ((uint32_t)value11[-1] <= value3)) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[2];
                value8 = value8 + 2;
              }
              else {
                *numPairsSkipped = *numPairsSkipped + 1;
              }
            }
            if ((value12 == 0) && ((uint32_t)value11[7] <= value3)) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[10];
                value8 = value8 + 2;
              }
              else {
                *numPairsSkipped = *numPairsSkipped + 1;
              }
            }
            if ((value14 == 0) && ((uint32_t)value11[0xf] <= value3)) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[0x12];
                value8 = value8 + 2;
              }
              else {
                *numPairsSkipped = *numPairsSkipped + 1;
              }
            }
          }
          value11 = value11 + 0x20;
          value1 = (uint32_t *)(value11 - 9);
        } while (*value1 <= value3);
      }
      numA = numA + -1;
      value9 = value9 + 8;
    } while (0 < numA);
  }
  return ((int64_t)value8 - (int64_t)pairsOut) >> 3;
}

// @f4 0x141984dc0  Havok/common/base/algorithm/collide/1axissweep/hk1AxisSweep.cpp:260
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hk1AxisSweep_collide_hkArray_hkContainerHeapAllocator_2 {
// src: Havok 2013.2 hk1AxisSweep.cpp:38-102,259-273 (hk1AxisSweep_arrayAppendPair, hk1AxisSweep_arrayScanList, hk1AxisSweep::collide)
// src: Havok 2013.2 hk1AxisSweep.h (AabbInt::getKey, AabbInt::yzDisjoint HK_FORCE_INLINE)
// src: PC_PDB_2019 0x141984dc0 (signature, params pa/numA/pairsOut, unit flags)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hk1AxisSweep;
class hk1AxisSweep
{
public:
    struct AabbInt;
    struct AabbInt : public hkAabbUint32
    {
        const unsigned int& getKey() const
        {
            const unsigned int* minP = m_min;
            return minP[3];
        }
        static __forceinline unsigned int yzDisjoint(const hk1AxisSweep::AabbInt& aabb, const hk1AxisSweep::AabbInt& other)
        {
            unsigned int yab = aabb.m_max[1] - other.m_min[1];
            unsigned int yba = other.m_max[1] - aabb.m_min[1];
            unsigned int zab = aabb.m_max[2] - other.m_min[2];
            unsigned int zba = other.m_max[2] - aabb.m_min[2];
            unsigned int combined = (yab | yba) | (zab | zba);
            return combined & 0x80000000;
        }
    };
    static void collide(const AabbInt* pa, int numA, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut);
};

template<int flip>
__forceinline void hk1AxisSweep_arrayAppendPair(const hk1AxisSweep::AabbInt& aabb0, const hk1AxisSweep::AabbInt& aabb1, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut)
{
    hkKeyPair& pairOut = pairsOut.expandOne();

    if (!flip)
    {
        pairOut.m_keyA = aabb0.getKey();
        pairOut.m_keyB = aabb1.getKey();
    }
    else
    {
        pairOut.m_keyA = aabb1.getKey();
        pairOut.m_keyB = aabb0.getKey();
    }
}

template<int flipKeys>
__forceinline void hk1AxisSweep_arrayScanList(const hk1AxisSweep::AabbInt& query, const hk1AxisSweep::AabbInt* __restrict sxyz, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut)
{
    unsigned int maxX = query.m_max[0];
    while (sxyz->m_min[0] <= maxX)
    {
        int ov0 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[0]);
        int ov1 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[1]);
        int ov2 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[2]);
        int ov3 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[3]);

        if (!((ov0 & ov1) & (ov2 & ov3)))
        {
            if (!ov0)
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[0], pairsOut);
            }
            if (!ov1 && (sxyz[1].m_min[0] <= maxX))
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[1], pairsOut);
            }

            if (!ov2 && (sxyz[2].m_min[0] <= maxX))
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[2], pairsOut);
            }
            if (!ov3 && (sxyz[3].m_min[0] <= maxX))
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[3], pairsOut);
            }
        }

        sxyz += 4;
    }
}

void hk1AxisSweep::collide(const AabbInt* pa, int numA, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut)
{
    while (--numA > 0)    // this iterates numA-1
    {
        hk1AxisSweep_arrayScanList<false>(*pa, pa + 1, pairsOut);
        pa++;
    }
}
}   // namespace ns_hk1AxisSweep_collide_hkArray_hkContainerHeapAllocator_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141985280  Havok/common/base/algorithm/collide/1axissweep/hk1AxisSweep.cpp:312
// src: PC_PDB_2019 0x141985280

class hkRadixSort {
public:
    struct SortData32 {
        union {
            hkUint32 m_key;
            hkUint8 m_keys[4];
        };
        hkUint32 m_userData;
    };

    static void __cdecl sort32(SortData32* data, int numData, SortData32* buffer);
};

class hk1AxisSweep {
public:
    struct AabbInt : public hkAabbUint32 {
    };

    static void __cdecl sortAabbs(
        AabbInt* aabbs,
        int size,
        hkArrayBase<hkRadixSort::SortData32>& sortArray,
        hkArrayBase<AabbInt>& sortedAabbs);
};

void __cdecl hk1AxisSweep::sortAabbs(
    AabbInt* aabbs,
    int size,
    hkArrayBase<hkRadixSort::SortData32>& sortArray,
    hkArrayBase<AabbInt>& sortedAabbs)
{
    const int paddedSize = (size + 3) & ~3;
    for (int i = 0; i < paddedSize; ++i) {
        hkRadixSort::SortData32& sd = sortArray[i];
        const hkUint32 minX = aabbs[i].m_min[0];
        sd.m_userData = i;
        sd.m_key = minX;
    }
    hkRadixSort::sort32(sortArray.begin(), paddedSize, reinterpret_cast<hkRadixSort::SortData32*>(sortedAabbs.begin()));
    for (int i = 0; i < size; ++i) {
        const hkUint32 idx = sortArray[i].m_userData;
        hkString::memCpy16<sizeof(AabbInt)>(&sortedAabbs[i], &aabbs[idx]);
    }
    hkString::memCpy16(aabbs, sortedAabbs.begin(), static_cast<int>((size * sizeof(AabbInt)) >> 4));
}

// @f4 0x1419853e0  Havok/common/base/algorithm/collide/1axissweep/hk1AxisSweep.cpp:40
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hk1AxisSweep_arrayAppendPair_1(int64_t aabb0,int64_t aabb1,int64_t *pairsOut)
{
  uint32_t *value1;

  if (*(uint32_t *)(pairsOut + 1) == (*(uint32_t *)((int64_t)pairsOut + 0xc) & 0x3fffffff)) {
    hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(pairsOut), (uint64_t)(8));
  }
  value1 = (uint32_t *)(*pairsOut + (int64_t)(int)pairsOut[1] * 8);
  *(int *)(pairsOut + 1) = (int)pairsOut[1] + 1;
  *value1 = *(uint32_t *)(aabb1 + 0xc);
  value1[1] = *(uint32_t *)(aabb0 + 0xc);
  return;
}

// @f4 0x141985450  Havok/common/base/algorithm/collide/1axissweep/hk1AxisSweep.cpp:40
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hk1AxisSweep_arrayAppendPair_0(int64_t aabb0,int64_t aabb1,int64_t *pairsOut)
{
  uint32_t *value1;

  if (*(uint32_t *)(pairsOut + 1) == (*(uint32_t *)((int64_t)pairsOut + 0xc) & 0x3fffffff)) {
    hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(pairsOut), (uint64_t)(8));
  }
  value1 = (uint32_t *)(*pairsOut + (int64_t)(int)pairsOut[1] * 8);
  *(int *)(pairsOut + 1) = (int)pairsOut[1] + 1;
  *value1 = *(uint32_t *)(aabb0 + 0xc);
  value1[1] = *(uint32_t *)(aabb1 + 0xc);
  return;
}

// @f4 0x1419854c0  Havok/common/base/algorithm/collide/1axissweep/hk1AxisSweep.cpp:57
namespace ns_hk1AxisSweep_arrayScanList_1 {
class hk1AxisSweep {
public:
  struct AabbInt : hkAabbUint32 {
    hkUint32 getKey() const {
      return *reinterpret_cast<const hkUint32 *>(m_expansionMin);
    }
    hkUint32 yzDisjoint(const AabbInt &other) const {
      return ((m_max[1] - other.m_min[1]) | (m_max[2] - other.m_min[2]) |
              (other.m_max[1] - m_min[1]) | (other.m_max[2] - m_min[2])) &
             0x80000000u;
    }
    void addPair(const AabbInt &other, hkArray<hkKeyPair> &out) const {
      hkKeyPair &pair = out.expandOne();
      pair.m_keyA = getKey();
      pair.m_keyB = other.getKey();
    }
  };
};

template <int Flip>
void hk1AxisSweep_arrayScanList(const hk1AxisSweep::AabbInt &,
                                const hk1AxisSweep::AabbInt *__restrict,
                                hkArray<hkKeyPair> &);
// src: PC_PDB_2019 0x1419854c0
template <>
void hk1AxisSweep_arrayScanList<1>(const hk1AxisSweep::AabbInt &query,
                                   const hk1AxisSweep::AabbInt *__restrict sxyz,
                                   hkArray<hkKeyPair> &pairsOut) {
  const hkUint32 maxX = query.m_max[0];
  while (sxyz[0].m_min[0] <= maxX) {
    hkUint32 d0 = query.yzDisjoint(sxyz[0]), d1 = query.yzDisjoint(sxyz[1]);
    hkUint32 d2 = query.yzDisjoint(sxyz[2]), d3 = query.yzDisjoint(sxyz[3]);
    if (!(d0 & d1 & d2 & d3)) {
      if (!d0)
        sxyz[0].addPair(query, pairsOut);
      if (!d1 && sxyz[1].m_min[0] <= maxX)
        sxyz[1].addPair(query, pairsOut);
      if (!d2 && sxyz[2].m_min[0] <= maxX)
        sxyz[2].addPair(query, pairsOut);
      if (!d3 && sxyz[3].m_min[0] <= maxX)
        sxyz[3].addPair(query, pairsOut);
    }
    sxyz += 4;
  }
}
}   // namespace ns_hk1AxisSweep_arrayScanList_1

// @f4 0x141985960  Havok/common/base/algorithm/collide/1axissweep/hk1AxisSweep.cpp:108
namespace ns_hk1AxisSweep_scanList_1 {
struct AabbInt
{
    uint32_t minX;
    int32_t minY;
    int32_t minZ;
    uint32_t key;
    uint32_t maxX;
    int32_t maxY;
    int32_t maxZ;
    uint32_t pad;
};


struct PadSpuInt
{
    int m_storage;
};

static inline uint32_t overlapYZ(const AabbInt& query, const AabbInt& box)
{
    return ((query.maxY - box.minY) | (query.maxZ - box.minZ) | (box.maxY - query.minY) | (box.maxZ - query.minZ)) & 0x80000000;
}

hkKeyPair* hk1AxisSweep_scanList_1(const AabbInt& query, const AabbInt* __restrict sxyz, hkKeyPair* __restrict pairsOut, const hkKeyPair* __restrict end, PadSpuInt& numPairsSkipped)
{
    uint32_t qMaxX = query.maxX;
    if (sxyz[0].minX <= qMaxX)
    {
        do
        {
            uint32_t c0 = overlapYZ(query, sxyz[0]);
            uint32_t c1 = overlapYZ(query, sxyz[1]);
            uint32_t c2 = overlapYZ(query, sxyz[2]);
            uint32_t c3 = overlapYZ(query, sxyz[3]);
            if ((c0 & c1 & c2 & c3) == 0)
            {
                if (c0 == 0)
                {
                    if (pairsOut < end)
                    {
                        pairsOut->m_keyA = sxyz[0].key;
                        pairsOut->m_keyB = query.key;
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped.m_storage++;
                    }
                }
                if (c1 == 0 && sxyz[1].minX <= qMaxX)
                {
                    if (pairsOut < end)
                    {
                        pairsOut->m_keyA = sxyz[1].key;
                        pairsOut->m_keyB = query.key;
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped.m_storage++;
                    }
                }
                if (c2 == 0 && sxyz[2].minX <= qMaxX)
                {
                    if (pairsOut < end)
                    {
                        pairsOut->m_keyA = sxyz[2].key;
                        pairsOut->m_keyB = query.key;
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped.m_storage++;
                    }
                }
                if (c3 == 0 && sxyz[3].minX <= qMaxX)
                {
                    if (pairsOut < end)
                    {
                        pairsOut->m_keyA = sxyz[3].key;
                        pairsOut->m_keyB = query.key;
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped.m_storage++;
                    }
                }
            }
            sxyz += 4;
        } while (sxyz[0].minX <= qMaxX);
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweep_scanList_1

// @f4 0x141985ce0  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerTempAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerTempAllocator_s_alloc;
}

struct AabbInt {
    char bytes[0x20];
};

struct Array {
    AabbInt* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141985ce0 (hkArray<hk1AxisSweep::AabbInt,hkContainerTempAllocator>::hkArray<hk1AxisSweep::AabbInt,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_hk1AxisSweep_AabbInt_hkContainerTempAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    AabbInt* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(AabbInt);
        data = (AabbInt*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(AabbInt);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerTempAllocator_ctor

// @f4 0x141985de0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141985de0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerTempAllocator_dtor

// @f4 0x141985e40  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRadixSort_SortData32_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141985e40)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkRadixSort_SortData32_hkContainerTempAllocator_dtor

// @f4 0x141985ea0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkKeyPair_expandOne {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141985ea0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkKeyPair>;
}   // namespace ns_hkArrayBase_hkKeyPair_expandOne

// @f4 0x141985ef0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141985ef0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x141985f50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkRadixSort_SortData32_hkContainerTempAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x141985f50)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkRadixSort_SortData32_hkContainerTempAllocator

// @f4 0x141985fb0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkKeyPair_hkContainerHeapAllocator_expandOne {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_hkKeyPair_hkContainerHeapAllocator_expandOne(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_hkKeyPair_hkContainerHeapAllocator_expandOne
