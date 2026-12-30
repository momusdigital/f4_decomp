#include "f4_common.h"

namespace Scaleform
{
class MemoryHeap;

// src: PC_PDB_2019 0x14230e960 (container type)
// src: reasoned names for the paged storage fields
template <class T, int PageShift, int PtrPoolInc, int Stat>
class ArrayPagedLH_POD
{
    MemoryHeap* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;

public:
    const T& operator[](size_t index) const
    {
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }
};

namespace GFx
{
// src: PC_PDB_2019 0x14230e960 (decoder type)
// src: reasoned names for the signed coordinate reader and its byte source
template <class Container>
class PathDataDecoder
{
    const Container& Bytes;

public:
    unsigned ReadSInt15(unsigned pos, int* value) const
    {
        int decoded = static_cast<signed char>(Bytes[pos]);
        unsigned length;
        if ((decoded & 1) == 0)
        {
            decoded >>= 1;
            length = 1;
        }
        else
        {
            decoded >>= 1;
            int high = static_cast<signed char>(Bytes[pos + 1]);
            decoded = (high << 7) | (decoded & 0x7f);
            length = 2;
        }

        *value = decoded;
        return length;
    }
};

// src: PC_PDB_2019 0x14230e960
template <class Container>
class GlyphPathIterator
{
    PathDataDecoder<Container> Data;
    unsigned Pos;
    short XMin;
    short YMin;
    short XMax;
    short YMax;
    int MoveX;
    int MoveY;
    unsigned NumContours;
    unsigned NumEdges;
    unsigned EdgePos;
    bool JumpToPos;

public:
    void ReadBounds(unsigned pos);
};

// src: PC_PDB_2019 0x14230e960
template <>
void GlyphPathIterator<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::ReadBounds(unsigned pos)
{
    int coordinate;
    Pos = pos;
    Pos += Data.ReadSInt15(Pos, &coordinate);
    XMin = static_cast<short>(coordinate);
    Pos += Data.ReadSInt15(Pos, &coordinate);
    YMin = static_cast<short>(coordinate);
    Pos += Data.ReadSInt15(Pos, &coordinate);
    XMax = static_cast<short>(coordinate);
    Pos += Data.ReadSInt15(Pos, &coordinate);
    YMax = static_cast<short>(coordinate);
}
}
}
