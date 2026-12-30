#include "f4_common.h"
#include <emmintrin.h>

#define g_vectordConstants g_vectordConstants_2
#include "hkPlanarPrelude.h"

namespace hkcdPlanarGeometryPrimitives
{
    template <int N>
    class Collection
    {
    protected:
        void computeMapIndicesAlloc(unsigned int allocSize, unsigned int& primaryIdxOut, unsigned int& secondaryIdxOut) const;
    };
}

// src: PC_PDB_2019 0x141f1c840
void hkcdPlanarGeometryPrimitives::Collection<28>::computeMapIndicesAlloc(unsigned int allocSize, unsigned int& primaryIdxOut, unsigned int& secondaryIdxOut) const
{
    const unsigned int msb = 31 - hkMath::countLeadingZeros(allocSize);

    unsigned int largestBlock = 5;
    if (msb - 2 < largestBlock)
        largestBlock = msb - 2;

    const unsigned int remaining = msb - largestBlock;
    const unsigned int spanSize = 1u << remaining;

    unsigned int block = (((~(1u << msb) & allocSize) - 1) + spanSize) & ~(spanSize - 1);
    block >>= remaining;

    primaryIdxOut = (block >> largestBlock) + (msb - 2);
    secondaryIdxOut = ~(1u << largestBlock) & block;
}
