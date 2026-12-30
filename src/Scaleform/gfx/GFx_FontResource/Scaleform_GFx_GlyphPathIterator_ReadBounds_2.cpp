#include "f4_common.h"

namespace Scaleform {

template<typename T, unsigned int N>
class ArrayUnsafeLH_POD
{
public:
    T* Data;
    T ValueAt(unsigned pos) const { return Data[pos]; }
};

namespace GFx {

template<class ContainerType> class PathDataDecoder
{
public:
    const ContainerType* Data;
    unsigned ReadSInt15(unsigned pos, int* v) const
    {
        int t = (signed char)Data->ValueAt(pos);
        if ((t & 1) == 0)
        {
            *v = t >> 1;
            return 1;
        }
        t = int((t >> 1) & 0x7f);
        *v = int(t | ((signed char)Data->ValueAt(pos + 1) << 7));
        return 2;
    }
};

template<class ContainerType> class GlyphPathIterator
{
public:
    typedef PathDataDecoder<ContainerType> PathDataDecoderType;

    void ReadBounds(unsigned pos);

    PathDataDecoderType Data;
    unsigned   Pos;
    short      XMin, YMin, XMax, YMax;
    int        MoveX, MoveY;
    unsigned   NumContours;
    unsigned   NumEdges;
    unsigned   EdgePos;
    bool       JumpToPos;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14230eb30
void Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char, 261> >::ReadBounds(unsigned int pos)
{
    int t;
    Pos  = pos;
    Pos += Data.ReadSInt15(Pos, &t); XMin = (short)t;
    Pos += Data.ReadSInt15(Pos, &t); YMin = (short)t;
    Pos += Data.ReadSInt15(Pos, &t); XMax = (short)t;
    Pos += Data.ReadSInt15(Pos, &t); YMax = (short)t;
}
