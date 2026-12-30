// src: PDB facts (Mathisto, PC_PDB_2019 dev build) for the name; body rebuilt from the listing (the SDK ships no hkTypeManager.cpp). getNext is the SDK inline member, Havok 2014.1 SDK (hk2014_1_0_r1) Source/Common/Base/Container/PointerMultiMap/hkMultiMap.h:247, written here as a specialisation.
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

class hkTypeManager
{
public:
    class Type
    {
    public:
        hkUint32 calcHash() const;
    };

    char pad[0x80];
    hkMultiMap<hkUint64, hkUint64> m_typeMultiMap; // +0x80
public:
    hkBool* isOwned(hkBool* out, hkTypeManager::Type* type) const;
};

template <>
inline hkMultiMap<hkUint64, hkUint64>::Iterator hkMultiMap<hkUint64, hkUint64>::getNext(Iterator it, hkUint64 key) const
{
    int i = HK_MULTI_MAP_ITERATOR_TO_INDEX(it) + 1;
    int hashMod = m_hashMod;
    for (;;)
    {
        for (; i <= hashMod; i++)
        {
            if (!hkMultiMapOperations<hkUint64>::isValid(m_elem[i].key)) return HK_MULTI_MAP_INDEX_TO_ITERATOR(hashMod + 1);
            if (hkMultiMapOperations<hkUint64>::equal(m_elem[i].key, key)) return HK_MULTI_MAP_INDEX_TO_ITERATOR(i);
        }
        i = 0;
    }
}

hkBool* hkTypeManager::isOwned(hkBool* out, hkTypeManager::Type* type) const
{
    hkUint32 hash = type->calcHash();
    const hkMultiMap<hkUint64, hkUint64>* map = &m_typeMultiMap;
    hkMultiMap<hkUint64, hkUint64>::Iterator it = map->findKey(hash);
    while (m_typeMultiMap.isValid(it))
    {
        if (map->getValue(it) == (hkUint64)type) { *out = true; return out; }
        it = map->getNext(it, hash);
    }
    *out = false;
    return out;
}
