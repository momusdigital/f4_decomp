#include "f4_common.h"

namespace Scaleform
{
    typedef unsigned long long UPInt;

    template <class T, int PageSh, int PtrPoolInc, int SID>
    class ArrayPagedLH_POD
    {
    public:
        enum { PageSize = 1 << PageSh, PageMask = PageSize - 1 };

        const T& operator[](UPInt i) const { return Pages[i >> PageSh][i & PageMask]; }

        UPInt Size;        // 0x00
        UPInt NumPages;    // 0x08
        UPInt MaxPages;    // 0x10
        UPInt Reserved;    // 0x18 (unknown)
        T** Pages;                      // 0x20
    };

    namespace GFx
    {
        template <class ArrayType>
        class PathDataDecoder
        {
        public:
            unsigned int ReadUInt32(unsigned int pos) const
            {
                return (*Data)[pos] | ((*Data)[pos + 1] << 8) | ((*Data)[pos + 2] << 16) | ((*Data)[pos + 3] << 24);
            }
            const ArrayType* Data;
        };

        template <class ArrayType>
        class GlyphPathIterator
        {
        public:
            void StartGlyph(unsigned int pos);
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

        // src: PC_PDB_2019 0x14230b290
        template <>
        void CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >* glyph) const
        {
            glyph->StartGlyph(Decoder.ReadUInt32(GlyphInfoTablePos + glyphIndex * 8 + 4));
        }
    }
}
