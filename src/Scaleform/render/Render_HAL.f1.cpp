// Functions of Scaleform/render/Render_HAL in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142333110  Scaleform/render/Render_HAL.cpp:257
namespace ns_Scaleform_Render_StereoImplBase_GetStereoProj {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142333110
extern "C" void* memcpy(void* dst, const void* src, size_t count);
extern "C" void* memset(void* dst, int value, size_t count);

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
class MemoryHeap;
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
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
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
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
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
template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    enum NoInitType { NoInit };
    Matrix4x4(NoInitType) {  }
    Matrix4x4()                              { SetIdentity(); }
    void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix4x4 &mat)      { Set(&mat.M[0][0], 16); }
     void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
     void MultiplyMatrix(const Matrix4x4 &m1, const Matrix4x4 &m2);
    inline const Matrix4x4&            operator =  (const Matrix4x4 &m)
    {
        Set(m);
        return *this;
    }
};
template<typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();
    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}
template<typename T>
inline const Matrix4x4<T>      operator * (const Matrix4x4<T> &m1, const Matrix4x4<T> &m2)
{
    Matrix4x4<T> outMat(Matrix4x4<T>::NoInit);
    outMat.MultiplyMatrix(m1, m2);
    return outMat;
}
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
struct StereoParams
{
    float DisplayWidthCm;
    float Distortion;
    float DisplayDiagInches;
    float DisplayAspectRatio;
    float EyeSeparationCm;
};
class StereoImplBase : public RefCountBase<StereoImplBase, Stat_Default_Mem>
{
protected:
    StereoParams S3DParams;
public:
    virtual void GetStereoProj(const Matrix4F& proj, float eyeZ, Matrix4F* left, Matrix4F* right, float factor = 1.0f) const;
};
}}
namespace Scaleform { namespace Render {
void StereoImplBase::GetStereoProj(
                                    const Matrix4F &original,
                                    float screenDist,
                                    Matrix4F *left,
                                    Matrix4F *right,
                                    float factor)   const
{
    Matrix4F postProjectionMove;
    Matrix4F preProjectionMove;
    Matrix4F tmpMat;
    float postParam, preParam;
    postParam = S3DParams.Distortion * factor * S3DParams.EyeSeparationCm / S3DParams.DisplayWidthCm;
    preParam = - postParam * screenDist * original.M[3][2] / original.M[0][0];
    if (preParam < 0)
        preParam = -preParam;
    if (left)
    {
        postProjectionMove.M[0][3]  = -postParam;
        preProjectionMove.M[0][3] =  preParam;
        tmpMat = original * preProjectionMove;
        *left = postProjectionMove * tmpMat;
    }
    if (right)
    {
        postProjectionMove.M[0][3]  =  postParam;
        preProjectionMove.M[0][3] = -preParam;
        tmpMat = original * preProjectionMove;
        *right = postProjectionMove * tmpMat;
    }
}
}}
}   // namespace ns_Scaleform_Render_StereoImplBase_GetStereoProj

// @f4 0x142336060  Scaleform/render/Render_HAL.cpp:1117
namespace ns_Scaleform_Render_HAL_drawMaskClearRectangles {
namespace Scaleform {
namespace Render {
template <class T>
class Matrix2x4 {
    __declspec(align(16)) T M[2][4];

public:
    Matrix2x4()
    {
        M[0][0] = 1;
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][1] = 1;
        M[1][2] = 0;
        M[1][3] = 0;
    }
    void SetToAppend(const Matrix2x4& first, const Matrix2x4& second);
};

typedef Matrix2x4<float> Matrix2F;

namespace MatrixPoolImpl {
struct DataHeader {
    char AllocationState[0xf];
    unsigned char Format;
};

struct EntryHandle {
    DataHeader* pHeader;
};

struct MatrixElementOffsets {
    unsigned char Matrix;
    unsigned char OptionalElements[4];
};
extern "C" const MatrixElementOffsets Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[16];

class HMatrix {
    EntryHandle* pHandle;

public:
    const Matrix2F& GetMatrix2D() const
    {
        const DataHeader* header = pHandle->pHeader;
        const int offset = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[header->Format & 0xf].Matrix << 4;
        return *reinterpret_cast<const Matrix2F*>(reinterpret_cast<const char*>(header + 1) + offset);
    }
};
} // namespace MatrixPoolImpl

class MatrixState {
    char MatrixStateData[0x1e0];

public:
    Matrix2F UserView;
};

class HAL {
    struct VirtualMethods {
        void (*RenderMethods[80])();
        void (*drawMaskClearRectangles)(HAL*, const Matrix2F*, size_t);
    };

    char HALState[0x20];
    MatrixState* Matrices;
protected:
    virtual void drawMaskClearRectangles(const MatrixPoolImpl::HMatrix* bounds, size_t count);
};

// src: PC_PDB_2019 0x142336060
void HAL::drawMaskClearRectangles(const MatrixPoolImpl::HMatrix* matrices, size_t count)
{
    size_t first = 0;
    if (!count)
        return;

    do {
        const size_t BatchSize = 32;
        const size_t batch = count < BatchSize ? count : BatchSize;
        Matrix2F convertedMatrices[BatchSize];
        for (unsigned i = 0; i < batch; ++i)
            convertedMatrices[i].SetToAppend(matrices[first + i].GetMatrix2D(), Matrices->UserView);

        const VirtualMethods* methods = *reinterpret_cast<const VirtualMethods* const*>(this);
        methods->drawMaskClearRectangles(this, convertedMatrices, batch);
        count -= batch;
        first += batch;
    } while (count);
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_HAL_drawMaskClearRectangles

// @f4 0x142336420  Scaleform/render/Render_HAL.cpp:129
namespace ns_Scaleform_Render_MatrixState_recalculateUVPOC {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142336420
extern "C" void* memcpy(void* dst, const void* src, size_t count);
extern "C" void* memset(void* dst, int value, size_t count);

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
class MemoryHeap;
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
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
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
class ConstructorMov
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline const Point<T>   operator - (const Point<T> &pt) const { return Point<T>(x-pt.x, y-pt.y); }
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
    inline bool IsNull() const     { return (x2 == x1) && (y2 == y1); }
    inline Point<T> Center() const     { return Point<T>(HCenter(), VCenter()); }
    inline T HCenter() const           { return (x2+x1)/2; }
    inline T VCenter() const           { return (y2+y1)/2; }
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
    inline bool operator != (const Rect<T> &r) const       { return ((x1!=r.x1)||(x2!=r.x2)||(y1!=r.y1)||(y2!=r.y2) ); }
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
    template <typename T>
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    static Matrix4x4    Scaleform_Render_Matrix4x4_float_Identity;
    Matrix4x4()                              { SetIdentity(); }
    Matrix4x4(const Matrix4x4 &m1, const Matrix4x4 &m2)     { MultiplyMatrix(m1, m2); }
    Matrix4x4(const Matrix4x4 &m1, const Matrix3x4<T> &m2)  { MultiplyMatrix(m1, m2); }
    Matrix4x4(const Matrix2x4<T> &m1, const Matrix4x4 &m2)  { MultiplyMatrix(m1, m2); }
    void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix4x4 &mat)      { Set(&mat.M[0][0], 16); }
     void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
    static inline Matrix4x4<T> Scaling(T sX, T sY, T sZ);
    static inline Matrix4x4<T> Translation(T tX, T tY, T tZ);
     void MultiplyMatrix(const Matrix4x4 &m1, const Matrix4x4 &m2);
     void MultiplyMatrix(const Matrix4x4 &m1, const Matrix3x4<T> &m2);
     void MultiplyMatrix(const Matrix2x4<T> &m1, const Matrix4x4 &m2);
    inline const Matrix4x4&            operator =  (const Matrix4x4 &m)
    {
        Set(m);
        return *this;
    }
};
template<typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();
    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}
template<typename T>
inline Matrix4x4<T> Matrix4x4<T>::Translation(T tX, T tY, T tZ)
{
    Matrix4x4<T> mat;
    mat.M[0][3] = tX;
    mat.M[1][3] = tY;
    mat.M[2][3] = tZ;
    return mat;
}
template<typename T>
inline Matrix4x4<T> Matrix4x4<T>::Scaling(T sX, T sY, T sZ)
{
    Matrix4x4<T> mat;
    mat.M[0][0] = sX;
    mat.M[1][1] = sY;
    mat.M[2][2] = sZ;
    return mat;
}
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class MatrixState : public RefCountBase<MatrixState, StatRender_Mem>
{
public:
    Matrix2F            View2D;
    Matrix3F            View3D;
    Matrix4F            Proj3D;
    mutable Matrix4F    Proj3DLeft;
    mutable Matrix4F    Proj3DRight;
    Matrix2F            User;
    Matrix2F            User3D;
    Matrix2F            Orient2D;
    Matrix4F            Orient3D;
    Rect<int>           ViewRectOriginal;
    mutable Rect<int>   ViewRect;
    mutable Matrix2F    UserView;
    mutable Matrix4F    UVPO;
    mutable Matrix4F    ViewRectCompensated3D;
    mutable bool        UVPOChanged;
protected:
    virtual void        recalculateUVPOC() const;
    const               Matrix4F& updateStereoProjection(float factor = 1.0f) const;
};
}}
namespace Scaleform { namespace Render {
void MatrixState::recalculateUVPOC() const
{
    if (UVPOChanged)
    {
        if ( ViewRect != ViewRectOriginal && !ViewRectOriginal.IsNull())
        {
            Point<int> dc = ViewRect.Center() - ViewRectOriginal.Center();
            float      dx = ((float)ViewRectOriginal.Width()) / ViewRect.Width();
            float      dy = ((float)ViewRectOriginal.Height()) / ViewRect.Height();
            float      ox = 2.0f * dc.x / ViewRect.Width();
            float      oy = 2.0f * dc.y / ViewRect.Height();
            ViewRectCompensated3D.MultiplyMatrix(Matrix4F::Translation(-ox, oy, 0), Matrix4F::Scaling(dx, dy, 1));
        }
        else
        {
            ViewRectCompensated3D = Matrix4F::Scaleform_Render_Matrix4x4_float_Identity;
        }
        const Matrix4F& Projection = updateStereoProjection();
        Matrix4F UO(User3D, ViewRectCompensated3D);
        Matrix4F VRP(Orient3D, Projection);
        UVPO = Matrix4F(Matrix4F(UO, VRP), View3D);
        UVPOChanged = 0;
    }
}
}}
}   // namespace ns_Scaleform_Render_MatrixState_recalculateUVPOC
