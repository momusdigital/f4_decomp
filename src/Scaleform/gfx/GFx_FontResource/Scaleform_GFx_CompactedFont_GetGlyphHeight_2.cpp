#include "f4_common.h"

namespace Scaleform {
template<class T, int Stat> class ArrayUnsafeLH_POD {
    T* Data;
    size_t Size, Capacity;
public:
    const T* GetDataPtr() const { return Data; }
};
namespace GFx {
template<class Container> class PathDataDecoder {
public:
    const Container& Data;
    static unsigned ReadUInt32(const unsigned char* bytes, unsigned pos) {
        return bytes[pos] | ((bytes[pos + 1] | ((bytes[pos + 2] | (unsigned(bytes[pos + 3]) << 8)) << 8)) << 8);
    }
};
template<class Container> class GlyphPathIterator {
public:
    PathDataDecoder<Container> Decoder;
    unsigned Pos;
    short xMin, yMin, xMax, yMax;
    unsigned pathState[7];
    explicit GlyphPathIterator(const PathDataDecoder<Container>& decoder) : Decoder(decoder) {}
    void ReadBounds(unsigned pos);
};
template<class Container> class CompactedFont {
    unsigned char refCountBase[16];
    const PathDataDecoder<Container> Decoder;
    unsigned NumGlyphs, GlyphInfoTablePos;
public:
    float GetGlyphHeight(unsigned glyphIndex) const;
};

typedef ArrayUnsafeLH_POD<unsigned char, 261> FontData;
// src: PC_PDB_2019 0x14230aee0
template<> float CompactedFont<FontData>::GetGlyphHeight(unsigned glyphIndex) const
{
    const unsigned char* bytes = Decoder.Data.GetDataPtr();
    const unsigned pos = GlyphInfoTablePos + glyphIndex * 8 + 4;
    GlyphPathIterator<FontData> it(Decoder);
    it.ReadBounds(Decoder.ReadUInt32(bytes, pos));
    if (it.xMin >= it.xMax || it.yMin >= it.yMax)
        it.yMin = it.yMax = 0;
    return float(it.yMax - it.yMin);
}
} }
