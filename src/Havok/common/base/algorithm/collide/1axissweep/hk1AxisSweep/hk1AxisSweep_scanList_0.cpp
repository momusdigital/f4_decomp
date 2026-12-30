#include "f4_common.h"
#include "types/hkKeyPair.h"

namespace hk1AxisSweep
{
struct AabbInt  // src: PDB 1.10.155
{
    unsigned int m_min[3];
    unsigned int m_expansionMin;
    unsigned int m_max[3];
    unsigned int m_expansionMax;
};
}


template <class T>
struct hkPadSpu  // src: PDB 1.10.155
{
    T m_storage;
};

template <int AXIS>
hkKeyPair* hk1AxisSweep_scanList(  // src: PC_PDB_2019 0x141985b20
    hk1AxisSweep::AabbInt const& query,
    hk1AxisSweep::AabbInt const* sxyz,
    hkKeyPair* pairsOut,
    hkKeyPair const* end,
    hkPadSpu<int>& numPairsSkipped)
{
    unsigned int sweepMax = query.m_max[0];
    if (sxyz->m_min[0] > sweepMax)
        return pairsOut;

    unsigned int const* box = &sxyz[1].m_min[1];
    do
    {
        unsigned int qmax2 = query.m_max[2];
        unsigned int qmax1 = query.m_max[1];
        unsigned int sep0 = ((box[-3] - query.m_min[2]) | (box[-4] - query.m_min[1]) |
                             (qmax1 - box[-8]) | (qmax2 - box[-7])) & 0x80000000u;
        unsigned int sep1 = ((qmax1 - box[0]) | (box[5] - query.m_min[2]) |
                             (box[4] - query.m_min[1]) | (qmax2 - box[1])) & 0x80000000u;
        unsigned int sep2 = ((box[13] - query.m_min[2]) | (box[12] - query.m_min[1]) |
                             (qmax2 - box[9]) | (qmax1 - box[8])) & 0x80000000u;
        unsigned int sep3 = ((box[21] - query.m_min[2]) | (box[20] - query.m_min[1]) |
                             (qmax2 - box[17]) | (qmax1 - box[16])) & 0x80000000u;

        if ((sep0 & sep1 & sep2 & sep3) == 0)
        {
            if (sep0 == 0)
            {
                if (pairsOut < end)
                {
                    ++pairsOut;
                    pairsOut[-1].m_keyA = query.m_expansionMin;
                    pairsOut[-1].m_keyB = box[-6];
                }
                else
                {
                    ++numPairsSkipped.m_storage;
                }
            }
            if (sep1 == 0 && box[-1] <= sweepMax)
            {
                if (pairsOut < end)
                {
                    ++pairsOut;
                    pairsOut[-1].m_keyA = query.m_expansionMin;
                    pairsOut[-1].m_keyB = box[2];
                }
                else
                {
                    ++numPairsSkipped.m_storage;
                }
            }
            if (sep2 == 0 && box[7] <= sweepMax)
            {
                if (pairsOut < end)
                {
                    ++pairsOut;
                    pairsOut[-1].m_keyA = query.m_expansionMin;
                    pairsOut[-1].m_keyB = box[10];
                }
                else
                {
                    ++numPairsSkipped.m_storage;
                }
            }
            if (sep3 == 0 && box[15] <= sweepMax)
            {
                if (pairsOut < end)
                {
                    ++pairsOut;
                    pairsOut[-1].m_keyA = query.m_expansionMin;
                    pairsOut[-1].m_keyB = box[18];
                }
                else
                {
                    ++numPairsSkipped.m_storage;
                }
            }
        }
        box += 32;
    } while (box[-9] <= sweepMax);

    return pairsOut;
}

template hkKeyPair* hk1AxisSweep_scanList<0>(
    hk1AxisSweep::AabbInt const&, hk1AxisSweep::AabbInt const*,
    hkKeyPair*, hkKeyPair const*, hkPadSpu<int>&);
