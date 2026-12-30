#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// src: Reasoned names for the packed Y and Z bounds.
static inline unsigned int MinYz(const hkAabb16& box)
{
    unsigned int packed;
    memcpy(&packed, &box.m_min[1], sizeof(packed));
    return packed;
}

static inline unsigned int MaxYz(const hkAabb16& box)
{
    unsigned int packed;
    memcpy(&packed, &box.m_max[1], sizeof(packed));
    return packed;
}

// src: Reasoned name for the 32-bit key stored in two halves.
static inline unsigned int BoundKey(const hkAabb16& box)
{
    return unsigned int(box.m_key) | (unsigned int(box.m_key1) << 16);
}

// src: Reasoned name. The sign bit of each packed lane marks separation on that axis.
static inline unsigned __int64 YzSeparation(const hkAabb16& query, const hkAabb16& candidate)
{
    return (unsigned __int64(MaxYz(query) - MinYz(candidate)) |
               unsigned __int64(MaxYz(candidate) - MinYz(query))) &
        0x80008000u;
}

// src: PC_PDB_2019 0x1419e4d10
template <typename KEY, typename BOUNDS>
class hk1AxisSweepT
{
public:
    // src: PC_PDB_2019 0x1419e4d10. The fields carry the keys from lists A and B.
    struct KeyPair
    {
        KEY m_keyA;
        KEY m_keyB;
    };

    // src: Reasoned name. Counts the pair as skipped when the array is full.
    template <int ORDER>
    static KeyPair* AddPair(KeyPair* pairsOut, const KeyPair* end, const BOUNDS& query, const BOUNDS& candidate,
        hkPadSpu<int>& numPairsSkipped)
    {
        if (pairsOut < end)
        {
            if (ORDER)
            {
                pairsOut->m_keyA = BoundKey(candidate);
                pairsOut->m_keyB = BoundKey(query);
            }
            else
            {
                pairsOut->m_keyA = BoundKey(query);
                pairsOut->m_keyB = BoundKey(candidate);
            }
            ++pairsOut;
        }
        else
        {
            ++numPairsSkipped;
        }

        return pairsOut;
    }

    static int collide(const BOUNDS* pa, int numA, const BOUNDS* pb, int numB, KeyPair* __restrict pairsOut,
        int maxNumPairs, hkPadSpu<int>& numPairsSkipped);
};

// src: PC_PDB_2019 0x1419e2ca0 and 0x1419e3160
// The lists have padding for the four-box reads at the end of the sweep window.
template <int ORDER, typename KEY, typename BOUNDS>
__forceinline typename hk1AxisSweepT<KEY, BOUNDS>::KeyPair* hk1AxisSweepT_scanList(const BOUNDS& query,
    const BOUNDS* __restrict sxyz, typename hk1AxisSweepT<KEY, BOUNDS>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<KEY, BOUNDS>::KeyPair* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    const unsigned int sweepMax = query.m_max[0];
    for (; sxyz[0].m_min[0] <= sweepMax; sxyz += 4)
    {
        const unsigned __int64 separation[] = {
            YzSeparation(query, sxyz[0]),
            YzSeparation(query, sxyz[1]),
            YzSeparation(query, sxyz[2]),
            YzSeparation(query, sxyz[3])
        };
        // Q14: Intersect three masks before testing the remaining candidate.
        const int lastCheck = ORDER ? 0 : 1;
        unsigned __int64 common = separation[3];
        for (int candidate = 2; candidate >= 0; --candidate)
        {
            if (candidate != lastCheck)
                common &= separation[candidate];
        }
        if ((common & separation[lastCheck]) != 0)
            continue;

        if (separation[0] == 0)
        {
            pairsOut = hk1AxisSweepT<KEY, BOUNDS>::template AddPair<ORDER>(
                pairsOut, end, query, sxyz[0], numPairsSkipped);
        }
        if (separation[1] == 0 && sxyz[1].m_min[0] <= sweepMax)
        {
            pairsOut = hk1AxisSweepT<KEY, BOUNDS>::template AddPair<ORDER>(
                pairsOut, end, query, sxyz[1], numPairsSkipped);
        }
        if (separation[2] == 0 && sxyz[2].m_min[0] <= sweepMax)
        {
            pairsOut = hk1AxisSweepT<KEY, BOUNDS>::template AddPair<ORDER>(
                pairsOut, end, query, sxyz[2], numPairsSkipped);
        }
        if (separation[3] == 0 && sxyz[3].m_min[0] <= sweepMax)
        {
            pairsOut = hk1AxisSweepT<KEY, BOUNDS>::template AddPair<ORDER>(
                pairsOut, end, query, sxyz[3], numPairsSkipped);
        }
    }

    return pairsOut;
}

// src: PC_PDB_2019 0x1419e4d10
// The box at the lower address drives the scan over the other list.
template <>
int hk1AxisSweepT<unsigned int, hkAabb16>::collide(const hkAabb16* pa, int numA, const hkAabb16* pb, int numB,
    KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped)
{
    const KeyPair* const end = pairsOut + maxNumPairs;
    numPairsSkipped = 0;
    KeyPair* pairs = pairsOut;

    for (;;)
    {
        if (pb < pa)
        {
            pairs = hk1AxisSweepT_scanList<1, unsigned int, hkAabb16>(*pb, pa, pairs, end, numPairsSkipped);
            ++pb;
            if (--numB <= 0)
                break;
        }
        else
        {
            pairs = hk1AxisSweepT_scanList<0, unsigned int, hkAabb16>(*pa, pb, pairs, end, numPairsSkipped);
            ++pa;
            if (--numA <= 0)
                break;
        }
    }

    return int(pairs - pairsOut);
}
