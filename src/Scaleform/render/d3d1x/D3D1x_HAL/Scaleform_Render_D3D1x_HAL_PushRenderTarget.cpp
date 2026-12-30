// Scaleform::Render::D3D1x::HAL::PushRenderTarget
// src: Scaleform GFx 4.3.28 Src/Render/D3D1x/D3D1x_HAL.cpp:809-866
// src: PC_PDB_2019 0x14214ecd0
#include <new>
#include <string.h>
#include "types/ID3D11ShaderResourceView.h"
#include "types/ID3D11DepthStencilView.h"
#include "types/ID3D11DeviceContext.h"

struct ID3D11SamplerState;
struct ID3D11RenderTargetView;


namespace Scaleform {

typedef unsigned __int64 UPInt;

class String
{
public:
    String(const char* data);
    String(const String& src);
    ~String();
    void* pData;
};

template <class C> class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    C* pObject;
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();
    int RefCount;
};

class RefCountVImpl
{
public:
    void AddRef();
    void Release();
};

template <class T, int SID> struct AllocatorLH {};
template <int MinCapacity, int Granularity, bool NeverShrink> struct ArrayConstPolicy { UPInt Capacity; };

template <class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

template <class T, int SID> struct ArrayLH
{
    ArrayDataBase<T, AllocatorLH<T, SID>, ArrayConstPolicy<0, 8, true> > Data;
    void PushBack(const T& val)
    {
        Data.ResizeNoConstruct(this, Data.Size + 1);
        ::new (&Data.Data[Data.Size - 1]) T(val);
    }
};

namespace Render {

template <class T> struct Rect
{
    // src: Scaleform GFx 4.3.28 Src/Render/Render_Types2D.h:356-377, 465, 548
    Rect() { SetRect(0, 0, 0, 0); }
    Rect(const Rect<T>& rc) { SetRect(rc); }
    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    const Rect<T>& operator=(const Rect<T>& r) { SetRect(r); return *this; }
    T Width() const { return x2 - x1; }
    T Height() const { return y2 - y1; }
    Rect<T>& Offset(T x, T y) { x1 += x; x2 += x; y1 += y; y2 += y; return *this; }
    T x1, y1, x2, y2;
};
typedef Rect<float> RectF;

struct ImageSize
{
    unsigned Width, Height;
};

struct Viewport
{
    // src: Scaleform GFx 4.3.28 Src/Render/Render_Viewport.h:84-99
    Viewport()
    {
        BufferWidth = 0; BufferHeight = 0;
        Left = Top = 0; Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0; Flags = 0;
    }
    Viewport(int bw, int bh, int left, int top, int w, int h, unsigned flags = 0)
    {
        BufferWidth = bw; BufferHeight = bh; Left = left; Top = top; Width = w; Height = h; Flags = flags;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
    }
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned Flags;
};

class Color
{
public:
    // src: Scaleform GFx 4.3.28 Src/Render/Render_Color.h:150-162, 235-241, 508-530
    struct Rgb32
    {
        unsigned char Blue;
        unsigned char Green;
        unsigned char Red;
        unsigned char Alpha;
    };
    union
    {
        Rgb32 Channels;
        unsigned Raw;
    };
    Color(const Color& c) { Raw = c.Raw; }
    unsigned char GetAlpha() const { return Channels.Alpha; }
    unsigned char GetRed() const { return Channels.Red; }
    unsigned char GetGreen() const { return Channels.Green; }
    unsigned char GetBlue() const { return Channels.Blue; }
    void GetRGBFloat(float* pr, float* pg, float* pb) const
    {
        *pr = GetRed() == 0 ? 0 : GetRed() / float(255);
        *pg = GetGreen() == 0 ? 0 : GetGreen() / float(255);
        *pb = GetBlue() == 0 ? 0 : GetBlue() / float(255);
    }
    void GetAlphaFloat(float* pa) const { *pa = GetAlpha() == 0 ? 0 : GetAlpha() / float(255); }
    void GetRGBAFloat(float* pr, float* pg, float* pb, float* pa) const
    {
        GetRGBFloat(pr, pg, pb);
        GetAlphaFloat(pa);
    }
    void GetRGBAFloat(float* prgba) const { GetRGBAFloat(&prgba[0], &prgba[1], &prgba[2], &prgba[3]); }
};

struct Matrix2F
{
    void SetIdentity()
    {
        M[0][0] = 1.0f; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1.0f; M[1][2] = 0; M[1][3] = 0;
    }
    float M[2][4];
};

struct __declspec(align(16)) Matrix4F
{
    void SetIdentity()
    {
        memset(M, 0, sizeof(M));
        M[0][0] = 1.0f;
        M[1][1] = 1.0f;
        M[2][2] = 1.0f;
        M[3][3] = 1.0f;
    }
    float M[4][4];
};

struct Matrix3F
{
    float M[3][4];
};

class MatrixState : public RefCountImplCore
{
public:
    MatrixState();
    virtual void CopyFrom(MatrixState* state);
    virtual void SetUserMatrix(const Matrix2F& user);
    virtual void SetUserMatrix(const Matrix2F& user, const Matrix3F& user3D);

    unsigned char Unknown010[0x150];
    Matrix2F Orient2D;
    Matrix4F Orient3D;
    Rect<int> ViewRectOriginal;
    unsigned char Unknown1D0[0xb0];
    bool UVPOChanged;
    Ptr<RefCountVImpl> pS3DParams;
    unsigned char Unknown290[0x30];
};

// src: Scaleform GFx 4.3.28 Src/Render/Render_Events.h:25-41
enum EventType
{
    Event_InitHAL, Event_Frame, Event_Scene, Event_BeginScene, Event_Display,
    Event_Clear, Event_Mask, Event_PopMask, Event_MaskClear, Event_DrawPrimitive,
    Event_DrawComplex, Event_RenderTarget
};

class RenderEvent
{
public:
    virtual ~RenderEvent();
    virtual void InitializeEvents();
    virtual void Begin(String eventName);
    virtual void End();
};

class RenderTarget
{
public:
    virtual ~RenderTarget();
    virtual void AddRef();
    virtual void Release();
    unsigned char Unknown008[0x18];
    struct RenderTargetDataBase* GetRenderTargetData() const { return pRenderTargetData; }
    const ImageSize& GetBufferSize() const { return BufferSize; }
    const Rect<int>& GetRect() const { return ViewRect; }
    struct RenderTargetDataBase* pRenderTargetData;
    ImageSize BufferSize;
    Rect<int> ViewRect;
};

class HAL
{
public:
    // src: Scaleform GFx 4.3.28 Src/Render/Render_HAL.h:326, 683-684
    enum PushRenderTargetFlags { PRT_NoClear = 0x01 };
    enum HALStateFlags { HS_InRenderTarget = 0x00010, HS_ViewValid = 0x00020 };
    struct RenderTargetEntry
    {
        RenderTargetEntry() {}
        RenderTargetEntry(const RenderTargetEntry& src);
        Ptr<RenderTarget> pRenderTarget;
        MatrixState OldMatrixState;
        Rect<int> OldViewRect;
        Viewport OldViewport;
    };
};

namespace D3D1x {

class TextureManager
{
public:
    void SetSamplerState(unsigned stage, unsigned viewCount, ID3D11ShaderResourceView** views, ID3D11SamplerState* state = 0);
};

struct RenderTargetData
{
    virtual ~RenderTargetData();
    void* pBuffer;
    void* pDepthStencilBuffer;
    UPInt CacheID;
    ID3D11RenderTargetView* pRenderSurface;
    ID3D11DepthStencilView* pDSSurface;
};

class HAL : public Render::HAL
{
public:
    virtual void unresolved_vfunc_00(); virtual void unresolved_vfunc_01(); virtual void unresolved_vfunc_02();
    virtual void unresolved_vfunc_03(); virtual void unresolved_vfunc_04(); virtual void unresolved_vfunc_05();
    virtual void unresolved_vfunc_06(); virtual void unresolved_vfunc_07(); virtual void unresolved_vfunc_08();
    virtual void unresolved_vfunc_09(); virtual void unresolved_vfunc_10(); virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12(); virtual void unresolved_vfunc_13(); virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15(); virtual void unresolved_vfunc_16();
    virtual void updateViewport();
    virtual void unresolved_vfunc_18(); virtual void unresolved_vfunc_19(); virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21(); virtual void unresolved_vfunc_22(); virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24(); virtual void unresolved_vfunc_25(); virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27(); virtual void unresolved_vfunc_28(); virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30(); virtual void unresolved_vfunc_31(); virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33(); virtual void unresolved_vfunc_34(); virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36(); virtual void unresolved_vfunc_37(); virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39(); virtual void unresolved_vfunc_40(); virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42(); virtual void unresolved_vfunc_43(); virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45(); virtual void unresolved_vfunc_46(); virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48(); virtual void unresolved_vfunc_49(); virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51(); virtual void unresolved_vfunc_52(); virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54(); virtual void unresolved_vfunc_55(); virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57(); virtual void unresolved_vfunc_58(); virtual void unresolved_vfunc_59();
    virtual RenderEvent& GetEvent(EventType eventType);
    virtual void PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags, Color clearColor);

    void* pHeap;
    unsigned HALState;
    unsigned char Unknown014[0x14];
    MatrixState* Matrices;
    unsigned char Unknown030[0x28];
    unsigned RTChanges;
    unsigned char Unknown05C[0x1d4];
    bool StencilChecked;
    unsigned char Unknown231[0x47];
    ArrayLH<RenderTargetEntry, 2> RenderTargetStack;
    unsigned char Unknown290[0x60];
    Viewport VP;
    Rect<int> ViewRect;
    unsigned char Unknown32C[0x38364];
    ID3D11DeviceContext* pDeviceContext;
    unsigned char Unknown38698[0x320];
    TextureManager* pTextureManager;
};

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform

using namespace Scaleform;
using namespace Scaleform::Render;

extern const Matrix2F Scaleform_Render_Matrix2x4_float_Identity; // Matrix2F::Identity

// src: Scaleform GFx 4.3.28 Src/Render/D3D1x/D3D1x_HAL.cpp:809-866
void D3D1x::HAL::PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags, Color clearColor)
{
    GetEvent(Event_RenderTarget).Begin(__FUNCTION__);

    HALState |= HS_InRenderTarget;
    RenderTargetEntry entry;
    entry.pRenderTarget = prt;
    entry.OldViewport = VP;
    entry.OldViewRect = ViewRect;
    entry.OldMatrixState.CopyFrom(Matrices);
    Matrices->Orient2D.SetIdentity();
    Matrices->Orient3D.SetIdentity();
    Matrices->SetUserMatrix(Scaleform_Render_Matrix2x4_float_Identity);

    if (!prt)
    {
        RenderTargetStack.PushBack(entry);
        return;
    }
    RenderTargetData* phd = (RenderTargetData*)prt->GetRenderTargetData();

    ID3D11ShaderResourceView* clearViews[2];
    memset(clearViews, 0, sizeof clearViews);
    pTextureManager->SetSamplerState(0, 2, clearViews);

    ID3D11DepthStencilView* pdsView = phd->pDSSurface;
    pDeviceContext->OMSetRenderTargets(1, &phd->pRenderSurface, pdsView);
    StencilChecked = false;
    ++RTChanges;

    if ((flags & PRT_NoClear) == 0)
    {
        float clear[4];
        clearColor.GetRGBAFloat(clear);
        pDeviceContext->ClearRenderTargetView(phd->pRenderSurface, clear);
    }

    Rect<int> viewRect = prt->GetRect();
    const ImageSize& bs = prt->GetBufferSize();
    VP = Viewport(bs.Width, bs.Height, viewRect.x1, viewRect.y1, viewRect.Width(), viewRect.Height());
    ViewRect.x1 = (int)frameRect.x1;
    ViewRect.y1 = (int)frameRect.y1;
    ViewRect.x2 = (int)frameRect.x2;
    ViewRect.y2 = (int)frameRect.y2;

    Matrices->ViewRectOriginal.Offset(-entry.OldViewport.Left, -entry.OldViewport.Top);
    Matrices->UVPOChanged = true;
    HALState |= HS_ViewValid;
    updateViewport();

    RenderTargetStack.PushBack(entry);
}
