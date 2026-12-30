#include "f4_common.h"

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UByte;
    typedef unsigned short UInt16;
    typedef short SInt16;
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

    template <class T, int SID = 2>
    class ArrayUnsafeLH_POD
    {
    public:
        const T& operator[](UPInt i) const { return Data[i]; }

        T* Data;
        UPInt Size;
        UPInt Capacity;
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

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            Rect() {}
            Rect(T l, T t, T r, T b) : x1(l), y1(t), x2(r), y2(b) {}
            bool IsEmpty() const { return x1 >= x2 || y1 >= y2; }

            T x1, y1, x2, y2;
        };
        typedef Rect<float> RectF;
    }

    namespace GFx
    {
        class PathDataTypes
        {
        };

        template <class ContainerType>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            PathDataDecoder(const ContainerType& data) : Data(&data) {}

            SInt16 ReadSInt16fixlen(unsigned pos) const
            {
                return SInt16(UInt16((*Data)[pos]) | (UInt16((*Data)[pos + 1]) << 8));
            }
            UInt32 ReadUInt32fixlen(unsigned pos) const
            {
                return UInt32((*Data)[pos]) | (UInt32((*Data)[pos + 1]) << 8) | (UInt32((*Data)[pos + 2]) << 16) | (UInt32((*Data)[pos + 3]) << 24);
            }

            const ContainerType* Data;
        };

        template <class ContainerType>
        class GlyphPathIterator
        {
        public:
            GlyphPathIterator(const PathDataDecoder<ContainerType>& data) : Data(data) {}

            __declspec(noalias) void ReadBounds(unsigned pos);

            SInt16 GetXMin() const { return XMin; }
            SInt16 GetYMin() const { return YMin; }
            SInt16 GetXMax() const { return XMax; }
            SInt16 GetYMax() const { return YMax; }

            PathDataDecoder<ContainerType> Data;
            unsigned Pos;
            SInt16 XMin;
            SInt16 YMin;
            SInt16 XMax;
            SInt16 YMax;
            int MoveX;
            int MoveY;
            unsigned NumContours;
            unsigned NumEdges;
            unsigned EdgePos;
            bool JumpToPos;
        };

        template <class ContainerType>
        class CompactedFont : public RefCountBaseNTSStandIn
        {
        public:
            typedef GlyphPathIterator<ContainerType> GlyphPathIteratorType;

            float GetGlyphHeight(unsigned glyphIndex) const;

        private:
            unsigned getGlyphPos(unsigned glyphIndex) const { return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * 8 + 4); }
            __forceinline void getGlyphBounds(unsigned glyphIndex, Render::Rect<SInt16>& r) const
            {
                GlyphPathIteratorType glyph(Decoder);
                glyph.ReadBounds(getGlyphPos(glyphIndex));
                r.x1 = glyph.GetXMin();
                r.y1 = glyph.GetYMin();
                r.x2 = glyph.GetXMax();
                r.y2 = glyph.GetYMax();
                if (r.x1 >= r.x2 || r.y1 >= r.y2)
                {
                    r.x1 = 0;
                    r.y1 = 0;
                    r.x2 = Decoder.ReadSInt16fixlen(GlyphInfoTablePos + glyphIndex * 8 + 2);
                    r.y2 = 0;
                }
            }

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

        // src: PC_PDB_2019 0x14230ae10
        template <class ContainerType>
        float CompactedFont<ContainerType>::GetGlyphHeight(unsigned glyphIndex) const
        {
            GlyphPathIteratorType it(Decoder);
            it.ReadBounds(getGlyphPos(glyphIndex));
            SInt16 y1, y2;
            if (it.GetXMin() < it.GetXMax() && it.GetYMin() < it.GetYMax())
            {
                y1 = it.GetYMin();
                y2 = it.GetYMax();
            }
            else
                y1 = y2 = 0;
            return float(y2 - y1);
        }

        template class CompactedFont<ArrayPagedLH_POD<UByte, 12, 256, 261> >;
    }
}
