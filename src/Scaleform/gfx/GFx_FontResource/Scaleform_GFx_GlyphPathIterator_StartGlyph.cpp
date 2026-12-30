#include "f4_common.h"

namespace Scaleform {

template <class T, int PageShift = 12, int PageSize = 256, int Stat = 261>
class ArrayPagedLH_POD {
public:
    void* pad[4];
    T* const* Pages;
};

namespace GFx {

template <class Container>
class PathDataDecoder {
public:
    const Container* pData;

    struct EdgeReader {
        const Container* pData;
        const unsigned char* const* pages;
        EdgeReader(const Container* d) : pData(d), pages(d->Pages) {}

        unsigned char getByte(unsigned int p) const { return pages[p >> 12][p & 0xFFF]; }

        unsigned int ReadUInt15(unsigned int pos, unsigned int* pval) const {
            unsigned int t = (unsigned int)getByte(pos);
            if ((t & 1) == 0) { *pval = t >> 1; return 1; }
            t = (t >> 1);
            *pval = (unsigned int)(t | (unsigned int)((unsigned int)getByte(pos + 1) << 7));
            return 2;
        }
    };
};

template<class Array>
class GlyphPathIterator {
    PathDataDecoder<Array> Data;   // 0x00
    unsigned int Pos;              // 0x08
    short XMin;                    // 0x0c
    short YMin;                    // 0x0e
    short XMax;                    // 0x10
    short YMax;                    // 0x12
    int MoveX;                     // 0x14
    int MoveY;                     // 0x18
    unsigned int NumContours;      // 0x1c
    unsigned int NumEdges;         // 0x20
    unsigned int EdgePos;          // 0x24
    bool JumpToPos;                // 0x28
public:
    void ReadBounds(unsigned int pos);
    void StartGlyph(unsigned int pos);
private:
    void readPathHeader();
};

} }

typedef Scaleform::GFx::PathDataDecoder<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> > DecoderType;

// src: PC_PDB_2019 0x142310f10
void Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::StartGlyph(unsigned int pos)
{
    ReadBounds(pos);
    DecoderType::EdgeReader reader(Data.pData);
    Pos += reader.ReadUInt15(Pos, &NumContours);
    readPathHeader();
}
