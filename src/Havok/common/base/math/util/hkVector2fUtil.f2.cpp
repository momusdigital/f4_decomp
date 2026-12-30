// Functions of Havok/common/base/math/util/hkVector2fUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a845e0  Havok/common/base/math/util/hkVector2fUtil.cpp:300
namespace hkVector2Util
{
    // src: PC_PDB_2019 0x141a845e0
    hkBool edgesIntersect(const hkVector2f& a, const hkVector2f& b,
                          const hkVector2f& c, const hkVector2f& d)
    {
        float denominator = (b.x - a.x) * (d.y - c.y) - (d.x - c.x) * (b.y - a.y);

        float t = (a.y - c.y) * (d.x - c.x) - (a.x - c.x) * (d.y - c.y);
        float u = (a.y - c.y) * (b.x - a.x) - (a.x - c.x) * (b.y - a.y);
        if (denominator < 0.0f)
        {
            denominator = -denominator;
            t = -t;
            u = -u;
        }
        return t > 0.0f && u > 0.0f && t < denominator && u < denominator;
    }
}

// @f4 0x141a85bb0  Havok/common/base/algorithm/sort/hkSort.inl:92
// src: rebuilt from the listing and PDB; algorithm from Havok 2014 SDK Common/Base/Algorithm/Sort/hkSort.inl:91-139 (quickSortRecursive)
struct IndexedLess
{
    const hkVector2f* const& m_v;
    bool operator()(int a, int b) const
    {
        const hkVector2f& va = m_v[a];
        const hkVector2f& vb = m_v[b];
        return va.x < vb.x || (va.x == vb.x && va.y < vb.y);
    }
};
void hkAlgorithm_quickSortRecursive_int_hkVector2Util_IndexedLess(int* pArr, int d, int h, IndexedLess cmpLess)
{
    int i, j;
    int str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j)
        {
            if (i != j)
            {
                int zal;
                int& pi = pArr[i];
                int& pj = pArr[j];
                zal = pi; pi = pj; pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { hkAlgorithm_quickSortRecursive_int_hkVector2Util_IndexedLess(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
