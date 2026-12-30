// Functions of Scaleform/render/Render_TextMeshProvider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <emmintrin.h>

// @f4 0x142469e80  Scaleform/render/Render_TextMeshProvider.cpp:1965
namespace ns_Scaleform_Render_TextMeshProvider_CalcVectorParams {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142469e80
extern "C" void* memcpy(void* dst, const void* src, size_t count);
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
protected:
    C   *pObject;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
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
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(const Color &c)                                              ;
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
    inline UByte           GetAlpha() const        { return Channels.Alpha; }
    inline UByte           GetRed  () const        { return Channels.Red;  }
    inline UByte           GetGreen() const        { return Channels.Green; }
    inline UByte           GetBlue () const        { return Channels.Blue; }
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
    inline Matrix2x4(const Matrix2x4 &m);
    inline Matrix2x4(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    inline void        SetMatrix(const Matrix2x4 &m);
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
     Matrix2x4&  Prepend       (const Matrix2x4& m);
    inline Matrix2x4&  PrependScaling(T scale);
    inline Matrix2x4&  PrependScaling(T sx, T sy);
    inline Matrix2x4&  AppendTranslation (T sx, T sy);
    inline Matrix2x4&  PrependTranslation(T sx, T sy);
    inline static Matrix2x4        Scaling(T scale);
    inline static Matrix2x4        Scaling(T sx, T sy);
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
inline Matrix2x4<T>       Matrix2x4<T>::Scaling(T s)
{
    return Matrix2x4<T>(s,   0.0, 0.0, 0.0,
                        0.0, s,   0.0, 0.0);
}
template<typename T>
inline Matrix2x4<T>       Matrix2x4<T>::Scaling(T sx, T sy)
{
    return Matrix2x4<T>(sx,  0.0, 0.0, 0.0,
                        0.0, sy,  0.0, 0.0);
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::PrependScaling(T sx, T sy)
{
    return Prepend(Scaling(sx, sy));
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::PrependScaling(T scale)
{
    return PrependScaling(scale, scale);
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::PrependTranslation(T dx, T dy)
{
    M[0][3] += M[0][0] * dx + M[0][1] * dy;
    M[1][3] += M[1][0] * dx + M[1][1] * dy;
    return *this;
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendTranslation (T dx, T dy)
{
    M[0][3] += dx;
    M[1][3] += dy;
    return *this;
}
template<typename T>
Matrix2x4<T>&  Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
{
    Matrix2x4<T> t = *this;
    M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
    M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
    M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
    M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
    M[0][2] = M[1][2] = 0;
    M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
    M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
    return *this;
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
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
    public:
        static Matrix3x4    Scaleform_Render_Cxform_Identity;
        Matrix3x4(const Matrix3x4 &mat)          { *this = mat;  }
        void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
        void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
         void MultiplyMatrix(const Matrix3x4 &m1, const Matrix2x4<T> &m2);
        void Prepend(const Matrix2x4<T> &matrixA)
        {
            Matrix3x4 matrixThis = *this;
            MultiplyMatrix(matrixThis, matrixA);
        }
        inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
        {
            Set(m);
            return *this;
        }
    };
    typedef Matrix3x4<float> Matrix3F;
    template<>
    class Matrix3x4Data<float>
    {
    public:
        static const unsigned Rows = 3;
        __declspec(align(16)) float M[Rows][4];
    };
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
    explicit Cxform(Color color)
    {
        M[0][0] = 0; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = color.GetRed()/255.f; M[1][1] = color.GetGreen()/255.f;
        M[1][2] = color.GetBlue()/255.f; M[1][3] = color.GetAlpha()/255.f;
    }
    void    Append(const Cxform& c);
    static Cxform   Scaleform_Render_Cxform_Identity;
};
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
    class MatrixPool;
}
    using MatrixPoolImpl::HMatrix;
    using MatrixPoolImpl::MatrixPool;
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
    typedef HMatrixConstants::ElementIndex ElementIndex;
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline void      Release();
    inline Matrix2F* GetMatrixPtr();
    inline Matrix3F* GetMatrix3DPtr();
    inline Cxform*   GetCxformPtr();
    inline bool      FormatHasElement(ElementIndex index) const;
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
    void   Release();
    UByte*       GetDataStart()
    { return ((UByte*)this + Pool_DataUnitSize); }
    void*       GetData(ElementIndex index)
    { return (GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize); }
    Matrix2F*   GetMatrixPtr()      { return (Matrix2F*)GetData(Element_Matrix); }
    Matrix3F*   GetMatrix3DPtr()    { return (Matrix3F*)GetData(Element_Matrix); }
    Cxform*     GetCxformPtr()      { return (Cxform*)GetData(Element_Cxform); }
    const ElementsInfo& GetElementInfo() const
    { return Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & Has_TableMask]; }
    bool FormatHasElement(ElementIndex index)
    {
        return (Format & (1<<index)) != 0;
    }
    unsigned GetFormatBits() const { return (unsigned)Format; }
};
inline void      EntryHandle::Release()             { pHeader->Release(); }
inline Matrix2F* EntryHandle::GetMatrixPtr()        { return pHeader->GetMatrixPtr(); }
inline Matrix3F* EntryHandle::GetMatrix3DPtr()      { return pHeader->GetMatrix3DPtr(); }
inline Cxform*   EntryHandle::GetCxformPtr()        { return pHeader->GetCxformPtr(); }
inline bool      EntryHandle::FormatHasElement(ElementIndex index) const
{ return pHeader->FormatHasElement(index); }
inline unsigned  EntryHandle::GetFormatBits() const
{ return pHeader->GetFormatBits(); }
class HMatrix : public HMatrixConstants
{
    EntryHandle *pHandle;
    static EntryHandle NullHandle;
public:
    ~HMatrix()
    {
        if (pHandle != &NullHandle)
            pHandle->Release();
    }
    bool IsNull() const { return pHandle == &NullHandle; }
    void operator = (const HMatrix& other);
    void            SetMatrix2D(const Matrix2F& m);
    void            SetCxform(const Cxform& m);
    void            SetMatrix3D(const Matrix3F& m);
    const Matrix3F& GetMatrix3D() const
    {
        if (!Has3D())
            return Matrix3F::Scaleform_Render_Cxform_Identity;
        return *pHandle->GetMatrix3DPtr();
    }
    const Matrix2F& GetMatrix2D() const
    {
        return *pHandle->GetMatrixPtr();
    }
    const Cxform&   GetCxform() const
    {
        if (!pHandle->FormatHasElement(Element_Cxform))
            return Cxform::Scaleform_Render_Cxform_Identity;
        return *pHandle->GetCxformPtr();
    }
    unsigned  GetFormatBits() const
    {
        return pHandle->GetFormatBits();
    }
    bool Has3D() const { return (GetFormatBits() & Has_3D) != 0; }
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
public:
    HMatrix  CreateMatrix(const Matrix2F& m, unsigned formatBits = Has_2D);
    HMatrix  CreateMatrix(const Matrix3F& m, unsigned formatBits = Has_3D);
};
}}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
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
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
}
namespace Scaleform { namespace Render {
class GradientImage : public Image
{
public:
    struct PtrHashFunctor
    {
    };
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
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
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
enum MeshGenFlags
{
    Mesh_EdgeAA       = 0x0001,
    Mesh_Mask         = 0x0002,
    Mesh_Scale9       = 0x0008,
};
class Mesh : public MeshBase
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
public:
    struct PtrHashFunctor
    {
    };
};
class PrimitiveFillManager : public RefCountBase<PrimitiveFillManager, StatRender_TreeCache_Mem>
{
    typedef HashSetLH<PrimitiveFill*, PrimitiveFill::PtrHashFunctor> FillHashSet;
    typedef HashSetLH<GradientImage*, GradientImage::PtrHashFunctor> GradientHashSet;
private:
    HAL*            pHAL;
    FillHashSet     FillSet;
    GradientHashSet Gradients;
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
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
};
struct PathBasic
{
};
class TessBase
{
public:
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2) = 0;
};
class VertexPath : public TessBase
{
public:
    virtual Matrix2F    StretchTo(float, float, float, float) ;
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
class MeshKey : public ListNode<MeshKey>
{
public:
    enum KeyFlags
    {
        KF_Fill          = 0x0001,
        KF_Stroke        = 0x0002,
        KF_StrokeHinted  = 0x0003,
        KF_KeyTypeMask   = 0x0007,
        KF_Scale9Grid    = 0x0010,
        KF_NormalStroke  = 0x0020,
        KF_EdgeAA        = 0x0040,
        KF_Mask          = 0x0080,
        KF_GradientMorph = 0x0100,
        KF_Degenerate    = 0x8000
    };
    static unsigned GetKeySize(unsigned flags);
    static bool     CalcMatrixKey(const Matrix2F& m, float* key, Matrix2F* m2);
};
class MeshKeySetHandle
{
    friend class MeshKeyManager;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
struct VectorGlyphShape : public MeshProvider_KeySupport, public ListNode<VectorGlyphShape>
{
};
struct GlyphRasterEnt
{
};
struct GlyphTextureEnt
{
};
struct GlyphVectorEnt
{
    Font*   pFont;
    UInt16  GlyphIndex;
    float   FontSize;
    float   x, y;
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
    UInt16              TextureId;
    UInt32              mColor;
    Ptr<PrimitiveFill>  pFill;
    TextEntryUnion      EntryData;
};
struct TextMeshLayer
{
    TextLayerType           Type;
    unsigned                Start;
    unsigned                Count;
    Ptr<Mesh>               pMesh;
    Ptr<MeshKey>            pMeshKey;
    Ptr<VectorGlyphShape>   pShape;
    HMatrix                 M;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
public:
    static unsigned CalcVectorParams(TextMeshLayer& layer, const TextMeshEntry& ent,
                                     const Matrix2F& scalingMtx,
                                     float sizeScale, const HMatrix& m,
                                     Renderer2DImpl* ren, unsigned meshGenFlags, float* keyData);
};
}}
namespace Scaleform { namespace Render {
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
    virtual Matrix2F    StretchTo(float, float, float, float) ;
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
    virtual Matrix2F    StretchTo(float, float, float, float) ;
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
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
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
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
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
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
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
    PrimitiveFillManager    FillManager;
    MatrixPool              MPool;
public:
    MatrixPool&             GetMatrixPool() { return MPool; }
};
}}
namespace Scaleform { namespace Render {
unsigned TextMeshProvider::CalcVectorParams(TextMeshLayer& layer, const TextMeshEntry& ent,
                                            const Matrix2F& scalingMtx,
                                            float sizeScale, const HMatrix& m,
                                            Renderer2DImpl* ren, unsigned meshGenFlags, float* keyData)
{
    const GlyphVectorEnt& vec = ent.EntryData.VectorData;
    if (m.Has3D())
    {
        Matrix2F m2d = Matrix2F::Scaling(sizeScale);
        m2d.AppendTranslation(vec.x, vec.y);
        Matrix3F m3d = m.GetMatrix3D();
        m3d.Prepend(m2d);
        if (layer.M.IsNull())
            layer.M = ren->GetMatrixPool().CreateMatrix(m3d);
        else
            layer.M.SetMatrix3D(m3d);
    }
    else
    {
        Matrix2F m2d = m.GetMatrix2D();
        m2d.PrependTranslation(vec.x, vec.y);
        m2d.PrependScaling(sizeScale);
        if (layer.M.IsNull())
            layer.M = ren->GetMatrixPool().CreateMatrix(m2d);
        else
            layer.M.SetMatrix2D(m2d);
    }
    Cxform colorCx(Color(ent.mColor));
    colorCx.Append(m.GetCxform());
    layer.M.SetCxform(colorCx);
    unsigned flags = MeshKey::KF_Fill;
    if (meshGenFlags & Mesh_EdgeAA) flags |= MeshKey::KF_EdgeAA;
    if (meshGenFlags & Mesh_Mask)   flags |= MeshKey::KF_Mask;
    bool validKey = MeshKey::CalcMatrixKey(scalingMtx, keyData, 0);
    keyData[MeshKey::GetKeySize(flags) - 1] = 0;
    if (!validKey)
        flags |= MeshKey::KF_Degenerate;
    return flags;
}
}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_CalcVectorParams

// @f4 0x14246a8f0  Scaleform/render/Render_TextMeshProvider.cpp:2062
namespace ns_Scaleform_Render_TextMeshProvider_CreateMeshData {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14246a8f0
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
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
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
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return Scaleform_Memory_pGlobalHeap; }
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info); }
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
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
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
public:
    inline void    AddRef() const { RefCount++; }
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
       void* operator new(UPInt sz, Scaleform::MemAddressPtr adr) { void *p = Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(StatType,"C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_RefCount.h",219)); return p; }              void operator delete(void *p, Scaleform::MemAddressPtr) ;
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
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
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline operator C* () const            { return pObject; }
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
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
};
template <class T>
class RectData
{
};
// src: Scaleform GFx 4.3.28, Src/Render/Render_Types2D.h (Rect)
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline void SetRect(T x, T y, const Size<T> &sz)             { SetRect(x, y, x+sz.Width, y+sz.Height); }
    inline void SetRect(const Point<T> &tl, const Size<T> &sz)   { SetRect(tl.x, tl.y, sz); }
    inline void Clear()    { SetRect(Point<T>(0,0),Size<T>(0,0)); }
    inline bool IsEmpty() const    { return (x1 >= x2) || (y1 >= y2); }
    inline Rect<T>& Union(T l, T t, T r, T b);
    inline Rect<T>& Union(const Rect<T> &r)      { return Union(r.x1,r.y1,r.x2,r.y2); }
    inline void UnionRect(Rect<T> *pdest, const Rect<T> &r) const;
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
};
template <class T>
inline Rect<T>& Rect<T>::Union(T left, T top, T right, T bottom)
{
    Rect<T> ur;
    UnionRect(&ur, Rect<T>(left, top, right, bottom));
    SetRect(ur);
    return *this;
}
template <class T>
inline void    Rect<T>::UnionRect(Rect<T> *pdest, const Rect<T> &r) const
{
    pdest->x1 = (x1>r.x1) ? r.x1 : x1;
    pdest->x2 = (x2>r.x2) ? x2   : r.x2;
    pdest->y1 = (y1>r.y1) ? r.y1 : y1;
    pdest->y2 = (y2>r.y2) ? y2   : r.y2;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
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
    LinearHeap(MemoryHeap* heap, UPInt granularity=8192) :
        pHeap(heap),
        Granularity(granularity),
        pPagePool(0),
        pLastPage(0),
        MaxPages(0)
    {}
    ~LinearHeap()
    {
        ClearAndRelease();
    }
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
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    ArrayPaged(LinearHeap* heap) :
        pHeap(heap),
        Size(0),
        NumPages(0),
        MaxPages(0),
        Pages(0)
    {}
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    UPInt GetSize() const
    {
        return Size;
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
template<class C, int InternalSize = 2>
class ArrayReserveLH_Mov
{
    UPInt   Size;
    struct  AllocData
    {
    };
    union {
        AllocData AD;
        UByte     Raw[InternalSize * sizeof(C)];
    };
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix2x4.h (Matrix2x4)
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
    inline Matrix2x4    GetInverse() const;
    inline bool        IsFreeRotation(T epsilon=1e-6f) const;
     void		Transform(Point<T>* result, const Point<T>& p) const;
    inline Point<T>		Transform(const Point<T>& p) const;
    inline void			Transform(T* x, T* y) const;
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
private:
	static float _abs(float arg)
	{
		return fabsf(arg);
	}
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
inline Point<T> Matrix2x4<T>::Transform(const Point<T>& p) const
{
    Point<T> pt;
    Transform(&pt, p);
    return pt;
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
inline bool Matrix2x4<T>::IsFreeRotation(T epsilon) const
{
    Matrix2x4<T> mat2(*this);
    mat2.M[0][3] = 0;
    mat2.M[1][3] = 0;
    Point<T> p10 = mat2.Transform(Point<T>(1,0));
    return _abs(p10.x) > epsilon && _abs(p10.y) > epsilon;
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
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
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
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
};
}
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
class Image;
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
enum TextUnderlineStyle
{
    TextUnderline_Single,
    TextUnderline_Thick,
    TextUnderline_Dotted,
    TextUnderline_DottedThick,
    TextUnderline_Dithered,
    TextUnderline_DitheredThick
};
struct TextureGlyph : public RefCountBase<TextureGlyph, Stat_Default_Mem>
{
};
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
    UInt16              BlurStrength;
    enum FlagsType
    {
        OptRead    = 0x0001,
        AutoFit    = 0x0002,
        Stretch    = 0x0004,
        FauxBold   = 0x0008,
        FauxItalic = 0x0010,
        KnockOut   = 0x0020,
        HideObject = 0x0040,
        FineBlur   = 0x0080,
        BitmapFont = 0x0100,
        UseRaster  = 0x0200,
        ForceVector = 0x0400,
        OutlineMask= 0xF000
    };
    void Clear()
    {
        pFont=0; GlyphIndex=0; FontSize=0; Flags=0;
        BlurX=0; BlurY=0; BlurStrength=16;
    }
    bool     IsOptRead()       const { return (Flags & OptRead) != 0; }
    void SetOptRead(bool f)       { if(f) Flags |= OptRead;    else Flags &= ~OptRead; }
    void SetAutoFit(bool f)       { if(f) Flags |= AutoFit;    else Flags &= ~AutoFit; }
};
struct TextFieldParam
{
    GlyphParam  TextParam;
    GlyphParam  ShadowParam;
    UInt32      ShadowColor;
    float       ShadowOffsetX;
    float       ShadowOffsetY;
    void Clear()
    {
        TextParam.Clear();
        ShadowParam.Clear();
        ShadowColor = 0; ShadowOffsetX = 0; ShadowOffsetY = 0;
    }
    TextFieldParam() { Clear(); }
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
    class MatrixPool;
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
    static ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Has_TableSize];   // src: PC_PDB_2019 (table binding as in verified 0x14246f270)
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
    void operator = (const HMatrix& other);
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
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RenderNotify
{
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
};
}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class FenceImpl
{
    friend class RenderSync;
};
class Fence
{
public:
    void AddRef() { RefCount++; }
    void Release();
private:
    union
    {
        FenceImpl* Data;
        RenderSync*  RSContext;
    };
    UInt16 RefCount;
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class MeshCacheItem;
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
    virtual ~MeshProvider() ;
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
    unsigned    Layer;
    unsigned    MGFlags;
};
class Mesh : public MeshBase
{
public:
    ArrayReserveLH_Mov<MeshCacheItem*> CacheItems;
    Matrix2F VertexMatrix;
    bool     LargeMesh;
    Mesh(Renderer2DImpl* prenderer, MeshProvider *pdataProvider,
         const Matrix2F& viewMatrix, float morphRatio=0,
         unsigned layer=0, unsigned meshGenFlags = 0);
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
};
}}
namespace Scaleform { namespace Render {
class Font;
class TextLayout : public RefCountBase<TextLayout, StatRender_Text_Mem>
{
public:
    enum RecordType
    {
        Record_Char         = 0,
        Record_Color        = 1,
        Record_Background   = 2,
        Record_NewLine      = 3,
        Record_Font         = 4,
        Record_Selection    = 5,
        Record_Underline    = 6,
        Record_Cursor       = 7,
        Record_Image        = 8,
        Record_RefCntData   = 9
    };
    enum CharFlags
    {
        Flag_Invisible  = 0x01,
        Flag_FauxBold   = 0x02,
        Flag_FauxItalic = 0x04
    };
    struct CharRecord
    {
        UByte   Tag;
        UByte   Flags;
        UInt16  GlyphIndex;
        float   Advance;
    };
    struct ColorRecord
    {
        UInt16  Filler;
        UInt32  mColor;
    };
    struct BackgroundRecord
    {
        UByte  Tag;
        UInt32 BackgroundColor;
        UInt32 BorderColor;
    };
    struct FontRecord
    {
        UByte   Tag;
        float   mSize;
        Font*   pFont;
    };
    struct LineRecord
    {
        UByte   Tag;
        float   x, y;
    };
    struct SelectionRecord
    {
        UInt16  Filler;
        UInt32  mColor;
        float   x1,y1,x2,y2;
    };
    struct UnderlineRecord
    {
        UByte   Tag;
        UInt16  Style;
        float   x, y;
        float   Len;
        UInt32  mColor;
    };
    struct CursorRecord
    {
        UByte   Tag;
        UInt32  mColor;
        float   x1,y1,x2,y2;
    };
    struct ImageRecord
    {
        UByte   Tag;
        Image*  pImage;
        float   ScaleX;
        float   ScaleY;
        float   BaseLine;
        float   Advance;
    };
    struct RefCntDataRecord
    {
    };
    union Record
    {
        CharRecord              mChar;
        BackgroundRecord        mBackground;
        FontRecord              mFont;
        ColorRecord             mColor;
        LineRecord              mLine;
        SelectionRecord         mSelection;
        UnderlineRecord         mUnderline;
        CursorRecord            mCursor;
        ImageRecord             mImage;
        RefCntDataRecord        mRefCntData;
    };
    const RectF& GetBounds()         const { return Bounds; }
    const RectF& GetClipBox()        const { return ClipBox; }
    const TextFieldParam& GetParam() const { return Param; }
    RecordType GetRecordType(const Record& rec) const
    {
        return RecordType(rec.mChar.Tag);
    }
    UPInt ReadNext(UPInt pos, Record* rec) const;
private:
    TextFieldParam                          Param;
    RectF                                   Bounds;
    RectF                                   ClipBox;
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
class GlyphRaster : public RefCountBaseNTS<GlyphRaster, StatRender_Font_Mem>
{
};
class GlyphShape : public ShapeDataPacked<ArrayLH_POD<UByte> >
{
};
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
public:
    enum FontFlags
    {
        FF_Italic               = 0x0001,
        FF_Bold                 = 0x0002,
        FF_BoldItalic           = FF_Bold | FF_Italic,
        FF_Style_Mask           = FF_BoldItalic,
        FF_DeviceFont           = 0x0010,
        FF_NativeHinting        = 0x0020,
        FF_NotResolved          = 0x0040,
        FF_RasterOnly           = 0x0080,
        FF_CodePage_Mask        = 0x0300,
        FF_CodePage_Unicode     = 0x0000,
        FF_CodePage_Ansi        = 0x0100,
        FF_CodePage_ShiftJis    = 0x0200,
        FF_CreateFont_Mask     = FF_Style_Mask | FF_CodePage_Mask,
        FF_GlyphShapesStripped  = 0x1000,
        FF_HasLayout            = 0x2000,
        FF_WideCodes            = 0x4000,
        FF_PixelAligned         = 0x8000,
        FF_DistanceFieldAlpha   = 0x10000
    };
    virtual const char* GetName() const = 0;
    virtual int    GetGlyphIndex(UInt16 code) = 0;
    virtual float  GetAdvance(unsigned glyphIndex) const = 0;
    virtual float  GetKerningAdjustment(unsigned lastCode, unsigned thisCode) const = 0;
    virtual float  GetGlyphWidth(unsigned glyphIndex) const = 0;
    virtual float  GetGlyphHeight(unsigned glyphIndex) const = 0;
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const = 0;
    virtual bool IsHintedVectorGlyph(unsigned glyphIndex, unsigned hintedSize) const;
    virtual bool IsHintedRasterGlyph(unsigned glyphIndex, unsigned hintedSize) const;
    virtual const TextureGlyph* GetTextureGlyph(unsigned glyphIndex) const ;
    virtual void*       GetTextureGlyphData() const ;
    virtual void        SetTextureGlyphData(void*) ;
    virtual float GetTextureGlyphHeight() const ;
    virtual const ShapeDataInterface* GetPermanentGlyphShape(unsigned glyphIndex) const = 0;
    virtual bool GetTemporaryGlyphShape(unsigned glyphIndex, unsigned hintedSize, GlyphShape* shape);
    virtual bool GetGlyphRaster(unsigned glyphIndex, unsigned hintedSize, GlyphRaster* raster);
    virtual int         GetCharValue(unsigned glyphIndex) const ;
    virtual unsigned    GetGlyphShapeCount() const ;
    virtual bool        HasVectorOrRasterGlyphs() const ;
    virtual String      GetCharRanges() const ;
    virtual float       GetNominalGlyphWidth() const  ;
    virtual float       GetNominalGlyphHeight() const ;
    bool        IsRasterOnly() const        { return (Flags & FF_RasterOnly) != 0; }
protected:
    float    Ascent;
    float    Descent;
    float    Leading;
    unsigned Flags;
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class MeshKey : public ListNode<MeshKey>
{
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
class TextPrimitiveBundle;
class BundleEntry;
struct TextNotifier;
struct VectorGlyphShape : public MeshProvider_KeySupport, public ListNode<VectorGlyphShape>
{
};
struct GlyphRasterEnt
{
    float            Coord[4];
};
struct GlyphTextureEnt
{
    float               Coord[4];
};
struct GlyphVectorEnt
{
    Font*   pFont;
    UInt16  GlyphIndex;
    float   FontSize;
    float   x, y;
};
struct BackgroundEnt
{
};
struct SelectionEnt
{
    float   Coord[4];
};
struct UnderlineEnt
{
};
struct TextImageEnt
{
    float   Coord[4];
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
struct TmpTextMeshEntry
{
    UInt16              LayerType;
    UInt16              TextureId;
    unsigned            EntryIdx;
    UInt32              mColor;
    PrimitiveFill*      pFill;
    TextEntryUnion      EntryData;
};
struct TmpTextMeshLayer
{
};
struct TextMeshEntry
{
};
struct TmpTextStorage
{
    Render::LinearHeap                         LHeap;
    Render::ArrayPaged<TmpTextMeshEntry, 6, 4> Entries;
    Render::ArrayPaged<TmpTextMeshLayer, 4, 4> Layers;
    TmpTextStorage(MemoryHeap* heap) :
        LHeap(heap),
        Entries(&LHeap),
        Layers(&LHeap)
    {}
};
struct TextMeshLayer
{
    TextLayerType           Type;
    unsigned                Start;
    unsigned                Count;
    Ptr<Mesh>               pMesh;
    Ptr<MeshKey>            pMeshKey;
    Ptr<VectorGlyphShape>   pShape;
    HMatrix                 M;
    Ptr<PrimitiveFill>      pFill;
    float                   SizeScale;
};
struct GlyphRunData
{
    TextFieldParam      Param;
    RectF               Bounds;
    Font*               pFont;
    FontCacheHandle*    pFontHandle;
    float               FontSize;
    unsigned            VectorSize;
    unsigned            RasterSize;
    float               NomWidth;
    float               NomHeight;
    float               TexHeight;
    UInt32              mColor;
    float               NewLineX;
    float               NewLineY;
    RectF               GlyphBounds;
    Matrix2F            DirMtx;
    Matrix2F            InvMtx;
    float               HeightRatio;
    unsigned            HintedNomHeight;
    const ShapeDataInterface* pShape;
    const GlyphRaster*        pRaster;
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
    void UnpinSlots();
    Fence* GetLatestFence() const;
    bool CreateMeshData(const TextLayout* layout, Renderer2DImpl* ren,
                        const HMatrix& m, const Matrix4F& m4, const Viewport& vp,
                        unsigned meshGenFlags);
private:
    void addBackground(TmpTextStorage& storage, UInt32 color, UInt32 borderColor, const RectF& rect);
    void addSelection(TmpTextStorage& storage, UInt32 color, const RectF& rect);
    void addCursor(TmpTextStorage& storage, UInt32 color, const RectF& rect);
    void addUnderline(TmpTextStorage& storage, UInt32 color, TextUnderlineStyle style, float x, float y, float len);
    void addImage(TmpTextStorage& storage, const GlyphRunData& data, Image* img,
                  float scaleX, float scaleY, float baseLine, bool snap);
    void addMask(TmpTextStorage& storage);
    void sortEntries(TmpTextStorage& storage);
    static float calcHeightRatio(const HMatrix& m, const Matrix4F& m4, const Viewport& vp);
    bool addGlyph(TmpTextStorage& storage, GlyphRunData& data, unsigned glyphIndex,
                  bool fauxBold, bool fauxItalic, bool snap, unsigned meshGenFlags);
    void createVectorGlyph(unsigned layerIdx, Renderer2DImpl* ren, const HMatrix& m, unsigned meshGenFlags);
    float snapY(const GlyphRunData& data) const;
    GlyphCache*                 pCache;
    unsigned                    Flags;
    ArrayDH_POD<TextNotifier*>  Notifiers;
    ArrayDH    <TextMeshEntry>  Entries;
    ArrayDH    <TextMeshLayer>  Layers;
    UPInt                PinCount;
    TextPrimitiveBundle* pBundle;
    BundleEntry*         pBundleEntry;
    float                HeightRatio;
    RectF                ClipBox;
    RectF                ClearBox;
    RectF                Bounds;
    Renderer2DImpl*      pRenderer;
};
}}
namespace Scaleform { namespace Render {
class GlyphCacheConfig
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphSlot;
struct TextNotifier : public ListNode<TextNotifier>
{
    TextMeshProvider* pText;
    GlyphSlot*        pSlot;
};
class GlyphQueue
{
public:
    static void UnpinSlot(GlyphSlot* slot, Fence* fence);
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    void UnpinSlot(GlyphSlot* s, Fence*f) { Queue.UnpinSlot(s,f); }
    PrimitiveFill* GetFill(TextLayerType type, unsigned textureId);
    FontCacheHandle* RegisterFont(Font* font);
private:
    GlyphQueue              Queue;
};
}}
namespace Scaleform { namespace Render {
void TextMeshProvider::UnpinSlots()
{
    Ptr<Fence> fence = GetLatestFence();
    for(UPInt i = 0; i < Notifiers.GetSize(); ++i)
    {
        pCache->UnpinSlot(Notifiers[i]->pSlot, fence);
    }
}
void TextMeshProvider::addSelection(TmpTextStorage& storage, UInt32 color, const RectF& rect)
{
    TmpTextMeshEntry e;
    e.LayerType = TextLayer_Selection;
    e.TextureId = 0;
    e.EntryIdx  = (unsigned)storage.Entries.GetSize();
    e.mColor    = color;
    e.pFill     = pCache->GetFill(TextLayer_Selection, 0);
    e.pFill->AddRef();
    e.EntryData.SelectionData.Coord[0] = rect.x1;
    e.EntryData.SelectionData.Coord[1] = rect.y1;
    e.EntryData.SelectionData.Coord[2] = rect.x2;
    e.EntryData.SelectionData.Coord[3] = rect.y2;
    storage.Entries.PushBack(e);
}
void TextMeshProvider::addCursor(TmpTextStorage& storage, UInt32 color, const RectF& rect)
{
    TmpTextMeshEntry e;
    e.LayerType = TextLayer_Cursor;
    e.TextureId = 0;
    e.EntryIdx  = (unsigned)storage.Entries.GetSize();
    e.mColor    = color;
    e.pFill     = pCache->GetFill(TextLayer_Cursor, 0);
    e.pFill->AddRef();
    e.EntryData.SelectionData.Coord[0] = rect.x1;
    e.EntryData.SelectionData.Coord[1] = rect.y1;
    e.EntryData.SelectionData.Coord[2] = rect.x2;
    e.EntryData.SelectionData.Coord[3] = rect.y2;
    storage.Entries.PushBack(e);
}
float TextMeshProvider::snapY(const GlyphRunData& data) const
{
    float x = data.NewLineX;
    float y = data.NewLineY;
    data.DirMtx.Transform(&x, &y);
    y = floorf(y + 0.5f);
    data.InvMtx.Transform(&x, &y);
    return y;
}
bool TextMeshProvider::CreateMeshData(const TextLayout* layout, Renderer2DImpl* ren,
                                      const HMatrix& m, const Matrix4F& m4,
                                      const Viewport& vp, unsigned meshGenFlags)
{
    pRenderer = ren;
    TmpTextStorage storage(Memory::GetGlobalHeap());
    Flags &= ~(BF_Created | BF_HasVectorGlyphs | BF_HasUnderlines);
    Matrix2F viewMatrix = m.GetMatrix2D();
    bool snap = !(m.Has3D() || viewMatrix.IsFreeRotation());
    GlyphRunData data;
    data.Param      = layout->GetParam();
    data.Bounds     = layout->GetBounds();
    data.pFont      = 0;
    data.pFontHandle= 0;
    data.FontSize   = 0;
    data.VectorSize = 0;
    data.RasterSize = 0;
    data.NomWidth   = 0;
    data.NomHeight  = 0;
    data.TexHeight  = 0;
    data.mColor     = 0;
    data.NewLineX   = 0;
    data.NewLineY   = 0;
    data.GlyphBounds= RectF(0,0,0,0);
    data.DirMtx     = m.GetMatrix2D();
    data.InvMtx     = data.DirMtx.GetInverse();
    data.HeightRatio= calcHeightRatio(m, m4, vp);
    data.HintedNomHeight = 0;
    HeightRatio = data.HeightRatio;
    if (m.Has3D())
    {
        data.Param.TextParam.SetOptRead(false);
        data.Param.TextParam.SetAutoFit(false);
        data.Param.ShadowParam.SetOptRead(false);
        data.Param.ShadowParam.SetAutoFit(false);
    }
    Bounds = layout->GetBounds();
    Flags &= ~BF_Clip;
    ClipBox = layout->GetClipBox();
    if (!ClipBox.IsEmpty())
        Flags |= BF_Clip;
    Font* font = 0;
    Flags |= BF_Creating;
    TextLayout::Record rec;
    UPInt pos = 0;
    bool cacheIsOK = true;
    while(cacheIsOK && (pos = layout->ReadNext(pos, &rec)) != 0)
    {
        switch(layout->GetRecordType(rec))
        {
        case TextLayout::Record_Char:
            ((void)0);
            if ((rec.mChar.Flags & TextLayout::Flag_Invisible) == 0)
            {
                cacheIsOK = addGlyph(storage, data, rec.mChar.GlyphIndex,
                    (rec.mChar.Flags & TextLayout::Flag_FauxBold) != 0,
                    (rec.mChar.Flags & TextLayout::Flag_FauxItalic) != 0,
                    snap, meshGenFlags);
            }
            else
            {
                cacheIsOK = true;
            }
            data.NewLineX += rec.mChar.Advance;
            break;
        case TextLayout::Record_Color:
            data.mColor = rec.mColor.mColor;
            break;
        case TextLayout::Record_Background:
            addBackground(storage, rec.mBackground.BackgroundColor, rec.mBackground.BorderColor, data.Bounds);
            break;
        case TextLayout::Record_NewLine:
            data.NewLineX = rec.mLine.x;
            data.NewLineY = rec.mLine.y;
            if (snap &&
                ((data.pFont && data.pFont->IsRasterOnly()) ||
                 data.Param.TextParam.IsOptRead()))
            {
                data.NewLineY = snapY(data);
            }
            break;
        case TextLayout::Record_Font:
            font = rec.mFont.pFont;
            data.pFont = font;
            data.pFontHandle = pCache->RegisterFont(font);
            data.FontSize    = rec.mFont.mSize;
            data.TexHeight   = font->GetTextureGlyphHeight();
            if (snap && data.pFont && data.pFont->IsRasterOnly())
            {
                data.NewLineY = snapY(data);
            }
            break;
        case TextLayout::Record_Selection:
            addSelection(storage, rec.mSelection.mColor,
                RectF(rec.mSelection.x1, rec.mSelection.y1, rec.mSelection.x2, rec.mSelection.y2));
            break;
        case TextLayout::Record_Underline:
            addUnderline(storage, rec.mUnderline.mColor, (TextUnderlineStyle)rec.mUnderline.Style,
                rec.mUnderline.x, rec.mUnderline.y, rec.mUnderline.Len);
            Flags |= BF_HasUnderlines;
            break;
        case TextLayout::Record_Cursor:
            addCursor(storage, rec.mCursor.mColor,
                RectF(rec.mCursor.x1, rec.mCursor.y1, rec.mCursor.x2, rec.mCursor.y2));
            break;
        case TextLayout::Record_Image:
            addImage(storage, data, rec.mImage.pImage,
                rec.mImage.ScaleX, rec.mImage.ScaleY, rec.mImage.BaseLine, snap);
            data.NewLineX += rec.mImage.Advance;
            break;
        case TextLayout::Record_RefCntData:
            break;
        }
    }
    UPInt i;
    if ((Flags & BF_Clip) && (Flags & (BF_HasVectorGlyphs | BF_HasUnderlines)))
    {
        addMask(storage);
        bool first = true;
        ClearBox.Clear();
        for (i = 0; i < storage.Entries.GetSize(); ++i)
        {
            TmpTextMeshEntry& ent = storage.Entries[i];
            RectF bounds(0,0,0,0);
            switch(ent.LayerType)
            {
            case TextLayer_RasterText:
                bounds.x1 = ent.EntryData.RasterData.Coord[0];
                bounds.y1 = ent.EntryData.RasterData.Coord[1];
                bounds.x2 = ent.EntryData.RasterData.Coord[2];
                bounds.y2 = ent.EntryData.RasterData.Coord[3];
                break;
            case TextLayer_PackedText:
                bounds.x1 = ent.EntryData.PackedData.Coord[0];
                bounds.y1 = ent.EntryData.PackedData.Coord[1];
                bounds.x2 = ent.EntryData.PackedData.Coord[2];
                bounds.y2 = ent.EntryData.PackedData.Coord[3];
                break;
            case TextLayer_Images:
                bounds.x1 = ent.EntryData.ImageData.Coord[0];
                bounds.y1 = ent.EntryData.ImageData.Coord[1];
                bounds.x2 = ent.EntryData.ImageData.Coord[2];
                bounds.y2 = ent.EntryData.ImageData.Coord[3];
                break;
            case TextLayer_Shapes:
                {
                    const GlyphVectorEnt& vec = ent.EntryData.VectorData;
                    float sizeScale = vec.FontSize / vec.pFont->GetNominalGlyphHeight();
                    vec.pFont->GetGlyphBounds(vec.GlyphIndex, &bounds);
                    bounds.x1 = bounds.x1 * sizeScale + vec.x;
                    bounds.y1 = bounds.y1 * sizeScale + vec.y;
                    bounds.x2 = bounds.x2 * sizeScale + vec.x;
                    bounds.y2 = bounds.y2 * sizeScale + vec.y;
                    ent.LayerType = TextLayer_Shapes_Masked;
                }
                break;
            }
            if (!bounds.IsEmpty())
            {
                if (first)
                    ClearBox = bounds;
                else
                    ClearBox.Union(bounds);
                first = false;
            }
            if (ent.LayerType == TextLayer_Underline)
                ent.LayerType  = TextLayer_Underline_Masked;
        }
        float pad = 1/HeightRatio;
        ClearBox.x1 -= pad;
        ClearBox.y1 -= pad;
        ClearBox.x2 += pad;
        ClearBox.y2 += pad;
        Flags |= BF_HasMask;
    }
    UnpinSlots();
    Flags &= ~BF_Creating;
    sortEntries(storage);
    for(i = 0; i < Layers.GetSize(); ++i)
    {
        TextMeshLayer& layer = Layers[i];
        if (layer.Type == TextLayer_Shapes || layer.Type == TextLayer_Shapes_Masked)
        {
            createVectorGlyph((unsigned)i, ren, m, meshGenFlags);
            Flags |= BF_HasVectorGlyphs;
        }
        else
        {
            layer.M = m;
            layer.pMesh = *new((Scaleform::MemAddressPtr)(this))
                Mesh(ren, this, viewMatrix, 0, (unsigned)i, meshGenFlags);
        }
    }
    Flags |= BF_Created;
    return true;
}
}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_CreateMeshData

// @f4 0x14246d450  Scaleform/render/Render_TextMeshProvider.cpp:1110
namespace ns_Scaleform_Render_TextMeshProvider_UpdateMaskClearBounds {
namespace Scaleform {

namespace Render {

template <class T>
class Rect {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class __declspec(align(16)) Matrix2x4 {
public:
    T M[2][4];

    Matrix2x4() {}
    Matrix2x4(const Matrix2x4<T>& m) {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }

    void SetInverse(const Matrix2x4<T>& m);
    Matrix2x4<T>& Append(const Matrix2x4<T>& m);

    Matrix2x4<T>& Invert() {
        SetInverse(Matrix2x4<T>(*this));
        return *this;
    }

    Matrix2x4<T>& SetParlToParl(const T* src, const T* dst) {
        M[0][0] = src[2] - src[0];
        M[0][1] = src[4] - src[0];
        M[0][2] = 0;
        M[0][3] = src[0];
        M[1][0] = src[3] - src[1];
        M[1][1] = src[5] - src[1];
        M[1][2] = 0;
        M[1][3] = src[1];
        Matrix2x4<T> m;
        m.M[0][0] = dst[2] - dst[0];
        m.M[0][1] = dst[4] - dst[0];
        m.M[0][2] = 0;
        m.M[0][3] = dst[0];
        m.M[1][0] = dst[3] - dst[1];
        m.M[1][1] = dst[5] - dst[1];
        m.M[1][2] = 0;
        m.M[1][3] = dst[1];
        Invert();
        Append(m);
        return *this;
    }

    Matrix2x4<T>& SetRectToRect(T sx1, T sy1, T sx2, T sy2, T dx1, T dy1, T dx2, T dy2) {
        T src[6] = { sx1, sy1, sx2, sy1, sx2, sy2 };
        T dst[6] = { dx1, dy1, dx2, dy1, dx2, dy2 };
        return SetParlToParl(src, dst);
    }
};

template <class T>
class __declspec(align(16)) Matrix3x4 {
public:
    T M[3][4];

    Matrix3x4() {}
    Matrix3x4(const Matrix3x4<T>& m) {
        const uint32_t* s = reinterpret_cast<const uint32_t*>(m.M);
        uint32_t* d = reinterpret_cast<uint32_t*>(M);
        d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
        d[4] = s[4]; d[5] = s[5]; d[6] = s[6]; d[7] = s[7];
        d[8] = s[8]; d[9] = s[9]; d[10] = s[10]; d[11] = s[11];
    }

    void MultiplyMatrix(const Matrix3x4<T>& m1, const Matrix2x4<T>& m2);

    void Prepend(const Matrix2x4<T>& m) {
        MultiplyMatrix(Matrix3x4<T>(*this), m);
    }
};

namespace MatrixPoolImpl {

struct DataHeader {
    uint64_t pad0;
    uint32_t RefCount;
    uint8_t padC[3];
    uint8_t Format;

    void AddRef() {
        ++RefCount;
    }

    void Release();
};

struct EntryHandle {
    DataHeader* pHeader;
};

extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16][5];
extern EntryHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

class HMatrixConstants {
public:
    enum {
        Has_3D = 0x10
    };
};

class HMatrix : public HMatrixConstants {
public:
    EntryHandle* pHandle;

    HMatrix(const HMatrix& src) : pHandle(src.pHandle) {
        if (pHandle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {
            pHandle->pHeader->AddRef();
        }
    }

    ~HMatrix() {
        if (pHandle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {
            pHandle->pHeader->Release();
        }
    }

    void operator=(const HMatrix& src);

    bool IsNull() const {
        return pHandle == &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
    }

    bool Is3D() const {
        return (pHandle->pHeader->Format & Has_3D) != 0;
    }

    const Matrix2x4<float>& GetMatrix2D() const {
        DataHeader* h = pHandle->pHeader;
        int offset = static_cast<int>(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[h->Format & 0xF][4]) << 4;
        return *reinterpret_cast<const Matrix2x4<float>*>(reinterpret_cast<const uint8_t*>(h + 1) + offset);
    }

    const Matrix3x4<float>& GetMatrix3D() const {
        DataHeader* h = pHandle->pHeader;
        int offset = static_cast<int>(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[h->Format & 0xF][4]) << 4;
        return *reinterpret_cast<const Matrix3x4<float>*>(reinterpret_cast<const uint8_t*>(h + 1) + offset);
    }

    void SetMatrix2D(const Matrix2x4<float>& m);
    void SetMatrix3D(const Matrix3x4<float>& m);
};

class MatrixPool {
public:
    HMatrix CreateMatrix(const Matrix2x4<float>& m, unsigned int formatBits);
    HMatrix CreateMatrix(const Matrix3x4<float>& m, unsigned int formatBits);
};

} // namespace MatrixPoolImpl

class Renderer2DImpl {
public:
    uint8_t pad[0xd48];
    MatrixPoolImpl::MatrixPool MPool;
};

class TextMeshProvider {
public:
    uint8_t pad0[0xc0];
    Rect<float> ClearBox;
    Rect<float> Bounds;
    Renderer2DImpl* pRenderer;
    MatrixPoolImpl::HMatrix ClearBounds;

    MatrixPoolImpl::HMatrix UpdateMaskClearBounds(MatrixPoolImpl::HMatrix viewMat);
};

// src: PC_PDB_2019 0x14246d450
MatrixPoolImpl::HMatrix TextMeshProvider::UpdateMaskClearBounds(MatrixPoolImpl::HMatrix viewMat) {
    Matrix2x4<float> m2d;
    m2d.SetRectToRect(0.0f, 0.0f, 1.0f, 1.0f, ClearBox.x1, ClearBox.y1, ClearBox.x2, ClearBox.y2);

    if (viewMat.Is3D()) {
        Matrix3x4<float> m3d = viewMat.GetMatrix3D();
        m3d.Prepend(m2d);
        if (ClearBounds.IsNull()) {
            ClearBounds = pRenderer->MPool.CreateMatrix(m3d, MatrixPoolImpl::HMatrix::Has_3D);
        } else {
            ClearBounds.SetMatrix3D(m3d);
        }
    } else {
        m2d.Append(viewMat.GetMatrix2D());
        if (ClearBounds.IsNull()) {
            ClearBounds = pRenderer->MPool.CreateMatrix(m2d, 0);
        } else {
            ClearBounds.SetMatrix2D(m2d);
        }
    }

    return ClearBounds;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TextMeshProvider_UpdateMaskClearBounds

// @f4 0x14246e000  Scaleform/render/Render_TextMeshProvider.cpp:1585
namespace ns_Scaleform_Render_TextMeshProvider_addImage {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14246e000
extern "C" float floorf(float x);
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
     void    Scaleform_RefCountImpl_AddRef();
     void    Scaleform_RefCountImpl_Release();
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      Scaleform_RefCountImpl_AddRef();
    virtual void      Scaleform_RefCountImpl_Release();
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
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->Scaleform_RefCountImpl_AddRef();
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
        pObject = psrc;
        return *this;
    }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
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
};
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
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
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    UPInt GetSize() const
    {
        return Size;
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
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
};
}}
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
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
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
};
enum WrapMode
{
    Wrap_Repeat  = 0x00,
    Wrap_Clamp   = 0x01,
    Wrap_Mask    = 0x01,
    Wrap_Count   = 2
};
enum SampleMode
{
    Sample_Point = 0x00,
    Sample_Linear= 0x02,
    Sample_Mask  = 0x02,
    Sample_Count = 2,
    Sample_Shift = 1
};
struct ImageFillMode
{
    UByte Fill;
    ImageFillMode() : Fill(Wrap_Repeat|Sample_Point) { }
    ImageFillMode(WrapMode wrap, SampleMode sample) : Fill ((UByte)(wrap|sample)) { }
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
struct TextFieldParam
{
    GlyphParam  TextParam;
    GlyphParam  ShadowParam;
    UInt32      ShadowColor;
    float       ShadowOffsetX;
    float       ShadowOffsetY;
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
}}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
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
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetNodeEntry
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
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
}
namespace Scaleform { namespace Render {
class GradientImage : public Image
{
public:
    struct PtrHashFunctor
    {
    };
};
}}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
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
};
enum PrimitiveFillType
{
    PrimFill_None,
    PrimFill_Mask,
    PrimFill_SolidColor,
    PrimFill_VColor,
    PrimFill_VColor_EAlpha,
    PrimFill_Texture,
    PrimFill_Texture_EAlpha,
    PrimFill_Texture_VColor,
    PrimFill_Texture_VColor_EAlpha,
    PrimFill_2Texture,
    PrimFill_2Texture_EAlpha,
    PrimFill_UVTexture,
    PrimFill_UVTextureAlpha_VColor,
    PrimFill_UVTextureDFAlpha_VColor,
    PrimFill_Type_Count
};
struct PrimitiveFillData
{
    PrimitiveFillType Type;
    Color             SolidColor;
    ImageFillMode     FillModes[2];
    Ptr<Texture>      Textures[2];
    const VertexFormat* pFormat;
    PrimitiveFillData(PrimitiveFillType type, const VertexFormat* format,
                      Texture* texture0, ImageFillMode fm0 = ImageFillMode(),
                      Texture* texture1 = 0, ImageFillMode fm1 = ImageFillMode())
        : Type(type), SolidColor(0), pFormat(format)
    {
        FillModes[0] = fm0;
        FillModes[1] = fm1;
        Textures[0]  = texture0;
        Textures[1]  = texture1;
    }
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class PrimitiveFillManager : public RefCountBase<PrimitiveFillManager, StatRender_TreeCache_Mem>
{
public:
    PrimitiveFill* CreateFill(const PrimitiveFillData& initdata);
};
class CacheBase
{
public:
    virtual ~CacheBase() ;
};
}}
namespace Scaleform { namespace Render {
class Font;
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
struct TmpTextMeshEntry
{
    UInt16              LayerType;
    UInt16              TextureId;
    unsigned            EntryIdx;
    UInt32              mColor;
    PrimitiveFill*      pFill;
    TextEntryUnion      EntryData;
};
struct TmpTextStorage
{
    Render::LinearHeap                         LHeap;
    Render::ArrayPaged<TmpTextMeshEntry, 6, 4> Entries;
};
struct GlyphRunData
{
    TextFieldParam      Param;
    RectF               Bounds;
    Font*               pFont;
    FontCacheHandle*    pFontHandle;
    float               FontSize;
    unsigned            VectorSize;
    unsigned            RasterSize;
    float               NomWidth;
    float               NomHeight;
    float               TexHeight;
    UInt32              mColor;
    float               NewLineX;
    float               NewLineY;
    RectF               GlyphBounds;
    Matrix2F            DirMtx;
    Matrix2F            InvMtx;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
public:
    virtual bool        GetData(MeshBase *mesh, VertexOutput* out, unsigned meshGenFlags);
private:
    void addImage(TmpTextStorage& storage, const GlyphRunData& data, Image* img,
                  float scaleX, float scaleY, float baseLine, bool snap);
    float snapX(const GlyphRunData& data) const;
    GlyphCache*                 pCache;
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
class StrokerTypes
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    TextureManager*         GetTextureManager()         { return pTexMan; }
    PrimitiveFillManager*   GetPrimitiveFillManager()   { return pFillMan; }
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
    static VertexFormat  Scaleform_Render_ImageGlyphVertex_Format;
};
void TextMeshProvider::addImage(TmpTextStorage& storage, const GlyphRunData& data,
                                Image* img, float scaleX, float scaleY, float baseLine, bool snap)
{
    float data_NewLineX = data.NewLineX;
    float data_NewLineY = data.NewLineY - baseLine * scaleY;
    if (snap)
        data_NewLineX = snapX(data);
    TmpTextMeshEntry e;
    e.LayerType = (UInt16)TextLayer_Images;
    e.TextureId = 0;
    e.EntryIdx  = (unsigned)storage.Entries.GetSize();
    PrimitiveFillData fillData(PrimFill_UVTexture, &ImageGlyphVertex::Scaleform_Render_ImageGlyphVertex_Format,
                               img->GetTexture(pCache->GetTextureManager()),
                               ImageFillMode(Wrap_Clamp, Sample_Linear));
    e.pFill = pCache->GetPrimitiveFillManager()->CreateFill(fillData);
    e.EntryData.ImageData.Coord[0] = data_NewLineX;
    e.EntryData.ImageData.Coord[1] = data_NewLineY;
    e.EntryData.ImageData.Coord[2] = data_NewLineX + (float)img->GetSize().Width * scaleX;
    e.EntryData.ImageData.Coord[3] = data_NewLineY + (float)img->GetSize().Height * scaleY;
    e.EntryData.ImageData.pImage   = img;
    storage.Entries.PushBack(e);
}
float TextMeshProvider::snapX(const GlyphRunData& data) const
{
    float x = data.NewLineX;
    float y = data.NewLineY;
    data.DirMtx.Transform(&x, &y);
    x = floorf(x + 0.5f);
    data.InvMtx.Transform(&x, &y);
    return x;
}
}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_addImage

// @f4 0x14246eb60  Scaleform/render/Render_TextMeshProvider.cpp:1716
namespace ns_Scaleform_Render_TextMeshProvider_addTextureGlyph {
extern void Scaleform_RefCountImpl_AddRef(void *);
extern void Scaleform_RefCountImpl_Release(void *);
extern void Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry(void *, unsigned __int64);
extern char Scaleform_Render_RasterGlyphVertex_Format[], Scaleform_Render_ImageGlyphVertex_Format[];

namespace Scaleform { class MemoryHeap; namespace Render {
struct Texture;
class TextureManager;
template<class T> struct Size { T Width, Height; };
template<class T> struct Rect { T x1,y1,x2,y2; };
template<class T> class Matrix2x4;
class ImageData;
class Palette;
class ImageUpdate;
class Image {
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
    virtual unsigned GetImageType() const;
    virtual unsigned GetFormat() const;
    virtual Size<unsigned long> GetSize() const;
    virtual Rect<unsigned long> GetRect() const;
    virtual unsigned GetMipmapCount() const;
    virtual bool Decode(ImageData *,void (*)(unsigned char *, const unsigned char *, unsigned __int64, Palette *,void *),void *) const;
    virtual Image *GetAsImage();
    virtual bool IsDelegate() const;
    virtual Image *CreateSubImage(const Rect<unsigned long> &, Scaleform::MemoryHeap *);
    virtual unsigned GetUse() const;
    virtual void SetMatrix(const Matrix2x4<float>&,Scaleform::MemoryHeap *);
    virtual void GetMatrix(Matrix2x4<float> *) const;
    virtual void SetMatrixInverse(const Matrix2x4<float>&,Scaleform::MemoryHeap *);
    virtual bool GetMatrixInverse(Matrix2x4<float> *) const;
    virtual bool Map(ImageData *,unsigned,unsigned);
    virtual bool Unmap();
    virtual bool Update(ImageUpdate *);
    virtual bool Update();
    virtual Texture *GetTexture(TextureManager *);
};
struct TexturePtr {
    Texture *pObject;
    TexturePtr() : pObject(0) {}
    ~TexturePtr() { if (pObject) Scaleform_RefCountImpl_Release(pObject); }
    TexturePtr &operator=(Texture *ptr) {
        if (ptr) Scaleform_RefCountImpl_AddRef(ptr);
        if (pObject) Scaleform_RefCountImpl_Release(pObject);
        pObject = ptr;
        return *this;
    }
};
struct ImageFillMode { unsigned char Fill; ImageFillMode() : Fill(0) {} };
struct PrimitiveFillData {
    unsigned Type, SolidColor;
    ImageFillMode FillModes[2];
    TexturePtr Textures[2];
    const void *pFormat;
    PrimitiveFillData(unsigned type, Texture *texture, const void *format)
        : Type(type), SolidColor(0), pFormat(format) {
        FillModes[0].Fill = 3;
        FillModes[1].Fill = 0;
        Textures[0] = texture;
        Textures[1] = 0;
    }
};
class PrimitiveFill;
class PrimitiveFillManager {
public:
    PrimitiveFill *CreateFill(const PrimitiveFillData &);
};
struct GlyphCache {
    char cacheConfig[104];
    PrimitiveFillManager *pFillMan;
    TextureManager *pTexMan;
    TextureManager *GetTextureManager() const { return pTexMan; }
    PrimitiveFillManager *GetFillManager() const { return pFillMan; }
};
struct RectF { float x1, y1, x2, y2; };
struct PointF { float x, y; };
struct TextureGlyph {
    char referenceInfo[16];
    Image *pImage;
    __declspec(align(16)) RectF UvBounds;
    PointF UvOrigin;
    unsigned BindIndex;
};
struct Font { char metrics[28]; unsigned Flags; };
struct GlyphRunData {
    char Param[64];
    RectF Bounds;
    Font *pFont;
    void *pFontHandle;
    float FontSize;
    unsigned VectorSize, RasterSize;
    float NomWidth, NomHeight, TexHeight;
    unsigned long mColor;
    float NewLineX, NewLineY;
};
struct TmpTextMeshEntry {
    unsigned short LayerType, TextureId;
    unsigned EntryIdx;
    unsigned long mColor;
    PrimitiveFill *pFill;
    struct GlyphTextureEnt { RectF Coords; const TextureGlyph *pGlyph; } PackedData;
};
struct EntryArray {
    void *pHeap;
    unsigned __int64 Size, NumPages, MaxPages;
    TmpTextMeshEntry **Pages;
    void PushBack(const TmpTextMeshEntry &entry) {
        unsigned __int64 page = Size >> 6;
        if (page >= NumPages) Scaleform_Render_ArrayPaged_allocPage_TmpTextMeshEntry(this,page);
        Pages[page][Size & 63] = entry;
        ++Size;
    }
};
struct TmpTextStorage {
    char LHeap[40];
    EntryArray Entries;
};
class TextMeshProvider {
    char referenceInfo[24];
    GlyphCache *pCache;
    unsigned Flags;
    void addTextureGlyph(TmpTextStorage &, const TextureGlyph *, GlyphRunData &, unsigned long);
};

// src: PC_PDB_2019 0x14246eb60
void TextMeshProvider::addTextureGlyph(TmpTextStorage &storage, const TextureGlyph *tgl, GlyphRunData &data, unsigned long color) {
    TmpTextMeshEntry e;
    float x = data.NewLineX;
    Size<unsigned long> s = tgl->pImage->GetSize();
    float scale = data.FontSize / data.TexHeight;
    float width = s.Width * scale, height = s.Height * scale;
    float x1 = x + (tgl->UvBounds.x1 - tgl->UvOrigin.x) * width;
    float y1 = data.NewLineY + (tgl->UvBounds.y1 - tgl->UvOrigin.y) * height;
    float x2 = x + (tgl->UvBounds.x2 - tgl->UvOrigin.x) * width;
    float y2 = data.NewLineY + (tgl->UvBounds.y2 - tgl->UvOrigin.y) * height;
    e.LayerType = 5;
    e.TextureId = 0;
    e.EntryIdx = static_cast<unsigned>(storage.Entries.Size);
    e.mColor = color;
    if (data.pFont->Flags & 0x10000) {
        PrimitiveFillData fillData(13,tgl->pImage->GetTexture(pCache->GetTextureManager()),Scaleform_Render_RasterGlyphVertex_Format);
        e.pFill = pCache->GetFillManager()->CreateFill(fillData);
        Flags |= 0x200;
        e.LayerType = 6;
    } else if (tgl->pImage->GetFormat() == 9) {
        PrimitiveFillData fillData(12,tgl->pImage->GetTexture(pCache->GetTextureManager()),Scaleform_Render_RasterGlyphVertex_Format);
        e.pFill = pCache->GetFillManager()->CreateFill(fillData);
    } else {
        PrimitiveFillData fillData(11,tgl->pImage->GetTexture(pCache->GetTextureManager()),Scaleform_Render_ImageGlyphVertex_Format);
        e.pFill = pCache->GetFillManager()->CreateFill(fillData);
    }
    e.PackedData.Coords.x1 = x1;
    e.PackedData.Coords.y1 = y1;
    e.PackedData.Coords.x2 = x2;
    e.PackedData.Coords.y2 = y2;
    e.PackedData.pGlyph = tgl;
    storage.Entries.PushBack(e);
}
} }
}   // namespace ns_Scaleform_Render_TextMeshProvider_addTextureGlyph

// @f4 0x14246f770  Scaleform/render/Render_TextMeshProvider.cpp:2007
namespace ns_Scaleform_Render_TextMeshProvider_createVectorGlyph {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14246f770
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
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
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
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info); }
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
public:
     void    AddRef();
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
public:
       void* operator new(UPInt sz, Scaleform::MemAddressPtr adr) { void *p = Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(StatType,"C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_RefCount.h",219)); return p; }              void operator delete(void *p, Scaleform::MemAddressPtr) ;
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
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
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
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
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
template<class C, int InternalSize = 2>
class ArrayReserveLH_Mov
{
    UPInt   Size;
    struct  AllocData
    {
    };
    union {
        AllocData AD;
        UByte     Raw[InternalSize * sizeof(C)];
    };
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
    inline Matrix2x4(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
     void     SetIdentity();
    inline static Matrix2x4        Scaling(T scale);
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
{
    SetMatrix(v0,v1,v2,v3,v4,v5,v6,v7);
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
inline Matrix2x4<T>       Matrix2x4<T>::Scaling(T s)
{
    return Matrix2x4<T>(s,   0.0, 0.0, 0.0,
                        0.0, s,   0.0, 0.0);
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
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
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
    UInt16              BlurStrength;
    enum FlagsType
    {
        OptRead    = 0x0001,
        AutoFit    = 0x0002,
        Stretch    = 0x0004,
        FauxBold   = 0x0008,
        FauxItalic = 0x0010,
        KnockOut   = 0x0020,
        HideObject = 0x0040,
        FineBlur   = 0x0080,
        BitmapFont = 0x0100,
        UseRaster  = 0x0200,
        ForceVector = 0x0400,
        OutlineMask= 0xF000
    };
    void Clear()
    {
        pFont=0; GlyphIndex=0; FontSize=0; Flags=0;
        BlurX=0; BlurY=0; BlurStrength=16;
    }
    bool     IsFauxBold()      const { return (Flags & FauxBold) != 0; }
    bool     IsFauxItalic()    const { return (Flags & FauxItalic) != 0; }
    unsigned GetOutline()      const { return Flags >> 12; }
};
struct TextFieldParam
{
    GlyphParam  TextParam;
    GlyphParam  ShadowParam;
    UInt32      ShadowColor;
    float       ShadowOffsetX;
    float       ShadowOffsetY;
    void Clear()
    {
        TextParam.Clear();
        ShadowParam.Clear();
        ShadowColor = 0; ShadowOffsetX = 0; ShadowOffsetY = 0;
    }
    TextFieldParam() { Clear(); }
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
    using MatrixPoolImpl::HMatrix;
    using MatrixPoolImpl::MatrixPool;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
struct DataPage;
struct HandlePage;
struct HandlePageBase;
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
};
struct EntryHandle
{
};
class EntryHandleTable
{
    MemoryHeap*         pHeap;
    MatrixPool*         pPool;
    List<HandlePage, HandlePageBase> FullPages;
    List<HandlePage, HandlePageBase> PartiallyFreePages;
};
class HMatrix : public HMatrixConstants
{
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
private:
    MemoryHeap* pHeap;
    UPInt       AllocatedSpace;
    UPInt       DataPageCount;
    UPInt       FreedSpace;
    EntryHandleTable HandleTable;
    List<DataPage> DataPages;
    DataPage* pAllocPage;
    DataPage* pSqueezePage;
    DataPage* pLastFreedPage;
};
}}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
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
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
}
namespace Scaleform { namespace Render {
class GradientImage : public Image
{
public:
    struct PtrHashFunctor
    {
    };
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
struct FillStyleType
{
};
struct StrokeStyleType
{
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class MeshCacheItem;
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
    virtual ~MeshProvider() ;
    virtual void    AddRef() ;
    virtual void    Release() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
public:
    virtual void AddRef()  ;
    virtual void Release() ;
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
    Renderer2DImpl* pRenderer2D;
    Ptr<MeshProvider>   pProvider;
    Ptr<Scale9GridData> pScale9Grid;
    Matrix2F    ViewMatrix;
    float       MorphRatio;
    unsigned    Layer;
    unsigned    MGFlags;
};
class Mesh : public MeshBase
{
public:
    ArrayReserveLH_Mov<MeshCacheItem*> CacheItems;
    Matrix2F VertexMatrix;
    bool     LargeMesh;
    Mesh(Renderer2DImpl* prenderer, MeshProvider *pdataProvider,
         const Matrix2F& viewMatrix, float morphRatio=0,
         unsigned layer=0, unsigned meshGenFlags = 0);
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
public:
    struct PtrHashFunctor
    {
    };
};
class PrimitiveFillManager : public RefCountBase<PrimitiveFillManager, StatRender_TreeCache_Mem>
{
    typedef HashSetLH<PrimitiveFill*, PrimitiveFill::PtrHashFunctor> FillHashSet;
    typedef HashSetLH<GradientImage*, GradientImage::PtrHashFunctor> GradientHashSet;
private:
    HAL*            pHAL;
    FillHashSet     FillSet;
    GradientHashSet Gradients;
};
class CacheBase
{
};
}}
namespace Scaleform { namespace Render {
class Font;
}}
namespace Scaleform { namespace Render {
struct PathDataPackerTypes
{
};
template<class ContainerType> class PathDataDecoder : public PathDataPackerTypes
{
private:
    const ContainerType*    Data;
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPackedDecoder
{
private:
    PathDataDecoder<ContainerType> Decoder;
    float OneOverMultiplier;
};
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
private:
    ContainerType*                          pContainer;
    ShapeDataPackedDecoder<ContainerType>   Decoder;
    unsigned                                StartingPos;
    ArrayLH<FillStyleType>                  FillStyles;
    ArrayLH<StrokeStyleType>                StrokeStyles;
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
class GlyphRaster : public RefCountBaseNTS<GlyphRaster, StatRender_Font_Mem>
{
};
class GlyphShape : public ShapeDataPacked<ArrayLH_POD<UByte> >
{
    typedef ArrayLH_POD<UByte> ContainerType;
public:
    unsigned GetHintedSize() const { return HintedSize; }
private:
    ContainerType   Data;
    unsigned        HintedSize;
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
    virtual void        GetTrianglesI16(unsigned meshIdx, UInt16* idx, unsigned start, unsigned num) const = 0;
};
class VertexPath : public TessBase
{
public:
    virtual void        GetTrianglesI16(unsigned, UInt16*, unsigned, unsigned) const ;
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
class MeshKeySet;
class MeshKey : public ListNode<MeshKey>
{
public:
    enum { MaxKeySize = 20 };
    void Release();
    MeshKeySet* GetKeySet() const { return pKeySet; }
public:
    MeshKeySet* pKeySet;
    Ptr<MeshBase> pMesh;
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
class MeshKeySet : public ListNode<MeshKeySet>, public MeshProvider,
                   public NewOverrideBase<StatRender_Mem>
{
};
class MeshKeyManager : public RefCountBase<MeshKeyManager, StatRender_Mem>
{
public:
    MeshKey* CreateMatchingKey(MeshProvider_KeySupport* provider,
                               unsigned layer, unsigned flags,
                               const float* keyData, const ToleranceParams& cfg);
};
}}
namespace Scaleform { namespace Render {
class TextPrimitiveBundle;
class BundleEntry;
struct TextNotifier;
struct VectorGlyphKey
{
    FontCacheHandle* pFont;
    UInt16           GlyphIndex;
};
struct VectorGlyphShape : public MeshProvider_KeySupport, public ListNode<VectorGlyphShape>
{
    VectorGlyphKey      Key;
    Ptr<GlyphShape>     pShape;
};
struct GlyphRasterEnt
{
};
struct GlyphTextureEnt
{
};
struct GlyphVectorEnt
{
    Font*   pFont;
    UInt16  GlyphIndex;
    UInt16  Flags;
    float   FontSize;
    float   x, y;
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
struct TmpTextMeshEntry
{
};
struct TmpTextMeshLayer
{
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
    Ptr<Mesh>               pMesh;
    Ptr<MeshKey>            pMeshKey;
    Ptr<VectorGlyphShape>   pShape;
    HMatrix                 M;
    Ptr<PrimitiveFill>      pFill;
    float                   SizeScale;
};
struct GlyphRunData
{
    TextFieldParam      Param;
    RectF               Bounds;
    Font*               pFont;
    FontCacheHandle*    pFontHandle;
    float               FontSize;
    unsigned            VectorSize;
    unsigned            RasterSize;
    float               NomWidth;
    float               NomHeight;
    float               TexHeight;
    UInt32              mColor;
    float               NewLineX;
    float               NewLineY;
    RectF               GlyphBounds;
    Matrix2F            DirMtx;
    Matrix2F            InvMtx;
    float               HeightRatio;
    unsigned            HintedNomHeight;
    const ShapeDataInterface* pShape;
    const GlyphRaster*        pRaster;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
public:
    static unsigned CalcVectorParams(TextMeshLayer& layer, const TextMeshEntry& ent,
                                     const Matrix2F& scalingMtx,
                                     float sizeScale, const HMatrix& m,
                                     Renderer2DImpl* ren, unsigned meshGenFlags, float* keyData);
private:
    void createVectorGlyph(unsigned layerIdx, Renderer2DImpl* ren, const HMatrix& m, unsigned meshGenFlags);
    GlyphCache*                 pCache;
    unsigned                    Flags;
    ArrayDH_POD<TextNotifier*>  Notifiers;
    ArrayDH    <TextMeshEntry>  Entries;
    ArrayDH    <TextMeshLayer>  Layers;
    UPInt                PinCount;
    TextPrimitiveBundle* pBundle;
    BundleEntry*         pBundleEntry;
    float                HeightRatio;
};
}}
namespace Scaleform { namespace Render {
class GlyphCacheConfig
{
};
}}
namespace Scaleform { namespace Render {
class HALNotify : public ListNode<HALNotify>
{
public:
    virtual ~HALNotify() ;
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
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    FontCacheHandle* RegisterFont(Font* font);
    VectorGlyphShape* CreateGlyphShape(GlyphRunData& data, unsigned glyphIndex, float screenSize,
                                       bool fauxBold, bool fauxItalic, unsigned outline,
                                       bool needsVectorShape=false);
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
    virtual void        GetTrianglesI16(unsigned meshIdx, UInt16* idx, unsigned start, unsigned num) const;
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
class StrokerAA : public StrokerTypes, public TessBase
{
public:
    struct VertexType
    {
    };
    struct TriangleType
    {
    };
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
    PrimitiveFillManager    FillManager;
    MatrixPool              MPool;
    Ptr<MeshKeyManager>     pMeshKeyManager;
public:
    MeshKeyManager*         GetMeshKeyManager() const { return pMeshKeyManager; }
    const ToleranceParams&  GetToleranceParams() const { return Tolerances; }
};
}}
namespace Scaleform { namespace Render {
void TextMeshProvider::createVectorGlyph(unsigned layerIdx, Renderer2DImpl* ren,
                                         const HMatrix& m, unsigned meshGenFlags)
{
    TextMeshLayer& layer = Layers[layerIdx];
    TextMeshEntry& ent = Entries[layer.Start];
    GlyphRunData data;
    data.pFont      = ent.EntryData.VectorData.pFont;
    data.pFontHandle= pCache->RegisterFont(data.pFont);
    data.FontSize   = ent.EntryData.VectorData.FontSize;
    data.VectorSize = 0;
    data.RasterSize = 0;
    data.NomWidth   = 0;
    data.NomHeight  = 0;
    data.TexHeight  = 0;
    data.mColor     = ent.mColor;
    data.NewLineX   = ent.EntryData.VectorData.x;
    data.NewLineY   = ent.EntryData.VectorData.y;
    data.GlyphBounds= RectF(0,0,0,0);
    data.HeightRatio= HeightRatio;
    data.HintedNomHeight = 0;
    GlyphParam gp;
    gp.Flags = ent.EntryData.VectorData.Flags;
    Ptr<VectorGlyphShape> shape =
        *pCache->CreateGlyphShape(data, ent.EntryData.VectorData.GlyphIndex, (float)data.VectorSize,
                                  gp.IsFauxBold(), gp.IsFauxItalic(), gp.GetOutline(), true);
    data.HintedNomHeight = shape->pShape->GetHintedSize();
    float sizeScale = data.FontSize / data.NomHeight;
    __declspec(align(16)) float keyData[MeshKey::MaxKeySize];
    Matrix2F scaling = Matrix2F::Scaling(HeightRatio * sizeScale);
    unsigned keyFlags = CalcVectorParams(layer, ent, scaling, sizeScale, m, ren, meshGenFlags, keyData);
    const ToleranceParams& cfg = ren->GetToleranceParams();
    layer.pMeshKey = *ren->GetMeshKeyManager()->CreateMatchingKey(shape, 0, keyFlags, keyData, cfg);
    layer.pShape = shape;
    layer.SizeScale = sizeScale;
    if (!layer.pMeshKey->pMesh)
    {
        layer.pMeshKey->pMesh = *new((Scaleform::MemAddressPtr)(this))
            Mesh(ren, layer.pMeshKey->GetKeySet(), scaling, 0, 0, meshGenFlags);
    }
    layer.pMesh = (Mesh*)layer.pMeshKey->pMesh.GetPtr();
}
}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_createVectorGlyph

// @f4 0x142471010  Scaleform/render/Render_TextMeshProvider.cpp:553
namespace ns_Scaleform_Render_TextMeshProvider_generateSelection {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp, TextMeshProvider::generateSelection
// src: Scaleform GFx 4.3.28, Src/Render/Render_TessGen.h MeshGenerator::Clear, Render_Containers.h LinearHeap::ClearAndRelease
// src: PC_PDB_2019 0x142471010

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned int UInt32;
typedef unsigned char UByte;

class MemoryHeap
{
public:
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
    virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
    virtual void  Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;           // Memory::pGlobalHeap

template<class T, int StaticSize> class ArrayStaticBuffPOD
{
public:
    ArrayStaticBuffPOD(MemoryHeap* heap = 0) :
        pHeap(heap), Size(0), Reserved(StaticSize), Data(Static)
    {}
    ~ArrayStaticBuffPOD()
    {
        Clear();
    }
    void Clear()
    {
        if (Data != Static)
            Scaleform_Memory_pGlobalHeap->Free(Data);
        Data = Static;
        Size = 0;
    }
    void Scaleform_ArrayStaticBuffPOD_unsigned_long_16_2_PushBack(const T& val);
    void PushBack(const T& val) { Scaleform_ArrayStaticBuffPOD_unsigned_long_16_2_PushBack(val); }
    const T& operator [] (UPInt i) const { return Data[i]; }
          T& operator [] (UPInt i)       { return Data[i]; }
private:
    MemoryHeap* pHeap;
    UPInt       Size;
    UPInt       Reserved;
    T           Static[StaticSize];
    T*          Data;
};

namespace Render {

extern __declspec(align(16)) const float xmm_0000000000000000000000003f800000[4];
extern __declspec(align(16)) const float xmm_00000000000000003f80000000000000[4];

class LinearHeap
{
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
    struct PageType
    {
        UByte* pStart;
        UByte* pEnd;
        UByte* pFree;
    };
    MemoryHeap* pHeap;
    UPInt       Granularity;
    PageType*   pPagePool;
    PageType*   pLastPage;
    UPInt       MaxPages;
};

struct __declspec(align(16)) Matrix2F
{
    float M[2][4];
    Matrix2F()
    {
        _mm_store_ps(&M[0][0], _mm_load_ps(xmm_0000000000000000000000003f800000));
        _mm_store_ps(&M[1][0], _mm_load_ps(xmm_00000000000000003f80000000000000));
    }
    void Scaleform_Render_Matrix2x4_float_SetInverse(const Matrix2F& m);
    Matrix2F GetInverse() const
    {
        Matrix2F m;
        m.Scaleform_Render_Matrix2x4_float_SetInverse(*this);
        return m;
    }
    void Transform(float* x, float* y) const
    {
        float tx = *x;
        float ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }
};

struct ToleranceParams
{
    char  pad[0x38];
    float EdgeAAScale;
    char  pad2[0x48 - 0x3c];
};

struct RectF
{
    float x1, y1, x2, y2;
    RectF(float l, float t, float r, float b) : x1(l), y1(t), x2(r), y2(b) {}
    bool IsEmpty() const { return (x1 >= x2) || (y1 >= y2); }
    bool Intersects(const RectF& r) const
    {
        if ( (y2>=r.y1)&&(r.y2>=y1) )
            if ( (r.x2>=x1)&&(x2>=r.x1) )
                return 1;
        return 0;
    }
    void Clear() { SetRect(0, 0, 0 + 0, 0 + 0); }
    void SetRect(float x, float y, float w, float h) { x1 = x; y1 = y; x2 = x + w; y2 = y + h; }
    RectF& Intersect(const RectF& rr)
    {
        RectF r(rr.x1, rr.y1, rr.x2, rr.y2);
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
};

class Tessellator
{
public:
    virtual ~Tessellator();
    virtual void Clear();
    virtual void v2();
    virtual void v3();
    virtual void AddVertex(float x, float y);
    virtual void ClosePath();
    virtual void FinalizePath(unsigned leftStyle, unsigned rightStyle, bool a, bool b);
    virtual void Transform(const Matrix2F& m);
    virtual Matrix2F StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned GetVertexCount() const;
    virtual unsigned GetMeshCount() const;
    virtual unsigned GetMeshVertexCount(unsigned meshIdx) const;
    virtual unsigned GetMeshTriangleCount(unsigned meshIdx) const;

    void Scaleform_Render_Tessellator_SetFillRule(int rule);
    void Scaleform_Render_Tessellator_SetToleranceParam(const ToleranceParams& p);
    void Scaleform_Render_Tessellator_SetEdgeAAWidth(float w);
    void Scaleform_Render_Tessellator_Tessellate(bool a);
    enum { FillNonZero = 0 };
    char pad[0x568 - 8];
};

struct ClearIface
{
    virtual void v0();
    virtual void Clear();
};

struct MeshGenerator
{
    LinearHeap  Heap1;
    LinearHeap  Heap2;
    LinearHeap  Heap3;
    LinearHeap  Heap4;
    Tessellator mTess;
    ClearIface  mStroker;
    char        pad0[0x660 - 0x608 - sizeof(ClearIface)];
    ClearIface  mStrokeSorter;
    char        pad1[0x730 - 0x660 - sizeof(ClearIface)];
    ClearIface  mHairliner;
    char        pad2[0x9d0 - 0x730 - sizeof(ClearIface)];
    ClearIface  mStrokerAA;

    void Clear()
    {
        mTess.Clear();
        mStroker.Clear();
        mStrokeSorter.Clear();
        mHairliner.Clear();
        mStrokerAA.Clear();
        Heap1.ClearAndRelease();
        Heap2.ClearAndRelease();
        Heap3.ClearAndRelease();
        Heap4.ClearAndRelease();
    }
    void Scaleform_Render_MeshGenerator_Clear();
};

struct VertexFormat;
extern const VertexFormat Scaleform_Render_VertexXY16iCF32_Format;

struct VertexCountType { unsigned VStart, IStart; };

struct VertexOutputFill
{
    unsigned            VertexCount;
    unsigned            IndexCount;
    const VertexFormat* pFormat;
    unsigned            FillIndex0, FillIndex1;
    unsigned            MergeFlags;
    unsigned            MeshIndex;
};

class VertexOutput
{
public:
    virtual void v0();
    virtual bool BeginOutput(VertexOutputFill* fills, unsigned count, const Matrix2F& m);
    virtual void EndOutput();
};

struct TextMeshLayer
{
    int      Type;
    unsigned Start;
    unsigned Count;
};

struct TextMeshEntry
{
    unsigned vt0;
    UInt32   mColor;
    UPInt    pad;
    float    Coord[4];
    UPInt    pad2;
};

struct Renderer2DImpl
{
    char            pad0[0x58];
    MeshGenerator   MeshGen;
    // placed so that Tolerances lands at 0xcd8
    char            pad1[0xcd8 - 0x58 - sizeof(MeshGenerator)];
    ToleranceParams Tolerances;
    MeshGenerator* GetMeshGen() { return &MeshGen; }
    const ToleranceParams& GetToleranceParams() const { return Tolerances; }
};

enum { BF_Clip = 8, Mesh_EdgeAA = 1, Mesh_Mask = 2 };

class TextMeshProvider
{
public:
    bool generateSelection(Renderer2DImpl* ren, VertexOutput* verOut,
                           const TextMeshLayer& layer, const Matrix2F& mtx,
                           unsigned meshGenFlags);
private:
    void Scaleform_Render_TextMeshProvider_setMeshData(Tessellator* tess, VertexOutput* verOut, const UInt32* colors, VertexCountType& verCount);
    bool Scaleform_Render_TextMeshProvider_generateNullVectorMesh(VertexOutput* verOut);

    char           pad0[0x20];
    UInt32         Flags;
    char           pad1[0x48 - 0x24];
    TextMeshEntry* Entries;
    char           pad2[0xb0 - 0x50];
    RectF          ClipBox;
    char           pad3[0xd0 - 0xc0];
    RectF          Bounds;
};

bool TextMeshProvider::generateSelection(Renderer2DImpl* ren, VertexOutput* verOut,
                                         const TextMeshLayer& layer, const Matrix2F& mtx,
                                         unsigned meshGenFlags)
{
    MeshGenerator* gen = ren->GetMeshGen();
    gen->Clear();
    gen->mTess.Scaleform_Render_Tessellator_SetFillRule(Tessellator::FillNonZero);
    gen->mTess.Scaleform_Render_Tessellator_SetToleranceParam(ren->GetToleranceParams());

    ArrayStaticBuffPOD<UInt32, 16> colors(Scaleform_Memory_pGlobalHeap);

    const ToleranceParams param = ren->GetToleranceParams();
    bool edgeAA = ((meshGenFlags & Mesh_EdgeAA) != 0 && (meshGenFlags & Mesh_Mask) == 0);
    gen->mTess.Scaleform_Render_Tessellator_SetEdgeAAWidth(edgeAA ? param.EdgeAAScale * 0.5f : 0.0f);
    for(unsigned i = 0; i < layer.Count; ++i)
    {
        const TextMeshEntry& ent = Entries[i+layer.Start];
        RectF r(ent.Coord[0], ent.Coord[1], ent.Coord[2], ent.Coord[3]);

        if (Flags & BF_Clip)
            r.Intersect(ClipBox);
        else
            r.Intersect(Bounds);

        if (!r.IsEmpty())
        {
            float x, y;
            x = r.x1; y = r.y1; mtx.Transform(&x, &y); gen->mTess.AddVertex(x, y);
            x = r.x2; y = r.y1; mtx.Transform(&x, &y); gen->mTess.AddVertex(x, y);
            x = r.x2; y = r.y2; mtx.Transform(&x, &y); gen->mTess.AddVertex(x, y);
            x = r.x1; y = r.y2; mtx.Transform(&x, &y); gen->mTess.AddVertex(x, y);
        }
        colors.PushBack(ent.mColor);
        gen->mTess.ClosePath();
        gen->mTess.FinalizePath(0, i+1, false, false);
    }

    gen->mTess.Scaleform_Render_Tessellator_Tessellate(false);

    bool ret = true;
    if (gen->mTess.GetMeshCount() && gen->mTess.GetVertexCount())
    {
        gen->mTess.Transform(mtx.GetInverse());
        Matrix2F m16i = gen->mTess.StretchTo(-32768+4, -32768+4, 32768-4, 32768-4);

        VertexOutputFill vfill = { gen->mTess.GetMeshVertexCount(0),
                                   gen->mTess.GetMeshTriangleCount(0) * 3,
                                   &Scaleform_Render_VertexXY16iCF32_Format, 0, 0, 0 };

        ret = verOut->BeginOutput(&vfill, 1, m16i);
        if (ret)
        {
            VertexCountType verCount;
            verCount.VStart = 0; verCount.IStart = 0;
            Scaleform_Render_TextMeshProvider_setMeshData(&gen->mTess, verOut, &colors[0], verCount);
            verOut->EndOutput();
        }
    }
    else
       ret = Scaleform_Render_TextMeshProvider_generateNullVectorMesh(verOut);

    gen->Clear();
    return ret;
}

}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_generateSelection

// @f4 0x1424716f0  Scaleform/render/Render_TextMeshProvider.cpp:969
namespace ns_Scaleform_Render_TextMeshProvider_generateUnderlines {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp, TextMeshProvider::generateUnderlines
// src: PC_PDB_2019 0x1424716f0

extern "C" float floorf(float);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned long UInt32;
typedef float CoordType;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void Pad4() = 0;
    virtual void Pad5() = 0;
    virtual void Pad6() = 0;
    virtual void Pad7() = 0;
    virtual void Pad8() = 0;
    virtual void Pad9() = 0;
    virtual void Pad10() = 0;
    virtual void Pad11() = 0;
    virtual void Free(void* ptr) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
inline MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }

template<class T, int StaticSize, int SID> class ArrayStaticBuffPOD
{
public:
    ArrayStaticBuffPOD(MemoryHeap* heap = 0) :
        pHeap(heap), Size(0), Reserved(StaticSize), Data(Static)
    {}
    ~ArrayStaticBuffPOD()
    {
        Clear();
    }
    void Clear()
    {
        if (Data != Static)
            Scaleform_Memory_pGlobalHeap->Free(Data);
        Data = Static;
        Size = 0;
    }
    void PushBack(const T& val);
    T& operator [] (UPInt i) { return Data[i]; }
private:
    ArrayStaticBuffPOD(const ArrayStaticBuffPOD& v);
    MemoryHeap* pHeap;
    UPInt       Size;
    UPInt       Reserved;
    T           Static[StaticSize];
    T*          Data;
};

template<class T> class ArrayDH
{
public:
    T& operator [] (UPInt i) { return Data[i]; }
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
    MemoryHeap* pHeap;
};

namespace Render {

class LinearHeap
{
    struct PageType
    {
        unsigned char* pStart;
        unsigned char* pEnd;
        unsigned char* pFree;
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
    MemoryHeap* pHeap;
    UPInt       Granularity;
    PageType*   pPagePool;
    PageType*   pLastPage;
    UPInt       MaxPages;
};

class __declspec(align(16)) Matrix2F
{
public:
    float M[2][4];
    Matrix2F()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
    void Scaleform_Render_Matrix2x4_float_SetInverse(const Matrix2F& m);
    Matrix2F GetInverse() const
    {
        Matrix2F m;
        m.Scaleform_Render_Matrix2x4_float_SetInverse(*this);
        return m;
    }
    void Transform(float* x, float* y) const
    {
        float tx = *x;
        float ty = *y;
        float rx = M[0][0] * tx + M[0][1] * ty + M[0][3];
        float ry = M[1][0] * tx + M[1][1] * ty + M[1][3];
        *x = rx;
        *y = ry;
    }
};

class TessBase
{
public:
    virtual ~TessBase() {}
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
};

class StrokerTypes
{
public:
    enum LineCapType { ButtCap, SquareCap, RoundCap };
    enum LineJoinType { MiterJoin, MiterBevelJoin, RoundJoin, BevelJoin };
};

class TessPart : public TessBase
{
public:
    virtual void        Clear();
    virtual CoordType   GetLastX() const;
    virtual CoordType   GetLastY() const;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetVertexCount() const;
    virtual unsigned    GetMeshCount() const;
    virtual unsigned    GetMeshVertexCount(unsigned meshIdx)  const;
    virtual unsigned    GetMeshTriangleCount(unsigned meshIdx) const;
};

template<int N> class TessSized : public TessPart
{
    char Pad[N - sizeof(TessPart)];
};

class StrokerAA : public StrokerTypes, public TessPart
{
public:
    void SetStyleLeft(int v)          { StyleLeft = v; }
    void SetStyleRight(int v)         { StyleRight = v; }
    void SetSolidWidth(CoordType v)   { WidthLeft = WidthRight = v / 2; }
    void SetEdgeAAWidth(CoordType v)  { AaWidthLeft = AaWidthRight = v*2; }
    void SetLineJoin(LineJoinType v)  { LineJoin = v; }
    void SetLineCap(LineCapType v)    { StartLineCap = EndLineCap = v; }
private:
    LineJoinType  LineJoin;
    LineCapType   StartLineCap;
    LineCapType   EndLineCap;
    CoordType     MiterLimit;
    int           StyleLeft;
    int           StyleRight;
    CoordType     WidthLeft;
    CoordType     WidthRight;
    CoordType     AaWidthLeft;
    CoordType     AaWidthRight;
};

struct MeshGenerator
{
    LinearHeap          Heap1;
    LinearHeap          Heap2;
    LinearHeap          Heap3;
    LinearHeap          Heap4;
    TessSized<0x568>    mTess;
    TessSized<0x58>     mStroker;
    TessSized<0xd0>     mStrokeSorter;
    TessSized<0x2a0>    mHairliner;
    StrokerAA           mStrokerAA;

    void Clear()
    {
        TessBase* t = &mTess;
        t->Clear();
        t = &mStroker;
        t->Clear();
        t = &mStrokeSorter;
        t->Clear();
        t = &mHairliner;
        t->Clear();
        t = &mStrokerAA;
        t->Clear();
        Heap1.ClearAndRelease();
        Heap2.ClearAndRelease();
        Heap3.ClearAndRelease();
        Heap4.ClearAndRelease();
    }
};

struct VertexFormat;
extern VertexFormat Scaleform_Render_VertexXY16iCF32_Format;

class VertexOutput
{
public:
    struct Fill
    {
        unsigned            VertexCount;
        unsigned            IndexCount;
        const VertexFormat* pFormat;
        unsigned            FillIndex0;
        unsigned            FillIndex1;
        UPInt               MergeFlags;
    };
    virtual ~VertexOutput() {}
    virtual bool BeginOutput(const Fill* fills, unsigned fillCount, const Matrix2F& m) = 0;
    virtual void EndOutput() = 0;
};

class Renderer2DImpl
{
public:
    MeshGenerator* GetMeshGen() { return reinterpret_cast<MeshGenerator*>(reinterpret_cast<char*>(this) + 0x58); }
};

enum TextUnderlineStyle
{
    TextUnderline_Single,
    TextUnderline_Thick,
    TextUnderline_Dotted,
    TextUnderline_DottedThick,
    TextUnderline_Dithered,
    TextUnderline_DitheredThick
};

enum MeshGenFlags { Mesh_EdgeAA = 1, Mesh_Mask = 2 };

struct UnderlineEnt
{
    unsigned Style;
    float    x,y;
    float    Len;
};

struct TextMeshEntry
{
    unsigned short LayerType;
    unsigned short TextureId;
    UInt32         mColor;
    void*          pFill;
    UnderlineEnt   EntryData;
    char           PadEnt[8];
};

struct TextMeshLayer
{
    int      Type;
    unsigned Start;
    unsigned Count;
};

class TextMeshProvider
{
public:
    struct VertexCountType
    {
        unsigned VStart;
        unsigned IStart;
        VertexCountType() : VStart(0), IStart(0) {}
    };
private:
    char                Pad0[0x48];
    ArrayDH<TextMeshEntry> Entries;

    void setMeshData(TessBase* tess, VertexOutput* verOut, const UInt32* colors, VertexCountType& verCount);
    bool generateNullVectorMesh(VertexOutput* verOut);
    bool generateUnderlines(Renderer2DImpl* ren, VertexOutput* verOut,
                            const TextMeshLayer& layer, const Matrix2F& mtx, unsigned meshGenFlags);
};

bool TextMeshProvider::generateUnderlines(Renderer2DImpl* ren, VertexOutput* verOut,
                                          const TextMeshLayer& layer, const Matrix2F& mtx,
                                          unsigned meshGenFlags)
{
    ArrayStaticBuffPOD<UInt32, 16, 2> colors(GetGlobalHeap());
    MeshGenerator* gen = ren->GetMeshGen();
    gen->Clear();

    bool edgeAA = ((meshGenFlags & Mesh_EdgeAA) != 0 && (meshGenFlags & Mesh_Mask) == 0);

    gen->mStrokerAA.SetLineCap(StrokerTypes::ButtCap);
    gen->mStrokerAA.SetLineJoin(StrokerTypes::MiterJoin);
    if (edgeAA)
    {
        gen->mStrokerAA.SetSolidWidth(0.0f);
        gen->mStrokerAA.SetEdgeAAWidth(0.48f);
    }
    else
    {
        gen->mStrokerAA.SetSolidWidth(1.0f);
        gen->mStrokerAA.SetEdgeAAWidth(0.0f);
    }

    unsigned i;
    for (i = 0; i < layer.Count; ++i)
    {
        const TextMeshEntry& ent = Entries[i+layer.Start];
        const UnderlineEnt& und = ent.EntryData;

        if (edgeAA)
        {
            if (und.Style == TextUnderline_Thick || und.Style == TextUnderline_DottedThick)
                gen->mStrokerAA.SetSolidWidth(2.0f);
            else
                gen->mStrokerAA.SetSolidWidth(0.0f);

            if (und.Style == TextUnderline_DitheredThick)
                gen->mStrokerAA.SetSolidWidth(0.5f);

            if (und.Style == TextUnderline_Dithered)
                gen->mStrokerAA.SetEdgeAAWidth(0.25f);
            else
                gen->mStrokerAA.SetEdgeAAWidth(0.48f);
        }
        else
        {
            if (und.Style == TextUnderline_Thick || und.Style == TextUnderline_DottedThick)
                gen->mStrokerAA.SetSolidWidth(2.0f);
            else
                gen->mStrokerAA.SetSolidWidth(1.0f);

            if (und.Style == TextUnderline_DitheredThick)
                gen->mStrokerAA.SetSolidWidth(1.5f);

            gen->mStrokerAA.SetEdgeAAWidth(0.0f);
        }

        gen->mStrokerAA.SetStyleLeft(i+1);
        gen->mStrokerAA.SetStyleRight(i+1);
        colors.PushBack(ent.mColor);

        float x1 = und.x;
        float y1 = und.y;
        float x2 = und.x + und.Len;
        float y2 = y1;

        mtx.Transform(&x1, &y1);
        mtx.Transform(&x2, &y2);

        if (und.Style == TextUnderline_Single || und.Style == TextUnderline_Thick)
        {
            gen->mStrokerAA.AddVertex(x1, floorf(y1)+0.5f);
            gen->mStrokerAA.AddVertex(x2, floorf(y2)+0.5f);
            gen->mStrokerAA.FinalizePath(0, 0, false, false);
        }

        float x;
        if (und.Style == TextUnderline_Dotted || und.Style == TextUnderline_DottedThick)
        {
            x1 = floorf(x1)-0.5f;
            x2 = floorf(x2)+0.5f;
            y1 = floorf(y1)+0.5f;
            y2 = floorf(y2)+0.5f;
            for (x = x1; x <= x2; x += 5)
            {
                gen->mStrokerAA.AddVertex(x,   floorf(y1)+0.5f);
                gen->mStrokerAA.AddVertex(x+2, floorf(y2)+0.5f);
                gen->mStrokerAA.FinalizePath(0, 0, false, false);
            }
        }

        if (und.Style == TextUnderline_Dithered || und.Style == TextUnderline_DitheredThick)
        {
            x1 = floorf(x1);
            x2 = floorf(x2)+1;
            y1 = floorf(y1)+0.5f;
            y2 = floorf(y2)+0.5f;
            float dx = 4;
            float dy = 0.75f;
            if (und.Style == TextUnderline_DitheredThick)
            {
                dx = 6;
                dy = 1.25f;
            }
            for (x = x1; x <= x2; x += dx)
            {
                gen->mStrokerAA.AddVertex(x,      floorf(y1)+dy);
                gen->mStrokerAA.AddVertex(x+dx/2, floorf(y2)-dy);
            }
            gen->mStrokerAA.FinalizePath(0, 0, false, false);
        }
    }

    bool ret = true;
    if (gen->mStrokerAA.GetVertexCount())
    {
        gen->mStrokerAA.Transform(mtx.GetInverse());
        Matrix2F m16i = gen->mStrokerAA.StretchTo(-32768+4, -32768+4, 32768-4, 32768-4);

        VertexOutput::Fill vfill = { gen->mStrokerAA.GetMeshVertexCount(0),
                                     gen->mStrokerAA.GetMeshTriangleCount(0) * 3,
                                     &Scaleform_Render_VertexXY16iCF32_Format, 0, 0, 0 };

        ret = verOut->BeginOutput(&vfill, 1, m16i);
        if (ret)
        {
            VertexCountType verCount;
            setMeshData(&gen->mStrokerAA, verOut, &colors[0], verCount);
            verOut->EndOutput();
        }
    }
    else
        ret = generateNullVectorMesh(verOut);

    gen->mStrokerAA.SetStyleLeft(1);
    gen->mStrokerAA.SetStyleRight(1);
    gen->Clear();
    return true;
}

}}
}   // namespace ns_Scaleform_Render_TextMeshProvider_generateUnderlines
