// Functions of Scaleform/render/Render_ShapeMeshProvider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <string.h>

// @f4 0x1421d1080  Scaleform/render/render_boundbox.h:246
namespace ns_Scaleform_Render_ComputeBoundsRoundStroke {
namespace Scaleform
{
// src: PC_PDB_2019 (Scaleform::RefCountImplCore: vtable, then the count)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    int RefCount;   // 0x08
};

// src: PC_PDB_2019 (Scaleform::RefCountVImpl; Release 0x14210ec90)
class RefCountVImpl : public RefCountImplCore
{
public:
    void Release();
};

// src: Scaleform SDK (Ptr<C>: releases the object when it goes)
template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

namespace Render
{
// src: Scaleform SDK (Rect<T>: x1, y1, x2, y2)
template <class T>
class Rect
{
public:
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

    T x1;
    T y1;
    T x2;
    T y2;
};
typedef Rect<float> RectF;

// src: Scaleform SDK (Matrix2x4<T>: two rows of four)
template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    // the element accessors return by value (a const reference gives another register order in GetYScale)
    T Sx() const { return this->M[0][0]; }
    T Shx() const { return this->M[0][1]; }
    T Shy() const { return this->M[1][0]; }
    T Sy() const { return this->M[1][1]; }
    T GetXScale() const { return sqrtf(Sx() * Sx() + Shy() * Shy()); }
    T GetYScale() const { return sqrtf(Sy() * Sy() + Shx() * Shx()); }
    T GetScale() const
    {
        T x = 0.707106781f * Sx() + 0.707106781f * Shx();
        T y = 0.707106781f * Shy() + 0.707106781f * Sy();
        return sqrtf(x * x + y * y);
    }
};

// src: Scaleform SDK (reference-counted fill and image objects of a stroke style)
class ComplexFill : public RefCountVImpl
{
};
class Image : public RefCountVImpl
{
};
struct ShapePosInfo;

// src: Scaleform SDK (stroke scaling bits of StrokeStyleType::Flags)
enum StrokeScalingType
{
    StrokeScaling_Normal = 0x00,
    StrokeScaling_Horizontal = 0x02,
    StrokeScaling_Vertical = 0x04,
    StrokeScaling_None = 0x06,
    StrokeScaling_Mask = 0x06
};

// src: Scaleform SDK (StrokeStyleType; layout reasoned from this function: the 8 bytes at 0x10 are not read here)
struct StrokeStyleType
{
    float Width;                // 0x00
    unsigned Color;             // 0x04
    unsigned Flags;             // 0x08
    float Miter;                // 0x0c
    unsigned __int64 uiPad10;   // 0x10 (not an array: the game has no security cookie for this local)
    Ptr<ComplexFill> pFill;     // 0x18
    Ptr<Image> pImage;          // 0x20
};

// src: PC_PDB_2019 (Scaleform::Render::ShapeDataInterface, 16 bytes; slot 5 reads a stroke style)
class ShapeDataInterface : public RefCountVImpl
{
public:
    virtual bool IsEmpty() const = 0;
    virtual unsigned GetFillStyleCount() const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, struct FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
};

template <class M>
void ExpandBoundsToPath(const ShapeDataInterface& shape, const M& trans, ShapePosInfo* pos, float* coord, RectF* bounds);

template <class M>
RectF ComputeBoundsRoundStroke(const ShapeDataInterface& shape, const M& trans, ShapePosInfo* pos, float* coord, unsigned* styles);

// src: PC_PDB_2019 0x1421d1080
template <class M>
RectF ComputeBoundsRoundStroke(const ShapeDataInterface& shape, const M& trans, ShapePosInfo* pos, float* coord, unsigned* styles)
{
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    StrokeStyleType strokeStyle;
    shape.GetStrokeStyle(styles[2], &strokeStyle);

    float scale = 1.0f;
    switch (strokeStyle.Flags & StrokeScaling_Mask)
    {
    case StrokeScaling_Normal: scale = trans.GetScale(); break;
    case StrokeScaling_Horizontal: scale = trans.GetXScale(); break;
    case StrokeScaling_Vertical: scale = trans.GetYScale(); break;
    }
    float sw = strokeStyle.Width * scale;

    ExpandBoundsToPath(shape, trans, pos, coord, &bounds);
    if (bounds.x2 >= bounds.x1 && bounds.y2 >= bounds.y1)
    {
        sw *= 0.5f;
        bounds.x1 -= sw;
        bounds.y1 -= sw;
        bounds.x2 += sw;
        bounds.y2 += sw;
    }
    return bounds;
}

template RectF ComputeBoundsRoundStroke<Matrix2x4<float> >(const ShapeDataInterface&, const Matrix2x4<float>&, ShapePosInfo*, float*, unsigned*);
}
}
}   // namespace ns_Scaleform_Render_ComputeBoundsRoundStroke

// @f4 0x1421d1d70  Scaleform/render/render_boundbox.h:433
namespace ns_Scaleform_Render_ComputeBoundsSingleStroke {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421d1d70
extern "C" float sqrtf(float x);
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
}
namespace Scaleform {
struct AllocInfo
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
public:
     void    Release();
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
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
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
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
    };
public:
    MemoryHeap* GetMemoryHeap() ;
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
class BitSet
{
public:
    BitSet(MemoryHeap* heap) ;
    void Set(unsigned bit);
    UInt32 operator [] (unsigned bit) const;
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
public:
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline bool IsNormal() const   ;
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
     T       GetScale() const;
     T       GetXScale() const;
     T       GetYScale() const;
private:
	static float _sqrt(float arg)
	{
		return sqrtf(arg);
	}
};
template<typename T>
T  Matrix2x4<T>::GetXScale() const
{
    return _sqrt((M[0][0]) * (M[0][0]) + (M[1][0]) * (M[1][0]));
}
template<typename T>
T  Matrix2x4<T>::GetYScale() const
{
    return _sqrt((M[1][1]) * (M[1][1]) + (M[0][1]) * (M[0][1]));
}
template<typename T>
T Matrix2x4<T>::GetScale() const
{
    T x = 0.707106781f * M[0][0] + 0.707106781f * M[0][1];
    T y = 0.707106781f * M[1][0] + 0.707106781f * M[1][1];
    return _sqrt(x*x + y*y);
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
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafe :
    public ArrayUnsafeBase<T, AllocatorGH<T, SID> >
{
};
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
    ShapePosInfo() ;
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
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
};
struct FillStyleType
{
};
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
};
struct StrokeStyleType
{
    float               Width;
    float               Units;
    unsigned            Flags;
    float               Miter;
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
    Ptr<DashArray>      pDashes;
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
    virtual void SkipPathData(ShapePosInfo* pos) const;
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
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
struct VertexBasic
{
    float x,y;
};
class TessBase
{
public:
    virtual ~TessBase() ;
    virtual void        Clear() = 0;
    virtual CoordType   GetLastX() const = 0;
    virtual CoordType   GetLastY() const = 0;
};
class VertexPath : public TessBase
{
public:
    typedef VertexBasic VertexType;
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    UPInt             GetNumVertices()        const { return Vertices.GetSize(); }
    const VertexType& GetVertex(unsigned idx) const { return Vertices[idx]; }
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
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
struct StrokeVertex
{
};
class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
private:
    ContainerType Path;
};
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
    void    SetWidth(CoordType v)           { Width = v/2;  }
    void    SetLineJoin(LineJoinType v)     { LineJoin = v; }
    void    SetStartLineCap(LineCapType v)  { StartLineCap = v; }
    void    SetEndLineCap(LineCapType v)    { EndLineCap = v; }
    void    SetMiterLimit(CoordType v)      { MiterLimit = v; }
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    void                GenerateStroke(TessBase* tess);
private:
    LinearHeap*     pHeap;
    StrokePath      Path;
    CoordType       Width;
    LineJoinType    LineJoin;
    LineCapType     StartLineCap;
    LineCapType     EndLineCap;
    CoordType       MiterLimit;
    CoordType       CurveTolerance;
    CoordType       IntersectionEpsilon;
};
class StrokeSorter : public TessBase
{
    enum
    {
        NumVerMask  = 0x0FFFFFFF,
        VisitedFlag = 0x40000000,
        ClosedFlag  = 0x20000000
    };
    struct PathType
    {
        unsigned start;
        unsigned numVer;
    };
    struct SortedPathType
    {
    };
public:
    struct VertexType
    {
        CoordType x, y;
        CoordType Dist;
        UInt8     segType;
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    unsigned GetPathCount() const
    {
        return (unsigned)OutPaths.GetSize();
    }
    unsigned GetVertexCount(unsigned pathIdx) const
    {
        return OutPaths[pathIdx].numVer & NumVerMask;
    }
    const VertexType& GetVertex(unsigned pathIdx, unsigned verIdx) const
    {
        const PathType& p = OutPaths[pathIdx];
        unsigned n = p.numVer & NumVerMask;
        return OutVertices[p.start + ((verIdx < n) ? verIdx : verIdx-n)];
    }
private:
    LinearHeap*                     pHeap;
    VertexArrayType                 SrcVertices;
    PathArrayType                   SrcPaths;
    ArrayUnsafe<SortedPathType>     SortedPaths;
    VertexArrayType                 OutVertices;
    PathArrayType                   OutPaths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
struct StrokeGenerator
{
    LinearHeap      Heap1;
    LinearHeap      Heap2;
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
                                     const Transformer& trans, float scaledWidth, StrokeGenerator* gen);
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
template RectF ComputeBoundsSingleStroke<Matrix2F>(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                const Matrix2F& trans, StrokeGenerator* gen, const ToleranceParams& tol);
}}
}   // namespace ns_Scaleform_Render_ComputeBoundsSingleStroke

// @f4 0x1421d47f0  Scaleform/render/Render_HitTest.h:308
namespace ns_Scaleform_Render_HitTestSingleStroke_Scaleform_Render_TransformerBase {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421d47f0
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
}
namespace Scaleform {
struct AllocInfo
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
public:
     void    Release();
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
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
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
    struct PageType
    {
    };
public:
    MemoryHeap* GetMemoryHeap() ;
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
class BitSet
{
public:
    BitSet(MemoryHeap* heap) ;
    void Set(unsigned bit);
    UInt32 operator [] (unsigned bit) const;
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
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafe :
    public ArrayUnsafeBase<T, AllocatorGH<T, SID> >
{
};
}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
    ShapePosInfo() ;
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
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
};
struct FillStyleType
{
};
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
};
struct StrokeStyleType
{
    float               Width;
    float               Units;
    unsigned            Flags;
    float               Miter;
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
    Ptr<DashArray>      pDashes;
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
    virtual void SkipPathData(ShapePosInfo* pos) const;
};
}}
namespace Scaleform { namespace Render {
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
public:
    virtual ~TessBase() ;
    virtual void        Clear() = 0;
    virtual CoordType   GetLastX() const = 0;
    virtual CoordType   GetLastY() const = 0;
};
class VertexPath : public TessBase
{
public:
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
};
class TransformerBase
{
public:
    virtual ~TransformerBase() ;
    virtual void Transform(float* x, float* y) const = 0;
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
struct StrokeVertex
{
};
class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
private:
    ContainerType Path;
};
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
    void    SetWidth(CoordType v)           { Width = v/2;  }
    void    SetLineJoin(LineJoinType v)     { LineJoin = v; }
    void    SetStartLineCap(LineCapType v)  { StartLineCap = v; }
    void    SetEndLineCap(LineCapType v)    { EndLineCap = v; }
    void    SetMiterLimit(CoordType v)      { MiterLimit = v; }
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    void                GenerateStroke(TessBase* tess);
private:
    LinearHeap*     pHeap;
    StrokePath      Path;
    CoordType       Width;
    LineJoinType    LineJoin;
    LineCapType     StartLineCap;
    LineCapType     EndLineCap;
    CoordType       MiterLimit;
    CoordType       CurveTolerance;
    CoordType       IntersectionEpsilon;
};
class StrokeSorter : public TessBase
{
    enum
    {
        NumVerMask  = 0x0FFFFFFF,
        VisitedFlag = 0x40000000,
        ClosedFlag  = 0x20000000
    };
    struct PathType
    {
        unsigned start;
        unsigned numVer;
    };
    struct SortedPathType
    {
    };
public:
    struct VertexType
    {
        CoordType x, y;
        CoordType Dist;
        UInt8     segType;
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    unsigned GetPathCount() const
    {
        return (unsigned)OutPaths.GetSize();
    }
    unsigned GetVertexCount(unsigned pathIdx) const
    {
        return OutPaths[pathIdx].numVer & NumVerMask;
    }
    const VertexType& GetVertex(unsigned pathIdx, unsigned verIdx) const
    {
        const PathType& p = OutPaths[pathIdx];
        unsigned n = p.numVer & NumVerMask;
        return OutVertices[p.start + ((verIdx < n) ? verIdx : verIdx-n)];
    }
private:
    LinearHeap*                     pHeap;
    VertexArrayType                 SrcVertices;
    PathArrayType                   SrcPaths;
    ArrayUnsafe<SortedPathType>     SortedPaths;
    VertexArrayType                 OutVertices;
    PathArrayType                   OutPaths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
struct StrokeGenerator
{
    LinearHeap      Heap1;
    LinearHeap      Heap2;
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
}}
template bool Scaleform::Render::HitTestSingleStroke<Scaleform::Render::TransformerBase>(const Scaleform::Render::ShapeDataInterface&, Scaleform::Render::ShapePosInfo*, unsigned, const Scaleform::Render::TransformerBase&, float, float, Scaleform::Render::StrokeGenerator*, const Scaleform::Render::ToleranceParams&);
}   // namespace ns_Scaleform_Render_HitTestSingleStroke_Scaleform_Render_TransformerBase

// @f4 0x1421d52f0  Scaleform/render/Render_ShapeMeshProvider.cpp:174
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_MorphShapeData_ctor {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::MorphShapeData vftable
extern const void* const Scaleform_Render_MorphShapeData_vftable[];
// Render::ShapeDataFloatTempl<ArrayLH_POD<UByte> > vftable
extern const void* const Scaleform_Render_ShapeDataFloatTempl_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD
    {
    public:
        ArrayLH_POD() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    namespace Render
    {
        struct FillStyleType;
        struct StrokeStyleType;

        class SF_NOVTABLE ShapeDataInterface : public RefCountBaseStatImpl<RefCountVImpl, 71>
        {
        };

        // The game's ShapeDataFloatTempl vftable (Scaleform_Render_ShapeDataFloatTempl_vftable) has no symbol-map name,
        // so its ctor stores it by hand.
        template <class ContainerType>
        class SF_NOVTABLE ShapeDataFloatTempl : public ShapeDataInterface
        {
        public:
            enum DataStatus
            {
                Status_Clear
            };

            ShapeDataFloatTempl(ContainerType* data)
                : Status((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_ShapeDataFloatTempl_vftable, Status_Clear)), Data(data), StartingPos(0), StartX(0), StartY(0), LastX(0), LastY(0) {}

            DataStatus Status;
            ArrayLH<FillStyleType, 2, ArrayDefaultPolicy> Fills;
            ArrayLH<StrokeStyleType, 2, ArrayDefaultPolicy> Strokes;
            ContainerType* Data;
            unsigned StartingPos;
            float StartX;
            float StartY;
            float LastX;
            float LastY;
        };

        // The game's MorphShapeData vftable (Scaleform_Render_MorphShapeData_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        struct SF_NOVTABLE MorphShapeData : public RefCountBase<MorphShapeData, 71>
        {
            MorphShapeData(ShapeDataInterface* morphTo);

            Ptr<ShapeDataInterface> pMorphTo;
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container1;
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container2;
            ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > ShapeData1;
            ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > ShapeData2;
        };

        // src: PC_PDB_2019 0x1421d52f0
        MorphShapeData::MorphShapeData(ShapeDataInterface* morphTo)
            : pMorphTo((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_MorphShapeData_vftable, morphTo)), ShapeData1(&Container1), ShapeData2(&Container2)
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_MorphShapeData_ctor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421d5420  Scaleform/render/Render_ShapeMeshProvider.cpp:180
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_ShapeMeshProvider_ctor {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::MeshProvider_KeySupport vftables (RefCountBase part, MeshProvider part)
extern const void* const Scaleform_Render_MeshProvider_KeySupport_vftable_RefCountBase[];
extern const void* const Scaleform_Render_MeshProvider_KeySupport_vftable[];
// Render::ShapeMeshProvider vftables (RefCountBase part, MeshProvider part)
extern const void* const Scaleform_Render_ShapeMeshProvider_vftable_RefCountBase[];
extern const void* const Scaleform_Render_ShapeMeshProvider_vftable_MeshProvider[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        C* pObject;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() { this->Value = 0; }
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD
    {
    public:
        ArrayLH_POD() : Data(0), Size(0) {}
        // stand-in: an empty copy, so the ShapeMeshProvider ctor can store its vftables before DrawLayers
        ArrayLH_POD(const ArrayLH_POD&) : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    namespace Render
    {
        class MeshKeySet;

        template <class T>
        class __declspec(align(16)) Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };

        class SF_NOVTABLE MeshProvider
        {
        public:
            virtual ~MeshProvider();
        };

        class MeshProvider_KeySupport;
    }

    // The MeshProvider_KeySupport vftables (no symbol-map names) are stored by hand right after the
    // refcount base is built, where the compiler would store the real ones.
    template <>
    inline RefCountBase<Render::MeshProvider_KeySupport, 71>::RefCountBase();

    namespace Render
    {
        class SF_NOVTABLE MeshProvider_KeySupport : public RefCountBase<MeshProvider_KeySupport, 71>, public MeshProvider
        {
        public:
            MeshProvider_KeySupport() : pDelegate(0) {}

            AtomicPtr<MeshKeySet> hKeySet;
            void* pDelegate;
        };
    }

    template <>
    inline RefCountBase<Render::MeshProvider_KeySupport, 71>::RefCountBase()
    {
        Render::MeshProvider_KeySupport* self = static_cast<Render::MeshProvider_KeySupport*>(this);
        *reinterpret_cast<const void* const**>(static_cast<RefCountBase<Render::MeshProvider_KeySupport, 71>*>(self)) = Scaleform_Render_MeshProvider_KeySupport_vftable_RefCountBase;
        *reinterpret_cast<const void* const**>(static_cast<Render::MeshProvider*>(self)) = Scaleform_Render_MeshProvider_KeySupport_vftable;
    }

    namespace Render
    {
        class ShapeDataInterface : public RefCountVImpl
        {
        };

        // stand-in with the PDB size (104 bytes)
        template <class C>
        class ShapeDataFloatTempl
        {
        public:
            UPInt unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60;
        };

        class MorphShapeData : public RefCountVImpl
        {
        public:
            MorphShapeData(ShapeDataInterface* shape);

            static void* operator new(UPInt size, const void* paddr) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(71)); }
            static void operator delete(void* p, const void* paddr);

            Ptr<ShapeDataInterface> pMorphTo;
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container1;
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container2;
            ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > ShapeData1;
            ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > ShapeData2;
        };

        // The game's ShapeMeshProvider vftables (Scaleform_Render_ShapeMeshProvider_vftable_RefCountBase / Scaleform_Render_ShapeMeshProvider_vftable_MeshProvider) have no symbol-map
        // names, so the ctor stores them by hand.
        class SF_NOVTABLE ShapeMeshProvider : public MeshProvider_KeySupport
        {
        public:
            struct DrawLayerType;

            ShapeMeshProvider(ShapeDataInterface* shape, ShapeDataInterface* shapeMorph);

        private:
            void createMorphData();
            void acquireShapeData();

        public:
            ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy> DrawLayers;
            ArrayLH_POD<unsigned int, 2, ArrayDefaultPolicy> FillToStyleTable;
            Ptr<ShapeDataInterface> pShapeData;
            Ptr<MorphShapeData> pMorphData;
            Rect<float> IdentityBounds;
            bool GradientMorph;
            bool Strokes;
        };

        // src: PC_PDB_2019 0x1421d5420
        ShapeMeshProvider::ShapeMeshProvider(ShapeDataInterface* shape, ShapeDataInterface* shapeMorph)
            : DrawLayers((*reinterpret_cast<const void* const**>(static_cast<RefCountBase<MeshProvider_KeySupport, 71>*>(this)) = Scaleform_Render_ShapeMeshProvider_vftable_RefCountBase,
                          *reinterpret_cast<const void* const**>(static_cast<MeshProvider*>(this)) = Scaleform_Render_ShapeMeshProvider_vftable_MeshProvider,
                          ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy>())),
              pShapeData(shape), GradientMorph(false), Strokes(false)
        {
            if (shapeMorph)
            {
                pMorphData = *new (this) MorphShapeData(shapeMorph);
                createMorphData();
            }
            acquireShapeData();
        }
    }
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_ctor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421d5ab0
namespace ns_Scaleform_Render_MorphShapeData_dtor {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountVImpl {
public:
    void Release();
};

template<typename T>
struct Ptr {
    T* pObject;
    ~Ptr() {
        if (pObject) pObject->Release();
    }
};

struct ArrayDefaultPolicy {};

template<typename T, int Stat>
struct AllocatorLH {};

template<typename T, typename Alloc, typename Policy>
struct ArrayDataBase {
    char pad[0x18];
    ~ArrayDataBase();
};

struct RawBuf {
    void* Data;
    char pad08[0x10];
    ~RawBuf() {
        Scaleform_Memory_pGlobalHeap->Free(Data);
    }
};

struct BaseObj {
    char pad[0x10];
    ~BaseObj();
};

void Scaleform_RefCountImplCore_dtor(BaseObj* p);
inline BaseObj::~BaseObj() { Scaleform_RefCountImplCore_dtor(this); }

namespace Render {
struct FillStyleType {};
struct StrokeStyleType {};

struct ShapeStyles {
    BaseObj Base;
    char pad10[8];
    ArrayDataBase<FillStyleType, AllocatorLH<FillStyleType, 2>, ArrayDefaultPolicy> Fills;
    ArrayDataBase<StrokeStyleType, AllocatorLH<StrokeStyleType, 2>, ArrayDefaultPolicy> Strokes;
};

struct MorphShapeData : public BaseObj {
    Ptr<RefCountVImpl> pRef;
    RawBuf Buf1;
    RawBuf Buf2;
    ShapeStyles StylesA;
    char pad90[0x20];
    ShapeStyles StylesB;

    ~MorphShapeData();
};

MorphShapeData::~MorphShapeData() {
}

}
}
}   // namespace ns_Scaleform_Render_MorphShapeData_dtor

// @f4 0x1421d7e10  Scaleform/render/Render_ShapeMeshProvider.cpp:86
namespace ns_Scaleform_Render_MorphInterpolator_GetStartingPos {
namespace Scaleform {

class RefCountVImpl {
public:
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void* GetVal() { return 0; } // +0x30

    void AddRef();
    void Release();
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(T* p) {
        if (p)
            p->AddRef();
        pObject = p;
    }
    Ptr(const Ptr& src) {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    operator T*() const { return pObject; }
};

struct ParentObj {
    char pad00[0x48];
    RefCountVImpl Bag; // +0x48
};

class Obj {
public:
    char pad00[0x10];
    Ptr<RefCountVImpl> pBag; // +0x10
    ParentObj* pParent; // +0x18

    void* LocalGetVal();
};

void* Obj::LocalGetVal() {
    RefCountVImpl* p = pParent ? Ptr<RefCountVImpl>(&pParent->Bag) : pBag;
    return p->GetVal();
}

}
}   // namespace ns_Scaleform_Render_MorphInterpolator_GetStartingPos

// @f4 0x1421d7ee0  Scaleform/render/Render_ShapeMeshProvider.cpp:67
namespace ns_Scaleform_Render_MorphInterpolator_GetStrokeStyle {
namespace Scaleform {
namespace Render {

void Scaleform_RefCountImpl_Release(void* obj);   // Scaleform::RefCountVImpl::Release (not in symbol map)

template <class T>
class Ptr
{
public:
    Ptr() throw() : pObject(0) {}
    ~Ptr() throw() { if (pObject) Scaleform_RefCountImpl_Release(pObject); }
    T* operator->() const throw() { return pObject; }
    operator bool() const throw() { return pObject != 0; }
    T* pObject;
};

class Color
{
public:
    Color() throw() {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
    static Color Blend(Color c1, Color c2, float ratio) throw();
    uint32_t Raw;
};

class ComplexFill;
class DashArray;

struct StrokeStyleType
{
    float Width;
    float Units;
    unsigned Flags;
    float Miter;
    Color color;
    Ptr<ComplexFill> pFill;
    Ptr<DashArray> pDashes;
};

class ShapeDataInterface
{
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* s) const = 0;
    char pad[8];
};

class MorphShapeData
{
public:
    char pad[0x10];
    Ptr<ShapeDataInterface> pShape;
};

class MorphInterpolator : public ShapeDataInterface
{
public:
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* s1) const;
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
    float MorphRatio;
};

// src: PC_PDB_2019 0x1421d7ee0
void MorphInterpolator::GetStrokeStyle(unsigned idx, StrokeStyleType* s1) const
{
    pShapeData->GetStrokeStyle(idx, s1);
    if (pMorphData && MorphRatio != 0.0f)
    {
        StrokeStyleType s2;
        pMorphData->pShape->GetStrokeStyle(idx, &s2);
        s1->Width = s1->Width + (s2.Width - s1->Width) * MorphRatio;
        if (!s1->pFill)
            s1->color = Color::Blend(s1->color, s2.color, MorphRatio);
    }
}

} }
}   // namespace ns_Scaleform_Render_MorphInterpolator_GetStrokeStyle

// @f4 0x1421d7fc0  Scaleform/render/Render_ShapeMeshProvider.cpp:741
namespace ns_Scaleform_Render_ShapeMeshProvider_GetStrokeStyle {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421d7fc0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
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
public:
     void    Scaleform_RefCountImpl_Release();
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
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
    }
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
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
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline T       Lerp(T a, T b, T f)
    { return (b - a) * f + a; }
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
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(const Color &c)                                              ;
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
     static Color __stdcall Blend    (Color c1, Color c2, float factor);
};
}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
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
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
};
struct FillStyleType
{
};
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
};
struct StrokeStyleType
{
    float               Width;
    float               Units;
    unsigned            Flags;
    float               Miter;
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
    Ptr<DashArray>      pDashes;
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
public:
    virtual bool     IsEmpty() const ;
    virtual unsigned GetFillStyleCount()   const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
public:
    virtual unsigned    GetLayerCount() const ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class MeshKeySet;
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
    Ptr<ShapeDataInterface>             pMorphTo;
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    struct DrawLayerType
    {
    };
    void     GetStrokeStyle(unsigned idx, StrokeStyleType* , float morphRatiop) const;
private:
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
};
}}
namespace Scaleform { namespace Render {
void ShapeMeshProvider::GetStrokeStyle(unsigned idx, StrokeStyleType* s1, float morphRatio) const
{
    pShapeData->GetStrokeStyle(idx, s1);
    if (pMorphData.GetPtr() == 0 || morphRatio == 0)
        return;
    StrokeStyleType s2;
    pMorphData->pMorphTo->GetStrokeStyle(idx, &s2);
    s1->Width = Alg::Lerp(s1->Width, s2.Width, morphRatio);
    if (s1->pFill.GetPtr() == 0)
    {
        s1->Color = Color::Blend(Color(s1->Color), Color(s2.Color), morphRatio).Raw;
        return;
    }
}
}}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetStrokeStyle

// @f4 0x1421d9ea0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Render_StrokeStyleType {
// src: PC_PDB_2019 0x1421d9ea0
// Scaleform ArrayDataBase<Render::StrokeStyleType>::ResizeNoConstruct: shrinking destroys the dropped stroke styles
// (last first) and gives memory back once under half the capacity; growing past the capacity reserves 25% extra;
// then the size is set.

namespace Scaleform
{
namespace Render
{
class StrokeStyleRef
{
public:
    void Scaleform_RefCountImpl_Release();   // drops a reference (not bound to its name)
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
    }

    C* pObject;
};

struct StrokeStyleType
{
    uint8_t unk00[0x18];
    Ptr<StrokeStyleRef> pFill;
    Ptr<StrokeStyleRef> pImage;
};
}

template <class T, int SID>
struct AllocatorLH
{
    static void DestructArray(T* p, unsigned __int64 count)
    {
        p += count - 1;
        for (unsigned __int64 i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GetCapacity() const { return Capacity; }

    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

typedef Render::StrokeStyleType StrokeStyle;

template <>
void ArrayDataBase<StrokeStyle, AllocatorLH<StrokeStyle, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorLH<StrokeStyle, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Render_StrokeStyleType

// @f4 0x1421dd0d0  Scaleform/render/Render_ShapeMeshProvider.cpp:474
namespace ns_Scaleform_Render_ShapeMeshProvider_createDrawLayers {
// src: PC_PDB_2019 0x1421dd0d0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumerator and helper names, layouts, base classes, virtual slots,
// template arguments)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (GetGlobalHeap)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    };

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, operator[]): a few elements in place, more on the heap
    template <class T, int Count, int Id>
    class ArrayStaticBuffPOD
    {
    public:
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

    private:
        MemoryHeap* pHeap;
        unsigned __int64 Size;
        unsigned __int64 Reserved;
        T Static[Count];
        T* Data;
    };

    // src: PDB 1.10.155 (Release): the plain reference count's release, out of line
    class RefCountImpl
    {
    public:
        void Release();
    };

    // src: PDB 1.10.155 (member, constructor, destructor, operator->, GetPtr)
    template <class Pointee>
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

        Pointee* operator->() const { return pObject; }
        Pointee* GetPtr() const { return pObject; }

    private:
        Pointee* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (base)
        struct ComplexFill : public RefCountImpl
        {
        };

        // src: PDB 1.10.155 (members)
        struct FillStyleType
        {
            unsigned long Color;
            Ptr<ComplexFill> pFill;
        };

        // src: PDB 1.10.155 (slots 0 to 4)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned int GetFillStyleCount() const = 0;
            virtual unsigned int GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned int index, FillStyleType* style) const = 0;
        };

        // src: PDB 1.10.155 (members, constructor, destructor, Set, Clr, operator[], resize): a set of bits whose
        // first 32 live in the object itself; it grows on the heap it is given
        class BitSet
        {
        public:
            BitSet(MemoryHeap* growHeap) : Size(32), Local(0), pData(&Local), pHeap(growHeap) {}

            ~BitSet()
            {
                if (pData != &Local)
                {
                    pHeap->Free(pData);
                }
            }

            void Set(unsigned int bitIndex)
            {
                if (bitIndex >= Size)
                {
                    resize(bitIndex + 1);
                }
                pData[bitIndex >> 5] |= 1 << (bitIndex & 31);
            }

            void Clr(unsigned int bitIndex)
            {
                if (bitIndex >= Size)
                {
                    resize(bitIndex + 1);
                }
                pData[bitIndex >> 5] &= ~(1 << (bitIndex & 31));
            }

            unsigned long operator[](unsigned int bitIndex) const
            {
                return (bitIndex < Size) ? (pData[bitIndex >> 5] & (1 << (bitIndex & 31))) : 0;
            }

        private:
            // at least doubles the words in use; the new words start clear
            void resize(unsigned int newSize)
            {
                unsigned int usedWords = (Size + 31) >> 5;
                unsigned int wantedWords = (newSize + 31) >> 5;

                if (wantedWords < usedWords * 2)
                {
                    wantedWords = usedWords * 2;
                }

                if (wantedWords > usedWords)
                {
                    if (pData == &Local)
                    {
                        pData = (unsigned long*)pHeap->Alloc(wantedWords * sizeof(unsigned long));
                        *pData = Local;
                    }
                    else
                    {
                        pData = (unsigned long*)pHeap->Realloc(pData, wantedWords * sizeof(unsigned long));
                    }
                    memset(pData + usedWords, 0, (wantedWords - usedWords) * sizeof(unsigned long));
                    Size = wantedWords * 32;
                }
            }

            unsigned int Size;
            unsigned long Local;
            unsigned long* pData;
            MemoryHeap* pHeap;
        };

        // src: PDB 1.10.155 (class, members, the types, createDrawLayers, countComplexFills and their parameters)
        class ShapeMeshProvider
        {
        public:
            enum I9gType
            {
                I9gNone = 0,
                I9gNormalSlice = 1,
                I9gMergedSlice = 2
            };

            struct DrawLayerType
            {
                unsigned int StartPos;
                unsigned int StartFill;
                unsigned int FillCount;
                unsigned int StrokeStyle;
                I9gType Image9GridType;
            };

            struct TmpPathInfoType
            {
                unsigned int ShapeLayer;
                unsigned int Pos;
                unsigned int Styles[3];
                unsigned int EdgeCount;
            };

        private:
            void createDrawLayers(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths, unsigned __int64 i1,
                                  unsigned __int64 i2);
            void countComplexFills(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths, unsigned __int64 i1,
                                   unsigned __int64 i2, DrawLayerType* dl);

            uint8_t unknown000[0x28];
            ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy> DrawLayers;
            ArrayLH_POD<unsigned int, 2, ArrayDefaultPolicy> FillToStyleTable;
            Ptr<ShapeDataInterface> pShapeData;
            uint8_t unknown060[0x21];
            bool Strokes;
        };

        // Counts the fill styles of the paths i1 to i2 - 1 that need a fill of their own (a gradient or an image;
        // all solid colours share entry 0) and appends each new one to the fill-to-style table.
        // countComplexFills is defined here, written inline only so the checker accepts a second definition; the
        // original unit defined it beside createDrawLayers, and the compiler keeps it out of line as in the game.
        inline void ShapeMeshProvider::countComplexFills(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths,
                                                         unsigned __int64 i1, unsigned __int64 i2, DrawLayerType* dl)
        {
            unsigned __int64 index;
            BitSet fills(Memory::GetGlobalHeap());
            unsigned int styleIndex;
            unsigned int fillEntry;
            dl->StartFill = (unsigned int)FillToStyleTable.Data.Size;
            dl->FillCount = 0;
            for (index = i1; index < i2; ++index)
            {
                if (paths[index].Styles[0] != paths[index].Styles[1])
                {
                    FillStyleType fill;
                    styleIndex = paths[index].Styles[0];
                    if (styleIndex)
                    {
                        pShapeData->GetFillStyle(styleIndex, &fill);
                        fillEntry = fill.pFill.GetPtr() ? styleIndex : 0;
                        if (fills[fillEntry] == 0)
                        {
                            FillToStyleTable.PushBack(fillEntry);
                            dl->FillCount++;
                            fills.Set(fillEntry);
                        }
                    }
                    styleIndex = paths[index].Styles[1];
                    if (styleIndex)
                    {
                        pShapeData->GetFillStyle(styleIndex, &fill);
                        fillEntry = fill.pFill.GetPtr() ? styleIndex : 0;
                        if (fills[fillEntry] == 0)
                        {
                            FillToStyleTable.PushBack(fillEntry);
                            dl->FillCount++;
                            fills.Set(fillEntry);
                        }
                    }
                }
            }
        }

        // Builds the draw layers of the paths i1 to i2 - 1, which share one start position: one fill layer if any
        // path has two different fill styles (its complex fills counted), then one layer for each stroke style used.
        void ShapeMeshProvider::createDrawLayers(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths,
                                                 unsigned __int64 i1, unsigned __int64 i2)
        {
            if (i2 > i1)
            {
                DrawLayerType dl;
                BitSet styles(Memory::GetGlobalHeap());
                unsigned int layerStart = paths[i1].Pos;
                unsigned __int64 index;

                // the fill layer, once; and every stroke style the paths use (bit 0 marks the fill layer)
                for (index = i1; index < i2; ++index)
                {
                    if (paths[index].Styles[0] != paths[index].Styles[1])
                    {
                        if (styles[0] == 0)
                        {
                            countComplexFills(paths, i1, i2, &dl);
                            dl.StartPos = layerStart;
                            dl.StrokeStyle = 0;
                            dl.Image9GridType = I9gNone;
                            DrawLayers.PushBack(dl);
                            styles.Set(0);
                        }
                    }

                    if (paths[index].Styles[2])
                    {
                        styles.Set(paths[index].Styles[2]);
                    }
                }

                // one stroke layer per stroke style, at its first path; a stroke's fill is worked out directly
                for (index = i1; index < i2; ++index)
                {
                    unsigned int stroke = paths[index].Styles[2];
                    if (stroke && styles[stroke])
                    {
                        dl.FillCount = 1;
                        dl.StartFill = 0;
                        dl.StartPos = layerStart;
                        dl.StrokeStyle = stroke;
                        dl.Image9GridType = I9gNone;
                        DrawLayers.PushBack(dl);
                        styles.Clr(stroke);
                        Strokes = true;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_createDrawLayers

// @f4 0x1421de820  Scaleform/render/Render_ShapeMeshProvider.cpp:1603
namespace ns_Scaleform_Render_ShapeMeshProvider_getComplexFill {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421de820
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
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
public:
     void    Release();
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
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
namespace Scaleform { namespace Render {
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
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
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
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
};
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
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
};
struct FillStyleType
{
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
};
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
};
struct StrokeStyleType
{
    float               Width;
    float               Units;
    unsigned            Flags;
    float               Miter;
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
    Ptr<DashArray>      pDashes;
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
public:
    virtual bool     IsEmpty() const ;
    virtual unsigned GetFillStyleCount()   const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
public:
    virtual ~MeshProvider() ;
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
class MeshKeySet;
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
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
    unsigned GetLayerStroke(unsigned drawLayer) const { return DrawLayers[drawLayer].StrokeStyle; }
    unsigned GetStyleByFillIdx(unsigned drawLayer, unsigned fillIdx) const
    {
        return FillToStyleTable[DrawLayers[drawLayer].StartFill + fillIdx];
    }
private:
    ComplexFill* getComplexFill(unsigned drawLayer, unsigned fillIndex, unsigned* imgFillStyle) const;
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
};
}}
namespace Scaleform { namespace Render {
ComplexFill* ShapeMeshProvider::getComplexFill(unsigned drawLayer, unsigned fillIndex,
                                               unsigned* imgFillStyle) const
{
    unsigned strokeStyleIdx = GetLayerStroke(drawLayer);
    ComplexFill* fill = 0;
    if (strokeStyleIdx == 0)
    {
        unsigned fillStyleIdx = GetStyleByFillIdx(drawLayer, fillIndex);
        if (fillStyleIdx)
        {
            FillStyleType fillStyle;
            pShapeData->GetFillStyle(fillStyleIdx, &fillStyle);
            fill = fillStyle.pFill.GetPtr();
            if (imgFillStyle)
               *imgFillStyle = fillStyleIdx;
        }
    }
    else
    {
        StrokeStyleType stroke;
        pShapeData->GetStrokeStyle(strokeStyleIdx, &stroke);
        fill = stroke.pFill;
    }
    return fill;
}
}}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_getComplexFill

// @f4 0x1421dea40  Scaleform/render/Render_ShapeMeshProvider.cpp:1635
namespace ns_Scaleform_Render_ShapeMeshProvider_getMorphMatrix {
namespace Scaleform {
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

private:
    unsigned RefCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template<class T> class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

private:
    T* pObject;
};

template<class T> struct ShapeArray {
    T* Data;
    size_t Size;
    size_t Capacity;
};

namespace Render {
template<class T> class Matrix2x4Data {
public:
    T M[2][4];
};

template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() {
        this->M[0][0] = 1;
        this->M[0][1] = 0;
        this->M[0][2] = 0;
        this->M[0][3] = 0;
        this->M[1][0] = 0;
        this->M[1][1] = 1;
        this->M[1][2] = 0;
        this->M[1][3] = 0;
    }

    Matrix2x4(const Matrix2x4& src) {
        this->M[0][0] = src.M[0][0];
        this->M[0][1] = src.M[0][1];
        this->M[0][2] = src.M[0][2];
        this->M[0][3] = src.M[0][3];
        this->M[1][0] = src.M[1][0];
        this->M[1][1] = src.M[1][1];
        this->M[1][2] = src.M[1][2];
        this->M[1][3] = src.M[1][3];
    }
};

class ComplexFill : public RefCountVImpl {
    unsigned char ResourceState[0x10];
public:
    Matrix2x4<float> ImageMatrix;
};

class DashArray : public RefCountVImpl {};

struct FillStyleType {
    unsigned Color;
    Ptr<ComplexFill> pFill;
};

struct StrokeStyleType {
    float Width;
    float Units;
    unsigned Flags;
    float Miter;
    unsigned Color;
    Ptr<ComplexFill> pFill;
    Ptr<DashArray> pDashes;
};

class ShapeDataInterface : public RefCountVImpl {
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned index, FillStyleType* style) const;
    virtual void GetStrokeStyle(unsigned index, StrokeStyleType* style) const;
};

struct MorphShapeData : RefCountVImpl {
public:
    Ptr<ShapeDataInterface> pShape2;
};

class ShapeMeshProvider {
    struct DrawLayerType {
        unsigned StartPos;
        unsigned FillToStyleTable;
        unsigned FillCount;
        unsigned StrokeStyle;
        unsigned Image9GridType;
    };

    unsigned char MeshProviderState[0x28];
    ShapeArray<DrawLayerType> DrawLayers;
    ShapeArray<unsigned> FillToStyleTable;
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;

    Matrix2x4<float> getMorphMatrix(unsigned drawLayer, unsigned fillIndex) const;
};

// src: PC_PDB_2019 0x1421dea40
Matrix2x4<float> ShapeMeshProvider::getMorphMatrix(unsigned drawLayer, unsigned fillIndex) const {
    unsigned strokeStyle = DrawLayers.Data[drawLayer].StrokeStyle;
    if (!strokeStyle) {
        unsigned styleIndex = FillToStyleTable.Data[DrawLayers.Data[drawLayer].FillToStyleTable + fillIndex];
        FillStyleType fillStyle;
        pMorphData->pShape2->GetFillStyle(styleIndex, &fillStyle);
        return fillStyle.pFill->ImageMatrix;
    }

    StrokeStyleType stroke;
    pMorphData->pShape2->GetStrokeStyle(strokeStyle, &stroke);
    if (stroke.pFill)
        return stroke.pFill->ImageMatrix;
    return Matrix2x4<float>();
}
}
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_getMorphMatrix
