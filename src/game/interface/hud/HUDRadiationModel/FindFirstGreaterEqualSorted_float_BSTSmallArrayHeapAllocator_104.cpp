#include "f4_common.h"
#include "BSTArray.h"

// Heap block that keeps up to N bytes of elements inside the array object.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t uiPad04;
    union
    {
        void* pHeap;
        uint8_t aLocal[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const
    {
        const T* pData = this->bLocal ? reinterpret_cast<const T*>(this->aLocal) : static_cast<const T*>(this->pHeap);
        return pData[auiIndex];
    }
};

template <class T>
struct DefaultCompare
{
    int operator()(const T& arLeft, const T& arRight) const
    {
        if (arLeft > arRight)
            return 1;
        if (arRight <= arLeft)
            return 0;
        return -1;
    }
};

template <class T, class Allocator>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0)
    {
        uiFound = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu)
        {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = DefaultCompare<T>()(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0)
                iLow = iMid + 1;
            else if (iCmp < 0)
                iHigh = iMid - 1;
            else
                uiFound = static_cast<unsigned int>(iMid);
        }
        if (uiFound == 0xFFFFFFFFu)
            uiFound = static_cast<unsigned int>(iLow);
    }
    return uiFound;
}

// src: PC_PDB_2019 0x140aac6a0
template unsigned int FindFirstGreaterEqualSorted<float, BSTSmallArrayHeapAllocator<104> >(
    const BSTArray<float, BSTSmallArrayHeapAllocator<104> >& arArray, const float& arValue);
