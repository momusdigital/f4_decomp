// Functions of Scaleform/render/Render_TextMeshProvider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142468900  Scaleform/kernel/sf_alg.h:171
namespace ns_Scaleform_Alg_QuickSortSliced_TmpTextMeshEntry {
namespace Scaleform {
namespace Alg {

struct TmpTextMeshEntry {
    uint16_t unk00;
    uint16_t unk02;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

template <class T, int PageSh>
struct ArrayPaged {
    enum {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    T** Pages;

    T& operator[](size_t i) {
        return Pages[i >> PageShift][i & PageMask];
    }
};

struct CmpEntries {
    bool operator()(const TmpTextMeshEntry& a, const TmpTextMeshEntry& b) const {
        if (a.unk00 != b.unk00) return a.unk00 < b.unk00;
        if (a.unk10 != b.unk10) return a.unk10 < b.unk10;
        return a.unk04 < b.unk04;
    }
};

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x142468900
void QuickSortSliced(
    ArrayPaged<TmpTextMeshEntry, 6>& arr,
    size_t start,
    size_t end,
    CmpEntries less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace ns_Scaleform_Alg_QuickSortSliced_TmpTextMeshEntry

// @f4 0x14246b9c0  Scaleform/render/Render_TextMeshProvider.cpp:126
namespace ns_Scaleform_Render_VectorGlyphShape_GetData {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14246b9c0
extern "C" float floorf(float x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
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
class MemoryHeap;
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
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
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
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
    };
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
    struct ArrayType
    {
    };
private:
    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};
template<class T> class ArrayMatrix
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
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
    static Matrix2x4    Identity;
    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
    inline Matrix2x4    GetInverse() const;
    inline void			Transform(T* x, T* y) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline Matrix2x4<T>       Matrix2x4<T>::GetInverse() const
{
    Matrix2x4<T> m;
    m.SetInverse( *this );
    return m;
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
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
class HAL;
class ThreadCommandQueue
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
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
class FontCacheHandle;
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
namespace MatrixPoolImpl {
    class HMatrix;
    class MatrixPool;
}
    using MatrixPoolImpl::MatrixPool;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
};
}}}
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
}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
struct VertexXY16iCF32
{
    SInt16  x,y;
    UInt32  Color;
    UInt8   Scaleform_Render_Factors[4];
    static VertexFormat  Scaleform_Render_VertexXY16iCF32_Format;
};
}}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
    float      Epsilon;
    float      CurveTolerance;
    float      CollinearityTolerance;
    float      IntersectionEpsilon;
    float      FillLowerScale;
    float      FillUpperScale;
    float      FillAliasedLowerScale;
    float      FillAliasedUpperScale;
    float      StrokeLowerScale;
    float      StrokeUpperScale;
    float      HintedStrokeLowerScale;
    float      HintedStrokeUpperScale;
    float      Scale9LowerScale;
    float      Scale9UpperScale;
    float      EdgeAAScale;
    float      MorphTolerance;
    float      MinDet3D;
    float      MinScale3D;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
    };
    List<ContextNode>   ActiveContextSet;
    ThreadCommandQueue* pRTCommandQueue;
    class ServiceCommand : public ThreadCommand
    {
        RenderNotify* pNotify;
    };
    ServiceCommand ServiceCommandInstance;
    virtual void    ServiceQueues();
};
class Context
{
public:
    typedef ContextImpl::RenderNotify   RenderNotify;
};
}}}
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
class Renderer2DImpl;
class VertexOutput;
class MeshBase;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
    UPInt       StagingBufferSize;
    UPInt       StagingBufferOffset;
    UPInt       StagingBufferIndexOffset;
    unsigned    PinCount;
    unsigned    VertexCount;
    unsigned    IndexCount;
    virtual ~MeshStagingNode() ;
};
struct Scale9GridData : public RefCountBase<Scale9GridData, Stat_Default_Mem>
{
};
class MeshProvider
{
public:
    virtual bool    GetData(MeshBase *mesh, VertexOutput* out,
        unsigned meshGenFlags) = 0;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
    Renderer2DImpl* pRenderer2D;
    Ptr<MeshProvider>   pProvider;
    Ptr<Scale9GridData> pScale9Grid;
    Matrix2F    ViewMatrix;
public:
    Renderer2DImpl* GetRenderer()     const { return pRenderer2D; }
    const Matrix2F& GetViewMatrix()   const { return ViewMatrix; }
};
class VertexOutput
{
public:
    virtual ~VertexOutput() ;
    struct Fill
    {
        unsigned            VertexCount;
        unsigned            IndexCount;
        const VertexFormat* pFormat;
        unsigned            FillIndex0, FillIndex1;
        unsigned            MergeFlags;
        unsigned            MeshIndex;
    };
    virtual bool    BeginOutput(const Fill* fills, unsigned fillCount,
                                const Matrix2F& vertexMatrix = Matrix2F::Identity) = 0;
    virtual void    EndOutput() = 0;
    virtual void    SetVertices(unsigned fillIndex, unsigned vertexOffset,
                                void* pvertices, unsigned vertexCount) = 0;
    virtual void    SetIndices(unsigned fillIndex, unsigned indexOffset,
                               UInt16* pindices, unsigned indexCount) = 0;
};
enum MeshGenFlags
{
    Mesh_EdgeAA       = 0x0001,
    Mesh_Mask         = 0x0002,
    Mesh_Scale9       = 0x0008,
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
class GlyphShape : public ShapeDataPacked<ArrayLH_POD<UByte> >
{
};
}}
namespace Scaleform { namespace Render {
inline unsigned TessGetAlpha(unsigned flags)         { return (flags     ) & 3; }
inline unsigned TessGetFactor(unsigned flags)        { return (flags >> 2) & 3; }
struct TessMesh
{
    unsigned Style1;
    unsigned Style2;
    unsigned Flags1;
    unsigned Flags2;
    unsigned StartVertex;
    unsigned VertexCount;
};
struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
};
struct VertexBasic
{
};
struct PathBasic
{
};
class TessBase
{
public:
    virtual ~TessBase() ;
    virtual void        Clear() = 0;
    virtual CoordType   GetLastX() const = 0;
    virtual CoordType   GetLastY() const = 0;
    virtual void        AddVertex(CoordType x, CoordType y) = 0;
    virtual void        ClosePath() = 0;
    virtual void        FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                     bool leftComplex, bool rightComplex) = 0;
    virtual void        Transform(const Matrix2F& m) = 0;
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2) = 0;
    virtual unsigned    GetVertexCount() const = 0;
    virtual unsigned    GetMeshCount() const = 0;
};
class VertexPath : public TessBase
{
public:
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount() const ;
    virtual unsigned    GetMeshVertexCount(unsigned) const ;
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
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
struct VectorGlyphKey
{
    FontCacheHandle* pFont;
    UInt16           GlyphIndex;
};
struct VectorGlyphShape : public MeshProvider_KeySupport, public ListNode<VectorGlyphShape>
{
    VectorGlyphKey      Key;
    Ptr<GlyphShape>     pShape;
    virtual bool    GetData(MeshBase *mesh, VertexOutput* out, unsigned meshGenFlags);
    bool generateNullVectorMesh(VertexOutput* verOut);
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
enum HALNotifyType
{
    HAL_Initialize,
    HAL_Shutdown,
    HAL_PrepareForReset,
    HAL_RestoreAfterReset,
    HAL_FinalPassBegin,
};
class HALNotify : public ListNode<HALNotify>
{
public:
    virtual void OnHALEvent(HALNotifyType type) = 0;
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
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool) ;
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount() const ;
    virtual unsigned    GetMeshVertexCount(unsigned) const ;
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
    struct PathType
    {
    };
    struct SortedPathType
    {
    };
public:
    struct VertexType
    {
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        FinalizePath(unsigned closeFlag, unsigned, bool, bool);
    virtual void        ClosePath() ;
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount() const ;
    virtual unsigned    GetMeshVertexCount(unsigned) const ;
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
void TessellateQuadCurve(TessBase* con, const ToleranceParams& param,
                         CoordType x2, CoordType y2,
                         CoordType x3, CoordType y3);
void TessellateCubicCurve(TessBase* con, const ToleranceParams& param,
                          CoordType x2, CoordType y2,
                          CoordType x3, CoordType y3,
                          CoordType x4, CoordType y4);
}}
namespace Scaleform { namespace Render {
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
    };
    struct MonoVertexType
    {
    };
    struct TriangleType
    {
    };
private:
    struct PathType
    {
    };
    struct EdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct BaseLineType
    {
    };
    struct MonotoneType
    {
    };
    struct ScanChainType
    {
    };
    struct PendingEndType
    {
    };
    struct EdgeAAType
    {
    };
    struct TmpEdgeAAType
    {
    };
    struct InnerQuadType
    {
    };
    struct OuterEdgeType
    {
    };
    struct StrokerEdgeType
    {
    };
    struct StarVertexType
    {
    };
public:
    void        SetFillRule(FillRuleType f);
    void        SetEdgeAAWidth(CoordType w);
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                     bool leftComplex, bool rightComplex);
    void        Tessellate(bool autoSplitMeshes=false);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetMeshCount() const                        ;
    virtual unsigned    GetMeshVertexCount(unsigned meshIdx)  const ;
    virtual unsigned    GetMeshTriangleCount(unsigned meshIdx) const ;
    virtual void        GetMesh(unsigned meshIdx, TessMesh* mesh) const;
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const;
    virtual void        GetTrianglesI16(unsigned meshIdx, UInt16* idx, unsigned start, unsigned num) const;
    unsigned            GetVertexCount()  const ;
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    typedef ArrayPaged<MonoVertexType*, 4, 8>  ChainVertexArray;
    typedef ArrayJagged<TriangleType, 4, 16>   TriangleArray;
    typedef ArrayUnsafe<EdgeAAType>            EdgeFanArray;
    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        InvasiveMerge;
    ArrayUnsafe<UInt32>                         ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    SrcVertexArray                              SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;
    ChainPtrArray                               ActiveChains;
    ChainPtrArray                               InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;
    ArrayUnsafe<int>                            StyleCounts;
    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;
    ScanChainArray                              ChainsBelow;
    ScanChainArray                              ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    PendingEndArray                             PendingEnds;
    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    MeshVertexArray                             MeshVertices;
    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    TriangleArray                               MeshTriangles;
    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;
    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    ChainVertexArray                            LeftChain;
    ChainVertexArray                            RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    EdgeFanArray                                EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;
    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;
    ArrayPaged<StarVertexType, 4, 16>           StarVertices;
    int                                         FakeVar;
};
}}
namespace Scaleform { namespace Render {
class StrokerAA : public StrokerTypes, public TessBase
{
public:
    struct VertexType
    {
    };
    struct TriangleType
    {
    };
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount()   const ;
    virtual unsigned    GetMeshVertexCount(unsigned)  const ;
private:
    LineJoinType                    LineJoin;
    LineCapType                     StartLineCap;
    LineCapType                     EndLineCap;
    CoordType                       MiterLimit;
    unsigned                        StyleLeft;
    unsigned                        StyleRight;
    CoordType                       WidthLeft;
    CoordType                       WidthRight;
    CoordType                       AaWidthLeft;
    CoordType                       AaWidthRight;
    CoordType                       Tolerance;
    CoordType                       IntersectionEpsilon;
    bool                            Closed;
    StrokePath                      Path;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayPaged<TriangleType, 4, 16> Triangles;
    unsigned                        SolidL;
    unsigned                        SolidR;
    unsigned                        TotalL;
    unsigned                        TotalR;
    CoordType                       MinX;
    CoordType                       MinY;
    CoordType                       MaxX;
};
}}
namespace Scaleform { namespace Render {
class Hairliner : public TessBase
{
public:
    struct SrcVertexType
    {
    };
    struct OutVertexType
    {
    };
    struct TriangleType
    {
    };
private:
    struct PathType
    {
    };
    struct SrcEdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct HorizontalEdgeType
    {
    };
    struct FanEdgeType
    {
    };
public:
    virtual void Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount()   const ;
    virtual unsigned    GetMeshVertexCount(unsigned)  const ;
private:
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    LinearHeap*                             pHeap;
    CoordType                               Epsilon;
    CoordType                               IntersectionEpsilon;
    CoordType                               Width;
    ArrayPaged<PathType, 4, 4>              Paths;
    SrcVertexArray                          SrcVertices;
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    ArrayPaged<TriangleType, 4, 16>         Triangles;
    unsigned                                LastVertex;
    ArrayPaged<SrcEdgeType, 4, 16>          SrcEdges;
    ArrayPaged<MonoChainType, 4, 8>         MonoChains;
    ChainPtrArray                           MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>             Scanbeams;
    ArrayPaged<HorizontalEdgeType, 2, 4>    HorizontalEdges;
    unsigned                                StartHorizontals;
    unsigned                                NumHorizontals;
    CoordType                               LastX;
    CoordType                               LastY;
    CoordType                               MinX;
    CoordType                               MinY;
    CoordType                               MaxX;
    ChainPtrArray                           ActiveChains;
    ChainPtrArray                           ChainsAtBottom;
    ArrayPaged<unsigned, 4, 16>             ValidChains;
    ArrayPaged<IntersectionType, 4, 4>      Intersections;
    ArrayPaged<unsigned, 4, 16>             ContourNodes;
    ArrayPaged<FanEdgeType, 4, 16>          FanEdges;
};
}}
namespace Scaleform { namespace Render {
struct MeshGenerator
{
    LinearHeap      Heap1;
    LinearHeap      Heap2;
    LinearHeap      Heap3;
    LinearHeap      Heap4;
    Tessellator     mTess;
    Stroker         mStroker;
    StrokeSorter    mStrokeSorter;
    Hairliner       mHairliner;
    StrokerAA       mStrokerAA;
    void Clear();
};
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
class Renderer2DImpl : public NewOverrideBase<StatRender_Mem>,
                       public Context::RenderNotify, public HALNotify
{
    Ptr<HAL>                pHal;
    MeshGenerator           MeshGen;
    StrokeGenerator         StrokeGen;
    ToleranceParams         Tolerances;
public:
    MeshGenerator*          GetMeshGen()          { return &MeshGen; }
    const ToleranceParams&  GetToleranceParams() const { return Tolerances; }
};
extern const UInt8 Scaleform_Render_Factors[4];
}}
namespace Scaleform { namespace Render {
bool VectorGlyphShape::GetData(MeshBase *mesh, VertexOutput* verOut, unsigned meshGenFlags)
{
    Renderer2DImpl* ren = mesh->GetRenderer();
    const Matrix2F& mtx = mesh->GetViewMatrix();
    enum { VerBufSize = 128, TriBufSize = 128 };
    VertexXY16iCF32     meshVerC[VerBufSize];
    TessVertex          tessVer[VerBufSize];
    UInt16              tri[TriBufSize * 3];
    TessMesh            tessMesh;
    if (pShape->IsEmpty())
        return generateNullVectorMesh(verOut);
    MeshGenerator* gen = ren->GetMeshGen();
    gen->Clear();
    ToleranceParams param = ren->GetToleranceParams();
    param.CurveTolerance *= 2;
    param.CollinearityTolerance *= 2;
    bool edgeAA = ((meshGenFlags & Mesh_EdgeAA) != 0 && (meshGenFlags & Mesh_Mask) == 0);
    gen->mTess.SetEdgeAAWidth(edgeAA ? param.EdgeAAScale * 0.5f : 0.0f);
    gen->mTess.SetFillRule(Tessellator::FillNonZero);
    ShapePosInfo pos1(pShape->GetStartingPos());
    ShapePathType pathType;
    PathEdgeType pathEdge;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    Matrix2F m2 = mtx;
    while((pathType = pShape->ReadPathInfo(&pos1, coord, styles)) != Shape_EndShape)
    {
        if (!first && pathType == Shape_NewLayer)
            break;
        first = false;
        if (styles[0] != styles[1])
        {
            m2.Transform(&coord[0], &coord[1]);
            gen->mTess.AddVertex(coord[0], coord[1]);
            while((pathEdge = pShape->ReadEdge(&pos1, coord)) != Edge_EndPath)
            {
                if (pathEdge == Edge_LineTo)
                {
                    m2.Transform(&coord[0], &coord[1]);
                    gen->mTess.AddVertex(coord[0], coord[1]);
                }
                else
                if (pathEdge == Edge_QuadTo)
                {
                    m2.Transform(&coord[0], &coord[1]);
                    m2.Transform(&coord[2], &coord[3]);
                    TessellateQuadCurve(&gen->mTess, param, coord[0], coord[1], coord[2], coord[3]);
                }
                else
                if (pathEdge == Edge_CubicTo)
                {
                    m2.Transform(&coord[0], &coord[1]);
                    m2.Transform(&coord[2], &coord[3]);
                    m2.Transform(&coord[4], &coord[5]);
                    TessellateCubicCurve(&gen->mTess, param, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5]);
                }
            }
            gen->mTess.FinalizePath(1, 0, false, false);
        }
        else
        {
            pShape->SkipPathData(&pos1);
        }
    }
    gen->mTess.Tessellate(false);
    bool ret = true;
    if (gen->mTess.GetMeshCount() && gen->mTess.GetVertexCount())
    {
        gen->mTess.Transform(mtx.GetInverse());
        Matrix m16i = gen->mTess.StretchTo(-32768+4, -32768+4, 32768-4, 32768-4);
        VertexOutput::Fill vfill;
        vfill.VertexCount = gen->mTess.GetMeshVertexCount(0);
        vfill.IndexCount  = gen->mTess.GetMeshTriangleCount(0) * 3;
        vfill.pFormat     = &VertexXY16iCF32::Scaleform_Render_VertexXY16iCF32_Format;
        vfill.FillIndex0  = 0;
        vfill.FillIndex1  = 0;
        vfill.MergeFlags  = 0;
        vfill.MeshIndex   = 0;
        ret = verOut->BeginOutput(&vfill, 1, m16i);
        if (ret)
        {
            gen->mTess.GetMesh(0, &tessMesh);
            unsigned start = 0;
            unsigned retVer;
            while((retVer = gen->mTess.GetVertices(&tessMesh, tessVer, VerBufSize)) > 0)
            {
                unsigned j;
                for(j = 0; j < retVer; ++j)
                {
                    const TessVertex& tv = tessVer[j];
                    VertexXY16iCF32&  mv = meshVerC[j];
                    mv.x = (SInt16)floorf((tv.x < 0) ? tv.x-0.5f : tv.x+0.5f);
                    mv.y = (SInt16)floorf((tv.y < 0) ? tv.y-0.5f : tv.y+0.5f);
                    mv.Color = 0xFFFFFFFF;
                    mv.Scaleform_Render_Factors[0] = Scaleform_Render_Factors[TessGetAlpha(tv.Flags)];
                    mv.Scaleform_Render_Factors[1] = Scaleform_Render_Factors[TessGetFactor(tv.Flags)];
                }
                verOut->SetVertices(0, start, meshVerC, retVer);
                start += retVer;
            }
            start = 0;
            unsigned nTri = gen->mTess.GetMeshTriangleCount(vfill.MeshIndex);
            while (start < nTri)
            {
                unsigned retTri = TriBufSize;
                if (start + retTri > nTri)
                {
                    retTri = nTri - start;
                    if (retTri == 0) break;
                }
                gen->mTess.GetTrianglesI16(vfill.MeshIndex, tri, start, retTri);
                verOut->SetIndices(0, start*3, tri, retTri*3);
                start += retTri;
            }
            verOut->EndOutput();
        }
    }
    else
        ret = generateNullVectorMesh(verOut);
    gen->Clear();
    return ret;
}
}}
}   // namespace ns_Scaleform_Render_VectorGlyphShape_GetData

// @f4 0x14246f270  Scaleform/render/Render_TextMeshProvider.cpp:1613
namespace ns_Scaleform_Render_TextMeshProvider_calcHeightRatio {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14246f270

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
}}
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
    inline Rect(T w, T h)                                  { SetRect(w, h); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(T w, T h)                                { SetRect(0, 0, w, h); }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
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
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4(const Matrix2x4 &m);
    inline Matrix2x4(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    inline void        SetMatrix(const Matrix2x4 &m);
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
     Matrix2x4&  Append        (const Matrix2x4& m);
    Matrix2x4& SetParlToParl(const T* src, const T* dst);
    Matrix2x4& SetRectToParl(T x1, T y1, T x2, T y2,
                            const T* parl);
    inline Matrix2x4&      Invert();
     T       GetMaxScale() const;
    inline void			Transform2x2(T* x, T* y) const;
private:
	static float _sqrt(float arg)
	{
		return sqrtf(arg);
	}
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
{
    SetMatrix(v0,v1,v2,v3,v4,v5,v6,v7);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty)
{
    M[0][0] = v0_Sx;
    M[0][1] = v1_ShX;
    M[0][2] = v2_0;
    M[0][3] = v3_Tx;
    M[1][0] = v4_Shy;
    M[1][1] = v5_Sy;
    M[1][2] = v6_0;
    M[1][3] = v7_Ty;
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::Invert()
{
    SetInverse( Matrix2x4<T>(*this) );
    return *this;
}
template<typename T>
inline void Matrix2x4<T>::Transform2x2(T* x, T* y) const
{
    T tx = *x;
    T ty = *y;
    *x = M[0][0] * tx + M[0][1] * ty;
    *y = M[1][0] * tx + M[1][1] * ty;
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
void    Matrix2x4<T>::SetInverse(const Matrix2x4& m)
{
    T   det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0.0f)
    {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    }
    else
    {
        T   invDet = 1.0f / det;
        M[0][0] =  m.M[1][1] * invDet;
        M[1][1] =  m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}
template<typename T>
T   Matrix2x4<T>::GetMaxScale() const
{
    T   basis0Length2 = M[0][0] * M[0][0] + M[1][0] * M[1][0];
    T   basis1Length2 = M[0][1] * M[0][1] + M[1][1] * M[1][1];
    T   maxLength2 = Alg::Max<T>(basis0Length2, basis1Length2);
    return _sqrt(maxLength2);
}
template<typename T>
Matrix2x4<T>& Matrix2x4<T>::SetParlToParl(const T* src, const T* dst)
{
    SetMatrix(src[2] - src[0], src[4] - src[0],  0, src[0],
              src[3] - src[1], src[5] - src[1], 0, src[1]);
    Matrix2x4 d(dst[2] - dst[0], dst[4] - dst[0], 0, dst[0],
                dst[3] - dst[1], dst[5] - dst[1], 0, dst[1]);
    Invert();
    Append(d);
    return *this;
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
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum FormatBits
    {
        Has_Cxform          = 1 << Element_Cxform,
        Has_T0              = 1 << Element_T0,
        Has_T1              = 1 << Element_T1,
        Has_UserData        = 1 << Element_UserData,
        Has_3D              = 1 << Element_Matrix,
        Has_2D              = 0,
        Has_T0_T1           = Has_T0 | Has_T1,
        Has_Cxform_T0       = Has_Cxform | Has_T0,
        Has_Cxform_T0_T1    = Has_Cxform | Has_T0 | Has_T1,
        Has_Cxform_3D       = Has_Cxform | Has_3D,
        Has_Cxform_T0_3D    = Has_Cxform | Has_T0 | Has_3D,
        Has_Cxform_T0_T1_3D = Has_Cxform | Has_T0 | Has_T1 | Has_3D,
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
        UByte Offsets[Element_Last_Index+1];
    };
    static ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Has_TableSize];
};
struct EntryHandle
{
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline Matrix2F* GetMatrixPtr();
    inline unsigned  GetFormatBits() const;
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;
    UByte*       GetDataStart()
    { return ((UByte*)this + Pool_DataUnitSize); }
    void*       GetData(ElementIndex index)
    { return (GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize); }
    Matrix2F*   GetMatrixPtr()      { return (Matrix2F*)GetData(Element_Matrix); }
    const ElementsInfo& GetElementInfo() const
    { return Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & Has_TableMask]; }
    unsigned GetFormatBits() const { return (unsigned)Format; }
};
inline Matrix2F* EntryHandle::GetMatrixPtr()        { return pHeader->GetMatrixPtr(); }
inline unsigned  EntryHandle::GetFormatBits() const
{ return pHeader->GetFormatBits(); }
class HMatrix : public HMatrixConstants
{
    EntryHandle *pHandle;
public:
    const Matrix2F& GetMatrix2D() const
    {
        return *pHandle->GetMatrixPtr();
    }
    unsigned  GetFormatBits() const
    {
        return pHandle->GetFormatBits();
    }
    bool Has3D() const { return (GetFormatBits() & Has_3D) != 0; }
};
}}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    void TransformHomogeneousAndScaleCorners(const Rect<T>& bounds, T sx, T sy, T* dest) const;
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline CoordType Distance(CoordType x1, CoordType y1,
                          CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
inline CoordType LinePointDistance(CoordType x1, CoordType y1,
                                   CoordType x2, CoordType y2,
                                   CoordType x,  CoordType y)
{
    CoordType dx = x2-x1;
    CoordType dy = y2-y1;
    CoordType d = sqrtf(dx * dx + dy * dy);
    if(d == 0)
    {
        return Distance(x1, y1, x, y);
    }
    return ((x - x2) * dy - (y - y2) * dx) / d;
}
}}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
private:
    static float calcHeightRatio(const HMatrix& m, const Matrix4F& m4, const Viewport& vp);
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
};
}}
namespace Scaleform { namespace Render {
float TextMeshProvider::calcHeightRatio(const HMatrix& m, const Matrix4F& m4, const Viewport& vp)
{
    Matrix2F matrix = m.GetMatrix2D();
    float hr;
    if (m.Has3D())
    {
        RectF bounds(1,1);
        __declspec(align(16)) float coord[8];
        m4.TransformHomogeneousAndScaleCorners(bounds, (float)vp.Width, (float)vp.Height, coord);
        matrix.SetRectToParl(0, 0, 1, 1, coord);
        hr = matrix.GetMaxScale();
        return (hr < 1e-5f) ? 1e-5f : hr;
    }
    float x01=0, y01=1, x10=1, y10=0;
    matrix.Transform2x2(&x01, &y01);
    matrix.Transform2x2(&x10, &y10);
    hr = fabsf(Math2D::LinePointDistance(0, 0, x10, y10, x01, y01));
    return (hr < 1e-8f) ? 1e-8f : hr;
}
}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_calcHeightRatio

// @f4 0x14246fb30  Scaleform/render/Render_TextMeshProvider.cpp:924
namespace ns_Scaleform_Render_TextMeshProvider_generateImageMesh {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14246fb30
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
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap*  __stdcall GetGlobalHeap()                 ;
};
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
public:
    virtual void      AddRef();
    virtual void      Release();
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
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
};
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
    inline void SetRect(T x, T y, const Size<T> &sz)             { SetRect(x, y, x+sz.Width, y+sz.Height); }
    inline void SetRect(const Point<T> &tl, const Size<T> &sz)   { SetRect(tl.x, tl.y, sz); }
    inline void Clear()    { SetRect(Point<T>(0,0),Size<T>(0,0)); }
    inline bool IsEmpty() const    { return (x1 >= x2) || (y1 >= y2); }
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
    inline Rect<T>& Offset(T x, T y)              { x1+=x; x2+=x; y1+=y; y2+=y; return *this; }
    inline Rect<T>& Offset(const Point<T> &pt)    { return Offset(pt.x, pt.y); }
    inline Rect<T>& Intersect(T l, T t, T r, T b);
    inline Rect<T>& Intersect(const Rect<T> &r)      { return Intersect(r.x1,r.y1,r.x2,r.y2); }
    inline bool Intersects(const Rect<T> &r) const;
    inline const Rect<T>& operator += (const Point<T> &pt) { return Offset(pt); }
    inline bool operator != (const Rect<T> &r) const       { return ((x1!=r.x1)||(x2!=r.x2)||(y1!=r.y1)||(y2!=r.y2) ); }
};
template <class T>
inline Rect<T>& Rect<T>::Intersect(T left, T top, T right, T bottom)
{
    Rect<T> r (left, top, right, bottom);
    if (!Intersects(r))
    {
        Clear();
        return *this;
    }
    x1 = (x1>r.x1) ? x1    : r.x1;
    x2 = (x2>r.x2) ? r.x2  : x2;
    y1 = (y1>r.y1) ? y1    : r.y1;
    y2 = (y2>r.y2) ? r.y2  : y2;
    return *this;
}
template <class T>
inline bool    Rect<T>::Intersects(const Rect<T> &r) const
{
    if ( (y2>=r.y1)&&(r.y2>=y1) )
        if ( (r.x2>=x1)&&(x2>=r.x1) )
            return 1;
    return 0;
}
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    static Matrix2x4    Scaleform_Render_Matrix2x4_float_Identity;
    enum NoInitType { NoInit };
    inline Matrix2x4(NoInitType) {  }
    inline void			Transform(T* x, T* y) const;
};
template<typename T>
inline void Matrix2x4<T>::Transform(T* x, T* y) const
{
    T tx = *x;
    T ty = *y;
    *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
    *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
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
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
class TextureManager;
class HAL;
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
typedef Rect<UInt32> ImageRect;
class Palette
{
};
class ImageData
{
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdate;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
    enum ImageType
    {
        Type_ImageBase,
        Type_Image,
        Type_RawImage,
        Type_GradientImage,
        Type_TextureImage,
        Type_SubImage,
        Type_DrawableImage,
        Type_Other
    };
    virtual ImageType       GetImageType() const  ;
    virtual ImageFormat     GetFormat() const   = 0;
    virtual ImageSize       GetSize() const     = 0;
    virtual ImageRect       GetRect() const ;
    virtual unsigned        GetMipmapCount() const = 0;
    typedef void (__stdcall *  CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size,
                                                  Palette* psrcColorMap, void* arg);
    static void __stdcall  CopyScanlineDefault(UByte* pd, const UByte* ps,
                                                UPInt size, Palette*, void*);
    virtual bool    Decode(ImageData* pdest, CopyScanlineFunc copyScanline = CopyScanlineDefault,
                           void* arg = 0) const;
    virtual Image* GetAsImage() = 0;
    virtual bool IsDelegate() const ;
};
class Image : public ImageBase
{
public:
    virtual Image*          CreateSubImage(const ImageRect& rect,
                                           MemoryHeap* pheap = Memory::GetGlobalHeap());
    virtual unsigned        GetUse() const = 0;
    virtual void            SetMatrix(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual void            GetMatrix(Matrix2F* mat) const;
    virtual void            SetMatrixInverse(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual bool            GetMatrixInverse(Matrix2F* mat) const;
    virtual bool            Map(ImageData* pdata, unsigned levelIndex = 0, unsigned levelCount = 0);
    virtual bool            Unmap() ;
    virtual bool    Update();
    virtual bool   Update(ImageUpdate* pupdate);
    virtual Texture*        GetTexture(TextureManager* pmanager);
    virtual void    GetUVGenMatrix(Matrix2F* mat, TextureManager* manager);
    virtual void    GetUVNormMatrix(Matrix2F* mat, TextureManager* manager);
};
}}
namespace Scaleform { namespace Render {
enum TextLayerType
{
    TextLayer_Background,
    TextLayer_Selection,
    TextLayer_Shadow,
    TextLayer_ShadowText,
    TextLayer_RasterText,
    TextLayer_PackedText,
    TextLayer_PackedDFAText,
    TextLayer_Images,
    TextLayer_Shapes,
    TextLayer_Underline,
    TextLayer_Cursor,
    TextLayer_Mask,
    TextLayer_Shapes_Masked,
    TextLayer_Underline_Masked
};
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
}}}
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
}
namespace Scaleform { namespace Render {
class PrimitiveFillManager;
}}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class RenderNotify
{
};
class Context
{
};
}}}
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
class VertexOutput
{
public:
    virtual ~VertexOutput() ;
    struct Fill
    {
        unsigned            VertexCount;
        unsigned            IndexCount;
        const VertexFormat* pFormat;
        unsigned            FillIndex0, FillIndex1;
        unsigned            MergeFlags;
        unsigned            MeshIndex;
    };
    virtual bool    BeginOutput(const Fill* fills, unsigned fillCount,
                                const Matrix2F& vertexMatrix = Matrix2F::Scaleform_Render_Matrix2x4_float_Identity) = 0;
    virtual void    EndOutput() = 0;
    virtual void    SetVertices(unsigned fillIndex, unsigned vertexOffset,
                                void* pvertices, unsigned vertexCount) = 0;
    virtual void    SetIndices(unsigned fillIndex, unsigned indexOffset,
                               UInt16* pindices, unsigned indexCount) = 0;
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
public:
    virtual ~CacheBase() ;
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
struct TextNotifier;
struct GlyphRasterEnt
{
};
struct GlyphTextureEnt
{
};
struct GlyphVectorEnt
{
};
struct BackgroundEnt
{
};
struct SelectionEnt
{
};
struct UnderlineEnt
{
};
struct TextImageEnt
{
    float   Coord[4];
    Image*  pImage;
};
struct MaskEnt
{
};
union TextEntryUnion
{
    GlyphRasterEnt  RasterData;
    GlyphTextureEnt PackedData;
    GlyphVectorEnt  VectorData;
    BackgroundEnt   BackgroundData;
    SelectionEnt    SelectionData;
    UnderlineEnt    UnderlineData;
    TextImageEnt    ImageData;
    MaskEnt         MaskData;
};
struct TextMeshEntry
{
    UInt16              LayerType;
    UInt32              mColor;
    Ptr<PrimitiveFill>  pFill;
    TextEntryUnion      EntryData;
};
struct TextMeshLayer
{
    TextLayerType           Type;
    unsigned                Start;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
public:
    enum BatchFlags
    {
        BF_Valid           = 0x0001,
        BF_InUseList       = 0x0002,
        BF_InPinList       = 0x0004,
        BF_Clip            = 0x0008,
        BF_Creating        = 0x0010,
        BF_Created         = 0x0020,
        BF_HasVectorGlyphs = 0x0040,
        BF_HasUnderlines   = 0x0080,
        BF_HasMask         = 0x0100,
        BF_DistField       = 0x0200,
    };
private:
    bool clipGlyphRect(RectF& chr, RectF& tex) const;
    bool generateImageMesh (VertexOutput* verOut, const TextMeshLayer& layer);
    GlyphCache*                 pCache;
    unsigned                    Flags;
    ArrayDH_POD<TextNotifier*>  Notifiers;
    ArrayDH    <TextMeshEntry>  Entries;
    RectF                ClipBox;
};
}}
namespace Scaleform { namespace Render {
struct GlyphCacheParams
{
    unsigned TextureWidth;
    unsigned TextureHeight;
    unsigned NumTextures;
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    unsigned TexUpdWidth;
    unsigned TexUpdHeight;
    float    MaxRasterScale;
    unsigned MaxVectorCacheSize;
    float    FauxItalicAngle;
    float    FauxBoldRatio;
    float    OutlineRatio;
    float    ShadowQuality;
};
class GlyphCacheConfig
{
public:
    virtual ~GlyphCacheConfig() ;
};
}}
namespace Scaleform { namespace Render {
class HALNotify : public ListNode<HALNotify>
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    TextureManager*         GetTextureManager()         { return pTexMan; }
private:
    GlyphCacheParams        Param;
    MemoryHeap*             pHeap;
    HAL*                    pRenderer;
    PrimitiveFillManager*   pFillMan;
    TextureManager*         pTexMan;
};
}}
namespace Scaleform { namespace Render {
struct ImageGlyphVertex
{
    float   x,y;
    float   u,v;
    void    Set(float x_, float y_, float u_, float v_)
    {
        x = x_;
        y = y_;
        u = u_;
        v = v_;
    }
    static VertexFormat  Scaleform_Render_ImageGlyphVertex_Format;
};
// @f4-second-body 0x14246f4f0
bool TextMeshProvider::clipGlyphRect(RectF& chr, RectF& tex) const
{
    if (Flags & BF_Clip)
    {
        RectF clippedChr = chr;
        clippedChr.Intersect(ClipBox);
        if (clippedChr.IsEmpty())
        {
            chr = ClipBox;
            chr.x2 = chr.x1; chr.y2 = chr.y1;
            tex.x2 = tex.x1; tex.y2 = tex.y1;
            return false;
        }
        if (clippedChr != chr)
        {
            RectF clippedTex = tex;
            if (chr.x1 != clippedChr.x1)
                clippedTex.x1 = tex.x1 + (clippedChr.x1 - chr.x1) * tex.Width() / chr.Width();
            if (chr.y1 != clippedChr.y1)
                clippedTex.y1 = tex.y1 + (clippedChr.y1 - chr.y1) * tex.Height() / chr.Height();
            if (chr.x2 != clippedChr.x2)
                clippedTex.x2 = tex.x2 - (chr.x2 - clippedChr.x2) * tex.Width() / chr.Width();
            if (chr.y2 != clippedChr.y2)
                clippedTex.y2 = tex.y2 - (chr.y2 - clippedChr.y2) * tex.Height() / chr.Height();
            chr = clippedChr;
            tex = clippedTex;
        }
    }
    return true;
}
bool TextMeshProvider::generateImageMesh(VertexOutput* verOut, const TextMeshLayer& layer)
{
    ImageGlyphVertex ver[4];
    UInt16 idx[6] = {0,1,2,0,2,3};
    VertexOutput::Fill vfill = { 4, 6, &ImageGlyphVertex::Scaleform_Render_ImageGlyphVertex_Format, 0, 0, 0 };
    const TextImageEnt& ent = Entries[layer.Start].EntryData.ImageData;
    Image* img = ent.pImage;
    Matrix2F uvGenMatrix(Matrix2F::NoInit);
    img->GetUVNormMatrix(&uvGenMatrix, pCache->GetTextureManager());
    float x0 = ent.Coord[0];
    float y0 = ent.Coord[1];
    RectF chr(0, 0, ent.Coord[2] - x0, ent.Coord[3] - y0);
    uvGenMatrix.Transform(&chr.x1, &chr.y1);
    uvGenMatrix.Transform(&chr.x2, &chr.y2);
    chr += PointF(x0, y0);
    RectF tex(0, 0, 1, 1);
    uvGenMatrix.Transform(&tex.x1, &tex.y1);
    uvGenMatrix.Transform(&tex.x2, &tex.y2);
    clipGlyphRect(chr, tex);
    ver[0].Set(chr.x1, chr.y1, tex.x1, tex.y1);
    ver[1].Set(chr.x2, chr.y1, tex.x2, tex.y1);
    ver[2].Set(chr.x2, chr.y2, tex.x2, tex.y2);
    ver[3].Set(chr.x1, chr.y2, tex.x1, tex.y2);
    if (!verOut->BeginOutput(&vfill, 1))
        return false;
    verOut->SetVertices(0, 0, ver, 4);
    verOut->SetIndices(0, 0, idx, 6);
    verOut->EndOutput();
    return true;
}
}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_generateImageMesh

// @f4 0x14246fe20  Scaleform/render/Render_TextMeshProvider.cpp:1145
namespace ns_Scaleform_Render_TextMeshProvider_generateMask {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14246fe20
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    static Matrix2x4    Identity;
    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4 &m);
    inline Matrix2x4(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    inline void        SetMatrix(const Matrix2x4 &m);
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
     Matrix2x4&  Append        (const Matrix2x4& m);
    Matrix2x4& SetParlToParl(const T* src, const T* dst);
    Matrix2x4& SetRectToRect(T srcX1, T srcY1, T srcX2, T srcY2,
                            T dstX1, T dstY1, T dstX2, T dstY2);
    inline Matrix2x4&      Invert();
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
{
    SetMatrix(v0,v1,v2,v3,v4,v5,v6,v7);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty)
{
    M[0][0] = v0_Sx;
    M[0][1] = v1_ShX;
    M[0][2] = v2_0;
    M[0][3] = v3_Tx;
    M[1][0] = v4_Shy;
    M[1][1] = v5_Sy;
    M[1][2] = v6_0;
    M[1][3] = v7_Ty;
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::Invert()
{
    SetInverse( Matrix2x4<T>(*this) );
    return *this;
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
void    Matrix2x4<T>::SetInverse(const Matrix2x4& m)
{
    T   det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0.0f)
    {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    }
    else
    {
        T   invDet = 1.0f / det;
        M[0][0] =  m.M[1][1] * invDet;
        M[1][1] =  m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}
template<typename T>
Matrix2x4<T>& Matrix2x4<T>::SetParlToParl(const T* src, const T* dst)
{
    SetMatrix(src[2] - src[0], src[4] - src[0],  0, src[0],
              src[3] - src[1], src[5] - src[1], 0, src[1]);
    Matrix2x4 d(dst[2] - dst[0], dst[4] - dst[0], 0, dst[0],
                dst[3] - dst[1], dst[5] - dst[1], 0, dst[1]);
    Invert();
    Append(d);
    return *this;
}
template<typename T>
Matrix2x4<T>& Matrix2x4<T>::SetRectToRect(T srcX1, T srcY1, T srcX2, T srcY2,
                                          T dstX1, T dstY1, T dstX2, T dstY2)
{
	T src[6];
	T dst[6];
	src[0] = srcX1; src[1] = srcY1;
	src[2] = srcX2; src[3] = srcY1;
	src[4] = srcX2; src[5] = srcY2;
	dst[0] = dstX1; dst[1] = dstY1;
	dst[2] = dstX2; dst[3] = dstY1;
	dst[4] = dstX2; dst[5] = dstY2;
	return SetParlToParl(src, dst);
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >
{
};
}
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
enum TextLayerType
{
    TextLayer_Background,
    TextLayer_Selection,
    TextLayer_Shadow,
    TextLayer_ShadowText,
    TextLayer_RasterText,
    TextLayer_PackedText,
    TextLayer_PackedDFAText,
    TextLayer_Images,
    TextLayer_Shapes,
    TextLayer_Underline,
    TextLayer_Cursor,
    TextLayer_Mask,
    TextLayer_Shapes_Masked,
    TextLayer_Underline_Masked
};
}}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
struct VertexXY16i
{
    SInt16  x,y;
    static VertexFormat  Scaleform_Render_VertexXY16i_Format;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template<class C> struct NonlocalCloneArg;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class RenderNotify
{
};
}}}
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
class VertexOutput
{
public:
    virtual ~VertexOutput() ;
    struct Fill
    {
        unsigned            VertexCount;
        unsigned            IndexCount;
        const VertexFormat* pFormat;
        unsigned            FillIndex0, FillIndex1;
        unsigned            MergeFlags;
        unsigned            MeshIndex;
    };
    virtual bool    BeginOutput(const Fill* fills, unsigned fillCount,
                                const Matrix2F& vertexMatrix = Matrix2F::Identity) = 0;
    virtual void    EndOutput() = 0;
    virtual void    SetVertices(unsigned fillIndex, unsigned vertexOffset,
                                void* pvertices, unsigned vertexCount) = 0;
    virtual void    SetIndices(unsigned fillIndex, unsigned indexOffset,
                               UInt16* pindices, unsigned indexCount) = 0;
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
struct TextNotifier;
struct GlyphRasterEnt
{
};
struct GlyphTextureEnt
{
};
struct GlyphVectorEnt
{
};
struct BackgroundEnt
{
};
struct SelectionEnt
{
};
struct UnderlineEnt
{
};
struct TextImageEnt
{
    float   Coord[4];
    Image*  pImage;
};
struct MaskEnt
{
    float   Coord[4];
};
union TextEntryUnion
{
    GlyphRasterEnt  RasterData;
    GlyphTextureEnt PackedData;
    GlyphVectorEnt  VectorData;
    BackgroundEnt   BackgroundData;
    SelectionEnt    SelectionData;
    UnderlineEnt    UnderlineData;
    TextImageEnt    ImageData;
    MaskEnt         MaskData;
};
struct TextMeshEntry
{
    UInt16              LayerType;
    UInt32              mColor;
    Ptr<PrimitiveFill>  pFill;
    TextEntryUnion      EntryData;
};
struct TextMeshLayer
{
    TextLayerType           Type;
    unsigned                Start;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
private:
    bool generateMask(VertexOutput* verOut, const TextMeshLayer& layer);
    GlyphCache*                 pCache;
    unsigned                    Flags;
    ArrayDH_POD<TextNotifier*>  Notifiers;
    ArrayDH    <TextMeshEntry>  Entries;
};
}}
namespace Scaleform { namespace Render {
bool TextMeshProvider::generateMask(VertexOutput* verOut, const TextMeshLayer& layer)
{
    const MaskEnt& e = Entries[layer.Start].EntryData.MaskData;
    SInt16 coord[4] = { -32768+4, -32768+4, 32768-4, 32768-4 };
    Matrix2F m16i;
    m16i.SetRectToRect(coord[0], coord[1], coord[2], coord[3], e.Coord[0], e.Coord[1], e.Coord[2], e.Coord[3]);
    VertexXY16i ver[4];
    ver[0].x = coord[0];
    ver[0].y = coord[1];
    ver[1].x = coord[2];
    ver[1].y = coord[1];
    ver[2].x = coord[2];
    ver[2].y = coord[3];
    ver[3].x = coord[0];
    ver[3].y = coord[3];
    UInt16 idx[6] = {0,1,2,0,2,3};
    VertexOutput::Fill vfill = { 4, 6, &VertexXY16i::Scaleform_Render_VertexXY16i_Format, 0, 0, 0 };
    if (!verOut->BeginOutput(&vfill, 1, m16i))
        return false;
    verOut->SetVertices(0, 0, ver, 4);
    verOut->SetIndices(0, 0, idx, 6);
    verOut->EndOutput();
    return true;
}
}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_generateMask

// @f4 0x14246ffc0  Scaleform/render/Render_TextMeshProvider.cpp:1177
namespace ns_Scaleform_Render_TextMeshProvider_generateNullVectorMesh {
namespace Scaleform {
namespace Render {

struct VertexFormat;

template <class T> class Matrix2x4 {
    T M[2][4];
};

extern "C" const VertexFormat Scaleform_Render_VertexXY16iCF32_Format;
extern "C" const Matrix2x4<float> Scaleform_Render_Matrix2x4_float_Identity;

struct VectorVertex {
    int16_t X, Y;
    uint32_t Color;
    uint16_t Factors;
};

class VertexOutput {
public:
    struct Fill {
        unsigned VertexCount, IndexCount;
        const VertexFormat* pFormat;
        const void* pFillData;
        const void* pMeshData;
    };

    virtual ~VertexOutput();
    virtual bool BeginOutput(const Fill* fills, unsigned fillCount, const Matrix2x4<float>& vertexMatrix);
    virtual void EndOutput();
    virtual void SetVertices(unsigned fillIndex, unsigned offset, void* vertices, unsigned count);
    virtual void SetIndices(unsigned fillIndex, unsigned offset, uint16_t* indices, unsigned count);
};

class TextMeshProvider {
    bool generateNullVectorMesh(VertexOutput* output);
};

// src: PC_PDB_2019 0x14246ffc0
bool TextMeshProvider::generateNullVectorMesh(VertexOutput* verOut)
{
    VectorVertex ver = {0, 0, 0, 0};
    uint16_t tri[3];
    tri[0] = tri[1] = tri[2] = 0;
    VertexOutput::Fill vfill = {1, 3, &Scaleform_Render_VertexXY16iCF32_Format, nullptr, nullptr};
    if (!verOut->BeginOutput(&vfill, 1, Scaleform_Render_Matrix2x4_float_Identity))
        return false;
    verOut->SetVertices(0, 0, &ver, 1);
    verOut->SetIndices(0, 0, tri, 3);
    verOut->EndOutput();
    return true;
}

}
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_generateNullVectorMesh

// @f4 0x1424700a0  Scaleform/render/Render_TextMeshProvider.cpp:100
namespace ns_Scaleform_Render_VectorGlyphShape_generateNullVectorMesh {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace Scaleform {
namespace Render {

struct VertexFormat;

template <class T> class Matrix2x4 {
    T M[2][4];
};

extern "C" const VertexFormat Scaleform_Render_VertexXY16iCF32_Format;
extern "C" const Matrix2x4<float> Scaleform_Render_Matrix2x4_float_Identity;

struct VectorVertex {
    int16_t X, Y;
    uint32_t Color;
    uint16_t Factors;
};

class VertexOutput {
public:
    struct Fill {
        unsigned VertexCount, IndexCount;
        const VertexFormat* pFormat;
        const void* pFillData;
        const void* pMeshData;
    };

    virtual ~VertexOutput();
    virtual bool BeginOutput(const Fill* fills, unsigned fillCount, const Matrix2x4<float>& vertexMatrix);
    virtual void EndOutput();
    virtual void SetVertices(unsigned fillIndex, unsigned offset, void* vertices, unsigned count);
    virtual void SetIndices(unsigned fillIndex, unsigned offset, uint16_t* indices, unsigned count);
};

class TextMeshProvider {
    bool generateNullVectorMesh(VertexOutput* output);
};

// src: PC_PDB_2019 0x1424700a0
bool TextMeshProvider::generateNullVectorMesh(VertexOutput* verOut)
{
    VectorVertex ver = {0, 0, 0, 0};
    uint16_t tri[3];
    tri[0] = tri[1] = tri[2] = 0;
    VertexOutput::Fill vfill = {1, 3, &Scaleform_Render_VertexXY16iCF32_Format, nullptr, nullptr};
    if (!verOut->BeginOutput(&vfill, 1, Scaleform_Render_Matrix2x4_float_Identity))
        return false;
    verOut->SetVertices(0, 0, &ver, 1);
    verOut->SetIndices(0, 0, tri, 3);
    verOut->EndOutput();
    return true;
}

}
}
}   // namespace ns_Scaleform_Render_VectorGlyphShape_generateNullVectorMesh

// @f4 0x142470180  Scaleform/render/Render_TextMeshProvider.cpp:844
namespace ns_Scaleform_Render_TextMeshProvider_generatePackedMesh {
// src: Scaleform GFx 4.3.28 Src/Render/Render_TextMeshProvider.cpp:843

namespace Scaleform { namespace Render {

typedef uint16_t UInt16;
typedef uint32_t UInt32;

struct VertexFormat;

template<class T> class Point {
public:
    T x, y;
    Point(T px, T py) : x(px), y(py) {}
};
template<class T> class Size {
public:
    T Width, Height;
    Size(T w, T h) : Width(w), Height(h) {}
};

template <class T> class RectData { public: T x1, y1, x2, y2; };
template<> class RectData<float> { public: __declspec(align(16)) float x1; float y1, x2, y2; };

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() { SetRect(0, 0, 0, 0); }
    Rect(const Rect<T>& rc) { SetRect(rc); }
    Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline void SetRect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl.x, tl.y, tl.x + sz.Width, tl.y + sz.Height); }
    inline void Clear() { SetRect(Point<T>(0, 0), Size<T>(0, 0)); }
    inline bool IsEmpty() const { return (x1 >= x2) || (y1 >= y2); }
    inline T Width() const { return x2 - x1; }
    inline T Height() const { return y2 - y1; }
    inline bool Intersects(const Rect<T>& r) const
    {
        if ((y2 >= r.y1) && (r.y2 >= y1))
            if ((r.x2 >= x1) && (x2 >= r.x1))
                return 1;
        return 0;
    }
    inline Rect<T>& Intersect(T left, T top, T right, T bottom)
    {
        Rect<T> r(left, top, right, bottom);
        if (!Intersects(r))
        {
            Clear();
            return *this;
        }
        x1 = (x1 > r.x1) ? x1 : r.x1;
        x2 = (x2 > r.x2) ? r.x2 : x2;
        y1 = (y1 > r.y1) ? y1 : r.y1;
        y2 = (y2 > r.y2) ? r.y2 : y2;
        return *this;
    }
    inline Rect<T>& Intersect(const Rect<T>& r) { return Intersect(r.x1, r.y1, r.x2, r.y2); }
    inline const Rect<T>& operator=(const Rect<T>& r) { SetRect(r); return *this; }
    inline bool operator!=(const Rect<T>& r) const { return ((x1 != r.x1) || (x2 != r.x2) || (y1 != r.y1) || (y2 != r.y2)); }
};

typedef Rect<float> RectF;

class Matrix2F
{
public:
    float M[2][4];
};

extern const Matrix2F Scaleform_Render_Matrix2x4_float_Identity;
extern const VertexFormat Scaleform_Render_RasterGlyphVertex_Format;
extern const VertexFormat Scaleform_Render_ImageGlyphVertex_Format;

enum ImageFormat
{
    Image_None = 0,
    Image_A8 = 9
};

class Image
{
public:
    virtual ~Image();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual ImageFormat GetFormat() const = 0;
};

struct TextureGlyph
{
    uint8_t pad_00[0x10];
    Image* pImage;
    uint8_t pad_18[0x08];
    RectF UvBounds;
};

struct GlyphTextureEnt
{
    float Coord[4];
    const TextureGlyph* pGlyph;
};

struct TextMeshEntry
{
    UInt16 LayerType;
    UInt16 TextureId;
    UInt32 mColor;
    void* pFill;
    GlyphTextureEnt PackedData;
};

struct TextMeshLayer
{
    int Type;
    unsigned Start;
    unsigned Count;
};

struct RasterGlyphVertex
{
    float x, y;
    UInt32 Clr;
    float u, v;

    RasterGlyphVertex() {}
    void Set(float x_, float y_, float u_, float v_, UInt32 color)
    {
        x = x_;
        y = y_;
        u = u_;
        v = v_;
        Clr = color;
    }
};

struct ImageGlyphVertex
{
    float x, y;
    float u, v;

    void Set(float x_, float y_, float u_, float v_)
    {
        x = x_;
        y = y_;
        u = u_;
        v = v_;
    }
};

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
    virtual bool BeginOutput(const Fill* fills, unsigned fillCount,
                             const Matrix2F& vertexMatrix = Scaleform_Render_Matrix2x4_float_Identity) = 0;
    virtual void EndOutput() = 0;
    virtual void SetVertices(unsigned fillIndex, unsigned vertexOffset,
                             void* pvertices, unsigned vertexCount) = 0;
    virtual void SetIndices(unsigned fillIndex, unsigned indexOffset,
                            UInt16* pindices, unsigned indexCount) = 0;
};

template <class T>
struct ArrayDH
{
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    const T& operator[](size_t i) const { return Data[i]; }
};

class TextMeshProvider
{
private:
    enum { BF_Clip = 8 };
    bool clipGlyphRect(RectF& chr, RectF& tex) const;
    bool generateNullVectorMesh(VertexOutput* verOut);

public:
    bool generatePackedMesh(VertexOutput* verOut, const TextMeshLayer& layer);

    uint8_t pad_00[0x20];
    unsigned Flags;
    uint8_t pad_24[0x24];
    ArrayDH<TextMeshEntry> Entries;
    uint8_t pad_60[0x50];
    RectF ClipBox;
};

// @f4-second-body 0x14246f4f0
bool TextMeshProvider::clipGlyphRect(RectF& chr, RectF& tex) const
{
    if (Flags & BF_Clip)
    {
        RectF clippedChr = chr;
        clippedChr.Intersect(ClipBox);
        if (clippedChr.IsEmpty())
        {
            chr = ClipBox;
            chr.x2 = chr.x1; chr.y2 = chr.y1;
            tex.x2 = tex.x1; tex.y2 = tex.y1;
            return false;
        }
        if (clippedChr != chr)
        {
            RectF clippedTex = tex;
            if (chr.x1 != clippedChr.x1)
                clippedTex.x1 = tex.x1 + (clippedChr.x1 - chr.x1) * tex.Width() / chr.Width();
            if (chr.y1 != clippedChr.y1)
                clippedTex.y1 = tex.y1 + (clippedChr.y1 - chr.y1) * tex.Height() / chr.Height();
            if (chr.x2 != clippedChr.x2)
                clippedTex.x2 = tex.x2 - (chr.x2 - clippedChr.x2) * tex.Width() / chr.Width();
            if (chr.y2 != clippedChr.y2)
                clippedTex.y2 = tex.y2 - (chr.y2 - clippedChr.y2) * tex.Height() / chr.Height();
            chr = clippedChr;
            tex = clippedTex;
        }
    }
    return true;
}

bool TextMeshProvider::generatePackedMesh(VertexOutput* verOut, const TextMeshLayer& layer)
{
    enum { GlyphChunkSize = 64 };

    RasterGlyphVertex verA8[GlyphChunkSize * 4];
    ImageGlyphVertex  verC32[GlyphChunkSize * 4];
    UInt16 indices[GlyphChunkSize * 6];

    unsigned totalGlyphs = layer.Count;
    VertexOutput::Fill vfillA8 = { 4 * totalGlyphs, 6 * totalGlyphs, &Scaleform_Render_RasterGlyphVertex_Format, 0, 0, 0 };
    VertexOutput::Fill vfillC32 = { 4 * totalGlyphs, 6 * totalGlyphs, &Scaleform_Render_ImageGlyphVertex_Format, 0, 0, 0 };

    bool a8 = Entries[layer.Start].PackedData.pGlyph->pImage->GetFormat() == Image_A8;

    if (!verOut->BeginOutput(a8 ? &vfillA8 : &vfillC32, 1))
        return false;

    unsigned i = 0;
    unsigned glyphCount = 0;
    unsigned glyphOffset = 0;
    for (i = 0; i < totalGlyphs; ++i)
    {
        if (glyphCount >= GlyphChunkSize)
        {
            verOut->SetVertices(0, glyphOffset * 4, a8 ? verA8 : (void*)verC32, GlyphChunkSize * 4);
            verOut->SetIndices(0, glyphOffset * 6, indices, GlyphChunkSize * 6);
            glyphCount = 0;
            glyphOffset += GlyphChunkSize;
        }
        const TextMeshEntry& ent = Entries[i + layer.Start];
        const GlyphTextureEnt& pak = ent.PackedData;
        RectF tex = pak.pGlyph->UvBounds;
        UInt32 c = ent.mColor;

        unsigned verIdx = glyphCount * 4;
        unsigned indIdx = glyphCount * 6;
        unsigned idx = i * 4;
        RectF chr(pak.Coord[0], pak.Coord[1], pak.Coord[2], pak.Coord[3]);

        clipGlyphRect(chr, tex);

        if (a8)
        {
            verA8[verIdx + 0].Set(chr.x1, chr.y1, tex.x1, tex.y1, c);
            verA8[verIdx + 1].Set(chr.x2, chr.y1, tex.x2, tex.y1, c);
            verA8[verIdx + 2].Set(chr.x2, chr.y2, tex.x2, tex.y2, c);
            verA8[verIdx + 3].Set(chr.x1, chr.y2, tex.x1, tex.y2, c);
        }
        else
        {
            verC32[verIdx + 0].Set(chr.x1, chr.y1, tex.x1, tex.y1);
            verC32[verIdx + 1].Set(chr.x2, chr.y1, tex.x2, tex.y1);
            verC32[verIdx + 2].Set(chr.x2, chr.y2, tex.x2, tex.y2);
            verC32[verIdx + 3].Set(chr.x1, chr.y2, tex.x1, tex.y2);
        }
        indices[indIdx + 0] = UInt16(idx + 0);
        indices[indIdx + 1] = UInt16(idx + 1);
        indices[indIdx + 2] = UInt16(idx + 2);
        indices[indIdx + 3] = UInt16(idx + 2);
        indices[indIdx + 4] = UInt16(idx + 3);
        indices[indIdx + 5] = UInt16(idx + 0);
        ++glyphCount;
    }

    if (glyphCount)
    {
        verOut->SetVertices(0, glyphOffset * 4, a8 ? verA8 : (void*)verC32, glyphCount * 4);
        verOut->SetIndices(0, glyphOffset * 6, indices, glyphCount * 6);
    }
    else
    {
        generateNullVectorMesh(verOut);
    }

    verOut->EndOutput();
    return true;
}

}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_generatePackedMesh

// @f4 0x142470640  Scaleform/render/Render_TextMeshProvider.cpp:770
namespace ns_Scaleform_Render_TextMeshProvider_generateRasterMesh {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142470640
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
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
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
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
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
    inline bool IsEmpty() const    ;
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
    inline Rect<T>& Intersect(const Rect<T> &r)      ;
    inline bool operator != (const Rect<T> &r) const       { return ((x1!=r.x1)||(x2!=r.x2)||(y1!=r.y1)||(y2!=r.y2) ); }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace Render {
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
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
 public:
    static Matrix2x4    Scaleform_Render_Matrix2x4_float_Identity;
};
typedef Matrix2x4<float> Matrix2F;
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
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
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
class TextureManager;
class HAL;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class FontCacheHandle;
enum TextLayerType
{
    TextLayer_Background,
    TextLayer_Selection,
    TextLayer_Shadow,
    TextLayer_ShadowText,
    TextLayer_RasterText,
    TextLayer_PackedText,
    TextLayer_PackedDFAText,
    TextLayer_Images,
    TextLayer_Shapes,
    TextLayer_Underline,
    TextLayer_Cursor,
    TextLayer_Mask,
    TextLayer_Shapes_Masked,
    TextLayer_Underline_Masked
};
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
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
}
namespace Scaleform { namespace Render {
class PrimitiveFillManager;
}}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class RenderNotify
{
};
class Context
{
};
}}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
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
class VertexOutput
{
public:
    virtual ~VertexOutput() ;
    struct Fill
    {
        unsigned            VertexCount;
        unsigned            IndexCount;
        const VertexFormat* pFormat;
        unsigned            FillIndex0, FillIndex1;
        unsigned            MergeFlags;
        unsigned            MeshIndex;
    };
    virtual bool    BeginOutput(const Fill* fills, unsigned fillCount,
                                const Matrix2F& vertexMatrix = Matrix2F::Scaleform_Render_Matrix2x4_float_Identity) = 0;
    virtual void    EndOutput() = 0;
    virtual void    SetVertices(unsigned fillIndex, unsigned vertexOffset,
                                void* pvertices, unsigned vertexCount) = 0;
    virtual void    SetIndices(unsigned fillIndex, unsigned indexOffset,
                               UInt16* pindices, unsigned indexCount) = 0;
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
public:
    virtual ~CacheBase() ;
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphNode;
struct TextNotifier;
struct GlyphRasterEnt
{
    float            Coord[4];
    const GlyphNode* pGlyph;
};
struct GlyphTextureEnt
{
};
struct GlyphVectorEnt
{
};
struct BackgroundEnt
{
};
struct SelectionEnt
{
};
struct UnderlineEnt
{
};
struct TextImageEnt
{
};
struct MaskEnt
{
};
union TextEntryUnion
{
    GlyphRasterEnt  RasterData;
    GlyphTextureEnt PackedData;
    GlyphVectorEnt  VectorData;
    BackgroundEnt   BackgroundData;
    SelectionEnt    SelectionData;
    UnderlineEnt    UnderlineData;
    TextImageEnt    ImageData;
    MaskEnt         MaskData;
};
struct TextMeshEntry
{
    UInt16              LayerType;
    UInt32              mColor;
    Ptr<PrimitiveFill>  pFill;
    TextEntryUnion      EntryData;
};
struct TextMeshLayer
{
    TextLayerType           Type;
    unsigned                Start;
    unsigned                Count;
};
// Keep the list at +8 and the glyph cache at +0x18 despite the aligned clip box.
struct TextMeshBase : MeshProvider { virtual ~TextMeshBase(); };
class TextMeshProvider : public ListNode<TextMeshProvider>, public TextMeshBase
{
public:
    enum BatchFlags
    {
        BF_Valid           = 0x0001,
        BF_InUseList       = 0x0002,
        BF_InPinList       = 0x0004,
        BF_Clip            = 0x0008,
        BF_Creating        = 0x0010,
        BF_Created         = 0x0020,
        BF_HasVectorGlyphs = 0x0040,
        BF_HasUnderlines   = 0x0080,
        BF_HasMask         = 0x0100,
        BF_DistField       = 0x0200,
    };
    virtual bool        GetData(MeshBase *mesh, VertexOutput* out, unsigned meshGenFlags);
private:
    bool generateNullVectorMesh(VertexOutput* verOut);
    bool clipGlyphRect(RectF& chr, RectF& tex) const;
    bool generateRasterMesh(VertexOutput* verOut, const TextMeshLayer& layer);
    GlyphCache*                 pCache;
    unsigned                    Flags;
    ArrayDH_POD<TextNotifier*>  Notifiers;
    ArrayDH    <TextMeshEntry>  Entries;
    RectF                ClipBox;
};
}}
namespace Scaleform { namespace Render {
struct GlyphCacheParams
{
    unsigned TextureWidth;
    unsigned TextureHeight;
    unsigned NumTextures;
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    unsigned TexUpdWidth;
    unsigned TexUpdHeight;
    float    MaxRasterScale;
    unsigned MaxVectorCacheSize;
    float    FauxItalicAngle;
    float    FauxBoldRatio;
    float    OutlineRatio;
    bool     FenceWaitOnFullCache;
};
class GlyphCacheConfig
{
public:
    virtual ~GlyphCacheConfig() ;
};
}}
namespace Scaleform { namespace Render {
class HALNotify : public ListNode<HALNotify>
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphRect
{
    UInt16 x,y,w,h;
};
struct GlyphSlot;
struct GlyphNode
{
    GlyphParam     Param;
    GlyphSlot*     pSlot;
    GlyphNode*     pNext;
    GlyphNode*     pNex2;
    GlyphRect      mRect;
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
};
}}
namespace Scaleform { namespace Render {
struct RasterGlyphVertex
{
    float   x,y;
    UInt32  Clr;
    float   u,v;
    void    Set(float x_, float y_, float u_, float v_, UInt32 color)
    {
        x = x_;
        y = y_;
        u = u_;
        v = v_;
        Clr = color;
    }
    static VertexFormat  Scaleform_Render_RasterGlyphVertex_Format;
};
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    float GetScaleU() const { return ScaleU; }
    float GetScaleV() const { return ScaleV; }
private:
    GlyphCacheParams        Param;
    MemoryHeap*             pHeap;
    HAL*                    pRenderer;
    PrimitiveFillManager*   pFillMan;
    TextureManager*         pTexMan;
    unsigned                TextureWidth;
    unsigned                TextureHeight;
    unsigned                MaxNumTextures;
    unsigned                MaxSlotHeight;
    unsigned                SlotPadding;
    float                   ScaleU;
    float                   ScaleV;
};
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x14246f4f0
bool TextMeshProvider::clipGlyphRect(RectF& chr, RectF& tex) const
{
    if (Flags & BF_Clip)
    {
        RectF clippedChr = chr;
        clippedChr.Intersect(ClipBox);
        if (clippedChr.IsEmpty())
        {
            chr = ClipBox;
            chr.x2 = chr.x1; chr.y2 = chr.y1;
            tex.x2 = tex.x1; tex.y2 = tex.y1;
            return false;
        }
        if (clippedChr != chr)
        {
            RectF clippedTex = tex;
            if (chr.x1 != clippedChr.x1)
                clippedTex.x1 = tex.x1 + (clippedChr.x1 - chr.x1) * tex.Width() / chr.Width();
            if (chr.y1 != clippedChr.y1)
                clippedTex.y1 = tex.y1 + (clippedChr.y1 - chr.y1) * tex.Height() / chr.Height();
            if (chr.x2 != clippedChr.x2)
                clippedTex.x2 = tex.x2 - (chr.x2 - clippedChr.x2) * tex.Width() / chr.Width();
            if (chr.y2 != clippedChr.y2)
                clippedTex.y2 = tex.y2 - (chr.y2 - clippedChr.y2) * tex.Height() / chr.Height();
            chr = clippedChr;
            tex = clippedTex;
        }
    }
    return true;
}
bool TextMeshProvider::generateRasterMesh(VertexOutput* verOut, const TextMeshLayer& layer)
{
    enum { GlyphChunkSize = 64 };
    RasterGlyphVertex vertices[GlyphChunkSize * 4];
    UInt16 indices[GlyphChunkSize * 6];
    unsigned totalGlyphs = layer.Count;
    VertexOutput::Fill vfill = { 4 * totalGlyphs, 6 * totalGlyphs, &RasterGlyphVertex::Scaleform_Render_RasterGlyphVertex_Format, 0, 0, 0 };
    float scaleU = pCache->GetScaleU();
    float scaleV = pCache->GetScaleV();
    if (!verOut->BeginOutput(&vfill, 1))
        return false;
    unsigned i = 0;
    unsigned glyphCount = 0;
    unsigned glyphOffset = 0;
    for(i = 0; i < totalGlyphs; ++i)
    {
        if(glyphCount >= GlyphChunkSize)
        {
            verOut->SetVertices(0, glyphOffset*4, vertices, GlyphChunkSize * 4);
            verOut->SetIndices(0, glyphOffset*6, indices, GlyphChunkSize * 6);
            glyphCount = 0;
            glyphOffset += GlyphChunkSize;
        }
        const TextMeshEntry& ent = Entries[i+layer.Start];
        const GlyphRasterEnt& ras = ent.EntryData.RasterData;
        const GlyphRect& r = ras.pGlyph->mRect;
        UInt32 c = ent.mColor;
        unsigned verIdx = glyphCount*4;
        unsigned indIdx = glyphCount*6;
        unsigned idx = i*4;
        RectF chr(ras.Coord[0], ras.Coord[1], ras.Coord[2], ras.Coord[3]);
        float texX1 = (r.x + 1) * scaleU;
        float texY1 = (r.y + 1) * scaleV;
        float texX2 = texX1 + (r.w - 2) * scaleU;
        float texY2 = texY1 + (r.h - 2) * scaleV;
        RectF tex(texX1, texY1, texX2, texY2);
        clipGlyphRect(chr, tex);
        vertices[verIdx+0].Set(chr.x1, chr.y1, tex.x1, tex.y1, c);
        vertices[verIdx+1].Set(chr.x2, chr.y1, tex.x2, tex.y1, c);
        vertices[verIdx+2].Set(chr.x2, chr.y2, tex.x2, tex.y2, c);
        vertices[verIdx+3].Set(chr.x1, chr.y2, tex.x1, tex.y2, c);
        indices[indIdx+0] = UInt16(idx+0);
        indices[indIdx+1] = UInt16(idx+1);
        indices[indIdx+2] = UInt16(idx+2);
        indices[indIdx+3] = UInt16(idx+2);
        indices[indIdx+4] = UInt16(idx+3);
        indices[indIdx+5] = UInt16(idx+0);
        ++glyphCount;
    }
    if(glyphCount)
    {
        verOut->SetVertices(0, glyphOffset*4, vertices, glyphCount * 4);
        verOut->SetIndices(0, glyphOffset*6, indices, glyphCount * 6);
    }
    else
    {
        return generateNullVectorMesh(verOut);
    }
    verOut->EndOutput();
    return true;
}
}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_generateRasterMesh

// @f4 0x142470a30  Scaleform/render/Render_TextMeshProvider.cpp:650
namespace ns_Scaleform_Render_TextMeshProvider_generateRectangle {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142470a30
extern "C" float floorf(float x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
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
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
    };
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
    struct ArrayType
    {
    };
private:
    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};
template<class T> class ArrayMatrix
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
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
    // src: Scaleform GFx 4.3.28 Src/Render/Render_Matrix2x4.h:90 (Identity at 0x1436d4300)
    static Matrix2x4    Scaleform_Render_Matrix2x4_float_Identity;
    inline Matrix2x4();
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
    inline Matrix2x4    GetInverse() const;
    inline void			Transform(T* x, T* y) const;
};
// src: Scaleform GFx 4.3.28 Src/Render/Render_Matrix2x4.h:389
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
// src: Scaleform GFx 4.3.28 Src/Render/Render_Matrix2x4.h:511
template<typename T>
inline Matrix2x4<T>       Matrix2x4<T>::GetInverse() const
{
    Matrix2x4<T> m;
    m.SetInverse( *this );
    return m;
}
// src: Scaleform GFx 4.3.28 Src/Render/Render_Matrix2x4.h:535
template<typename T>
inline void Matrix2x4<T>::Transform(T* x, T* y) const
{
    T tx = *x;
    T ty = *y;
    *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
    *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
}
// src: Scaleform GFx 4.3.28 Src/Render/Render_Matrix2x4.h:726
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
namespace Scaleform {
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
}
namespace Scaleform { namespace Render {
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
class HAL;
class ThreadCommandQueue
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
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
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
namespace MatrixPoolImpl {
    class HMatrix;
    class MatrixPool;
}
    using MatrixPoolImpl::MatrixPool;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
    };
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
struct VertexXY16iCF32
{
    SInt16  x,y;
    UInt32  Color;
    UInt8   Factors[4];
    static VertexFormat  Scaleform_Render_VertexXY16iCF32_Format;
};
}}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
    float      Epsilon;
    float      CurveTolerance;
    float      CollinearityTolerance;
    float      IntersectionEpsilon;
    float      FillLowerScale;
    float      FillUpperScale;
    float      FillAliasedLowerScale;
    float      FillAliasedUpperScale;
    float      StrokeLowerScale;
    float      StrokeUpperScale;
    float      HintedStrokeLowerScale;
    float      HintedStrokeUpperScale;
    float      Scale9LowerScale;
    float      Scale9UpperScale;
    float      EdgeAAScale;
    float      MorphTolerance;
    float      MinDet3D;
    float      MinScale3D;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
template<class V1, class V2>
inline CoordType Distance(const V1& v1, const V2& v2);
inline bool Intersection(CoordType ax, CoordType ay,
                         CoordType bx, CoordType by,
                         CoordType cx, CoordType cy,
                         CoordType dx, CoordType dy,
                         CoordType* x, CoordType* y,
                         CoordType epsilon);
}}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
    };
    List<ContextNode>   ActiveContextSet;
    ThreadCommandQueue* pRTCommandQueue;
    class ServiceCommand : public ThreadCommand
    {
        RenderNotify* pNotify;
    };
    ServiceCommand ServiceCommandInstance;
    virtual void    ServiceQueues();
};
class Context
{
public:
    typedef ContextImpl::RenderNotify   RenderNotify;
};
}}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class VertexOutput
{
public:
    virtual ~VertexOutput() ;
    struct Fill
    {
        unsigned            VertexCount;
        unsigned            IndexCount;
        const VertexFormat* pFormat;
        unsigned            FillIndex0, FillIndex1;
        unsigned            MergeFlags;
        unsigned            MeshIndex;
    };
    virtual bool    BeginOutput(const Fill* fills, unsigned fillCount,
                                const Matrix2F& vertexMatrix = Matrix2F::Scaleform_Render_Matrix2x4_float_Identity) = 0;
    virtual void    EndOutput() = 0;
    virtual void    SetVertices(unsigned fillIndex, unsigned vertexOffset,
                                void* pvertices, unsigned vertexCount) = 0;
    virtual void    SetIndices(unsigned fillIndex, unsigned indexOffset,
                               UInt16* pindices, unsigned indexCount) = 0;
};
enum MeshGenFlags
{
    Mesh_EdgeAA       = 0x0001,
    Mesh_Mask         = 0x0002,
    Mesh_Scale9       = 0x0008,
};
}}
namespace Scaleform { namespace Render {
// src: Scaleform GFx 4.3.28 Src/Render/Render_TessDefs.h:27-65
enum TessStyleFlags
{
    TessStyleMixColors   = 0x0010,
    TessStyleUseColor2   = 0x0020
};
inline unsigned TessGetAlpha(unsigned flags)         { return (flags     ) & 3; }
inline unsigned TessGetFactor(unsigned flags)        { return (flags >> 2) & 3; }
inline unsigned TessGetUsedStyle(unsigned flags)     { return (flags & TessStyleUseColor2) >> 5; }
inline unsigned TessStyleMixesColors(unsigned flags) { return (flags & TessStyleMixColors); }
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
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
    UInt16    Mesh;
};
struct VertexBasic
{
};
struct PathBasic
{
};
class TessBase
{
public:
    virtual ~TessBase() ;
    virtual void        Clear() = 0;
    virtual CoordType   GetLastX() const = 0;
    virtual CoordType   GetLastY() const = 0;
    virtual void        AddVertex(CoordType x, CoordType y) = 0;
    virtual void        ClosePath() = 0;
    virtual void        FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                     bool leftComplex, bool rightComplex) = 0;
    virtual void        Transform(const Matrix2F& m) = 0;
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2) = 0;
    virtual unsigned    GetVertexCount() const = 0;
    virtual unsigned    GetMeshCount() const = 0;
    virtual unsigned    GetMeshVertexCount(unsigned meshIdx)  const = 0;
    virtual unsigned    GetMeshTriangleCount(unsigned meshIdx) const = 0;
    virtual void        GetMesh(unsigned meshIdx, TessMesh* mesh) const = 0;
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const = 0;
    virtual void        GetTrianglesI16(unsigned meshIdx, UInt16* idx, unsigned start, unsigned num) const = 0;
};
class VertexPath : public TessBase
{
public:
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount() const ;
    virtual unsigned    GetMeshVertexCount(unsigned) const ;
    virtual unsigned    GetMeshTriangleCount(unsigned) const ;
    virtual void        GetMesh(unsigned, TessMesh*) const ;
    virtual unsigned    GetVertices(TessMesh*, TessVertex*, unsigned) const ;
    virtual void        GetTrianglesI16(unsigned, UInt16*, unsigned, unsigned) const ;
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
class MeshKeySetHandle
{
    friend class MeshKeyManager;
};
}}
namespace Scaleform { namespace Render {
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
private:
    struct VertexCountType
    {
        unsigned VStart;
        unsigned IStart;
        VertexCountType() : VStart(0), IStart(0) {}
    };
    void setMeshData(TessBase* tess, VertexOutput* verOut, const UInt32* colors, VertexCountType& verCount);
    bool generateNullVectorMesh(VertexOutput* verOut);
    bool generateRectangle(Renderer2DImpl* ren, VertexOutput* verOut, const Matrix2F& mtx, const float* coord,
                           unsigned long fillColor, unsigned long borderColor, unsigned meshGenFlags);
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
enum HALNotifyType
{
    HAL_Initialize,
    HAL_Shutdown,
    HAL_PrepareForReset,
    HAL_RestoreAfterReset,
    HAL_FinalPassBegin,
};
class HALNotify : public ListNode<HALNotify>
{
public:
    virtual void OnHALEvent(HALNotifyType type) = 0;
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
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool) ;
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount() const ;
    virtual unsigned    GetMeshVertexCount(unsigned) const ;
    virtual unsigned    GetMeshTriangleCount(unsigned) const ;
    virtual void        GetMesh(unsigned, TessMesh*) const ;
    virtual unsigned    GetVertices(TessMesh*, TessVertex*, unsigned) const ;
    virtual void        GetTrianglesI16(unsigned, UInt16*, unsigned, unsigned) const ;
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
    struct PathType
    {
    };
    struct SortedPathType
    {
    };
public:
    struct VertexType
    {
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        FinalizePath(unsigned closeFlag, unsigned, bool, bool);
    virtual void        ClosePath() ;
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount() const ;
    virtual unsigned    GetMeshVertexCount(unsigned) const ;
    virtual unsigned    GetMeshTriangleCount(unsigned) const ;
    virtual void        GetMesh(unsigned, TessMesh*) const ;
    virtual unsigned    GetVertices(TessMesh*, TessVertex*, unsigned) const ;
    virtual void        GetTrianglesI16(unsigned, UInt16*, unsigned, unsigned) const ;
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
    };
    struct MonoVertexType
    {
    };
    struct TriangleType
    {
    };
private:
    struct PathType
    {
    };
    struct EdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct BaseLineType
    {
    };
    struct MonotoneType
    {
    };
    struct ScanChainType
    {
    };
    struct PendingEndType
    {
    };
    struct EdgeAAType
    {
    };
    struct TmpEdgeAAType
    {
    };
    struct InnerQuadType
    {
    };
    struct OuterEdgeType
    {
    };
    struct StrokerEdgeType
    {
    };
    struct StarVertexType
    {
    };
public:
    void        SetFillRule(FillRuleType f);
    void        SetToleranceParam(const ToleranceParams& param);
    void        SetEdgeAAWidth(CoordType w);
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                     bool leftComplex, bool rightComplex);
    void        Tessellate(bool autoSplitMeshes=false);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetMeshCount() const                        ;
    virtual unsigned    GetMeshVertexCount(unsigned meshIdx)  const ;
    virtual unsigned    GetMeshTriangleCount(unsigned meshIdx) const ;
    virtual void        GetMesh(unsigned meshIdx, TessMesh* mesh) const;
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const;
    virtual void        GetTrianglesI16(unsigned meshIdx, UInt16* idx, unsigned start, unsigned num) const;
    unsigned            GetVertexCount()  const ;
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    typedef ArrayPaged<MonoVertexType*, 4, 8>  ChainVertexArray;
    typedef ArrayJagged<TriangleType, 4, 16>   TriangleArray;
    typedef ArrayUnsafe<EdgeAAType>            EdgeFanArray;
    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        InvasiveMerge;
    ArrayUnsafe<UInt32>                         ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    SrcVertexArray                              SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;
    ChainPtrArray                               ActiveChains;
    ChainPtrArray                               InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;
    ArrayUnsafe<int>                            StyleCounts;
    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;
    ScanChainArray                              ChainsBelow;
    ScanChainArray                              ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    PendingEndArray                             PendingEnds;
    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    MeshVertexArray                             MeshVertices;
    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    TriangleArray                               MeshTriangles;
    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;
    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    ChainVertexArray                            LeftChain;
    ChainVertexArray                            RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    EdgeFanArray                                EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;
    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;
    ArrayPaged<StarVertexType, 4, 16>           StarVertices;
    int                                         FakeVar;
};
}}
namespace Scaleform { namespace Render {
class StrokerAA : public StrokerTypes, public TessBase
{
public:
    struct VertexType
    {
    };
    struct TriangleType
    {
    };
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount()   const ;
    virtual unsigned    GetMeshVertexCount(unsigned)  const ;
    virtual unsigned    GetMeshTriangleCount(unsigned) const ;
    virtual void        GetMesh(unsigned meshIdx, TessMesh* mesh) const;
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const;
    virtual void        GetTrianglesI16(unsigned meshIdx, UInt16* idx, unsigned start, unsigned num) const;
private:
    LineJoinType                    LineJoin;
    LineCapType                     StartLineCap;
    LineCapType                     EndLineCap;
    CoordType                       MiterLimit;
    unsigned                        StyleLeft;
    unsigned                        StyleRight;
    CoordType                       WidthLeft;
    CoordType                       WidthRight;
    CoordType                       AaWidthLeft;
    CoordType                       AaWidthRight;
    CoordType                       Tolerance;
    CoordType                       IntersectionEpsilon;
    bool                            Closed;
    StrokePath                      Path;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayPaged<TriangleType, 4, 16> Triangles;
    unsigned                        SolidL;
    unsigned                        SolidR;
    unsigned                        TotalL;
    unsigned                        TotalR;
    CoordType                       MinX;
    CoordType                       MinY;
    CoordType                       MaxX;
};
}}
namespace Scaleform { namespace Render {
class Hairliner : public TessBase
{
public:
    struct SrcVertexType
    {
    };
    struct OutVertexType
    {
    };
    struct TriangleType
    {
    };
private:
    struct PathType
    {
    };
    struct SrcEdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct HorizontalEdgeType
    {
    };
    struct FanEdgeType
    {
    };
public:
    virtual void Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount()   const ;
    virtual unsigned    GetMeshVertexCount(unsigned)  const ;
    virtual unsigned    GetMeshTriangleCount(unsigned) const ;
    virtual void        GetMesh(unsigned meshIdx, TessMesh* mesh) const;
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const;
    virtual void        GetTrianglesI16(unsigned meshIdx, UInt16* idx, unsigned start, unsigned num) const;
private:
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    LinearHeap*                             pHeap;
    CoordType                               Epsilon;
    CoordType                               IntersectionEpsilon;
    CoordType                               Width;
    ArrayPaged<PathType, 4, 4>              Paths;
    SrcVertexArray                          SrcVertices;
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    ArrayPaged<TriangleType, 4, 16>         Triangles;
    unsigned                                LastVertex;
    ArrayPaged<SrcEdgeType, 4, 16>          SrcEdges;
    ArrayPaged<MonoChainType, 4, 8>         MonoChains;
    ChainPtrArray                           MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>             Scanbeams;
    ArrayPaged<HorizontalEdgeType, 2, 4>    HorizontalEdges;
    unsigned                                StartHorizontals;
    unsigned                                NumHorizontals;
    CoordType                               LastX;
    CoordType                               LastY;
    CoordType                               MinX;
    CoordType                               MinY;
    CoordType                               MaxX;
    ChainPtrArray                           ActiveChains;
    ChainPtrArray                           ChainsAtBottom;
    ArrayPaged<unsigned, 4, 16>             ValidChains;
    ArrayPaged<IntersectionType, 4, 4>      Intersections;
    ArrayPaged<unsigned, 4, 16>             ContourNodes;
    ArrayPaged<FanEdgeType, 4, 16>          FanEdges;
};
}}
namespace Scaleform { namespace Render {
struct MeshGenerator
{
    LinearHeap      Heap1;
    LinearHeap      Heap2;
    LinearHeap      Heap3;
    LinearHeap      Heap4;
    Tessellator     mTess;
    Stroker         mStroker;
    StrokeSorter    mStrokeSorter;
    Hairliner       mHairliner;
    StrokerAA       mStrokerAA;
    void Clear();
};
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
class Renderer2DImpl : public NewOverrideBase<StatRender_Mem>,
                       public Context::RenderNotify, public HALNotify
{
    Ptr<HAL>                pHal;
    MeshGenerator           MeshGen;
    StrokeGenerator         StrokeGen;
    ToleranceParams         Tolerances;
public:
    MeshGenerator*          GetMeshGen()          { return &MeshGen; }
    const ToleranceParams&  GetToleranceParams() const { return Tolerances; }
};
// src: Scaleform GFx 4.3.28 Src/Render/Renderer2DImpl.h:136 (Factors[4] at 0x142eead34)
extern const UInt8 Scaleform_Render_Factors[4];
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x142471fb0
void TextMeshProvider::setMeshData(TessBase* tess, VertexOutput* verOut, const UInt32* colors, VertexCountType& verCount)
{
    enum { ChunkSize = 64 };
    TessVertex tessVer[ChunkSize];
    VertexXY16iCF32 vertices[ChunkSize];
    UInt16 tri[ChunkSize * 3];
    TessMesh tessMesh;
    tess->GetMesh(0, &tessMesh);
    unsigned retVer;
    while((retVer = tess->GetVertices(&tessMesh, tessVer, ChunkSize)) > 0)
    {
        unsigned j;
        for(j = 0; j < retVer; ++j)
        {
            const TessVertex& tv = tessVer[j];
            VertexXY16iCF32&  mv = vertices[j];
            mv.x = (SInt16)floorf((tv.x < 0) ? tv.x-0.5f : tv.x+0.5f);
            mv.y = (SInt16)floorf((tv.y < 0) ? tv.y-0.5f : tv.y+0.5f);
            UInt32 c1, c2;
            if (TessStyleMixesColors(tv.Flags))
            {
                c1 = colors[tv.Styles[0]-1];
                c2 = colors[tv.Styles[1]-1];
                mv.Color = ((c1 & 0xFEFEFEFE) >> 1) | ((c2 & 0xFEFEFEFE) >> 1);
            }
            else
            {
                mv.Color = colors[tv.Styles[TessGetUsedStyle(tv.Flags)]-1];
            }
            mv.Factors[0] = Scaleform_Render_Factors[TessGetAlpha(tv.Flags)];
            mv.Factors[1] = Scaleform_Render_Factors[TessGetFactor(tv.Flags)];
        }
        verOut->SetVertices(0, verCount.VStart, vertices, retVer);
        verCount.VStart += retVer;
    }
    unsigned start = 0;
    unsigned nTri = tess->GetMeshTriangleCount(0);
    while (start < nTri)
    {
        unsigned retTri = ChunkSize;
        if (start + retTri > nTri)
        {
            retTri = nTri - start;
            if (retTri == 0) break;
        }
        tess->GetTrianglesI16(0, tri, start, retTri);
        verOut->SetIndices(0, verCount.IStart*3, tri, retTri*3);
        start += retTri;
        verCount.IStart += retTri;
    }
}
struct CornerVertex
{
    float x, y;
    CornerVertex(float x_, float y_) : x(x_), y(y_) {}
};
// src: Scaleform GFx 4.3.28 Src/Render/Render_TextMeshProvider.cpp:627 (calcMiter<CornerVertex> at 0x142469040)
// src: Scaleform GFx 4.3.28 Src/Render/Render_TextMeshProvider.cpp:627 (static calcMiter<CornerVertex>; the game keeps it out of line at 0x142469040 and the symbol map has no name for it)
void calcMiter(const CornerVertex v0, const CornerVertex v1, const CornerVertex v2, float width, float* x, float* y);
bool TextMeshProvider::generateRectangle(Renderer2DImpl* ren, VertexOutput* verOut,
                                         const Matrix2F& mtx, const float* coord,
                                         unsigned long fillColor, unsigned long borderColor,
                                         unsigned meshGenFlags)
{
    UInt32 colors[2] = { fillColor, borderColor };
    MeshGenerator* gen = ren->GetMeshGen();
    gen->Clear();
    gen->mTess.SetFillRule(Tessellator::FillNonZero);
    gen->mTess.SetToleranceParam(ren->GetToleranceParams());
    const ToleranceParams param = ren->GetToleranceParams();
    bool edgeAA = ((meshGenFlags & Mesh_EdgeAA) != 0 && (meshGenFlags & Mesh_Mask) == 0);
    gen->mTess.SetEdgeAAWidth(edgeAA ? param.EdgeAAScale * 0.5f : 0.0f);
    float coordTr[8] =
    {
        coord[0], coord[1],
        coord[2], coord[1],
        coord[2], coord[3],
        coord[0], coord[3]
    };
    mtx.Transform(coordTr+0, coordTr+1);
    mtx.Transform(coordTr+2, coordTr+3);
    mtx.Transform(coordTr+4, coordTr+5);
    mtx.Transform(coordTr+6, coordTr+7);
    if (fillColor)
    {
        gen->mTess.AddVertex(coordTr[0], coordTr[1]);
        gen->mTess.AddVertex(coordTr[2], coordTr[3]);
        gen->mTess.AddVertex(coordTr[4], coordTr[5]);
        gen->mTess.AddVertex(coordTr[6], coordTr[7]);
        gen->mTess.ClosePath();
        gen->mTess.FinalizePath(0, 1, false, false);
    }
    if (borderColor)
    {
        gen->mTess.AddVertex(coordTr[0], coordTr[1]);
        gen->mTess.AddVertex(coordTr[2], coordTr[3]);
        gen->mTess.AddVertex(coordTr[4], coordTr[5]);
        gen->mTess.AddVertex(coordTr[6], coordTr[7]);
        gen->mTess.ClosePath();
        gen->mTess.FinalizePath(0, 2, false, false);
        float x, y;
        CornerVertex v1(coordTr[0], coordTr[1]);
        CornerVertex v2(coordTr[2], coordTr[3]);
        CornerVertex v3(coordTr[4], coordTr[5]);
        CornerVertex v4(coordTr[6], coordTr[7]);
        calcMiter(v2, v1, v4, 1, &x, &y); gen->mTess.AddVertex(x, y);
        calcMiter(v1, v4, v3, 1, &x, &y); gen->mTess.AddVertex(x, y);
        calcMiter(v4, v3, v2, 1, &x, &y); gen->mTess.AddVertex(x, y);
        calcMiter(v3, v2, v1, 1, &x, &y); gen->mTess.AddVertex(x, y);
        gen->mTess.ClosePath();
        gen->mTess.FinalizePath(0, 2, false, false);
    }
    gen->mTess.Tessellate(false);
    gen->mTess.Transform(mtx.GetInverse());
    Matrix m16i = gen->mTess.StretchTo(-32768+4, -32768+4, 32768-4, 32768-4);
    VertexOutput::Fill vfill = { gen->mTess.GetMeshVertexCount(0),
                                 gen->mTess.GetMeshTriangleCount(0) * 3,
                                 &VertexXY16iCF32::Scaleform_Render_VertexXY16iCF32_Format, 0, 0, 0 };
    if (vfill.VertexCount == 0)
        return generateNullVectorMesh(verOut);
    bool ret = verOut->BeginOutput(&vfill, 1, m16i);
    if (ret)
    {
        VertexCountType verCount;
        setMeshData(&gen->mTess, verOut, colors, verCount);
        verOut->EndOutput();
    }
    gen->Clear();
    return ret;
}
// @f4-second-body 0x14246ffc0
bool TextMeshProvider::generateNullVectorMesh(VertexOutput* verOut)
{
    VertexXY16iCF32 ver[1];
    UInt16          tri[3];
    ver[0].x = 0;
    ver[0].y = 0;
    ver[0].Color = 0;
    ver[0].Factors[0] = 0;
    ver[0].Factors[1] = 0;
    tri[0] = tri[1] = tri[2] = 0;
    VertexOutput::Fill vfill;
    vfill.VertexCount = 1;
    vfill.IndexCount  = 3;
    vfill.pFormat     = &VertexXY16iCF32::Scaleform_Render_VertexXY16iCF32_Format;
    vfill.FillIndex0  = 0;
    vfill.FillIndex1  = 0;
    vfill.MergeFlags  = 0;
    vfill.MeshIndex   = 0;
    if (!verOut->BeginOutput(&vfill, 1))
        return false;
    verOut->SetVertices(0, 0, ver, 1);
    verOut->SetIndices(0, 0, tri, 3);
    verOut->EndOutput();
    return true;
}
}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_generateRectangle

// @f4 0x142471fb0  Scaleform/render/Render_TextMeshProvider.cpp:493
namespace ns_Scaleform_Render_TextMeshProvider_setMeshData {
extern const unsigned char Scaleform_Render_Factors[4];
namespace Scaleform {
namespace Render {
struct TessMesh {
  unsigned fields[8];
};
struct TessVertex {
  float x, y;
  unsigned index;
  unsigned short styles[2], flags, mesh;
};
struct MeshVertex {
  short x, y;
  unsigned color;
  unsigned char factor, weight;
};
class TessBase {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();

  virtual unsigned GetMeshTriangleCount(unsigned) const;
  virtual void GetMesh(unsigned, TessMesh *);
  virtual unsigned GetVertices(TessMesh *, TessVertex *, unsigned);
  virtual void GetTrianglesI16(unsigned, unsigned short *, unsigned, unsigned);
};
class VertexOutput {
public:
  virtual ~VertexOutput();
  virtual void BeginOutput();
  virtual void EndOutput();
  virtual void SetVertices(unsigned, unsigned, const void *, unsigned);
  virtual void SetIndices(unsigned, unsigned, const unsigned short *, unsigned);
};
class TextMeshProvider {
public:
  struct VertexCountType {
    unsigned vertices, triangles;
  };
  void setMeshData(TessBase *, VertexOutput *, const unsigned long *,
                   VertexCountType &);
};
// src: PC_PDB_2019 0x142471fb0
void TextMeshProvider::setMeshData(TessBase *tess, VertexOutput *verOut,
                                   const unsigned long *colors,
                                   VertexCountType &verCount) {
  TessMesh tessMesh;
  TessVertex tessVer[64];
  MeshVertex vertices[64];
  unsigned short tri[64 * 3];
  tess->GetMesh(0, &tessMesh);
  unsigned count;
  while ((count = tess->GetVertices(&tessMesh, tessVer, 64)) != 0) {
    for (unsigned i = 0; i < count; ++i) {
      const TessVertex &v = tessVer[i];
      MeshVertex &out = vertices[i];
      out.x = (short)floorf(v.x < 0 ? v.x - 0.5f : v.x + 0.5f);
      out.y = (short)floorf(v.y < 0 ? v.y - 0.5f : v.y + 0.5f);
      if (v.flags & 16)
        out.color = ((colors[v.styles[0] - 1] | colors[v.styles[1] - 1]) >> 1) &
                    0x7f7f7f7f;
      else
        out.color = colors[v.styles[(v.flags >> 5) & 1] - 1];
      out.factor = Scaleform_Render_Factors[v.flags & 3];
      out.weight = Scaleform_Render_Factors[(v.flags >> 2) & 3];
    }
    verOut->SetVertices(0, verCount.vertices, vertices, count);
    verCount.vertices += count;
  }
  unsigned i = 0;
  unsigned total = tess->GetMeshTriangleCount(0);
  while (i < total) {
    unsigned n = 64;
    if (i + n > total)
      n = total - i;
    if (!n)
      break;
    tess->GetTrianglesI16(0, tri, i, n);
    verOut->SetIndices(0, verCount.triangles * 3, tri, n * 3);
    verCount.triangles += n;
    i += n;
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TextMeshProvider_setMeshData
