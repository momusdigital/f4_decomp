// Functions of Scaleform/render/Render_ShapeMeshProvider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x1421d23c0  Scaleform/render/render_boundbox.h:536
namespace ns_Scaleform_Render_ExpandBoundsToLayerStrokes {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421d23c0
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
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
class RefCountNTSImpl : public RefCountNTSImplCore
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
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
public:
    inline C* operator -> ()  const        ;
    inline operator C* () const            ;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
public:
    MemoryHeap* GetMemoryHeap() { return pHeap; }
private:
    MemoryHeap*     pHeap;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
};
class BitSet
{
public:
    BitSet(MemoryHeap* heap) :
        Size(32),
        Local(0),
        pData(&Local),
        pHeap(heap)
    {}
    ~BitSet()
    {
        if (pData != &Local)
            pHeap->Free(pData);
    }
    void Set(unsigned bit)
    {
        if (bit >= Size)
            resize(bit+1);
        pData[bit >> 5] |= 1 << (bit & 31);
    }
    UInt32 operator [] (unsigned bit) const
    {
        return (bit < Size) ? (pData[bit >> 5] & (1 << (bit & 31))) : 0;
    }
private:
    void resize(unsigned newSize)
    {
        unsigned oldWords = (Size    + 31) >> 5;
        unsigned newWords = (newSize + 31) >> 5;
        if (newWords < oldWords*2)
            newWords = oldWords*2;
        if (newWords > oldWords)
        {
            if (pData == &Local)
            {
                pData = (UInt32*)pHeap->Alloc(newWords * sizeof(UInt32));
                *pData = Local;
            }
            else
            {
                pData = (UInt32*)pHeap->Realloc(pData, newWords * sizeof(UInt32));
            }
            memset(pData + oldWords, 0, (newWords - oldWords) * sizeof(UInt32));
            Size = newWords * 32;
        }
    }
    unsigned    Size;
    UInt32      Local;
    UInt32*     pData;
    MemoryHeap* pHeap;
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
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline bool IsNormal() const   { return (x2 >= x1) && (y2 >= y1); }
    inline Rect<T>& ExpandToPoint(T x, T y);
};
template <class T>
inline Rect<T>& Rect<T>::ExpandToPoint(T x, T y)
{
    x1 = Alg::Min<T>(x1, x);
    this->y1 = Alg::Min<T>(this->y1, y);
    x2 = Alg::Max<T>(x2, x);
    y2 = Alg::Max<T>(y2, y);
    return *this;
}
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
     T       GetScale() const;
     T       GetXScale() const;
     T       GetYScale() const;
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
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
    ShapePosInfo() : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0),
        FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
    ShapePosInfo(unsigned pos) ;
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
enum StrokeStyleFlags
{
    StrokeFlag_StrokeHinting  = 0x0001,
    StrokeScaling_Normal      = 0x0000,
    StrokeScaling_Horizontal  = 0x0002,
    StrokeScaling_Vertical    = 0x0004,
    StrokeScaling_None        = 0x0006,
    StrokeScaling_Mask        = 0x0006,
    StrokeFlag_ComplexFill    = 0x0008,
    StrokeJoin_Round          = 0x0000,
    StrokeJoin_Bevel          = 0x0010,
    StrokeJoin_Miter          = 0x0020,
    StrokeJoin_Mask           = 0x0030,
    StrokeCap_Round           = 0x0000,
    StrokeCap_None            = 0x0040,
    StrokeCap_Square          = 0x0080,
    StrokeCap_Mask            = 0x00C0,
    StrokeEndCap_Round        = 0x0000,
    StrokeEndCap_None         = 0x0100,
    StrokeEndCap_Square       = 0x0200,
    StrokeEndCap_Mask         = 0x0300
};
struct FillStyleType
{
};
struct StrokeStyleType
{
    float               Width;
    unsigned            Flags;
    float               Miter;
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
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline void PointOnQuadCurve(CoordType x1, CoordType y1,
                             CoordType x2, CoordType y2,
                             CoordType x3, CoordType y3,
                             CoordType t,
                             CoordType* x, CoordType* y);
inline void PointOnCubicCurve(CoordType x1, CoordType y1,
                              CoordType x2, CoordType y2,
                              CoordType x3, CoordType y3,
                              CoordType x4, CoordType y4,
                              CoordType t,
                              CoordType* x, CoordType* y);
inline CoordType QuadCurveExtremum(CoordType x1, CoordType x2, CoordType x3);
inline void CubicCurveExtremum(CoordType x1, CoordType x2, CoordType x3, CoordType x4, CoordType* t1, CoordType* t2);
enum SegmentType
{
    Seg_MoveTo  = 0,
    Seg_LineTo  = 1,
    Seg_QuadTo  = 2,
    Seg_CubicTo = 3,
    Seg_EndPath = 4
};
}}}
namespace Scaleform { namespace Render {
struct StrokeGenerator;
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class RenderQueueItem
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
struct TessMesh
{
};
struct TessVertex
{
};
struct VertexBasic
{
    float x,y;
};
class TessBase
{
};
class VertexPath : public TessBase
{
public:
    typedef VertexBasic VertexType;
    virtual void        Clear();
    UPInt             GetNumVertices()        const ;
    const VertexType& GetVertex(unsigned idx) const ;
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    virtual RectF   GetCorrectBounds(const Matrix2F& m, float morphRatio,
                                     StrokeGenerator* gen, const ToleranceParams* tol) const;
private:
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};
class Stroker : public StrokerTypes, public TessBase
{
public:
    void    SetToleranceParam(const ToleranceParams& param);
    void    SetWidth(CoordType v)           ;
    void    SetLineJoin(LineJoinType v)     ;
    void    SetStartLineCap(LineCapType v)  ;
    void    SetEndLineCap(LineCapType v)    ;
    void    SetMiterLimit(CoordType v)      ;
    virtual void        Clear();
    virtual void        AddVertex(CoordType x, CoordType y);
    void                GenerateStroke(TessBase* tess);
};
class StrokeSorter : public TessBase
{
    struct PathType
    {
    };
public:
    struct VertexType
    {
        CoordType x, y;
        UInt8     segType;
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    unsigned GetPathCount() const;
    unsigned GetVertexCount(unsigned pathIdx) const;
    const VertexType& GetVertex(unsigned pathIdx, unsigned verIdx) const;
};
}}
namespace Scaleform { namespace Render {
struct StrokeGenerator
{
    LinearHeap      Heap1;
    Stroker         mStroker;
    StrokeSorter    mStrokeSorter;
    VertexPath      mPath;
};
}}
namespace Scaleform { namespace Render {
void TessellateQuadCurve(TessBase* con, const ToleranceParams& param,
                         CoordType x2, CoordType y2,
                         CoordType x3, CoordType y3);
void TessellateCubicCurve(TessBase* con, const ToleranceParams& param,
                          CoordType x2, CoordType y2,
                          CoordType x3, CoordType y3,
                          CoordType x4, CoordType y4);
}}
namespace Scaleform { namespace Render {
template<class Transformer>
ShapePathType AddStrokeToSorter(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                const Transformer& trans, StrokeGenerator* gen);
}}
namespace Scaleform { namespace Render {
enum BoundEdges
{
    Bound_OuterEdges,
    Bound_FillEdges,
    Bound_AllEdges
};
template<class Transformer>
void ExpandBoundsToFill(const ShapeDataInterface& shape, const Transformer& trans, RectF* bounds,
                        BoundEdges edgesToCheck=Bound_OuterEdges);
template<class Transformer>
RectF ComputeBoundsFillAndStrokesSimplified(const ShapeDataInterface& shape, const Transformer& trans,
                                            BoundEdges edgesToCheck=Bound_OuterEdges);
template<class Transformer>
RectF ComputeBoundsRoundStrokeSorter(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                     const Transformer& trans, float scaledWidth, StrokeGenerator* gen)
{
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);
    unsigned i, j;
    for (i = 0; i < gen->mStrokeSorter.GetPathCount(); ++i)
    {
        unsigned n = gen->mStrokeSorter.GetVertexCount(i);
        float lastX = 0;
        float lastY = 0;
        for (j = 0; j < n; )
        {
            const StrokeSorter::VertexType& v1 = gen->mStrokeSorter.GetVertex(i, j++);
            if (v1.segType == Math2D::Seg_MoveTo || v1.segType == Math2D::Seg_LineTo)
            {
                bounds.ExpandToPoint(lastX = v1.x, lastY = v1.y);
            }
            else
            if (v1.segType == Math2D::Seg_QuadTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                float x, y, t;
                t = Math2D::QuadCurveExtremum(lastX, v1.x, v2.x);
                if (t > 0 && t < 1)
                {
                    Math2D::PointOnQuadCurve(lastX, lastY, v1.x, v1.y, v2.x, v2.y, t, &x, &y);
                    bounds.ExpandToPoint(x, y);
                }
                t = Math2D::QuadCurveExtremum(lastY, v1.y, v2.y);
                if (t > 0 && t < 1)
                {
                    Math2D::PointOnQuadCurve(lastX, lastY, v1.x, v1.y, v2.x, v2.y, t, &x, &y);
                    bounds.ExpandToPoint(x, y);
                }
                bounds.ExpandToPoint(v2.x, v2.y);
                lastX = v2.x;
                lastY = v2.y;
            }
            else
            if (v1.segType == Math2D::Seg_CubicTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                const StrokeSorter::VertexType& v3 = gen->mStrokeSorter.GetVertex(i, j++);
                float x, y, t1, t2;
                Math2D::CubicCurveExtremum(lastX, v1.x, v2.x, v3.x, &t1, &t2);
                if (t1 > 0 && t1 < 1)
                {
                    Math2D::PointOnCubicCurve(lastX, lastY, v1.x, v1.y, v2.x, v2.y, v3.x, v3.y, t1, &x, &y);
                    bounds.ExpandToPoint(x, y);
                }
                if (t2 > 0 && t2 < 1)
                {
                    Math2D::PointOnCubicCurve(lastX, lastY, v1.x, v1.y, v2.x, v2.y, v3.x, v3.y, t2, &x, &y);
                    bounds.ExpandToPoint(x, y);
                }
                Math2D::CubicCurveExtremum(lastY, v1.y, v2.y, v3.y, &t1, &t2);
                if (t1 > 0 && t1 < 1)
                {
                    Math2D::PointOnCubicCurve(lastX, lastY, v1.x, v1.y, v2.x, v2.y, v3.x, v3.y, t1, &x, &y);
                    bounds.ExpandToPoint(x, y);
                }
                if (t2 > 0 && t2 < 1)
                {
                    Math2D::PointOnCubicCurve(lastX, lastY, v1.x, v1.y, v2.x, v2.y, v3.x, v3.y, t2, &x, &y);
                    bounds.ExpandToPoint(x, y);
                }
                bounds.ExpandToPoint(v3.x, v3.y);
                lastX = v3.x;
                lastY = v3.y;
            }
        }
    }
    if (bounds.IsNormal())
    {
        scaledWidth /= 2;
        bounds.x1 -= scaledWidth;
        bounds.y1 -= scaledWidth;
        bounds.x2 += scaledWidth;
        bounds.y2 += scaledWidth;
    }
    return bounds;
}
template<class Transformer>
RectF ComputeBoundsSingleStroke(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                const Transformer& trans, StrokeGenerator* gen, const ToleranceParams& tol)
{
    StrokeStyleType strokeStyle;
    shape.GetStrokeStyle(strokeStyleIdx, &strokeStyle);
    float widthScale = 1.0f;
    switch(strokeStyle.Flags & StrokeScaling_Mask)
    {
    case StrokeScaling_Normal:      widthScale = trans.GetScale();  break;
    case StrokeScaling_Horizontal:  widthScale = trans.GetXScale(); break;
    case StrokeScaling_Vertical:    widthScale = trans.GetYScale(); break;
    case StrokeScaling_None:                                        break;
    }
    float scaledWidth = strokeStyle.Width * widthScale;
    if ((strokeStyle.Flags & StrokeJoin_Mask) == StrokeJoin_Round &&
        (strokeStyle.Flags & StrokeCap_Mask)  == StrokeCap_Round)
    {
        return ComputeBoundsRoundStrokeSorter(shape, pos, strokeStyleIdx, trans, scaledWidth, gen);
    }
    StrokerTypes::LineJoinType join     = StrokerTypes::RoundJoin;
    StrokerTypes::LineCapType  startCap = StrokerTypes::RoundCap;
    StrokerTypes::LineCapType  endCap   = StrokerTypes::RoundCap;
    switch(strokeStyle.Flags & StrokeJoin_Mask)
    {
    case StrokeJoin_Round: break;
    case StrokeJoin_Bevel: join = StrokerTypes::BevelJoin; break;
    case StrokeJoin_Miter: join = StrokerTypes::MiterJoin; break;
    }
    switch(strokeStyle.Flags & StrokeCap_Mask)
    {
    case StrokeCap_Round:  break;
    case StrokeCap_None:   startCap = StrokerTypes::ButtCap;   break;
    case StrokeCap_Square: startCap = StrokerTypes::SquareCap; break;
    }
    switch(strokeStyle.Flags & StrokeEndCap_Mask)
    {
    case StrokeEndCap_Round:  break;
    case StrokeEndCap_None:   endCap = StrokerTypes::ButtCap;   break;
    case StrokeEndCap_Square: endCap = StrokerTypes::SquareCap; break;
    }
    gen->mStroker.SetWidth(scaledWidth);
    gen->mStroker.SetLineJoin(join);
    gen->mStroker.SetStartLineCap(startCap);
    gen->mStroker.SetEndLineCap(endCap);
    gen->mStroker.SetMiterLimit(strokeStyle.Miter);
    gen->mStroker.SetToleranceParam(tol);
    AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    unsigned i, j;
    gen->mStroker.Clear();
    for (i = 0; i < gen->mStrokeSorter.GetPathCount(); ++i)
    {
        gen->mPath.Clear();
        unsigned n = gen->mStrokeSorter.GetVertexCount(i);
        for (j = 0; j < n; )
        {
            const StrokeSorter::VertexType& v1 = gen->mStrokeSorter.GetVertex(i, j++);
            if (v1.segType == Math2D::Seg_MoveTo || v1.segType == Math2D::Seg_LineTo)
            {
                gen->mStroker.AddVertex(v1.x, v1.y);
            }
            else
            if (v1.segType == Math2D::Seg_QuadTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                TessellateQuadCurve(&gen->mStroker, tol, v1.x, v1.y, v2.x, v2.y);
            }
            else
            if (v1.segType == Math2D::Seg_CubicTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                const StrokeSorter::VertexType& v3 = gen->mStrokeSorter.GetVertex(i, j++);
                TessellateCubicCurve(&gen->mStroker, tol, v1.x, v1.y, v2.x, v2.y, v3.x, v3.y);
            }
        }
        gen->mStroker.GenerateStroke(&gen->mPath);
        for (j = 0; j < gen->mPath.GetNumVertices(); ++j)
        {
            const VertexPath::VertexType& v = gen->mPath.GetVertex(j);
            bounds.ExpandToPoint(v.x, v.y);
        }
    }
    return bounds;
}
template<class Transformer>
void ExpandBoundsToLayerStrokes(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                const Transformer& trans, StrokeGenerator* gen,
                                const ToleranceParams& tol, RectF* bounds)
{
    BitSet strokeStyles(gen->Heap1.GetMemoryHeap());
    ShapePathType pathType;
    ShapePosInfo prevPos;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    for(;;)
    {
        prevPos = *pos;
        pathType = shape.ReadPathInfo(pos, coord, styles);
        if (pathType == Shape_EndShape)
        {
            *pos = prevPos;
            break;
        }
        if (pathType == Shape_NewLayer && !first)
        {
            *pos = prevPos;
            break;
        }
        if (styles[2] && strokeStyles[styles[2]] == 0)
        {
            RectF b2 = ComputeBoundsSingleStroke(shape, &prevPos, styles[2], trans, gen, tol);
            if (b2.IsNormal())
            {
                bounds->ExpandToPoint(b2.x1, b2.y1);
                bounds->ExpandToPoint(b2.x2, b2.y2);
            }
            strokeStyles.Set(styles[2]);
        }
        shape.SkipPathData(pos);
        first = false;
    }
}
template<class Transformer>
void ExpandBoundsToStrokes(const ShapeDataInterface& shape, const Transformer& trans,
                           StrokeGenerator* gen, const ToleranceParams& tol, RectF* bounds)
{
    ShapePathType pathType;
    ShapePosInfo pos(shape.GetStartingPos());
    ShapePosInfo prevPos;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    for(;;)
    {
        prevPos = pos;
        pathType = shape.ReadPathInfo(&pos, coord, styles);
        if (pathType == Shape_EndShape)
            break;
        pos = prevPos;
        ExpandBoundsToLayerStrokes(shape, &pos,trans, gen, tol, bounds);
        first = false;
    }
}
template<class Transformer>
RectF ComputeBoundsFillAndStrokes(const ShapeDataInterface& shape, const Transformer& trans,
                                  StrokeGenerator* gen, const ToleranceParams& tol,
                                  BoundEdges edgesToCheck=Bound_OuterEdges)
{
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    ExpandBoundsToFill(shape, trans, &bounds, edgesToCheck);
    if (shape.GetStrokeStyleCount())
    {
        shape.Rewind();
        ExpandBoundsToStrokes(shape, trans, gen, tol, &bounds);
    }
    return bounds;
}
}}
namespace Scaleform { namespace Render {
class MorphInterpolator : public ShapeDataInterface
{
public:
    MorphInterpolator(ShapeDataInterface* shape, MorphShapeData* morph, float ratio,
                      const ShapePosInfo& pos2);
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned idx, FillStyleType* f1) const;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* s1) const;
    virtual unsigned GetStartingPos() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos1, float* coord1, unsigned* styles1) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos1, float* coord1) const;
};
template void ExpandBoundsToLayerStrokes<Matrix2F>(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                   const Matrix2F& trans, StrokeGenerator* gen,
                                                   const ToleranceParams& tol, RectF* bounds);
}}
}   // namespace ns_Scaleform_Render_ExpandBoundsToLayerStrokes

// @f4 0x1421d3fb0  Scaleform/render/Render_HitTest.h:405
namespace ns_Scaleform_Render_HitTestLayerStrokes_Scaleform_Render_TransformerBase {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421d3fb0
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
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
class RefCountNTSImpl : public RefCountNTSImplCore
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
template<class C>
class Ptr
{
public:
    inline C* operator -> ()  const        ;
    inline operator C* () const            ;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
class LinearHeap
{
public:
    MemoryHeap* GetMemoryHeap() { return pHeap; }
private:
    MemoryHeap*     pHeap;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
};
class BitSet
{
public:
    BitSet(MemoryHeap* heap) :
        Size(32),
        Local(0),
        pData(&Local),
        pHeap(heap)
    {}
    ~BitSet()
    {
        if (pData != &Local)
            pHeap->Free(pData);
    }
    void Set(unsigned bit)
    {
        if (bit >= Size)
            resize(bit+1);
        pData[bit >> 5] |= 1 << (bit & 31);
    }
    UInt32 operator [] (unsigned bit) const
    {
        return (bit < Size) ? (pData[bit >> 5] & (1 << (bit & 31))) : 0;
    }
private:
    void resize(unsigned newSize)
    {
        unsigned oldWords = (Size    + 31) >> 5;
        unsigned newWords = (newSize + 31) >> 5;
        if (newWords < oldWords*2)
            newWords = oldWords*2;
        if (newWords > oldWords)
        {
            if (pData == &Local)
            {
                pData = (UInt32*)pHeap->Alloc(newWords * sizeof(UInt32));
                *pData = Local;
            }
            else
            {
                pData = (UInt32*)pHeap->Realloc(pData, newWords * sizeof(UInt32));
            }
            memset(pData + oldWords, 0, (newWords - oldWords) * sizeof(UInt32));
            Size = newWords * 32;
        }
    }
    unsigned    Size;
    UInt32      Local;
    UInt32*     pData;
    MemoryHeap* pHeap;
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
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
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
    ShapePosInfo() : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0),
        FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
    ShapePosInfo(unsigned pos) ;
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
enum StrokeStyleFlags
{
    StrokeFlag_StrokeHinting  = 0x0001,
    StrokeScaling_Normal      = 0x0000,
    StrokeScaling_Horizontal  = 0x0002,
    StrokeScaling_Vertical    = 0x0004,
    StrokeScaling_None        = 0x0006,
    StrokeScaling_Mask        = 0x0006,
    StrokeFlag_ComplexFill    = 0x0008,
    StrokeJoin_Round          = 0x0000,
    StrokeJoin_Bevel          = 0x0010,
    StrokeJoin_Miter          = 0x0020,
    StrokeJoin_Mask           = 0x0030,
    StrokeCap_Round           = 0x0000,
    StrokeCap_None            = 0x0040,
    StrokeCap_Square          = 0x0080,
    StrokeCap_Mask            = 0x00C0,
    StrokeEndCap_Round        = 0x0000,
    StrokeEndCap_None         = 0x0100,
    StrokeEndCap_Square       = 0x0200,
    StrokeEndCap_Mask         = 0x0300
};
struct FillStyleType
{
};
struct StrokeStyleType
{
    float               Width;
    unsigned            Flags;
    float               Miter;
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
struct Scale9GridData;
struct Scale9GridInfo : public RefCountBase<Scale9GridInfo, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
}}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
enum SegmentType
{
    Seg_MoveTo  = 0,
    Seg_LineTo  = 1,
    Seg_QuadTo  = 2,
    Seg_CubicTo = 3,
    Seg_EndPath = 4
};
}}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
struct StrokeGenerator;
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class RenderQueueItem
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
class VertexPath : public TessBase
{
public:
    virtual void        Clear();
};
class TransformerBase
{
public:
    virtual float GetScale() const = 0;
    virtual float GetXScale() const = 0;
    virtual float GetYScale() const = 0;
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
template<class TransformerType>
class TransformerWrapper : public TransformerBase
{
public:
    TransformerWrapper() ;
    TransformerWrapper(const TransformerType* tr) ;
    virtual void Transform(float* x, float* y) const ;
    virtual float GetScale() const ;
    virtual float GetXScale() const ;
    virtual float GetYScale() const ;
};
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    bool            HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                 StrokeGenerator* gen, const ToleranceParams* tol, Scale9GridInfo* s9g) const;
private:
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};
class Stroker : public StrokerTypes, public TessBase
{
public:
    void    SetToleranceParam(const ToleranceParams& param);
    void    SetWidth(CoordType v)           ;
    void    SetLineJoin(LineJoinType v)     ;
    void    SetStartLineCap(LineCapType v)  ;
    void    SetEndLineCap(LineCapType v)    ;
    void    SetMiterLimit(CoordType v)      ;
    virtual void        Clear();
    virtual void        AddVertex(CoordType x, CoordType y);
    void                GenerateStroke(TessBase* tess);
};
class StrokeSorter : public TessBase
{
    struct PathType
    {
    };
public:
    struct VertexType
    {
        CoordType x, y;
        UInt8     segType;
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    unsigned GetPathCount() const;
    unsigned GetVertexCount(unsigned pathIdx) const;
    const VertexType& GetVertex(unsigned pathIdx, unsigned verIdx) const;
};
}}
namespace Scaleform { namespace Render {
struct StrokeGenerator
{
    LinearHeap      Heap1;
    Stroker         mStroker;
    StrokeSorter    mStrokeSorter;
    VertexPath      mPath;
};
}}
namespace Scaleform { namespace Render {
void TessellateQuadCurve(TessBase* con, const ToleranceParams& param,
                         CoordType x2, CoordType y2,
                         CoordType x3, CoordType y3);
void TessellateCubicCurve(TessBase* con, const ToleranceParams& param,
                          CoordType x2, CoordType y2,
                          CoordType x3, CoordType y3,
                          CoordType x4, CoordType y4);
}}
namespace Scaleform { namespace Render {
template<class Transformer>
bool HitTestFill(const ShapeDataInterface& shape, const Transformer& trans, float x, float y);
template<class Transformer>
ShapePathType AddStrokeToSorter(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                const Transformer& trans, StrokeGenerator* gen);
bool HitTestGeneralStroke(const VertexPath& path, float x, float y);
template<class Transformer>
bool HitTestRoundJoinStroke(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                            const Transformer& trans, float scaledWidth, float x, float y,
                            StrokeGenerator* gen, const ToleranceParams& tol);
template<class Transformer>
bool HitTestSingleStroke(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                         const Transformer& trans, float x, float y,
                         StrokeGenerator* gen, const ToleranceParams& tol)
{
    StrokeStyleType strokeStyle;
    shape.GetStrokeStyle(strokeStyleIdx, &strokeStyle);
    float widthScale = 1.0f;
    switch(strokeStyle.Flags & StrokeScaling_Mask)
    {
    case StrokeScaling_Normal:      widthScale = trans.GetScale();  break;
    case StrokeScaling_Horizontal:  widthScale = trans.GetXScale(); break;
    case StrokeScaling_Vertical:    widthScale = trans.GetYScale(); break;
    case StrokeScaling_None:                                        break;
    }
    float scaledWidth = strokeStyle.Width * widthScale;
    if ((strokeStyle.Flags & StrokeJoin_Mask) == StrokeJoin_Round &&
        (strokeStyle.Flags & StrokeCap_Mask)  == StrokeCap_Round)
    {
        return HitTestRoundJoinStroke(shape, pos, strokeStyleIdx, trans, scaledWidth, x, y, gen, tol);
    }
    StrokerTypes::LineJoinType join     = StrokerTypes::RoundJoin;
    StrokerTypes::LineCapType  startCap = StrokerTypes::RoundCap;
    StrokerTypes::LineCapType  endCap   = StrokerTypes::RoundCap;
    switch(strokeStyle.Flags & StrokeJoin_Mask)
    {
    case StrokeJoin_Round: break;
    case StrokeJoin_Bevel: join = StrokerTypes::BevelJoin; break;
    case StrokeJoin_Miter: join = StrokerTypes::MiterJoin; break;
    }
    switch(strokeStyle.Flags & StrokeCap_Mask)
    {
    case StrokeCap_Round:  break;
    case StrokeCap_None:   startCap = StrokerTypes::ButtCap;   break;
    case StrokeCap_Square: startCap = StrokerTypes::SquareCap; break;
    }
    switch(strokeStyle.Flags & StrokeEndCap_Mask)
    {
    case StrokeEndCap_Round:  break;
    case StrokeEndCap_None:   endCap = StrokerTypes::ButtCap;   break;
    case StrokeEndCap_Square: endCap = StrokerTypes::SquareCap; break;
    }
    gen->mStroker.SetWidth(scaledWidth);
    gen->mStroker.SetLineJoin(join);
    gen->mStroker.SetStartLineCap(startCap);
    gen->mStroker.SetEndLineCap(endCap);
    gen->mStroker.SetMiterLimit(strokeStyle.Miter);
    gen->mStroker.SetToleranceParam(tol);
    AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);
    unsigned i, j;
    gen->mStroker.Clear();
    for (i = 0; i < gen->mStrokeSorter.GetPathCount(); ++i)
    {
        gen->mPath.Clear();
        unsigned n = gen->mStrokeSorter.GetVertexCount(i);
        for (j = 0; j < n; )
        {
            const StrokeSorter::VertexType& v1 = gen->mStrokeSorter.GetVertex(i, j++);
            if (v1.segType == Math2D::Seg_MoveTo || v1.segType == Math2D::Seg_LineTo)
            {
                gen->mStroker.AddVertex(v1.x, v1.y);
            }
            else
            if (v1.segType == Math2D::Seg_QuadTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                TessellateQuadCurve(&gen->mStroker, tol, v1.x, v1.y, v2.x, v2.y);
            }
            else
            if (v1.segType == Math2D::Seg_CubicTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                const StrokeSorter::VertexType& v3 = gen->mStrokeSorter.GetVertex(i, j++);
                TessellateCubicCurve(&gen->mStroker, tol, v1.x, v1.y, v2.x, v2.y, v3.x, v3.y);
            }
        }
        gen->mStroker.GenerateStroke(&gen->mPath);
        if (HitTestGeneralStroke(gen->mPath, x, y))
            return true;
    }
    return false;
}
template<class Transformer>
bool HitTestLayerStrokes(const ShapeDataInterface& shape, ShapePosInfo* pos,
                         const Transformer& trans, float x, float y,
                         StrokeGenerator* gen, const ToleranceParams& tol)
{
    BitSet strokeStyles(gen->Heap1.GetMemoryHeap());
    ShapePathType pathType;
    ShapePosInfo prevPos;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    for(;;)
    {
        prevPos = *pos;
        pathType = shape.ReadPathInfo(pos, coord, styles);
        if (pathType == Shape_EndShape)
        {
            *pos = prevPos;
            break;
        }
        if (pathType == Shape_NewLayer && !first)
        {
            *pos = prevPos;
            break;
        }
        if (styles[2] && strokeStyles[styles[2]] == 0)
        {
            if (HitTestSingleStroke(shape, &prevPos, styles[2], trans, x, y, gen, tol))
                return true;
            strokeStyles.Set(styles[2]);
        }
        shape.SkipPathData(pos);
        first = false;
    }
    return false;
}
template<class Transformer>
bool HitTestShapeStrokes(const ShapeDataInterface& shape,
                         const Transformer& trans, float x, float y,
                         StrokeGenerator* gen, const ToleranceParams& tol)
{
    ShapePathType pathType;
    ShapePosInfo pos(shape.GetStartingPos());
    ShapePosInfo prevPos;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    for(;;)
    {
        prevPos = pos;
        pathType = shape.ReadPathInfo(&pos, coord, styles);
        if (pathType == Shape_EndShape)
            break;
        pos = prevPos;
        if (HitTestLayerStrokes(shape, &pos, trans, x, y, gen, tol))
            return true;
        first = false;
    }
    return false;
}
template<class Transformer>
bool HitTestFillAndStrokes(const ShapeDataInterface& shape,
                           const Transformer& trans, float x, float y,
                           StrokeGenerator* gen, const ToleranceParams& tol)
{
    if (HitTestFill(shape, trans, x, y))
    {
        return true;
    }
    if (shape.GetStrokeStyleCount())
    {
        shape.Rewind();
        return HitTestShapeStrokes(shape, trans, x, y, gen, tol);
    }
    return false;
}
}}
namespace Scaleform { namespace Render {
class MorphInterpolator : public ShapeDataInterface
{
public:
    MorphInterpolator(ShapeDataInterface* shape, MorphShapeData* morph, float ratio,
                      const ShapePosInfo& pos2);
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned idx, FillStyleType* f1) const;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* s1) const;
    virtual unsigned GetStartingPos() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos1, float* coord1, unsigned* styles1) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos1, float* coord1) const;
};
template bool HitTestLayerStrokes<TransformerBase>(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                    const TransformerBase& trans, float x, float y,
                                                    StrokeGenerator* gen, const ToleranceParams& tol);
}}
}   // namespace ns_Scaleform_Render_HitTestLayerStrokes_Scaleform_Render_TransformerBase

// @f4 0x1421d6fb0  Scaleform/render/Render_ShapeMeshProvider.cpp:1827
namespace ns_Scaleform_Render_ShapeMeshProvider_GetCorrectBounds {
namespace Scaleform {

// RefCountImplCore's destructor has no binding in the shared symbol map.
class Scaleform_RefCountImplCore_dtor_ {
public:
    virtual ~Scaleform_RefCountImplCore_dtor_();

private:
    int RefCount;
};

class RefCountVImpl : public Scaleform_RefCountImplCore_dtor_ {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

private:
    T* pObject;
};

namespace Render {

template <class T>
class Matrix2x4;

template <class T>
class Rect {
public:
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

    T x1, y1, x2, y2;
};

struct FillStyleType;
struct StrokeStyleType;
struct StrokeGenerator;
struct ToleranceParams;

struct ShapePosInfo {
    explicit ShapePosInfo(unsigned position)
        : Pos(position), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
          NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
    {}

    unsigned Pos;
    int StartX, StartY, LastX, LastY;
    unsigned FillBase, StrokeBase, NumFillBits, NumStrokeBits, Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

enum ShapePathType { ShapeEnd, ShapeNewPath, ShapeNewLayer };
enum PathEdgeType { EdgeEnd, EdgeLine, EdgeQuad, EdgeCubic };

class ShapeDataInterface : public RefCountVImpl {
public:
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned, FillStyleType*) const;
    virtual void GetStrokeStyle(unsigned, StrokeStyleType*) const;
    virtual unsigned GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo*, float*, unsigned*) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo*, float*) const;
    virtual void SkipPathData(ShapePosInfo*) const;
};

struct MorphShapeData : public RefCountVImpl {};

class MorphInterpolator : public ShapeDataInterface {
public:
    MorphInterpolator(ShapeDataInterface*, MorphShapeData*, float, const ShapePosInfo&);

private:
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
    float MorphRatio;
    mutable ShapePosInfo Pos;
    ShapePosInfo StartPos;
};

template <class Transformer>
void ExpandBoundsToPath(const ShapeDataInterface&, const Transformer&, ShapePosInfo*, float*, Rect<float>*);

template <class Transformer>
void ExpandBoundsToStrokes(const ShapeDataInterface&, const Transformer&, StrokeGenerator*, const ToleranceParams&,
                          Rect<float>*);

template <class Transformer>
void ExpandBoundsToStrokesSimplified(const ShapeDataInterface&, const Transformer&, Rect<float>*);

class ShapeMeshProvider {
public:
    virtual Rect<float> GetCorrectBounds(const Matrix2x4<float>&, float, StrokeGenerator*, const ToleranceParams*) const;

private:
    unsigned char ProviderState[0x40];
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
};

enum BoundEdges { BoundOuterEdges, BoundFillEdges, BoundAllEdges };

template <class Transformer>
inline void ExpandBoundsToFill(const ShapeDataInterface& shape, const Transformer& transform, Rect<float>* bounds,
                               BoundEdges edges)
{
    ShapePosInfo position(shape.GetStartingPos());
    float coordinates[6];
    unsigned styles[3];
    while (shape.ReadPathInfo(&position, coordinates, styles) != ShapeEnd) {
        bool includePath;
        switch (edges) {
        case BoundOuterEdges:
            includePath = (styles[0] == 0) != (styles[1] == 0);
            break;
        case BoundFillEdges:
            includePath = styles[0] != styles[1];
            break;
        case BoundAllEdges:
            includePath = true;
            break;
        default:
            includePath = false;
            break;
        }
        if (includePath)
            ExpandBoundsToPath(shape, transform, &position, coordinates, bounds);
        else
            shape.SkipPathData(&position);
    }
}

template <class Transformer>
inline Rect<float> ComputeBoundsFillAndStrokes(const ShapeDataInterface& shape, const Transformer& transform,
                                              StrokeGenerator* generator, const ToleranceParams& tolerance,
                                              BoundEdges edges)
{
    Rect<float> bounds(1e30f, 1e30f, -1e30f, -1e30f);
    ExpandBoundsToFill(shape, transform, &bounds, edges);
    if (shape.GetStrokeStyleCount()) {
        shape.Rewind();
        ExpandBoundsToStrokes(shape, transform, generator, tolerance, &bounds);
    }
    return bounds;
}

template <class Transformer>
inline Rect<float> ComputeBoundsFillAndStrokesSimplified(const ShapeDataInterface& shape, const Transformer& transform,
                                                        BoundEdges edges)
{
    Rect<float> bounds(1e30f, 1e30f, -1e30f, -1e30f);
    ExpandBoundsToFill(shape, transform, &bounds, edges);
    if (shape.GetStrokeStyleCount()) {
        shape.Rewind();
        ExpandBoundsToStrokesSimplified(shape, transform, &bounds);
    }
    return bounds;
}

// src: PC_PDB_2019 0x1421d6fb0
Rect<float> ShapeMeshProvider::GetCorrectBounds(const Matrix2x4<float>& m, float morphRatio,
                                               StrokeGenerator* gen, const ToleranceParams* tol) const
{
    MorphInterpolator shape(pShapeData, pMorphData, morphRatio, ShapePosInfo(pShapeData->GetStartingPos()));
    if (gen)
        return ComputeBoundsFillAndStrokes(shape, m, gen, *tol, BoundOuterEdges);
    return ComputeBoundsFillAndStrokesSimplified(shape, m, BoundOuterEdges);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetCorrectBounds

// @f4 0x1421dab10  Scaleform/render/Render_ShapeMeshProvider.cpp:529
namespace ns_Scaleform_Render_ShapeMeshProvider_acquireShapeData {
// src: PC_PDB_2019 0x1421dab10 (function name)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source, in our own words.
namespace Scaleform
{
    struct AllocInfo
    {
        AllocInfo(unsigned id, const char*, unsigned) : StatId(id) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class MemoryHeap: the allocation slots; the others are named by their vtable offset; overloaded slots are declared in the library's order)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
        virtual void* AllocAutoHeap(const void* addr, size_t size, const AllocInfo* info = 0) = 0;
        virtual void* AllocAutoHeap(const void* addr, size_t size, size_t align, const AllocInfo* info = 0) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class Memory: the global-heap entry points)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
        static void* AllocInHeap(MemoryHeap* pheap, size_t size) { return pheap->Alloc(size); }
        static void* AllocAutoHeap(const void* addr, size_t size) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(addr, size); }
        static void* AllocAutoHeap(const void* addr, size_t size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(addr, size, &info); }
        static void* Realloc(void* p, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: non-virtual AddRef and Release, kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class, no members)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: built from a pointer or copied, it takes the reference before it stores the pointer)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }
        Ptr(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr() { if (pObject) pObject->Release(); }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct ArrayDefaultPolicy: the capacity, the shrink rules the array code reads)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        size_t GetMinCapacity() const { return 0; }
        size_t GetGranularity() const { return 4; }
        bool NeverShrinking() const { return false; }
        size_t GetCapacity() const { return Capacity; }
        void SetCapacity(size_t capacity) { Capacity = capacity; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template AllocatorBaseLH: local-heap allocation, the statistics tag names the allocation class)
    template <int StatTag>
    class AllocatorBaseLH
    {
    public:
        enum { StatId = StatTag };

        static void* Alloc(const void* pheapAddr, size_t size, const char*, unsigned)
        {
            return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(StatId, 0, 0));
        }
        static void* Realloc(void* p, size_t newSize, const char*, unsigned) { return Memory::Realloc(p, newSize); }
        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template ConstructorPOD: plain-data elements need no construction)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void*) {}
        static void Construct(void* p, const T& source) { *(T*)p = source; }
        static void ConstructArray(void*, size_t) {}
        static void Destruct(T*) {}
        static void DestructArray(T*, size_t) {}
        static bool IsMovable() { return true; }
    };

    // src: PDB 1.10.155 (struct template AllocatorLH_POD)
    template <class T, int StatTag>
    struct AllocatorLH_POD : public AllocatorBaseLH<StatTag>, public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (struct template ArrayDataBase: Data, Size, Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef T ValueType;

        size_t GetCapacity() const { return Policy.GetCapacity(); }

        void Reserve(const void* pheapAddr, size_t newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;
            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    AllocT::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                size_t gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (AllocT::IsMovable())
                    {
                        Data = (T*)AllocT::Realloc(Data, sizeof(T) * newCapacity, __FILE__, __LINE__);
                    }
                    else
                    {
                        T* newData = (T*)AllocT::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
                        size_t i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            AllocT::Construct(&newData[i], Data[i]);
                            AllocT::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            AllocT::Destruct(&Data[i]);
                        AllocT::Free(Data);
                        Data = newData;
                    }
                }
                else
                {
                    Data = (T*)AllocT::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
                }
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;
            if (newSize < oldSize)
            {
                AllocT::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template ArrayData: Resize)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    // src: PDB 1.10.155 (class template ArrayBase: Data member; Clear resizes to nothing)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        typedef typename ArrayDataT::ValueType ValueType;

        size_t GetSize() const { return Data.Size; }
        void Clear() { Data.Resize(0); }
        void Resize(size_t newSize) { Data.Resize(newSize); }
        ValueType& operator[](size_t index) { return Data.Data[index]; }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template ArrayLH_POD: array of plain-data elements in the local heap)
    template <class T, int StatTag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, StatTag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template ArrayStaticBuffPOD: the first Static elements live in the object)
    template <class T, int StaticCount, int StatTag>
    class ArrayStaticBuffPOD
    {
    public:
        ArrayStaticBuffPOD(MemoryHeap* heap = 0) : pHeap(heap), Size(0), Reserved(StaticCount), Data(Static) {}
        ~ArrayStaticBuffPOD() { Clear(); }

        void Clear()
        {
            if (Data != Static)
                Memory::Free(Data);
            Data = Static;
            Size = 0;
        }

        void PushBack(const T& val)
        {
            if (Size < StaticCount)
            {
                Static[Size++] = val;
                return;
            }
            if (Size == StaticCount)
            {
                Reserved *= 2;
                Data = (T*)(pHeap ? Memory::AllocInHeap(pHeap, Reserved * sizeof(T)) : Memory::AllocAutoHeap(this, Reserved * sizeof(T)));
                memcpy(Data, Static, sizeof(Static));
            }
            else if (Size >= Reserved)
            {
                Reserved *= 2;
                Data = (T*)Memory::Realloc(Data, Reserved * sizeof(T));
            }
            Data[Size++] = val;
        }

        size_t GetSize() const { return Size; }
        void CutAt(size_t size)
        {
            if (size < Size)
                Size = size;
        }
        T& operator[](size_t i) { return Data[i]; }
        const T& operator[](size_t i) const { return Data[i]; }

    private:
        ArrayStaticBuffPOD(const ArrayStaticBuffPOD&);
        const ArrayStaticBuffPOD& operator=(const ArrayStaticBuffPOD&);

        MemoryHeap* pHeap;
        size_t Size;
        size_t Reserved;
        T Static[StaticCount];
        T* Data;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enums ShapePathType and PathEdgeType)
        enum ShapePathType
        {
            Shape_NewPath = 1,
            Shape_NewLayer = 2,
            Shape_EndShape = 0
        };

        enum PathEdgeType
        {
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_EndPath = 0,
            Edge_MaxCoord = 6
        };

        // src: PDB 1.10.155 (struct ShapePosInfo)
        struct ShapePosInfo
        {
            ShapePosInfo(unsigned pos)
                : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0),
                  NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned Pos;
            int StartX, StartY;
            int LastX, LastY;
            unsigned FillBase, StrokeBase;
            unsigned NumFillBits, NumStrokeBits;
            unsigned Fill0, Fill1, Stroke;
            float Sfactor;
            bool Initialized;
        };

        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (class ShapeDataInterface: the abstract shape reader, slots by the PDB's order)
        class ShapeDataInterface : public RefCountBase<ShapeDataInterface, 71>
        {
        public:
            virtual bool IsEmpty() const;
            virtual unsigned GetFillStyleCount() const = 0;
            virtual unsigned GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
            virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
            virtual unsigned GetStartingPos() const = 0;
            virtual void Rewind() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coords, unsigned* styles) const = 0;
            virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coords) const = 0;
            virtual void SkipPathData(ShapePosInfo* pos) const;

            unsigned CountPathEdges(ShapePosInfo* pos) const
            {
                PathEdgeType edgeType;
                float coords[Edge_MaxCoord];
                unsigned edgeCount = 0;
                while ((edgeType = ReadEdge(pos, coords)) != Edge_EndPath)
                    ++edgeCount;
                return edgeCount;
            }
        };

        // src: PDB 1.10.155 (class template ShapeDataFloatTempl: the base, then the members this function never reads)
        template <class ContT>
        class ShapeDataFloatTempl : public ShapeDataInterface
        {
        public:
            virtual unsigned GetFillStyleCount() const;
            virtual unsigned GetStrokeStyleCount() const;
            virtual void GetFillStyle(unsigned idx, FillStyleType* p) const;
            virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const;
            virtual unsigned GetStartingPos() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coords, unsigned* styles) const;
            virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coords) const;

            unsigned char unknown010[0x58];
        };

        typedef ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> ShapeByteArray;

        // src: PDB 1.10.155 (struct MorphShapeData: the two containers, then the two shape readers)
        struct MorphShapeData : public RefCountBase<MorphShapeData, 71>
        {
            Ptr<ShapeDataInterface> pMorphTo;
            ShapeByteArray Container1;
            ShapeByteArray Container2;
            ShapeDataFloatTempl<ShapeByteArray> ShapeData1;
            ShapeDataFloatTempl<ShapeByteArray> ShapeData2;
        };

        // src: PDB 1.10.155 (class template Rect: the library gives the float form 16-byte alignment)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect() {}
            Rect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

            void SetRect(T l, T t, T r, T b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }
            const Rect& operator=(const Rect& rc)
            {
                SetRect(rc.x1, rc.y1, rc.x2, rc.y2);
                return *this;
            }
        };

        // src: PDB 1.10.155 (class template Matrix2x4: the float form is 16-byte aligned; the default constructor builds the identity)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                this->M[0][0] = 1; this->M[0][1] = 0; this->M[0][2] = 0; this->M[0][3] = 0;
                this->M[1][0] = 0; this->M[1][1] = 1; this->M[1][2] = 0; this->M[1][3] = 0;
            }
        };

        typedef Matrix2x4<float> Matrix2F;
        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (class MeshKeySetHandle: the manager pointer and the key set, 0x10 bytes; the other types are only named)
        class MeshKeyManager;
        class MeshKeySet;
        class MeshBase;
        class VertexOutput;

        class MeshKeySetHandle
        {
        public:
            MeshKeyManager* volatile pManager;
            MeshKeySet* volatile pKeySet;
        };

        // src: PDB 1.10.155 (class MeshProvider: the slots up to GetBounds are named; the rest are named by their vtable offset)
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
            virtual void AddRef();
            virtual void Release();
            virtual bool GetData(MeshBase* pmesh, VertexOutput* pout, unsigned flags) = 0;
            virtual void OnEvict(MeshBase* pmesh);
            virtual RectF GetIdentityBounds() const;
            virtual RectF GetBounds(const Matrix2F& m) const;
        };

        // src: PDB 1.10.155 (class MeshProvider_RCImpl: the counted base first, the provider interface at +0x10)
        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class MeshProvider_KeySupport : public MeshProvider_RCImpl
        {
        public:
            MeshKeySetHandle hKeySet;
        };

        // src: PDB 1.10.155 (class ShapeMeshProvider)
        class ShapeMeshProvider : public MeshProvider_KeySupport
        {
        public:
            enum I9gType
            {
                I9gNone,
                I9gNormalSlice,
                I9gMergedSlice
            };

            struct DrawLayerType
            {
                unsigned StartPos;
                unsigned StartFill;
                unsigned FillCount;
                unsigned StrokeStyle;
                I9gType Image9GridType;
            };

            virtual RectF GetBounds(const Matrix2F& m) const;

        private:
            struct TmpPathInfoType
            {
                unsigned ShapeLayer;
                unsigned Pos;
                unsigned Styles[3];
                unsigned EdgeCount;
            };

            typedef ArrayStaticBuffPOD<TmpPathInfoType, 32, 2> TmpPathsArray;

            void acquireShapeData();
            void createDrawLayers(const TmpPathsArray& paths, size_t i1, size_t i2);
            bool checkI9gMergedSlice() const;
            bool checkI9gLayer(const DrawLayerType& dl) const;
            void perceiveImage9GridLayers();

            ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy> DrawLayers;
            ArrayLH_POD<unsigned, 2, ArrayDefaultPolicy> FillToStyleTable;
            Ptr<ShapeDataInterface> pShapeData;
            Ptr<MorphShapeData> pMorphData;
            RectF IdentityBounds;
            bool GradientMorph;
            bool Strokes;
        };

        // src: PC_PDB_2019 0x1421dab10 (function name)
        void ShapeMeshProvider::acquireShapeData()
        {
            const ShapeDataInterface* shape = pMorphData.GetPtr() ? &pMorphData->ShapeData1 : pShapeData;

            unsigned startPos = shape->GetStartingPos();
            ShapePosInfo posInfo(startPos);

            ShapePathType pathType;
            float coords[Edge_MaxCoord];
            unsigned styles[3];
            bool first = true;
            unsigned shapeLayer = 0;

            TmpPathsArray paths(Memory::GetGlobalHeap());
            Strokes = false;

            for (;;)
            {
                unsigned prevPos = posInfo.Pos;
                pathType = shape->ReadPathInfo(&posInfo, coords, styles);
                if (pathType == Shape_EndShape)
                    break;

                if (pathType == Shape_NewLayer && !first)
                    ++shapeLayer;

                TmpPathInfoType path;
                path.Pos = prevPos;
                path.ShapeLayer = shapeLayer;
                path.Styles[0] = styles[0];
                path.Styles[1] = styles[1];
                path.Styles[2] = styles[2];
                path.EdgeCount = shape->CountPathEdges(&posInfo);
                paths.PushBack(path);
                first = false;
            }

            size_t i;
            size_t j = 0;
            for (i = 0; i < paths.GetSize(); ++i)
            {
                if (paths[i].EdgeCount && (paths[i].Styles[0] || paths[i].Styles[1] || paths[i].Styles[2]))
                {
                    paths[j++] = paths[i];
                }
            }
            paths.CutAt(j);

            DrawLayers.Clear();
            FillToStyleTable.Clear();

            shapeLayer = 0;
            size_t prevIdx = 0;
            for (i = 0; i < paths.GetSize(); ++i)
            {
                if (shapeLayer != paths[i].ShapeLayer)
                {
                    createDrawLayers(paths, prevIdx, i);
                    prevIdx = i;
                    shapeLayer = paths[i].ShapeLayer;
                }
            }
            createDrawLayers(paths, prevIdx, paths.GetSize());
            IdentityBounds = GetBounds(Matrix2F());

            if (checkI9gMergedSlice())
            {
                DrawLayers.Resize(1);
                DrawLayers[0].Image9GridType = I9gMergedSlice;
            }
            else
            {
                perceiveImage9GridLayers();
            }
        }

        // src: PC_PDB_2019 0x1421deb70 (function name)
        // @f4-second-body 0x1421deb70
        void ShapeMeshProvider::perceiveImage9GridLayers()
        {
            for (size_t i = 0; i < DrawLayers.GetSize(); ++i)
            {
                DrawLayerType& dl = DrawLayers[i];
                if (dl.StrokeStyle == 0 && checkI9gLayer(dl))
                    dl.Image9GridType = I9gNormalSlice;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_acquireShapeData

// @f4 0x1421dafd0  Scaleform/render/Render_ShapeMeshProvider.cpp:1047
namespace ns_Scaleform_Render_ShapeMeshProvider_acquireTessMeshes {
// src: PC_PDB_2019 0x1421dafd0 (function name; parameter names tess, mtx, pout, drawLayerIdx, strokeStyleIdx, meshGenFlags and morphRatio)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source, in our own words.
namespace Scaleform
{
    typedef unsigned char UInt8;
    typedef unsigned short UInt16;
    typedef unsigned long UInt32;

    struct AllocInfo;

    // src: PDB 1.10.155 (class MemoryHeap: the allocation slots; the others are named by their vtable offset; overloaded slots are declared in the library's order)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo* = 0) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo* = 0) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class Memory: the global-heap entry points)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
        static void* AllocInHeap(MemoryHeap* heap, size_t size) { return heap->Alloc(size); }
        static void* AllocAutoHeap(const void* p, size_t size) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size); }
        static void* Realloc(void* p, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: non-virtual AddRef and Release, kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class, no members)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; the destructor releases the object)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr() { if (pObject) pObject->Release(); }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct ArrayDefaultPolicy: the capacity)
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template AllocatorLH_POD)
    template <class T, int StatTag>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (struct templates ArrayDataBase and ArrayData: Data, Size, Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef T ValueType;

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
    };

    // src: PDB 1.10.155 (class template ArrayBase: the element access)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        typedef typename ArrayDataT::ValueType ValueType;

        ValueType& operator[](size_t pos) { return Data.Data[pos]; }
        const ValueType& operator[](size_t pos) const { return Data.Data[pos]; }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template ArrayLH_POD: array of plain-data elements in the local heap)
    template <class T, int StatTag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, StatTag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template ArrayStaticBuffPOD: the first Static elements live in the object)
    template <class T, int StaticCount, int StatTag>
    class ArrayStaticBuffPOD
    {
    public:
        ArrayStaticBuffPOD(MemoryHeap* heap = 0) : pHeap(heap), Size(0), Reserved(StaticCount), Data(Static) {}
        ~ArrayStaticBuffPOD() { Clear(); }

        void Clear()
        {
            if (Data != Static)
                Memory::Free(Data);
            Data = Static;
            Size = 0;
        }

        void PushBack(const T& val)
        {
            if (Size < StaticCount)
            {
                Static[Size++] = val;
                return;
            }
            if (Size == StaticCount)
            {
                Reserved *= 2;
                Data = (T*)(pHeap ? Memory::AllocInHeap(pHeap, Reserved * sizeof(T)) : Memory::AllocAutoHeap(this, Reserved * sizeof(T)));
                memcpy(Data, Static, sizeof(Static));
            }
            else if (Size >= Reserved)
            {
                Reserved *= 2;
                Data = (T*)Memory::Realloc(Data, Reserved * sizeof(T));
            }
            Data[Size++] = val;
        }

        size_t GetSize() const { return Size; }
        T& operator[](size_t i) { return Data[i]; }
        const T& operator[](size_t i) const { return Data[i]; }

    private:
        ArrayStaticBuffPOD(const ArrayStaticBuffPOD&);
        const ArrayStaticBuffPOD& operator=(const ArrayStaticBuffPOD&);

        MemoryHeap* pHeap;
        size_t Size;
        size_t Reserved;
        T Static[StaticCount];
        T* Data;
    };

    // src: PDB 1.10.155 (class Log: the warning entry and the default log; the base counts references)
    class Log : public RefCountBase<Log, 2>
    {
    public:
        void LogWarning(const char*, ...);
        static Log* GetDefaultLog();
    };

    // the global log's accessor is out of line and has no name in the shared map
    // src: PDB 1.10.155 (Log::GetGlobalLog)
    Log* Scaleform_Log_GetGlobalLog();

    namespace Render
    {
        // src: PDB 1.10.155 (enums TessStyleFlags and FillMergeFlags)
        enum TessStyleFlags
        {
            TessStyleTranslucent = 1,
            TessStyleOpaque = 2,
            TessStyleFactorHalf = 4,
            TessStyleFactorOne = 8,
            TessStyleMixColors = 0x10,
            TessStyleUseColor2 = 0x20,
            TessStyleComplex = 0x8000
        };

        enum FillMergeFlags
        {
            FillMerge_None = 0,
            FillMerge_EAlpha = 1,
            FillMerge_Weight = 2,
            FillMerge_EAlpha_Weight = 3
        };

        // The tessellator's vertex flags, read as the library's header reads them.
        inline unsigned TessGetAlpha(unsigned bits) { return bits & 3; }
        inline unsigned TessGetFactor(unsigned bits) { return (bits >> 2) & 3; }
        inline unsigned TessGetUsedStyle(unsigned bits) { return (bits & TessStyleUseColor2) >> 5; }
        inline unsigned TessStyleMixesColors(unsigned bits) { return bits & TessStyleMixColors; }
        inline unsigned TessStyleIsComplex(unsigned bits) { return bits & TessStyleComplex; }

        // The library's edge-alpha factor table (four bytes, defined in another unit); the shared map does not name it.
        extern const UInt8 Scaleform_Render_Factors[4];

        // src: PDB 1.10.155 (class Color: the channels and the raw word share the storage)
        class Color
        {
        public:
            struct Rgb32
            {
                UInt8 Blue;
                UInt8 Green;
                UInt8 Red;
                UInt8 Alpha;
            };

            Color(const Color& c) { SetColor(c); }
            Color(UInt32 raw32) { SetColor(raw32); }

            void SetColor(const Color& c) { Raw = c.Raw; }
            void SetColor(UInt32 raw) { Raw = raw; }

            static Color Blend(Color, Color, float);

            union
            {
                Rgb32 Channels;
                UInt32 Raw;
            };
        };

        // src: PDB 1.10.155 (structs ComplexFill and DashArray: counted objects, only released here)
        struct ComplexFill : public RefCountBase<ComplexFill, 71>
        {
            unsigned char unknown010[0x40];
        };

        struct DashArray : public RefCountBase<DashArray, 71>
        {
            unsigned char unknown010[0x48];
        };

        // src: PDB 1.10.155 (structs FillStyleType and StrokeStyleType)
        struct FillStyleType
        {
            UInt32 Color;
            Ptr<ComplexFill> pFill;
        };

        struct StrokeStyleType
        {
            float Width;
            float Units;
            unsigned Flags;
            float Miter;
            UInt32 Color;
            Ptr<ComplexFill> pFill;
            Ptr<DashArray> pDashes;
        };

        // src: PDB 1.10.155 (class template Matrix2x4: the float form is 16-byte aligned; the default constructor builds the identity)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            inline Matrix2x4();

            void SetIdentity();
            void SetInverse(const Matrix2x4& m);
            inline Matrix2x4 GetInverse() const;
        };

        template <class T>
        inline Matrix2x4<T>::Matrix2x4()
        {
            SetIdentity();
        }

        // src: PC_PDB_2019 0x1421d7b60 (the game's kept copy of this header inline)
        template <class T>
        inline Matrix2x4<T> Matrix2x4<T>::GetInverse() const
        {
            Matrix2x4<T> inverse;
            inverse.SetInverse(*this);
            return inverse;
        }

        template <class T>
        void Matrix2x4<T>::SetIdentity()
        {
            M[0][0] = 1.0f;
            M[0][1] = 0.0f;
            M[0][2] = 0.0f;
            M[0][3] = 0.0f;
            M[1][0] = 0.0f;
            M[1][1] = 1.0f;
            M[1][2] = 0.0f;
            M[1][3] = 0.0f;
        }

        // src: PC_PDB_2019 0x1420cfec0 (the game's kept copy of this header member template)
        template <class T>
        void Matrix2x4<T>::SetInverse(const Matrix2x4& m)
        {
            T determinant = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
            if (determinant == 0.0f)
            {
                SetIdentity();
                M[0][3] = -m.M[0][3];
                M[1][3] = -m.M[1][3];
            }
            else
            {
                T scale = 1.0f / determinant;
                M[0][0] = m.M[1][1] * scale;
                M[1][1] = m.M[0][0] * scale;
                M[0][1] = -m.M[0][1] * scale;
                M[1][0] = -m.M[1][0] * scale;
                M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
                M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
            }
        }

        typedef Matrix2x4<float> Matrix2F;

        // src: PDB 1.10.155 (class template Rect: the library gives the float form 16-byte alignment)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (structs TessMesh and TessVertex, class TessBase: the tessellator's output interface)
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

        struct TessVertex
        {
            float x, y;
            unsigned Idx;
            UInt16 Styles[2];
            UInt16 Flags;
            UInt16 Mesh;
        };

        class TessBase
        {
        public:
            virtual ~TessBase() {}
            virtual void Clear() = 0;
            virtual float GetLastX() const = 0;
            virtual float GetLastY() const = 0;
            virtual void AddVertex(float, float) = 0;
            virtual void ClosePath() = 0;
            virtual void FinalizePath(unsigned, unsigned, bool, bool) = 0;
            virtual void Transform(const Matrix2F&) = 0;
            virtual Matrix2F StretchTo(float, float, float, float) = 0;
            virtual unsigned GetVertexCount() const = 0;
            virtual unsigned GetMeshCount() const = 0;
            virtual unsigned GetMeshVertexCount(unsigned) const = 0;
            virtual unsigned GetMeshTriangleCount(unsigned) const = 0;
            virtual void GetMesh(unsigned, TessMesh*) const = 0;
            virtual unsigned GetVertices(TessMesh*, TessVertex*, unsigned) const = 0;
            virtual void GetTrianglesI16(unsigned, UInt16*, unsigned, unsigned) const = 0;
        };

        // src: PDB 1.10.155 (struct VertexFormat: only named here; struct VertexXY16iCF32: the vertex the meshes are written in)
        struct VertexFormat;

        struct VertexXY16iCF32
        {
            short x, y;
            UInt32 Color;
            UInt8 Factors[4];
        };

        // The vertex type's format descriptor (a static member in the library); the shared map does not name it.
        extern VertexFormat Scaleform_Render_VertexXY16iCF32_Format;

        // src: PDB 1.10.155 (class VertexOutput: the mesh writer interface and its fill record)
        class VertexOutput
        {
        public:
            struct Fill
            {
                unsigned VertexCount;
                unsigned IndexCount;
                const VertexFormat* pFormat;
                unsigned FillIndex0, FillIndex1;
                unsigned MergeFlags;
                unsigned MeshIndex;
            };

            virtual ~VertexOutput() {}
            virtual bool BeginOutput(const Fill*, unsigned, const Matrix2F&) = 0;
            virtual void EndOutput() = 0;
            virtual void SetVertices(unsigned, unsigned, void*, unsigned) = 0;
            virtual void SetIndices(unsigned, unsigned, UInt16*, unsigned) = 0;
        };

        class MeshBase;
        class StrokeGenerator;
        struct ToleranceParams;

        // src: PDB 1.10.155 (class ShapeDataInterface: the abstract shape reader, slots by the PDB's order)
        class ShapeDataInterface : public RefCountBase<ShapeDataInterface, 71>
        {
        public:
            virtual bool IsEmpty() const;
            virtual unsigned GetFillStyleCount() const = 0;
            virtual unsigned GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned, FillStyleType*) const = 0;
            virtual void GetStrokeStyle(unsigned, StrokeStyleType*) const = 0;
        };

        // src: PDB 1.10.155 (struct MorphShapeData: the shape morphed to, then the containers and readers this function never reads)
        struct MorphShapeData : public RefCountBase<MorphShapeData, 71>
        {
            Ptr<ShapeDataInterface> pMorphTo;
            unsigned char unknown018[0x100];
        };

        // src: PDB 1.10.155 (class MeshKeySetHandle: the manager pointer and the key set, 0x10 bytes; the other types are only named)
        class MeshKeyManager;
        class MeshKeySet;

        class MeshKeySetHandle
        {
        public:
            MeshKeyManager* volatile pManager;
            MeshKeySet* volatile pKeySet;
        };

        // src: PDB 1.10.155 (class MeshProvider: the slots up to GetFillCount)
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
            virtual void AddRef();
            virtual void Release();
            virtual bool GetData(MeshBase*, VertexOutput*, unsigned) = 0;
            virtual void OnEvict(MeshBase*);
            virtual RectF GetIdentityBounds() const;
            virtual RectF GetBounds(const Matrix2F&) const;
            virtual RectF GetCorrectBounds(const Matrix2F&, float, StrokeGenerator*, const ToleranceParams*) const;
            virtual bool HitTestShape(const Matrix2F&, float, float, float, StrokeGenerator*, const ToleranceParams*) const;
            virtual unsigned GetLayerCount() const;
            virtual unsigned GetFillCount(unsigned, unsigned) const;
        };

        // src: PDB 1.10.155 (class MeshProvider_RCImpl: the counted base first, the provider interface at +0x10)
        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class MeshProvider_KeySupport : public MeshProvider_RCImpl
        {
        public:
            MeshKeySetHandle hKeySet;
        };

        // src: PDB 1.10.155 (class ShapeMeshProvider)
        class ShapeMeshProvider : public MeshProvider_KeySupport
        {
        public:
            enum I9gType
            {
                I9gNone,
                I9gNormalSlice,
                I9gMergedSlice
            };

            struct DrawLayerType
            {
                unsigned StartPos;
                unsigned StartFill;
                unsigned FillCount;
                unsigned StrokeStyle;
                I9gType Image9GridType;
            };

            virtual unsigned GetFillCount(unsigned drawLayer, unsigned meshGenFlags) const;

            unsigned GetFillStyleCount() const { return pShapeData->GetFillStyleCount(); }
            void GetFillStyle(unsigned idx, FillStyleType* f1, float morphRatio) const;
            void GetStrokeStyle(unsigned idx, StrokeStyleType* s1, float morphRatio) const;
            unsigned GetStyleByFillIdx(unsigned drawLayer, unsigned fillIdx) const
            {
                return FillToStyleTable[DrawLayers[drawLayer].StartFill + fillIdx];
            }

        private:
            bool createNullMesh(VertexOutput* pout, unsigned drawLayer, unsigned meshGenFlags);
            bool acquireTessMeshes(TessBase* tess, const Matrix2F& mtx, VertexOutput* pout,
                                   unsigned drawLayerIdx, unsigned strokeStyleIdx, unsigned meshGenFlags,
                                   float morphRatio);

            ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy> DrawLayers;
            ArrayLH_POD<unsigned, 2, ArrayDefaultPolicy> FillToStyleTable;
            Ptr<ShapeDataInterface> pShapeData;
            Ptr<MorphShapeData> pMorphData;
            RectF IdentityBounds;
            bool GradientMorph;
            bool Strokes;
        };

        // src: PC_PDB_2019 0x1421d7a20
        // @f4-second-body 0x1421d7a20
        void ShapeMeshProvider::GetFillStyle(unsigned idx, FillStyleType* f1, float morphRatio) const
        {
            pShapeData->GetFillStyle(idx, f1);
            if (pMorphData.GetPtr() == 0 || morphRatio == 0)
                return;

            FillStyleType f2;
            pMorphData->pMorphTo->GetFillStyle(idx, &f2);

            if (f1->pFill.GetPtr() == 0)
            {
                f1->Color = Color::Blend(Color(f1->Color), Color(f2.Color), morphRatio).Raw;
                return;
            }
        }

        // src: PC_PDB_2019 0x1421dafd0
        bool ShapeMeshProvider::acquireTessMeshes(TessBase* tess, const Matrix2F& mtx, VertexOutput* pout,
                                                  unsigned drawLayerIdx, unsigned strokeStyleIdx,
                                                  unsigned meshGenFlags, float morphRatio)
        {
            VertexXY16iCF32 meshVerC[256];          // the library's vertex buffer size
            TessVertex tessVer[256];
            UInt16 tri[256 * 3];                    // the library's triangle buffer size, three indices a triangle
            TessMesh tessMesh;
            StrokeStyleType strokeStyle;
            ArrayStaticBuffPOD<VertexOutput::Fill, 16, 2> fills(Memory::GetGlobalHeap());
            ArrayStaticBuffPOD<unsigned, 16, 2> fillIndexByStyle(Memory::GetGlobalHeap());

            if (tess->GetMeshCount() == 0 || tess->GetVertexCount() == 0)
            {
                return createNullMesh(pout, drawLayerIdx, meshGenFlags);
            }

            if (strokeStyleIdx == 0)
            {
                unsigned n;
                unsigned styleTotal = GetFillStyleCount() + 1;  // fill styles are numbered from 1
                for (n = 0; n < styleTotal; ++n)
                    fillIndexByStyle.PushBack(0);

                unsigned fillTotal = GetFillCount(drawLayerIdx, meshGenFlags);
                for (n = 0; n < fillTotal; ++n)
                {
                    unsigned style = GetStyleByFillIdx(drawLayerIdx, n);
                    fillIndexByStyle[style] = n;
                }
            }
            else
            {
                GetStrokeStyle(strokeStyleIdx, &strokeStyle, morphRatio);
            }

            tess->Transform(mtx.GetInverse());

            // the 16-bit vertex range, four units in from each end
            Matrix2F m16i = tess->StretchTo(-32768 + 4, -32768 + 4, 32768 - 4, 32768 - 4);

            unsigned meshNum;
            unsigned vertexTotal = 0;
            for (meshNum = 0; meshNum < tess->GetMeshCount(); ++meshNum)
            {
                VertexOutput::Fill vfill;

                tess->GetMesh(meshNum, &tessMesh);

                vfill.VertexCount = tess->GetMeshVertexCount(meshNum);
                vfill.IndexCount = tess->GetMeshTriangleCount(meshNum) * 3;
                if (vfill.VertexCount && vfill.IndexCount)
                {
                    vfill.pFormat = &Scaleform_Render_VertexXY16iCF32_Format;    // the vertex type's format
                    vfill.FillIndex0 = 0;
                    vfill.FillIndex1 = 0;
                    if (strokeStyleIdx == 0)
                    {
                        vfill.FillIndex0 = fillIndexByStyle[tessMesh.Style1];
                        vfill.FillIndex1 = fillIndexByStyle[tessMesh.Style2];
                    }
                    vfill.MergeFlags = FillMerge_EAlpha;
                    if (TessStyleIsComplex(tessMesh.Flags1))
                        vfill.MergeFlags |= FillMerge_Weight;

                    vfill.MeshIndex = meshNum;

                    fills.PushBack(vfill);
                    vertexTotal += tessMesh.VertexCount;
                }
            }

            if (fills.GetSize() == 0)
            {
                return createNullMesh(pout, drawLayerIdx, meshGenFlags);
            }

            if (vertexTotal > 65535)
            {
                Log* sink = Scaleform_Log_GetGlobalLog();
                if (sink == 0)
                    sink = Log::GetDefaultLog();
                if (sink)
                    sink->LogWarning("Render_ShapeMeshProvider: More than 65535 vertices, the shape cannot be displayed");
                return createNullMesh(pout, drawLayerIdx, meshGenFlags);
            }

            if (!pout->BeginOutput(&fills[0], (unsigned)fills.GetSize(), m16i))
                return false;

            unsigned outIdx;
            unsigned lastStyleA = 0;
            unsigned lastStyleB = 0;
            FillStyleType f1, f2;
            for (outIdx = 0; outIdx < fills.GetSize(); ++outIdx)
            {
                const VertexOutput::Fill& outFill = fills[outIdx];
                tess->GetMesh(outFill.MeshIndex, &tessMesh);

                unsigned first = 0;
                unsigned got;
                while ((got = tess->GetVertices(&tessMesh, tessVer, 256)) > 0)
                {
                    unsigned k;
                    for (k = 0; k < got; ++k)
                    {
                        const TessVertex& src = tessVer[k];
                        VertexXY16iCF32& dst = meshVerC[k];
                        dst.x = (short)floorf((src.x < 0) ? src.x - 0.5f : src.x + 0.5f);
                        dst.y = (short)floorf((src.y < 0) ? src.y - 0.5f : src.y + 0.5f);
                        if (strokeStyleIdx)
                        {
                            dst.Color = strokeStyle.Color;
                        }
                        else
                        {
                            dst.Color = 0;
                            if (!TessStyleIsComplex(src.Flags))
                            {
                                if (TessStyleMixesColors(src.Flags))
                                {
                                    if (lastStyleA != src.Styles[0])
                                    {
                                        GetFillStyle(src.Styles[0], &f1, morphRatio);
                                        lastStyleA = src.Styles[0];
                                    }
                                    if (lastStyleB != src.Styles[1])
                                    {
                                        GetFillStyle(src.Styles[1], &f2, morphRatio);
                                        lastStyleB = src.Styles[1];
                                    }
                                    dst.Color = ((f1.Color & 0xFEFEFEFE) >> 1) | ((f2.Color & 0xFEFEFEFE) >> 1);
                                }
                                else
                                {
                                    if (lastStyleA != src.Styles[TessGetUsedStyle(src.Flags)])
                                    {
                                        GetFillStyle(src.Styles[TessGetUsedStyle(src.Flags)], &f1, morphRatio);
                                        lastStyleA = src.Styles[TessGetUsedStyle(src.Flags)];
                                    }
                                    dst.Color = f1.Color;
                                }
                            }
                        }
                        dst.Factors[0] = Scaleform_Render_Factors[TessGetAlpha(src.Flags)];
                        dst.Factors[1] = Scaleform_Render_Factors[TessGetFactor(src.Flags)];
                    }
                    pout->SetVertices(outIdx, first, meshVerC, got);
                    first += got;
                }

                first = 0;
                unsigned triTotal = tess->GetMeshTriangleCount(outFill.MeshIndex);
                while (first < triTotal)
                {
                    unsigned batch = 256;
                    if (first + batch > triTotal)
                    {
                        batch = triTotal - first;
                        if (batch == 0)
                            break;
                    }
                    tess->GetTrianglesI16(outFill.MeshIndex, tri, first, batch);
                    pout->SetIndices(outIdx, first * 3, tri, batch * 3);
                    first += batch;
                }
            }

            pout->EndOutput();
            return true;
        }
    }
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_acquireTessMeshes

// @f4 0x1421db890  Scaleform/render/Render_ShapeMeshProvider.cpp:763
namespace ns_Scaleform_Render_ShapeMeshProvider_addFill {
namespace Scaleform {

class Scaleform_RefCountImplCore_dtor_ {
public:
    virtual ~Scaleform_RefCountImplCore_dtor_();

private:
    long RefCount;
};

typedef Scaleform_RefCountImplCore_dtor_ RefCountImplCore;

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    Ptr() : pObject(nullptr) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

namespace Render {

struct ToleranceParams;
struct StrokeStyleType;
class ComplexFill : public RefCountVImpl {};

struct FillStyleType {
    unsigned Color;
    Ptr<ComplexFill> pFill;
};

struct ShapePosInfo {
    explicit ShapePosInfo(unsigned pos)
        : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0),
          NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Scale(1.0f), Initialized(false)
    {}

    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Scale;
    bool Initialized;
};

enum ShapePathType { Shape_EndShape, Shape_NewPath, Shape_NewLayer };
enum PathEdgeType { Edge_EndPath, Edge_LineTo, Edge_QuadTo, Edge_CubicTo };

class ShapeDataInterface : public RefCountVImpl {
public:
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned index, FillStyleType* style) const;
    virtual void GetStrokeStyle(unsigned index, StrokeStyleType* style) const;
    virtual unsigned GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coordinates, unsigned* styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};

class ShapeDataFloat : public ShapeDataInterface {
    unsigned char FloatShapeState[0x58];
};

struct MorphShapeData : RefCountVImpl {
    unsigned char MorphState[0x38];
    ShapeDataFloat Shape1;
    ShapeDataFloat Shape2;
};

class MorphInterpolator : public ShapeDataInterface {
public:
    MorphInterpolator(ShapeDataInterface* shape, MorphShapeData* morph, float ratio, const ShapePosInfo& pos);

    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coordinates, unsigned* styles) const
    {
        if (!pMorphData.GetPtr())
            return pShapeData->ReadPathInfo(pos, coordinates, styles);

        float target[6];
        unsigned targetStyles[3];
        ShapePathType path = pMorphData->Shape1.ReadPathInfo(pos, coordinates, styles);
        pMorphData->Shape2.ReadPathInfo(&Pos2, target, targetStyles);
        if (path != Shape_EndShape) {
            coordinates[0] += (target[0] - coordinates[0]) * MorphRatio;
            coordinates[1] += (target[1] - coordinates[1]) * MorphRatio;
        }
        return path;
    }

    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const
    {
        if (!pMorphData.GetPtr())
            return pShapeData->ReadEdge(pos, coordinates);

        float target[6];
        PathEdgeType edge = pMorphData->Shape1.ReadEdge(pos, coordinates);
        pMorphData->Shape2.ReadEdge(&Pos2, target);
        if (edge != Edge_EndPath) {
            coordinates[0] += (target[0] - coordinates[0]) * MorphRatio;
            coordinates[1] += (target[1] - coordinates[1]) * MorphRatio;
            if (edge == Edge_QuadTo || edge == Edge_CubicTo) {
                coordinates[2] += (target[2] - coordinates[2]) * MorphRatio;
                coordinates[3] += (target[3] - coordinates[3]) * MorphRatio;
                if (edge == Edge_CubicTo) {
                    coordinates[4] += (target[4] - coordinates[4]) * MorphRatio;
                    coordinates[5] += (target[5] - coordinates[5]) * MorphRatio;
                }
            }
        }
        return edge;
    }

    virtual void SkipPathData(ShapePosInfo* pos) const
    {
        if (!pMorphData.GetPtr()) {
            pShapeData->SkipPathData(pos);
        } else {
            pMorphData->Shape1.SkipPathData(pos);
            pMorphData->Shape2.SkipPathData(&Pos2);
        }
    }

private:
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
    float MorphRatio;
    mutable ShapePosInfo Pos2;
    mutable ShapePosInfo SavedPos2;
};

class TransformerBase {
public:
    virtual ~TransformerBase();
    virtual void Transform(float* x, float* y) const;
};

class TessBase {
public:
    virtual ~TessBase();
    virtual void Clear();
    virtual float GetLastX() const;
    virtual float GetLastY() const;
    virtual void AddVertex(float x, float y);
    virtual void ClosePath();
    virtual void FinalizePath(unsigned left, unsigned right, bool leftComplex, bool rightComplex);
};

class Tessellator : public TessBase {
    unsigned char TessellatorState[0x560];
};

struct MeshGenerator {
    unsigned char LinearHeapState[0xa0];
    Tessellator mTess;
};

void TessellateQuadCurve(TessBase* tess, const ToleranceParams* tolerance, float cx, float cy, float ax, float ay);
void TessellateCubicCurve(TessBase* tess, const ToleranceParams& tolerance,
                          float cx1, float cy1, float cx2, float cy2, float ax, float ay);

class ShapeMeshProvider {
    void addFill(MeshGenerator* gen, const ToleranceParams& tolerance, const TransformerBase* transformer,
                 unsigned startPos, float morphRatio);

    static bool hasComplexFill(const ShapeDataInterface* shape, unsigned style)
    {
        if (style) {
            FillStyleType fill;
            shape->GetFillStyle(style, &fill);
            return fill.pFill.GetPtr() != nullptr;
        }
        return false;
    }

    unsigned char MeshProviderState[0x58];
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
};

// src: PC_PDB_2019 0x1421db890
void ShapeMeshProvider::addFill(MeshGenerator* gen, const ToleranceParams& param,
                                const TransformerBase* tr, unsigned startPos, float morphRatio)
{
    ShapePosInfo pos1(startPos);
    ShapePosInfo pos2(startPos);
    bool first = true;
    MorphInterpolator shape(pShapeData.GetPtr(), pMorphData.GetPtr(), morphRatio, pos2);
    float coord[6];
    unsigned styles[3];
    ShapePathType path;
    while ((path = shape.ReadPathInfo(&pos1, coord, styles)) != Shape_EndShape) {
        if (!first && path == Shape_NewLayer)
            break;
        first = false;
        if (styles[0] != styles[1]) {
            tr->Transform(&coord[0], &coord[1]);
            TessBase* tess = &gen->mTess;
            tess->AddVertex(coord[0], coord[1]);

            PathEdgeType edge;
            while ((edge = shape.ReadEdge(&pos1, coord)) != Edge_EndPath) {
                if (edge == Edge_LineTo) {
                    tr->Transform(&coord[0], &coord[1]);
                    tess->AddVertex(coord[0], coord[1]);
                } else if (edge == Edge_QuadTo) {
                    tr->Transform(&coord[0], &coord[1]);
                    tr->Transform(&coord[2], &coord[3]);
                    TessellateQuadCurve(tess, &param, coord[0], coord[1], coord[2], coord[3]);
                } else if (edge == Edge_CubicTo) {
                    tr->Transform(&coord[0], &coord[1]);
                    tr->Transform(&coord[2], &coord[3]);
                    tr->Transform(&coord[4], &coord[5]);
                    TessellateCubicCurve(tess, param, coord[0], coord[1], coord[2],
                                         coord[3], coord[4], coord[5]);
                }
            }

            tess->FinalizePath(styles[0], styles[1], hasComplexFill(pShapeData.GetPtr(), styles[0]),
                               hasComplexFill(pShapeData.GetPtr(), styles[1]));
        } else {
            shape.SkipPathData(&pos1);
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_addFill

// @f4 0x1421dc300  Scaleform/render/Render_ShapeMeshProvider.cpp:853
namespace ns_Scaleform_Render_ShapeMeshProvider_addToStrokeSorter {
namespace Scaleform {

class Scaleform_RefCountImplCore_dtor_ {
public:
    virtual ~Scaleform_RefCountImplCore_dtor_();

private:
    long RefCount;
};

typedef Scaleform_RefCountImplCore_dtor_ RefCountImplCore;

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template <class T> class Ptr {
public:
    Ptr() : pObject(nullptr) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

namespace Render {

class ComplexFill : public RefCountVImpl {};
struct DashArray : RefCountVImpl {};
struct FillStyleType;
struct ToleranceParams;

struct StrokeStyleType {
    enum { Hinting = 1 };

    float Width;
    float Units;
    unsigned Flags;
    float Miter;
    unsigned Color;
    Ptr<ComplexFill> pFill;
    Ptr<DashArray> pDashes;
};

struct ShapePosInfo {
    explicit ShapePosInfo(unsigned pos)
        : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0),
          NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Scale(1.0f), Initialized(false)
    {}

    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Scale;
    bool Initialized;
};

enum ShapePathType { Shape_EndShape, Shape_NewPath, Shape_NewLayer };
enum PathEdgeType { Edge_EndPath, Edge_LineTo, Edge_QuadTo, Edge_CubicTo };

class ShapeDataInterface : public RefCountVImpl {
public:
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned index, FillStyleType* style) const;
    virtual void GetStrokeStyle(unsigned index, StrokeStyleType* style) const;
    virtual unsigned GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coordinates, unsigned* styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};

class ShapeDataFloat : public ShapeDataInterface {
    unsigned char FloatShapeState[0x58];
};

struct MorphShapeData : RefCountVImpl {
    unsigned char MorphState[0x38];
    ShapeDataFloat Shape1;
    ShapeDataFloat Shape2;
};

class MorphInterpolator : public ShapeDataInterface {
public:
    MorphInterpolator(ShapeDataInterface* shape, MorphShapeData* morph, float ratio, const ShapePosInfo& pos);

    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coordinates, unsigned* styles) const
    {
        if (!pMorphData.GetPtr())
            return pShapeData->ReadPathInfo(pos, coordinates, styles);

        float target[6];
        unsigned targetStyles[3];
        ShapePathType path = pMorphData->Shape1.ReadPathInfo(pos, coordinates, styles);
        pMorphData->Shape2.ReadPathInfo(&Pos2, target, targetStyles);
        if (path != Shape_EndShape) {
            coordinates[0] += (target[0] - coordinates[0]) * MorphRatio;
            coordinates[1] += (target[1] - coordinates[1]) * MorphRatio;
        }
        return path;
    }

    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const
    {
        if (!pMorphData.GetPtr())
            return pShapeData->ReadEdge(pos, coordinates);

        float target[6];
        PathEdgeType edge = pMorphData->Shape1.ReadEdge(pos, coordinates);
        pMorphData->Shape2.ReadEdge(&Pos2, target);
        if (edge != Edge_EndPath) {
            coordinates[0] += (target[0] - coordinates[0]) * MorphRatio;
            coordinates[1] += (target[1] - coordinates[1]) * MorphRatio;
            if (edge == Edge_QuadTo || edge == Edge_CubicTo) {
                coordinates[2] += (target[2] - coordinates[2]) * MorphRatio;
                coordinates[3] += (target[3] - coordinates[3]) * MorphRatio;
                if (edge == Edge_CubicTo) {
                    coordinates[4] += (target[4] - coordinates[4]) * MorphRatio;
                    coordinates[5] += (target[5] - coordinates[5]) * MorphRatio;
                }
            }
        }
        return edge;
    }

    virtual void SkipPathData(ShapePosInfo* pos) const
    {
        if (!pMorphData.GetPtr()) {
            pShapeData->SkipPathData(pos);
        } else {
            pMorphData->Shape1.SkipPathData(pos);
            pMorphData->Shape2.SkipPathData(&Pos2);
        }
    }

private:
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
    float MorphRatio;
    mutable ShapePosInfo Pos2;
    mutable ShapePosInfo SavedPos2;
};

class TransformerBase {
public:
    virtual ~TransformerBase();
    virtual void Transform(float* x, float* y) const;
    virtual float GetScale() const;
};

class TessBase {
public:
    virtual ~TessBase();
    virtual void Clear();
    virtual float GetLastX() const;
    virtual float GetLastY() const;
    virtual void AddVertex(float x, float y);
    virtual void ClosePath();
    virtual void FinalizePath(unsigned left, unsigned right, bool leftComplex, bool rightComplex);
};

class StrokeSorter : public TessBase {
public:
    void AddVertexNV(float x, float y, unsigned segmentType);
    void AddQuad(float cx, float cy, float ax, float ay);
    void AddCubic(float cx1, float cy1, float cx2, float cy2, float ax, float ay);
    void Sort();
    void GenerateDashes(const DashArray* dashes, const ToleranceParams& tolerance, float scale);
    void Transform(const TransformerBase* transformer);
    void Snap(float offsetX, float offsetY);
    void AddOffset(float offsetX, float offsetY);
};

struct MeshGenerator {
    unsigned char TessellationState[0x660];
    StrokeSorter Sorter;
};

class ShapeMeshProvider {
public:
    void GetStrokeStyle(unsigned styleIndex, StrokeStyleType* style, float morphRatio) const;

private:
    void addToStrokeSorter(MeshGenerator* generator, const ToleranceParams& tolerance,
                           const TransformerBase* transformer, unsigned startPos, unsigned strokeIndex,
                           float snapOffset, float morphRatio);

    unsigned char MeshProviderState[0x58];
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
};

// src: PC_PDB_2019 0x1421dc300
void ShapeMeshProvider::addToStrokeSorter(MeshGenerator* gen, const ToleranceParams& param,
                                          const TransformerBase* tr, unsigned startPos,
                                          unsigned strokeStyleIdx, float snapOffset, float morphRatio)
{
    ShapePosInfo pos1(startPos);
    ShapePosInfo pos2(startPos);
    StrokeStyleType style;
    GetStrokeStyle(strokeStyleIdx, &style, morphRatio);
    MorphInterpolator shape(pShapeData.GetPtr(), pMorphData.GetPtr(), morphRatio, pos2);
    bool first = true;
    float coord[6];
    unsigned styles[3];
    ShapePathType path;
    while ((path = shape.ReadPathInfo(&pos1, coord, styles)) != Shape_EndShape) {
        if (!first && path == Shape_NewLayer)
            break;
        first = false;
        if (styles[2] == strokeStyleIdx) {
            StrokeSorter& sorter = gen->Sorter;
            sorter.AddVertexNV(coord[0], coord[1], Edge_LineTo);
            PathEdgeType edge;
            while ((edge = shape.ReadEdge(&pos1, coord)) != Edge_EndPath) {
                if (edge == Edge_LineTo) {
                    sorter.AddVertexNV(coord[0], coord[1], Edge_LineTo);
                } else if (edge == Edge_QuadTo) {
                    sorter.AddQuad(coord[0], coord[1], coord[2], coord[3]);
                } else if (edge == Edge_CubicTo) {
                    sorter.AddCubic(coord[0], coord[1], coord[2], coord[3],
                                    coord[4], coord[5]);
                }
            }
            sorter.FinalizePath(0, 0, false, false);
        } else {
            shape.SkipPathData(&pos1);
        }
    }

    gen->Sorter.Sort();
    if (style.pDashes.GetPtr())
        gen->Sorter.GenerateDashes(style.pDashes.GetPtr(), param, tr->GetScale());
    gen->Sorter.Transform(tr);
    if (style.Flags & StrokeStyleType::Hinting) {
        if (!style.pDashes.GetPtr())
            gen->Sorter.Snap(snapOffset, snapOffset);
    } else if (snapOffset > 0.0f) {
        gen->Sorter.AddOffset(snapOffset, snapOffset);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_addToStrokeSorter

// @f4 0x1421dc830  Scaleform/render/Render_ShapeMeshProvider.cpp:665
namespace ns_Scaleform_Render_ShapeMeshProvider_checkI9gLayer {
// src: PC_PDB_2019 0x1421dc830 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (member, GetPtr, operator->, destructor; the destructor's release call is RefCountImpl's, by placeholder)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        class Image;
        class GradientData;
        class MorphShapeData;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (enum values)
        enum WrapMode
        {
            Wrap_Repeat = 0,
            Wrap_Clamp = 1,
            Wrap_Mask = 1,
            Wrap_Count = 2
        };

        // src: PDB 1.10.155 (enum name; values not used here)
        enum PathEdgeType
        {
        };

        // src: PDB 1.10.155 (enum values)
        enum ShapePathType
        {
            Shape_NewPath = 1,
            Shape_NewLayer = 2,
            Shape_EndShape = 0
        };

        // src: PDB 1.10.155 (member, GetWrapMode)
        struct ImageFillMode
        {
            WrapMode GetWrapMode() const { return (WrapMode)(Fill & (unsigned char)Wrap_Mask); }

            unsigned char Fill;
        };

        // src: PDB 1.10.155 (members, constructor)
        template <class T>
        struct Point
        {
            Point(T px, T py) : x(px), y(py) {}

            T x;
            T y;
        };

        // src: PDB 1.10.155 (IsFreeRotation, Transform; size)
        template <class T>
        class Matrix2x4
        {
        public:
            // the header's helpers; the game keeps IsFreeRotation out of line (library's default tolerance)
            inline bool IsFreeRotation(T tolerance = 1e-6f) const;
            Point<T> Transform(const Point<T>& p) const
            {
                return Point<T>(M[0][0] * p.x + M[0][1] * p.y + M[0][3], M[1][0] * p.x + M[1][1] * p.y + M[1][3]);
            }

            T M[2][4];
        };

        // a matrix rotates freely when the unit x vector, without the translation, keeps both components
        template <class T>
        inline bool Matrix2x4<T>::IsFreeRotation(T tolerance) const
        {
            Matrix2x4<T> linear(*this);
            linear.M[0][3] = 0;
            linear.M[1][3] = 0;
            Point<T> unitX = linear.Transform(Point<T>(1, 0));
            return fabsf(unitX.x) > tolerance && fabsf(unitX.y) > tolerance;
        }

        // src: PDB 1.10.155 (members). The PDB's base is RefCountBase<ComplexFill,71>, whose chain ends in RefCountImpl;
        // the stand-in derives from RefCountImpl directly.
        struct ComplexFill : public RefCountImpl
        {
            Ptr<Image> pImage;
            Ptr<GradientData> pGradient;
            Matrix2x4<float> ImageMatrix;
            ImageFillMode FillMode;
            unsigned int BindIndex;
        };

        // src: PDB 1.10.155 (members)
        struct FillStyleType
        {
            unsigned long Color;
            Ptr<ComplexFill> pFill;
        };

        // src: PDB 1.10.155 (members, constructor)
        struct ShapePosInfo
        {
            ShapePosInfo(unsigned int pos)
                : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };

        // src: PDB 1.10.155 (base, slots 0-10)
        class ShapeDataInterface : public RefCountImpl
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned int GetFillStyleCount() const = 0;
            virtual unsigned int GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned int idx, FillStyleType* p) const = 0;
            virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const = 0;
            virtual unsigned int GetStartingPos() const = 0;
            virtual void Rewind() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned int* styles) const = 0;
            virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
            virtual void SkipPathData(ShapePosInfo* pos) const;
        };

        // src: PDB 1.10.155 (slot 0, size)
        class MeshProvider_KeySupport
        {
        public:
            virtual ~MeshProvider_KeySupport();

            uint8_t unknown008[0x20];
        };

        // src: PDB 1.10.155 (base, members, DrawLayerType, checkI9gLayer)
        class ShapeMeshProvider : public MeshProvider_KeySupport
        {
        public:
            struct DrawLayerType
            {
                unsigned int StartPos;
                unsigned int StartFill;
                unsigned int FillCount;
                unsigned int StrokeStyle;
                int Image9GridType;
            };

            bool checkI9gLayer(const DrawLayerType& dl) const;

            uint8_t unknown028[0x30];
            Ptr<ShapeDataInterface> pShapeData;
            Ptr<MorphShapeData> pMorphData;
        };

        // a layer can take the image's 9-grid only without a morph, when its first path has exactly one fill (left
        // or right, no stroke) that is an unrotated, clamped image, and that one path is the whole layer
        bool ShapeMeshProvider::checkI9gLayer(const DrawLayerType& dl) const
        {
            if (pMorphData.GetPtr())
            {
                return false;
            }

            ShapePosInfo posInfo(dl.StartPos);
            float coords[6];
            unsigned int styles[3];
            ShapePathType type = pShapeData->ReadPathInfo(&posInfo, coords, styles);
            if ((type == Shape_NewLayer || type == Shape_NewPath) && (styles[0] == 0) != (styles[1] == 0) &&
                styles[2] == 0)
            {
                unsigned int index = styles[0] ? styles[0] : styles[1];
                FillStyleType f;
                pShapeData->GetFillStyle(index, &f);
                if (f.pFill.GetPtr() != 0 && f.pFill->pImage.GetPtr() != 0 && !f.pFill->ImageMatrix.IsFreeRotation() &&
                    f.pFill->FillMode.GetWrapMode() == Wrap_Clamp)
                {
                    pShapeData->SkipPathData(&posInfo);
                    type = pShapeData->ReadPathInfo(&posInfo, coords, styles);
                    if (type == Shape_NewLayer || type == Shape_EndShape)
                    {
                        return true;
                    }
                }
            }
            return false;
        }
    }
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_checkI9gLayer

// @f4 0x1421dca70  Scaleform/render/Render_ShapeMeshProvider.cpp:1705
namespace ns_Scaleform_Render_ShapeMeshProvider_computeImgAdjustMatrix {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421dca70
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b);
template <typename T> inline const T Max(const T a, const T b);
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
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline Rect<T>& ExpandToPoint(T x, T y);
};
template <class T>
inline Rect<T>& Rect<T>::ExpandToPoint(T x, T y)
{
    x1 = Alg::Min<T>(x1, x);
    this->y1 = Alg::Min<T>(this->y1, y);
    x2 = Alg::Max<T>(x2, x);
    y2 = Alg::Max<T>(y2, y);
    return *this;
}
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
     void     SetIdentity();
    Matrix2x4& SetParlToParl(const T* src, const T* dst);
    Matrix2x4& SetRectToParl(T x1, T y1, T x2, T y2,
                            const T* parl);
    inline void			Transform(T* x, T* y) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline void Matrix2x4<T>::Transform(T* x, T* y) const
{
    T tx = *x;
    T ty = *y;
    *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
    *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
template<typename T>
Matrix2x4<T>& Matrix2x4<T>::SetRectToParl(T x1, T y1, T x2, T y2,
                                          const T* parl)
{
    T src[6];
    src[0] = x1; src[1] = y1;
    src[2] = x2; src[3] = y1;
    src[4] = x2; src[5] = y2;
    return SetParlToParl(src, parl);
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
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
struct Scale9GridData;
struct Scale9GridInfo : public RefCountBase<Scale9GridInfo, StatRender_TreeCache_Mem>
{
    RectF               Scale9;
    Matrix2F            S9gMatrix;
    Matrix2F            ShapeMatrix;
    RectF               Bounds;
    RectF               ResultingGrid;
    Matrix2F            InverseMatrix;
    Matrix2F            ResultingMatrices[9];
    Scale9GridInfo(const Scale9GridData* s9g, const Matrix2F& viewMtx);
    unsigned    Transform(float* x, float* y) const;
};
}}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline void PointOnQuadCurve(CoordType x1, CoordType y1,
                             CoordType x2, CoordType y2,
                             CoordType x3, CoordType y3,
                             CoordType t,
                             CoordType* x, CoordType* y);
inline void PointOnCubicCurve(CoordType x1, CoordType y1,
                              CoordType x2, CoordType y2,
                              CoordType x3, CoordType y3,
                              CoordType x4, CoordType y4,
                              CoordType t,
                              CoordType* x, CoordType* y);
inline CoordType QuadCurveExtremum(CoordType x1, CoordType x2, CoordType x3);
inline void CubicCurveExtremum(CoordType x1, CoordType x2, CoordType x3, CoordType x4, CoordType* t1, CoordType* t2);
}}}
namespace Scaleform { namespace Render {
struct StrokeGenerator;
class MeshProvider
{
public:
    virtual RectF   GetCorrectBounds(const Matrix2F& m, float morphRatio, StrokeGenerator* gen, const ToleranceParams* tol) const;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    friend class MeshKeySet;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
}}
namespace Scaleform { namespace Render {
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    enum I9gType
    {
        I9gNone,
        I9gNormalSlice,
        I9gMergedSlice
    };
    struct DrawLayerType
    {
        unsigned StartPos;
        unsigned StartFill;
        unsigned FillCount;
        unsigned StrokeStyle;
        I9gType  Image9GridType;
    };
    unsigned GetLayerStartPos(unsigned drawLayer) const { return DrawLayers[drawLayer].StartPos; }
private:
    void computeImgAdjustMatrix(const Scale9GridData* s9g, unsigned drawLayer,
                                unsigned imgFillStyle, Matrix2F* mtx);
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
};
}}
namespace Scaleform { namespace Render {
template<class Transformer>
void ExpandBoundsToPath(const ShapeDataInterface& shape, const Transformer& trans,
                        ShapePosInfo* pos, float* coord, RectF* bounds)
{
    trans.Transform(&coord[0], &coord[1]);
    bounds->ExpandToPoint(coord[0], coord[1]);
    float lastX = coord[0];
    float lastY = coord[1];
    PathEdgeType edgeType;
    while((edgeType = shape.ReadEdge(pos, coord)) != Edge_EndPath)
    {
        if(edgeType == Edge_LineTo)
        {
            trans.Transform(&coord[0], &coord[1]);
            bounds->ExpandToPoint(coord[0], coord[1]);
            lastX = coord[0];
            lastY = coord[1];
        }
        else
        if(edgeType == Edge_QuadTo)
        {
            trans.Transform(&coord[0], &coord[1]);
            trans.Transform(&coord[2], &coord[3]);
            float x, y, t;
            t = Math2D::QuadCurveExtremum(lastX, coord[0], coord[2]);
            if (t > 0 && t < 1)
            {
                Math2D::PointOnQuadCurve(lastX, lastY,
                                         coord[0], coord[1],
                                         coord[2], coord[3],
                                         t, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            t = Math2D::QuadCurveExtremum(lastY, coord[1], coord[3]);
            if (t > 0 && t < 1)
            {
                Math2D::PointOnQuadCurve(lastX, lastY,
                                         coord[0], coord[1],
                                         coord[2], coord[3],
                                         t, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            bounds->ExpandToPoint(coord[2], coord[3]);
            lastX = coord[2];
            lastY = coord[3];
        }
        else
        if(edgeType == Edge_CubicTo)
        {
            trans.Transform(&coord[0], &coord[1]);
            trans.Transform(&coord[2], &coord[3]);
            trans.Transform(&coord[3], &coord[4]);
            float x, y, t1, t2;
            Math2D::CubicCurveExtremum(lastX, coord[0], coord[2], coord[4], &t1, &t2);
            if (t1 > 0 && t1 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t1, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            if (t2 > 0 && t2 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t2, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            Math2D::CubicCurveExtremum(lastY, coord[1], coord[3], coord[5], &t1, &t2);
            if (t1 > 0 && t1 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t1, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            if (t2 > 0 && t2 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t2, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            bounds->ExpandToPoint(coord[4], coord[5]);
            lastX = coord[4];
            lastY = coord[5];
        }
    }
}
}}
namespace Scaleform { namespace Render {
void ShapeMeshProvider::computeImgAdjustMatrix(const Scale9GridData* s9g,
                                               unsigned drawLayer, unsigned imgFillStyle,
                                               Matrix2F* mtx)
{
    ShapePosInfo pos(GetLayerStartPos(drawLayer));
    ShapePathType pathType;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    Matrix2F im;
    while((pathType = pShapeData->ReadPathInfo(&pos, coord, styles)) != Shape_EndShape)
    {
        if (!first && pathType == Shape_NewLayer)
            break;
        first = false;
        if (styles[0] == imgFillStyle || styles[1] == imgFillStyle)
        {
            ExpandBoundsToPath(*pShapeData, im, &pos, coord, &bounds);
        }
        else
        {
            pShapeData->SkipPathData(&pos);
        }
    }
    mtx->SetIdentity();
    if (bounds.x1 < bounds.x2 && bounds.y1 < bounds.y2)
    {
        Scale9GridInfo s(s9g, Matrix2F());
        float p[6] = { bounds.x1, bounds.y1, bounds.x2, bounds.y1, bounds.x2, bounds.y2 };
        s.Transform(&p[0], &p[1]);
        s.Transform(&p[2], &p[3]);
        s.Transform(&p[4], &p[5]);
        mtx->SetRectToParl(bounds.x1, bounds.y1, bounds.x2, bounds.y2, p);
    }
}
}}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_computeImgAdjustMatrix
