// Functions of Scaleform/gfx/GFx_FontGlyphPacker in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14239f720  Scaleform/gfx/GFx_FontGlyphPacker.cpp:109
namespace ns_Scaleform_GFx_ComputeGeometryHash {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontGlyphPacker.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14239f720

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0),         FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};
enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};
enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
struct FillStyleType
{
};
struct StrokeStyleType
{
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
public:
    virtual bool     IsEmpty() const ;
    virtual unsigned GetFillStyleCount()   const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
    virtual unsigned GetStartingPos() const = 0;
    virtual void Rewind() const ;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
}}
namespace Scaleform {
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};
}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform { namespace GFx {
static UInt32 ComputeBernsteinHash(const void* buf, unsigned size, UInt32 seed = 5381)
{
    const UByte*    data    = (const UByte*) buf;
    UInt32          hash    = seed;
    while (size)
    {
        size--;
        hash = ((hash << 5) + hash) ^ (unsigned)data[size];
    }
    return hash;
}
UInt32 ComputeGeometryHash(const Render::ShapeDataInterface& sh)
{
    if (sh.IsEmpty())
        return 0;
    UInt32 hash = 5381;
    ShapePosInfo pos(sh.GetStartingPos());
    ShapePathType pathType;
    PathEdgeType pathEdge;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    while((pathType = sh.ReadPathInfo(&pos, coord, styles)) != Shape_EndShape)
    {
        if (!first && pathType == Shape_NewLayer)
            break;
        first = false;
        hash = ComputeBernsteinHash(&styles, sizeof(styles), hash);
        if (styles[0] != styles[1])
        {
            hash = ComputeBernsteinHash(&coord, 2 * sizeof(float), hash);
            while((pathEdge = sh.ReadEdge(&pos, coord)) != Edge_EndPath)
            {
                if (pathEdge == Edge_LineTo)
                    hash = ComputeBernsteinHash(&coord, 2 * sizeof(float), hash);
                else
                    hash = ComputeBernsteinHash(&coord, 4 * sizeof(float), hash);
            }
        }
        else
        {
            sh.SkipPathData(&pos);
        }
    }
    return hash;
}
}}
}   // namespace ns_Scaleform_GFx_ComputeGeometryHash

// @f4 0x14239ff00  Scaleform/gfx/GFx_FontGlyphPacker.cpp:45
namespace ns_Scaleform_GFx_IsEqualGeometry {
namespace Scaleform
{
// Reference-counted base of the render interfaces (71 = ShapeData, the memory
// statistic class the shape data is accounted to). Only its place in front of
// the derived interface matters here; the count itself is not touched.
template<class T, int StatId>
class RefCountBase
{
public:
    virtual ~RefCountBase() { }
};

namespace Render
{

// Reader position inside compact path data.
struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;

    ShapePosInfo() : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0),
        FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};

// Path types returned by ShapeDataInterface::ReadPathInfo.
enum ShapePathType
{
    Shape_NewPath  = 1, // New path begins
    Shape_NewLayer = 2, // New layer and new path begins
    Shape_EndShape = 0  // No more shape data
};

// Segment types returned by ShapeDataInterface::ReadEdge.
enum PathEdgeType
{
    Edge_LineTo  =  1,  // Straight line
    Edge_QuadTo  =  2,  // Quadratic curve
    Edge_CubicTo =  3,  // Cubic curve
    Edge_EndPath =  0,  // No more path data

    Edge_MaxCoord = 6   // Max number of coordinates one segment can read
};

struct FillStyleType
{
    uint32_t Color;
    void*    pFill;
};

struct StrokeStyleType
{
    float    Width;
    float    Units;
    unsigned Flags;
    float    Miter;
    uint32_t Color;
    void*    pFill;
    void*    pDashes;
};

// Abstract reader over one shape's path data.
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, 71>
{
public:
    virtual bool     IsEmpty() const { return false; }
    virtual unsigned GetFillStyleCount() const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;

    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;

    virtual unsigned GetStartingPos() const = 0;

    virtual void Rewind() const { }

    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;
    virtual PathEdgeType  ReadEdge(ShapePosInfo* pos, float* coord) const = 0;

    virtual void SkipPathData(ShapePosInfo* pos) const = 0;
};

} // namespace Render

namespace GFx
{

// src: PC_PDB_2019 0x14239ff00
bool IsEqualGeometry(const Render::ShapeDataInterface& a, const Render::ShapeDataInterface& b)
{
    bool e1 = a.IsEmpty();
    bool e2 = b.IsEmpty();
    if (e1 || e2)
        return e1 == e2;

    unsigned startPos1 = a.GetStartingPos();
    unsigned startPos2 = b.GetStartingPos();
    Render::ShapePosInfo posInfo1(startPos1);
    Render::ShapePosInfo posInfo2(startPos2);

    Render::ShapePathType pathType1;
    Render::ShapePathType pathType2;
    Render::PathEdgeType  edgeType1;
    Render::PathEdgeType  edgeType2;
    float    coord1[Render::Edge_MaxCoord];
    float    coord2[Render::Edge_MaxCoord];
    unsigned styles1[3];
    unsigned styles2[3];

    bool done = false;
    bool first = true;
    while (!done)
    {
        pathType1 = a.ReadPathInfo(&posInfo1, coord1, styles1);
        pathType2 = b.ReadPathInfo(&posInfo2, coord2, styles2);

        if (pathType1 != pathType2)
            return false;

        if (pathType1 == Render::Shape_EndShape)
            break;

        if (pathType1 == Render::Shape_NewLayer || first)
            first = false;

        if (memcmp(styles1, styles2, 3 * sizeof(unsigned)) != 0)
            return false;

        if (memcmp(coord1, coord2, 2 * sizeof(float)) != 0)
            return false;

        for (;;)
        {
            edgeType1 = a.ReadEdge(&posInfo1, coord1);
            edgeType2 = b.ReadEdge(&posInfo2, coord2);

            if (edgeType1 != edgeType2)
                return false;

            if (edgeType1 == Render::Edge_EndPath)
                break;

            if (memcmp(coord1, coord2,
                       sizeof(float) * ((edgeType1 == Render::Edge_QuadTo) ? 4 : 2)) != 0)
                return false;
        }
    }
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_IsEqualGeometry
