#include "f4_common.h"

// src: PC_PDB_2019 0x14237e2d0
// Scaleform::Render::Tessellator::growMonotone(MonotoneType*, unsigned,
// unsigned), from Scaleform/Render/Render_Tessellator.cpp.

namespace Scaleform {
namespace Render {

typedef float    CoordType;
typedef int16_t  SInt16;
typedef uint16_t UInt16;
typedef uint32_t UInt32;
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

    void Clear()
    {
        Size = 0;
    }

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    void PopBack()
    {
        if(Size) --Size;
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

    const T& Back() const
    {
        return (*this)[Size - 1];
    }

    T& Back()
    {
        return (*this)[Size - 1];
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

// Jagged array: one page-based array per index.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayJagged
{
    struct ArrayType
    {
        UPInt   Size;
        UPInt   NumPages;
        UPInt   MaxPages;
        T**     Pages;
    };

public:
    enum PageScale_e
    {
        ArrayInc  = 16,

        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    UPInt GetSize(UPInt i) const
    {
        return Arrays[i].Size;
    }

private:
    void allocPage(ArrayType* a, UPInt nb);

    T* dataPtr(UPInt i)
    {
        ArrayType* a = &Arrays[i];
        UPInt nb = a->Size >> PageShift;
        if(nb >= a->NumPages)
        {
            allocPage(a, nb);
        }
        return a->Pages[nb] + (a->Size & PageMask);
    }

    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};

template<class T>
class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

template<class T>
class ArrayMatrix
{
public:
    const T& At(UPInt i, UPInt j) const { return Array[i * Size + j]; }
          T& At(UPInt i, UPInt j)       { return Array[i * Size + j]; }
    T   ValueAt(UPInt i, UPInt j) const { return Array[i * Size + j]; }

private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

enum TessStyleFlags
{
    TessStyleTranslucent = 0x0001,
    TessStyleOpaque      = 0x0002,
    TessStyleFactorHalf  = 0x0004,
    TessStyleFactorOne   = 0x0008,
    TessStyleMixColors   = 0x0010,
    TessStyleUseColor2   = 0x0020,
    TessStyleComplex     = 0x8000
};

struct TessMesh
{
    unsigned MeshIdx;
    unsigned Style1;
    unsigned Style2;
    unsigned Flags1;
    unsigned Flags2;
    unsigned StartVertex;
    unsigned VertexCount;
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

    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };

    struct TriangleType
    {
        union
        {
            struct { MonoVertexType *v1, *v2, *v3; } m;
            struct { unsigned v1, v2, v3; } t;
        } d;
    };

private:
    enum EdgeFlags_e
    {
        EndChainFlag    = 1 << 1,
        VisibleChain    = 1 << 2,
        EventFlag       = 1 << 3,
        HasIntersection = 1 << 4
    };

    enum
    {
        LeftFlag    = 0x80000000U,
        VisitedFlag = 0x40000000U
    };

    static inline bool isLeft(unsigned v)        { return (v & LeftFlag) != 0; }

    struct PathType
    {
        unsigned start;
        unsigned end;
        unsigned leftStyle;
        unsigned rightStyle;
    };

    struct EdgeType
    {
        unsigned  lower;
        CoordType slope;
    };

    struct MonoChainType
    {
        unsigned    edge;
        unsigned    end;
        CoordType   ySort;
        CoordType   xb;
        CoordType   xt;
        SInt16      dir;
        UInt16      flags;
        UInt16      leftStyle;
        UInt16      rightStyle;
        UInt16      leftBelow;
        UInt16      leftAbove;
        UInt16      rightBelow;
        UInt16      rightAbove;
        unsigned    posIntr;
        unsigned    posScan;
    };

    struct IntersectionType;
    struct BaseLineType;
    struct ScanChainType;
    struct PendingEndType;
    struct MonotoneType;
    struct TmpEdgeAAType;
    struct EdgeAAType;
    struct OuterEdgeType;
    struct StrokerEdgeType;
    struct InnerQuadType;
    struct StarVertexType;
    struct TessVertex;

    void growMonotone(MonotoneType* m, unsigned vertex);
    void growMonotone(MonotoneType* m, unsigned left, unsigned right);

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

    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    ArrayJagged<TriangleType, 4, 16>            MeshTriangles;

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

struct Tessellator::MonotoneType
{
    MonoVertexType* start;
    union
    {
        struct
        {
            unsigned    lastIdx;
            unsigned    prevIdx1;
            unsigned    prevIdx2;
        } m;
        struct
        {
            unsigned    startTriangle;
            unsigned    numTriangles;
            unsigned    meshIdx;
        } t;
    } d;
    unsigned        style;
    BaseLineType*   lowerBase;
};

__forceinline void Tessellator::growMonotone(MonotoneType* m, unsigned vertex)
{
    MonoVertexType mv;
    mv.next   = 0;
    mv.srcVer = vertex;
    mv.aaVer  = vertex;
    if(m->start == 0)
    {
        MonoVertices.PushBack(mv);
        m->start    = &MonoVertices.Back();
        m->d.m.prevIdx2 = ~0U;
        m->d.m.prevIdx1 = ~0U;
        m->d.m.lastIdx  = (unsigned)MonoVertices.GetSize() - 1;
    }
    else
    {
        MonoVertexType& last = MonoVertices[m->d.m.lastIdx];
        if(last.srcVer != vertex)
        {
            MonoVertices.PushBack(mv);
            last.next   = &MonoVertices.Back();
            m->d.m.prevIdx2 = m->d.m.prevIdx1;
            m->d.m.prevIdx1 = m->d.m.lastIdx;
            m->d.m.lastIdx  = (unsigned)MonoVertices.GetSize() - 1;
        }
    }
}

void Tessellator::growMonotone(MonotoneType* m, unsigned left, unsigned right)
{
    if(left  != ~0U) growMonotone(m, left  |  LeftFlag);
    if(right != ~0U) growMonotone(m, right & ~LeftFlag);
}

} // namespace Render
} // namespace Scaleform
