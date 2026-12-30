// Functions of Havok/physics/physics/collide/shape/composite/hknpSparseCompactMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/Less.h"

// @f4 0x1417c24d0  Havok/physics/physics/collide/shape/composite/hknpSparseCompactMap.cpp:19
namespace ns_hknpSparseCompactMapUtil_sort {
// addr: 0x1418fb330
// src: reasoned name

struct Entry
{
};

extern "C" void hkAlgorithm_quickSortRecursive_hknpSparseCompactMapUtil(Entry* arr, int low, int high, Less comp);

void hknpSparseCompactMapUtil_sort(Entry* entries, int numEntries)
{
    Less comp = {};
    if (numEntries > 1)
        hkAlgorithm_quickSortRecursive_hknpSparseCompactMapUtil(entries, 0, numEntries - 1, comp);
}
}   // namespace ns_hknpSparseCompactMapUtil_sort

// @f4 0x1417c24f0  Havok/common/base/algorithm/sort/hkSort.h:190
namespace ns_hkAlgorithm_quickSort_hknpSparseCompactMapUtil_Entry {
// addr: 0x1418fb330
// src: reasoned name

struct Entry
{
};

extern "C" void hkAlgorithm_quickSortRecursive_hknpSparseCompactMapUtil(Entry* arr, int low, int high, Less comp);

void hkAlgorithm_quickSort_hknpSparseCompactMapUtil_Entry(Entry* pArr, int iSize)
{
    Less comp = {};
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_hknpSparseCompactMapUtil(pArr, 0, iSize - 1, comp);
}
}   // namespace ns_hkAlgorithm_quickSort_hknpSparseCompactMapUtil_Entry

// @f4 0x1417c2510  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_hknpSparseCompactMapUtil {
// src: PC_PDB_2019 0x1417c2510

namespace hknpSparseCompactMapUtil
{

struct Entry
{
};

}   // namespace hknpSparseCompactMapUtil

namespace hkAlgorithm
{

template<class T>
class less
{
};

template<class T, class Cmp>
void quickSortRecursive(T *pArr, int iLow, int iHigh, Cmp cmpLess);

template<class T, class Cmp>
void quickSort(T *pArr, int iSize, Cmp cmpLess)
{
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}

template void quickSort<hknpSparseCompactMapUtil::Entry, less<hknpSparseCompactMapUtil::Entry> >(
    hknpSparseCompactMapUtil::Entry *pArr, int iSize, less<hknpSparseCompactMapUtil::Entry> cmpLess);

}   // namespace hkAlgorithm
}   // namespace ns_hkAlgorithm_quickSort_hknpSparseCompactMapUtil

// @f4 0x1417c2530  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hknpSparseCompactMapUtil {
class hknpSparseCompactMapUtil
{
public:
    struct Entry
    {
        bool operator<(const Entry& other) const { return m_key < other.m_key; }

        unsigned int m_key;
        unsigned int m_value;
    };
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x1417c2530
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        j = h;
        i = d;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    typedef hknpSparseCompactMapUtil::Entry Entry;
    template void quickSortRecursive<Entry, less<Entry> >(Entry* pArr, int d, int h, less<Entry> cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hknpSparseCompactMapUtil
