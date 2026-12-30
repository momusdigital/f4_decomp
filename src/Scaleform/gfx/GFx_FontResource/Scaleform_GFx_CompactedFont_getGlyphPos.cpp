#include "f4_common.h"

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    template <int SID>
    struct AllocatorBaseLH
    {
    };

    template <class T>
    struct ConstructorPagedPOD
    {
    };

    template <class T, int SID>
    struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T>
    {
    };

    template <class T, int PageSh, int PtrPoolInc, class Allocator>
    class ArrayPagedBase : public Allocator
    {
    public:
        enum
        {
            PageShift = PageSh,
            PageSize = 1 << PageShift,
            PageMask = PageSize - 1
        };

        const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }

        UPInt Size;
        UPInt NumPages;
        UPInt MaxPages;
        T** Pages;
    };

    template <class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 2>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
    {
    };

    template <class T, int SID>
    class ArrayUnsafePOD
    {
    public:
        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    // stand-in for RefCountBaseNTS<C,Stat>
    class RefCountBaseNTSStandIn
    {
    public:
        virtual ~RefCountBaseNTSStandIn();

        int RefCount;
    };

    namespace GFx
    {
        class PathDataTypes
        {
        };

        template <class ContainerType>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            UInt32 ReadUInt32fixlen(unsigned pos) const
            {
                return UInt32((*Data)[pos]) | (UInt32((*Data)[pos + 1]) << 8) | (UInt32((*Data)[pos + 2]) << 16) | (UInt32((*Data)[pos + 3]) << 24);
            }

            const ContainerType* Data;
        };

        template <class ContainerType>
        class CompactedFont : public RefCountBaseNTSStandIn
        {
        private:
            unsigned getGlyphPos(unsigned glyphIndex) const;

            const PathDataDecoder<ContainerType> Decoder;
            unsigned NumGlyphs;
            unsigned GlyphInfoTablePos;
            unsigned KerningTableSize;
            unsigned KerningTablePos;
            ArrayUnsafePOD<char, 2> Name;
            unsigned Flags;
            unsigned NominalSize;
            float Ascent;
            float Descent;
            float Leading;
        };

        // src: PC_PDB_2019 0x142313890
        template <class ContainerType>
        unsigned CompactedFont<ContainerType>::getGlyphPos(unsigned glyphIndex) const
        {
            return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * 8 + 4);
        }

        template class CompactedFont<ArrayPagedLH_POD<UByte, 12, 256, 261> >;
    }
}
