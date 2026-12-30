#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"

namespace hknpCollisionQueryType { enum Enum { QUERY_UNKNOWN = 0 }; }
namespace hknpGroupCollisionFilterTypes { template <int L, int S, int D, int G> struct Config {}; }

struct hknpQueryFilterData {
    unsigned int m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};


class hknpCollisionFilter : public hkReferencedObject {
public:
    unsigned __int64 m_type;
    unsigned __int64 m_reserved18;
};

template <class Config>
class hknpGroupCollisionFilterBase : public hknpCollisionFilter {
public:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const;

    // Same system group (and not group 0): decide by sub-system ids; otherwise by layers.
    __forceinline hkBool32 _isCollisionEnabled(hkUint32 infoA, hkUint32 infoB) const
    {
        const hkUint32 zeroIfSameSystemGroup = (infoA ^ infoB) & 0x7fff8000;
        if (zeroIfSameSystemGroup == 0) {
            if ((infoA & 0x7fff8000) != 0) {
                const int idA = (infoA >> 5) & 0x1f;
                const int dontCollideB = (infoB >> 10) & 0x1f;
                if (idA == dontCollideB)
                    return false;
                const int idB = (infoB >> 5) & 0x1f;
                const int dontCollideA = (infoA >> 10) & 0x1f;
                return idB - dontCollideA;
            }
        }
        const hkUint32 f = 0x1f & infoA;
        const hkUint32 g = 0x1f & infoB;
        return m_collisionLookupTable[f] & (1 << g);
    }

    int m_nextFreeSystemGroup;
    hkUint32 m_collisionLookupTable[32];   // 0x24
};

// src: PC_PDB_2019 0x1418dac50
template <>
bool hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16> >::isCollisionEnabled(
    hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const
{
    return _isCollisionEnabled(queryFilterData.m_collisionFilterInfo, body.m_collisionFilterInfo) ? true : false;
}
