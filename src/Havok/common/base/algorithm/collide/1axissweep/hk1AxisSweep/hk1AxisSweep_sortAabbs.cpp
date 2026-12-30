// src: PC_PDB_2019 0x141985050
#define s_alloc hkContainerTempAllocator_s_alloc
#include "hkPlanarPrelude.h"

class hkRadixSort {
public:
    struct SortData32 {
        union {
            hkUint32 m_key;
            hkUint8 m_keys[4];
        };
        hkUint32 m_userData;
    };

    static void __cdecl sort32(SortData32* data, int numData, SortData32* buffer);
};

class hk1AxisSweep {
public:
    struct AabbInt : public hkAabbUint32 {
    };

    static void __cdecl sortAabbs(AabbInt* aabbs, int size);
};

namespace hkTrait {
template<> struct IsPodType<hkRadixSort::SortData32> : public TypeIsPod {};
template<> struct IsPodType<hk1AxisSweep::AabbInt> : public TypeIsPod {};
}

void __cdecl hk1AxisSweep::sortAabbs(AabbInt* aabbs, int size)
{
    const int paddedSize = (size + 3) & ~3;
    hkArray<hkRadixSort::SortData32, hkContainerTempAllocator> sortArray(paddedSize);
    for (int i = 0; i < paddedSize; ++i) {
        const hkUint32 minX = aabbs[i].m_min[0];
        sortArray[i].m_userData = i;
        sortArray[i].m_key = minX;
    }
    {
        hkArray<hkRadixSort::SortData32, hkContainerTempAllocator> sortTemp(paddedSize);
        hkRadixSort::sort32(sortArray.begin(), paddedSize, sortTemp.begin());
    }
    hkArray<AabbInt, hkContainerTempAllocator> sortedAabbs(size);
    for (int i = 0; i < size; ++i) {
        const hkUint32 idx = sortArray[i].m_userData;
        hkString::memCpy16<sizeof(AabbInt)>(&sortedAabbs[i], &aabbs[idx]);
    }
    hkString::memCpy16(aabbs, sortedAabbs.begin(), static_cast<int>((size * sizeof(AabbInt)) >> 4));
}
