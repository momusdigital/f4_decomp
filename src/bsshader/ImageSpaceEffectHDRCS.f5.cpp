// Functions of bsshader/ImageSpaceEffectHDRCS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/ImageSpaceEffectParam.h"
#include "types/BSTriShape.h"

// @f4 0x1428d3e70  bsshader/ImageSpaceEffectHDRCS.cpp:117

class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    void SetBlurClearMode();
    void SetPixelConstant(int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
    char unk00[0x80];
    int iDispatchX;   // 0x80: compute thread-group counts; names are guesses
    int iDispatchY;   // 0x84
};

namespace BSGraphics {
enum TextureFilterMode { TEXTURE_FILTER_NEAREST, TEXTURE_FILTER_BILERP };

class RenderTargetManager {
public:
    void SetCurrentViewportForceToRenderTargetDimensions();
    void SetCurrentViewportDefault();
    void AcquireRenderTarget(int aRenderTarget);
    void ReleaseRenderTarget(int aRenderTarget);
    void ReleaseDepthStencil(int aDepthTarget);
    void SetTextureRenderTarget(unsigned int aStage, int aRenderTarget, bool aCopy);
};

// A texture as the renderer sees it.
struct Texture {
    void* pResourceView;
    char unk08[0x34];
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
    char unk1c[0x220 - 0x1c];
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
    char unk0000[0x1b70];
    RendererShadowState kShadowState;
};
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern bool BSGraphics_RenderTargetManager_QIsAcquiredRenderTarget(BSGraphics::RenderTargetManager* self, int aDepthStencilTarget);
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
    virtual void Dispatch(ImageSpaceEffectParam* apParam, bool abA, unsigned int auiB, void* apC);   // slot 2: name and parameter types are guesses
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
    char unk58[0x48];
    bool bIsComputeShader;        // 0xa0: name is a guess
    char unka1[7];
    bool bUseDynamicResolution;   // 0xa8
};

class ImageSpaceEffectHDRCS : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// The image-space manager.
struct ImageSpaceManager {
    char unk00[0x10];
    NiTPrimitiveArray<ImageSpaceEffect*> kEffects;
    BSTriShape* pScreenTriShape;
    char unk30[0x58];
    float fBloomScale0;
    float fBloomScale1;
    char unk90[0x48];
    float fBlurRadius;
};

struct NiSourceTexture {
    char unk00[0x38];
    BSGraphics::Texture* pRendererTexture;
};

extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern bool ImageSpaceEffectHDRCS_bClearAdaptedLight;
extern ImageSpaceTexture ImageSpaceEffectHDRCS_spAdaptedLight;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern int s_ipingpong_ImageSpaceEffectHDRCS;
extern float ImageSpaceEffectBlurCS_fBlurRadius;
extern float ImageSpaceEffectBlurCS_fBrightPassThresh, ImageSpaceEffectBlurCS_fBrightPassOffset;
extern bool ImageSpaceEffectHDRCS_UsePipboyScreenMask;
extern NiSourceTexture* BSGraphics_gState_pDefaultTextureBlack_m_pObject;

// The PDB names the five textures and iwidth, iheight, iBlurWidth, iBlurHeight, iw, ih. Every other local here
// (itarget, bfirst, idownsample, the float sizes, the rounded-size temporaries, the effect and parameter pointers)
// is register or stack state the listing shows without a PDB name; those names are mine.
// src: PC_PDB_2019 0x1428d3e70
void ImageSpaceEffectHDRCS::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    ImageSpaceTexture psrc;
    ImageSpaceTexture pdst;
    ImageSpaceTexture pblursrc;
    ImageSpaceTexture blurswap;
    ImageSpaceTexture bloom;

    if (bParamsChanged)
        bParamsChanged = UpdateParams(apParam);
    if (ImageSpaceEffectHDRCS_bClearAdaptedLight) {
        if (ImageSpaceEffectHDRCS_spAdaptedLight.iRenderTarget >= 0)
            ImageSpaceEffectHDRCS_spAdaptedLight.ClearTexture();
        ImageSpaceEffectHDRCS_bClearAdaptedLight = false;
    }
    ImageSpaceTexture_SetTextureRenderTarget(&bloom, 0x45);
    bloom.AcquireTarget();
    int itarget = 0x46;
    ImageSpaceTexture_SetTextureRenderTarget(&pdst, itarget);
    ImageSpaceTexture_SetTextureRenderTarget(&psrc, ImageSpaceTexture_GetRenderTarget(pTextures.GetAt(1)));
    BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
    BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();

    int iwidth, iheight;
    psrc.GetDimensions(iwidth, iheight);
    int iBlurWidth = iwidth / 2;
    int iBlurHeight = iheight / 2;
    float fwidth = static_cast<float>(iwidth);
    float fheight = static_cast<float>(iheight);
    pdst.GetDimensions(iwidth, iheight);

    BSTriShape* pgeometry = ImageSpaceManager_pInstance->pScreenTriShape;
    ImageSpaceEffect* peffect = pEffectList.GetAt(4);
    ImageSpaceShaderParam* pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(4));
    pparam->SetBlurClearMode();
    peffect->SetTexture(0, &pdst, BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(1, &psrc, BSGraphics::TEXTURE_FILTER_BILERP);
    if (!peffect->bIsComputeShader) {
        pparam->SetPixelConstant(1, 1.0f / fwidth, 1.0f / fheight, 0.0f, 0.0f);
        pparam->SetPixelConstant(0, BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, 1.0f / BSGraphics_gRenderTargetManager_fDynamicWidthRatio, 1.0f / BSGraphics_gRenderTargetManager_fDynamicHeightRatio);
        peffect->Render(pgeometry, pparam);
    } else {
        pparam->SetPixelConstant(2, 1.0f / fwidth, 1.0f / fheight, 0.0f, 0.0f);
        pparam->SetPixelConstant(1, BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, 1.0f / BSGraphics_gRenderTargetManager_fDynamicWidthRatio, 1.0f / BSGraphics_gRenderTargetManager_fDynamicHeightRatio);
        pparam->SetPixelConstant(0, static_cast<float>(iBlurWidth), static_cast<float>(iBlurHeight), 1.0f / static_cast<float>(iBlurWidth),
                                 1.0f / static_cast<float>(iBlurHeight));
        pparam->iDispatchX = (iBlurWidth - 1) / 2 + 1;
        pparam->iDispatchY = (iBlurHeight - 1) / 2 + 1;
        peffect->Dispatch(pparam, false, 0, 0);
    }
    pblursrc = psrc = pdst;

    bool bfirst = true;
    while (iwidth > 1 || iheight > 1) {
        iBlurWidth = (iwidth % 2 == 0) ? iwidth / 2 : iwidth / 2 + 1;
        iBlurHeight = (iheight % 2 == 0) ? iheight / 2 : iheight / 2 + 1;
        int idownsample;
        if (iwidth / 64 > 1 && iheight / 64 > 1) {
            idownsample = 3;
            // The rounded-up sizes go through their own locals (here and in the quarter step): written straight
            // into iwidth and iheight the code is the same but the target counter and the effect pointer swap
            // rsi and rdi.
            int ipw = (iwidth % 64) ? iwidth / 64 + 1 : iwidth / 64;
            iwidth = ipw;
            int iph = (iheight % 64) ? iheight / 64 + 1 : iheight / 64;
            iheight = iph;
            itarget += 3;
        } else {
            idownsample = 1;
            int iqw = (iwidth % 4) ? iwidth / 4 + 1 : iwidth / 4;
            if (iqw < 1)
                iqw = 1;
            iwidth = iqw;
            int iqh = (iheight % 4) ? iheight / 4 + 1 : iheight / 4;
            if (iqh < 1)
                iqh = 1;
            iheight = iqh;
            itarget++;
        }
        if (iheight == 1 && iwidth == 1) {
            s_ipingpong_ImageSpaceEffectHDRCS = 1 - s_ipingpong_ImageSpaceEffectHDRCS;
            itarget += s_ipingpong_ImageSpaceEffectHDRCS;
        }
        ImageSpaceTexture_SetTextureRenderTarget(&pdst, itarget);
        BSGraphics_gRenderTargetManager.AcquireRenderTarget(itarget);
        BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
        if (ImageSpaceEffectHDRCS_spAdaptedLight.iRenderTarget < 0 || iheight > 1 || iwidth > 1) {
            if (bfirst) {
                peffect = pEffectList.GetAt(5);
                pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(5));
                pparam->SetPixelConstant(0, static_cast<float>(iBlurWidth), static_cast<float>(iBlurHeight), 1.0f / static_cast<float>(iBlurWidth),
                                         1.0f / static_cast<float>(iBlurHeight));
                pparam->SetBlurClearMode();
                peffect->SetTexture(1, &psrc, BSGraphics::TEXTURE_FILTER_BILERP);
            } else {
                peffect = pEffectList.GetAt(6);
                pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(6));
                pparam->SetPixelConstant(0, static_cast<float>(iBlurWidth), static_cast<float>(iBlurHeight), 1.0f / static_cast<float>(iBlurWidth),
                                         1.0f / static_cast<float>(iBlurHeight));
                pparam->SetBlurClearMode();
                peffect->SetTexture(1, &psrc, BSGraphics::TEXTURE_FILTER_NEAREST);
            }
            int iw, ih;
            psrc.GetDimensions(iw, ih);
            float fw = static_cast<float>(iw);
            float fh = static_cast<float>(ih);
            peffect->SetTexture(0, &pdst, BSGraphics::TEXTURE_FILTER_NEAREST);
            BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
            pparam->SetPixelConstant(2, 1.0f / fw, 1.0f / fh, 0.0f, 0.0f);
            pparam->SetPixelConstant(1, 1.0f, 1.0f, 1.0f, 1.0f);
            if (idownsample == 3) {
                pparam->iDispatchX = (iBlurWidth - 1) / 32 + 1;
                pparam->iDispatchY = (iBlurHeight - 1) / 32 + 1;
            } else {
                pparam->iDispatchX = (iBlurWidth - 1) / 2 + 1;
                pparam->iDispatchY = (iBlurHeight - 1) / 2 + 1;
            }
            peffect->Dispatch(pparam, false, 0, 0);
            psrc = pdst;
        }
        bfirst = false;
    }

    if (ImageSpaceEffectHDRCS_spAdaptedLight.iRenderTarget < 0) {
        ImageSpaceEffectHDRCS_spAdaptedLight = psrc;
    } else {
        int iw, ih;
        psrc.GetDimensions(iw, ih);
        float fw = static_cast<float>(iw);
        float fh = static_cast<float>(ih);
        iBlurWidth = (iw % 2 == 0) ? iw / 2 : iw / 2 + 1;
        iBlurHeight = (ih % 2 == 0) ? ih / 2 : ih / 2 + 1;
        peffect = pEffectList.GetAt(8);
        pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(8));
        pparam->SetBlurClearMode();
        peffect->SetTexture(0, &pdst, BSGraphics::TEXTURE_FILTER_NEAREST);
        peffect->SetTexture(1, &psrc, BSGraphics::TEXTURE_FILTER_BILERP);
        peffect->SetTexture(2, &ImageSpaceEffectHDRCS_spAdaptedLight, BSGraphics::TEXTURE_FILTER_NEAREST);
        BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
        pparam->SetPixelConstant(2, fw, fh, 1.0f / fw, 1.0f / fh);
        if (!peffect->bIsComputeShader) {
            peffect->Render(pgeometry, pparam);
        } else {
            pparam->iDispatchX = (iBlurWidth - 1) / 2 + 1;
            pparam->iDispatchY = (iBlurHeight - 1) / 2 + 1;
            peffect->Dispatch(pparam, false, 0, 0);
        }
        ImageSpaceEffectHDRCS_spAdaptedLight = pdst;
    }

    ImageSpaceTexture_SetTextureRenderTarget(&blurswap, 0x44);
    BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
    ImageSpaceManager* pmanager = ImageSpaceManager_pInstance;
    ImageSpaceEffectBlurCS_fBrightPassThresh = pmanager->fBloomScale0;
    ImageSpaceEffectBlurCS_fBrightPassOffset = pmanager->fBloomScale1;
    ImageSpaceEffectBlurCS_fBlurRadius = 6.0f;
    int ibw, ibh;
    pblursrc.GetDimensions(ibw, ibh);
    int ieffect;
    if (ibw <= 320 && ibh <= 180)
        ieffect = 0x2c;
    else if (ibw <= 480 && ibh <= 270)
        ieffect = 0x2d;
    else
        ieffect = 0x2e;
    peffect = ImageSpaceManager_pInstance->kEffects.GetAt(ieffect);
    peffect->SetTexture(0, &bloom, BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(1, &pblursrc, BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(2, &blurswap, BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(3, &ImageSpaceEffectHDRCS_spAdaptedLight, BSGraphics::TEXTURE_FILTER_NEAREST);
    for (unsigned int i = 0; i < peffect->pEffectList.GetSize(); i++)
        peffect->pEffectList.GetAt(i)->bUseDynamicResolution = false;
    BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
    bloom.GetDimensions(iwidth, iheight);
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
    peffect->SetTexture(3, &ImageSpaceEffectHDRCS_spAdaptedLight, BSGraphics::TEXTURE_FILTER_NEAREST);
    GetRendererShadowState().SetTextureFilterMode(3, 0);
    if (ImageSpaceEffectHDRCS_UsePipboyScreenMask) {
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
