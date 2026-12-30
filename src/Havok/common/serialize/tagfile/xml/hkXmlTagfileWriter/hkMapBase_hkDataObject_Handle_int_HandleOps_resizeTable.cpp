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

extern unsigned int hkMapBase_hkDataObject_Handle_int_HandleOps_insert(void* self, hkMemoryAllocator& alloc, hkDataObject_Handle key, int val);

// Rehashes into a new table of max(newcap, 8) slots.
// src: PC_PDB_2019 0x1417f3570
template <>
hkResult hkMapBase<hkDataObject_Handle, int, HandleOps>::resizeTable(hkMemoryAllocator& alloc, int newcap)
{
    newcap = hkMath::max2(newcap, 8);
    Pair* oldelem = m_elem;
    int dontDeallocate = m_numElems & static_cast<int>(0x80000000);
    int oldcap = m_hashMod + 1;
    Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
    if (newelem == 0)
    {
        return HK_FAILURE;
    }
    m_elem = newelem;
    for (int i = 0; i < newcap; i++)
    {
        HandleOps::invalidate(m_elem[i].key);
    }
    m_numElems = 0;
    m_hashMod = newcap - 1;
    for (int i = 0; i < oldcap; i++)
    {
        if (HandleOps::isValid(oldelem[i].key))
        {
            hkMapBase_hkDataObject_Handle_int_HandleOps_insert(this, alloc, oldelem[i].key, oldelem[i].val);
        }
    }
    if (dontDeallocate == 0)
    {
        alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
    }
    return HK_SUCCESS;
}
