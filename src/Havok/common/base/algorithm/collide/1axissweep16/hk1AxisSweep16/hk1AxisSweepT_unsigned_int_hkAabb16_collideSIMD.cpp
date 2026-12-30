#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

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

// src: reasoned (hkAabb16 keeps a 32-bit key in its two 16-bit key slots)
__forceinline hkUint32 hk1AxisSweep_getKey(const hkAabb16& aabb)
{
    return aabb.m_key | (aabb.m_key1 << 16);
}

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
    const hkUint32 maxX = query.m_max[0];
    hkIntVector queryMax; queryMax.setBroadcast<2>(q);
    hkIntVector queryMin; queryMin.setBroadcast<0>(q);
    hkIntVector mask; mask.load<4>((const hkUint32*)&hk1AxisSweepT_andBitsCst);

    while (pb->m_min[0] <= maxX)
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
                    pairsOut->m_keyA = flip ? hk1AxisSweep_getKey(pb[0]) : hk1AxisSweep_getKey(query);
                    pairsOut->m_keyB = flip ? hk1AxisSweep_getKey(query) : hk1AxisSweep_getKey(pb[0]);
                    pairsOut++;
                }
                else
                {
                    numPairsSkipped = numPairsSkipped + 1;
                }
            }
            if (hits & 2)
            {
                if (pb[1].m_min[0] <= maxX)
                {
                    if (pairsOut < pairsEnd)
                    {
                        pairsOut->m_keyA = flip ? hk1AxisSweep_getKey(pb[1]) : hk1AxisSweep_getKey(query);
                        pairsOut->m_keyB = flip ? hk1AxisSweep_getKey(query) : hk1AxisSweep_getKey(pb[1]);
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped = numPairsSkipped + 1;
                    }
                }
            }
            if (hits & 4)
            {
                if (pb[2].m_min[0] <= maxX)
                {
                    if (pairsOut < pairsEnd)
                    {
                        pairsOut->m_keyA = flip ? hk1AxisSweep_getKey(pb[2]) : hk1AxisSweep_getKey(query);
                        pairsOut->m_keyB = flip ? hk1AxisSweep_getKey(query) : hk1AxisSweep_getKey(pb[2]);
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped = numPairsSkipped + 1;
                    }
                }
            }
            if (hits & 8)
            {
                if (pb[3].m_min[0] <= maxX)
                {
                    if (pairsOut < pairsEnd)
                    {
                        pairsOut->m_keyA = flip ? hk1AxisSweep_getKey(pb[3]) : hk1AxisSweep_getKey(query);
                        pairsOut->m_keyB = flip ? hk1AxisSweep_getKey(query) : hk1AxisSweep_getKey(pb[3]);
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped = numPairsSkipped + 1;
                    }
                }
            }
        }
        pb += 4;
        minPtr += 8;
        maxPtr += 8;
    }
    return pairsOut;
}

// src: PC_PDB_2019 0x1419e6830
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
        if (pb->m_min[0] < pa->m_min[0])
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

template int hk1AxisSweepT<unsigned int, hkAabb16>::collideSIMD(const hkAabb16*, int, const hkAabb16*, int, void*,
    int, KeyPair* __restrict, int, hkPadSpu<int>&);
