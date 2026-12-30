// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontCompactor.h, CompactedFont<ContainerType>::AcquireFont
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PathDataStorage.h (PathDataDecoder), Src/Kernel/SF_ArrayUnsafe.h, SF_ArrayPaged.h
// src: PC_PDB_2019 0x142308820
#include "f4_common.h"

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UInt8;
typedef short SInt16;
typedef unsigned short UInt16;
typedef unsigned int UInt32;

template<class T, int SID> struct AllocatorGH_POD {};
template<int SID> struct AllocatorBaseLH {};
template<class T> struct ConstructorPagedPOD {};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};

template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    enum PageConsts
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    UPInt GetSize() const
    {
        return Size;
    }
    T ValueAt(UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};

template<class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 2>
class ArrayPagedLH_POD :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};

template<class T, class Allocator> class ArrayUnsafeBase
{
public:
    void Reserve(UPInt cap, UPInt extraTail = 0);

    void Resize(UPInt size, UPInt extraTail = 0)
    {
        Reserve(size, extraTail);
        Size = size;
    }

    UPInt GetSize() const { return Size; }
    T ValueAt(UPInt i) const { return Data[i]; }
    const T& operator [] (UPInt i) const { return Data[i]; }
          T& operator [] (UPInt i)       { return Data[i]; }

private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};

template<class T, int SID = 2>
class ArrayUnsafePOD : public ArrayUnsafeBase<T, AllocatorGH_POD<T, SID> >
{
};

class RefCountBaseNTSStand
{
public:
    virtual ~RefCountBaseNTSStand() {}
    int RefCount;
};

namespace GFx {

struct PathDataTypes {};

template<class ContainerType> class PathDataDecoder : public PathDataTypes
{
public:
    unsigned GetSize() const { return (unsigned)Data->GetSize(); }
    char     ReadChar(unsigned pos) const { return (char)Data->ValueAt(pos); }

    unsigned ReadUInt16fixlen(unsigned pos) const
    {
        return Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8);
    }
    unsigned ReadUInt32fixlen(unsigned pos) const
    {
        return Data->ValueAt(pos)|
              (Data->ValueAt(pos + 1) << 8 )|
              (Data->ValueAt(pos + 2) << 16)|
              (Data->ValueAt(pos + 3) << 24);
    }
    int ReadSInt16fixlen(unsigned pos) const
    {
        return SInt16(ReadUInt16fixlen(pos));
    }
    unsigned ReadUInt30(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(Data->ValueAt(pos));
        switch(t & 3)
        {
        case 0:
            *v = t >> 2;
            return 1;
        case 1:
            t  = t >> 2;
            *v = t | (Data->ValueAt(pos+1) << 6);
            return 2;
        case 2:
            t  = t >> 2;
            t  = t | (Data->ValueAt(pos+1) << 6);
            *v = t | (Data->ValueAt(pos+2) << 14);
            return 3;
        }
        t  = t >> 2;
        t  = t | (Data->ValueAt(pos+1) << 6);
        t  = t | (Data->ValueAt(pos+2) << 14);
        *v = t | (Data->ValueAt(pos+3) << 22);
        return 4;
    }

private:
    const ContainerType* Data;
};

template<class ContainerType>
class CompactedFont : public RefCountBaseNTSStand
{
public:
    typedef PathDataDecoder<ContainerType> PathDataDecoderType;
    unsigned AcquireFont(unsigned startPos);

private:
    const PathDataDecoderType   Decoder;
    unsigned                    NumGlyphs;
    unsigned                    GlyphInfoTablePos;
    unsigned                    KerningTableSize;
    unsigned                    KerningTablePos;

    ArrayUnsafePOD<char>        Name;
    unsigned                    Flags;
    unsigned                    NominalSize;
    float                       Ascent;
    float                       Descent;
    float                       Leading;
};

template<class ContainerType>
unsigned CompactedFont<ContainerType>::AcquireFont(unsigned startPos)
{
    enum { MinFontDataSize = 15 };

    if (Decoder.GetSize() < startPos+MinFontDataSize)
        return 0;

    unsigned pos = startPos;
    unsigned i;
    i = 0;
    while(Decoder.ReadChar(pos + i))
        ++i;

    Name.Resize(i + 1);
    for(i = 0; i < Name.GetSize(); ++i)
        Name[i] = Decoder.ReadChar(pos + i);

    pos += (unsigned)Name.GetSize();

    Flags           =        Decoder.ReadUInt16fixlen(pos); pos += 2;
    NominalSize     =        Decoder.ReadUInt16fixlen(pos); pos += 2;
    Ascent          = (float)Decoder.ReadSInt16fixlen(pos); pos += 2;
    Descent         = (float)Decoder.ReadSInt16fixlen(pos); pos += 2;
    Leading         = (float)Decoder.ReadSInt16fixlen(pos); pos += 2;
    NumGlyphs       =        Decoder.ReadUInt32fixlen(pos); pos += 4;
    unsigned glyphBytes =    Decoder.ReadUInt32fixlen(pos); pos += 4;

    pos += glyphBytes;
    GlyphInfoTablePos = pos;

    pos += NumGlyphs * (2+2+4);
    pos += Decoder.ReadUInt30(pos, &KerningTableSize);
    KerningTablePos = pos;

    pos += KerningTableSize * (2+2+2);

    return pos - startPos;
}

template unsigned CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::AcquireFont(unsigned);

}}
