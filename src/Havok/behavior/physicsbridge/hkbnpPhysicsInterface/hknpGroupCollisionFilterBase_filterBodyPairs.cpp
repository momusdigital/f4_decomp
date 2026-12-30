#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpQueryFilterData.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hknpBodyIdPair.h"

namespace hknpCollisionQueryType { enum Enum { QUERY_UNKNOWN = 0 }; }
namespace hknpGroupCollisionFilterTypes { template <int L, int S, int D, int G> struct Config {}; }






struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager {
public:
    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    unsigned __int64 m_type;
    unsigned __int64 m_reserved18;
};

template <class Config>
class hknpGroupCollisionFilterBase : public hknpCollisionFilter {
public:
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const;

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

// src: PC_PDB_2019 0x1418da920
template <>
int hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16> >::filterBodyPairs(
    const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const
{
    hknpBodyIdPair* dst = pairs;
    const hknpBodyIdPair* src = pairs;
    for (int i = 0; i < numPairs; i++, src++) {
        const hknpBody& bodyA = world.getBody(src->m_bodyA);
        const hknpBody& bodyB = world.getBody(src->m_bodyB);
        if (_isCollisionEnabled(bodyA.m_collisionFilterInfo, bodyB.m_collisionFilterInfo)) {
            dst->m_bodyA = src->m_bodyA;
            dst->m_bodyB = src->m_bodyB;
            dst++;
        }
    }
    return int(dst - pairs);
}