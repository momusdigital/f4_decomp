#include "f4_common.h"

// Scaleform bit-set types. The shared headers do not declare them.
// src: PC_PDB_2019 0x1420cd900

namespace Scaleform
{
template <typename T, int N>
struct AllocatorDH
{
};

template <typename Allocator>
class FixedBitSetBase
{
public:
    void Set(unsigned int bitIndex);

private:
    unsigned char* pData;   // 0x00
    unsigned int BitsCount; // 0x08
};

template <typename Allocator>
void FixedBitSetBase<Allocator>::Set(unsigned int bitIndex)
{
    pData[bitIndex >> 3] |= (unsigned char)(1u << (bitIndex & 7));
}

template class FixedBitSetBase<AllocatorDH<unsigned char, 341>>;
}
