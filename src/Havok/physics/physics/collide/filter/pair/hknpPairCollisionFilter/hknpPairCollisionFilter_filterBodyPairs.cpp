#include "f4_common.h"
#include "hkPlanarPrelude.h"

template <typename KEY, typename VAL, typename OPS>
typename hkMapBase<KEY, VAL, OPS>::Iterator hkMapBase<KEY, VAL, OPS>::findKey(KEY key) const
{
    if (m_hashMod > 0) {
        for (unsigned i = OPS::hash(key, m_hashMod);
             OPS::isValid(m_elem[i].key);
             i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key)) {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
        }
    }
    return reinterpret_cast<Iterator>(hkUlong(m_hashMod + 1));
}

class hknpWorld;

// src: PC_PDB_2019 hknpBodyId
struct hknpBodyId
{
    hkUint32 m_serialAndIndex;

    __forceinline bool operator<(hknpBodyId other) const { return m_serialAndIndex < other.m_serialAndIndex; }
};

// src: PC_PDB_2019 hknpBodyIdPair
struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};

// src: PC_PDB_2019 hknpCollisionFilter
class hknpCollisionFilter : public hkReferencedObject
{
public:
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const;

    hkUint32 m_type;
};

// src: PC_PDB_2019 hknpPairCollisionFilter
class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    struct Key
    {
        Key(hknpBodyId a, hknpBodyId b)
        {
            if (a < b) {
                m_bodyIdA = a;
                m_bodyIdB = b;
            } else {
                m_bodyIdA = b;
                m_bodyIdB = a;
            }
        }

        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;
    };

    struct MapOperations
    {
        inline static unsigned hash(Key key, unsigned mod)
        {
            return (key.m_bodyIdB.m_serialAndIndex * 2654435761U) & mod;
        }
        inline static void invalidate(Key& key)
        {
            key.m_bodyIdA.m_serialAndIndex = 0x7fffffff;
            key.m_bodyIdB.m_serialAndIndex = 0x7fffffff;
        }
        inline static hkBool32 isValid(Key key)
        {
            return key.m_bodyIdA.m_serialAndIndex != 0x7fffffff && key.m_bodyIdB.m_serialAndIndex != 0x7fffffff;
        }
        inline static hkBool32 equal(Key key0, Key key1)
        {
            return key0.m_bodyIdA.m_serialAndIndex == key1.m_bodyIdA.m_serialAndIndex &&
                   key0.m_bodyIdB.m_serialAndIndex == key1.m_bodyIdB.m_serialAndIndex;
        }
    };

    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const;

protected:
    __forceinline bool _isCollisionEnabled(hknpBodyId a, hknpBodyId b) const
    {
        Key key(a, b);
        return !m_disabledPairs.hasKey(key);
    }

public:
    hkMap<Key, hkUint32, MapOperations, hkContainerHeapAllocator> m_disabledPairs;
    hkRefPtr<const hknpCollisionFilter> m_childFilter;
};

// src: PC_PDB_2019 0x1418ebe50
int hknpPairCollisionFilter::filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const
{
    if (m_childFilter) {
        numPairs = m_childFilter->filterBodyPairs(world, pairs, numPairs);
    }

    hknpBodyIdPair* dst = pairs;
    const hknpBodyIdPair* src = pairs;
    for (int i = 0; i < numPairs; ++i, ++src) {
        if (_isCollisionEnabled(src->m_bodyA, src->m_bodyB)) {
            dst->m_bodyA = src->m_bodyA;
            dst->m_bodyB = src->m_bodyB;
            ++dst;
        }
    }
    return static_cast<int>(dst - pairs);
}
