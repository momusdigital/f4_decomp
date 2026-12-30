// Functions of bsshader/ImageSpaceEffectHDR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/ImageSpaceEffectParam.h"
#include "types/BSTriShape.h"

// @f4 0x142869130  bsshader/ImageSpaceEffectHDR.cpp:178

class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    void SetBlurClearMode();
    void SetPixelConstant(int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
};

namespace BSGraphics {
enum TextureFilterMode { TEXTURE_FILTER_NEAREST, TEXTURE_FILTER_BILERP };

class RenderTargetManager {
public:
    void SetCurrentViewportForceToRenderTargetDimensions();
    void AcquireRenderTarget(int aRenderTarget);
    void ReleaseRenderTarget(int aRenderTarget);
    void ReleaseDepthStencil(int aDepthTarget);
    void SetTextureRenderTarget(unsigned int aStage, int aRenderTarget, bool aCopy);
};

// A texture as the renderer sees it.
struct Texture {
    void* pResourceView;
    char resourceState[0x34];
    unsigned char ucMinLOD;
};

// The texture bindings of one shader stage.
struct TextureStageState {
    unsigned uiAddressMode[16];
    unsigned uiFilterMode[16];
    void* pResourceViews[16];
    unsigned uiMinLOD[16];
};

// The renderer state a thread sets before it draws.
struct RendererShadowState {
    unsigned uiStateUpdateFlags[3];
    unsigned uiPSResourceModifiedBits, uiPSSamplerModifiedBits;
    unsigned uiResourceModifiedBits, uiSamplerModifiedBits;
    char pipelineState[0x220 - 0x1c];
    TextureStageState kPSTextures;
    TextureStageState kTextures;

    void SetTextureFilterMode(unsigned auiStage, unsigned auiMode)
    {
        if (kTextures.uiFilterMode[auiStage] != auiMode) {
            uiSamplerModifiedBits |= 1 << auiStage;
            kTextures.uiFilterMode[auiStage] = auiMode;
        }
    }
    void SetTexture(unsigned auiStage, const Texture* apTexture, void* apView)
    {
        if (kTextures.pResourceViews[auiStage] != apView) {
            uiResourceModifiedBits |= 1 << auiStage;
            kTextures.pResourceViews[auiStage] = apView;
            if (apTexture && kTextures.uiMinLOD[auiStage] != apTexture->ucMinLOD) {
                kTextures.uiMinLOD[auiStage] = apTexture->ucMinLOD;
                uiSamplerModifiedBits |= 1 << auiStage;
            }
        }
    }
};

struct Context {
    char threadState[0x1b70];
    RendererShadowState kShadowState;
};
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
// The acquisition query receives the manager first and the target number second.
extern bool BSGraphics_RenderTargetManager_QIsAcquiredRenderTarget(const BSGraphics::RenderTargetManager* self, int aDepthStencilTarget);
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;

inline BSGraphics::RendererShadowState& GetRendererShadowState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->kShadowState : BSGraphics_pDefaultContext->kShadowState;
}

// A render target, depth buffer or texture bound to an image-space pass.
class NiTexture;
class ImageSpaceTexture {
public:
    bool bForceAniso;
    NiTexture* pTexture;
    int iRenderTarget, iDepthBuffer, iStencilBuffer;
    unsigned iFilterMode, iClampMode;
    bool bAcquiredTarget;

    ImageSpaceTexture() : bForceAniso(false), pTexture(0), iRenderTarget(-1), iDepthBuffer(-1), iStencilBuffer(-1), iFilterMode(0), iClampMode(0), bAcquiredTarget(false) {}
    ~ImageSpaceTexture();
    ImageSpaceTexture& operator=(ImageSpaceTexture& aTex);
    void ClearTexture();
    void AcquireTarget();
    void GetDimensions(int& auiWidth_out, int& auiHeight_out) const;
    void ReleaseTarget()
    {
        if (bAcquiredTarget) {
            if (iRenderTarget >= 0)
                BSGraphics_gRenderTargetManager.ReleaseRenderTarget(iRenderTarget);
            else if (iDepthBuffer >= 0)
                BSGraphics_gRenderTargetManager.ReleaseDepthStencil(iDepthBuffer);
            else if (iStencilBuffer >= 0)
                BSGraphics_gRenderTargetManager.ReleaseDepthStencil(iStencilBuffer);
        }
        bAcquiredTarget = false;
    }
};

extern void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture* self, int aiRenderTarget);
extern int ImageSpaceTexture_GetRenderTarget(const ImageSpaceTexture* self);

// Gamebryo's pointer array.
template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
    virtual void Dispatch();
    virtual void Setup();
    virtual void Shutdown();
    virtual void BorrowTextures();
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam();
    virtual void IsActive();
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);

    void SetTexture(int aiIndex, ImageSpaceTexture* apTex, BSGraphics::TextureFilterMode aiFilterMode);

    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
    char effectState[0x50];
    bool bUseDynamicResolution;
};

class ImageSpaceEffectHDR : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// The image-space manager.
struct ImageSpaceManager {
    char managerState[0x10];
    NiTPrimitiveArray<ImageSpaceEffect*> kEffects;
    BSTriShape* pScreenTriShape;
    char screenState[0x58];
    float fBloomScale0;
    float fBloomScale1;
    char imageSettings[0x48];
    float fBlurRadius;
};

struct NiSourceTexture {
    char sourceState[0x38];
    BSGraphics::Texture* pRendererTexture;
};

extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern bool ImageSpaceEffectHDR_bClearAdaptedLight;
extern ImageSpaceTexture ImageSpaceEffectHDR_spAdaptedLight;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern int s_ipingpong_ImageSpaceEffectHDR;
extern bool ImageSpaceEffectBlur_bForceBlurInComputeShaders;
extern float ImageSpaceEffectBlur_fBlurRadius;
extern float ImageSpaceEffectBlur_fBrightPassThresh, ImageSpaceEffectBlur_fBrightPassOffset;
extern bool ImageSpaceEffectHDR_UsePipboyScreenMask;
extern NiSourceTexture* BSGraphics_gState_pDefaultTextureBlack_m_pObject;

struct BlurRange {
    enum {
        FirstPixel = 0x25, LastPixel = 0x2b,
        FirstCompute = 0x36, LastCompute = 0x3c
    };
    int pixel, compute;
};

inline int GetFirstBlurEffect()
{
    return ImageSpaceEffectBlur_bForceBlurInComputeShaders ? BlurRange::FirstCompute : BlurRange::FirstPixel;
}

inline bool IsBlurEffect(int aiEffect)
{
    int index = aiEffect - BlurRange::FirstCompute;
    if (!ImageSpaceEffectBlur_bForceBlurInComputeShaders) {
        index = aiEffect - BlurRange::FirstPixel;
    } else {
        return index >= 0 && index <= BlurRange::LastCompute - BlurRange::FirstCompute;
    }
    bool bBlur = false;
    if (index >= 0 && index <= BlurRange::LastPixel - BlurRange::FirstPixel)
        bBlur = true;
    return bBlur;
}

// src: PC_PDB_2019 0x142869130
void ImageSpaceEffectHDR::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    ImageSpaceTexture psrc;
    ImageSpaceTexture pdst;
    ImageSpaceTexture pblursrc;
    ImageSpaceTexture blurswap;
    ImageSpaceTexture bloom;

    if (bParamsChanged)
        bParamsChanged = UpdateParams(apParam);
    if (ImageSpaceEffectHDR_bClearAdaptedLight) {
        if (ImageSpaceEffectHDR_spAdaptedLight.iRenderTarget >= 0)
            ImageSpaceEffectHDR_spAdaptedLight.ClearTexture();
        ImageSpaceEffectHDR_bClearAdaptedLight = false;
    }
    ImageSpaceTexture_SetTextureRenderTarget(&bloom, 0x45);
    bloom.AcquireTarget();
    ImageSpaceTexture_SetTextureRenderTarget(&pdst, 0x46);
    ImageSpaceTexture_SetTextureRenderTarget(&psrc, ImageSpaceTexture_GetRenderTarget(pTextures.GetAt(1)));
    BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();

    int iwidth, iheight;
    psrc.GetDimensions(iwidth, iheight);
    float fwidth = static_cast<float>(iwidth);
    float fheight = static_cast<float>(iheight);
    pdst.GetDimensions(iwidth, iheight);

    BSTriShape* pgeometry = ImageSpaceManager_pInstance->pScreenTriShape;
    ImageSpaceEffect* peffect = pEffectList.GetAt(4);
    ImageSpaceShaderParam* pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(4));
    pparam->SetBlurClearMode();
    peffect->SetTexture(0, &pdst, BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(1, &psrc, BSGraphics::TEXTURE_FILTER_BILERP);
    pparam->SetPixelConstant(1, 1.0f / fwidth, 1.0f / fheight, 0.0f, 0.0f);
    pparam->SetPixelConstant(0, BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, 2.0f / (static_cast<float>(iwidth) * BSGraphics_gRenderTargetManager_fDynamicWidthRatio),
                             2.0f / (static_cast<float>(iheight) * BSGraphics_gRenderTargetManager_fDynamicHeightRatio));
    peffect->Render(pgeometry, pparam);
    pblursrc = psrc = pdst;

    int itarget = 0x47;
    bool bfirst = true;
    while (iwidth > 1 || iheight > 1) {
        int iquarter = iwidth / 4;
        if (iwidth % 4)
            iquarter++;
        iwidth = iquarter;
        if (iwidth < 1)
            iwidth = 1;
        iquarter = iheight / 4;
        if (iheight % 4)
            iquarter++;
        iheight = iquarter;
        if (iheight < 1)
            iheight = 1;
        if (iheight == 1 && iwidth == 1) {
            s_ipingpong_ImageSpaceEffectHDR = 1 - s_ipingpong_ImageSpaceEffectHDR;
            itarget += s_ipingpong_ImageSpaceEffectHDR;
        }
        ImageSpaceTexture_SetTextureRenderTarget(&pdst, itarget);
        BSGraphics_gRenderTargetManager.AcquireRenderTarget(itarget);
        BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
        itarget++;
        if (ImageSpaceEffectHDR_spAdaptedLight.iRenderTarget < 0 || iheight > 1 || iwidth > 1) {
            if (bfirst) {
                peffect = pEffectList.GetAt(5);
                pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(5));
                pparam->SetBlurClearMode();
                peffect->SetTexture(1, &psrc, BSGraphics::TEXTURE_FILTER_BILERP);
            } else {
                peffect = pEffectList.GetAt(6);
                pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(6));
                pparam->SetBlurClearMode();
                peffect->SetTexture(1, &psrc, BSGraphics::TEXTURE_FILTER_NEAREST);
            }
            int iw, ih;
            psrc.GetDimensions(iw, ih);
            float fw = static_cast<float>(iw);
            float fh = static_cast<float>(ih);
            peffect->SetTexture(0, &pdst, BSGraphics::TEXTURE_FILTER_NEAREST);
            BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
            pparam->SetPixelConstant(1, 1.0f / fw, 1.0f / fh, 0.0f, 0.0f);
            pparam->SetPixelConstant(0, 1.0f, 1.0f, 1.0f, 1.0f);
            peffect->Render(pgeometry, pparam);
            psrc = pdst;
        }
        bfirst = false;
    }

    if (ImageSpaceEffectHDR_spAdaptedLight.iRenderTarget < 0) {
        ImageSpaceEffectHDR_spAdaptedLight = psrc;
    } else {
        int iw, ih;
        psrc.GetDimensions(iw, ih);
        float fw = static_cast<float>(iw);
        float fh = static_cast<float>(ih);
        peffect = pEffectList.GetAt(8);
        pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(8));
        pparam->SetBlurClearMode();
        peffect->SetTexture(0, &pdst, BSGraphics::TEXTURE_FILTER_NEAREST);
        peffect->SetTexture(1, &psrc, BSGraphics::TEXTURE_FILTER_BILERP);
        peffect->SetTexture(2, &ImageSpaceEffectHDR_spAdaptedLight, BSGraphics::TEXTURE_FILTER_NEAREST);
        BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
        pparam->SetPixelConstant(2, 1.0f / fw, 1.0f / fh, 0.0f, 0.0f);
        peffect->Render(pgeometry, pparam);
        ImageSpaceEffectHDR_spAdaptedLight = pdst;
    }

    ImageSpaceTexture_SetTextureRenderTarget(&blurswap, 0x44);
    BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
    ImageSpaceManager* pmanager = ImageSpaceManager_pInstance;
    ImageSpaceEffectBlur_fBrightPassThresh = pmanager->fBloomScale0;
    ImageSpaceEffectBlur_fBrightPassOffset = pmanager->fBloomScale1;
    const BlurRange blur = {
        BlurRange::LastPixel - BlurRange::FirstPixel,
        BlurRange::LastCompute - BlurRange::FirstCompute
    };
    int itype = ImageSpaceEffectBlur_bForceBlurInComputeShaders ? blur.compute : blur.pixel;
    ImageSpaceEffectBlur_fBlurRadius = static_cast<float>(itype + 1);
    int ieffect = GetFirstBlurEffect() + itype;
    peffect = pmanager->kEffects.GetAt(ieffect);
    peffect->SetTexture(0, &bloom, BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(1, &pblursrc, BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(2, &blurswap, BSGraphics::TEXTURE_FILTER_NEAREST);
    if (IsBlurEffect(ieffect))
        peffect->SetTexture(3, &ImageSpaceEffectHDR_spAdaptedLight, BSGraphics::TEXTURE_FILTER_NEAREST);
    for (unsigned int i = 0; i < peffect->pEffectList.GetSize(); i++)
        peffect->pEffectList.GetAt(i)->bUseDynamicResolution = false;
    BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
    peffect->Render(pgeometry, pparam);
    for (unsigned int i = 0; i < peffect->pEffectList.GetSize(); i++)
        peffect->pEffectList.GetAt(i)->bUseDynamicResolution = true;

    if (ImageSpaceManager_pInstance->fBlurRadius > 0.0f) {
        peffect = pEffectList.GetAt(3);
        pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(3));
    } else {
        peffect = pEffectList.GetAt(2);
        pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(2));
    }
    peffect->SetTexture(0, pTextures.GetAt(0), BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(1, &bloom, BSGraphics::TEXTURE_FILTER_BILERP);
    peffect->SetTexture(2, pTextures.GetAt(1), BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(3, &ImageSpaceEffectHDR_spAdaptedLight, BSGraphics::TEXTURE_FILTER_NEAREST);
    GetRendererShadowState().SetTextureFilterMode(3, 0);
    if (ImageSpaceEffectHDR_UsePipboyScreenMask) {
        BSGraphics_gRenderTargetManager.SetTextureRenderTarget(3, 0x1e, false);
    } else {
        const BSGraphics::Texture* ptexture = BSGraphics_gState_pDefaultTextureBlack_m_pObject->pRendererTexture;
        GetRendererShadowState().SetTexture(3, ptexture, ptexture ? ptexture->pResourceView : 0);
    }
    peffect->bUseDynamicResolution = true;
    peffect->Render(apGeometry, pparam);

    bloom.ReleaseTarget();
    for (int i = 0x47; i < itarget; i++) {
        if (BSGraphics_RenderTargetManager_QIsAcquiredRenderTarget(&BSGraphics_gRenderTargetManager, i))
            BSGraphics_gRenderTargetManager.ReleaseRenderTarget(i);
    }
}
