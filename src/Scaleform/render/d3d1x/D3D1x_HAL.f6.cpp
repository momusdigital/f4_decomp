// Functions of Scaleform/render/d3d1x/D3D1x_HAL in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142153910  Scaleform/render/render_shaderhal.h:715
namespace ns_Scaleform_Render_ShaderHAL_drawBlendPrimitive {
extern unsigned char Scaleform_Render_StaticShaderManager_warned;
namespace Scaleform {
class __declspec(novtable) RefCountImplCore {
  public:
    virtual ~RefCountImplCore();
    // Only the layout matters here. AddRef and Release own all accesses.
    int RefCount;
};

class RefCountVImpl : public RefCountImplCore {
  public:
    virtual void AddRef();
    virtual void Release();
};

template <class T> struct Ptr {
    T* pObject;
    T* operator->() const { return pObject; }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
};

class RefCountImpl : public RefCountImplCore {
  public:
    void Release();
};

namespace Render {
template <class T> struct Size {
    T Width, Height;
    Size(T w, T h) : Width(w), Height(h) {}
};
template <class T> struct Rect {
    T x1, y1, x2, y2;
    Size<T> GetSize() const { return Size<T>(x2 - x1, y2 - y1); }
};
template <class T> struct Matrix2x4Data {
    __declspec(align(16)) T M[2][4];
};
template <class T> class Matrix2x4 : public Matrix2x4Data<T> {
  public:
    Matrix2x4() {
        M[0][0] = 1;
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][1] = 1;
        M[1][2] = 0;
        M[1][3] = 0;
    }
    Matrix2x4(const Matrix2x4& src) {
        M[0][0] = src.M[0][0];
        M[0][1] = src.M[0][1];
        M[0][2] = src.M[0][2];
        M[0][3] = src.M[0][3];
        M[1][0] = src.M[1][0];
        M[1][1] = src.M[1][1];
        M[1][2] = src.M[1][2];
        M[1][3] = src.M[1][3];
    }
    void AppendScaling(T sx, T sy) {
        M[0][0] *= sx;
        M[0][1] *= sx;
        M[0][2] *= sx;
        M[0][3] *= sx;
        M[1][0] *= sy;
        M[1][1] *= sy;
        M[1][2] *= sy;
        M[1][3] *= sy;
    }
    void AppendTranslation(T tx, T ty) {
        M[0][3] += tx;
        M[1][3] += ty;
    }
};
typedef Matrix2x4<float> Matrix2F;

namespace MatrixPoolImpl {
struct HMatrixConstants {
    struct ElementsInfo {
        unsigned char Offsets[5];
    };
};
extern const HMatrixConstants::ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[];
struct EntryHandle;
class DataHeader {
  public:
    EntryHandle* pHandle;
    unsigned long RefCount;
    short DataPageOffset;
    unsigned char UnitSize, Format;

    const Matrix2F& GetMatrix2D() const {
        const int offset = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & 15].Offsets[4] * 16;
        const unsigned char* payload = reinterpret_cast<const unsigned char*>(this + 1);
        return *reinterpret_cast<const Matrix2F*>(payload + offset);
    }
};
struct EntryHandle {
    DataHeader* pHeader;
};
class HMatrix {
  public:
    EntryHandle* pHandle;
    const Matrix2F& GetMatrix2D() const { return pHandle->pHeader->GetMatrix2D(); }
};
}

enum BlendMode {
    BlendLayer = 2,
    BlendLighten = 5,
    BlendDarken,
    BlendDifference,
    BlendOverlay = 13,
    BlendHardLight
};
class CacheablePrimitive {
  public:
    char cacheState[0x30];
    struct {
        MatrixPoolImpl::HMatrix* Data;
        size_t Size, Capacity;
    } PrimitiveArea;
    bool MaskPresent;
};
class BlendPrimitive : public CacheablePrimitive {
  public:
    BlendMode BlendModeValue;
};
class Texture {
  public:
    char imageState[0x30];
    Size<unsigned long> ImgSize;
    Size<float> GetSizeF() const { return Size<float>((float)ImgSize.Width, (float)ImgSize.Height); }
};
class RenderTarget : public RefCountVImpl {
  public:
    char bufferState[0x20];
    Rect<int> ViewRect;
};

// Cleanup calls the base release function directly, without a virtual dispatch.
class StereoImplBase : public RefCountImpl {};
class __declspec(novtable) MatrixState : public RefCountImplCore {
  public:
    virtual const Matrix2F& GetFullViewportMVP(const Size<int>&);
    char transforms[0x278];
    StereoImplBase* S3DImpl;
    char viewportState[0x30];

    ~MatrixState() {
        if (S3DImpl)
            S3DImpl->Release();
    }
};

class HAL {
  public:
    virtual void unresolved_0();
    virtual void unresolved_1();
    virtual void unresolved_2();
    virtual void unresolved_3();
    virtual void unresolved_4();
    virtual void unresolved_5();
    virtual void unresolved_6();
    virtual void unresolved_7();
    virtual void unresolved_8();
    virtual void unresolved_9();
    virtual void unresolved_10();
    virtual void unresolved_11();
    virtual void unresolved_12();
    virtual void unresolved_13();
    virtual void unresolved_14();
    virtual void unresolved_15();
    virtual void unresolved_16();
    virtual void unresolved_17();
    virtual void unresolved_18();
    virtual void unresolved_19();
    virtual void unresolved_20();
    virtual void unresolved_21();
    virtual void unresolved_22();
    virtual void unresolved_23();
    virtual void unresolved_24();
    virtual void unresolved_25();
    virtual void unresolved_26();
    virtual void unresolved_27();
    virtual void unresolved_28();
    virtual void unresolved_29();
    virtual void unresolved_30();
    virtual void unresolved_31();
    virtual void unresolved_32();
    virtual void unresolved_33();
    virtual void unresolved_34();
    virtual void unresolved_35();
    virtual void unresolved_36();
    virtual void unresolved_37();
    virtual void unresolved_38();
    virtual void unresolved_39();
    virtual void unresolved_40();
    virtual void unresolved_41();
    virtual void unresolved_42();
    virtual void unresolved_43();
    virtual void unresolved_44();
    virtual void unresolved_45();
    virtual void unresolved_46();
    virtual void unresolved_47();
    virtual void unresolved_48();
    virtual void unresolved_49();
    virtual void unresolved_50();
    virtual void unresolved_51();
    virtual void unresolved_52();
    virtual void unresolved_53();
    virtual void unresolved_54();
    virtual void unresolved_55();
    virtual void unresolved_56();
    virtual void unresolved_57();
    virtual void unresolved_58();
    virtual void unresolved_59();
    virtual void unresolved_60();
    virtual void unresolved_61();
    virtual void unresolved_62();
    virtual void unresolved_63();
    virtual void unresolved_64();
    virtual void unresolved_65();
    virtual void unresolved_66();
    virtual void unresolved_67();
    virtual void unresolved_68();
    virtual void unresolved_69();
    virtual void unresolved_70();
    virtual void unresolved_71();
    virtual void unresolved_72();
    virtual void unresolved_73();
    virtual void unresolved_74();
    virtual void drawScreenQuad();
    struct RenderTargetEntry {
        Ptr<RenderTarget> pRenderTarget;
        __declspec(align(16)) MatrixState OldMatrixState;
        Rect<int> OldViewRect;
        char OldViewport[0x2c];

        RenderTargetEntry(const RenderTargetEntry&);
    };
    char notifyState[0x20];
    MatrixState* Matrices;
    // This build reads the stack at 0x278 and the count at 0x280.
    char renderState[0x248];
    struct {
        RenderTargetEntry* Data;
        size_t Size, Capacity;
        const RenderTargetEntry& Back() const { return Data[Size - 1]; }
    } RenderTargetStack;
    char viewState[0xa0];
};

struct VertexFormat;
struct ImageFillMode {
    unsigned char Fill;
    explicit ImageFillMode(unsigned char mode) : Fill(mode) {}
    ImageFillMode(const ImageFillMode& other) : Fill(other.Fill) {}
};
namespace D3D1x {
struct ShaderDesc {
    enum ShaderType { DefaultShader = 0x20000 };
};
struct UniformVar {
    short Location, ShadowOffset;
    unsigned char ElementSize;
    short Size;
    unsigned char ElementCount, BatchSize;
};
struct BatchVar {
    char Array, Offset;
    unsigned char Size;
};
struct VertexShaderDesc {
    char header[0x20];
    const UniformVar* Uniforms;
    const BatchVar* BatchUniforms;
};
struct FragShaderDesc {
    char header[0x20];
    const UniformVar* Uniforms;
    const BatchVar* BatchUniforms;
};
struct Uniform;
struct ShaderPair {
    const void* pVS;
    const VertexShaderDesc* pVDesc;
    const void* pFS;
    const FragShaderDesc* pFDesc;
    const VertexFormat* pVFormat;
};
class Texture;
}
template <class U, class S> class ShaderInterfaceBase {
  public:
    float UniformData[1088];
    bool UniformSet[25];
    Texture* Textures[4];
    bool PrimitiveOpen;
    void BeginPrimitive() {
        if (!PrimitiveOpen) {
            PrimitiveOpen = true;
            memset(UniformSet, 0, sizeof(UniformSet));
            memset(Textures, 0, sizeof(Textures));
        }
    }
};
typedef ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair> ShaderBase;

// SetUniform0 receives the shader interface first and writes its uniform buffers.
// @f4-second-body 0x142151fa0
void Scaleform_Render_ShaderInterfaceBase_SetUniform0(ShaderBase* self, const D3D1x::ShaderPair& sd, unsigned var, const float* v, unsigned n,
                   unsigned index, unsigned batch) {
    if (sd.pVDesc->Uniforms[var].Size)
        memcpy(self->UniformData + sd.pVDesc->Uniforms[var].ShadowOffset +
                   index * sd.pVDesc->Uniforms[var].ElementSize,
               v, n * sizeof(float));
    if (sd.pFDesc->Uniforms[var].Size)
        memcpy(self->UniformData + sd.pFDesc->Uniforms[var].ShadowOffset +
                   index * sd.pFDesc->Uniforms[var].ElementSize,
               v, n * sizeof(float));
    self->UniformSet[var] = true;
}

// SetUniform forwards its interface pointer as the first argument to SetUniform0.
// @f4-second-body 0x142152070
void Scaleform_Render_ShaderInterfaceBase_SetUniform(ShaderBase* self, const D3D1x::ShaderPair& sd, unsigned var, const float* v, unsigned n,
                   unsigned index, unsigned batch) {
    if (sd.pVDesc->BatchUniforms[var].Offset >= 0) {
        unsigned array = sd.pVDesc->BatchUniforms[var].Array;
        Scaleform_Render_ShaderInterfaceBase_SetUniform0(
            self, sd, array, v, n,
            index + batch * sd.pVDesc->Uniforms[array].BatchSize + sd.pVDesc->BatchUniforms[var].Offset, 0);
    } else if (sd.pFDesc->BatchUniforms[var].Offset >= 0) {
        unsigned array = sd.pFDesc->BatchUniforms[var].Array;
        Scaleform_Render_ShaderInterfaceBase_SetUniform0(
            self, sd, array, v, n,
            index + batch * sd.pFDesc->Uniforms[array].BatchSize + sd.pFDesc->BatchUniforms[var].Offset, 0);
    } else
        Scaleform_Render_ShaderInterfaceBase_SetUniform0(self, sd, var, v, n, index, batch);
}
namespace D3D1x {
class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair> {
  public:
    void* pHal;
    ShaderPair CurShaders;
    void *pLastVS, *pLastFS, *pLastDecl;
    bool SetStaticShader(ShaderDesc::ShaderType, const VertexFormat*);
    void SetTexture(ShaderPair, unsigned, Render::Texture*, ImageFillMode, unsigned);
    void Finish(unsigned);
};
}
namespace D3D1x {
class ShaderManager;
}

// SetBlendFill takes the shader manager first, followed by the blend mode and transforms.
// @f4-second-body 0x14214f8a0
void Scaleform_Render_StaticShaderManager_SetBlendFill(D3D1x::ShaderManager* manager, BlendMode mode, const Matrix2x4<float>& mvp,
                   Texture** ptextures, const Matrix2x4<float>* texgen, const VertexFormat* pvf,
                   D3D1x::ShaderInterface* psi) {
    int shader = D3D1x::ShaderDesc::DefaultShader;
    switch (mode) {
    case BlendLayer:
        shader = 0x160001;
        break;
    case BlendLighten:
        shader = 0x160000;
        break;
    case BlendDarken:
        shader = 0x160010;
        break;
    case BlendDifference:
        shader = 0x160002;
        break;
    case BlendOverlay:
        shader = 0x160008;
        break;
    case BlendHardLight:
        shader = 0x160004;
        break;
    default:
        if (!Scaleform_Render_StaticShaderManager_warned)
            Scaleform_Render_StaticShaderManager_warned = 1;
        break;
    }
    psi->SetStaticShader(static_cast<D3D1x::ShaderDesc::ShaderType>(shader), pvf);
    psi->BeginPrimitive();
    const D3D1x::ShaderPair& shaders = psi->CurShaders;
    Scaleform_Render_ShaderInterfaceBase_SetUniform(psi, shaders, 12, mvp.M[0], 8, 0, 0);
    Scaleform_Render_ShaderInterfaceBase_SetUniform(psi, shaders, 20, texgen[0].M[0], 8, 0, 0);
    psi->SetTexture(shaders, 17, ptextures[0], ImageFillMode(1), 0);
    if (ptextures[1]) {
        Scaleform_Render_ShaderInterfaceBase_SetUniform(psi, shaders, 20, texgen[1].M[0], 8, 2, 0);
        psi->SetTexture(shaders, 7, ptextures[1], ImageFillMode(1), 0);
    }
    if (ptextures[2]) {
        Scaleform_Render_ShaderInterfaceBase_SetUniform(psi, shaders, 20, texgen[2].M[0], 8, 2, 0);
        psi->SetTexture(shaders, 0, ptextures[2], ImageFillMode(1), 0);
    }
    psi->Finish(1);
}
namespace D3D1x {
class ShaderManager {
    char shaders[0x37170];
};
}

template <class Manager, class Interface> class ShaderHAL : public HAL {
    char Shader[0x28];
    Manager SManager;
    Interface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];

  public:
    virtual void drawBlendPrimitive(BlendPrimitive*, Texture*, Texture*, Texture*);
};

// src: PC_PDB_2019 0x142153910
template <>
void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::drawBlendPrimitive(BlendPrimitive* prim,
                                                                                 Texture* blendSource,
                                                                                 Texture* blendDest,
                                                                                 Texture* blendAlpha) {
    const Size<int> size = RenderTargetStack.Back().pRenderTarget->ViewRect.GetSize();
    const Matrix2F& viewport = Matrices->GetFullViewportMVP(size);
    Texture* ptextures[3];
    ptextures[0] = blendSource;
    ptextures[1] = blendDest;
    // Snapshot the viewport before copying the render target stack entry.
    const Matrix2F& mvp = Matrix2F(viewport);
    Matrix2F texgen[3];
    const Matrix2F& area = prim->PrimitiveArea.Data[0].GetMatrix2D();
    const float width = area.M[0][0];
    const float height = area.M[1][1];
    const Size<float> sourceSize = blendSource->GetSizeF();
    const float sourceScaleX = width / sourceSize.Width;
    const float sourceScaleY = height / sourceSize.Height;
    texgen[0].AppendScaling(sourceScaleX, sourceScaleY);
    ptextures[2] = blendAlpha;
    if (blendAlpha) {
        const Size<float> alphaSize = blendAlpha->GetSizeF();
        const float alphaScaleX = width / alphaSize.Width;
        const float alphaScaleY = height / alphaSize.Height;
        texgen[2].AppendScaling(alphaScaleX, alphaScaleY);
    }
    if (blendDest) {
        const Size<float> destSize = blendDest->GetSizeF();
        const float destScaleX = width / destSize.Width;
        const float destScaleY = height / destSize.Height;
        texgen[1].AppendScaling(destScaleX, destScaleY);
        RenderTargetEntry e = RenderTargetStack.Back();
        const float tx = (area.M[0][3] - e.OldViewRect.x1) / blendDest->ImgSize.Width;
        const float ty = (area.M[1][3] - e.OldViewRect.y1) / blendDest->ImgSize.Height;
        texgen[1].AppendTranslation(tx, ty);
    }
    Scaleform_Render_StaticShaderManager_SetBlendFill(&SManager, prim->BlendModeValue, mvp, ptextures, texgen, MappedXY16iAlphaTexture[1],
                  &ShaderData);
    drawScreenQuad();
}
}
}
}   // namespace ns_Scaleform_Render_ShaderHAL_drawBlendPrimitive

// @f4 0x142153cf0  Scaleform/render/render_shaderhal.h:345
namespace ns_Scaleform_Render_ShaderHAL_drawCachedFilter {
namespace Scaleform {
template <class T> class Ptr {
public:
    T *pObject;
    Ptr() { memset(&pObject, 0, sizeof pObject); }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    void operator=(T *object) {
        if (object)
            object->AddRef();
        if (pObject)
            pObject->Release();
        pObject = object;
    }
    void Pick(T *object) {
        if (pObject)
            pObject->Release();
        pObject = object;
    }
    T *operator->() const { return pObject; }
};

namespace Render {
template <class T> class Size {
public:
    T Width, Height;
    Size(T w, T h) : Width(w), Height(h) {}
};
template <class T> class RectData {
public:
    T x1, y1, x2, y2;
};
template <class T> class Rect : public RectData<T> {
public:
    using RectData<T>::x1;
    using RectData<T>::x2;
    using RectData<T>::y1;
    using RectData<T>::y2;
    Rect(T width, T height) {
        x1 = y1 = 0;
        x2 = width;
        y2 = height;
    }
    T Width() const { return x2 - x1; }
    T Height() const { return y2 - y1; }
};
class Color {
public:
    unsigned Raw;
    Color(unsigned raw) : Raw(raw) {}
    Color(const Color &other) : Raw(other.Raw) {}
};
class Cxform {
public:
    float M[2][4];
};
extern const Cxform Scaleform_Render_Cxform_Identity;
extern const unsigned char Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[][5];

template <class T> class Matrix2x4Data {
public:
    __declspec(align(16)) T M[2][4];
};
template <class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    using Matrix2x4Data<T>::M;
    Matrix2x4() {
        M[0][0] = 1;
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][1] = 1;
        M[1][2] = 0;
        M[1][3] = 0;
    }
    Matrix2x4(const Matrix2x4 &src) {
        M[0][0] = src.M[0][0];
        M[0][1] = src.M[0][1];
        M[0][2] = src.M[0][2];
        M[0][3] = src.M[0][3];
        M[1][0] = src.M[1][0];
        M[1][1] = src.M[1][1];
        M[1][2] = src.M[1][2];
        M[1][3] = src.M[1][3];
    }
    void AppendScaling(T sx, T sy) {
        M[0][0] *= sx;
        M[0][1] *= sx;
        M[0][2] *= sx;
        M[0][3] *= sx;
        M[1][0] *= sy;
        M[1][1] *= sy;
        M[1][2] *= sy;
        M[1][3] *= sy;
    }
    void AppendTranslation(T tx, T ty) {
        M[0][3] += tx;
        M[1][3] += ty;
    }
};
typedef Matrix2x4<float> Matrix;
const Matrix operator*(const Matrix &, const Matrix &);
class MatrixState {
public:
    virtual ~MatrixState();
    virtual Matrix &GetFullViewportMatrix(const Size<int> &);
    char viewAndProjection[0x1d8];
    Matrix UserView;
};
namespace MatrixPoolImpl {
struct DataHeader {
    void *pHandle;
    unsigned long RefCount;
    short DataPageOffset;
    unsigned char UnitSize, Format;
    const unsigned char *GetData(unsigned field) const {
        const unsigned char *data = reinterpret_cast<const unsigned char *>(this + 1);
        return data + 16 * Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & 15][field];
    }
};
struct EntryHandle {
    DataHeader *pHeader;
};
struct HMatrix {
    EntryHandle *pHandle;
    const Matrix &GetMatrix() const {
        return *reinterpret_cast<const Matrix *>(pHandle->pHeader->GetData(4));
    }
    const Cxform &GetCxform() const {
        if (!(pHandle->pHeader->Format & 1))
            return Scaleform_Render_Cxform_Identity;
        return *reinterpret_cast<const Cxform *>(pHandle->pHeader->GetData(0));
    }
};
} // namespace MatrixPoolImpl
class Texture {
public:
    char imageState[0x30];
    Size<unsigned long> ImgSize;
};
class RenderTarget {
public:
    virtual ~RenderTarget();
    virtual void AddRef();
    virtual void Release();
    virtual Texture *GetTexture();
    virtual bool IsInUse();
    virtual void SetInUse(unsigned);
    char bufferState[0x18];
    struct RenderTargetData {
        void *methods, *pBuffer, *pDepthStencilBuffer;
        uint64_t CacheID;
    } *pRenderTargetData;
    Size<unsigned long> BufferSize;
    Rect<int> ViewRect;
};
class Filter;
class FilterSet {
public:
    const Filter *GetFilter(size_t index) const;
};
// The caller subtracts one from a 32-bit element count to select the last filter.
extern unsigned Scaleform_Render_FilterSet_GetFilterCount(const FilterSet *);
class CacheablePrimitive {
public:
    enum CacheState { Uncached, PreTarget, Target };
    char primitiveState[0x18];
    CacheState Caching;
    RenderTarget *CacheResults[2];
    MatrixPoolImpl::HMatrix *PrimitiveArea;
    void SetCacheResults(CacheState, RenderTarget **, unsigned);
};
extern void Scaleform_Render_CacheablePrimitive_GetCacheResults(CacheablePrimitive *, RenderTarget **, unsigned);
class FilterPrimitive : public CacheablePrimitive {
public:
    char areaState[0x18];
    FilterSet *pFilters;
};
struct BlurFilterState {
    int MaxTexOps, Passes;
    bool Prims, UsesOriginal;
    struct BlurFilterParams {
        unsigned Mode, Passes;
        float BlurX, BlurY, Offset[2], Strength;
        unsigned Colors[2];
    };
    BlurFilterParams PassParams[3];
    float SizeX, SizeY, Samples;
    int Quads, SamplesPerQuad;
    const void *CurPass;
    int BoxTCs, BaseTCs, TotalTCs, VertexAttrs;
    explicit BlurFilterState(int);
};
extern const char str_drawCachedFilter[];
namespace BGSTextureUseDebug {
void LogTextureUse(const char *, const Size<unsigned long> &);
}
enum BlendMode { Blend_Normal = 1 };
struct VertexFormat;
struct ImageFillMode {
    unsigned char Fill;
    explicit ImageFillMode(unsigned char mode) : Fill(mode) {}
    ImageFillMode(const ImageFillMode &other) : Fill(other.Fill) {}
};
namespace D3D1x {
struct ShaderDesc {
    enum ShaderType { DefaultShader = 0x20000 };
};
struct UniformVar {
    short Location, ShadowOffset;
    unsigned char ElementSize;
    short Size;
    unsigned char ElementCount, BatchSize;
};
struct BatchVar {
    char Array, Offset;
    unsigned char Size;
};
struct VertexShaderDesc {
    char header[0x20];
    const UniformVar *Uniforms;
    const BatchVar *BatchUniforms;
};
struct FragShaderDesc {
    char header[0x20];
    const UniformVar *Uniforms;
    const BatchVar *BatchUniforms;
};
struct Uniform;
struct ShaderPair {
    const void *pVS;
    const VertexShaderDesc *pVDesc;
    const void *pFS;
    const FragShaderDesc *pFDesc;
    const VertexFormat *pVFormat;
};
class Texture;
} // namespace D3D1x
template <class U, class S> class ShaderInterfaceBase {
public:
    float UniformData[1088];
    bool UniformSet[25];
    Texture *Textures[4];
    bool PrimitiveOpen;
    void SetCxform(const S &, const Cxform &, unsigned, unsigned);
    void BeginPrimitive() {
        if (!PrimitiveOpen) {
            PrimitiveOpen = true;
            memset(UniformSet, 0, sizeof(UniformSet));
            memset(Textures, 0, sizeof(Textures));
        }
    }
};
typedef ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair> ShaderBase;

// SetUniform0 receives the shader interface first and writes its uniform buffers.
// @f4-second-body 0x142151fa0
void Scaleform_Render_ShaderInterfaceBase_SetUniform0(ShaderBase *self, const D3D1x::ShaderPair &sd, unsigned var, const float *v, unsigned n,
                   unsigned index, unsigned batch) {
    if (sd.pVDesc->Uniforms[var].Size)
        memcpy(self->UniformData + sd.pVDesc->Uniforms[var].ShadowOffset +
                   index * sd.pVDesc->Uniforms[var].ElementSize,
               v, n * sizeof(float));
    if (sd.pFDesc->Uniforms[var].Size)
        memcpy(self->UniformData + sd.pFDesc->Uniforms[var].ShadowOffset +
                   index * sd.pFDesc->Uniforms[var].ElementSize,
               v, n * sizeof(float));
    self->UniformSet[var] = true;
}

// SetUniform forwards its interface pointer as the first argument to SetUniform0.
// @f4-second-body 0x142152070
void Scaleform_Render_ShaderInterfaceBase_SetUniform(ShaderBase *self, const D3D1x::ShaderPair &sd, unsigned var, const float *v, unsigned n,
                   unsigned index, unsigned batch) {
    if (sd.pVDesc->BatchUniforms[var].Offset >= 0) {
        unsigned array = sd.pVDesc->BatchUniforms[var].Array;
        Scaleform_Render_ShaderInterfaceBase_SetUniform0(
            self, sd, array, v, n,
            index + batch * sd.pVDesc->Uniforms[array].BatchSize + sd.pVDesc->BatchUniforms[var].Offset, 0);
    } else if (sd.pFDesc->BatchUniforms[var].Offset >= 0) {
        unsigned array = sd.pFDesc->BatchUniforms[var].Array;
        Scaleform_Render_ShaderInterfaceBase_SetUniform0(
            self, sd, array, v, n,
            index + batch * sd.pFDesc->Uniforms[array].BatchSize + sd.pFDesc->BatchUniforms[var].Offset, 0);
    } else
        Scaleform_Render_ShaderInterfaceBase_SetUniform0(self, sd, var, v, n, index, batch);
}
namespace D3D1x {
class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair> {
public:
    void *pHal;
    ShaderPair CurShaders;
    bool SetStaticShader(ShaderDesc::ShaderType, const VertexFormat *);
    void SetTexture(ShaderPair, unsigned, Render::Texture *, ImageFillMode, unsigned);
    void Finish(unsigned);
};
} // namespace D3D1x
template <class S, class V, class U, class I, class T> class StaticShaderManager {
public:
    unsigned GetFilterPasses(const Filter *, unsigned, unsigned *) const;
    char shaderStorage[0x374c8 - 0x358];
};
namespace D3D1x {
class ShaderManager
    : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture> {};
} // namespace D3D1x
class ProfileViews {
public:
    struct Methods {
        void *profileOps[3];
        bool (*IsFilterCachingEnabled)(ProfileViews *);
    } *methods;
};
class HAL {
public:
    struct Methods {
        void *displayOps[22];
        RenderTarget *(*CreateTempRenderTarget)(HAL *, const Size<unsigned long> &, bool);
        void *setRenderTarget;
        void (*PushRenderTarget)(HAL *, const Rect<float> &, RenderTarget *, unsigned, Color);
        void (*PopRenderTarget)(HAL *, unsigned);
        void *queueOps[15];
        void (*applyBlendModeEnable)(HAL *, bool);
        void *cacheOps[8];
        void (*drawCachedFilter)(HAL *, FilterPrimitive *);
        void *stateOps[27];
        void (*applyDepthStencilMode)(HAL *, unsigned, unsigned);
        void *blendOps[5];
        void (*applyRasterModeImpl)(HAL *, unsigned);
        void (*drawFilter)(HAL *, const Matrix &, const Cxform &, const Filter *, Ptr<RenderTarget> *,
                           unsigned *, unsigned, unsigned, const VertexFormat *, BlurFilterState &);
        void *drawOps;
        void (*setVertexArray)(HAL *);
        void (*setBatchUnitSquareVertexStream)(HAL *);
        void *streamOps[4];
        void (*drawPrimitive)(HAL *, unsigned, unsigned);
    };
    Methods *methods() { return *reinterpret_cast<Methods **>(this); }
    char refCount[8];
    unsigned HALState;
    char displayState[0x14];
    MatrixState *Matrices;
    ProfileViews Profiler;
    char statistics[0x2c];
    unsigned FillFlags;
    char renderQueue[0x230 - 0x68];
    bool StencilChecked, StencilAvailable, MultiBitStencil, DepthBufferAvailable;
    unsigned NextSceneRasterMode, CurrentSceneRasterMode, AppliedSceneRasterMode;
    char modeStacks[0x30];
    unsigned MaskStackTop;
    char targetStacks[0x330 - 0x274];
    void applyBlendMode(BlendMode, bool, bool);

protected:
    BlendMode getLastBlendModeOrDefault() const;
    virtual void drawCachedFilter(FilterPrimitive *);
};
template <class Manager, class Interface> class ShaderHAL : public HAL {
public:
    D3D1x::ShaderPair Shader;
    Manager SManager;
    Interface ShaderData;
    void *lastShaderBindings[3];
    VertexFormat *MappedXY16iAlphaTexture[3];
    virtual void drawCachedFilter(FilterPrimitive *);
};

template <>
// src: PC_PDB_2019 0x142153cf0
void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::drawCachedFilter(FilterPrimitive *primitive) {
    methods()->setVertexArray(this);
    methods()->applyBlendModeEnable(this, true);
    BlurFilterState lowEndBlurState(8);
    switch (primitive->Caching) {
    case CacheablePrimitive::PreTarget: {
        unsigned shaders[120];
        FilterSet *filters = primitive->pFilters;
        const Filter *filter = filters->GetFilter(Scaleform_Render_FilterSet_GetFilterCount(filters) - 1);
        unsigned passes = SManager.GetFilterPasses(filter, FillFlags, shaders);
        Ptr<RenderTarget> temporaryTextures[3];
        RenderTarget *results[2];
        Scaleform_Render_CacheablePrimitive_GetCacheResults(primitive, results, 2);
        temporaryTextures[0] = results[0];
        Size<unsigned long> size(temporaryTextures[0]->ViewRect.Width(),
                                 temporaryTextures[0]->ViewRect.Height());
        BGSTextureUseDebug::LogTextureUse(str_drawCachedFilter, size);
        temporaryTextures[1].Pick(methods()->CreateTempRenderTarget(this, size, false));
        temporaryTextures[2] = results[1];
        methods()->PushRenderTarget(this, Rect<float>(float(size.Width), float(size.Height)),
                                    temporaryTextures[1].pObject, 0, Color(0));
        Matrix mvp = Matrices->GetFullViewportMatrix(Size<int>(size.Width, size.Height));
        applyBlendMode(Blend_Normal, true, true);
        methods()->drawFilter(this, mvp, Scaleform_Render_Cxform_Identity, filter, temporaryTextures, shaders, passes - 1,
                              passes, MappedXY16iAlphaTexture[1], lowEndBlurState);
        methods()->PopRenderTarget(this, 0);
        RenderTarget *prt = temporaryTextures[1].pObject;
        primitive->SetCacheResults(CacheablePrimitive::Target, &prt, 1);
        prt->pRenderTargetData->CacheID = reinterpret_cast<uint64_t>(primitive);
        methods()->drawCachedFilter(this, primitive);
        for (unsigned i = 0; i < 3; ++i)
            if (temporaryTextures[i].pObject)
                temporaryTextures[i]->SetInUse(0);
        break;
    }
    case CacheablePrimitive::Target: {
        D3D1x::ShaderInterface &psi = ShaderData;
        unsigned flags = FillFlags | 12;
        unsigned shader = 1;
        if ((flags & 12) == 12)
            shader = 257;
        else if (flags & 8)
            shader = 17;
        shader += 2;
        if (flags & 1)
            ++shader;
        if (flags & 2)
            shader += 64;
        if (flags & 16)
            shader += 8;
        psi.SetStaticShader(static_cast<D3D1x::ShaderDesc::ShaderType>(shader), MappedXY16iAlphaTexture[1]);
        psi.BeginPrimitive();
        const D3D1x::ShaderPair &shaders = psi.CurShaders;
        RenderTarget *prt;
        Scaleform_Render_CacheablePrimitive_GetCacheResults(primitive, &prt, 1);
        Texture *texture = prt->GetTexture();
        const MatrixPoolImpl::HMatrix &area = primitive->PrimitiveArea[0];
        {
            Matrix mvp = Matrices->UserView * area.GetMatrix();
            const Rect<int> &view = prt->ViewRect;
            Matrix texgen[1];
            texgen[0].AppendTranslation(float(view.x1), float(view.y1));
            texgen[0].AppendScaling(float(view.Width()) / texture->ImgSize.Width,
                                    float(view.Height()) / texture->ImgSize.Height);
            psi.SetCxform(shaders, area.GetCxform(), 0, 0);
            Scaleform_Render_ShaderInterfaceBase_SetUniform(&psi, shaders, 12, mvp.M[0], 8, 0, 0);
            Scaleform_Render_ShaderInterfaceBase_SetUniform(&psi, shaders, 20, texgen[0].M[0], 8, 0, 0);
        }
        psi.SetTexture(shaders, 19, texture, ImageFillMode(3), 0);
        psi.Finish(1);
        methods()->applyRasterModeImpl(this, CurrentSceneRasterMode);
        if (MaskStackTop) {
            bool drawingMask = (HALState & 64) != 0;
            unsigned ref = MaskStackTop;
            if (drawingMask)
                --ref;
            if (StencilAvailable)
                methods()->applyDepthStencilMode(this, drawingMask ? 4 : 5, ref);
            else if (DepthBufferAvailable)
                methods()->applyDepthStencilMode(this, drawingMask ? 6 : 7, ref);
        }
        applyBlendMode(getLastBlendModeOrDefault(), true, true);
        methods()->setBatchUnitSquareVertexStream(this);
        methods()->drawPrimitive(this, 6, 1);
        applyBlendMode(getLastBlendModeOrDefault(), false, (HALState & 16) != 0);
        prt->SetInUse(2);
        if (!Profiler.methods->IsFilterCachingEnabled(&Profiler))
            primitive->SetCacheResults(CacheablePrimitive::Uncached, 0, 0);
        break;
    }
    }
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ShaderHAL_drawCachedFilter
