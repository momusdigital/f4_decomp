// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp:1325 (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421df510
#include <math.h>
#include <stddef.h>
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
    void    AddRef();
    void    Release();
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
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    C* GetPtr() const { return pObject; }
};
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
    typedef T                                           ValueType;
    ValueType*  Data;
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
class LinearHeap
{
    struct PageType
    {
        UByte* pStart;
        UByte* pEnd;
        UByte* pFree;
    };
public:
    void ClearAndRelease()
    {
        if (MaxPages)
        {
            PageType* page = pPagePool + MaxPages - 1;
            while (MaxPages--)
            {
                if (page->pStart)
                {
                    pHeap->Free(page->pStart);
                }
                --page;
            }
            pHeap->Free(pPagePool);
        }
        pPagePool = pLastPage = 0;
        MaxPages  = 0;
    }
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
    UPInt GetSize() const
    {
        return Size;
    }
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
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
class ThreadCommandQueue
{
};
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
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
    // src: Render/Render_Matrix2x4.h:100
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
    // src: Render/Render_Matrix2x4.h:111 (Tx), :114 (Ty)
    T &Tx()     { return M[0][3]; }
    T &Ty()     { return M[1][3]; }
    const T &Tx()   const   { return M[0][3]; }
    const T &Ty()   const   { return M[1][3]; }
    // src: Render/Render_Matrix2x4.h:212 (GetScale), :223 (GetXScale), :225 (GetYScale)
    T       GetScale() const;
    T       GetXScale() const;
    T       GetYScale() const;
    // src: Render/Render_Matrix2x4.h:373
    static float _sqrt(float arg)
    {
        return sqrtf(arg);
    }
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
// src: Render/Render_Matrix2x4.h:395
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
// src: Render/Render_Matrix2x4.h:975
template<typename T>
T  Matrix2x4<T>::GetXScale() const
{
    return _sqrt((M[0][0]) * (M[0][0]) + (M[1][0]) * (M[1][0]));
}
// src: Render/Render_Matrix2x4.h:981
template<typename T>
T  Matrix2x4<T>::GetYScale() const
{
    return _sqrt((M[1][1]) * (M[1][1]) + (M[0][1]) * (M[0][1]));
}
// src: Render/Render_Matrix2x4.h:1012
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
struct Scale9GridData;
struct Scale9GridInfo : public RefCountBase<Scale9GridInfo, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
// src: Render/Render_ShapeDataDefs.h:74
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
class Image;
class GradientData;
// src: Render/Render_ShapeDataDefs.h:111
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
    Ptr<Image>          pImage;
    Ptr<GradientData>   pGradient;
    Matrix2F            ImageMatrix;
    unsigned            FillMode;
    unsigned            BindIndex;
};
// src: Render/Render_ShapeDataDefs.h:136
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
    float    Dashes[16];
    float    DashStart;
    unsigned DashCount;
};
// src: Render/Render_ShapeDataDefs.h:160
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
    ToleranceParams() ;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class VertexOutput;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
    UPInt       StagingBufferSize;
    UPInt       StagingBufferOffset;
    UPInt       StagingBufferIndexOffset;
    unsigned    PinCount;
    unsigned    VertexCount;
    unsigned    IndexCount;
    virtual void OnStagingNodeEvict();
};
class MeshProvider
{
public:
    virtual void    Release() ;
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
    float       MorphRatio;
public:
    Renderer2DImpl* GetRenderer()     const { return pRenderer2D; }
    const Matrix2F& GetViewMatrix()   const { return ViewMatrix; }
    float           GetMorphRatio()   const { return MorphRatio; }
};
enum MeshGenFlags
{
    Mesh_EdgeAA       = 0x0001,
    Mesh_Mask         = 0x0002,
    Mesh_Scale9       = 0x0008,
};
}}
namespace Scaleform { namespace Render {
class MeshKeySet;
class MeshKey : public ListNode<MeshKey>
{
public:
    enum { MaxKeySize = 20 };
    static bool     CalcMatrixKey(const Matrix2F& m, float* key, Matrix2F* m2);
};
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
struct TessMesh
{
};
struct TessVertex
{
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
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
};
class TransformerBase
{
public:
    virtual ~TransformerBase() {}
};
}}
namespace Scaleform { namespace Render {
struct MeshGenerator;
template<class TransformerType>
class TransformerWrapper : public TransformerBase
{
public:
    const TransformerType* Tr;
    TransformerWrapper() : Tr(0) {}
    TransformerWrapper(const TransformerType* tr) : Tr(tr) {}
};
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
    void     GetStrokeStyle(unsigned idx, StrokeStyleType* p, float morphRatio) const;
private:
    bool tessellateStroke(const Scale9GridInfo* s9g, unsigned strokeStyleIdx, unsigned drawLayerIdx,
                          MeshBase *pmesh, VertexOutput* pout, unsigned meshGenFlags);
    bool createNullMesh(VertexOutput* pout, unsigned drawLayer, unsigned meshGenFlags);
    bool acquireTessMeshes(TessBase* tess, const Matrix2F& mtx, VertexOutput* pout,
                           unsigned drawLayerIdx, unsigned strokeStyleIdx, unsigned meshGenFlags,
                           float morphRatio);
    void addStroke(MeshGenerator* gen, const ToleranceParams& param,
                   const TransformerBase* tr, unsigned startPos,
                   unsigned strokeStyleIdx, float snapOffset,
                   float morphRatio);
    void addStroke(MeshGenerator* gen, TessBase* stroker, const ToleranceParams& param,
                   const TransformerBase* tr, unsigned startPos,
                   unsigned strokeStyleIdx, float snapOffset,
                   float morphRatio);
    ArrayLH_POD<DrawLayerType>  DrawLayers;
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
    unsigned            GetVertexCount()  const ;
    unsigned                GetSrcVertexCount()  const { return (unsigned)SrcVertices.GetSize(); }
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
    bool                                        StrokerMode;
    unsigned                                    VertexLimit;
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
    // src: Render/Render_Stroker.h:162
    void    SetToleranceParam(const ToleranceParams& param);
    // src: Render/Render_Stroker.h:163
    void    SetWidth(CoordType v)           { Width = v/2;  }
    void    SetLineJoin(LineJoinType v)     { LineJoin = v; }
    void    SetStartLineCap(LineCapType v)  { StartLineCap = v; }
    void    SetEndLineCap(LineCapType v)    { EndLineCap = v; }
    void    SetMiterLimit(CoordType v)      { MiterLimit = v; }
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool) ;
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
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
class StrokerAA : public StrokerTypes, public TessBase
{
public:
    struct VertexType
    {
    };
    struct TriangleType
    {
    };
    // src: Render/Render_StrokerAA.h:62
    void        SetToleranceParam(const ToleranceParams& p);
    // src: Render/Render_StrokerAA.h:67
    void        SetSolidWidth(CoordType v)          { WidthLeft = WidthRight = v / 2; }
    // src: Render/Render_StrokerAA.h:71
    void        SetEdgeAAWidth(CoordType v)         { AaWidthLeft = AaWidthRight = v*2; }
    void        SetLineJoin(LineJoinType v)         { LineJoin = v; }
    void        SetStartLineCap(LineCapType v)      { StartLineCap = v; }
    void        SetEndLineCap(LineCapType v)        { EndLineCap = v; }
    void        SetMiterLimit(CoordType v)          { MiterLimit = v; }
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetVertexCount() const ;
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
    // src: Render/Render_Hairliner.h:120
    void SetToleranceParam(const ToleranceParams& param);
    // src: Render/Render_Hairliner.h:121
    void SetWidth(CoordType w) { Width = 2*w; }
    void Tessellate();
    virtual void Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetVertexCount() const ;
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
class HALNotify : public ListNode<HALNotify>
{
public:
    virtual ~HALNotify() ;
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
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
}}
namespace Scaleform { namespace Render {
// src: Render/Render_ShapeMeshProvider.cpp:1325
bool ShapeMeshProvider::tessellateStroke(const Scale9GridInfo* s9g,
                                         unsigned strokeStyleIdx, unsigned drawLayerIdx,
                                         MeshBase *pmesh, VertexOutput* pout,
                                         unsigned meshGenFlags)
{
    Renderer2DImpl* ren = pmesh->GetRenderer();
    MeshGenerator*  gen = ren->GetMeshGen();
    Matrix2F        mtx = pmesh->GetViewMatrix();
    float           morphRatio = pmesh->GetMorphRatio();
    const ToleranceParams& param = ren->GetToleranceParams();
    StrokeStyleType strokeStyle;
    GetStrokeStyle(strokeStyleIdx, &strokeStyle, morphRatio);
    unsigned startPos = GetLayerStartPos(drawLayerIdx);

    if (strokeStyle.Miter < 1.0f)
        strokeStyle.Miter = 1.0f;

    bool hinted = (strokeStyle.Flags & StrokeFlag_StrokeHinting) != 0;
    if (hinted)
    {
        mtx.Tx() = floorf(mtx.Tx() + ((mtx.Tx() < 0) ? -0.5f : +0.5f));
        mtx.Ty() = floorf(mtx.Ty() + ((mtx.Ty() < 0) ? -0.5f : +0.5f));
    }

    Matrix2F m2 = mtx;

    TransformerBase* tr = 0;
    TransformerWrapper<Matrix2F> trAffine;
    TransformerWrapper<Scale9GridInfo> trScale9;

    if (s9g)
    {
        trScale9 = TransformerWrapper<Scale9GridInfo>(s9g);
        tr = &trScale9;
    }
    else
    {
        trAffine = TransformerWrapper<Matrix2F>(&m2);
        tr = &trAffine;
    }

    gen->Clear();

    bool ret = true;
    float widthScale = strokeStyle.Units;
    if (s9g == 0)
    {
        switch(strokeStyle.Flags & StrokeScaling_Mask)
        {
        case StrokeScaling_Normal:      widthScale = mtx.GetScale();  break;
        case StrokeScaling_Horizontal:  widthScale = mtx.GetXScale(); break;
        case StrokeScaling_Vertical:    widthScale = mtx.GetYScale(); break;
        case StrokeScaling_None:                                      break;
        }
    }

    float screenWidth = strokeStyle.Width * widthScale;
    float edgeAAWidth = 0.5f;
    float offset = 0.5f;

    if ((meshGenFlags & Mesh_EdgeAA) == 0 || (meshGenFlags & Mesh_Mask) != 0)
    {
        edgeAAWidth = 0;
        screenWidth = floorf(screenWidth) + 1;
    }

    if (hinted)
    {
        offset = (screenWidth < 1.26f || (int(ceilf(screenWidth-0.25f)) & 1)) ? 0.5f : 0.0f;
    }
    else
    {
        float StrokeOffset = 0.25;
        offset = StrokeOffset;
    }

    bool useStrokerAA = ((strokeStyle.Color >> 24) >= 240) && (strokeStyle.pFill.GetPtr() == 0);
    if (meshGenFlags & Mesh_Mask)
        useStrokerAA = false;

    if (screenWidth < 1.25f && !useStrokerAA && edgeAAWidth > 0)
    {
        gen->mHairliner.SetWidth((screenWidth < 1) ? edgeAAWidth : screenWidth-1 + edgeAAWidth);
        gen->mHairliner.SetToleranceParam(param);
        addStroke(gen, &gen->mHairliner, param, tr, startPos, strokeStyleIdx, offset, morphRatio);
        gen->mHairliner.Tessellate();
        ret = acquireTessMeshes(&gen->mHairliner, m2, pout, drawLayerIdx, strokeStyleIdx,
                                meshGenFlags, morphRatio);
    }
    else
    {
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

        screenWidth -= 2*edgeAAWidth;
        if (screenWidth < 0.1f)
        {
            if (useStrokerAA)
            {
                screenWidth  = 0;
            }
            else
            {
                edgeAAWidth -= 0.05f;
                screenWidth  = 0.1f;
            }
        }

        if (useStrokerAA)
        {
            gen->mStrokerAA.SetSolidWidth(screenWidth);
            gen->mStrokerAA.SetEdgeAAWidth(edgeAAWidth * param.EdgeAAScale);
            gen->mStrokerAA.SetLineJoin(join);
            gen->mStrokerAA.SetStartLineCap(startCap);
            gen->mStrokerAA.SetEndLineCap(endCap);
            gen->mStrokerAA.SetMiterLimit(strokeStyle.Miter);
            gen->mStrokerAA.SetToleranceParam(param);
            addStroke(gen, &gen->mStrokerAA, param, tr, startPos, strokeStyleIdx, offset, morphRatio);
            ret = acquireTessMeshes(&gen->mStrokerAA, m2, pout, drawLayerIdx, strokeStyleIdx,
                                    meshGenFlags, morphRatio);
        }
        else
        {
            gen->mStroker.SetWidth(screenWidth);
            gen->mStroker.SetLineJoin(join);
            gen->mStroker.SetStartLineCap(startCap);
            gen->mStroker.SetEndLineCap(endCap);
            gen->mStroker.SetMiterLimit(strokeStyle.Miter);
            gen->mStroker.SetToleranceParam(param);
            gen->mTess.SetFillRule(Tessellator::FillStroker);
            gen->mTess.SetEdgeAAWidth(edgeAAWidth * param.EdgeAAScale);
            addStroke(gen, param, tr, startPos, strokeStyleIdx, offset, morphRatio);
            gen->mTess.Tessellate();
            ret = acquireTessMeshes(&gen->mTess, m2, pout, drawLayerIdx, strokeStyleIdx,
                                    meshGenFlags, morphRatio);
        }
    }
    gen->Clear();
    return ret;
}
}}
