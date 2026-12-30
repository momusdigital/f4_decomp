#include "f4_common.h"

namespace Scaleform {

template<class T, int SID>
class ArrayUnsafeLH_POD
{
public:
    T*       Data;
    unsigned Size;
    unsigned Capacity;

    const T& operator[](unsigned index) const { return Data[index]; }
};

namespace GFx {

template<class ContainerType>
class PathDataDecoder
{
public:
    // Reads a 15-bit value stored in one or two bytes; returns the bytes used.
    unsigned ReadUInt15(unsigned pos, unsigned* value) const
    {
        unsigned first = (*Data)[pos];
        if ((first & 1) == 0)
        {
            *value = first >> 1;
            return 1;
        }
        *value = (first >> 1) | ((*Data)[pos + 1] << 7);
        return 2;
    }

    const ContainerType* Data;
};

template<class ContainerType>
class GlyphPathIterator
{
public:
    void StartGlyph(unsigned int pos);
    void ReadBounds(unsigned int pos);

private:
    void readPathHeader();

    PathDataDecoder<ContainerType> Data;
    unsigned Pos;
    short    XMin;
    short    YMin;
    short    XMax;
    short    YMax;
    int      MoveX;
    int      MoveY;
    unsigned NumContours;
    unsigned NumEdges;
    unsigned EdgePos;
    bool     JumpToPos;
};

// src: PC_PDB_2019 0x142310fa0
template<class ContainerType>
void GlyphPathIterator<ContainerType>::StartGlyph(unsigned int pos)
{
    ReadBounds(pos);
    Pos += Data.ReadUInt15(Pos, &NumContours);
    readPathHeader();
}

template void GlyphPathIterator<ArrayUnsafeLH_POD<unsigned char, 261> >::StartGlyph(unsigned int);

} // namespace GFx
} // namespace Scaleform
