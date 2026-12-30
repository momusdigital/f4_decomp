// Functions of Scaleform/render/Render_Scale9Grid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <string.h>
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <immintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "shared/Matrix3x4.h"

// @f4 0x14236b0d0  Scaleform/kernel/sf_arraystaticbuff.h:38
namespace ns_Scaleform_ArrayStaticBuffPOD_dtor_Scale9GridTess {
struct Alloc {
    void** vtbl;
    void Free(void* p) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[12])(this, p);
    }
};

extern "C" extern Alloc* Scaleform_Memory_pGlobalHeap;

struct Buf {
    uint64_t unk00;
    uint64_t size;
    uint8_t unk10[0x8];
    uint8_t inlineBuf[0x360];
    uint8_t* ptr;

    // Frees heap-backed buffer if out-of-line and resets cursor to inline storage.
    // src: reasoned name
    void Reset();
};

void Buf::Reset() {
    if (ptr != inlineBuf) {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
    ptr = inlineBuf;
    size = 0;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_dtor_Scale9GridTess

// @f4 0x14236b140
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Scale9GridInfo {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Scale9GridInfo(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Scale9GridInfo

// @f4 0x14236b180
namespace ns_Scaleform_Render_Scale9GridInfo_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_Render_Scale9GridInfo_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_Scale9GridInfo_scalar_deleting_dtor

// @f4 0x14236b1c0  Scaleform/render/Render_Scale9Grid.cpp:333
namespace ns_Scaleform_Render_Scale9GridInfo_AdjustBounds {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Scale9Grid.cpp, Scale9GridInfo::Transform and ::AdjustBounds
// src: PC_PDB_2019 0x14236b1c0

namespace Scaleform { namespace Render {

template<class T> struct Rect
{
    T x1, y1, x2, y2;
    Rect() {}
    Rect(T a, T b, T c, T d) : x1(a), y1(b), x2(c), y2(d) {}
};
typedef Rect<float> RectF;

template<class T> struct Matrix2x4
{
    T M[2][4];
    inline void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }
};
typedef Matrix2x4<float> Matrix2F;

extern const unsigned char codeToMtx_Render_Scale9Grid[13];

struct Scale9GridInfo
{
    char     RefBase[16];
    RectF    Scale9;
    Matrix2F S9gMatrix;
    Matrix2F ShapeMatrix;
    RectF    Bounds;
    RectF    ResultingGrid;
    Matrix2F InverseMatrix;
    Matrix2F ResultingMatrices[9];

    inline unsigned Transform(float* x, float* y) const
    {
        ShapeMatrix.Transform(x, y);
        unsigned areaCode = (*x > ResultingGrid.x2) |
                           ((*y > ResultingGrid.y2) << 1) |
                           ((*x < ResultingGrid.x1) << 2) |
                           ((*y < ResultingGrid.y1) << 3);
        ResultingMatrices[codeToMtx_Render_Scale9Grid[areaCode]].Transform(x, y);
        InverseMatrix.Transform(x, y);
        return areaCode;
    }
    RectF AdjustBounds(const RectF& bounds) const;
};

// src: PC_PDB_2019 0x14236b1c0
RectF Scale9GridInfo::AdjustBounds(const RectF& bounds) const
{
    float x1 = bounds.x1;
    float y1 = bounds.y1;
    float x2 = bounds.x2;
    float y2 = bounds.y1;
    float x3 = bounds.x2;
    float y3 = bounds.y2;
    float x4 = bounds.x1;
    float y4 = bounds.y2;
    Transform(&x1, &y1);
    Transform(&x2, &y2);
    Transform(&x3, &y3);
    Transform(&x4, &y4);

    float xb1=x1, yb1=y1, xb2=x1, yb2=y1;
    if (x2 < xb1) xb1 = x2; if (y2 < yb1) yb1 = y2;
    if (x2 > xb2) xb2 = x2; if (y2 > yb2) yb2 = y2;
    if (x3 < xb1) xb1 = x3; if (y3 < yb1) yb1 = y3;
    if (x3 > xb2) xb2 = x3; if (y3 > yb2) yb2 = y3;
    if (x4 < xb1) xb1 = x4; if (y4 < yb1) yb1 = y4;
    if (x4 > xb2) xb2 = x4; if (y4 > yb2) yb2 = y4;

    return RectF(xb1, yb1, xb2, yb2);
}

}}
}   // namespace ns_Scaleform_Render_Scale9GridInfo_AdjustBounds

// @f4 0x14236b700  Scaleform/kernel/sf_arraystaticbuff.h:43
namespace ns_Scaleform_ArrayStaticBuffPOD_Clear_Scale9GridTess {
extern "C" void* Scaleform_Memory_pGlobalHeap;

// The object whose inline buffer is at 0x18 and whose data pointer is at 0x378.
// src: reasoned name
struct InlineBuffer
{
    uint8_t m_auGap00[8];
    uint64_t m_uField08;           // 0x08
    uint8_t m_auGap10[8];
    uint8_t m_auInline18[0x360];   // 0x18
    void* m_pField378;             // 0x378
};

// src: reasoned name — frees the heap block and resets the pointer to the inline buffer.
void Scaleform_ArrayStaticBuffPOD_Clear_Scale9GridTess(InlineBuffer* self)
{
    uint8_t* inlineBuffer = self->m_auInline18;
    if (self->m_pField378 != inlineBuffer)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtable = *(void***)manager;
        typedef void (__fastcall * FreeFn)(void*, void*);
        FreeFn freeFn = (FreeFn)vtable[0x60 / sizeof(void*)];
        freeFn(manager, self->m_pField378);
    }

    self->m_pField378 = inlineBuffer;
    self->m_uField08 = 0;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Clear_Scale9GridTess

// @f4 0x14236b760  Scaleform/render/Render_Scale9Grid.cpp:87
namespace ns_Scaleform_Render_Scale9GridInfo_Compute {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Scale9Grid.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14236b760
extern "C" float sqrtf(float x);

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
    inline Matrix2x4(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
     Matrix2x4&  Append        (const Matrix2x4& m);
    Matrix2x4& SetParlToParl(const T* src, const T* dst);
    Matrix2x4& SetRectToParl(T x1, T y1, T x2, T y2,
                            const T* parl);
    inline Matrix2x4&      Invert();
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
    Matrix2F            InverseMatrix;
    Matrix2F            ResultingMatrices[9];
    void        Compute();
};
}}
namespace Scaleform { namespace Render {
void Scale9GridInfo::Compute()
{
    float gx1 = Scale9.x1;
    float gy1 = Scale9.y1;
    float gx2 = Scale9.x2;
    float gy2 = Scale9.y2;
    float bx1 = Bounds.x1;
    float by1 = Bounds.y1;
    float bx2 = Bounds.x2;
    float by2 = Bounds.y2;
    if (bx1 >= gx1) bx1 = gx1-0.9f;
    if (by1 >= gy1) by1 = gy1-0.9f;
    if (bx2 <= gx2) bx2 = gx1+0.9f;
    if (by2 <= gy2) by2 = gy1+0.9f;
    float tx1 = bx1;
    float ty1 = by1;
    float tx2 = bx2;
    float ty2 = by1;
    float tx3 = bx2;
    float ty3 = by2;
    float tx4 = bx1;
    float ty4 = by2;
    S9gMatrix.Transform(&tx1, &ty1);
    S9gMatrix.Transform(&tx2, &ty2);
    S9gMatrix.Transform(&tx3, &ty3);
    S9gMatrix.Transform(&tx4, &ty4);
    float w = Math2D::Distance(tx1, ty1, tx2, ty2);
    float h = Math2D::Distance(tx2, ty2, tx3, ty3);
    if (w == 0) w = 0.001f;
    if (h == 0) h = 0.001f;
    float kx1 = (gx1 - bx1) / w;
    float ky1 = (gy1 - by1) / h;
    float kx2 = (bx2 - gx2) / w;
    float ky2 = (by2 - gy2) / h;
    float d = kx1 + kx2;
    if (d > 1)
    {
        d += 0.05f;
        kx1 /= d;
        kx2 /= d;
    }
    d = ky1 + ky2;
    if (d > 1)
    {
        d += 0.05f;
        ky1 /= d;
        ky2 /= d;
    }
    float ox1 = tx1 + (tx2-tx1) * kx1;
    float oy1 = ty1 + (ty2-ty1) * kx1;
    float ox2 = tx2 - (tx2-tx1) * kx2;
    float oy2 = ty2 - (ty2-ty1) * kx2;
    float ox3 = tx2 + (tx3-tx2) * ky1;
    float oy3 = ty2 + (ty3-ty2) * ky1;
    float ox4 = tx3 - (tx3-tx2) * ky2;
    float oy4 = ty3 - (ty3-ty2) * ky2;
    float ox5 = tx3 - (tx3-tx4) * kx2;
    float oy5 = ty3 - (ty3-ty4) * kx2;
    float ox6 = tx4 + (tx3-tx4) * kx1;
    float oy6 = ty4 + (ty3-ty4) * kx1;
    float ox7 = tx4 - (tx4-tx1) * ky2;
    float oy7 = ty4 - (ty4-ty1) * ky2;
    float ox8 = tx1 + (tx4-tx1) * ky1;
    float oy8 = ty1 + (ty4-ty1) * ky1;
    float ix1 = ox8 + (tx2-tx1) * kx1;
    float iy1 = oy8 + (ty2-ty1) * kx1;
    float ix2 = ox3 - (tx2-tx1) * kx2;
    float iy2 = oy3 - (ty2-ty1) * kx2;
    float ix3 = ox4 - (tx3-tx4) * kx2;
    float iy3 = oy4 - (ty3-ty4) * kx2;
    float ix4 = ox7 + (tx3-tx4) * kx1;
    float iy4 = oy7 + (ty3-ty4) * kx1;
    float pr[6];
    { pr[0]=tx1; pr[1]=ty1; pr[2]=ox1; pr[3]=oy1; pr[4]=ix1; pr[5]=iy1; }; ResultingMatrices[0].SetRectToParl(bx1, by1, gx1, gy1, pr);
    { pr[0]=ox1; pr[1]=oy1; pr[2]=ox2; pr[3]=oy2; pr[4]=ix2; pr[5]=iy2; }; ResultingMatrices[1].SetRectToParl(gx1, by1, gx2, gy1, pr);
    { pr[0]=ox2; pr[1]=oy2; pr[2]=tx2; pr[3]=ty2; pr[4]=ox3; pr[5]=oy3; }; ResultingMatrices[2].SetRectToParl(gx2, by1, bx2, gy1, pr);
    { pr[0]=ox8; pr[1]=oy8; pr[2]=ix1; pr[3]=iy1; pr[4]=ix4; pr[5]=iy4; }; ResultingMatrices[3].SetRectToParl(bx1, gy1, gx1, gy2, pr);
    { pr[0]=ix1; pr[1]=iy1; pr[2]=ix2; pr[3]=iy2; pr[4]=ix3; pr[5]=iy3; }; ResultingMatrices[4].SetRectToParl(gx1, gy1, gx2, gy2, pr);
    { pr[0]=ix2; pr[1]=iy2; pr[2]=ox3; pr[3]=oy3; pr[4]=ox4; pr[5]=oy4; }; ResultingMatrices[5].SetRectToParl(gx2, gy1, bx2, gy2, pr);
    { pr[0]=ox7; pr[1]=oy7; pr[2]=ix4; pr[3]=iy4; pr[4]=ox6; pr[5]=oy6; }; ResultingMatrices[6].SetRectToParl(bx1, gy2, gx1, by2, pr);
    { pr[0]=ix4; pr[1]=iy4; pr[2]=ix3; pr[3]=iy3; pr[4]=ox5; pr[5]=oy5; }; ResultingMatrices[7].SetRectToParl(gx1, gy2, gx2, by2, pr);
    { pr[0]=ix3; pr[1]=iy3; pr[2]=ox4; pr[3]=oy4; pr[4]=tx3; pr[5]=ty3; }; ResultingMatrices[8].SetRectToParl(gx2, gy2, bx2, by2, pr);
    ResultingGrid.x1 = gx1;
    ResultingGrid.y1 = gy1;
    ResultingGrid.x2 = gx2;
    ResultingGrid.y2 = gy2;
}
}}
}   // namespace ns_Scaleform_Render_Scale9GridInfo_Compute

// @f4 0x14236c210  Scaleform/render/Render_Scale9Grid.cpp:292
struct SampleAxes {
    float x[4];
    float y[4];
};

float Scaleform_Render_Scale9GridInfo_GetScale(const SampleAxes* samples)
{
    const float diagonal = 0.70710678f;
    float total = 0.0f;
    for (int i = 5; i < 14; ++i) {
        const SampleAxes& sample = samples[i];
        float x = sample.x[1] * diagonal + sample.x[0] * diagonal;
        float y = sample.y[1] * diagonal + sample.y[0] * diagonal;
        total += sqrtf(y * y + x * x);
    }
    return total / 9.0f;
}

// @f4 0x14236c520  Scaleform/render/Render_Scale9Grid.cpp:302
namespace ns_Scaleform_Render_Scale9GridInfo_GetXScale {
float sqrtf_2(float value);   // sqrtf (the CRT function; Scaleform calls it out of line)
extern const float real_40400000;   // 3.0f

namespace Scaleform { namespace Render {

template <class T>
class Matrix2x4
{
public:
    T GetXScale() const { return sqrtf_2(M[0][0] * M[0][0] + M[1][0] * M[1][0]); }

    T M[2][4];
};

template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

struct Scale9GridInfo
{
    float GetXScale() const;

    char pad00[0x10];                       // RefCountBase
    Rect<float> Scale9;                     // 0x10
    Matrix2x4<float> S9gMatrix;             // 0x20
    Matrix2x4<float> ShapeMatrix;           // 0x40
    Rect<float> Bounds;                     // 0x60
    Rect<float> ResultingGrid;              // 0x70
    Matrix2x4<float> InverseMatrix;         // 0x80
    Matrix2x4<float> ResultingMatrices[9];  // 0xa0
};

// src: PC_PDB_2019 0x14236c520
float Scale9GridInfo::GetXScale() const
{
    float s = 0;
    s += ResultingMatrices[0].GetXScale();
    s += ResultingMatrices[1].GetXScale();
    s += ResultingMatrices[2].GetXScale();
    return s / real_40400000;
}

} }
}   // namespace ns_Scaleform_Render_Scale9GridInfo_GetXScale

// @f4 0x14236c5c0  Scaleform/render/Render_Scale9Grid.cpp:312
namespace ns_Scaleform_Render_Scale9GridInfo_GetYScale {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Scale9Grid.cpp, Scale9GridInfo::GetYScale
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix2x4.h, Matrix2x4<T>::GetYScale
// src: PC_PDB_2019 0x14236c5c0

extern "C" float sqrtf(float);
extern "C" double sqrt(double);

namespace Scaleform { namespace Render {

template<typename T>
class Matrix2x4
{
public:
    T M[2][4];

    static float _sqrt(float arg)
    {
        return sqrtf(arg);
    }
    static double _sqrt(double arg)
    {
        return sqrt(arg);
    }

    T GetYScale() const
    {
        return _sqrt((M[1][1]) * (M[1][1]) + (M[0][1]) * (M[0][1]));
    }
};

typedef Matrix2x4<float> Matrix2F;

class Scale9GridInfo
{
public:
    char pad[160];
    Matrix2F ResultingMatrices[9];

    float GetYScale() const;
};

float Scale9GridInfo::GetYScale() const
{
    float scale = 0;
    for(int i = 0; i < 9; i += 3)
    {
        scale += ResultingMatrices[i].GetYScale();
    }
    return scale / 3.0f;
}

} } // Scaleform::Render
}   // namespace ns_Scaleform_Render_Scale9GridInfo_GetYScale

// @f4 0x14236c630  Scaleform/render/Render_Scale9Grid.cpp:39
struct Object;
struct Arg1;

struct Member70_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	char pad30[0xc];
	unsigned int u3c;
	char pad40[0xc];
	unsigned int u4c;
	char pad50[0x20];
	Member70_Object k70;
};

struct Member20_Arg1
{
	char data[0xc];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	Member20_Arg1 k20;
	unsigned int u2c;
	unsigned int u30;
};

void Scaleform_Render_MeshKey_CalcMatrixKey(void*, void*, unsigned int);

void Scaleform_Render_Scale9GridData_MakeMeshKey(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u10;
	apArg1->u4 = apThis->u14;
	apArg1->u8 = apThis->u18;
	apArg1->uc = apThis->u1c;
	apArg1->u10 = apThis->u20;
	apArg1->u14 = apThis->u24;
	apArg1->u18 = apThis->u28;
	apArg1->u1c = apThis->u2c;
	Scaleform_Render_MeshKey_CalcMatrixKey(&apThis->k70, &apArg1->k20, 0);
	apArg1->u2c = apThis->u3c;
	unsigned int u4c2 = apThis->u4c;
	apArg1->u30 = u4c2;
}

// @f4 0x14236c6a0  Scaleform/kernel/sf_arraystaticbuff.h:51
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_PushBack {
namespace Scaleform { class MemoryHeap; }
// Memory::pGlobalHeap (src: PDB 1.10.155)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x14236c6a0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, template arguments)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (virtual slots and their names): the allocator interface the array talks to
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual unsigned __int64 GetFootprint() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo*) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
        virtual const void* GetExactDebugInfo() = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, const AllocInfo*) = 0;
    };


    // src: PDB 1.10.155 (members, PushBack and its parameter): an array that keeps its first StaticCount elements
    // in place and moves to the heap beyond them
    template <class Element, int StaticCount, int HeapTag>
    class ArrayStaticBuffPOD
    {
    public:
        void PushBack(const Element& val);

    private:
        MemoryHeap* pHeap;
        unsigned __int64 Size;
        unsigned __int64 Reserved;
        Element Static[StaticCount];
        Element* Data;
    };

    // Appends val: the first StaticCount elements go to the array's own storage; the first one beyond moves them to
    // a heap block of twice the reserved space, which doubles whenever it fills.
    template <>
    void ArrayStaticBuffPOD<unsigned short, 72, 2>::PushBack(const unsigned short& val)
    {
        if (Size < 72)
        {
            Static[Size++] = val;
        }
        else
        {
            if (Size == 72)
            {
                Reserved *= 2;
                unsigned short* p;
                if (pHeap)
                    p = (unsigned short*)pHeap->Alloc(Reserved * 2, 0);
                else
                    p = (unsigned short*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * 2, 0);
                Data = p;
                memcpy(p, Static, sizeof(Static));
            }
            else if (Size >= Reserved)
            {
                Reserved *= 2;
                unsigned __int64 bytes = Reserved * 2;
                Data = (unsigned short*)Scaleform_Memory_pGlobalHeap->Realloc(Data, bytes);
            }
            Data[Size++] = val;
        }
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_short_72_2_PushBack

// @f4 0x14236c7f0  Scaleform/kernel/sf_arraystaticbuff.h:51
namespace ns_Scaleform_ArrayStaticBuffPOD_PushBack_Scale9GridTess {
namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;

// src: Scaleform heap interfaces and virtual dispatch
class MemoryHeap
{
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t size);
    virtual void Free(void* allocation);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* owner, size_t size, size_t alignment, const AllocInfo* info);
};

namespace Render
{
class Scale9GridTess
{
public:
    // src: PC_PDB_2019 0x14236c7f0
    struct TmpVertexType
    {
        unsigned int AreaCode;
        unsigned int VerIdx;
        float Slope;
    };
};
}

// src: PC_PDB_2019 0x14236c7f0
template <class T, size_t StaticSize, size_t Grow>
class ArrayStaticBuffPOD
{
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    T Static[StaticSize];
    T* Data;

public:
    void PushBack(const T& val);
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

// src: Scaleform heap allocation interface
class Memory {
public:
    static void* Alloc(MemoryHeap* heap, size_t bytes)
    {
        return heap->Alloc(bytes, 0);
    }

    static void* AllocAutoHeap(const void* owner, size_t bytes)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(owner, bytes, 0);
    }
};

}

// src: PC_PDB_2019 0x14236c7f0
template <>
void Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2>::PushBack(
    const Render::Scale9GridTess::TmpVertexType& val)
{
    typedef Render::Scale9GridTess::TmpVertexType T;

    if (Size < 72) {
        Static[Size++] = val;
    } else {
        if (Size == 72) {
            Reserved *= 2;
            void* allocation = pHeap ? Memory::Alloc(pHeap, Reserved * sizeof(T))
                                     : Memory::AllocAutoHeap(this, Reserved * sizeof(T));
            Data = static_cast<T*>(allocation);
            struct StaticBuffer {
                T Elements[72];
            };
            *static_cast<StaticBuffer*>(allocation) = *reinterpret_cast<const StaticBuffer*>(Static);
        } else if (Size >= Reserved) {
            T* allocation = Data;
            Reserved *= 2;
            const size_t bytes = Reserved * sizeof(T);
            Data = static_cast<T*>(Scaleform_Memory_pGlobalHeap->Realloc(allocation, bytes));
        }
        Data[Size++] = val;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_PushBack_Scale9GridTess

// @f4 0x14236c9a0  Scaleform/render/Render_Scale9Grid.cpp:364
namespace ns_Scaleform_Render_SegmentLineIntersection {
namespace Scaleform {
namespace Render {

// Intersects segment A-B with line C-D; writes the point on A-B.  src: PC_PDB_2019 0x14236c9a0
bool SegmentLineIntersection(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy,
                             float* x, float* y, float epsilon)
{
    float denom = (dy - cy) * (bx - ax) - (dx - cx) * (by - ay);
    if (fabs(denom) < epsilon)
        return false;
    float t = ((dx - cx) * (ay - cy) - (dy - cy) * (ax - cx)) / denom;
    if (t < -1e-5f || t > 1.00001f)
        return false;
    *x = ax + t * (bx - ax);
    *y = ay + t * (by - ay);
    return true;
}

}
}
}   // namespace ns_Scaleform_Render_SegmentLineIntersection

// @f4 0x14236cb20  Scaleform/render/Render_Scale9Grid.cpp:261
namespace ns_Scaleform_Render_Scale9GridInfo_Transform {
namespace Scaleform { namespace Render {

struct Rect_float
{
	float left, top, right, bottom;
};

struct Matrix2x4_float
{
	float m[8];
};

struct Scale9GridInfo
{
	float unk00, unk04, unk08, unk0c;
	Rect_float Scale9;
	Matrix2x4_float S9gMatrix;
	Matrix2x4_float ShapeMatrix;
	Rect_float Bounds;
	Rect_float ResultingGrid;
	Matrix2x4_float InverseMatrix;
	Matrix2x4_float ResultingMatrices[9];

	unsigned int Transform(float* x, float* y) const;
};

}}

extern unsigned char codeToMtx_Render_Scale9Grid[];

// src: PC_PDB_2019 0x14236cb20
unsigned int Scaleform::Render::Scale9GridInfo::Transform(float* x, float* y) const
{
	float px = x[0];
	float py = y[0];
	x[0] = py * ShapeMatrix.m[1] + px * ShapeMatrix.m[0] + ShapeMatrix.m[3];
	y[0] = py * ShapeMatrix.m[5] + px * ShapeMatrix.m[4] + ShapeMatrix.m[7];

	unsigned int code = 0;
	float tx = x[0];
	float ty = y[0];
	code = (code << 1) | (unsigned int)(ResultingGrid.top > ty);
	code = (code << 1) | (unsigned int)(ResultingGrid.left > tx);
	code = (code << 1) | (unsigned int)(ty > ResultingGrid.bottom);
	code = (code << 1) | (unsigned int)(tx > ResultingGrid.right);

	const Matrix2x4_float& m = ResultingMatrices[codeToMtx_Render_Scale9Grid[code]];
	x[0] = ty * m.m[1] + tx * m.m[0] + m.m[3];
	y[0] = ty * m.m[5] + tx * m.m[4] + m.m[7];

	tx = x[0];
	ty = y[0];
	x[0] = ty * InverseMatrix.m[1] + tx * InverseMatrix.m[0] + InverseMatrix.m[3];
	y[0] = ty * InverseMatrix.m[5] + tx * InverseMatrix.m[4] + InverseMatrix.m[7];
	return code;
}
}   // namespace ns_Scaleform_Render_Scale9GridInfo_Transform

// @f4 0x14236cc50  Scaleform/render/Render_Scale9Grid.cpp:423
namespace ns_Scaleform_Render_Scale9GridTess_addCorner {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Scale9Grid.cpp, Scale9GridTess::addCorner
// src: PC_PDB_2019 0x14236cc50

namespace Scaleform {

class MemoryHeap;

template<class T, int StaticSize, int SID = 2>
class ArrayStaticBuffPOD
{
public:
    void PushBack(const T& val);
private:
    MemoryHeap* pHeap;
    size_t      Size;
    size_t      Reserved;
    T           Static[StaticSize];
    T*          Data;
};

namespace Render {

typedef float CoordType;

namespace Math2D {
inline CoordType CrossProduct(CoordType x1, CoordType y1,
                              CoordType x2, CoordType y2,
                              CoordType x,  CoordType y)
{
    return (x - x2)*(y2 - y1) - (y - y2)*(x2 - x1);
}
}

template<class T>
class Matrix2x4
{
public:
    T M[2][4];
    inline void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }
};
typedef Matrix2x4<float> Matrix2F;

struct Image9GridVertex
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

struct Scale9GridTess
{
    struct TmpVertexType
    {
        unsigned AreaCode;
        unsigned VerIdx;
        float    Slope;
    };

    typedef ArrayStaticBuffPOD<TmpVertexType, 8*9> TmpVertices;

    void addCorner(TmpVertices& ver, const float* c, float x, float y,
                   const Matrix2F& toUV,
                   unsigned code1, unsigned code2, unsigned code3, unsigned code4);

    Image9GridVertex Vertices[24];
    unsigned         VerCount;
};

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

}}
}   // namespace ns_Scaleform_Render_Scale9GridTess_addCorner

// @f4 0x14236cf00  Scaleform/render/Render_Scale9Grid.cpp:387
// One four-component entry in the destination list.
struct Entry
{
    float x;                  // 0x00
    float y;                  // 0x04
    float z;                  // 0x08
    float w;                  // 0x0c
};

// The destination list.
struct Self
{
    Entry entries[24];        // 0x000
    uint32_t count;           // 0x180
};

// The other list's owner.
struct Other;

// The three-component key appended to the other list.
struct Point
{
    int32_t first;            // 0x00
    int32_t second;           // 0x04
    float third;              // 0x08
};

extern "C" void Scaleform_ArrayStaticBuffPOD_PushBack_Scale9GridTess(Other* other, Point* point);

// Appends the point to both lists.
extern "C" void Scaleform_Render_Scale9GridTess_addVertex(Self* self, Other* other, float x, float y, float z, float w, int32_t id)
{
    Point point;
    point.first = id;
    point.second = self->count;
    point.third = 0.0f;
    Scaleform_ArrayStaticBuffPOD_PushBack_Scale9GridTess(other, &point);

    Entry* entry = &self->entries[self->count];
    entry->x = x;
    entry->y = y;
    entry->z = z;
    entry->w = w;
    ++self->count;
}

// @f4 0x14236cf90  Scaleform/render/Render_Scale9Grid.cpp:396
namespace ns_Scaleform_Render_Scale9GridTess_addVertices {
// src: PC_PDB_2019 0x14236cf90 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (template arguments, PushBack)
    template <class T, int Count, int Id>
    class ArrayStaticBuffPOD
    {
    public:
        void PushBack(const T& item);
    };

    namespace Render
    {
        // src: PDB 1.10.155 (member, Transform)
        template <class T>
        class Matrix2x4
        {
        public:
            // the 2D affine part: two rows, the translation in the last column
            void Transform(T* px, T* py) const
            {
                const T inX = *px;
                const T inY = *py;
                *px = M[0][0] * inX + M[0][1] * inY + M[0][3];
                *py = M[1][0] * inX + M[1][1] * inY + M[1][3];
            }

            T M[2][4];
        };

        // src: PDB 1.10.155 (members, Set)
        struct Image9GridVertex
        {
            void Set(float px, float py, float pu, float pv)
            {
                x = px;
                y = py;
                u = pu;
                v = pv;
            }

            float x;
            float y;
            float u;
            float v;
        };

        // src: PDB 1.10.155 (members, TmpVertexType, addVertices)
        struct Scale9GridTess
        {
            struct TmpVertexType
            {
                unsigned int AreaCode;
                unsigned int VerIdx;
                float Slope;
            };


            void addVertices(ArrayStaticBuffPOD<TmpVertexType, 72, 2>& ver, const Matrix2x4<float>& toUV, float x, float y, unsigned int code1, unsigned int code2);

            Image9GridVertex Vertices[24];
            unsigned int VerCount;
            ArrayStaticBuffPOD<unsigned short, 72, 2> Indices;
        };

        void Scale9GridTess::addVertices(ArrayStaticBuffPOD<TmpVertexType, 72, 2>& ver, const Matrix2x4<float>& toUV, float x, float y, unsigned int code1, unsigned int code2)
        {
            // texture coordinates come from the position through the UV matrix
            float texU = x;
            float texV = y;
            toUV.Transform(&texU, &texV);

            // both area codes point at the vertex about to be added
            TmpVertexType tmpVer1 = { code1, VerCount, 0 };
            TmpVertexType tmpVer2 = { code2, VerCount, 0 };
            ver.PushBack(tmpVer1);
            ver.PushBack(tmpVer2);

            Vertices[VerCount].Set(x, y, texU, texV);
            VerCount++;
        }
    }
}
}   // namespace ns_Scaleform_Render_Scale9GridTess_addVertices

// @f4 0x14236d0a0  Scaleform/render/Render_Scale9Grid.h:135
bool Scaleform_Render_Scale9GridTess_cmpCodes(const unsigned* left, const unsigned* right)
{
    return *left < *right;
}

// @f4 0x14236d0b0  Scaleform/render/Render_Scale9Grid.h:140
namespace ns_Scaleform_Render_Scale9GridTess_cmpSlopes {
// Same code as 0x142377440 (matched). Original name unknown.

struct TmpVertexType
{
	void* unk00;
	float m_key;

	bool Scaleform_Render_Scale9GridTess_cmpSlopes(const TmpVertexType& a_other) const;
};

bool TmpVertexType::Scaleform_Render_Scale9GridTess_cmpSlopes(const TmpVertexType& b) const
{
	return b.m_key > m_key;
}
}   // namespace ns_Scaleform_Render_Scale9GridTess_cmpSlopes

// @f4 0x14236d110  Scaleform/render/Render_Scale9Grid.cpp:493
namespace ns_Scaleform_Render_Scale9GridTess_tessellateArea {
extern "C" {
void Scaleform_Alg_QuickSortSliced_ArrayStaticBuffPOD(void* vertices, unsigned __int64 first, unsigned __int64 last, void (*compare)());
void Scaleform_Render_Scale9GridTess_cmpSlopes();
}

namespace Scaleform {

template<class T, int StaticSize, int SID>
struct ArrayStaticBuffPOD
{
    void* pHeap;
    unsigned __int64 Size;
    unsigned __int64 Reserved;
    T Static[StaticSize];
    T* Data;

    const T& operator[](unsigned __int64 i) const { return Data[i]; }
    T& operator[](unsigned __int64 i) { return Data[i]; }
    const T& At(unsigned __int64 i) const { return Data[i]; }
    T& At(unsigned __int64 i) { return Data[i]; }
    T ValueAt(unsigned __int64 i) const { return Data[i]; }
    unsigned __int64 GetSize() const { return Size; }
    void CutAt(unsigned __int64 size) { if (size < Size) Size = size; }
    void PushBack(const T& val);
private:
    ArrayStaticBuffPOD(const ArrayStaticBuffPOD<T, StaticSize, SID>&);
    const ArrayStaticBuffPOD<T, StaticSize, SID>& operator=(const ArrayStaticBuffPOD<T, StaticSize, SID>&);
};

namespace Render {

struct Image9GridVertex
{
    float x;
    float y;
    float u;
    float v;
};

namespace Math2D {

inline float SlopeRatio(float x1, float y1, float x2, float y2)
{
    float bx = x2 - x1;
    float by = y2 - y1;
    float den = ((float)(bx*bx + by*by) * 2);
    if (den == 0)
    {
        return 0;
    }
    float a = (bx*bx) / den;
    if (bx < 0) a = -a;
    if (by > 0) a = 1-a;
    return a - 0.5f;
}

}

struct Scale9GridTess
{
    struct TmpVertexType
    {
        unsigned AreaCode;
        unsigned VerIdx;
        float Slope;
    };

    typedef ArrayStaticBuffPOD<TmpVertexType, 72, 2> TmpVertices;

    Image9GridVertex Vertices[24];
    unsigned VerCount;
    ArrayStaticBuffPOD<unsigned short, 72, 2> Indices;
};

// Scale9GridTess::tessellateArea  // src: PC_PDB_2019 0x14236d110
void Scaleform_Render_Scale9GridTess_tessellateArea(Scale9GridTess *self, Scale9GridTess::TmpVertices& ver, unsigned i1, unsigned i2)
{
    if (i1+3 <= i2)
    {
        unsigned i;
        float cx = 0;
        float cy = 0;

        // Compute the center.
        for (i = i1; i < i2; ++i)
        {
            Scale9GridTess::TmpVertexType& v = ver[i];
            cx += self->Vertices[v.VerIdx].x;
            cy += self->Vertices[v.VerIdx].y;
        }
        cx /= (i2-i1);
        cy /= (i2-i1);

        // Compute the slope ratios.
        for (i = i1; i < i2; ++i)
        {
            Scale9GridTess::TmpVertexType& v = ver[i];
            v.Slope = Math2D::SlopeRatio(cx, cy, self->Vertices[v.VerIdx].x, self->Vertices[v.VerIdx].y);
        }

        // Sort the vertices in the counter-clockwise direction.
        Scaleform_Alg_QuickSortSliced_ArrayStaticBuffPOD(&ver, i1, i2, &Scaleform_Render_Scale9GridTess_cmpSlopes);

        // Add indices so they form a triangle fan.
        for(i = i1+2; i < i2; ++i)
        {
            unsigned short index = (unsigned short)ver[i1].VerIdx;
            self->Indices.PushBack(index);
            index = (unsigned short)ver[i-1].VerIdx;
            self->Indices.PushBack(index);
            index = (unsigned short)ver[i].VerIdx;
            self->Indices.PushBack(index);
        }
    }
}

}}
}   // namespace ns_Scaleform_Render_Scale9GridTess_tessellateArea

// @f4 0x14236d610  Scaleform/render/Render_Scale9Grid.cpp:463
namespace ns_Scaleform_Render_Scale9GridTess_transformVertex {
// Which of the nine resizing matrices belongs to each clip code.
extern const unsigned char codeToMtx_Render_Scale9Grid_2[16];

namespace Scaleform {
namespace Render {

template <typename T>
class Matrix2x4 {
public:
    void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }

    T M[2][4];
};

typedef Matrix2x4<float> Matrix2F;

template <typename T>
struct Rect {
    T x1;
    T y1;
    T x2;
    T y2;
};

// The data of a nine-slice scaled shape.
struct Scale9GridInfo {
    char unk00[0x70];
    Rect<float> ResizingRect;
    Matrix2F ShapeMatrix;
    Matrix2F ResizingMatrices[9];
};

struct Image9GridVertex {
    float x;
    float y;
};

class Scale9GridTess {
private:
    void transformVertex(const Scale9GridInfo& s9g, Image9GridVertex& v) const;
};

// src: PC_PDB_2019 0x14236d610
void Scale9GridTess::transformVertex(const Scale9GridInfo& s9g, Image9GridVertex& v) const
{
    unsigned code = ((v.y < s9g.ResizingRect.y1) << 3) | ((v.x < s9g.ResizingRect.x1) << 2) | ((v.y > s9g.ResizingRect.y2) << 1) |
                    (v.x > s9g.ResizingRect.x2);
    s9g.ResizingMatrices[codeToMtx_Render_Scale9Grid_2[code]].Transform(&v.x, &v.y);
    s9g.ShapeMatrix.Transform(&v.x, &v.y);
}

}
}
}   // namespace ns_Scaleform_Render_Scale9GridTess_transformVertex

// @f4 0x142b31800  Scaleform/render/Render_Scale9Grid.cpp:34
void atexit_Scaleform_Render_Image9GridVertex_Format();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_Image9GridVertex_Format()
{
    atexit_atonexit(atexit_Scaleform_Render_Image9GridVertex_Format);
}

// @f4 0x142b31810  Scaleform/kernel/sf_array.h:61
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}

// @f4 0x142c01a30
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* Scaleform_Render_Image9GridVertex_Format_pSysFormat_pObject;

void Scaleform_RefCountImpl_Release(void* instance);

void atexit_Scaleform_Render_Image9GridVertex_Format()
{
    if (Scaleform_Render_Image9GridVertex_Format_pSysFormat_pObject) {
        Scaleform_RefCountImpl_Release(Scaleform_Render_Image9GridVertex_Format_pSysFormat_pObject);
    }
}
