// src: Scaleform GFx 4.3.28, Src/Render/Render_ShaderHAL.h, ShaderHAL::drawUncachedFilter (D3D1x instantiation)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h (Ptr), Render_MatrixPool.h (HMatrix), Render_Buffer.h, Render_HAL.h
// src: PC_PDB_2019 0x142154970
#include "f4_common.h"

extern "C" void* memset(void*, int, size_t);

namespace Scaleform {

#define SF_INLINE inline

typedef unsigned long UInt32;
typedef size_t UPInt;
typedef unsigned char UByte;
typedef short SInt16;

template<class C>
class Ptr
{
protected:
    C   *pObject;

public:
    SF_INLINE Ptr() : pObject(0)
    { }
    SF_INLINE Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    SF_INLINE Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    SF_INLINE ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    SF_INLINE const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    SF_INLINE const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    SF_INLINE const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    SF_INLINE C* GetPtr() const               { return pObject; }
    SF_INLINE C& operator * () const          { return *pObject; }
    SF_INLINE C* operator -> ()  const        { return pObject; }
    SF_INLINE operator C* () const            { return pObject; }
};

namespace Alg {
template <typename T> SF_INLINE void Swap(T &a, T &b)
{
    T temp(a);
    a = b;
    b = temp;
}
}

namespace Render {

template <class T>
class Size
{
public:
    T Width, Height;
    Size() {}
    Size(T w, T h) : Width(w), Height(h) {}
    template<class U> Size(const Size<U>& sz) : Width((T)sz.Width), Height((T)sz.Height) {}
};

typedef Size<UInt32> ImageSize;

template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template<>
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
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    Rect() {}
    Rect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    T Width() const  { return x2 - x1; }
    T Height() const { return y2 - y1; }
};
typedef Rect<float> RectF;

struct Color
{
    UInt32 Raw;
    Color(UInt32 c) { Raw = c; }
    Color(const Color& c) { Raw = c.Raw; }
};

template <class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];
    Matrix2x4() {}
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    void SetMatrix(const Matrix2x4& m)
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
};
typedef Matrix2x4<float> Matrix2F;

const Matrix2x4<float> operator * (const Matrix2x4<float>& a, const Matrix2x4<float>& b);

class Cxform
{
public:
    float M[2][4];
};
}}
extern Scaleform::Render::Cxform Scaleform_Render_Cxform_Identity;
namespace Scaleform { namespace Render {

namespace BGSTextureUseDebug {
void LogTextureUse(const char* name, const Size<UInt32>& size);
}

// ---- matrix pool (HMatrix) ----
struct ElementsInfoT { UByte Offsets[5]; };

namespace MatrixPoolImpl {

enum { Pool_DataUnitSize = 16 };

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
    typedef ElementsInfoT ElementsInfo;
};

class DataHeader;
struct EntryHandle
{
    DataHeader*  pHeader;
    inline Matrix2F* GetMatrixPtr();
    inline Cxform*   GetCxformPtr();
    inline bool      FormatHasElement(HMatrixConstants::ElementIndex index) const;
};

}}}

extern const Scaleform::Render::ElementsInfoT Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16];

namespace Scaleform { namespace Render { namespace MatrixPoolImpl {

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
    Cxform*     GetCxformPtr()      { return (Cxform*)GetData(Element_Cxform); }

    const ElementsInfo& GetElementInfo() const
    { return Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & Has_TableMask]; }

    bool FormatHasElement(ElementIndex index)
    {
        return (Format & (1<<index)) != 0;
    }
};

inline Matrix2F* EntryHandle::GetMatrixPtr()        { return pHeader->GetMatrixPtr(); }
inline Cxform*   EntryHandle::GetCxformPtr()        { return pHeader->GetCxformPtr(); }
inline bool      EntryHandle::FormatHasElement(HMatrixConstants::ElementIndex index) const
{ return pHeader->FormatHasElement(index); }

class HMatrix : public HMatrixConstants
{
    EntryHandle *pHandle;
public:
    const Matrix2F& GetMatrix2D() const
    {
        return *pHandle->GetMatrixPtr();
    }
    const Cxform&   GetCxform() const
    {
        if (!pHandle->FormatHasElement(Element_Cxform))
            return Scaleform_Render_Cxform_Identity;
        return *pHandle->GetCxformPtr();
    }
};

}
using MatrixPoolImpl::HMatrix;

// ---- filters / primitives ----
enum FilterType
{
    Filter_Shadow = 1,
    Filter_Blur_End = 5
};

class Filter
{
public:
    UPInt pad0[2];
    unsigned Type;
    unsigned GetFilterType() const { return Type; }
};

class FilterSet
{
public:
    unsigned Scaleform_Render_FilterSet_GetFilterCount() const;
    const Filter* Scaleform_Render_FilterSet_GetFilter(UPInt index) const;
    unsigned GetFilterCount() const { return Scaleform_Render_FilterSet_GetFilterCount(); }
    const Filter* GetFilter(UPInt index) const { return Scaleform_Render_FilterSet_GetFilter(index); }
};

class RenderBuffer
{
public:
    virtual ~RenderBuffer();
    virtual void AddRef();
    virtual void Release();
    virtual void v3();
    virtual void v4();
    class RenderTargetData
    {
    public:
        UPInt pad0[3];
        UPInt CacheID;
    };
    UPInt                pad10[3];
    RenderTargetData*    pRenderTargetData;
    ImageSize            BufferSize;
    RenderTargetData*    GetRenderTargetData() const         { return pRenderTargetData; }
    const ImageSize&     GetBufferSize() const { return BufferSize; }
};

class RenderTarget : public RenderBuffer
{
public:
    virtual void SetInUse(unsigned inUse);
    Rect<int>       ViewRect;
    const Rect<int>& GetRect() const { return ViewRect; }
    const ImageSize     GetSize() const { return ImageSize(ViewRect.Width(), ViewRect.Height()); }
};

enum RenderTargetUse
{
    RTUse_Unused,
    RTUse_InUse,
    RTUse_Unused_Cacheable
};

enum { Target_Source, Target_Destination, Target_Original, Target_Count };

class CacheablePrimitive
{
public:
    enum CacheState
    {
        Cache_Uncached,
        Cache_PreTarget,
        Cache_Target,
        Cache_Count
    };
    virtual ~CacheablePrimitive();
    virtual void AddRef();
    virtual void Release();
    UPInt pad10[5];
    HMatrix* PrimitiveAreaData;
    UPInt pad38[3];
    void SetCacheResults(CacheState state, RenderTarget** results, unsigned count);
    const HMatrix&      GetAreaMatrix(unsigned index =0) const  { return PrimitiveAreaData[index]; }
};

class FilterPrimitive : public CacheablePrimitive
{
public:
    const FilterSet*         pFilters;
    const FilterSet*         GetFilters() const          { return pFilters; }
};

struct BlurFilterState
{
    UPInt data[22];
    BlurFilterState(int maxTex = 8);
};

struct VertexFormat;

class MatrixState
{
public:
    virtual ~MatrixState();
    virtual Matrix2F& GetFullViewportMatrix(const Size<int>& rtSize);
    char pad[0x1e0 - 0x8];
    Matrix2F UserView;
};

class HALProfiler
{
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual bool IsFilterCachingEnabled() const;
    UPInt pad[4];
};

enum BlendMode { Blend_FilterBlend = 0x12 };

class HAL
{
public:
    enum HALStateBits { HS_InRenderTarget = 0x10, HS_DrawingMask = 0x40 };

    struct FilterStackEntry
    {
        Ptr<FilterPrimitive> pPrimitive;
        Ptr<RenderTarget>    pRenderTarget;
    };
    enum DepthStencilMode
    {
        DepthStencil_Invalid,
        DepthStencil_Disabled,
        DepthStencil_StencilClear,
        DepthStencil_StencilClearHigher,
        DepthStencil_StencilIncrementEqual,
        DepthStencil_StencilTestLessEqual,
        DepthStencil_DepthWrite,
        DepthStencil_DepthTestEqual
    };
    enum PushRenderTargetFlags { PRT_NoClear = 1, PRT_Resolve = 2, PRT_NoSet = 4 };

    virtual ~HAL();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil);
    virtual void v17();
    virtual void PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0);
    virtual void PopRenderTarget(unsigned flags = 0);
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void applyBlendModeEnable(bool enabled);
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void drawUncachedFilter(const FilterStackEntry&);
    virtual void drawCachedFilter(FilterPrimitive*);
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void applyDepthStencilMode(unsigned mode, unsigned stencilRef);
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void applyRasterModeImpl(unsigned mode);

    UPInt pad08;
    unsigned HALState;
    char pad14[0x28 - 0x14];
    Ptr<MatrixState> Matrices;
    HALProfiler Profiler;
    unsigned pad58;
    unsigned AccFilters;
    unsigned pad60;
    unsigned FillFlags;
    char pad68[0x231 - 0x68];
    bool StencilAvailable;
    bool pad232;
    bool DepthBufferAvailable;
    char pad234[0x238 - 0x234];
    unsigned CurrentSceneRasterMode;
    char pad23c[0x270 - 0x23c];
    unsigned MaskStackTop;
    char pad274[0x330 - 0x274];

    void applyBlendMode(BlendMode mode, bool sourceAc = false, bool forceAc = false);
protected:
    BlendMode getLastBlendModeOrDefault() const;
};

namespace D3D1x {

class ShaderManager
{
public:
    static const int MaximumFilterPasses = 120;
    unsigned Scaleform_Render_StaticShaderManager_GetFilterPasses(const Filter* filter, unsigned fillFlags, unsigned* passes) const;
    char data[0x37170];
};

class ShaderInterface
{
public:
    char data[0x1190];
};

}

template <class ShaderManagerType, class ShaderInterfaceType>
class ShaderHAL : public HAL
{
public:
    char padShader[0x28];
    ShaderManagerType SManager;
    ShaderInterfaceType ShaderData;
    const VertexFormat* MappedXY16iAlphaTexture[3];
    const VertexFormat* MappedXY16iAlphaSolid[3];

    virtual void drawUncachedFilter(const FilterStackEntry&);
    virtual void drawFilter(const Matrix2F& mvp, const Cxform & cx, const Filter* filter, Ptr<RenderTarget> * targets,
                            unsigned* shaders, unsigned pass, unsigned passCount, const VertexFormat* pvf,
                            BlurFilterState& leBlur);
    virtual void v56();
    virtual void setBatchUnitSquareVertexStream();
};

template<>
void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::drawUncachedFilter(const FilterStackEntry& e)
{
    const FilterSet* filters = e.pPrimitive->GetFilters();
    unsigned filterCount = filters->GetFilterCount();
    const Filter* filter = 0;
    unsigned pass = 0, passes = 0;

    if ( !e.pPrimitive || !e.pRenderTarget )
        return;

    Ptr<RenderTarget> temporaryTextures[Target_Count];
    memset(temporaryTextures, 0, sizeof temporaryTextures);

    ImageSize size = e.pRenderTarget->GetSize();
    BGSTextureUseDebug::LogTextureUse("drawUncachedFilter", size);
    temporaryTextures[Target_Source] = e.pRenderTarget;

    setBatchUnitSquareVertexStream();
    applyDepthStencilMode(DepthStencil_Disabled, 0);
    applyBlendMode(Blend_FilterBlend, true, false);
    applyBlendModeEnable(true);

    BlurFilterState lowEndBlurState(8);

    unsigned shaders[D3D1x::ShaderManager::MaximumFilterPasses];
    for ( unsigned i = 0; i < filterCount; ++i )
    {
        filter = filters->GetFilter(i);
        passes = SManager.Scaleform_Render_StaticShaderManager_GetFilterPasses(filter, FillFlags, shaders);

        bool requireSource = false;
        if ( filter->GetFilterType() >= Filter_Shadow &&
             filter->GetFilterType() <= Filter_Blur_End )
        {
            if (temporaryTextures[Target_Original] &&
                temporaryTextures[Target_Original] != temporaryTextures[Target_Source] &&
                temporaryTextures[Target_Original] != temporaryTextures[Target_Destination])
                temporaryTextures[Target_Original]->SetInUse(RTUse_Unused_Cacheable);

            temporaryTextures[Target_Original] = temporaryTextures[Target_Source];
            requireSource = true;
        }

        for (pass = 0; pass < passes; ++pass)
        {
            if (pass == passes-1 && i == filterCount-1)
                break;

            if ( !temporaryTextures[Target_Destination] )
            {
                temporaryTextures[Target_Destination] = *CreateTempRenderTarget(size, false);

                if ( !temporaryTextures[Target_Destination] )
                {
                    temporaryTextures[Target_Source]->SetInUse(RTUse_Unused);
                    temporaryTextures[Target_Source] = 0;
                    i = filterCount;
                    break;
                }
            }

            RenderTarget* prt = temporaryTextures[Target_Destination];
            const Rect<int>& viewRect = prt->GetRect();
            PushRenderTarget(RectF((float)viewRect.x1, (float)viewRect.y1, (float)viewRect.x2, (float)viewRect.y2), prt);

            Matrix2F mvp = Matrices->GetFullViewportMatrix(prt->GetBufferSize());
            drawFilter(mvp, Scaleform_Render_Cxform_Identity, filter, temporaryTextures, shaders, pass, passes,
                MappedXY16iAlphaTexture[1], lowEndBlurState);

            if ( requireSource && pass == 0)
            {
                temporaryTextures[Target_Source] = *CreateTempRenderTarget(size, false);

                if ( !temporaryTextures[Target_Source] )
                {
                    temporaryTextures[Target_Source]->SetInUse(RTUse_Unused);
                    temporaryTextures[Target_Source] = 0;
                    i = filterCount;
                    break;
                }
            }

            PopRenderTarget(PRT_NoSet);

            Alg::Swap(temporaryTextures[Target_Source], temporaryTextures[Target_Destination]);
        }
    }

    bool cacheAsBitmap = passes == 0;

    if (temporaryTextures[Target_Source] && (Profiler.IsFilterCachingEnabled() || cacheAsBitmap))
    {
        RenderTarget* cacheResults[2] = { temporaryTextures[Target_Source], temporaryTextures[Target_Original] };
        e.pPrimitive->SetCacheResults(cacheAsBitmap ? FilterPrimitive::Cache_Target : FilterPrimitive::Cache_PreTarget, cacheResults, cacheAsBitmap ? 1 : 2);
        cacheResults[0]->GetRenderTargetData()->CacheID = reinterpret_cast<UPInt>(e.pPrimitive.GetPtr());
        if ( cacheResults[1] )
            cacheResults[1]->GetRenderTargetData()->CacheID = reinterpret_cast<UPInt>(e.pPrimitive.GetPtr());
    }
    else
    {
        e.pPrimitive->SetCacheResults(FilterPrimitive::Cache_Uncached, 0, 0);
    }

    PopRenderTarget();

    if ( MaskStackTop != 0 )
    {
        bool drawingMask = (HALState & HS_DrawingMask) != 0;
        unsigned stencilRef = drawingMask ? MaskStackTop-1 : MaskStackTop;
        if (StencilAvailable)
            applyDepthStencilMode(drawingMask ? DepthStencil_StencilIncrementEqual : DepthStencil_StencilTestLessEqual, stencilRef);
        else if (DepthBufferAvailable)
            applyDepthStencilMode(drawingMask ? DepthStencil_DepthWrite : DepthStencil_DepthTestEqual, stencilRef);
    }

    applyRasterModeImpl(CurrentSceneRasterMode);

    if (passes != 0)
    {
        FilterPrimitive* prim = e.pPrimitive;
        const Matrix2F& mvp = Matrices->UserView * prim->GetAreaMatrix().GetMatrix2D();
        const Cxform&   cx  = prim->GetAreaMatrix().GetCxform();
        applyBlendMode(getLastBlendModeOrDefault(), true, true);
        drawFilter(mvp, cx, filter, temporaryTextures, shaders, pass, passes, MappedXY16iAlphaTexture[1], lowEndBlurState);
        applyBlendMode(getLastBlendModeOrDefault(), false, (HALState&HS_InRenderTarget) != 0);
    }
    else
    {
        drawCachedFilter(e.pPrimitive);
    }

    for ( unsigned i = 0; i < Target_Count; ++i )
    {
        if (temporaryTextures[i])
            temporaryTextures[i]->SetInUse(RTUse_Unused);
    }
    AccFilters += filters->GetFilterCount();
}

}}
