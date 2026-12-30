// Functions of Scaleform/render/Render_Scale9Grid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142369380  Scaleform/render/Render_Scale9Grid.cpp:535
// src: Scaleform GFx 4.3.28, Src/Render/Render_Scale9Grid.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142369380
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline CoordType CrossProduct(CoordType x1, CoordType y1,
                              CoordType x2, CoordType y2,
                              CoordType x,  CoordType y)
{
    return (x - x2)*(y2 - y1) - (y - y2)*(x2 - x1);
}
}}}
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
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size)                                     ;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       ;
    static void* __stdcall Realloc(void *p, UPInt newSize)         ;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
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
template<class T, int StaticSize, int SID=Stat_Default_Mem> class ArrayStaticBuffPOD
{
public:
    typedef T ValueType;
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
            Scaleform::Memory::Free(Data);
        Data = Static;
        Size = 0;
    }
    void PushBack(const T& val)
    {
        if (Size < StaticSize)
        {
            Static[Size++] = val;
            return;
        }
        if (Size == StaticSize)
        {
            Reserved *= 2;
            Data = (T*)(pHeap ? Scaleform::Memory::AllocInHeap((pHeap),(Reserved * sizeof(T))):
                                Scaleform::Memory::AllocAutoHeap((this),(Reserved * sizeof(T))));
            memcpy(Data, Static, sizeof(Static));
        }
        else
        if (Size >= Reserved)
        {
            Reserved *= 2;
            Data = (T*)Memory::Realloc(Data, Reserved * sizeof(T));
        }
        Data[Size++] = val;
    }
    UPInt GetSize() const
    {
        return Size;
    }
          T& operator [] (UPInt i)       { return Data[i]; }
private:
    MemoryHeap* pHeap;
    UPInt       Size;
    UPInt       Reserved;
    ValueType   Static[StaticSize];
    ValueType*  Data;
};
}
namespace Scaleform { namespace Alg {
template<class Array, class Less>
void QuickSortSliced(Array& arr, UPInt start, UPInt end, Less less);
// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Alg.h:398 (Alg::QuickSort, header template)
template<class Array, class Less>
void QuickSort(Array& arr, Less less)
{
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}
}}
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
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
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
    inline Matrix2x4(const Matrix2x4 &m);
    inline Matrix2x4(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    T &Sx()     { return M[0][0]; }
    T &Shx()    { return M[0][1]; }
    T &Tx()     { return M[0][3]; }
    T &Shy()    { return M[1][0]; }
    T &Sy()     { return M[1][1]; }
    T &Ty()     { return M[1][3]; }
    inline void        SetMatrix(const Matrix2x4 &m);
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
     Matrix2x4&  Append        (const Matrix2x4& m);
     Matrix2x4&  Prepend       (const Matrix2x4& m);
    inline Matrix2x4&  AppendTranslation (T sx, T sy);
    Matrix2x4& SetParlToParl(const T* src, const T* dst);
    Matrix2x4& SetParlToRect(const T* parl,
                            T x1, T y1, T x2, T y2);
    inline Matrix2x4&      Invert();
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
inline void Matrix2x4<T>::Transform(T* x, T* y) const
{
    T tx = *x;
    T ty = *y;
    *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
    *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendTranslation (T dx, T dy)
{
    M[0][3] += dx;
    M[1][3] += dy;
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
Matrix2x4<T>& Matrix2x4<T>::SetParlToRect(const T* parl,
                                          T x1, T y1, T x2, T y2)
{
    T dst[6];
    dst[0] = x1; dst[1] = y1;
    dst[2] = x2; dst[3] = y1;
    dst[4] = x2; dst[5] = y2;
    return SetParlToParl(parl, dst);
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
struct Scale9GridInfo : public RefCountBase<Scale9GridInfo, StatRender_TreeCache_Mem>
{
    RectF               Scale9;
    Matrix2F            S9gMatrix;
    Matrix2F            ShapeMatrix;
    RectF               Bounds;
    RectF               ResultingGrid;
};
struct Image9GridVertex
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
};
struct Scale9GridTess
{
    struct TmpVertexType
    {
        unsigned AreaCode;
        unsigned VerIdx;
        float    Slope;
    };
    typedef ArrayStaticBuffPOD<TmpVertexType, 8*9> TmpVertices;
public:
    Scale9GridTess(MemoryHeap* heap, const Scale9GridInfo& info, const RectF& imgRect,
                   const Matrix2F& uvMatrix, const Matrix2F& fillMatrix);
private:
    unsigned getAreaCode(const RectF& r, float x, float y) const;
    void addVertex(TmpVertices& ver, float x, float y, float u, float v, unsigned areaCode);
    void addVertices(TmpVertices& ver, const Matrix2F& toUV, float x, float y, unsigned code1, unsigned code2);
    void addCorner(TmpVertices& ver, const float* coord, float x, float y, const Matrix2F& toUV,
                   unsigned code1, unsigned code2, unsigned code3, unsigned code4);
    void transformVertex(const Scale9GridInfo& s9g, Image9GridVertex& v) const;
    void tessellateArea(TmpVertices& ver, unsigned i1, unsigned i2);
    static bool cmpCodes(const TmpVertexType& a, const TmpVertexType& b);
    Image9GridVertex                Vertices[24];
    unsigned                        VerCount;
    ArrayStaticBuffPOD<UInt16, 8*9> Indices;
};
}}
namespace Scaleform { namespace Render {
inline bool SegmentLineIntersection(float ax, float ay, float bx, float by,
                                    float cx, float cy, float dx, float dy,
                                    float* x, float* y, float epsilon)
{
    float na  = (ay-cy) * (dx-cx) - (ax-cx) * (dy-cy);
    float den = (bx-ax) * (dy-cy) - (by-ay) * (dx-cx);
    if(fabsf(den) < epsilon)
        return false;
    float ua = na / den;
    if(ua < -0.00001f || ua > 1.00001f)
        return false;
    *x = ax + ua * (bx-ax);
    *y = ay + ua * (by-ay);
    return true;
}
// @f4-second-body 0x14236cf00
void Scale9GridTess::addVertex(TmpVertices& ver, float x, float y, float u, float v, unsigned areaCode)
{
    TmpVertexType tmpVer = { areaCode, VerCount, 0 };
    ver.PushBack(tmpVer);
    Vertices[VerCount].Set(x, y, u, v);
    VerCount++;
}
// src: Scaleform GFx 4.3.28 Src/Render/Render_Scale9Grid.cpp:410 (a .cpp helper the game inlines into addCorner: no call in its listing)
inline unsigned Scale9GridTess::getAreaCode(const RectF& r, float x, float y) const
{
    return  (x > r.x2) |
           ((y > r.y2) << 1) |
           ((x < r.x1) << 2) |
           ((y < r.y1) << 3);
}
// @f4-second-body 0x14236cc50
void Scale9GridTess::addCorner(TmpVertices& ver, const float* c, float x, float y,
                               const Matrix2F& toUV,
                               unsigned code1, unsigned code2, unsigned code3, unsigned code4)
{
    float c1 = Math2D::CrossProduct(c[0], c[1], c[2], c[3], x, y);
    float c2 = Math2D::CrossProduct(c[2], c[3], c[4], c[5], x, y);
    float c3 = Math2D::CrossProduct(c[4], c[5], c[6], c[7], x, y);
    float c4 = Math2D::CrossProduct(c[6], c[7], c[0], c[1], x, y);
    bool cp1 = c1 <= 0;
    bool cp2 = c2 <= 0;
    bool cp3 = c3 <= 0;
    bool cp4 = c4 <= 0;
    bool cp5 = c1 >= 0;
    bool cp6 = c2 >= 0;
    bool cp7 = c3 >= 0;
    bool cp8 = c4 >= 0;
    if ((cp1 == cp2 && cp2 == cp3 && cp3 == cp4) ||
        (cp5 == cp6 && cp6 == cp7 && cp7 == cp8))
    {
        float u = x;
        float v = y;
        toUV.Transform(&u, &v);
        TmpVertexType tmpVer1 = { code1, VerCount, 0 };
        TmpVertexType tmpVer2 = { code2, VerCount, 0 };
        TmpVertexType tmpVer3 = { code3, VerCount, 0 };
        TmpVertexType tmpVer4 = { code4, VerCount, 0 };
        ver.PushBack(tmpVer1);
        ver.PushBack(tmpVer2);
        ver.PushBack(tmpVer3);
        ver.PushBack(tmpVer4);
        Vertices[VerCount].Set(x, y, u, v);
        VerCount++;
    }
}
Scale9GridTess::Scale9GridTess(MemoryHeap* heap, const Scale9GridInfo& s9g, const RectF& imgRect,
                               const Matrix2F& uvMatrix, const Matrix2F& fillMatrix) :
    VerCount(0), Indices(heap)
{
    float c[8] = { imgRect.x1, imgRect.y1,
                   imgRect.x2, imgRect.y1,
                   imgRect.x2, imgRect.y2,
                   imgRect.x1, imgRect.y2 };
    s9g.ShapeMatrix.Transform(&c[0], &c[1]);
    s9g.ShapeMatrix.Transform(&c[2], &c[3]);
    s9g.ShapeMatrix.Transform(&c[4], &c[5]);
    s9g.ShapeMatrix.Transform(&c[6], &c[7]);
    Matrix2F uv = uvMatrix;
    Matrix2F fm1 = fillMatrix;
    Matrix2F fm2;
    float em = 0.00001f;
    if (fm1.Sx()  <= -em) fm1.Sx()  = -1;
    if (fm1.Sx()  >= +em) fm1.Sx()  = +1;
    if (fm1.Sy()  <= -em) fm1.Sy()  = -1;
    if (fm1.Sy()  >= +em) fm1.Sy()  = +1;
    if (fm1.Shx() <= -em) fm1.Shx() = -1;
    if (fm1.Shx() >= +em) fm1.Shx() = +1;
    if (fm1.Shy() <= -em) fm1.Shy() = -1;
    if (fm1.Shy() >= +em) fm1.Shy() = +1;
    fm1.Tx() = 0;
    fm1.Ty() = 0;
    fm2.AppendTranslation(-0.5f, -0.5f);
    fm2.Append(fm1);
    fm2.AppendTranslation(0.5f, 0.5f);
    uv.Prepend(fm2);
    Matrix2F toUV;
    toUV.SetParlToRect(c, 0, 0, 1, 1);
    toUV.Append(uv);
    RectF r = s9g.ResultingGrid;
    TmpVertices tmpVer(heap);
    float x1 = 0;
    float y1 = 0;
    float x2 = 1;
    float y2 = 0;
    float x3 = 1;
    float y3 = 1;
    float x4 = 0;
    float y4 = 1;
    uv.Transform(&x1, &y1);
    uv.Transform(&x2, &y2);
    uv.Transform(&x3, &y3);
    uv.Transform(&x4, &y4);
    addVertex(tmpVer, c[0], c[1], x1, y1, getAreaCode(r, c[0], c[1]));
    addVertex(tmpVer, c[2], c[3], x2, y2, getAreaCode(r, c[2], c[3]));
    addVertex(tmpVer, c[4], c[5], x3, y3, getAreaCode(r, c[4], c[5]));
    addVertex(tmpVer, c[6], c[7], x4, y4, getAreaCode(r, c[6], c[7]));
    float x, y;
    float eps = 0.001f;
    float ex = (r.x2 - r.x1) / 2;
    float ey = (r.y2 - r.y1) / 2;
    if (SegmentLineIntersection(c[0], c[1], c[2], c[3], r.x1, r.y1, r.x2, r.y1, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x, y+ey), getAreaCode(r, x, y-ey));
    if (SegmentLineIntersection(c[0], c[1], c[2], c[3], r.x2, r.y1, r.x2, r.y2, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x+ex, y), getAreaCode(r, x-ex, y));
    if (SegmentLineIntersection(c[0], c[1], c[2], c[3], r.x2, r.y2, r.x1, r.y2, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x, y+ey), getAreaCode(r, x, y-ey));
    if (SegmentLineIntersection(c[0], c[1], c[2], c[3], r.x1, r.y2, r.x1, r.y1, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x+ex, y), getAreaCode(r, x-ex, y));
    if (SegmentLineIntersection(c[2], c[3], c[4], c[5], r.x1, r.y1, r.x2, r.y1, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x, y+ey), getAreaCode(r, x, y-ey));
    if (SegmentLineIntersection(c[2], c[3], c[4], c[5], r.x2, r.y1, r.x2, r.y2, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x+ex, y), getAreaCode(r, x-ex, y));
    if (SegmentLineIntersection(c[2], c[3], c[4], c[5], r.x2, r.y2, r.x1, r.y2, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x, y+ey), getAreaCode(r, x, y-ey));
    if (SegmentLineIntersection(c[2], c[3], c[4], c[5], r.x1, r.y2, r.x1, r.y1, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x+ex, y), getAreaCode(r, x-ex, y));
    if (SegmentLineIntersection(c[4], c[5], c[6], c[7], r.x1, r.y1, r.x2, r.y1, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x, y+ey), getAreaCode(r, x, y-ey));
    if (SegmentLineIntersection(c[4], c[5], c[6], c[7], r.x2, r.y1, r.x2, r.y2, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x+ex, y), getAreaCode(r, x-ex, y));
    if (SegmentLineIntersection(c[4], c[5], c[6], c[7], r.x2, r.y2, r.x1, r.y2, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x, y+ey), getAreaCode(r, x, y-ey));
    if (SegmentLineIntersection(c[4], c[5], c[6], c[7], r.x1, r.y2, r.x1, r.y1, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x+ex, y), getAreaCode(r, x-ex, y));
    if (SegmentLineIntersection(c[6], c[7], c[0], c[1], r.x1, r.y1, r.x2, r.y1, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x, y+ey), getAreaCode(r, x, y-ey));
    if (SegmentLineIntersection(c[6], c[7], c[0], c[1], r.x2, r.y1, r.x2, r.y2, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x+ex, y), getAreaCode(r, x-ex, y));
    if (SegmentLineIntersection(c[6], c[7], c[0], c[1], r.x2, r.y2, r.x1, r.y2, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x, y+ey), getAreaCode(r, x, y-ey));
    if (SegmentLineIntersection(c[6], c[7], c[0], c[1], r.x1, r.y2, r.x1, r.y1, &x, &y, eps))
        addVertices(tmpVer, toUV, x, y, getAreaCode(r, x+ex, y), getAreaCode(r, x-ex, y));
    addCorner(tmpVer, c, r.x1, r.y1, toUV, 0, 4, 12,8);
    addCorner(tmpVer, c, r.x2, r.y1, toUV, 1, 0, 8, 9);
    addCorner(tmpVer, c, r.x2, r.y2, toUV, 3, 2, 0, 1);
    addCorner(tmpVer, c, r.x1, r.y2, toUV, 2, 6, 4, 0);
    Alg::QuickSort(tmpVer, cmpCodes);
    unsigned i1 = 0;
    unsigned i2 = 0;
    for (i2 = 1; i2 < tmpVer.GetSize(); ++i2)
    {
        if (tmpVer[i2].AreaCode != tmpVer[i1].AreaCode)
        {
            tessellateArea(tmpVer, i1, i2);
            i1 = i2;
        }
    }
    tessellateArea(tmpVer, i1, i2);
    for (i1 = 0; i1 < VerCount; ++i1)
    {
        transformVertex(s9g, Vertices[i1]);
    }
}
}}
