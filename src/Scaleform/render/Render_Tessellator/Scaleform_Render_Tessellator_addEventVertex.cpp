#include "f4_common.h"
#include <math.h>

// src: PC_PDB_2019 0x1423752b0
// Scaleform::Render::Tessellator::addEventVertex(
//     Tessellator::MonoChainType const*, float, bool),
// from Scaleform/Render/Render_Tessellator.cpp.

namespace Scaleform {
namespace Render {

typedef float    CoordType;
typedef int16_t  SInt16;
typedef uint16_t UInt16;
typedef size_t   UPInt;

class LinearHeap;

// Page-based array used by the tessellator. Pages are fixed-size blocks of
// 1 << PageSh elements; a page is allocated on first use.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    void allocPage(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

template<class T>
class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    size_t      Size;
    T*          Array;
};

// The tessellator's output vertex; the 2019 build keeps it at Render scope.
struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
    UInt16    Mesh;
};

// The tessellator's polymorphic base; only the vfptr slot matters for layout.
class TessBase
{
protected:
    void* vfptr;
};

class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };

    struct SrcVertexType
    {
        CoordType x, y;
    };

private:
    struct PathType
    {
        unsigned start;
        unsigned end;
        unsigned leftStyle;
        unsigned rightStyle;
    };

    struct EdgeType
    {
        unsigned  lower;  // Edge lower point (global index)
        CoordType slope;  // Change in X for a unit Y increase
    };

    struct MonoChainType
    {
        unsigned    edge;       // Current edge index during monotonization
        unsigned    end;        // Ending edge in chain
        CoordType   ySort;      // Y coordinate to sort
        CoordType   xb;         // Scanbean bottom X during monotonization
        CoordType   xt;         // Scanbeam top X during monotonization

        SInt16      dir;        // Edge direction, +1=up, -1=down
        UInt16      flags;

        UInt16      leftStyle;  // Original left style
        UInt16      rightStyle; // Original right style
        UInt16      leftBelow;  // Left style below scan line
        UInt16      leftAbove;  // Left style above scan line
        UInt16      rightBelow; // Right style below scan line
        UInt16      rightAbove; // Right style above scan line

        unsigned    posIntr;    // Position in the ActiveChains table at
                                // the bottom of the slab, before perceiving
                                // the intersections
        unsigned    posScan;    // Position in the scan-beam
    };

    struct IntersectionType;
    struct ScanChainType;
    struct BaseLineType;
    struct PendingEndType;
    struct MonotoneType;
    struct MonoVertexType;
    struct TmpEdgeAAType;
    struct EdgeAAType;
    struct OuterEdgeType;
    struct StrokerEdgeType;
    struct InnerQuadType;
    struct StarVertexType;
    struct TriangleType;
    struct TessMesh;

    enum TessStyleType
    {
        TessStyleOpaque = 2
    };

    enum EdgeFlags_e
    {
        EndChainFlag    = 1 << 1,
        VisibleChain    = 1 << 2,
        EventFlag       = 1 << 3,
        HasIntersection = 1 << 4
    };

    unsigned addEventVertex(const SrcVertexType& v1);
    unsigned addEventVertex(const MonoChainType* mc, CoordType yb,
                            bool enforceFlag);
    CoordType calcX(const EdgeType* edge, CoordType y) const;

    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    bool                                        StrokerMode;
    bool                                        InvasiveMerge;
    bool                                        HasComplexFill;
    unsigned                                    VertexLimit;

    ArrayUnsafe<unsigned long>                  ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    ArrayPaged<SrcVertexType, 4, 16>            SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;

    ArrayPaged<MonoChainType*, 4, 8>            ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8>            InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;

    ArrayUnsafe<int>                            StyleCounts;

    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;

    ArrayPaged<ScanChainType, 4, 8>             ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8>             ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    ArrayPaged<PendingEndType, 4, 4>            PendingEnds;

    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    ArrayPaged<TessVertex, 4, 16>               MeshVertices;

    ArrayUnsafe<unsigned short>                 StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    ArrayPaged<TriangleType, 4, 16>             MeshTriangles;

    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;

    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    CoordType                                   IntersectionEpsilon;
    ArrayPaged<MonoVertexType*, 4, 8>           LeftChain;
    ArrayPaged<MonoVertexType*, 4, 8>           RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    ArrayUnsafe<EdgeAAType>                     EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;

    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;

    ArrayPaged<StarVertexType, 4, 16>           StarVertices;

    int                                         FakeVar;
};

__forceinline CoordType Tessellator::calcX(const EdgeType* edge, CoordType y) const
{
    const SrcVertexType& lower = SrcVertices[edge->lower];
    return lower.x + (y - lower.y) * edge->slope;
}

//-----------------------------------------------------------------------
__forceinline unsigned Tessellator::addEventVertex(const SrcVertexType& self)
{
    if(self.x > LastX)
    {
        TessVertex v2;
        v2.x = LastX = self.x;
        v2.y = self.y;
        v2.Idx = ~0U;
        v2.Styles[0] = v2.Styles[1] = 0xFFFFU;
        v2.Flags = TessStyleOpaque;
        v2.Mesh = 0;
        MeshVertices.PushBack(v2);
    }
    return (unsigned)MeshVertices.GetSize() - 1;
}

//-----------------------------------------------------------------------
unsigned Tessellator::addEventVertex(const MonoChainType* mc,
                                     CoordType yb, bool enforceFlag)
{
    // (1) Check the condition if the left and right styles remain
    //     the same and producing the vertex is not enforced.
    //------------
    EdgeType* edge = &Edges[mc->edge];
    if(!enforceFlag && (mc->flags & HasIntersection) == 0 &&
        mc->leftBelow == mc->leftAbove &&
        mc->rightBelow == mc->rightAbove)
    {
        // (2) If the styles are the same, add the event vertex only
        //     in case the current edge has changed (EventFlag) and its
        //     lower vertex lies exactly on the scan-beam. The lastPool
        //     condition is necessary to process self-intersections
        //     correctly. When the horizontal band is divided into a
        //     number of sub-bands in function processInterior(),
        //     there should be a check for adding the same vertex
        //     only once. The next sub-band will have a different
        //     Y coordinate and the same vertex will be skipped.
        //     This branch is executed most frequently. Also only in
        //     this branch the function may return -1 ("No Event").
        //---------------
        if((mc->flags & EventFlag) != 0 &&
           SrcVertices[edge->lower].y == yb)
        {
            return addEventVertex(SrcVertices[edge->lower]);
        }
        else
        {
            return ~0U;
        }
    }
    else
    {
        // (3) The styles on the left and right are different, or
        //     the vertex is enforced. It may also mean the edge
        //     intersects with another one. The algorithm does not
        //     distinguish the cases when the edges do intersect, or
        //     the styles change for another reason (integrity violation).
        //     This generalization makes the algorithm extremely robust.
        //     Before calculating the intersection it is a good idea to
        //     check for trivial cases, when the current scan-beam
        //     coincides with the lower or upper edge vertex.
        //     This branch always returns a valid vertex, whether
        //     a new or existing one.
        //--------------
        if(SrcVertices[edge->lower].y == yb)
        {
            return addEventVertex(SrcVertices[edge->lower]);
        }

        if((mc->flags & EndChainFlag) != 0 &&
            SrcVertices[edge->lower+mc->dir].y == yb)
        {
            return addEventVertex(SrcVertices[edge->lower+mc->dir]);
        }

        // (4) The scan-bean differs from the lower or upper vertex,
        //     calculate the intersection point with function calcX().
        //     This code also checks for the same X coordinate with
        //     certain Epsilon value. If the difference between the
        //     lastPool X and the calculated X is within this epsilon,
        //     the vertices merge.
        //--------------
        CoordType x = calcX(edge, yb);
        if(x - LastX > fabsf(yb) * Epsilon)
        {
            TessVertex v2;
            v2.x = LastX = x;
            v2.y = yb;
            v2.Idx = ~0U;
            v2.Styles[0] = v2.Styles[1] = 0xFFFFU;
            v2.Flags = TessStyleOpaque;
            v2.Mesh = 0;
            MeshVertices.PushBack(v2);
        }
    }
    return (unsigned)MeshVertices.GetSize() - 1;
}

} // namespace Render
} // namespace Scaleform
