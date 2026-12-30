#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpQueryFilterData.h"
#include "hknpCollisionTypes.h"

namespace hknpCollisionQueryType { enum Enum { QUERY_UNKNOWN = 0 }; }
namespace hknpGroupCollisionFilterTypes { template <int L, int S, int D, int G> struct Config {}; }



class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        unsigned int m_materialId;
        unsigned int m_collisionFilterInfo;   // 0x04
    };

    unsigned __int64 m_type;
    unsigned __int64 m_reserved18;
};

template <class Config>
class hknpGroupCollisionFilterBase : public hknpCollisionFilter {
public:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;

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

// src: PC_PDB_2019 0x1418dace0
template <>
bool hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16> >::isCollisionEnabled(
    hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const
{
    return _isCollisionEnabled(shapeInputA.m_collisionFilterInfo, shapeInputB.m_collisionFilterInfo) ? true : false;
}