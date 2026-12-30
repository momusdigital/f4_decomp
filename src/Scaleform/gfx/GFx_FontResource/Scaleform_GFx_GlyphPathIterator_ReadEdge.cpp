#include "f4_common.h"

namespace Scaleform {
template <class T, int A, int B, int C> class ArrayPagedLH_POD {};
namespace GFx {
template <class ContainerType>
class PathDataDecoder {
public:
    unsigned ReadEdge(unsigned pos, int* data) const;
    const ContainerType* pData;
};
template <class ContainerType>
class GlyphPathIterator {
public:
    enum { Edge_HLine, Edge_VLine, Edge_Line, Edge_Quad };
    void ReadEdge(int* edge);
    PathDataDecoder<ContainerType> Decoder;   // 00
    unsigned NumPathsLeft;                    // 08 (set to Pos at the end of a shape)
    unsigned unk0c, unk10;
    int LastX;                                // 14
    int LastY;                                // 18
    unsigned unk1c;
    unsigned EdgeCount;                       // 20
    unsigned Pos;                             // 24
    bool HasMorePaths;                        // 28
};
}}

using namespace Scaleform;
using namespace Scaleform::GFx;
typedef ArrayPagedLH_POD<unsigned char, 12, 256, 261> GlyphContainer;

// src: PC_PDB_2019 0x14230ee20
template <>
void GlyphPathIterator<GlyphContainer>::ReadEdge(int* edge) {
    Pos += Decoder.ReadEdge(Pos, edge);
    switch (edge[0]) {
    case Edge_HLine:
        LastX += edge[1];
        edge[0] = Edge_Line;
        edge[1] = LastX;
        edge[2] = LastY;
        break;
    case Edge_VLine:
        LastY += edge[1];
        edge[0] = Edge_Line;
        edge[1] = LastX;
        edge[2] = LastY;
        break;
    case Edge_Line:
        LastX += edge[1];
        LastY += edge[2];
        edge[1] = LastX;
        edge[2] = LastY;
        break;
    case Edge_Quad:
        LastX += edge[1];
        LastY += edge[2];
        edge[1] = LastX;
        edge[2] = LastY;
        LastX += edge[3];
        LastY += edge[4];
        edge[3] = LastX;
        edge[4] = LastY;
        break;
    }
    if (EdgeCount)
        --EdgeCount;
    if (EdgeCount == 0 && HasMorePaths)
        NumPathsLeft = Pos;
}
