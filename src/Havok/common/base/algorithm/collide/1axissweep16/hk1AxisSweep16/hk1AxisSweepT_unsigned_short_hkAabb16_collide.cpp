#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x1419e4810
template <typename Key, typename Aabb>
class hk1AxisSweepT
{
public:
    struct KeyPair
    {
        // src: reasoned names for the keys from the two input lists.
        Key m_keyA;
        Key m_keyB;
    };

    static int collide(const Aabb* pa, int numA, const Aabb* pb, int numB,
                       KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped);
};

// src: reasoned name. Subtraction tests the two packed transverse axes.
static __forceinline unsigned __int64 transverseSeparation(const hkAabb16& query, const hkAabb16& candidate)
{
    const unsigned int queryMax = *reinterpret_cast<const unsigned int*>(&query.m_max[1]);
    const unsigned int queryMin = *reinterpret_cast<const unsigned int*>(&query.m_min[1]);
    const unsigned int candidateMax = *reinterpret_cast<const unsigned int*>(&candidate.m_max[1]);
    const unsigned int candidateMin = *reinterpret_cast<const unsigned int*>(&candidate.m_min[1]);
    return (static_cast<unsigned __int64>(queryMax - candidateMin) |
            static_cast<unsigned __int64>(candidateMax - queryMin)) & 0x80008000ULL;
}

// src: PC_PDB_2019 0x1419e2b20, 0x1419e2fe0
template <int Order, typename Key, typename Aabb>
__forceinline typename hk1AxisSweepT<Key, Aabb>::KeyPair* hk1AxisSweepT_scanList(
    const Aabb& query, const Aabb* __restrict scan,
    typename hk1AxisSweepT<Key, Aabb>::KeyPair* __restrict pair,
    const typename hk1AxisSweepT<Key, Aabb>::KeyPair* __restrict pairsEnd,
    hkPadSpu<int>& numPairsSkipped)
{
    typedef typename hk1AxisSweepT<Key, Aabb>::KeyPair KeyPair;

    // Q14: Advance the output cursor before filling each reserved pair.
    const unsigned int maxX = query.m_max[0];
    if (scan->m_min[0] > maxX)
        return pair;

    do
    {
        const unsigned __int64 separation0 = transverseSeparation(query, scan[0]);
        const unsigned __int64 separation1 = transverseSeparation(query, scan[1]);
        const unsigned __int64 separation2 = transverseSeparation(query, scan[2]);
        const unsigned __int64 separation3 = transverseSeparation(query, scan[3]);
        if ((separation0 & separation1 & separation2 & separation3) == 0)
        {
            if (separation0 == 0)
            {
                if (pair < pairsEnd)
                {
                    ++pair;
                    KeyPair& output = pair[-1];
                    output.m_keyA = Order == 0 ? query.m_key : scan[0].m_key;
                    output.m_keyB = Order == 0 ? scan[0].m_key : query.m_key;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
            if (separation1 == 0 && scan[1].m_min[0] <= maxX)
            {
                if (pair < pairsEnd)
                {
                    ++pair;
                    KeyPair& output = pair[-1];
                    output.m_keyA = Order == 0 ? query.m_key : scan[1].m_key;
                    output.m_keyB = Order == 0 ? scan[1].m_key : query.m_key;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
            if (separation2 == 0 && scan[2].m_min[0] <= maxX)
            {
                if (pair < pairsEnd)
                {
                    ++pair;
                    KeyPair& output = pair[-1];
                    output.m_keyA = Order == 0 ? query.m_key : scan[2].m_key;
                    output.m_keyB = Order == 0 ? scan[2].m_key : query.m_key;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
            if (separation3 == 0 && scan[3].m_min[0] <= maxX)
            {
                if (pair < pairsEnd)
                {
                    ++pair;
                    KeyPair& output = pair[-1];
                    output.m_keyA = Order == 0 ? query.m_key : scan[3].m_key;
                    output.m_keyB = Order == 0 ? scan[3].m_key : query.m_key;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
        }
        scan += 4;
    } while (scan->m_min[0] <= maxX);
    return pair;
}

// src: PC_PDB_2019 0x1419e4810
template <>
int hk1AxisSweepT<unsigned short, hkAabb16>::collide(
    const hkAabb16* pa, int numA, const hkAabb16* pb, int numB,
    KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped)
{
    KeyPair* const pairsEnd = pairsOut + maxNumPairs;
    numPairsSkipped = 0;
    KeyPair* pair = pairsOut;

    // The input runs share an array sorted by X, so their cursors give the sweep order.
    do
    {
        if (pb < pa)
        {
            pair = hk1AxisSweepT_scanList<1, unsigned short>(*pb, pa, pair, pairsEnd, numPairsSkipped);
            --numB;
            ++pb;
            if (numB <= 0)
                break;
        }
        else
        {
            pair = hk1AxisSweepT_scanList<0, unsigned short>(*pa, pb, pair, pairsEnd, numPairsSkipped);
            --numA;
            ++pa;
            if (numA <= 0)
                break;
        }
    } while (true);

    return static_cast<int>(pair - pairsOut);
}
