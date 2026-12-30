#include "f4_common.h"

// src: PC_PDB_2019 0x14230a960 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (layout)
    template <class T, int Id>
    class AllocatorPagedLH_POD
    {
        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (base, members, ValueAt)
    template <class T, int Shift, int Count, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        T ValueAt(unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    template <class T, int Shift, int Count, int Id>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, Shift, Count, AllocatorPagedLH_POD<T, Id> >
    {
    };

    namespace Render
    {
        template <class T> class RectData;
        template <class T> class Rect;

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, constructor, SetRect, operator=)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            Rect(float left, float top, float right, float bottom) { SetRect(left, top, right, bottom); }

            void SetRect(float left, float top, float right, float bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }
            void SetRect(const Rect& rect) { SetRect(rect.x1, rect.y1, rect.x2, rect.y2); }

            const Rect& operator=(const Rect& rect)
            {
                SetRect(rect);
                return *this;
            }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (RangeType value)
        struct PathDataTypes
        {
            enum RangeType
            {
                MaxUInt7 = 0x7f
            };
        };

        // src: PDB 1.10.155 (base, member, constructor, GetData, ReadUInt32fixlen, ReadSInt16fixlen, ReadSInt15)
        template <class Container>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            PathDataDecoder(const Container& data) : Data(&data) {}

            const Container& GetData() const { return *Data; }

            unsigned int ReadUInt32fixlen(unsigned int pos) const
            {
                return Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8) | (Data->ValueAt(pos + 2) << 16) |
                       (Data->ValueAt(pos + 3) << 24);
            }

            int ReadSInt16fixlen(unsigned int pos) const
            {
                return short(Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8));
            }

            // a 15-bit signed value in one byte (low bit clear) or two (low bit set)
            unsigned int ReadSInt15(unsigned int pos, int* result) const
            {
                int value = (signed char)Data->ValueAt(pos);
                if ((value & 1) == 0)
                {
                    *result = value >> 1;
                    return 1;
                }
                value = int((value >> 1) & MaxUInt7);
                *result = int(value | ((signed char)Data->ValueAt(pos + 1) << 7));
                return 2;
            }

            const Container* Data;
        };

        // src: PDB 1.10.155 (members, constructor, ReadBounds, ValidBounds, SetSpaceBounds, GetBounds)
        template <class Container>
        class GlyphPathIterator
        {
        public:
            GlyphPathIterator(const Container& data) : Data(data) {}

            void ReadBounds(unsigned int pos)
            {
                int value;
                Pos = pos;
                Pos += Data.ReadSInt15(Pos, &value);
                XMin = short(value);
                Pos += Data.ReadSInt15(Pos, &value);
                YMin = short(value);
                Pos += Data.ReadSInt15(Pos, &value);
                XMax = short(value);
                Pos += Data.ReadSInt15(Pos, &value);
                YMax = short(value);
            }

            bool ValidBounds() const { return XMin < XMax && YMin < YMax; }

            void SetSpaceBounds(unsigned int advance)
            {
                XMin = YMin = YMax = 0;
                XMax = (short)advance;
            }

            Render::Rect<float>& GetBounds(Render::Rect<float>* rect) const
            {
                *rect = Render::Rect<float>(XMin, YMin, XMax, YMax);
                return *rect;
            }

            PathDataDecoder<Container> Data;
            unsigned int Pos;
            short XMin;
            short YMin;
            short XMax;
            short YMax;
            uint8_t unknown014[0x1c];
        };

        template <class Container> class CompactedFont;

        // src: PDB 1.10.155 (members, getGlyphPos, GetAdvanceInt, GetGlyphBounds)
        template <>
        class CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >
        {
        public:
            unsigned int GetAdvanceInt(unsigned int glyphIndex) const
            {
                unsigned int pos = GlyphInfoTablePos + glyphIndex * (2 + 2 + 4) + 2;
                return Decoder.ReadSInt16fixlen(pos);
            }

            Render::Rect<float>& GetGlyphBounds(unsigned int glyphIndex, Render::Rect<float>* prect) const;

            uint8_t unknown000[0x10];
            const PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Decoder;
            unsigned int NumGlyphs;
            unsigned int GlyphInfoTablePos;

        private:
            unsigned int getGlyphPos(unsigned int glyphIndex) const
            {
                // each glyph record holds its advance, a reserved word and the position of its path
                return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * (2 + 2 + 4) + 2 + 2);
            }
        };

        Render::Rect<float>& CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::GetGlyphBounds(
            unsigned int glyphIndex, Render::Rect<float>* prect) const
        {
            GlyphPathIterator<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > it(Decoder.GetData());
            it.ReadBounds(getGlyphPos(glyphIndex));
            if (!it.ValidBounds())
            {
                it.SetSpaceBounds(GetAdvanceInt(glyphIndex));
            }
            return it.GetBounds(prect);
        }
    }
}
