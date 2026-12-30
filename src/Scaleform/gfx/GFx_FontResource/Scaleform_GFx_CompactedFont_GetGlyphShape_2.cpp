#include "f4_common.h"

namespace Scaleform
{
    template <class T, int SID>
    class ArrayUnsafeLH_POD
    {
    public:
        const T& operator[](unsigned int i) const { return Data[i]; }
        T* Data;
    };

    namespace GFx
    {
        template <class ArrayType>
        class PathDataDecoder
        {
        public:
            unsigned int ReadUInt32(unsigned int pos) const
            {
                const unsigned char* d = &(*Data)[0];
                return d[pos] | (d[pos + 1] << 8) | (d[pos + 2] << 16) | (d[pos + 3] << 24);
            }
            unsigned int ReadUInt15(unsigned int pos, unsigned int* v) const
            {
                const unsigned char* d = &(*Data)[0];
                unsigned int b = d[pos];
                if (!(b & 1))
                {
                    *v = b >> 1;
                    return 1;
                }
                *v = (b >> 1) | (d[pos + 1] << 7);
                return 2;
            }
            const ArrayType* Data;
        };

        template <class ArrayType> class CompactedFont;

        template <class ArrayType>
        class GlyphPathIterator
        {
        public:
            void ReadBounds(unsigned int pos);
            PathDataDecoder<ArrayType> Decoder;     // 0x00
            unsigned int Pos;                       // 0x08
            char pad[0x10];
            unsigned int Count;                     // 0x1c
        private:
            void readPathHeader();
            friend class CompactedFont<ArrayType>;
        };

        template <class ArrayType>
        class CompactedFont
        {
        public:
            void GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<ArrayType>* glyph) const;

            void* refcount[2];
            const PathDataDecoder<ArrayType> Decoder;   // 0x10
            unsigned int NumGlyphs;                     // 0x18
            unsigned int GlyphInfoTablePos;             // 0x1c
        };

        // src: PC_PDB_2019 0x14230b340
        template <class ArrayType>
        void CompactedFont<ArrayType>::GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<ArrayType>* glyph) const
        {
            unsigned int pos = Decoder.ReadUInt32(GlyphInfoTablePos + glyphIndex * 8 + 4);
            glyph->ReadBounds(pos);
            glyph->Pos += glyph->Decoder.ReadUInt15(glyph->Pos, &glyph->Count);
            glyph->readPathHeader();
        }
    }
}

template void Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char, 261> >::GetGlyphShape(unsigned int, Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char, 261> >*) const;
