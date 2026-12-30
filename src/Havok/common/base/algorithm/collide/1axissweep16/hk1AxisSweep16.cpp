// Functions of Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16 in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"
#include <xmmintrin.h>
#include "shared/KeyPair.h"
#include "shared/ValueBuffer.h"
#include "hkAabb16.h"

// @f4 0x1419e28e0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkRadixSort_SortData16 {
struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkRadixSort_SortData16(hkMemoryAllocator* object, int& reqNumInOut)
{
    int scaled = reqNumInOut * 4;
    void* result = object->bufAlloc(&scaled);
    reqNumInOut = scaled / 4;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkRadixSort_SortData16

// @f4 0x1419e2920  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkAabb16 {
class hkMemoryAllocator {
public:
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);   // src: reasoned (slot 3)

    template <class T> T* _bufAlloc(int& numElemsInOut);
};


// src: PC_PDB_2019 0x14193b610
template <class T>
T* hkMemoryAllocator::_bufAlloc(int& reqNumInOut)
{
    int n = reqNumInOut * (int)sizeof(T);
    T* p = (T*)bufAlloc(n);
    reqNumInOut = n / (int)sizeof(T);
    return p;
}

template hkAabb16* hkMemoryAllocator::_bufAlloc<hkAabb16>(int&);
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkAabb16

// @f4 0x1419e2960  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkAabb24_16_24_WithKey {
struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkAabb24_16_24_WithKey(hkMemoryAllocator* object, uint32_t& reqNumInOut)
{
    int scaled = reqNumInOut << 5;
    void* result = object->bufAlloc(&scaled);
    reqNumInOut = scaled / 32;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkAabb24_16_24_WithKey

// @f4 0x1419e2b20  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:48
namespace ns_hk1AxisSweepT_scanList_1_unsigned_short_hkAabb16 {
// src: PC_PDB_2019 for the type and field names. Sixteen-bit bounds: the sweep axis is element 0, and the other
// two axes of min and max are read as one packed dword each.
struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;

    // src: reasoned name; the packed y/z pair of the min or max corner
    unsigned int GetMinYz() const { return *reinterpret_cast<const unsigned int*>(&m_min[1]); }
    unsigned int GetMaxYz() const { return *reinterpret_cast<const unsigned int*>(&m_max[1]); }

    // src: reasoned name for the packed overlap test.
    uint64_t GetYzSeparation(const hkAabb16& other) const
    {
        return (uint64_t(GetMaxYz() - other.GetMinYz()) | uint64_t(other.GetMaxYz() - GetMinYz())) & 0x80008000u;
    }
};

// src: PC_PDB_2019 for the type names. The pair fields identify the two bounds.
template <typename Key, typename Bounds>
struct hk1AxisSweepT
{
    struct KeyPair
    {
        Key m_keyA;
        Key m_keyB;
    };

    // src: reasoned name for appending a collision pair; Order 1 puts the candidate's key first, Order 0 the query's.
    template <int Order>
    static KeyPair* AddPair(KeyPair* pairsOut, const KeyPair* end, const Bounds& query,
        const Bounds& candidate, hkPadSpu<int>& numPairsSkipped)
    {
        if (pairsOut < end)
        {
            if (Order)
            {
                pairsOut->m_keyA = candidate.m_key;
                pairsOut->m_keyB = query.m_key;
            }
            else
            {
                pairsOut->m_keyA = query.m_key;
                pairsOut->m_keyB = candidate.m_key;
            }
            ++pairsOut;
        }
        else
            ++numPairsSkipped;

        return pairsOut;
    }
};

template <int Order, typename Key, typename Bounds>
typename hk1AxisSweepT<Key, Bounds>::KeyPair* hk1AxisSweepT_scanList(
    const Bounds& query, const Bounds* __restrict sxyz,
    typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e2b20 (the Order 1 instance for 16-bit bounds)
template <>
hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair*
hk1AxisSweepT_scanList<1, unsigned short, hkAabb16>(
    const hkAabb16& query, const hkAabb16* __restrict sxyz,
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped)
{
    const unsigned int queryMaxSweep = query.m_max[0];
    while (sxyz[0].m_min[0] <= queryMaxSweep)
    {
        const uint64_t first = query.GetYzSeparation(sxyz[0]);
        const uint64_t second = query.GetYzSeparation(sxyz[1]);
        const uint64_t third = query.GetYzSeparation(sxyz[2]);
        const uint64_t fourth = query.GetYzSeparation(sxyz[3]);

        if ((first & second & third & fourth) == 0)
        {
            if (first == 0)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<1>(
                    pairsOut, end, query, sxyz[0], numPairsSkipped);
            }
            if (second == 0 && sxyz[1].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<1>(
                    pairsOut, end, query, sxyz[1], numPairsSkipped);
            }
            if (third == 0 && sxyz[2].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<1>(
                    pairsOut, end, query, sxyz[2], numPairsSkipped);
            }
            if (fourth == 0 && sxyz[3].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<1>(
                    pairsOut, end, query, sxyz[3], numPairsSkipped);
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanList_1_unsigned_short_hkAabb16

// @f4 0x1419e2ca0  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:48
namespace ns_hk1AxisSweepT_scanList_1_unsigned_int_hkAabb16 {
struct hkAabb16 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_keyHi;
};

static __forceinline uint32_t getKey(const hkAabb16& a) {
    return static_cast<uint32_t>(a.m_key) | (static_cast<uint32_t>(a.m_keyHi) << 16);
}
static __forceinline uint64_t yzDisjoint(const hkAabb16& a, const hkAabb16& b) {
    uint32_t amin = *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
    uint32_t amax = *reinterpret_cast<const uint32_t*>(&a.m_max[1]);
    uint32_t bmin = *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
    uint32_t bmax = *reinterpret_cast<const uint32_t*>(&b.m_max[1]);
    return (static_cast<uint64_t>(amax - bmin) | static_cast<uint64_t>(bmax - amin)) & 0x80008000ULL;
}

// 4-way unrolled 1-axis sweep scan against hkAabb16 list emitting swapped 32-bit key pairs.
// src: PC_PDB_2019 0x1419e2ca0
KeyPair* hk1AxisSweepT_scanList(
    const hkAabb16& query,
    const hkAabb16* __restrict sxyz,
    KeyPair* __restrict pairsOut,
    const KeyPair* __restrict end,
    int& numPairsSkipped)
{
    uint32_t maxX = query.m_max[0];
    while (sxyz[0].m_min[0] <= maxX) {
        uint64_t t0 = yzDisjoint(query, sxyz[0]);
        uint64_t t1 = yzDisjoint(query, sxyz[1]);
        uint64_t t2 = yzDisjoint(query, sxyz[2]);
        uint64_t t3 = yzDisjoint(query, sxyz[3]);
        if ((t0 & t1 & t2 & t3) == 0) {
            if (t0 == 0) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = getKey(sxyz[0]);
                    pairsOut->m_keyB = getKey(query);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && sxyz[1].m_min[0] <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = getKey(sxyz[1]);
                    pairsOut->m_keyB = getKey(query);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t2 == 0 && sxyz[2].m_min[0] <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = getKey(sxyz[2]);
                    pairsOut->m_keyB = getKey(query);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t3 == 0 && sxyz[3].m_min[0] <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = getKey(sxyz[3]);
                    pairsOut->m_keyB = getKey(query);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanList_1_unsigned_int_hkAabb16

// @f4 0x1419e2e70  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:48
namespace ns_hk1AxisSweepT_scanList_1_unsigned_int_hkAabb24_16_24_WithKey {
// src: PC_PDB_2019 for the bounds and key layout. Packed field names describe their contents.
struct hkAabb24_16_24
{
    union
    {
        uint64_t m_min;
        struct
        {
            uint32_t m_minLow;
            uint32_t m_minSweep;
        };
    };

    union
    {
        uint64_t m_max;
        struct
        {
            uint32_t m_maxLow;
            uint32_t m_maxSweep;
        };
    };

    // src: reasoned name for the packed overlap test.
    uint64_t GetYzSeparation(const hkAabb24_16_24& other) const
    {
        const uint64_t separationMask = (uint64_t(1) << 39) | (uint64_t(1) << 23);
        return ((m_max - other.m_min) | (other.m_max - m_min)) & separationMask;
    }
};

struct __declspec(align(16)) hkAabb24_16_24_WithKey : hkAabb24_16_24
{
    unsigned int m_key;
};

// src: PC_PDB_2019 for the type names. The pair fields identify the two bounds.
template <typename Key, typename Bounds>
struct hk1AxisSweepT
{
    struct KeyPair
    {
        Key m_keyA;
        Key m_keyB;
    };

    // src: reasoned name for appending a collision pair.
    static KeyPair* AddPair(KeyPair* pairsOut, const KeyPair* end, const Bounds& query,
        const Bounds& candidate, hkPadSpu<int>& numPairsSkipped)
    {
        if (pairsOut < end)
        {
            pairsOut->m_keyA = candidate.m_key;
            pairsOut->m_keyB = query.m_key;
            ++pairsOut;
        }
        else
            ++numPairsSkipped;

        return pairsOut;
    }
};

template <int Order, typename Key, typename Bounds>
typename hk1AxisSweepT<Key, Bounds>::KeyPair* hk1AxisSweepT_scanList(
    const Bounds& query, const Bounds* __restrict sxyz,
    typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e2e70
template <>
hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair*
hk1AxisSweepT_scanList<1, unsigned int, hkAabb24_16_24_WithKey>(
    const hkAabb24_16_24_WithKey& query, const hkAabb24_16_24_WithKey* __restrict sxyz,
    hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped)
{
    const uint32_t queryMaxSweep = query.m_maxSweep;
    while (sxyz[0].m_minSweep <= queryMaxSweep)
    {
        const uint64_t first = query.GetYzSeparation(sxyz[0]);
        const uint64_t second = query.GetYzSeparation(sxyz[1]);
        const uint64_t third = query.GetYzSeparation(sxyz[2]);
        const uint64_t fourth = query.GetYzSeparation(sxyz[3]);

        if ((first & second & third & fourth) == 0)
        {
            if (first == 0)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::AddPair(
                    pairsOut, end, query, sxyz[0], numPairsSkipped);
            }
            if (second == 0 && sxyz[1].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::AddPair(
                    pairsOut, end, query, sxyz[1], numPairsSkipped);
            }
            if (third == 0 && sxyz[2].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::AddPair(
                    pairsOut, end, query, sxyz[2], numPairsSkipped);
            }
            if (fourth == 0 && sxyz[3].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::AddPair(
                    pairsOut, end, query, sxyz[3], numPairsSkipped);
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanList_1_unsigned_int_hkAabb24_16_24_WithKey

// @f4 0x1419e2fe0  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:48
namespace ns_hk1AxisSweepT_scanList_0_unsigned_short_hkAabb16 {
// src: PC_PDB_2019 for the type and field names. Sixteen-bit bounds: the sweep axis is element 0, and the other
// two axes of min and max are read as one packed dword each.
struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;

    // src: reasoned name; the packed y/z pair of the min or max corner
    unsigned int GetMinYz() const { return *reinterpret_cast<const unsigned int*>(&m_min[1]); }
    unsigned int GetMaxYz() const { return *reinterpret_cast<const unsigned int*>(&m_max[1]); }

    // src: reasoned name for the packed overlap test.
    uint64_t GetYzSeparation(const hkAabb16& other) const
    {
        return (uint64_t(GetMaxYz() - other.GetMinYz()) | uint64_t(other.GetMaxYz() - GetMinYz())) & 0x80008000u;
    }
};

// src: PC_PDB_2019 for the type names. The pair fields identify the two bounds.
template <typename Key, typename Bounds>
struct hk1AxisSweepT
{
    struct KeyPair
    {
        Key m_keyA;
        Key m_keyB;
    };

    // src: reasoned name for appending a collision pair; Order 1 puts the candidate's key first, Order 0 the query's.
    template <int Order>
    static KeyPair* AddPair(KeyPair* pairsOut, const KeyPair* end, const Bounds& query,
        const Bounds& candidate, hkPadSpu<int>& numPairsSkipped)
    {
        if (pairsOut < end)
        {
            if (Order)
            {
                pairsOut->m_keyA = candidate.m_key;
                pairsOut->m_keyB = query.m_key;
            }
            else
            {
                pairsOut->m_keyA = query.m_key;
                pairsOut->m_keyB = candidate.m_key;
            }
            ++pairsOut;
        }
        else
            ++numPairsSkipped;

        return pairsOut;
    }
};

template <int Order, typename Key, typename Bounds>
typename hk1AxisSweepT<Key, Bounds>::KeyPair* hk1AxisSweepT_scanList(
    const Bounds& query, const Bounds* __restrict sxyz,
    typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e2fe0 (the Order 0 instance for 16-bit bounds)
template <>
hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair*
hk1AxisSweepT_scanList<0, unsigned short, hkAabb16>(
    const hkAabb16& query, const hkAabb16* __restrict sxyz,
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped)
{
    const unsigned int queryMaxSweep = query.m_max[0];
    while (sxyz[0].m_min[0] <= queryMaxSweep)
    {
        const uint64_t first = query.GetYzSeparation(sxyz[0]);
        const uint64_t second = query.GetYzSeparation(sxyz[1]);
        const uint64_t third = query.GetYzSeparation(sxyz[2]);
        const uint64_t fourth = query.GetYzSeparation(sxyz[3]);

        if ((first & second & third & fourth) == 0)
        {
            if (first == 0)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<0>(
                    pairsOut, end, query, sxyz[0], numPairsSkipped);
            }
            if (second == 0 && sxyz[1].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<0>(
                    pairsOut, end, query, sxyz[1], numPairsSkipped);
            }
            if (third == 0 && sxyz[2].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<0>(
                    pairsOut, end, query, sxyz[2], numPairsSkipped);
            }
            if (fourth == 0 && sxyz[3].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<0>(
                    pairsOut, end, query, sxyz[3], numPairsSkipped);
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanList_0_unsigned_short_hkAabb16

// @f4 0x1419e3160  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:48
namespace ns_hk1AxisSweepT_scanList_0_unsigned_int_hkAabb16 {

static __forceinline uint32_t getKey(const hkAabb16& a) {
    return static_cast<uint32_t>(a.m_key) | (static_cast<uint32_t>(a.m_key1) << 16);
}
static __forceinline uint64_t yzDisjoint(const hkAabb16& a, const hkAabb16& b) {
    uint32_t amin = *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
    uint32_t amax = *reinterpret_cast<const uint32_t*>(&a.m_max[1]);
    uint32_t bmin = *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
    uint32_t bmax = *reinterpret_cast<const uint32_t*>(&b.m_max[1]);
    return (static_cast<uint64_t>(amax - bmin) | static_cast<uint64_t>(bmax - amin)) & 0x80008000ULL;
}

// 4-way unrolled 1-axis sweep scan against hkAabb16 list emitting 32-bit key pairs.
// src: PC_PDB_2019 0x1419e3160
KeyPair* hk1AxisSweepT_scanList(
    const hkAabb16& query,
    const hkAabb16* __restrict sxyz,
    KeyPair* __restrict pairsOut,
    const KeyPair* __restrict end,
    int& numPairsSkipped)
{
    uint32_t maxX = query.m_max[0];
    while (sxyz[0].m_min[0] <= maxX) {
        uint64_t t0 = yzDisjoint(query, sxyz[0]);
        uint64_t t1 = yzDisjoint(query, sxyz[1]);
        uint64_t t2 = yzDisjoint(query, sxyz[2]);
        uint64_t t3 = yzDisjoint(query, sxyz[3]);
        if ((t0 & t1 & t2 & t3) == 0) {
            if (t0 == 0) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = getKey(query);
                    pairsOut->m_keyB = getKey(sxyz[0]);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && sxyz[1].m_min[0] <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = getKey(query);
                    pairsOut->m_keyB = getKey(sxyz[1]);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t2 == 0 && sxyz[2].m_min[0] <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = getKey(query);
                    pairsOut->m_keyB = getKey(sxyz[2]);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t3 == 0 && sxyz[3].m_min[0] <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = getKey(query);
                    pairsOut->m_keyB = getKey(sxyz[3]);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanList_0_unsigned_int_hkAabb16

// @f4 0x1419e3330  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:48
namespace ns_hk1AxisSweepT_scanList_0_unsigned_int_hkAabb24_16_24_WithKey {
// src: PC_PDB_2019 for the bounds and key layout. Packed field names describe their contents.
struct hkAabb24_16_24
{
    union
    {
        uint64_t m_min;
        struct
        {
            uint32_t m_minLow;
            uint32_t m_minSweep;
        };
    };

    union
    {
        uint64_t m_max;
        struct
        {
            uint32_t m_maxLow;
            uint32_t m_maxSweep;
        };
    };

    // src: reasoned name for the packed overlap test.
    uint64_t GetYzSeparation(const hkAabb24_16_24& other) const
    {
        const uint64_t separationMask = (uint64_t(1) << 39) | (uint64_t(1) << 23);
        return ((m_max - other.m_min) | (other.m_max - m_min)) & separationMask;
    }
};

struct __declspec(align(16)) hkAabb24_16_24_WithKey : hkAabb24_16_24
{
    unsigned int m_key;
};

// src: PC_PDB_2019 for the type names. The pair fields identify the two bounds.
template <typename Key, typename Bounds>
struct hk1AxisSweepT
{
    struct KeyPair
    {
        Key m_keyA;
        Key m_keyB;
    };

    // src: reasoned name for appending a collision pair; Order 1 puts the candidate's key first, Order 0 the query's.
    template <int Order>
    static KeyPair* AddPair(KeyPair* pairsOut, const KeyPair* end, const Bounds& query,
        const Bounds& candidate, hkPadSpu<int>& numPairsSkipped)
    {
        if (pairsOut < end)
        {
            if (Order)
            {
                pairsOut->m_keyA = candidate.m_key;
                pairsOut->m_keyB = query.m_key;
            }
            else
            {
                pairsOut->m_keyA = query.m_key;
                pairsOut->m_keyB = candidate.m_key;
            }
            ++pairsOut;
        }
        else
            ++numPairsSkipped;

        return pairsOut;
    }
};

template <int Order, typename Key, typename Bounds>
typename hk1AxisSweepT<Key, Bounds>::KeyPair* hk1AxisSweepT_scanList(
    const Bounds& query, const Bounds* __restrict sxyz,
    typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e3330 (the Order 0 instance; sibling 0x1419e2e70 is Order 1)
template <>
hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair*
hk1AxisSweepT_scanList<0, unsigned int, hkAabb24_16_24_WithKey>(
    const hkAabb24_16_24_WithKey& query, const hkAabb24_16_24_WithKey* __restrict sxyz,
    hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped)
{
    const uint32_t queryMaxSweep = query.m_maxSweep;
    while (sxyz[0].m_minSweep <= queryMaxSweep)
    {
        const uint64_t first = query.GetYzSeparation(sxyz[0]);
        const uint64_t second = query.GetYzSeparation(sxyz[1]);
        const uint64_t third = query.GetYzSeparation(sxyz[2]);
        const uint64_t fourth = query.GetYzSeparation(sxyz[3]);

        if ((first & second & third & fourth) == 0)
        {
            if (first == 0)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::template AddPair<0>(
                    pairsOut, end, query, sxyz[0], numPairsSkipped);
            }
            if (second == 0 && sxyz[1].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::template AddPair<0>(
                    pairsOut, end, query, sxyz[1], numPairsSkipped);
            }
            if (third == 0 && sxyz[2].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::template AddPair<0>(
                    pairsOut, end, query, sxyz[2], numPairsSkipped);
            }
            if (fourth == 0 && sxyz[3].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::template AddPair<0>(
                    pairsOut, end, query, sxyz[3], numPairsSkipped);
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanList_0_unsigned_int_hkAabb24_16_24_WithKey

// @f4 0x1419e34a0  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:100
namespace ns_hk1AxisSweepT_scanListPadding2_1_unsigned_short_hkAabb16 {

struct KeyPair {
    uint16_t m_keyA;
    uint16_t m_keyB;
};

static __forceinline uint64_t yzDisjoint(const hkAabb16& a, const hkAabb16& b) {
    uint32_t amin = *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
    uint32_t amax = *reinterpret_cast<const uint32_t*>(&a.m_max[1]);
    uint32_t bmin = *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
    uint32_t bmax = *reinterpret_cast<const uint32_t*>(&b.m_max[1]);
    return (static_cast<uint64_t>(amax - bmin) | static_cast<uint64_t>(bmax - amin)) & 0x80008000ULL;
}

// 2-way unrolled 1-axis sweep scan against hkAabb16 list emitting swapped 16-bit key pairs.
// src: PC_PDB_2019 0x1419e34a0
KeyPair* hk1AxisSweepT_scanListPadding2(
    const hkAabb16& query,
    const hkAabb16* __restrict sxyz,
    KeyPair* __restrict pairsOut,
    const KeyPair* __restrict end,
    int& numPairsSkipped)
{
    uint32_t maxX = query.m_max[0];
    while (sxyz[0].m_min[0] <= maxX) {
        uint64_t t0 = yzDisjoint(query, sxyz[0]);
        uint64_t t1 = yzDisjoint(query, sxyz[1]);
        if ((t0 & t1) == 0) {
            if (t0 == 0) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = sxyz[0].m_key;
                    pairsOut->m_keyB = query.m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && sxyz[1].m_min[0] <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = sxyz[1].m_key;
                    pairsOut->m_keyB = query.m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        sxyz += 2;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanListPadding2_1_unsigned_short_hkAabb16

// @f4 0x1419e3580  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:100
namespace ns_hk1AxisSweepT_scanListPadding2_1_unsigned_int_hkAabb16 {
struct hkAabb16 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_keyHi;
};

static __forceinline uint32_t getKey(const hkAabb16& a) {
    return static_cast<uint32_t>(a.m_key) | (static_cast<uint32_t>(a.m_keyHi) << 16);
}
static __forceinline uint64_t yzDisjoint(const hkAabb16& a, const hkAabb16& b) {
    uint32_t amin = *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
    uint32_t amax = *reinterpret_cast<const uint32_t*>(&a.m_max[1]);
    uint32_t bmin = *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
    uint32_t bmax = *reinterpret_cast<const uint32_t*>(&b.m_max[1]);
    return (static_cast<uint64_t>(amax - bmin) | static_cast<uint64_t>(bmax - amin)) & 0x80008000ULL;
}

// 2-way unrolled 1-axis sweep scan against hkAabb16 list emitting swapped 32-bit key pairs.
// src: PC_PDB_2019 0x1419e3580
KeyPair* hk1AxisSweepT_scanListPadding2(
    const hkAabb16& query,
    const hkAabb16* __restrict sxyz,
    KeyPair* __restrict pairsOut,
    const KeyPair* __restrict end,
    int& numPairsSkipped)
{
    uint32_t maxX = query.m_max[0];
    while (sxyz[0].m_min[0] <= maxX) {
        uint64_t t0 = yzDisjoint(query, sxyz[0]);
        uint64_t t1 = yzDisjoint(query, sxyz[1]);
        if ((t0 & t1) == 0) {
            if (t0 == 0) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = getKey(sxyz[0]);
                    pairsOut->m_keyB = getKey(query);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && sxyz[1].m_min[0] <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = getKey(sxyz[1]);
                    pairsOut->m_keyB = getKey(query);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        sxyz += 2;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanListPadding2_1_unsigned_int_hkAabb16

// @f4 0x1419e3690  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:100
namespace ns_hk1AxisSweepT_scanListPadding2_1_unsigned_int_hkAabb24_16_24_WithKey {
// src: symbol map (??$hk1AxisSweepT_scanListPadding2@$00IUhkAabb24_16_24_WithKey@@@@...); body reasoned from Havok's 1-axis sweep.

typedef unsigned int hkUint32;
typedef unsigned __int64 hkUint64;


// src: Havok (hkAabb24_16_24: min and max packed as 24/16/24 bits in 64-bit words; x is in the high word)
struct hkAabb24_16_24
{
    // nonzero when the two boxes are disjoint along y or z (the guard bits of the packed differences)
    hkUint64 yzDisjoint(const hkAabb24_16_24& other) const
    {
        return ((m_max - other.m_min) | (other.m_max - m_min)) & 0x8000800000ull;
    }
    hkUint32 getMinX() const { return ((const hkUint32*)&m_min)[1]; }
    hkUint32 getMaxX() const { return ((const hkUint32*)&m_max)[1]; }

    hkUint64 m_min;   // 00
    hkUint64 m_max;   // 08
};

struct hkAabb24_16_24_WithKey : public hkAabb24_16_24
{
    hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;   // 10
    hkUint32 m_pad[3];
};

// src: Havok (hk1AxisSweepT<T, AABB>, reduced)
template <class T, class AABB>
struct hk1AxisSweepT
{
    struct KeyPair
    {
        T m_keyA;
        T m_keyB;
    };
};

template <bool flip, class T, class AABB>
typename hk1AxisSweepT<T, AABB>::KeyPair* hk1AxisSweepT_scanListPadding2(
    const AABB& query, const AABB* __restrict sxyz, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    hkUint32 maxX = query.getMaxX();
    while (sxyz[0].getMinX() <= maxX)
    {
        hkUint64 ov0 = query.yzDisjoint(sxyz[0]);
        hkUint64 ov1 = query.yzDisjoint(sxyz[1]);
        if (!(ov0 & ov1))
        {
            if (!ov0)
            {
                if (pairsOut < end)
                {
                    if (flip)
                    {
                        pairsOut->m_keyA = sxyz[0].getKey();
                        pairsOut->m_keyB = query.getKey();
                    }
                    else
                    {
                        pairsOut->m_keyA = query.getKey();
                        pairsOut->m_keyB = sxyz[0].getKey();
                    }
                    pairsOut++;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
            if (!ov1 && sxyz[1].getMinX() <= maxX)
            {
                if (pairsOut < end)
                {
                    if (flip)
                    {
                        pairsOut->m_keyA = sxyz[1].getKey();
                        pairsOut->m_keyB = query.getKey();
                    }
                    else
                    {
                        pairsOut->m_keyA = query.getKey();
                        pairsOut->m_keyB = sxyz[1].getKey();
                    }
                    pairsOut++;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
        }
        sxyz += 2;
    }
    return pairsOut;
}

template hk1AxisSweepT<hkUint32, hkAabb24_16_24_WithKey>::KeyPair* hk1AxisSweepT_scanListPadding2<true, hkUint32, hkAabb24_16_24_WithKey>(
    const hkAabb24_16_24_WithKey& aabb, const hkAabb24_16_24_WithKey* __restrict pa,
    hk1AxisSweepT<hkUint32, hkAabb24_16_24_WithKey>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<hkUint32, hkAabb24_16_24_WithKey>::KeyPair* __restrict end, hkPadSpu<int>& numPairsSkipped);
}   // namespace ns_hk1AxisSweepT_scanListPadding2_1_unsigned_int_hkAabb24_16_24_WithKey

// @f4 0x1419e3770  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:100
namespace ns_hk1AxisSweepT_scanListPadding2_0_unsigned_short_hkAabb16 {
struct hkAabb16 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_key1;

    static uint64_t yzDisjoint(const hkAabb16& a, const hkAabb16& b) {
        uint32_t x = *reinterpret_cast<const uint32_t*>(&a.m_max[1]) - *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
        uint32_t y = *reinterpret_cast<const uint32_t*>(&b.m_max[1]) - *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
        return (static_cast<uint64_t>(x) | static_cast<uint64_t>(y)) & 0x80008000u;
    }
};

template <typename KeyType, typename AabbType>
struct hk1AxisSweepT {
    struct KeyPair {
        KeyType m_keyA;
        KeyType m_keyB;
    };
};

template <typename T>
class hkPadSpu {
public:
    T m_storage;
};

// src: PC_PDB_2019 0x1419e3770
template <int T, typename KeyType, typename AabbType>
typename hk1AxisSweepT<KeyType, AabbType>::KeyPair* hk1AxisSweepT_scanListPadding2(
    const AabbType& query,
    const AabbType* __restrict sxyz,
    typename hk1AxisSweepT<KeyType, AabbType>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<KeyType, AabbType>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped)
{
    uint32_t maxX = query.m_max[0];
    while (sxyz[0].m_min[0] <= maxX) {
        uint64_t d0 = hkAabb16::yzDisjoint(query, sxyz[0]);
        uint64_t d1 = hkAabb16::yzDisjoint(query, sxyz[1]);
        if ((d0 & d1) == 0) {
            if (d0 == 0) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = query.m_key;
                    pairsOut->m_keyB = sxyz[0].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped.m_storage++;
                }
            }
            if (d1 == 0 && sxyz[1].m_min[0] <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = query.m_key;
                    pairsOut->m_keyB = sxyz[1].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped.m_storage++;
                }
            }
        }
        sxyz += 2;
    }
    return pairsOut;
}

template hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair*
hk1AxisSweepT_scanListPadding2<0, unsigned short, hkAabb16>(
    const hkAabb16& query,
    const hkAabb16* __restrict sxyz,
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped);
}   // namespace ns_hk1AxisSweepT_scanListPadding2_0_unsigned_short_hkAabb16

// @f4 0x1419e3850  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:100
namespace ns_hk1AxisSweepT_scanListPadding2_0_unsigned_int_hkAabb16 {
struct hkAabb16 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_keyHi;
};

static __forceinline uint32_t getKey(const hkAabb16& a) {
    return static_cast<uint32_t>(a.m_key) | (static_cast<uint32_t>(a.m_keyHi) << 16);
}
static __forceinline uint64_t yzDisjoint(const hkAabb16& a, const hkAabb16& b) {
    uint32_t amin = *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
    uint32_t amax = *reinterpret_cast<const uint32_t*>(&a.m_max[1]);
    uint32_t bmin = *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
    uint32_t bmax = *reinterpret_cast<const uint32_t*>(&b.m_max[1]);
    return (static_cast<uint64_t>(amax - bmin) | static_cast<uint64_t>(bmax - amin)) & 0x80008000ULL;
}

// 2-way unrolled 1-axis sweep scan against hkAabb16 list emitting 32-bit key pairs.
// src: PC_PDB_2019 0x1419e3850
KeyPair* hk1AxisSweepT_scanListPadding2(
    const hkAabb16& query,
    const hkAabb16* __restrict sxyz,
    KeyPair* __restrict pairsOut,
    const KeyPair* __restrict end,
    int& numPairsSkipped)
{
    uint32_t maxX = query.m_max[0];
    while (sxyz[0].m_min[0] <= maxX) {
        uint64_t t0 = yzDisjoint(query, sxyz[0]);
        uint64_t t1 = yzDisjoint(query, sxyz[1]);
        if ((t0 & t1) == 0) {
            if (t0 == 0) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = getKey(query);
                    pairsOut->m_keyB = getKey(sxyz[0]);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && sxyz[1].m_min[0] <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = getKey(query);
                    pairsOut->m_keyB = getKey(sxyz[1]);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        sxyz += 2;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanListPadding2_0_unsigned_int_hkAabb16

// @f4 0x1419e3960  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:100
namespace ns_hk1AxisSweepT_scanListPadding2_0_unsigned_int_hkAabb24_16_24_WithKey {
struct hkAabb24_16_24_WithKey {
    uint32_t m_min[2];
    uint32_t m_max[2];
    uint32_t m_key;
    uint32_t m_pad[3];
};

static __forceinline uint64_t yzDisjoint(const hkAabb24_16_24_WithKey& a, const hkAabb24_16_24_WithKey& b) {
    uint64_t amin = *reinterpret_cast<const uint64_t*>(&a.m_min[0]);
    uint64_t amax = *reinterpret_cast<const uint64_t*>(&a.m_max[0]);
    uint64_t bmin = *reinterpret_cast<const uint64_t*>(&b.m_min[0]);
    uint64_t bmax = *reinterpret_cast<const uint64_t*>(&b.m_max[0]);
    return ((amax - bmin) | (bmax - amin)) & 0x0000008000800000ULL;
}

// 2-way unrolled 1-axis sweep scan against hkAabb24_16_24_WithKey list emitting 32-bit key pairs.
// src: PC_PDB_2019 0x1419e3960
KeyPair* hk1AxisSweepT_scanListPadding2(
    const hkAabb24_16_24_WithKey& query,
    const hkAabb24_16_24_WithKey* __restrict sxyz,
    KeyPair* __restrict pairsOut,
    const KeyPair* __restrict end,
    int& numPairsSkipped)
{
    uint32_t maxX = query.m_max[1];
    while (sxyz[0].m_min[1] <= maxX) {
        uint64_t t0 = yzDisjoint(query, sxyz[0]);
        uint64_t t1 = yzDisjoint(query, sxyz[1]);
        if ((t0 & t1) == 0) {
            if (t0 == 0) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = query.m_key;
                    pairsOut->m_keyB = sxyz[0].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && sxyz[1].m_min[1] <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = query.m_key;
                    pairsOut->m_keyB = sxyz[1].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        sxyz += 2;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanListPadding2_0_unsigned_int_hkAabb24_16_24_WithKey

// @f4 0x1419e3a40  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:134
namespace ns_hk1AxisSweepT_scanListSIMD_1_unsigned_short_hkAabb16 {
template <typename T, typename AABB> class hk1AxisSweepT {
public:
    struct KeyPair { T m_keyA; T m_keyB; };
};

extern __declspec(align(16)) const hkUint32 hk1AxisSweepT_andBitsCst[4];

static inline hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* outputPair(
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* end,
    unsigned short keyA, unsigned short keyB, hkPadSpu<int>& numPairsSkipped)
{
    if (pairsOut < end) {
        pairsOut->m_keyA = keyA;
        pairsOut->m_keyB = keyB;
        ++pairsOut;
    } else {
        ++numPairsSkipped;
    }
    return pairsOut;
}

template <int direction, typename T, typename AABB>
typename hk1AxisSweepT<T, AABB>::KeyPair* hk1AxisSweepT_scanListSIMD(
    const AABB& query, const AABB* __restrict sxyz, const unsigned short* yzMin,
    const unsigned short* yzMax, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<T, AABB>::KeyPair* end, hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e3a40 (the direction 1 instance of 0x1419e3ed0: the pair keys swap)
template <> hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair*
hk1AxisSweepT_scanListSIMD<1, unsigned short, hkAabb16>(
    const hkAabb16& query, const hkAabb16* __restrict sxyz,
    const unsigned short* yzMin, const unsigned short* yzMax,
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* end,
    hkPadSpu<int>& numPairsSkipped)
{
    hkIntVector bounds, yz, queryMax, queryMin;
    bounds.load<4>(reinterpret_cast<const hkUint32*>(&query));
    yz.setShiftLeft128<2>(bounds);
    queryMax.setBroadcast<2>(yz);
    queryMin.setBroadcast<0>(yz);
    hkIntVector andBits;
    andBits.load<4>(hk1AxisSweepT_andBitsCst);
    const unsigned int maxX = query.m_max[0];
    while (sxyz->m_min[0] <= maxX) {
        hkIntVector mins, maxs, zero;
        mins.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMin));
        maxs.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMax));
        maxs.setSubU32(maxs, queryMin);
        mins.setSubU32(queryMax, mins);
        maxs.setOr(maxs, mins);
        maxs.setAnd(maxs, andBits);
        zero.setZero();
        const int mask = zero.compareEqualS32(maxs).getMask();
        if (mask) {
            if (mask & 1) {
                pairsOut = outputPair(pairsOut, end, sxyz[0].m_key, query.m_key, numPairsSkipped);
            }
            if ((mask & 2) && sxyz[1].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, sxyz[1].m_key, query.m_key, numPairsSkipped);
            }
            if ((mask & 4) && sxyz[2].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, sxyz[2].m_key, query.m_key, numPairsSkipped);
            }
            if ((mask & 8) && sxyz[3].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, sxyz[3].m_key, query.m_key, numPairsSkipped);
            }
        }
        sxyz += 4;
        yzMin += 8;
        yzMax += 8;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanListSIMD_1_unsigned_short_hkAabb16

// @f4 0x1419e3bb0  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:134
namespace ns_hk1AxisSweepT_scanListSIMD_1_unsigned_int_hkAabb16 {
template <typename T, typename AABB> class hk1AxisSweepT {
public:
    struct KeyPair { T m_keyA; T m_keyB; };
};

extern __declspec(align(16)) const hkUint32 hk1AxisSweepT_andBitsCst[4];

// The 32-bit key of a box: the low and high key halves.
static inline hkUint32 getKey(const hkAabb16& aabb)
{
    return hkUint32(aabb.m_key) | (hkUint32(aabb.m_key1) << 16);
}

static inline hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* outputPair(
    hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* pairsOut,
    const hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* end,
    const hkAabb16& a, const hkAabb16& b, hkPadSpu<int>& numPairsSkipped)
{
    if (pairsOut < end) {
        pairsOut->m_keyA = getKey(a);
        pairsOut->m_keyB = getKey(b);
        ++pairsOut;
    } else {
        ++numPairsSkipped;
    }
    return pairsOut;
}

template <int direction, typename T, typename AABB>
typename hk1AxisSweepT<T, AABB>::KeyPair* hk1AxisSweepT_scanListSIMD(
    const AABB& query, const AABB* __restrict sxyz, const unsigned short* yzMin,
    const unsigned short* yzMax, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<T, AABB>::KeyPair* end, hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e3bb0 (the 32-bit key, direction 1 instance of 0x1419e3ed0)
template <> hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair*
hk1AxisSweepT_scanListSIMD<1, unsigned int, hkAabb16>(
    const hkAabb16& query, const hkAabb16* __restrict sxyz,
    const unsigned short* yzMin, const unsigned short* yzMax,
    hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* end,
    hkPadSpu<int>& numPairsSkipped)
{
    hkIntVector bounds, yz, queryMax, queryMin;
    bounds.load<4>(reinterpret_cast<const hkUint32*>(&query));
    yz.setShiftLeft128<2>(bounds);
    queryMax.setBroadcast<2>(yz);
    queryMin.setBroadcast<0>(yz);
    hkIntVector andBits;
    andBits.load<4>(hk1AxisSweepT_andBitsCst);
    const unsigned int maxX = query.m_max[0];
    while (sxyz->m_min[0] <= maxX) {
        hkIntVector mins, maxs, zero;
        mins.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMin));
        maxs.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMax));
        maxs.setSubU32(maxs, queryMin);
        mins.setSubU32(queryMax, mins);
        maxs.setOr(maxs, mins);
        maxs.setAnd(maxs, andBits);
        zero.setZero();
        const int mask = zero.compareEqualS32(maxs).getMask();
        if (mask) {
            if (mask & 1) {
                pairsOut = outputPair(pairsOut, end, sxyz[0], query, numPairsSkipped);
            }
            if ((mask & 2) && sxyz[1].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, sxyz[1], query, numPairsSkipped);
            }
            if ((mask & 4) && sxyz[2].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, sxyz[2], query, numPairsSkipped);
            }
            if ((mask & 8) && sxyz[3].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, sxyz[3], query, numPairsSkipped);
            }
        }
        sxyz += 4;
        yzMin += 8;
        yzMax += 8;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanListSIMD_1_unsigned_int_hkAabb16

// @f4 0x1419e3d80  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:134
namespace ns_hk1AxisSweepT_scanListSIMD_1_unsigned_int_hkAabb24_16_24_WithKey {
// src: Havok 2014.1.0 SDK
struct hkAabb24_16_24 {
    struct Coords {
        struct { unsigned int m_lyzzz; unsigned int m_xxxhy; } m_comp;
    };
    __declspec(align(16)) Coords m_min;
    Coords m_max;
};
struct hkAabb24_16_24_WithKey : hkAabb24_16_24 { unsigned int m_key; };
template <typename T, typename AABB> class hk1AxisSweepT {
public:
    struct KeyPair { T m_keyA; T m_keyB; };
};

extern __declspec(align(16)) const hkUint32 hk1AxisSweepT_andBitsCst[4];

template <int direction, typename T, typename AABB>
typename hk1AxisSweepT<T, AABB>::KeyPair* hk1AxisSweepT_scanListSIMD(
    const AABB& query, const AABB* __restrict sxyz, const unsigned short* yzMin,
    const unsigned short* yzMax, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<T, AABB>::KeyPair* end, hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e3d80
template <> hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair*
hk1AxisSweepT_scanListSIMD<1, unsigned int, hkAabb24_16_24_WithKey>(
    const hkAabb24_16_24_WithKey& query, const hkAabb24_16_24_WithKey* __restrict sxyz,
    const unsigned short* yzMin, const unsigned short* yzMax,
    hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair* end,
    hkPadSpu<int>& numPairsSkipped)
{
    hkIntVector bounds, yz, queryMax, queryMin;
    bounds.load<4>(reinterpret_cast<const hkUint32*>(&query));
    yz.setShiftLeft128<2>(bounds);
    queryMax.setBroadcast<2>(yz);
    queryMin.setBroadcast<0>(yz);
    hkIntVector andBits;
    andBits.load<4>(hk1AxisSweepT_andBitsCst);
    const unsigned int maxX = query.m_max.m_comp.m_xxxhy;
    while (sxyz->m_min.m_comp.m_xxxhy <= maxX) {
        hkIntVector mins, maxs, zero;
        mins.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMin));
        maxs.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMax));
        maxs.setSubU32(maxs, queryMin);
        mins.setSubU32(queryMax, mins);
        maxs.setOr(maxs, mins);
        maxs.setAnd(maxs, andBits);
        zero.setZero();
        const int mask = zero.compareEqualS32(maxs).getMask();
        if (mask) {
            if (mask & 1) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = sxyz[0].m_key;
                    pairsOut->m_keyB = query.m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
            if ((mask & 2) && sxyz[1].m_min.m_comp.m_xxxhy <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = sxyz[1].m_key;
                    pairsOut->m_keyB = query.m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
            if ((mask & 4) && sxyz[2].m_min.m_comp.m_xxxhy <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = sxyz[2].m_key;
                    pairsOut->m_keyB = query.m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
            if ((mask & 8) && sxyz[3].m_min.m_comp.m_xxxhy <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = sxyz[3].m_key;
                    pairsOut->m_keyB = query.m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
        }
        sxyz += 4;
        yzMin += 8;
        yzMax += 8;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanListSIMD_1_unsigned_int_hkAabb24_16_24_WithKey

// @f4 0x1419e3ed0  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:134
namespace ns_hk1AxisSweepT_scanListSIMD_0_unsigned_short_hkAabb16 {
template <typename T, typename AABB> class hk1AxisSweepT {
public:
    struct KeyPair { T m_keyA; T m_keyB; };
};

extern __declspec(align(16)) const hkUint32 hk1AxisSweepT_andBitsCst[4];

static inline hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* outputPair(
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* end,
    unsigned short keyA, unsigned short keyB, hkPadSpu<int>& numPairsSkipped)
{
    if (pairsOut < end) {
        pairsOut->m_keyA = keyA;
        pairsOut->m_keyB = keyB;
        ++pairsOut;
    } else {
        ++numPairsSkipped;
    }
    return pairsOut;
}

template <int direction, typename T, typename AABB>
typename hk1AxisSweepT<T, AABB>::KeyPair* hk1AxisSweepT_scanListSIMD(
    const AABB& query, const AABB* __restrict sxyz, const unsigned short* yzMin,
    const unsigned short* yzMax, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<T, AABB>::KeyPair* end, hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e3ed0
template <> hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair*
hk1AxisSweepT_scanListSIMD<0, unsigned short, hkAabb16>(
    const hkAabb16& query, const hkAabb16* __restrict sxyz,
    const unsigned short* yzMin, const unsigned short* yzMax,
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* end,
    hkPadSpu<int>& numPairsSkipped)
{
    hkIntVector bounds, yz, queryMax, queryMin;
    bounds.load<4>(reinterpret_cast<const hkUint32*>(&query));
    yz.setShiftLeft128<2>(bounds);
    queryMax.setBroadcast<2>(yz);
    queryMin.setBroadcast<0>(yz);
    hkIntVector andBits;
    andBits.load<4>(hk1AxisSweepT_andBitsCst);
    const unsigned int maxX = query.m_max[0];
    while (sxyz->m_min[0] <= maxX) {
        hkIntVector mins, maxs, zero;
        mins.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMin));
        maxs.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMax));
        maxs.setSubU32(maxs, queryMin);
        mins.setSubU32(queryMax, mins);
        maxs.setOr(maxs, mins);
        maxs.setAnd(maxs, andBits);
        zero.setZero();
        const int mask = zero.compareEqualS32(maxs).getMask();
        if (mask) {
            if (mask & 1) {
                pairsOut = outputPair(pairsOut, end, query.m_key, sxyz[0].m_key, numPairsSkipped);
            }
            if ((mask & 2) && sxyz[1].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, query.m_key, sxyz[1].m_key, numPairsSkipped);
            }
            if ((mask & 4) && sxyz[2].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, query.m_key, sxyz[2].m_key, numPairsSkipped);
            }
            if ((mask & 8) && sxyz[3].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, query.m_key, sxyz[3].m_key, numPairsSkipped);
            }
        }
        sxyz += 4;
        yzMin += 8;
        yzMax += 8;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanListSIMD_0_unsigned_short_hkAabb16

// @f4 0x1419e4040  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:134
namespace ns_hk1AxisSweepT_scanListSIMD_0_unsigned_int_hkAabb16 {
template <typename T, typename AABB> class hk1AxisSweepT {
public:
    struct KeyPair { T m_keyA; T m_keyB; };
};

extern __declspec(align(16)) const hkUint32 hk1AxisSweepT_andBitsCst[4];

// The 32-bit key of a box: the low and high key halves.
static inline hkUint32 getKey(const hkAabb16& aabb)
{
    return hkUint32(aabb.m_key) | (hkUint32(aabb.m_key1) << 16);
}

static inline hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* outputPair(
    hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* pairsOut,
    const hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* end,
    const hkAabb16& a, const hkAabb16& b, hkPadSpu<int>& numPairsSkipped)
{
    if (pairsOut < end) {
        pairsOut->m_keyA = getKey(a);
        pairsOut->m_keyB = getKey(b);
        ++pairsOut;
    } else {
        ++numPairsSkipped;
    }
    return pairsOut;
}

template <int direction, typename T, typename AABB>
typename hk1AxisSweepT<T, AABB>::KeyPair* hk1AxisSweepT_scanListSIMD(
    const AABB& query, const AABB* __restrict sxyz, const unsigned short* yzMin,
    const unsigned short* yzMax, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<T, AABB>::KeyPair* end, hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e4040 (the 32-bit key instance of 0x1419e3ed0)
template <> hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair*
hk1AxisSweepT_scanListSIMD<0, unsigned int, hkAabb16>(
    const hkAabb16& query, const hkAabb16* __restrict sxyz,
    const unsigned short* yzMin, const unsigned short* yzMax,
    hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* end,
    hkPadSpu<int>& numPairsSkipped)
{
    hkIntVector bounds, yz, queryMax, queryMin;
    bounds.load<4>(reinterpret_cast<const hkUint32*>(&query));
    yz.setShiftLeft128<2>(bounds);
    queryMax.setBroadcast<2>(yz);
    queryMin.setBroadcast<0>(yz);
    hkIntVector andBits;
    andBits.load<4>(hk1AxisSweepT_andBitsCst);
    const unsigned int maxX = query.m_max[0];
    while (sxyz->m_min[0] <= maxX) {
        hkIntVector mins, maxs, zero;
        mins.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMin));
        maxs.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMax));
        maxs.setSubU32(maxs, queryMin);
        mins.setSubU32(queryMax, mins);
        maxs.setOr(maxs, mins);
        maxs.setAnd(maxs, andBits);
        zero.setZero();
        const int mask = zero.compareEqualS32(maxs).getMask();
        if (mask) {
            if (mask & 1) {
                pairsOut = outputPair(pairsOut, end, query, sxyz[0], numPairsSkipped);
            }
            if ((mask & 2) && sxyz[1].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, query, sxyz[1], numPairsSkipped);
            }
            if ((mask & 4) && sxyz[2].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, query, sxyz[2], numPairsSkipped);
            }
            if ((mask & 8) && sxyz[3].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, query, sxyz[3], numPairsSkipped);
            }
        }
        sxyz += 4;
        yzMin += 8;
        yzMax += 8;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanListSIMD_0_unsigned_int_hkAabb16

// @f4 0x1419e4210  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:134
namespace ns_hk1AxisSweepT_scanListSIMD_0_unsigned_int_hkAabb24_16_24_WithKey {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

// src: Havok 2014.1.0 SDK
struct hkAabb24_16_24 {
    struct Coords {
        struct { unsigned int m_lyzzz; unsigned int m_xxxhy; } m_comp;
    };
    __declspec(align(16)) Coords m_min;
    Coords m_max;
};
struct hkAabb24_16_24_WithKey : hkAabb24_16_24 { unsigned int m_key; };
template <typename T, typename AABB> class hk1AxisSweepT {
public:
    struct KeyPair { T m_keyA; T m_keyB; };
};

extern __declspec(align(16)) const hkUint32 hk1AxisSweepT_andBitsCst[4];

template <int direction, typename T, typename AABB>
typename hk1AxisSweepT<T, AABB>::KeyPair* hk1AxisSweepT_scanListSIMD(
    const AABB& query, const AABB* __restrict sxyz, const unsigned short* yzMin,
    const unsigned short* yzMax, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<T, AABB>::KeyPair* end, hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e4210
template <> hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair*
hk1AxisSweepT_scanListSIMD<1, unsigned int, hkAabb24_16_24_WithKey>(
    const hkAabb24_16_24_WithKey& query, const hkAabb24_16_24_WithKey* __restrict sxyz,
    const unsigned short* yzMin, const unsigned short* yzMax,
    hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair* end,
    hkPadSpu<int>& numPairsSkipped)
{
    hkIntVector bounds, yz, queryMax, queryMin;
    bounds.load<4>(reinterpret_cast<const hkUint32*>(&query));
    yz.setShiftLeft128<2>(bounds);
    queryMax.setBroadcast<2>(yz);
    queryMin.setBroadcast<0>(yz);
    hkIntVector andBits;
    andBits.load<4>(hk1AxisSweepT_andBitsCst);
    const unsigned int maxX = query.m_max.m_comp.m_xxxhy;
    while (sxyz->m_min.m_comp.m_xxxhy <= maxX) {
        hkIntVector mins, maxs, zero;
        mins.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMin));
        maxs.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMax));
        maxs.setSubU32(maxs, queryMin);
        mins.setSubU32(queryMax, mins);
        maxs.setOr(maxs, mins);
        maxs.setAnd(maxs, andBits);
        zero.setZero();
        const int mask = zero.compareEqualS32(maxs).getMask();
        if (mask) {
            if (mask & 1) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = query.m_key;
                    pairsOut->m_keyB = sxyz[0].m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
            if ((mask & 2) && sxyz[1].m_min.m_comp.m_xxxhy <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = query.m_key;
                    pairsOut->m_keyB = sxyz[1].m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
            if ((mask & 4) && sxyz[2].m_min.m_comp.m_xxxhy <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = query.m_key;
                    pairsOut->m_keyB = sxyz[2].m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
            if ((mask & 8) && sxyz[3].m_min.m_comp.m_xxxhy <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = query.m_key;
                    pairsOut->m_keyB = sxyz[3].m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
        }
        sxyz += 4;
        yzMin += 8;
        yzMax += 8;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanListSIMD_0_unsigned_int_hkAabb24_16_24_WithKey

// @f4 0x1419e4370  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_hkRadixSort_SortData16_hkContainerHeapAllocator_ctor {
// The heap every buffer's block comes from.
class Allocator;

extern void* hkContainerHeapAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(hkMemoryAllocator& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.bufAlloc(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray* hkArray_hkRadixSort_SortData16_hkContainerHeapAllocator_ctor(ItemArray* array, int n)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray::kNotOwned);
    int size = n;
    uint32_t* block = n != 0
        ? ItemArray::Allocate(*reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc)), n)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = n != 0 ? n : static_cast<int>(ItemArray::kNotOwned);
    return array;
}
}   // namespace ns_hkArray_hkRadixSort_SortData16_hkContainerHeapAllocator_ctor

// @f4 0x1419e43f0  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_hkAabb16_hkContainerHeapAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}


struct Array {
    hkAabb16* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x1419e43f0 (hkArray<hkAabb16,hkContainerHeapAllocator>::hkArray<hkAabb16,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_hkAabb16_hkContainerHeapAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    hkAabb16* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(hkAabb16);
        data = (hkAabb16*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(hkAabb16);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_hkAabb16_hkContainerHeapAllocator_ctor

// @f4 0x1419e4470  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_hkAabb24_16_24_WithKey_hkContainerHeapAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct hkAabb24_16_24_WithKey {
    char bytes[0x20];
};

struct Array {
    hkAabb24_16_24_WithKey* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x1419e4470 (hkArray<hkAabb24_16_24_WithKey,hkContainerHeapAllocator>::hkArray<hkAabb24_16_24_WithKey,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_hkAabb24_16_24_WithKey_hkContainerHeapAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    hkAabb24_16_24_WithKey* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(hkAabb24_16_24_WithKey);
        data = (hkAabb24_16_24_WithKey*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(hkAabb24_16_24_WithKey);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_hkAabb24_16_24_WithKey_hkContainerHeapAllocator_ctor

// @f4 0x1419e4530  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRadixSort_SortData16_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_hkRadixSort_SortData16_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkRadixSort_SortData16_hkContainerHeapAllocator_dtor

// @f4 0x1419e4590  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkAabb24_16_24_WithKey_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419e4590)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkAabb24_16_24_WithKey_hkContainerHeapAllocator_dtor

// @f4 0x1419e4630  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRadixSort_SortData16_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419e4630)


struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkRadixSort_SortData16_clearAndDeallocate

// @f4 0x1419e4690  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkAabb24_16_24_WithKey_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419e4690)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkAabb24_16_24_WithKey_clearAndDeallocate

// @f4 0x1419e4750  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_SortData16 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419e4750)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_SortData16

// @f4 0x1419e47b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkAabb24_16_24_WithKey {
// src: PC_PDB_2019 0x140060630 (twin 0x1419e47b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkAabb24_16_24_WithKey

// @f4 0x1419e4b40  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:209
namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_collide_hk1AxisSweep16_2 {

struct KeyPair {
    uint16_t m_keyA;
    uint16_t m_keyB;
};

static __forceinline uint64_t yzDisjoint(const hkAabb16& a, const hkAabb16& b) {
    uint32_t amin = *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
    uint32_t amax = *reinterpret_cast<const uint32_t*>(&a.m_max[1]);
    uint32_t bmin = *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
    uint32_t bmax = *reinterpret_cast<const uint32_t*>(&b.m_max[1]);
    return (static_cast<uint64_t>(amax - bmin) | static_cast<uint64_t>(bmax - amin)) & 0x80008000ULL;
}

static __forceinline KeyPair* scanList(
    const hkAabb16& pa,
    const hkAabb16* __restrict pb,
    KeyPair* __restrict pairsOut,
    const KeyPair* __restrict pairsEnd,
    int& numPairsSkipped)
{
    uint32_t maxX = pa.m_max[0];
    while (pb[0].m_min[0] <= maxX) {
        uint64_t t0 = yzDisjoint(pa, pb[0]);
        uint64_t t1 = yzDisjoint(pa, pb[1]);
        uint64_t t2 = yzDisjoint(pa, pb[2]);
        uint64_t t3 = yzDisjoint(pa, pb[3]);
        if ((t0 & t1 & t2 & t3) == 0) {
            if (t0 == 0) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[0].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && pb[1].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[1].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t2 == 0 && pb[2].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[2].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t3 == 0 && pb[3].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[3].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        pb += 4;
    }
    return pairsOut;
}

// Single-list 1-axis sweep-and-prune collision test over sorted hkAabb16 entries with 16-bit keys.
// src: PC_PDB_2019 0x1419e4b40
int collide(
    const hkAabb16* pa,
    int numA,
    KeyPair* __restrict pairsOut,
    int maxNumPairs,
    int& numPairsSkippedOut)
{
    const KeyPair* pairsEnd = pairsOut + maxNumPairs;
    numPairsSkippedOut = 0;
    KeyPair* cur = pairsOut;
    for (int i = numA - 1; i > 0; --i, ++pa) {
        cur = scanList(*pa, pa + 1, cur, pairsEnd, numPairsSkippedOut);
    }
    return static_cast<int>(cur - pairsOut);
}
}   // namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_collide_hk1AxisSweep16_2

// @f4 0x1419e50d0  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:209
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_collide_hk1AxisSweep16_2 {

template <typename T, typename AABB> class hk1AxisSweepT {
public:
  struct KeyPair {
    T m_keyA;
    T m_keyB;
  };
  static int collide(const AABB *pa, int numA, KeyPair *__restrict pairsOut,
                     int maxNumPairs, hkPadSpu<int> &numPairsSkippedOut);
};

static __forceinline unsigned long long yzDisjoint(const hkAabb16 &a,
                                                   const hkAabb16 &b) {
  unsigned minA = *reinterpret_cast<const unsigned *>(&a.m_min[1]);
  unsigned maxA = *reinterpret_cast<const unsigned *>(&a.m_max[1]);
  unsigned minB = *reinterpret_cast<const unsigned *>(&b.m_min[1]);
  unsigned maxB = *reinterpret_cast<const unsigned *>(&b.m_max[1]);
  unsigned long long x = maxA - minB;
  unsigned long long y = maxB - minA;
  return (x | y) & 0x80008000;
}

static __forceinline unsigned getKey(const hkAabb16 &a) {
  return (unsigned(a.m_key1) << 16) | a.m_key;
}

template <class Pair>
static __forceinline Pair *
emit(const hkAabb16 &a, const hkAabb16 &b, Pair *__restrict out,
     const Pair *__restrict end, hkPadSpu<int> &skipped) {
  if (out < end) {
    out->m_keyA = getKey(a);
    out->m_keyB = getKey(b);
    ++out;
  } else {
    skipped = int(skipped) + 1;
  }
  return out;
}

template <class AABB, class Pair>
static __forceinline Pair *
scan(const AABB &cur, const AABB *__restrict boxes, Pair *__restrict out,
     const Pair *__restrict end, hkPadSpu<int> &numPairsSkippedOut) {
  unsigned maxX = cur.m_max[0];
  while (boxes->m_min[0] <= maxX) {
    unsigned long long d0 = yzDisjoint(cur, boxes[0]);
    unsigned long long d1 = yzDisjoint(cur, boxes[1]);
    unsigned long long d2 = yzDisjoint(cur, boxes[2]);
    unsigned long long d3 = yzDisjoint(cur, boxes[3]);
    if (!(d0 & d1 & d2 & d3)) {
      if (!d0)
        out = emit(cur, boxes[0], out, end, numPairsSkippedOut);
      if (!d1 && boxes[1].m_min[0] <= maxX)
        out = emit(cur, boxes[1], out, end, numPairsSkippedOut);
      if (!d2 && boxes[2].m_min[0] <= maxX)
        out = emit(cur, boxes[2], out, end, numPairsSkippedOut);
      if (!d3 && boxes[3].m_min[0] <= maxX)
        out = emit(cur, boxes[3], out, end, numPairsSkippedOut);
    }
    boxes += 4;
  }
  return out;
}
// src: PC_PDB_2019 0x1419e50d0
template <typename T, typename AABB>
int hk1AxisSweepT<T, AABB>::collide(const AABB *pa, int numA,
                                    KeyPair *__restrict pairsOut,
                                    int maxNumPairs,
                                    hkPadSpu<int> &numPairsSkippedOut) {
  KeyPair *end = pairsOut + maxNumPairs;
  KeyPair *out = pairsOut;
  numPairsSkippedOut = 0;
  for (int remaining = numA - 1; remaining > 0; --remaining, ++pa) {
    out = scan(*pa, pa + 1, out, end, numPairsSkippedOut);
  }
  return int(out - pairsOut);
}
template class hk1AxisSweepT<unsigned, hkAabb16>;
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_collide_hk1AxisSweep16_2

// @f4 0x1419e5300  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:308
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collide_hk1AxisSweep16 {
// src: PC_PDB_2019 (24-bit sweep, 16-bit and 24-bit cross axes packed in each 64-bit bound)
__declspec(align(16)) struct hkAabb24_16_24
{
    union
    {
        hkUint64 m_min;
        struct
        {
            hkUint32 m_minLow;
            hkUint32 m_minSweep;
        };
    };
    union
    {
        hkUint64 m_max;
        struct
        {
            hkUint32 m_maxLow;
            hkUint32 m_maxSweep;
        };
    };

    // src: reasoned, Havok hkAabb24_16_24 API (inline yzDisjoint); a set top bit in a cross-axis lane means the two boxes are apart on that axis
    hkUint64 yzDisjoint(const hkAabb24_16_24& other) const
    {
        return ((m_max - other.m_min) | (other.m_max - m_min)) & 0x8000800000ULL;
    }
};

// src: PC_PDB_2019
struct hkAabb24_16_24_WithKey : hkAabb24_16_24
{
    unsigned int m_key;
};

// src: PC_PDB_2019
template <typename KEY, typename AABB>
class hk1AxisSweepT
{
public:
    struct KeyPair
    {
        KEY m_keyA;
        KEY m_keyB;
    };

    static int collide(const AABB* pa, int numA, const AABB* pb, int numB,
                       KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped);
};

// src: PC_PDB_2019 0x1419e2e70 (flipKeys = true), 0x1419e3330 (flipKeys = false)
// @f4-second-body 0x1419e2e70
// Tests the query against the sorted list four boxes at a time, until the list starts past the query's max.
template <bool flipKeys, typename KEY, typename AABB>
__forceinline typename hk1AxisSweepT<KEY, AABB>::KeyPair* hk1AxisSweepT_scanList(const AABB& query,
    const AABB* __restrict sxyz, typename hk1AxisSweepT<KEY, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<KEY, AABB>::KeyPair* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    const hkUint32 maxSweep = query.m_maxSweep;
    while (sxyz[0].m_minSweep <= maxSweep)
    {
        hkUint64 m0 = query.yzDisjoint(sxyz[0]);
        hkUint64 m1 = query.yzDisjoint(sxyz[1]);
        hkUint64 m2 = query.yzDisjoint(sxyz[2]);
        hkUint64 m3 = query.yzDisjoint(sxyz[3]);
        if (!(m0 & m1 & m2 & m3))
        {
            if (!m0)
            {
                if (pairsOut < end)
                {
                    pairsOut->m_keyA = flipKeys ? sxyz[0].m_key : query.m_key;
                    pairsOut->m_keyB = flipKeys ? query.m_key : sxyz[0].m_key;
                    pairsOut++;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
            if (!m1 && sxyz[1].m_minSweep <= maxSweep)
            {
                if (pairsOut < end)
                {
                    pairsOut->m_keyA = flipKeys ? sxyz[1].m_key : query.m_key;
                    pairsOut->m_keyB = flipKeys ? query.m_key : sxyz[1].m_key;
                    pairsOut++;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
            if (!m2 && sxyz[2].m_minSweep <= maxSweep)
            {
                if (pairsOut < end)
                {
                    pairsOut->m_keyA = flipKeys ? sxyz[2].m_key : query.m_key;
                    pairsOut->m_keyB = flipKeys ? query.m_key : sxyz[2].m_key;
                    pairsOut++;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
            if (!m3 && sxyz[3].m_minSweep <= maxSweep)
            {
                if (pairsOut < end)
                {
                    pairsOut->m_keyA = flipKeys ? sxyz[3].m_key : query.m_key;
                    pairsOut->m_keyB = flipKeys ? query.m_key : sxyz[3].m_key;
                    pairsOut++;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}

// src: PC_PDB_2019 0x1419e5300
// Both lists are sorted along the sweep axis; the lower box is tested against the other list each step.
template <>
int hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::collide(const hkAabb24_16_24_WithKey* pa, int numA,
    const hkAabb24_16_24_WithKey* pb, int numB, KeyPair* __restrict pairsOut, int maxNumPairs,
    hkPadSpu<int>& numPairsSkipped)
{
    const KeyPair* end = pairsOut + maxNumPairs;
    numPairsSkipped = 0;
    KeyPair* pairs = pairsOut;
    while (true)
    {
        if (pb < pa)
        {
            pairs = hk1AxisSweepT_scanList<true, unsigned int, hkAabb24_16_24_WithKey>(*pb, pa, pairs, end, numPairsSkipped);
            pb++;
            if (--numB <= 0)
            {
                break;
            }
        }
        else
        {
            pairs = hk1AxisSweepT_scanList<false, unsigned int, hkAabb24_16_24_WithKey>(*pa, pb, pairs, end, numPairsSkipped);
            pa++;
            if (--numA <= 0)
            {
                break;
            }
        }
    }
    return int(pairs - pairsOut);
}
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collide_hk1AxisSweep16

// @f4 0x1419e5610  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:209
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collide_hk1AxisSweep16_2 {
struct hkAabb24_16_24_WithKey {
    uint32_t m_min[2];
    uint32_t m_max[2];
    uint32_t m_key;
    uint32_t m_pad[3];
};

static __forceinline uint64_t yzDisjoint(const hkAabb24_16_24_WithKey& a, const hkAabb24_16_24_WithKey& b) {
    uint64_t amin = *reinterpret_cast<const uint64_t*>(&a.m_min[0]);
    uint64_t amax = *reinterpret_cast<const uint64_t*>(&a.m_max[0]);
    uint64_t bmin = *reinterpret_cast<const uint64_t*>(&b.m_min[0]);
    uint64_t bmax = *reinterpret_cast<const uint64_t*>(&b.m_max[0]);
    return ((amax - bmin) | (bmax - amin)) & 0x0000008000800000ULL;
}

static __forceinline KeyPair* scanList(
    const hkAabb24_16_24_WithKey& pa,
    const hkAabb24_16_24_WithKey* __restrict pb,
    KeyPair* __restrict pairsOut,
    const KeyPair* __restrict pairsEnd,
    int& numPairsSkipped)
{
    uint32_t maxX = pa.m_max[1];
    while (pb[0].m_min[1] <= maxX) {
        uint64_t t0 = yzDisjoint(pa, pb[0]);
        uint64_t t1 = yzDisjoint(pa, pb[1]);
        uint64_t t2 = yzDisjoint(pa, pb[2]);
        uint64_t t3 = yzDisjoint(pa, pb[3]);
        if ((t0 & t1 & t2 & t3) == 0) {
            if (t0 == 0) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[0].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && pb[1].m_min[1] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[1].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t2 == 0 && pb[2].m_min[1] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[2].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t3 == 0 && pb[3].m_min[1] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[3].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        pb += 4;
    }
    return pairsOut;
}

// Single-list 1-axis sweep-and-prune collision test over sorted hkAabb24_16_24_WithKey entries with 32-bit keys.
// src: PC_PDB_2019 0x1419e5610
int collide(
    const hkAabb24_16_24_WithKey* pa,
    int numA,
    KeyPair* __restrict pairsOut,
    int maxNumPairs,
    int& numPairsSkippedOut)
{
    const KeyPair* pairsEnd = pairsOut + maxNumPairs;
    numPairsSkippedOut = 0;
    KeyPair* cur = pairsOut;
    for (int i = numA - 1; i > 0; --i, ++pa) {
        cur = scanList(*pa, pa + 1, cur, pairsEnd, numPairsSkippedOut);
    }
    return static_cast<int>(cur - pairsOut);
}
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collide_hk1AxisSweep16_2

// @f4 0x1419e57d0  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:340
namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_collidePadding2_hk1AxisSweep16 {


struct KeyPair16 {
    unsigned short m_keyA;
    unsigned short m_keyB;
};

static __forceinline unsigned long long yzDisjoint(const hkAabb16& a, const hkAabb16& b)
{
    unsigned minA = *reinterpret_cast<const unsigned*>(&a.m_min[1]);
    unsigned maxA = *reinterpret_cast<const unsigned*>(&a.m_max[1]);
    unsigned minB = *reinterpret_cast<const unsigned*>(&b.m_min[1]);
    unsigned maxB = *reinterpret_cast<const unsigned*>(&b.m_max[1]);
    unsigned long long x = maxA - minB;
    unsigned long long y = maxB - minA;
    return (x | y) & 0x80008000;
}

template <bool FIRST>
static __forceinline KeyPair16* emit(const hkAabb16& cur, const hkAabb16& q, KeyPair16* __restrict out, const KeyPair16* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    if (out < end) {
        out->m_keyA = FIRST ? q.m_key : cur.m_key;
        auto t1 = cur.m_key;
        out->m_keyB = FIRST ? t1 : q.m_key;
        out++;
    } else numPairsSkipped++;
    return out;
}

template <bool FIRST>
static __forceinline KeyPair16* scanListPadding2(const hkAabb16& cur, const hkAabb16* __restrict p, KeyPair16* __restrict out, const KeyPair16* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    unsigned maxX = cur.m_max[0];
    if (p->m_min[0] <= maxX) {
        do {
            unsigned long long d0 = yzDisjoint(cur, p[0]);
            unsigned long long d1 = yzDisjoint(cur, p[1]);
            if ((d0 & d1) == 0) {
                if (d0 == 0)
                    out = emit<FIRST>(cur, p[0], out, end, numPairsSkipped);
                if (d1 == 0 && p[1].m_min[0] <= maxX)
                    out = emit<FIRST>(cur, p[1], out, end, numPairsSkipped);
            }
            p += 2;
        } while (p->m_min[0] <= maxX);
    }
    return out;
}

static __forceinline void Help_1(int& numA, const hkAabb16*& pa)
{
    numA--;
    pa++;
}

int hk1AxisSweepT_unsigned_short_hkAabb16_collidePadding2(const hkAabb16* pa, int numA, const hkAabb16* pb, int numB, KeyPair16* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped)
{
    KeyPair16* end = pairsOut + maxNumPairs;

    numPairsSkipped = 0;

    KeyPair16* out = pairsOut;
    for (;;) {
        if (pb->m_min[0] < pa->m_min[0]) {
            out = scanListPadding2<true>(*pb, pa, out, end, numPairsSkipped);
            numB--;
            pb++;
            if (numB <= 0) break;
        } else {
            out = scanListPadding2<false>(*pa, pb, out, end, numPairsSkipped);
            Help_1(numA, pa);
            if (numA <= 0) break;
        }
    }
    return int(out - pairsOut);
}
}   // namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_collidePadding2_hk1AxisSweep16

// @f4 0x1419e59e0  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:229
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_collidePadding2_hk1AxisSweep16_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK
struct hkAabb16
{
    __declspec(align(16)) hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;

    hkUint32 getMinXSortKey() const { return m_min[0]; }
    hkUint32 getMaxXSortKey() const { return m_max[0]; }
    void getKey(hkUint16& key) const { key = m_key; }

    static hkUint32 yzDisjoint(const hkAabb16& a, const hkAabb16& b)
    {
        hkUint32 minA, maxA, minB, maxB;
        memcpy(&minA, &a.m_min[1], sizeof(minA));
        memcpy(&maxA, &a.m_max[1], sizeof(maxA));
        memcpy(&minB, &b.m_min[1], sizeof(minB));
        memcpy(&maxB, &b.m_max[1], sizeof(maxB));
        return ((maxA - minB) | (maxB - minA)) & 0x80008000u;
    }
};

// src: Havok 2014.1.0 SDK
template <typename T, typename AABB>
class hk1AxisSweepT
{
public:
    struct KeyPair
    {
        T m_keyA;
        T m_keyB;
    };
    template <int Flip>
    static KeyPair* appendPair(const AABB& query, const AABB& other,
        KeyPair* out, const KeyPair* end, hkPadSpu<int>& skipped)
    {
        if (out < end)
        {
            (Flip ? other : query).getKey(out->m_keyA);
            (Flip ? query : other).getKey(out->m_keyB);
            ++out;
        }
        else
            ++skipped;
        return out;
    }

    static int collidePadding2(const AABB*, int, KeyPair* __restrict, int, hkPadSpu<int>&);
};

// src: PC_PDB_2019 0x1419e3770
template <int Flip, typename T, typename AABB>
inline typename hk1AxisSweepT<T, AABB>::KeyPair* hk1AxisSweepT_scanListPadding2(
    const AABB& query, const AABB* __restrict sxyz,
    typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped)
{
    unsigned minX = sxyz->getMinXSortKey();
    const unsigned maxX = query.getMaxXSortKey();
    while (minX <= maxX)
    {
        const size_t first = AABB::yzDisjoint(query, sxyz[0]);
        const size_t second = AABB::yzDisjoint(query, sxyz[1]);
        if ((first & second) == 0)
        {
            if (!first)
            {
                pairsOut = hk1AxisSweepT<T, AABB>::template appendPair<Flip>(query,
                    sxyz[0], pairsOut, end, numPairsSkipped);
            }
            if (!second && sxyz[1].getMinXSortKey() <= maxX)
            {
                pairsOut = hk1AxisSweepT<T, AABB>::template appendPair<Flip>(query,
                    sxyz[1], pairsOut, end, numPairsSkipped);
            }
        }
        minX = sxyz[2].getMinXSortKey();
        sxyz += 2;
    }
    return pairsOut;
}

// src: PC_PDB_2019 0x1419e59e0
template <>
int hk1AxisSweepT<unsigned short, hkAabb16>::collidePadding2(
    const hkAabb16* pa, int numA, KeyPair* __restrict pairsOut,
    int maxNumPairs, hkPadSpu<int>& numPairsSkippedOut)
{
    KeyPair* const end = pairsOut + maxNumPairs;
    KeyPair* out = pairsOut;
    numPairsSkippedOut = 0;
    for (int remaining = numA - 1; remaining > 0; --remaining)
    {
        out = hk1AxisSweepT_scanListPadding2<0, unsigned short>(*pa, pa + 1, out, end, numPairsSkippedOut);
        ++pa;
    }
    return int(out - pairsOut);
}
}   // namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_collidePadding2_hk1AxisSweep16_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419e5b00  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:340
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_collidePadding2_hk1AxisSweep16 {

template <typename TYPE>
class hkPadSpu {
public:
    hkPadSpu& operator=(TYPE e) { m_storage = e; return *this; }
    hkPadSpu& operator++(int) { m_storage++; return *this; }
    TYPE m_storage;
};

template <typename T, typename AABB>
class hk1AxisSweepT {
public:
    struct KeyPair {
        T m_keyA;
        T m_keyB;
    };
    static int collidePadding2(const AABB* pa, int numA, const AABB* pb, int numB, KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped);
};

static __forceinline unsigned long long yzDisjoint(const hkAabb16& a, const hkAabb16& b)
{
    unsigned minA = *reinterpret_cast<const unsigned*>(&a.m_min[1]);
    unsigned maxA = *reinterpret_cast<const unsigned*>(&a.m_max[1]);
    unsigned minB = *reinterpret_cast<const unsigned*>(&b.m_min[1]);
    unsigned maxB = *reinterpret_cast<const unsigned*>(&b.m_max[1]);
    unsigned long long x = maxA - minB;
    unsigned long long y = maxB - minA;
    return (x | y) & 0x80008000;
}

static __forceinline unsigned getKey(const hkAabb16& a)
{
    return (a.m_key1 << 16) | a.m_key;
}

template <bool FIRST, typename KP>
static __forceinline KP* emit(const hkAabb16& cur, const hkAabb16& q, KP* __restrict out, const KP* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    if (out < end) {
        out->m_keyA = FIRST ? getKey(q) : getKey(cur);
        out->m_keyB = FIRST ? getKey(cur) : getKey(q);
        out++;
    } else numPairsSkipped++;
    return out;
}

template <bool FIRST, typename KP>
static __forceinline KP* scanListPadding2(const hkAabb16& cur, const hkAabb16* __restrict p, KP* __restrict out, const KP* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    unsigned maxX = cur.m_max[0];
    if (p->m_min[0] <= maxX) {
        do {
            unsigned long long d0 = yzDisjoint(cur, p[0]);
            unsigned long long d1 = yzDisjoint(cur, p[1]);
            if ((d0 & d1) == 0) {
                if (d0 == 0)
                    out = emit<FIRST>(cur, p[0], out, end, numPairsSkipped);
                if (d1 == 0 && p[1].m_min[0] <= maxX)
                    out = emit<FIRST>(cur, p[1], out, end, numPairsSkipped);
            }
            p += 2;
        } while (p->m_min[0] <= maxX);
    }
    return out;
}

// src: reasoned name from the 16-bit box layout and the unrolled two-list pair loop
template <typename T, typename AABB>
int hk1AxisSweepT<T, AABB>::collidePadding2(const AABB* pa, int numA, const AABB* pb, int numB, KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped)
{
    KeyPair* end = pairsOut + maxNumPairs;
    KeyPair* out = pairsOut;
    numPairsSkipped = 0;

    for (;;) {
        if (pb->m_min[0] < pa->m_min[0]) {
            out = scanListPadding2<true>(*pb, pa, out, end, numPairsSkipped);
            numB--;
            pb++;
            if (numB <= 0) break;
        } else {
            out = scanListPadding2<false>(*pa, pb, out, end, numPairsSkipped);
            numA--;
            pa++;
            if (numA <= 0) break;
        }
    }
    return int(out - pairsOut);
}

template class hk1AxisSweepT<unsigned, hkAabb16>;
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_collidePadding2_hk1AxisSweep16

// @f4 0x1419e5d50  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:229
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_collidePadding2_hk1AxisSweep16_2 {
struct hkAabb {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_key2;

    __forceinline uint16_t getMinX() const { return m_min[0]; }
    __forceinline uint16_t getMaxX() const { return m_max[0]; }
    __forceinline uint32_t getMinYZ() const { return *(const uint32_t*)&m_min[1]; }
    __forceinline uint32_t getMaxYZ() const { return *(const uint32_t*)&m_max[1]; }
    __forceinline uint32_t getKey() const { return ((uint32_t)m_key2 << 16) | (uint32_t)m_key; }
    __forceinline uintptr_t yzDisjoint(const hkAabb& other) const {
        uint32_t d0 = other.getMaxYZ() - getMinYZ();
        uint32_t d1 = getMaxYZ() - other.getMinYZ();
        return ((uintptr_t)d0 | (uintptr_t)d1) & 0x80008000u;
    }
};

struct hkPadSpu { int32_t m_storage; };

static __forceinline KeyPair* scanList(
    const hkAabb& a,
    const hkAabb* __restrict pb,
    KeyPair* __restrict currentPair,
    const KeyPair* __restrict endPair,
    hkPadSpu& numPairsSkipped)
{
    uint32_t maxX = a.getMaxX();
    if (pb->getMinX() <= maxX) {
        do {
            uintptr_t yz0 = a.yzDisjoint(pb[0]);
            uintptr_t yz1 = a.yzDisjoint(pb[1]);
            if ((yz0 & yz1) == 0) {
                if (yz0 == 0) {
                    if (currentPair < endPair) {
                        currentPair->m_keyA = a.getKey();
                        currentPair->m_keyB = pb[0].getKey();
                        ++currentPair;
                    } else {
                        ++numPairsSkipped.m_storage;
                    }
                }
                if (yz1 == 0 && pb[1].getMinX() <= maxX) {
                    if (currentPair < endPair) {
                        currentPair->m_keyA = a.getKey();
                        currentPair->m_keyB = pb[1].getKey();
                        ++currentPair;
                    } else {
                        ++numPairsSkipped.m_storage;
                    }
                }
            }
            pb += 2;
        } while (pb->getMinX() <= maxX);
    }
    return currentPair;
}

struct hk1AxisSweepT {
    static int32_t collide(const hkAabb* pa, int32_t numA, KeyPair* __restrict pairsOut, int32_t maxNumPairs, hkPadSpu& numPairsSkipped);
};

// src: PC_PDB_2019 0x1419e5d50
int32_t hk1AxisSweepT::collide(const hkAabb* pa, int32_t numA, KeyPair* __restrict pairsOut, int32_t maxNumPairs, hkPadSpu& numPairsSkippedOut) {
    KeyPair* endPair = pairsOut + maxNumPairs;
    numPairsSkippedOut.m_storage = 0;
    KeyPair* currentPair = pairsOut;

    for (int32_t i = numA - 1; i > 0; --i, ++pa) {
        currentPair = scanList(*pa, pa + 1, currentPair, endPair, numPairsSkippedOut);
    }
    return (int32_t)(currentPair - pairsOut);
}
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_collidePadding2_hk1AxisSweep16_2

// @f4 0x1419e5eb0  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:340
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collidePadding2_hk1AxisSweep16 {
// hk1AxisSweepT<unsigned int,hkAabb24_16_24_WithKey>::collidePadding2 (0x1419e5eb0)
// src: SDK headers Common/Base/Algorithm/Collide/1AxisSweep16/hk1AxisSweep16.h:21-45 (declaration), Common/Base/Types/Geometry/Aabb20/hkAabb20.h:20-110 and hkAabb20.inl:110-122 (hkAabb24_16_24::yzDisjoint, HK_FORCE_INLINE); PDB layouts

struct hkAabb24_16_24
{
    union Coords
    {
        unsigned __int64 m_u64;
        struct
        {
            unsigned int m_lyzzz;
            unsigned int m_xxxhy;
        } m_comp;
        unsigned char m_u8[8];
    };
    Coords m_min;
    Coords m_max;

    static __forceinline unsigned __int64 yzDisjoint(const hkAabb24_16_24& a, const hkAabb24_16_24& b)
    {
        unsigned __int64 m0 = a.m_max.m_u64 - b.m_min.m_u64;
        unsigned __int64 m1 = b.m_max.m_u64 - a.m_min.m_u64;
        m0 |= m1;
        m0 &= 0x0000008000800000LL;
        return m0;
    }
};

struct hkAabb24_16_24_WithKey : public hkAabb24_16_24
{
    unsigned int m_key;
    char m_pad[12];
};

template <typename T, typename AABB>
class hk1AxisSweepT
{
public:
    struct KeyPair
    {
        T m_keyA;
        T m_keyB;
    };
    static int collidePadding2(const AABB* pa, int numA, const AABB* pb, int numB, KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped);
};

template <int flipKeys, typename T, typename AABB>
static __forceinline typename hk1AxisSweepT<T, AABB>::KeyPair* appendPair(const AABB& query, const AABB& s, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut, const typename hk1AxisSweepT<T, AABB>::KeyPair* end, hkPadSpu<int>& numPairsSkipped)
{
    if (pairsOut < end)
    {
        if (flipKeys)
        {
            pairsOut->m_keyA = s.m_key;
            pairsOut->m_keyB = query.m_key;
        }
        else
        {
            pairsOut->m_keyA = query.m_key;
            pairsOut->m_keyB = s.m_key;
        }
        pairsOut++;
    }
    else
    {
        numPairsSkipped = numPairsSkipped + 1;
    }
    return pairsOut;
}

template <int flipKeys, typename T, typename AABB>
static __forceinline typename hk1AxisSweepT<T, AABB>::KeyPair* scanListPadding2(const AABB& query, const AABB* __restrict sxyz, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut, const typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    unsigned int maxX = query.m_max.m_comp.m_xxxhy;
    while (sxyz->m_min.m_comp.m_xxxhy <= maxX)
    {
        unsigned __int64 ov0 = AABB::yzDisjoint(query, sxyz[0]);
        unsigned __int64 ov1 = AABB::yzDisjoint(query, sxyz[1]);
        if (!(ov0 & ov1))
        {
            if (!ov0)
            {
                pairsOut = appendPair<flipKeys, T, AABB>(query, sxyz[0], pairsOut, end, numPairsSkipped);
            }
            if (!ov1)
            {
                if (sxyz[1].m_min.m_comp.m_xxxhy <= maxX)
                {
                    pairsOut = appendPair<flipKeys, T, AABB>(query, sxyz[1], pairsOut, end, numPairsSkipped);
                }
            }
        }
        sxyz += 2;
    }
    return pairsOut;
}

template <>
int hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::collidePadding2(const hkAabb24_16_24_WithKey* pa, int numA, const hkAabb24_16_24_WithKey* pb, int numB, KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped)
{
    typedef unsigned int T;
    typedef hkAabb24_16_24_WithKey AABB;
    KeyPair* end = pairsOut + maxNumPairs;
    KeyPair* __restrict pairs = pairsOut;
    numPairsSkipped = 0;
    while (true)
    {
        if (pb->m_min.m_comp.m_xxxhy < pa->m_min.m_comp.m_xxxhy)
        {
            pairs = scanListPadding2<1, T, AABB>(*pb, pa, pairs, end, numPairsSkipped);
            pb++;
            if (--numB <= 0) { break; }
        }
        else
        {
            pairs = scanListPadding2<0, T, AABB>(*pa, pb, pairs, end, numPairsSkipped);
            pa++;
            if (--numA <= 0) { break; }
        }
    }
    return int(pairs - pairsOut);
}
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collidePadding2_hk1AxisSweep16

// @f4 0x1419e6080  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:229
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collidePadding2_hk1AxisSweep16_2 {
struct hkAabb {
    uint64_t m_min64;
    uint64_t m_max64;
    uint32_t m_key;
    uint32_t m_unk14;
    uint64_t m_unk18;

    __forceinline uint32_t getMinX() const { return ((const uint32_t*)&m_min64)[1]; }
    __forceinline uint32_t getMaxX() const { return ((const uint32_t*)&m_max64)[1]; }
    __forceinline uint32_t getKey() const { return m_key; }
    __forceinline uint64_t yzDisjoint(const hkAabb& other) const {
        uint64_t d0 = other.m_max64 - m_min64;
        uint64_t d1 = m_max64 - other.m_min64;
        return (d0 | d1) & 0x0000008000800000ull;
    }
};

struct hkPadSpu { int32_t m_storage; };

static __forceinline KeyPair* scanList(
    const hkAabb& a,
    const hkAabb* __restrict pb,
    KeyPair* __restrict currentPair,
    const KeyPair* __restrict endPair,
    hkPadSpu& numPairsSkipped)
{
    uint32_t maxX = a.getMaxX();
    if (pb->getMinX() <= maxX) {
        do {
            uint64_t yz0 = a.yzDisjoint(pb[0]);
            uint64_t yz1 = a.yzDisjoint(pb[1]);
            if ((yz0 & yz1) == 0) {
                if (yz0 == 0) {
                    if (currentPair < endPair) {
                        currentPair->m_keyA = a.getKey();
                        currentPair->m_keyB = pb[0].getKey();
                        ++currentPair;
                    } else {
                        ++numPairsSkipped.m_storage;
                    }
                }
                if (yz1 == 0 && pb[1].getMinX() <= maxX) {
                    if (currentPair < endPair) {
                        currentPair->m_keyA = a.getKey();
                        currentPair->m_keyB = pb[1].getKey();
                        ++currentPair;
                    } else {
                        ++numPairsSkipped.m_storage;
                    }
                }
            }
            pb += 2;
        } while (pb->getMinX() <= maxX);
    }
    return currentPair;
}

struct hk1AxisSweepT {
    static int32_t collide(const hkAabb* pa, int32_t numA, KeyPair* __restrict pairsOut, int32_t maxNumPairs, hkPadSpu& numPairsSkipped);
};

// src: PC_PDB_2019 0x1419e6080
int32_t hk1AxisSweepT::collide(const hkAabb* pa, int32_t numA, KeyPair* __restrict pairsOut, int32_t maxNumPairs, hkPadSpu& numPairsSkippedOut) {
    KeyPair* endPair = pairsOut + maxNumPairs;
    numPairsSkippedOut.m_storage = 0;
    KeyPair* currentPair = pairsOut;

    for (int32_t i = numA - 1; i > 0; --i, ++pa) {
        currentPair = scanList(*pa, pa + 1, currentPair, endPair, numPairsSkippedOut);
    }
    return (int32_t)(currentPair - pairsOut);
}
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collidePadding2_hk1AxisSweep16_2

// @f4 0x1419e6590  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:248
namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_collideSIMD_hk1AxisSweep16_2 {
extern const __m128i hk1AxisSweepT_unsigned_short_hkAabb16_collideSIMD_maxU16;
extern const __m128i hk1AxisSweepT_andBitsCst;

template <typename T, typename AABB> class hk1AxisSweepT {
public:
  struct KeyPair {
    T m_keyA, m_keyB;
  };
  static int collideSIMD(const AABB *pa, int numA, void *buffer,
                         int bufferSizeInBytes, KeyPair *__restrict pairsOut,
                         int maxNumPairs, hkPadSpu<int> &numPairsSkippedOut);
};
template <class Pair>
static inline Pair *emit(const hkAabb16 &a,
                         const hkAabb16 &b, Pair *__restrict out,
                         const Pair *end, hkPadSpu<int> &skipped) {
  if (out < end) {
    out->m_keyA = a.m_key;
    out->m_keyB = b.m_key;
    ++out;
  } else {
    skipped = int(skipped) + 1;
  }
  return out;
}
template <class AABB, class KeyPair>
static __forceinline KeyPair *
scan(const AABB *pa, const AABB *__restrict boxes, const unsigned short *lo,
     const unsigned short *hi, KeyPair *__restrict out, const KeyPair *end,
     hkPadSpu<int> &numPairsSkippedOut) {
  unsigned maxX = pa->m_max[0];
  hkIntVector yz, minA, maxA;
  yz.load<4>(reinterpret_cast<const hkUint32 *>(pa));
  yz.setShiftLeft128<2>(yz);
  maxA.setBroadcast<2>(yz);
  minA.setBroadcast<0>(yz);
  hkIntVector signMask;
  signMask.m_quad = hk1AxisSweepT_andBitsCst;
  while (boxes[0].m_min[0] <= maxX) {
    hkIntVector minB, maxB, overlap, zero;
    minB.loadNotAligned<4>(reinterpret_cast<const hkUint32 *>(lo));
    maxB.loadNotAligned<4>(reinterpret_cast<const hkUint32 *>(hi));
    minB.setSubU32(maxA, minB);
    maxB.setSubU32(maxB, minA);
    overlap.setOr(minB, maxB);
    overlap.setAnd(overlap, signMask);
    zero.setZero();
    int hit = overlap.compareEqualS32(zero).getMask();
    if (hit) {
      if (hit & 1)
        out = emit(*pa, boxes[0], out, end, numPairsSkippedOut);
      if ((hit & 2) && boxes[1].m_min[0] <= maxX)
        out = emit(*pa, boxes[1], out, end, numPairsSkippedOut);
      if ((hit & 4) && boxes[2].m_min[0] <= maxX)
        out = emit(*pa, boxes[2], out, end, numPairsSkippedOut);
      if ((hit & 8) && boxes[3].m_min[0] <= maxX)
        out = emit(*pa, boxes[3], out, end, numPairsSkippedOut);
    }
    boxes += 4;
    lo += 8;
    hi += 8;
  }
  return out;
}
// src: PC_PDB_2019 0x1419e6590
template <typename T, typename AABB>
int hk1AxisSweepT<T, AABB>::collideSIMD(const AABB *pa, int numA, void *buffer,
                                        int bufferSizeInBytes,
                                        KeyPair *__restrict pairsOut,
                                        int maxNumPairs,
                                        hkPadSpu<int> &numPairsSkippedOut) {
  unsigned short *minYZ = static_cast<unsigned short *>(buffer);
  unsigned short *maxYZ = minYZ + 2 * ((numA + 3) & ~3) + 16;
  int i = 0;
  for (; i < numA; i += 4) {
    hkIntVector a;
    a.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i]));
    hkIntVector b;
    b.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 1]));
    hkIntVector c;
    c.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 2]));
    hkIntVector d;
    d.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 3]));
    a.setShiftLeft128<2>(a);
    b.setShiftLeft128<2>(b);
    c.setShiftLeft128<2>(c);
    d.setShiftLeft128<2>(d);
    a.setPermutation<hkVectorPermutation::XZYW>(a);
    b.setPermutation<hkVectorPermutation::XZYW>(b);
    c.setPermutation<hkVectorPermutation::XZYW>(c);
    d.setPermutation<hkVectorPermutation::XZYW>(d);
    hkIntVector ac, bd, min4, max4;
    ac.setMergeHead32(a, c);
    bd.setMergeHead32(b, d);
    min4.setMergeHead32(ac, bd);
    max4.setMergeTail32(ac, bd);
    min4.store<4>(reinterpret_cast<hkUint32 *>(minYZ + 2 * i));
    max4.store<4>(reinterpret_cast<hkUint32 *>(maxYZ + 2 * i));
  }
  const __m128i sentinel = hk1AxisSweepT_unsigned_short_hkAabb16_collideSIMD_maxU16;
  _mm_store_si128(reinterpret_cast<__m128i *>(maxYZ + 2 * i),
                  _mm_setzero_si128());
  _mm_store_si128(reinterpret_cast<__m128i *>(minYZ + 2 * i), sentinel);
  KeyPair *end = pairsOut + maxNumPairs;
  KeyPair *out = pairsOut;
  numPairsSkippedOut = 0;
  for (--numA; numA > 0; --numA, ++pa) {
    minYZ += 2;
    maxYZ += 2;
    out = scan(pa, pa + 1, minYZ, maxYZ, out, end, numPairsSkippedOut);
  }
  return int(out - pairsOut);
}
template class hk1AxisSweepT<unsigned short, hkAabb16>;
}   // namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_collideSIMD_hk1AxisSweep16_2

// @f4 0x1419e6cc0  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:248
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_collideSIMD_hk1AxisSweep16_2 {
struct __declspec(align(16)) hkAabb16 {
  unsigned short m_min[3], m_key, m_max[3], m_key1;
  void getKey(unsigned &key) const { key = (m_key1 << 16) | m_key; }
};
extern const __m128i hk1AxisSweepT_unsigned_int_hkAabb16_collideSIMD_maxU16;
extern const __m128i hk1AxisSweepT_andBitsCst;

template <typename T, typename AABB> class hk1AxisSweepT {
public:
  struct KeyPair {
    T m_keyA, m_keyB;
  };
  static int collideSIMD(const AABB *pa, int numA, void *buffer,
                         int bufferSizeInBytes, KeyPair *__restrict pairsOut,
                         int maxNumPairs, hkPadSpu<int> &numPairsSkippedOut);
};
template <class Pair>
static inline Pair *emit(const hkAabb16 &a,
                         const hkAabb16 &b, Pair *__restrict out,
                         const Pair *end, hkPadSpu<int> &skipped) {
  if (out < end) {
    a.getKey(out->m_keyA);
    b.getKey(out->m_keyB);
    ++out;
  } else {
    skipped = int(skipped) + 1;
  }
  return out;
}
template <class AABB, class KeyPair>
static __forceinline KeyPair *
scan(const AABB *pa, const AABB *__restrict boxes, const unsigned short *lo,
     const unsigned short *hi, KeyPair *__restrict out, const KeyPair *end,
     hkPadSpu<int> &numPairsSkippedOut) {
  unsigned maxX = pa->m_max[0];
  hkIntVector yz, minA, maxA;
  yz.load<4>(reinterpret_cast<const hkUint32 *>(pa));
  yz.setShiftLeft128<2>(yz);
  maxA.setBroadcast<2>(yz);
  minA.setBroadcast<0>(yz);
  hkIntVector signMask;
  signMask.m_quad = hk1AxisSweepT_andBitsCst;
  while (boxes[0].m_min[0] <= maxX) {
    hkIntVector minB, maxB, overlap, zero;
    minB.loadNotAligned<4>(reinterpret_cast<const hkUint32 *>(lo));
    maxB.loadNotAligned<4>(reinterpret_cast<const hkUint32 *>(hi));
    minB.setSubU32(maxA, minB);
    maxB.setSubU32(maxB, minA);
    overlap.setOr(minB, maxB);
    overlap.setAnd(overlap, signMask);
    zero.setZero();
    int hit = overlap.compareEqualS32(zero).getMask();
    if (hit) {
      if (hit & 1)
        out = emit(*pa, boxes[0], out, end, numPairsSkippedOut);
      if ((hit & 2) && boxes[1].m_min[0] <= maxX)
        out = emit(*pa, boxes[1], out, end, numPairsSkippedOut);
      if ((hit & 4) && boxes[2].m_min[0] <= maxX)
        out = emit(*pa, boxes[2], out, end, numPairsSkippedOut);
      if ((hit & 8) && boxes[3].m_min[0] <= maxX)
        out = emit(*pa, boxes[3], out, end, numPairsSkippedOut);
    }
    boxes += 4;
    lo += 8;
    hi += 8;
  }
  return out;
}
// src: PC_PDB_2019 0x1419e6cc0
template <typename T, typename AABB>
int hk1AxisSweepT<T, AABB>::collideSIMD(const AABB *pa, int numA, void *buffer,
                                        int bufferSizeInBytes,
                                        KeyPair *__restrict pairsOut,
                                        int maxNumPairs,
                                        hkPadSpu<int> &numPairsSkippedOut) {
  unsigned short *minYZ = static_cast<unsigned short *>(buffer);
  unsigned short *maxYZ = minYZ + 2 * ((numA + 3) & ~3) + 16;
  int i = 0;
  for (; i < numA; i += 4) {
    hkIntVector a;
    a.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i]));
    hkIntVector b;
    b.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 1]));
    hkIntVector c;
    c.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 2]));
    hkIntVector d;
    d.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 3]));
    a.setShiftLeft128<2>(a);
    b.setShiftLeft128<2>(b);
    c.setShiftLeft128<2>(c);
    d.setShiftLeft128<2>(d);
    a.setPermutation<hkVectorPermutation::XZYW>(a);
    b.setPermutation<hkVectorPermutation::XZYW>(b);
    c.setPermutation<hkVectorPermutation::XZYW>(c);
    d.setPermutation<hkVectorPermutation::XZYW>(d);
    hkIntVector ac, bd, min4, max4;
    ac.setMergeHead32(a, c);
    bd.setMergeHead32(b, d);
    min4.setMergeHead32(ac, bd);
    max4.setMergeTail32(ac, bd);
    min4.store<4>(reinterpret_cast<hkUint32 *>(minYZ + 2 * i));
    max4.store<4>(reinterpret_cast<hkUint32 *>(maxYZ + 2 * i));
  }
  const __m128i sentinel = hk1AxisSweepT_unsigned_int_hkAabb16_collideSIMD_maxU16;
  _mm_store_si128(reinterpret_cast<__m128i *>(maxYZ + 2 * i),
                  _mm_setzero_si128());
  _mm_store_si128(reinterpret_cast<__m128i *>(minYZ + 2 * i), sentinel);
  KeyPair *end = pairsOut + maxNumPairs;
  KeyPair *out = pairsOut;
  numPairsSkippedOut = 0;
  for (--numA; numA > 0; --numA, ++pa) {
    minYZ += 2;
    maxYZ += 2;
    out = scan(pa, pa + 1, minYZ, maxYZ, out, end, numPairsSkippedOut);
  }
  return int(out - pairsOut);
}
template class hk1AxisSweepT<unsigned, hkAabb16>;
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_collideSIMD_hk1AxisSweep16_2

// @f4 0x1419e6fb0  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:371
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collideSIMD_hk1AxisSweep16 {
// src: PDB 1.10.155 for the size (16 bytes, the base of hkAabb24_16_24_WithKey); field names reasoned.
// 24 bits of x, 16 of y and 24 of z per corner: the high dword of each corner holds the x bits the sweep sorts and
// compares on, bytes 2..5 of each corner hold y and z.
struct hkAabb24_16_24
{
    hkUint32 m_min[2];
    hkUint32 m_max[2];
};

// src: PDB 1.10.155
struct __declspec(align(16)) hkAabb24_16_24_WithKey : public hkAabb24_16_24
{
    hkUint32 m_key;
};

// The sign bits of the y and z halves of a packed corner dword.
extern const __m128i hk1AxisSweepT_andBitsCst;

// src: PC_PDB_2019 (Havok/Common/Base/Algorithm/Collide/1AxisSweep16)
template <typename KEY, typename AABB>
struct hk1AxisSweepT
{
    struct KeyPair
    {
        KEY m_keyA;
        KEY m_keyB;
    };

    static int collideSIMD(const AABB* pa, int numA, void* buffer, int bufferSizeInBytes,
        KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped);
    static int collideSIMD(const AABB* pa, int numA, const AABB* pb, int numB, void* buffer, int bufferSizeInBytes,
        KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped);
};

// src: PC_PDB_2019 (hk1AxisSweepT_scanListSIMD<flip, KEY, AABB>, its out-of-line copies are 0x1419e3a40..0x1419e4210)
// Sweeps one aabb against the run of list aabbs that start inside its x extent, four at a time: the y and z overlap
// of four list aabbs is tested at once on their packed corner dwords (minPtr / maxPtr), x is checked per aabb.
template <int flip, typename KEY, typename AABB>
__forceinline typename hk1AxisSweepT<KEY, AABB>::KeyPair* hk1AxisSweepT_scanListSIMD(const AABB& query,
    const AABB* __restrict pb, const hkUint16* minPtr, const hkUint16* maxPtr,
    typename hk1AxisSweepT<KEY, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<KEY, AABB>::KeyPair* pairsEnd, hkPadSpu<int>& numPairsSkipped)
{
    hkIntVector q; q.load<4>((const hkUint32*)&query);
    q.setShiftLeft128<2>(q);
    const hkUint32 maxX = query.m_max[1];
    hkIntVector queryMax; queryMax.setBroadcast<2>(q);
    hkIntVector queryMin; queryMin.setBroadcast<0>(q);
    hkIntVector mask; mask.load<4>((const hkUint32*)&hk1AxisSweepT_andBitsCst);

    const AABB* __restrict b = pb;
    while (b->m_min[1] <= maxX)
    {
        hkIntVector listMin; listMin.loadNotAligned<4>((const hkUint32*)minPtr);
        hkIntVector listMax; listMax.loadNotAligned<4>((const hkUint32*)maxPtr);
        listMax.setSubU32(listMax, queryMin);
        listMin.setSubU32(queryMax, listMin);
        listMax.setOr(listMax, listMin);
        listMax.setAnd(listMax, mask);
        const int hits = listMax.equalZeroS32().getMask();
        if (hits)
        {
            if (hits & 1)
            {
                if (pairsOut < pairsEnd)
                {
                    pairsOut->m_keyA = flip ? b[0].m_key : query.m_key;
                    pairsOut->m_keyB = flip ? query.m_key : b[0].m_key;
                    pairsOut++;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
            if (hits & 2)
            {
                if (b[1].m_min[1] <= maxX)
                {
                    if (pairsOut < pairsEnd)
                    {
                        pairsOut->m_keyA = flip ? b[1].m_key : query.m_key;
                        pairsOut->m_keyB = flip ? query.m_key : b[1].m_key;
                        pairsOut++;
                    }
                    else
                    {
                        ++numPairsSkipped;
                    }
                }
            }
            if (hits & 4)
            {
                if (b[2].m_min[1] <= maxX)
                {
                    if (pairsOut < pairsEnd)
                    {
                        pairsOut->m_keyA = flip ? b[2].m_key : query.m_key;
                        pairsOut->m_keyB = flip ? query.m_key : b[2].m_key;
                        pairsOut++;
                    }
                    else
                    {
                        ++numPairsSkipped;
                    }
                }
            }
            if (hits & 8)
            {
                if (b[3].m_min[1] <= maxX)
                {
                    if (pairsOut < pairsEnd)
                    {
                        pairsOut->m_keyA = flip ? b[3].m_key : query.m_key;
                        pairsOut->m_keyB = flip ? query.m_key : b[3].m_key;
                        pairsOut++;
                    }
                    else
                    {
                        ++numPairsSkipped;
                    }
                }
            }
        }
        b += 4;
        minPtr += 8;
        maxPtr += 8;
    }
    return pairsOut;
}

// src: PC_PDB_2019 0x1419e6fb0
template <typename KEY, typename AABB>
int hk1AxisSweepT<KEY, AABB>::collideSIMD(const AABB* pa, int numA, const AABB* pb, int numB, void* buffer,
    int bufferSizeInBytes, KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped)
{
    const KeyPair* pairsEnd = pairsOut + maxNumPairs;
    KeyPair* __restrict pairs = pairsOut;
    numPairsSkipped = 0;

    // Transpose the y/z corner dwords of the a aabbs into a min and a max array, four aabbs at a time.
    hkUint16* minPtrB = (hkUint16*)buffer;
    hkUint16* maxPtrB = minPtrB + numB + 8;
    hkUint16* minPtrA = minPtrB;
    hkUint16* maxPtrA = maxPtrB;
    for (int i = 0; i < numA; i += 4)
    {
        hkIntVector a0; a0.load<4>((const hkUint32*)&pa[i + 0]);
        hkIntVector a1; a1.load<4>((const hkUint32*)&pa[i + 1]);
        hkIntVector a2; a2.load<4>((const hkUint32*)&pa[i + 2]);
        hkIntVector a3; a3.load<4>((const hkUint32*)&pa[i + 3]);
        a0.setShiftLeft128<2>(a0);
        a1.setShiftLeft128<2>(a1);
        a2.setShiftLeft128<2>(a2);
        a3.setShiftLeft128<2>(a3);
        a0.setPermutation<hkVectorPermutation::XZYW>(a0);
        a1.setPermutation<hkVectorPermutation::XZYW>(a1);
        a2.setPermutation<hkVectorPermutation::XZYW>(a2);
        a3.setPermutation<hkVectorPermutation::XZYW>(a3);
        hkIntVector a02; a02.setMergeHead32(a0, a2);
        hkIntVector a13; a13.setMergeHead32(a1, a3);
        hkIntVector mins; mins.setMergeHead32(a02, a13);
        hkIntVector maxs; maxs.setMergeTail32(a02, a13);
        mins.store<4>((hkUint32*)(minPtrB + i * 2));
        maxs.store<4>((hkUint32*)(maxPtrB + i * 2));
    }

    // Sweep both lists in x order: whichever aabb starts first is tested against the other list.
    for (;;)
    {
        if (pb->m_min[1] < pa->m_min[1])
        {
            pairs = hk1AxisSweepT_scanListSIMD<1, KEY, AABB>(*pb, pa, minPtrB, maxPtrB, pairs, pairsEnd, numPairsSkipped);
            pb++;
            minPtrB += 2;
            maxPtrB += 2;
            if (--numB <= 0)
            {
                break;
            }
        }
        else
        {
            pairs = hk1AxisSweepT_scanListSIMD<0, KEY, AABB>(*pa, pb, minPtrA, maxPtrA, pairs, pairsEnd, numPairsSkipped);
            pa++;
            minPtrA += 2;
            maxPtrA += 2;
            if (--numA <= 0)
            {
                break;
            }
        }
    }
    return int(pairs - pairsOut);
}

template int hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::collideSIMD(const hkAabb24_16_24_WithKey*, int,
    const hkAabb24_16_24_WithKey*, int, void*, int, KeyPair* __restrict, int, hkPadSpu<int>&);
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collideSIMD_hk1AxisSweep16

// @f4 0x1419e7360  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:248
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collideSIMD_hk1AxisSweep16_2 {
struct __declspec(align(16)) hkAabb24_16_24 {
  union Coords {
    unsigned __int64 m_u64;
    unsigned m_words[2];
  };
  Coords m_min, m_max;
};
struct hkAabb24_16_24_WithKey : hkAabb24_16_24 {
  unsigned m_key;
};
extern const __m128i hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collideSIMD_maxU16;
extern const __m128i hk1AxisSweepT_andBitsCst;

template <typename T, typename AABB> class hk1AxisSweepT {
public:
  struct KeyPair {
    T m_keyA, m_keyB;
  };
  static int collideSIMD(const AABB *pa, int numA, void *buffer,
                         int bufferSizeInBytes, KeyPair *__restrict pairsOut,
                         int maxNumPairs, hkPadSpu<int> &numPairsSkippedOut);
};
template <class Pair>
static inline Pair *emit(const hkAabb24_16_24_WithKey &a,
                         const hkAabb24_16_24_WithKey &b, Pair *__restrict out,
                         const Pair *end, hkPadSpu<int> &skipped) {
  if (out < end) {
    out->m_keyA = a.m_key;
    out->m_keyB = b.m_key;
    ++out;
  } else {
    skipped = int(skipped) + 1;
  }
  return out;
}
template <class AABB, class KeyPair>
static __forceinline KeyPair *
scan(const AABB *pa, const AABB *__restrict boxes, const unsigned short *lo,
     const unsigned short *hi, KeyPair *__restrict out, const KeyPair *end,
     hkPadSpu<int> &numPairsSkippedOut) {
  unsigned maxX = pa->m_max.m_words[1];
  hkIntVector yz, minA, maxA;
  yz.load<4>(reinterpret_cast<const hkUint32 *>(pa));
  yz.setShiftLeft128<2>(yz);
  maxA.setBroadcast<2>(yz);
  minA.setBroadcast<0>(yz);
  hkIntVector signMask;
  signMask.m_quad = hk1AxisSweepT_andBitsCst;
  while (boxes[0].m_min.m_words[1] <= maxX) {
    hkIntVector minB, maxB, overlap, zero;
    minB.loadNotAligned<4>(reinterpret_cast<const hkUint32 *>(lo));
    maxB.loadNotAligned<4>(reinterpret_cast<const hkUint32 *>(hi));
    minB.setSubU32(maxA, minB);
    maxB.setSubU32(maxB, minA);
    overlap.setOr(minB, maxB);
    overlap.setAnd(overlap, signMask);
    zero.setZero();
    int hit = overlap.compareEqualS32(zero).getMask();
    if (hit) {
      if (hit & 1)
        out = emit(*pa, boxes[0], out, end, numPairsSkippedOut);
      if ((hit & 2) && boxes[1].m_min.m_words[1] <= maxX)
        out = emit(*pa, boxes[1], out, end, numPairsSkippedOut);
      if ((hit & 4) && boxes[2].m_min.m_words[1] <= maxX)
        out = emit(*pa, boxes[2], out, end, numPairsSkippedOut);
      if ((hit & 8) && boxes[3].m_min.m_words[1] <= maxX)
        out = emit(*pa, boxes[3], out, end, numPairsSkippedOut);
    }
    boxes += 4;
    lo += 8;
    hi += 8;
  }
  return out;
}
// src: PC_PDB_2019 0x1419e7360
template <typename T, typename AABB>
int hk1AxisSweepT<T, AABB>::collideSIMD(const AABB *pa, int numA, void *buffer,
                                        int bufferSizeInBytes,
                                        KeyPair *__restrict pairsOut,
                                        int maxNumPairs,
                                        hkPadSpu<int> &numPairsSkippedOut) {
  unsigned short *minYZ = static_cast<unsigned short *>(buffer);
  unsigned short *maxYZ = minYZ + 2 * ((numA + 3) & ~3) + 16;
  int i = 0;
  for (; i < numA; i += 4) {
    hkIntVector a;
    a.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i]));
    hkIntVector b;
    b.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 1]));
    hkIntVector c;
    c.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 2]));
    hkIntVector d;
    d.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 3]));
    a.setShiftLeft128<2>(a);
    b.setShiftLeft128<2>(b);
    c.setShiftLeft128<2>(c);
    d.setShiftLeft128<2>(d);
    a.setPermutation<hkVectorPermutation::XZYW>(a);
    b.setPermutation<hkVectorPermutation::XZYW>(b);
    c.setPermutation<hkVectorPermutation::XZYW>(c);
    d.setPermutation<hkVectorPermutation::XZYW>(d);
    hkIntVector ac, bd, min4, max4;
    ac.setMergeHead32(a, c);
    bd.setMergeHead32(b, d);
    min4.setMergeHead32(ac, bd);
    max4.setMergeTail32(ac, bd);
    min4.store<4>(reinterpret_cast<hkUint32 *>(minYZ + 2 * i));
    max4.store<4>(reinterpret_cast<hkUint32 *>(maxYZ + 2 * i));
  }
  const __m128i sentinel = hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collideSIMD_maxU16;
  _mm_store_si128(reinterpret_cast<__m128i *>(maxYZ + 2 * i),
                  _mm_setzero_si128());
  _mm_store_si128(reinterpret_cast<__m128i *>(minYZ + 2 * i), sentinel);
  KeyPair *end = pairsOut + maxNumPairs;
  KeyPair *out = pairsOut;
  numPairsSkippedOut = 0;
  for (--numA; numA > 0; --numA, ++pa) {
    minYZ += 2;
    maxYZ += 2;
    out = scan(pa, pa + 1, minYZ, maxYZ, out, end, numPairsSkippedOut);
  }
  return int(out - pairsOut);
}
template class hk1AxisSweepT<unsigned, hkAabb24_16_24_WithKey>;
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collideSIMD_hk1AxisSweep16_2

// @f4 0x1419e7650  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:437
namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hk1AxisSweep16 {
struct hkAabb16
{
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_pad;
    void hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hk1AxisSweep16(int size);
};

struct SortData16
{
    uint16_t m_key;
    uint16_t m_index;
};

struct ArraySortData16
{
    SortData16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ArrayAabb16
{
    hkAabb16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hkArray(hkAabb16* aabbs, int size, ArraySortData16& sortBuffer, ArrayAabb16& tempAabbs);

void hkAabb16::hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hk1AxisSweep16(int size)
{
    ArraySortData16 sortBuffer;
    ArrayAabb16 tempAabbs;

    hkAabb16* aabbData = 0;
    int reqBytes;
    unsigned int sortCap = (size * 2 + 6) & ~7;
    int sortSize = sortCap;
    SortData16* sortData;
    if (sortSize != 0)
    {
        reqBytes = sortCap * 4;
        sortData = (SortData16*)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
        sortCap = reqBytes / 4;
    }
    else
    {
        sortData = 0;
    }
    sortBuffer.m_size = sortSize;
    sortCap = sortCap != 0 ? sortCap : (int)0x80000000;
    sortBuffer.m_data = sortData;
    sortBuffer.m_capacityAndFlags = sortCap;

    int aabbCap = size;
    if (size != 0)
    {
        reqBytes = size * 16;
        aabbData = (hkAabb16*)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
        aabbCap = reqBytes / 16;
    }
    aabbCap = aabbCap != 0 ? aabbCap : (int)0x80000000;
    tempAabbs.m_data = aabbData;
    tempAabbs.m_size = size;
    tempAabbs.m_capacityAndFlags = aabbCap;

    hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hkArray(this, size, sortBuffer, tempAabbs);

    if (aabbCap >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(aabbData, (aabbCap & 0x3fffffff) * 16);
    }
    if ((int)sortCap >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(sortData, (sortCap & 0x3fffffff) * 4);
    }
}
}   // namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hk1AxisSweep16

// @f4 0x1419e7790  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:447
namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hkArray {
__declspec(align(16)) struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

struct hkString
{
    static void memCpy16(void* dst, const void* src, int numQuads)
    {
        const __m128* srcQuad = reinterpret_cast<const __m128*>(src);
        __m128* dstQuad = reinterpret_cast<__m128*>(dst);
        for (int i = numQuads; i != 0; i--)
            *(dstQuad++) = *(srcQuad++);
    }
};



struct hkRadixSort
{
    struct SortData16
    {
        unsigned short m_key;
        unsigned short m_userData;
    };
    static void sort16(SortData16* data, int numPoints, SortData16* buffer);
};

template <class K, class A>
class hk1AxisSweepT
{
public:
    static void sortAabbs(A* aabbs, int size, hkArray<hkRadixSort::SortData16, hkContainerHeapAllocator>& sortBuffer,
                          hkArray<A, hkContainerHeapAllocator>& tempAabbs);
};

// src: PC_PDB_2019 0x1419e7790
template <>
void hk1AxisSweepT<unsigned short, hkAabb16>::sortAabbs(hkAabb16* aabbs, int size,
    hkArray<hkRadixSort::SortData16, hkContainerHeapAllocator>& sortBuffer,
    hkArray<hkAabb16, hkContainerHeapAllocator>& tempAabbs)
{
    hkRadixSort::SortData16* sortData = sortBuffer.begin();
    int size4 = (size + 3) & ~3;
    {
        for (int i = 0; i < size4; i++)
        {
            hkRadixSort::SortData16& sd = sortData[i];
            sd.m_key = aabbs[i].m_min[0];
            sd.m_userData = (unsigned short)(i);
        }
        for (int i = size; i < size4; i++)
        {
            sortData[i].m_key = 0xffff;
        }
    }
    hkRadixSort::sort16(sortData, size4, sortBuffer.begin() + size4);
    for (int i = 0; i < size; i++)
        tempAabbs[i] = aabbs[sortData[i].m_userData];
    hkString::memCpy16(aabbs, tempAabbs.begin(), size);
}
}   // namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hkArray

// @f4 0x1419e7890  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:437
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hk1AxisSweep16 {
struct hkAabb16
{
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_pad;
    void hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hk1AxisSweep16(int size);
};

struct SortData16
{
    uint16_t m_key;
    uint16_t m_index;
};

struct ArraySortData16
{
    SortData16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ArrayAabb16
{
    hkAabb16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hkArray(hkAabb16* aabbs, int size, ArraySortData16& sortBuffer, ArrayAabb16& tempAabbs);

void hkAabb16::hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hk1AxisSweep16(int size)
{
    ArraySortData16 sortBuffer;
    ArrayAabb16 tempAabbs;

    hkAabb16* aabbData = 0;
    int reqBytes;
    unsigned int sortCap = (size * 2 + 6) & ~7;
    int sortSize = sortCap;
    SortData16* sortData;
    if (sortSize != 0)
    {
        reqBytes = sortCap * 4;
        sortData = (SortData16*)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
        sortCap = reqBytes / 4;
    }
    else
    {
        sortData = 0;
    }
    sortBuffer.m_size = sortSize;
    sortCap = sortCap != 0 ? sortCap : (int)0x80000000;
    sortBuffer.m_data = sortData;
    sortBuffer.m_capacityAndFlags = sortCap;

    int aabbCap = size;
    if (size != 0)
    {
        reqBytes = size * 16;
        aabbData = (hkAabb16*)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
        aabbCap = reqBytes / 16;
    }
    aabbCap = aabbCap != 0 ? aabbCap : (int)0x80000000;
    tempAabbs.m_data = aabbData;
    tempAabbs.m_size = size;
    tempAabbs.m_capacityAndFlags = aabbCap;

    hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hkArray(this, size, sortBuffer, tempAabbs);

    if (aabbCap >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(aabbData, (aabbCap & 0x3fffffff) * 16);
    }
    if ((int)sortCap >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(sortData, (sortCap & 0x3fffffff) * 4);
    }
}
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hk1AxisSweep16

// @f4 0x1419e79d0  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:447
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hkArray {
/// A 16 bit integer AABB.
struct hkAabb16
{
	public:

		__declspec(align(16)) hkUint16 m_min[3];
		hkUint16 m_key;
		hkUint16 m_max[3];
		hkUint16 m_key1;
};

class hkRadixSort
{
	public:

		__declspec(align(4)) struct SortData16
		{
			union
			{
				hkUint16 m_key;
				hkUint8 m_keys[2];
			};
			hkUint16 m_userData;
		};

			/// sort data according to m_key
		static void __cdecl sort16( SortData16* data, int numData, SortData16* buffer );
};

/// Fast 1-axis sweep implementation
template <typename T, typename AABB>
class hk1AxisSweepT
{
	public:

		static void __cdecl sortAabbs(AABB* aabbs, int size);

		static void __cdecl sortAabbs(AABB* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<AABB>& tempAabbs);
};

// src: PC_PDB_2019 0x1419e79d0
template <typename T, typename AABB>
void __cdecl hk1AxisSweepT<T, AABB>::sortAabbs(AABB* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<AABB>& tempAabbs)
{
	int numPadded = (size + 3) & ~3;
	hkRadixSort::SortData16* sortData = sortBuffer.begin();
	for (int i = 0; i < numPadded; i++)
	{
		hkRadixSort::SortData16& entry = sortData[i];
		entry.m_key = aabbs[i].m_min[0];
		entry.m_userData = hkUint16(i);
	}
	for (int i = size; i < numPadded; i++)
	{
		sortData[i].m_key = 0xffff;
	}

	hkRadixSort::sort16(sortData, numPadded, sortBuffer.begin() + numPadded);

	for (int i = 0; i < size; i++)
	{
		tempAabbs[i] = aabbs[sortData[i].m_userData];
	}
	hkString::memCpy16(aabbs, tempAabbs.begin(), size);
}

template void __cdecl hk1AxisSweepT<hkUint32, hkAabb16>::sortAabbs(hkAabb16* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<hkAabb16>& tempAabbs);
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hkArray

// @f4 0x1419e7ad0  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:437
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hk1AxisSweep16 {
struct hkAabb16
{
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_pad;
    void hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hk1AxisSweep16(int size);
};

struct SortData16
{
    uint16_t m_key;
    uint16_t m_index;
};

struct ArraySortData16
{
    SortData16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ArrayAabb16
{
    hkAabb16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hkArray(hkAabb16* aabbs, int size, ArraySortData16& sortBuffer, ArrayAabb16& tempAabbs);

void hkAabb16::hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hk1AxisSweep16(int size)
{
    ArraySortData16 sortBuffer;
    ArrayAabb16 tempAabbs;

    hkAabb16* aabbData = 0;
    int reqBytes;
    unsigned int sortCap = (size * 2 + 6) & ~7;
    int sortSize = sortCap;
    SortData16* sortData;
    if (sortSize != 0)
    {
        reqBytes = sortCap * 4;
        (&sortBuffer.m_data)[0] = (SortData16*)((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
        sortData = sortBuffer.m_data;
        sortCap = reqBytes / 4;
    }
    else
    {
        sortData = 0;
    }
    sortBuffer.m_size = sortSize;
    sortCap = sortCap != 0 ? sortCap : (int)0x80000000;
    sortBuffer.m_data = sortData;
    sortBuffer.m_capacityAndFlags = sortCap;

    int aabbCap = size;
    if (size != 0)
    {
        reqBytes = size * 32;
        (&tempAabbs.m_data)[0] = (hkAabb16*)((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
        aabbData = tempAabbs.m_data;
        aabbCap = reqBytes / 32;
    }
    aabbCap = aabbCap != 0 ? aabbCap : (int)0x80000000;
    tempAabbs.m_data = aabbData;
    (&tempAabbs.m_size)[0] = size;
    tempAabbs.m_capacityAndFlags = aabbCap;

    hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hkArray(this, size, sortBuffer, tempAabbs);

    if (aabbCap >= 0)
    {
        ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->bufFree(aabbData, (aabbCap & 0x3fffffff) * 32);
    }
    if ((int)sortCap >= 0)
    {
        ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->bufFree(sortData, (sortCap & 0x3fffffff) * 4);
    }
}
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hk1AxisSweep16

// @f4 0x1419e7c10  Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16.cpp:447
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hkArray {
// hkAabb20.h
struct hkAabb24_16_24
{
	union Coords
	{
		hkUint64 m_u64;
		struct
		{
			hkUint32 m_lyzzz;
			hkUint32 m_xxxhy;
		} m_comp;
	};

	__declspec(align(16)) Coords m_min;
	Coords m_max;
};

struct hkAabb24_16_24_WithKey : public hkAabb24_16_24
{
	__forceinline hkUint32 getMinXSortKey() const { return m_min.m_comp.m_xxxhy; }

	hkUint32 m_key;
};

// hkRadixSort.h
class hkRadixSort
{
	public:

		__declspec(align(4)) struct SortData16
		{
			union
			{
				hkUint16 m_key;
				hkUint8 m_keys[2];
			};
			hkUint16 m_userData;
		};

		static void __cdecl sort16( SortData16* data, int numData, SortData16* buffer );
};

// hk1AxisSweep16.h
template <typename T, typename AABB>
class hk1AxisSweepT
{
	public:

		static void __cdecl sortAabbs(AABB* aabbs, int size);

		static void __cdecl sortAabbs(AABB* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<AABB>& tempAabbs);
};

// src: PC_PDB_2019 0x1419e7c10
template <typename T, typename AABB>
void __cdecl hk1AxisSweepT<T, AABB>::sortAabbs(AABB* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<AABB>& tempAabbs)
{
	int numPadded = (size + 3) & ~3;
	hkRadixSort::SortData16* sortData = sortBuffer.begin();
	for (int i = 0; i < numPadded; i++)
	{
		hkRadixSort::SortData16& entry = sortData[i];
		entry.m_key = hkUint16(aabbs[i].getMinXSortKey());
		entry.m_userData = hkUint16(i);
	}
	for (int i = size; i < numPadded; i++)
	{
		sortData[i].m_key = 0xffff;
	}

	hkRadixSort::sort16(sortData, numPadded, sortBuffer.begin() + numPadded);

	for (int i = 0; i < size; i++)
	{
		tempAabbs[i] = aabbs[sortData[i].m_userData];
	}
	hkString::memCpy16(aabbs, tempAabbs.begin(), size * (sizeof(AABB) / 16));
}

template void __cdecl hk1AxisSweepT<hkUint32, hkAabb24_16_24_WithKey>::sortAabbs(hkAabb24_16_24_WithKey* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<hkAabb24_16_24_WithKey>& tempAabbs);
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hkArray
