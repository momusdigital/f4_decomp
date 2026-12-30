#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"

template <class A, class B>
struct BSTTuple
{
    A First;
    B Second;
};

namespace TupleUtils
{
    template <class A, class B>
    struct SecondObjectSortingFunctor
    {
        int operator()(const BSTTuple<A, B>& a, const BSTTuple<A, B>& b) const
        {
            if (a.Second > b.Second)
                return 1;
            if (b.Second > a.Second)
                return -1;
            return 0;
        }
    };
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, int& found)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
            found = mid;
    }
    return low;
}

// src: PC_PDB_2019 0x141200690
template <>
unsigned int FindFirstGreaterEqualSorted<BSTTuple<NiPoint3, float>, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>, BSScrapArrayAllocator, BSTTuple<NiPoint3, float>>(const BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>& arArray, const BSTTuple<NiPoint3, float>& arKey, const TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>& arFunctor)
{

    int iFound = -1;
    int iLow = 0;
    unsigned int uiResult;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, iFound);
        if (iFound != -1)
            uiResult = iFound;
        else
            uiResult = iLow;
    }
    return uiResult;
}

