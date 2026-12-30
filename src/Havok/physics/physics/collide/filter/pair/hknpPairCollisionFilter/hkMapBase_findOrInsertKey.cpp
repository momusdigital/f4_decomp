#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"


// src: PC_PDB_2019 0x1418ec450
class hknpPairCollisionFilter
{
public:
    struct Key
    {
        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;
    };

    struct MapOperations
    {
        static inline unsigned int hash(Key key, unsigned int mask)
        {
            return (key.m_bodyIdB.value() * 2654435761U) & mask;
        }

        static inline hkBool32 equal(Key first, Key second)
        {
            return first.m_bodyIdA == second.m_bodyIdA && first.m_bodyIdB == second.m_bodyIdB;
        }

        static inline hkBool32 isValid(Key key)
        {
            return key.m_bodyIdA.isValid() && key.m_bodyIdB.isValid();
        }
    };
};

// src: PC_PDB_2019 0x1418ec450
template <>
Dummy* hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::findOrInsertKey(
    hkMemoryAllocator& alloc, hknpPairCollisionFilter::Key key, unsigned int val)
{
    typedef hknpPairCollisionFilter::MapOperations Operations;

    if (getSize() * 2 > m_hashMod)
        resizeTable(alloc, 2 * (m_hashMod + 1));

    unsigned int index = Operations::hash(key, m_hashMod);
    for (;;)
    {
        const hknpPairCollisionFilter::Key storedKey = m_elem[index].key;
        if (Operations::equal(storedKey, key))
            return reinterpret_cast<Iterator>(hkUlong(index));

        if (!Operations::isValid(storedKey))
            break;

        index = (index + 1) & m_hashMod;
    }

    m_elem[index].key = key;
    m_elem[index].val = val;
    ++m_numElems;
    return reinterpret_cast<Iterator>(hkUlong(index));
}
