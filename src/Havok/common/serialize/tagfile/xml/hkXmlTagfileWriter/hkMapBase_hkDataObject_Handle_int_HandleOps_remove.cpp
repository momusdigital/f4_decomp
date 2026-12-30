#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkDataObject_Handle.h"


namespace {
struct HandleOps
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};
}  // namespace

// Removes the entry at it, shifting later entries of the same run back to close the gap.
// src: PC_PDB_2019 0x1417dedc0
template<>
void hkMapBase<hkDataObject_Handle, int, HandleOps>::remove(Iterator it)
{
    hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

    --m_numElems;
    HandleOps::invalidate(m_elem[i].key);

    // find lowest free slot
    hkUint32 lo = (i + m_hashMod) & m_hashMod;
    while (HandleOps::isValid(m_elem[lo].key))
    {
        lo = (lo + m_hashMod) & m_hashMod;
    }
    lo = (lo + 1) & m_hashMod;

    // the slot which has become empty
    hkUint32 empty = i;

    // shift up, closing any gaps we find
    for (i = (i + 1) & m_hashMod; HandleOps::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
    {
        hkUint32 hash = HandleOps::hash(m_elem[i].key, m_hashMod);
        if ((i >= lo) && (hash > empty))
        {
            continue;
        }
        else if ((i < empty) && (hash > empty || hash <= i))
        {
            continue;
        }
        else if (hash > empty && hash < lo)
        {
            continue;
        }
        m_elem[empty].key = m_elem[i].key;
        m_elem[empty].val = m_elem[i].val;
        HandleOps::invalidate(m_elem[i].key);
        empty = i;
    }
}
