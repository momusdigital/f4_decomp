#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

// src: PC_PDB_2019 0x1419eac20
// Havok/Common/Base/Container/PointerMultiMap/hkMultiMap.cpp
template <>
hkMultiMap<hkUlong, hkUlong, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::Iterator
hkMultiMap<hkUlong, hkUlong, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::getNext(Iterator it, hkUlong key) const
{
    int i = static_cast<int>(reinterpret_cast<hkUlong>(it));
    for (i = i + 1;; i = 0)
    {
        for (; i <= m_hashMod; i++)
        {
            if (!hkMultiMapIntegralOperations::isValid(m_elem[i].key))
                return reinterpret_cast<Iterator>(hkUlong(m_hashMod + 1));
            if (hkMultiMapIntegralOperations::equal(m_elem[i].key, key))
                return reinterpret_cast<Iterator>(hkUlong(i));
        }
    }
}
