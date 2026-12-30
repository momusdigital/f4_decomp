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

extern "C" class Dummy* hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findKey(const void* self, hkDataObject_Handle key);

// src: PC_PDB_2019 0x1417ea790
template <>
hkResult hkMapBase<hkDataObject_Handle, int, HandleOps>::get(hkDataObject_Handle key, int* out) const
{
    Iterator it = (Iterator)hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findKey(this, key);
    if ((int)(hkLong)it <= m_hashMod)
    {
        *out = m_elem[(int)(hkLong)it].val;
        return hkResult(HK_SUCCESS);
    }
    return hkResult(HK_FAILURE);
}
