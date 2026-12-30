#include "hkPlanarPrelude.h"

struct hkDataObject_Handle
{
    hkUint64 p0;
    hkUint64 p1;
};

namespace
{
    struct HandleOps
    {
        static unsigned hash(const hkDataObject_Handle& key, unsigned mod) { return ((unsigned)(key.p0 >> 4) * 0x9e3779b1u) & mod; }
        static void invalidate(hkDataObject_Handle& key) { key.p0 = (hkUint64)-1; }
        static hkBool32 isValid(const hkDataObject_Handle& key) { return key.p0 != (hkUint64)-1; }
        static hkBool32 equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }
    };
}

// src: PC_PDB_2019 0x1417f2b00
template <>
hkMapBase<hkDataObject_Handle, int, HandleOps>::Iterator hkMapBase<hkDataObject_Handle, int, HandleOps>::findKey(hkDataObject_Handle key) const
{
    if (m_hashMod > 0)
    {
        for (hkUint32 i = HandleOps::hash(key, m_hashMod); HandleOps::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            if (HandleOps::equal(m_elem[i].key, key))
                return reinterpret_cast<Iterator>((hkUlong)i);
        }
    }
    return reinterpret_cast<Iterator>((hkUlong)(m_hashMod + 1));
}
