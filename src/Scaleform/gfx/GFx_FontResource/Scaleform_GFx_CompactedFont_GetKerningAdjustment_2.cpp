#include "f4_common.h"

namespace Scaleform {

template <typename T, int SID>
struct ArrayUnsafeLH_POD
{
    T* Data;
    uint64_t Size;

    const T& operator[](unsigned index) const { return Data[index]; }
};

namespace GFx {

// Reads little-endian values from a compacted font byte stream.
template <class ContainerType>
class PathDataDecoder
{
public:
    unsigned ReadUInt16fixlen(unsigned pos) const
    {
        return (*Data)[pos] | ((*Data)[pos + 1] << 8);
    }

    int ReadSInt16fixlen(unsigned pos) const
    {
        return (int16_t)((uint16_t)(*Data)[pos] | (uint16_t)((uint16_t)(*Data)[pos + 1] << 8));
    }

    const ContainerType* Data;
};

template <class ContainerType>
class CompactedFont
{
public:
    float GetKerningAdjustment(unsigned int lastCode, unsigned int thisCode) const;

    void* vtable;
    int32_t refCount;
    PathDataDecoder<ContainerType> Decoder;    // 0x10
    unsigned int NumGlyphs;                    // 0x18
    unsigned int GlyphInfoTablePos;            // 0x1C
    unsigned int KerningTableSize;             // 0x20
    unsigned int KerningTablePos;              // 0x24
};

// src: PC_PDB_2019 0x14230ba10
// Binary search of the kerning table: 6-byte records of (first code, second code, adjustment).
template <>
float CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> >::GetKerningAdjustment(unsigned int lastCode, unsigned int thisCode) const
{
    int end = (int)KerningTableSize - 1;
    int start = 0;
    while (start <= end)
    {
        int mid = (start + end) / 2;
        unsigned pos = KerningTablePos + mid * 6;
        unsigned firstCode = Decoder.ReadUInt16fixlen(pos);
        unsigned secondCode = Decoder.ReadUInt16fixlen(pos + 2);
        if (lastCode == firstCode && secondCode == thisCode)
            return (float)Decoder.ReadSInt16fixlen(pos + 4);
        bool less = (lastCode != firstCode) ? lastCode < firstCode : thisCode < secondCode;
        if (less)
            end = mid - 1;
        else
            start = mid + 1;
    }
    return 0.0f;
}

}
}
