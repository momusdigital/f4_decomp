// Functions of bsshader/ImageSpaceEffectVLS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiTPrimitiveArray.h"
#include "shared/RenderTargetManager.h"
#include "shared/ImageSpaceEffectParam.h"
#include "shared/BSShader.h"
#include "types/BSTriShape.h"
#include "types/ImageSpaceManager.h"
#include "NiPoint4.h"
#include "enums/BSGraphics.h"

// @f4 0x1428d7df0  bsshader/ImageSpaceEffectVLS.cpp:275
namespace ns_ImageSpaceEffectVLSLight_Render {
class ImageSpaceEffectParam;
struct EffectDesc;
class ImageSpaceTexture;
void ImageSpaceTexture_dtor(ImageSpaceTexture*);
class NiTexture;
class ImageSpaceTexture {
public:
    bool forceAniso;
    NiTexture* texture;
    int32_t renderTarget, depthBuffer, stencilBuffer;
    uint32_t filterMode, clampMode;
    bool acquiredTarget;
    ImageSpaceTexture() : forceAniso(false), texture(0), renderTarget(-1), depthBuffer(-1),
        stencilBuffer(-1), filterMode(0), clampMode(0), acquiredTarget(false) {}
    ~ImageSpaceTexture() { ImageSpaceTexture_dtor(this); }
};

// src: CommonLibF4 ImageSpaceEffect interface and array layout.
template<class T>
struct EffectArray {
    void* vtable;
    T* data;
    uint16_t capacity, end, size, growBy;
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    virtual void Dispatch(ImageSpaceEffectParam*, bool, uint32_t, EffectDesc*);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
    virtual void Shutdown();
    virtual void BorrowTextures(ImageSpaceEffectParam*);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam(uint32_t);
    virtual bool IsActive();
    virtual bool UpdateParams(ImageSpaceEffectParam*);

    bool isActive, paramsChanged;
    EffectArray<ImageSpaceEffect*> effectList;
    EffectArray<ImageSpaceEffectParam*> effectParamList;
    EffectArray<ImageSpaceTexture*> textures;
    EffectArray<ImageSpaceTexture*> vsTextures;
    EffectArray<void*> effectInputs;
    EffectArray<int32_t*> effectOutput;
    bool isComputeShader;
    uint32_t nbOutput;
    bool useDynamicResolution;
};

struct NiColorA {
    float r, g, b, a;
    void Set(float value)
    {
        r = value;
        g = value;
        b = value;
        a = value;
    }
};
class ImageSpaceEffectParam { public: virtual ~ImageSpaceEffectParam(); };
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    uint32_t iFiltermode;
    bool clearTarget;
    NiColorA clearColor;
};
class ImageSpaceEffectVLSLight : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* geometry, ImageSpaceEffectParam* param);
    uint8_t unknownB0[0x10];
    NiPoint4 lightConstants[16];
    NiPoint4 compositeConstants;
};

struct RenderState {
    uint32_t dirty;
    uint8_t unknown04[0xc4];
    uint32_t blendMode;
};
struct RenderContext {
    uint8_t unknown00[0x1b70];
    RenderState shadowState;
};
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;
extern bool ImageSpaceEffectVLSLight_bNewFrame;
void ImageSpaceShaderParam_SetPixelConstant(ImageSpaceShaderParam*, int index, const NiPoint4&);
void ImageSpaceTexture_SetTextureDepthBuffer(ImageSpaceTexture*, int depthBuffer);
int BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(RenderTargetManager*);
void ImageSpaceEffect_SetTexture(ImageSpaceEffect*, int slot, ImageSpaceTexture*, int filter);

static inline void SetBlendMode(uint32_t mode)
{
    RenderState* state = BSGraphics_pCurContext ? &BSGraphics_pCurContext->shadowState : &BSGraphics_pDefaultContext->shadowState;
    if (state->blendMode != mode) {
        state->dirty |= 16;
        state->blendMode = mode;
    }
}

// src: ImageSpaceEffectVLSLight Render slot and CommonLibF4 ImageSpaceEffect layout.
// Render the light accumulation pass, then composite it with blending enabled.
void ImageSpaceEffectVLSLight::Render(BSTriShape* apGeometry, ImageSpaceEffectParam*)
{
    ImageSpaceTexture psrc, pdst, pdst2, depthtex;
    ImageSpaceShaderParam* constants = static_cast<ImageSpaceShaderParam*>(effectParamList.data[7]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 0, lightConstants[0]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 1, lightConstants[1]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 2, lightConstants[2]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 3, lightConstants[3]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 4, lightConstants[4]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 5, lightConstants[5]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 6, lightConstants[6]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 7, lightConstants[7]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 8, lightConstants[8]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 9, lightConstants[9]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 10, lightConstants[10]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 11, lightConstants[11]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 12, lightConstants[12]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 13, lightConstants[13]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 14, lightConstants[14]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 15, lightConstants[15]);
    constants->clearColor.Set(0);
    constants->clearTarget = true;
    ImageSpaceTexture_SetTextureDepthBuffer(&depthtex, 1);
    ImageSpaceTexture_SetTextureDepthBuffer(&psrc, BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(&BSGraphics_gRenderTargetManager));
    ImageSpaceEffect* pass = effectList.data[7];
    ImageSpaceEffect_SetTexture(pass, 0, &pdst, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture(pass, 2, &psrc, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture(pass, 3, &depthtex, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    pass->Render(apGeometry, constants);
    SetBlendMode(2);
    constants = static_cast<ImageSpaceShaderParam*>(effectParamList.data[8]);
    ImageSpaceShaderParam_SetPixelConstant(constants, 2, compositeConstants);
    constants->clearTarget = ImageSpaceEffectVLSLight_bNewFrame;
    ImageSpaceEffectVLSLight_bNewFrame = false;
    pass = effectList.data[8];
    ImageSpaceEffect_SetTexture(pass, 0, &pdst, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture(pass, 1, &psrc, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture(pass, 3, &depthtex, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    pass->Render(apGeometry, effectParamList.data[8]);
    SetBlendMode(0);
}

}   // namespace ns_ImageSpaceEffectVLSLight_Render

// @f4 0x1428d8960  bsshader/ImageSpaceEffectVLS.cpp:419
namespace ns_ImageSpaceEffectVLS_Setup {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class name)
class NiTexture;
class ImageSpaceTexture {
public:
    ImageSpaceTexture()
        : bIsRenderTarget(false), pTexture(nullptr), iRenderTarget(-1), iDepthTarget(-1), iStencilTarget(-1), iFilterMode(0),
          iClampMode(0), bCopied(false)
    {
    }
    static void* operator new(size_t size);

    bool bIsRenderTarget;
    NiTexture* pTexture;
    int iRenderTarget;
    int iDepthTarget;
    int iStencilTarget;
    int iFilterMode;
    int iClampMode;
    bool bCopied;
};

// ImageSpaceTexture::SetClampMode and another texture setter (bound in the shared symbol map)
void ImageSpaceTexture_SetClampMode(ImageSpaceTexture* texture, int aiMode);
void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture* texture, int aiMode);

namespace BSGraphics {
    enum TextureFilterMode {
    };
}

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam {
public:
    ImageSpaceShaderParam();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    void ResizeConstantGroup(int aiGroup, int aiCount);

    uint8_t unk00[0x90];
};


// src: PC_PDB_2019 (class name)
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();

    void SetEffectCount(unsigned int auiCount);
    void SetEffect(int aiIndex, ImageSpaceEffect* apEffect, ImageSpaceEffectParam* apParam, int aiTarget);
    void SetEffectInputs(int aiIndex, int aiInputs, BSGraphics::TextureFilterMode aeFilter);
    void SetTexture(int aiIndex, ImageSpaceTexture* apTexture, BSGraphics::TextureFilterMode aeFilter);

    uint8_t unk08[0x28 - 0x08];
    NiTPrimitiveArray<ImageSpaceShaderParam*> kEffectParams;
    uint8_t unk40[0x48 - 0x40];
    ImageSpaceTexture** pTextures;   // NiTArray data
};

// NiTArray<ImageSpaceTexture*>::SetSize (bound in the shared symbol map)
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void* textures, unsigned int auiSize);


// src: PC_PDB_2019 (class name): a BSShader that is also an ImageSpaceEffect (base at +0x118).
class ImageSpaceShader : public BSShader, public ImageSpaceEffect {
public:
    uint8_t unk158[0x1f0 - 0x118 - sizeof(ImageSpaceEffect)];
    int iConstantGroups;
    uint8_t unk1F4[0x208 - 0x1f4];
    int iConstantCount;
};

// src: PC_PDB_2019 (class name)
class ImageSpaceManager {
public:
    ImageSpaceEffect* GetEffect(int aiIndex) const { return pEffectList.GetAt(aiIndex); }

    uint8_t unk00[0x10];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
};

extern int iRadialBlurLevel_uValue_str;   // index of the first optional image-space shader

inline void* ImageSpaceTexture::operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectVLS : public ImageSpaceEffect {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x1428d8960
void ImageSpaceEffectVLS::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam)
{
    SetEffectCount(1);
    SetTexture(1, new ImageSpaceTexture(), static_cast<BSGraphics::TextureFilterMode>(0));
    ImageSpaceTexture* texture = pTextures[1];
    ImageSpaceTexture_SetClampMode(texture, ::BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    ImageSpaceTexture_SetFilterMode(texture, ::BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    ImageSpaceShaderParam* param = new ImageSpaceShaderParam();
    ImageSpaceShader* shader = static_cast<ImageSpaceShader*>(apManager->GetEffect(169));
    param->ResizeConstantGroup(shader->iConstantGroups - 1, shader->iConstantCount);
    SetEffect(0, shader, reinterpret_cast<ImageSpaceEffectParam*>(param), 0);
    kEffectParams.SetAt(0, param);
    SetEffectInputs(0, 1, static_cast<BSGraphics::TextureFilterMode>(1));
}
}   // namespace ns_ImageSpaceEffectVLS_Setup

// @f4 0x1428d8b20  bsshader/ImageSpaceEffectVLS.cpp:445
namespace ns_ImageSpaceEffectVLS_Render {

namespace BSGraphics {
    enum TextureFilterMode {
        TEXTURE_FILTER_MODE_NEAREST = 0
    };

    // The renderer's cached pipeline state.  Reasoned layout.
    struct RendererShadowState {
        uint32_t uiStateUpdateFlags;
        uint8_t unk004[0xc8 - 0x04];
        uint32_t uiDepthStencilDepthMode;
    };

    // The per-thread render context.  Reasoned layout.
    struct RenderContext {
        uint8_t unk0000[0x1b70];
        RendererShadowState kShadowState;
    };
}

extern __declspec(thread) BSGraphics::RenderContext* BSGraphics_pCurContext;   // this thread's render context
extern BSGraphics::RenderContext* BSGraphics_pDefaultContext;                      // the default render context

namespace BSGraphics {
    inline RendererShadowState& GetShadowState()
    {
        RenderContext* context = BSGraphics_pCurContext;
        if (context) {
            return context->kShadowState;
        }
        return BSGraphics_pDefaultContext->kShadowState;
    }

    inline void SetDepthStencilDepthMode(uint32_t auiMode)
    {
        RendererShadowState& state = GetShadowState();
        if (state.uiDepthStencilDepthMode != auiMode) {
            state.uiStateUpdateFlags |= 0x10;
            state.uiDepthStencilDepthMode = auiMode;
        }
    }
}

// src: PC_PDB_2019 (class name)
class NiTexture;
class ImageSpaceTexture {
public:
    ImageSpaceTexture()
        : bIsRenderTarget(false), pTexture(nullptr), iRenderTarget(-1), iDepthTarget(-1), iStencilTarget(-1), iFilterMode(0),
          iClampMode(0), bCopied(false)
    {
    }
    ~ImageSpaceTexture();

    void SetTextureDepthBuffer(int aiTarget);

    bool bIsRenderTarget;
    NiTexture* pTexture;
    int iRenderTarget;
    int iDepthTarget;
    int iStencilTarget;
    int iFilterMode;
    int iClampMode;
    bool bCopied;
};

// An ImageSpaceTexture target setter (bound in the shared symbol map)
void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture* texture, int aiTarget);

class BSTriShape;


// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
};

// src: PC_PDB_2019 (class name)
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);

    void SetTexture(int aiIndex, ImageSpaceTexture* apTexture, BSGraphics::TextureFilterMode aeFilter);

    uint8_t unk08[0x10 - 0x08];
    NiTPrimitiveArray<ImageSpaceEffect*> kEffects;
    NiTPrimitiveArray<ImageSpaceShaderParam*> kEffectParams;
    uint8_t unk40[0xb0 - 0x40];
};

// src: PC_PDB_2019 (class layout)
class ImageSpaceEffectVLS : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x1428d8b20
void ImageSpaceEffectVLS::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    BSGraphics::SetDepthStencilDepthMode(5);

    ImageSpaceEffect* shader = kEffects.m_pBase[0];
    ImageSpaceTexture psrc;
    ImageSpaceTexture pdst;
    ImageSpaceTexture depthtex;
    depthtex.SetTextureDepthBuffer(1);
    ImageSpaceTexture_SetTextureRenderTarget(&pdst, 1);
    shader->SetTexture(0, &pdst, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    shader->SetTexture(1, &psrc, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    shader->SetTexture(2, &depthtex, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    shader->Render(apGeometry, kEffectParams.m_pBase[0]);

    BSGraphics::SetDepthStencilDepthMode(0);
}
}   // namespace ns_ImageSpaceEffectVLS_Render
