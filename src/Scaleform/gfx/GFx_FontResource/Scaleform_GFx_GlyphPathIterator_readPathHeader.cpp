// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontCompactor.h, GlyphPathIterator::readPathHeader
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PathDataStorage.h, PathDataDecoder::ReadSInt15 / ReadUInt30
// src: PC_PDB_2019 0x142313980
#include "f4_common.h"

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UInt8;
typedef signed char SInt8;

struct AllocatorPagedLH_POD_E { void* pHeapPad; };

template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    enum PageConsts { PageShift = PageSh, PageSize = 1 << PageShift, PageMask = PageSize - 1 };
    T ValueAt(UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};

template<class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 0>
class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD_E>
{
};

namespace GFx {

template<class ContainerType> class PathDataDecoder
{
public:
    unsigned ReadSInt15(unsigned pos, int* v) const;
    unsigned ReadUInt30(unsigned pos, unsigned* v) const;
private:
    const ContainerType* Data;
};

template<class ContainerType>
inline unsigned PathDataDecoder<ContainerType>::ReadSInt15(unsigned pos, int* v) const
{
    int t = SInt8(Data->ValueAt(pos));
    if ((t & 1) == 0)
    {
        *v = t >> 1;
        return 1;
    }
    t  = int ((t >> 1) & 0x7F);
    *v = int   (t | (SInt8(Data->ValueAt(pos+1)) << 7));
    return 2;
}

template<class ContainerType> class GlyphPathIterator
{
public:
    typedef PathDataDecoder<ContainerType> PathDataDecoderType;
    void readPathHeader();
private:
    PathDataDecoderType Data;
    unsigned   Pos;
    short      XMin, YMin, XMax, YMax;
    int         MoveX, MoveY;
    unsigned   NumContours;
    unsigned   NumEdges;
    unsigned   EdgePos;
    bool   JumpToPos;
};

template<class ContainerType>
void GlyphPathIterator<ContainerType>::readPathHeader()
{
    if (NumContours)
    {
        Pos += Data.ReadSInt15(Pos, &MoveX);
        Pos += Data.ReadSInt15(Pos, &MoveY);
        Pos += Data.ReadUInt30(Pos, &NumEdges);

        EdgePos = Pos;
        JumpToPos = true;
        if (NumEdges & 1)
        {
            EdgePos   = NumEdges >> 1;
            EdgePos  += Data.ReadUInt30(EdgePos, &NumEdges);
            JumpToPos = false;
        }
        NumEdges >>= 1;
    }
}

template void GlyphPathIterator<ArrayPagedLH_POD<unsigned char,12,256,261> >::readPathHeader();
}}
