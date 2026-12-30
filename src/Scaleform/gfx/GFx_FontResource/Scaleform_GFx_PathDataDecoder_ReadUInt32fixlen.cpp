#include "f4_common.h"

namespace Scaleform {

typedef size_t UPInt;

template <class T, int PageSh, int PtrPoolInc, int StatId>
class ArrayPagedLH_POD
{
public:
    enum
    {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    uint64_t HeapAndPad[4];
    T** Pages;

    const T& operator[](UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
};

namespace GFx {

template <class ContainerType>
class PathDataDecoder
{
public:
    const ContainerType* pData;

    unsigned int ReadUInt32fixlen(unsigned pos) const;
};

// src: PC_PDB_2019 0x142310310
template <>
unsigned int PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::ReadUInt32fixlen(unsigned pos) const
{
    return  (unsigned int)((*pData)[pos]) |
           ((unsigned int)((*pData)[pos + 1]) << 8) |
           ((unsigned int)((*pData)[pos + 2]) << 16) |
           ((unsigned int)((*pData)[pos + 3]) << 24);
}

}  // namespace GFx
}  // namespace Scaleform
