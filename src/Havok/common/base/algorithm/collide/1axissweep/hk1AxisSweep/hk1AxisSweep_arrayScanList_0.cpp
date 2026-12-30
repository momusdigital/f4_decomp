#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkKeyPair.h"


// src: PC_PDB_2019 0x141985710
class hk1AxisSweep
{
public:
    struct AabbInt : public hkAabbUint32
    {
        hkUint32 yzDisjoint(const AabbInt& other) const // src: reasoned name for the Y and Z separation test
        {
            // A negative coordinate difference marks separation along that axis.
            const hkUint32 maxY = m_max[1];
            const hkUint32 maxZ = m_max[2];
            const hkUint32 minY = m_min[1];
            const hkUint32 minZ = m_min[2];
            const hkUint32 otherMinY = other.m_min[1];
            const hkUint32 otherMinZ = other.m_min[2];
            const hkUint32 otherMaxY = other.m_max[1];
            const hkUint32 otherMaxZ = other.m_max[2];
            return ((maxY - otherMinY) | (maxZ - otherMinZ) | (otherMaxY - minY) | (otherMaxZ - minZ)) & 0x80000000u;
        }

        hkUint32 getKey() const // src: reasoned name for the packed sweep key
        {
            // The sweep stores its key in the minimum expansion bytes and shift.
            hkUint32 key;
            memcpy(&key, m_expansionMin, sizeof(key));
            return key;
        }
    };
};

template <int>
void hk1AxisSweep_arrayScanList(const hk1AxisSweep::AabbInt& query, const hk1AxisSweep::AabbInt* __restrict sxyz,
                               hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut);

// src: PC_PDB_2019 0x141985710
template <>
void hk1AxisSweep_arrayScanList<0>(const hk1AxisSweep::AabbInt& query, const hk1AxisSweep::AabbInt* __restrict sxyz,
                                  hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut)
{
    const hkUint32 maxX = query.m_max[0];
    if (sxyz->m_min[0] <= maxX) {
        do {
            const hkUint32 separation0 = query.yzDisjoint(sxyz[0]);
            const hkUint32 separation1 = query.yzDisjoint(sxyz[1]);
            const hkUint32 separation2 = query.yzDisjoint(sxyz[2]);
            const hkUint32 separation3 = query.yzDisjoint(sxyz[3]);

            if (!(separation0 & separation1 & separation2 & separation3)) {
                if (!separation0) {
                    hkKeyPair& pair = pairsOut.expandOne();
                    pair.m_keyA = query.getKey();
                    pair.m_keyB = sxyz[0].getKey();
                }
                if (!separation1 && sxyz[1].m_min[0] <= maxX) {
                    hkKeyPair& pair = pairsOut.expandOne();
                    pair.m_keyA = query.getKey();
                    pair.m_keyB = sxyz[1].getKey();
                }
                if (!separation2 && sxyz[2].m_min[0] <= maxX) {
                    hkKeyPair& pair = pairsOut.expandOne();
                    pair.m_keyA = query.getKey();
                    pair.m_keyB = sxyz[2].getKey();
                }
                if (!separation3 && sxyz[3].m_min[0] <= maxX) {
                    hkKeyPair& pair = pairsOut.expandOne();
                    pair.m_keyA = query.getKey();
                    pair.m_keyB = sxyz[3].getKey();
                }
            }
            sxyz += 4;
        } while (sxyz->m_min[0] <= maxX);
    }
}
