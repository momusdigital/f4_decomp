#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(const_cast<BSTArray*>(this)->QBuffer())[auiIndex]; }
};

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, F& compare,
                              int low, int high, unsigned int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result > 0)
            low = mid + 1;
        else if (result < 0)
            high = mid - 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

template <class T, class F, class Allocator, class K>
inline unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, F& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiResult = (unsigned int)-1;
    int iLow = 0;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, uiResult, arbFoundExact);
        if (uiResult == -1)
            uiResult = iLow;
    }
    return uiResult;
}

template <class T, class F, class Allocator, class K>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const K& arValue, F& arFunctor);

// src: PC_PDB_2019 0x140545e30
template <>
unsigned int SortedFind<BSFixedString, int (const BSFixedString&, const BSFixedString&), BSScrapArrayAllocator, BSFixedString>(const BSTArray<BSFixedString, BSScrapArrayAllocator>& arArray, const BSFixedString& arValue, int (&arFunctor)(const BSFixedString&, const BSFixedString&))
{
    bool bFound;
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFound);
    return bFound ? uiIndex : (unsigned int)-1;
}
