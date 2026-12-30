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

// src: PC_PDB_2019 0x1417f3130
template <>
hkBool hkMapBase<hkDataObject_Handle, int, HandleOps>::isOk() const
{
    int n = m_hashMod;
    for (int i = 0; i <= n; ++i)
    {
        const Pair& e = m_elem[i];
        if (HandleOps::isValid(e.key))
        {
            unsigned h = HandleOps::hash(e.key, (unsigned)n);
            while (!HandleOps::equal(m_elem[h].key, e.key))
                h = (h + 1) & (unsigned)n;
        }
    }
    return true;
}
