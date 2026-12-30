#include "BSTArray.h"
#include <new>

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template <>
template <>
// src: PC_PDB_2019 0x1400a4820
void BSTArray<float, BSTArrayHeapAllocator>::ConstructItems<const float&>(
    unsigned aiStartIndex, unsigned aiCount, const float& aP0)
{
    float* next = static_cast<float*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) float(aP0);
}
