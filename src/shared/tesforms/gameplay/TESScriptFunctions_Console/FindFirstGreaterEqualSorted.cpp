#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const
    {
        const T* pData = static_cast<const T*>(this->data);
        return pData[auiIndex];
    }
};

// Binary search of a sorted array: the index of the first element not less than arValue, with arbFoundExact set
// when an element compares equal.
template <class T, class Compare, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, Compare& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const unsigned int uiMid = ((iHigh - iLow) >> 1) + iLow;
            const int iResult = arFunctor(arValue, arArray[uiMid]);
            if (iResult > 0) {
                iLow = uiMid + 1;
            } else if (iResult < 0) {
                iHigh = uiMid - 1;
            } else {
                iFound = uiMid;
                arbFoundExact = true;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}

// src: PC_PDB_2019 0x14053d9d0
template unsigned int FindFirstGreaterEqualSorted<BSFixedString, int(const BSFixedString&, const BSFixedString&), BSScrapArrayAllocator, BSFixedString>(
    const BSTArray<BSFixedString, BSScrapArrayAllocator>& arArray, const BSFixedString& arValue,
    int (&arCompare)(const BSFixedString&, const BSFixedString&), bool& arbFoundExact);
