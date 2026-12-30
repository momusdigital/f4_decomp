// Functions of bsshader/ImageSpaceEffectBokehDepthOfField in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/ImageSpaceEffectParam.h"
#include "shared/NiTPrimitiveArray.h"
#include "shared/NiColor.h"
#include "types/BSTriShape.h"
#include "enums/BSGraphics.h"

// @f4 0x142875340  bsshader/ImageSpaceEffectBokehDepthOfField.cpp:125
namespace ns_ImageSpaceEffectBokehDepthOfField_Render {
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    char unk00[0xc];
    bool bClear;
};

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
};


class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
};

class ImageSpaceEffectBokehDepthOfField : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

namespace BSGraphics {
class RenderTargetManager;
}

extern void ImageSpaceTexture_SetTextureDepthBuffer(ImageSpaceTexture* self, int aiDepthBuffer);
extern void BSGraphics_RenderTargetManager_AcquireRenderTarget(BSGraphics::RenderTargetManager* self, int aRenderTarget);
extern void ImageSpaceShaderParam_SetPixelConstant_2(ImageSpaceShaderParam* self, int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
extern void ImageSpaceShaderParam_SetVertexConstant(ImageSpaceShaderParam* self, int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
extern int ImageSpaceTexture_GetRenderTarget(const ImageSpaceTexture* self);
extern void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture* self, int aiRenderTarget);
extern void ImageSpaceEffect_SetTexture(ImageSpaceEffect* self, int aiIndex, ImageSpaceTexture* apTex, int aiFilterMode);
extern void ImageSpaceTexture_ClearTexture(ImageSpaceTexture* self);
extern void ImageSpaceTexture_dtor(ImageSpaceTexture* self);   // ImageSpaceTexture::~ImageSpaceTexture

// Depth of field values an image-space modifier instance supplies.
struct DepthOfFieldOverride {
    char unk00[0x40];
    float fStrength;
    float fDistance;
    float fRange;
    float fMode;
};

// The image-space manager's current base data.
struct ImageSpaceState {
    char unk000[0x70];
    DepthOfFieldOverride* pOverride;
    char unk078[0x94];
    float fStrength;
    float fDistance;
    float fRange;
    float fVignetteRadius;
    float fVignetteStrength;
    float fMode;
};

struct CameraState {
    char unk000[0x170];
    float fNear;
    float fFar;
};

extern ImageSpaceState* ImageSpaceManager_pInstance;
extern int BSShaderManager_St_uiCameraInWaterState;
extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight;
extern CameraState* BSShaderManager_spCamera;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern bool BSGraphics_gRenderTargetManager_bIsDynamicResolutionCurrentlyActivated;
struct NiColorA {
    float r, g, b, a;
    NiColorA() {}
    NiColorA(float R, float G, float B, float A) : r(R), g(G), b(B), a(A) {}
    NiColorA operator*(const NiColorA& o) const { return NiColorA(r * o.r, g * o.g, b * o.b, a * o.a); }
};
extern NiColorA BSWaterShader_kUnderwaterFogColor;
extern NiColorA BSWaterShaderProperty_WaterColorMult;
extern NiColor BSWaterShader_kUnderwaterFogParams;

// src: PC_PDB_2019 0x142875340
void ImageSpaceEffectBokehDepthOfField::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    ImageSpaceState* pstate = ImageSpaceManager_pInstance;
    DepthOfFieldOverride* poverride = pstate->pOverride;
    unsigned uiMode;
    bool bHasOverride;
    bool bOverride;
    if (poverride && BSShaderManager_St_uiCameraInWaterState == 3) {
        uiMode = static_cast<unsigned>(poverride->fMode);
        bHasOverride = true;
        bOverride = bHasOverride;
    } else {
        uiMode = static_cast<unsigned>(pstate->fMode);
        bHasOverride = false;
        bOverride = false;
    }
    float fVignetteStrength = pstate->fVignetteStrength;
    bool bVignette = fVignetteStrength > 0.0f;
    unsigned uiType = uiMode & 3;
    if (uiType == 3 && !bVignette)
        return;

    float fWidth = static_cast<float>(BSGraphics_gState_uiBackBufferWidth);
    float fHeight = static_cast<float>(BSGraphics_gState_uiBackBufferHeight);
    float fHalfWidth = fWidth * 0.5f;
    float fNear = BSShaderManager_spCamera->fNear;
    float fFar = BSShaderManager_spCamera->fFar;
    float fHalfHeight = fHeight * 0.5f;
    float fStrength, fDistance, fRange;
    if (bHasOverride) {
        fStrength = poverride->fStrength;
        fDistance = poverride->fDistance;
        fRange = poverride->fRange;
    } else {
        fStrength = pstate->fStrength;
        fDistance = pstate->fDistance;
        fRange = pstate->fRange;
    }
    if (fStrength == 0.0f && !bVignette)
        return;

    fRange = fRange > 1.0f ? fRange : 1.0f;
    float fBlurFar = (uiMode & 4) > 0 ? 1.0f : 0.0f;
    float fHalfRange = fRange * 0.05f;
    float fNearEdge = fDistance - fHalfRange;
    float fFarEdge = fHalfRange + fDistance;
    if (uiType == 1)
        fFarEdge = fFar;
    else if (uiType == 2)
        fNearEdge = 0.0f;
    float fVignetteRadius = pstate->fVignetteRadius * 0.01f;
    unsigned uiSamples = uiMode >> 3;
    if (uiSamples == 0)
        uiSamples = 3;
    float fPixelX = 1.0f / fHalfWidth;
    float fPixelY = 1.0f / fHalfHeight;
    fPixelY *= 0.81915206f;
    float fSamples = static_cast<float>(uiSamples);
    float fDepthScale = fNear * 2.0f * fFar;
    float fDepthSum = fFar + fNear;
    float fDepthRange = fFar - fNear;
    float fPixelXSkew = fPixelX * 0.57357645f;

    ImageSpaceTexture psrc;
    ImageSpaceTexture psrc2;
    ImageSpaceTexture pdst;
    ImageSpaceTexture depthtex;
    auto &textures = pTextures;
    ImageSpaceTexture_SetTextureDepthBuffer(&depthtex, 1);
    textures.SetAt(3, &depthtex);
    BSGraphics_RenderTargetManager_AcquireRenderTarget(&BSGraphics_gRenderTargetManager, 0x54);
    BSGraphics_RenderTargetManager_AcquireRenderTarget(&BSGraphics_gRenderTargetManager, 0x55);

    ImageSpaceShaderParam* pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.m_pBase[0]);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 0, fNearEdge, fFarEdge, fRange, fRange);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 1, fPixelX, fPixelXSkew, fPixelY, fSamples);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 2, fVignetteRadius, fVignetteStrength, fStrength, fBlurFar);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 3, fDepthScale, fDepthSum, fDepthRange, fFar);
    ImageSpaceShaderParam_SetVertexConstant(pparam, 0, fWidth, fHeight, fHalfWidth, fHalfHeight);
    if (BSGraphics_gRenderTargetManager_bIsDynamicResolutionCurrentlyActivated)
        pparam->bClear = true;
    ImageSpaceTexture_SetTextureRenderTarget(&psrc, ImageSpaceTexture_GetRenderTarget(textures.m_pBase[1]));
    ImageSpaceTexture_SetTextureRenderTarget(&pdst, 0x54);
    ImageSpaceEffect* peffect = pEffectList.m_pBase[0];
    ImageSpaceEffect_SetTexture(peffect, 0, &pdst, ::BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture(peffect, 1, &psrc, ::BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture(peffect, 3, &depthtex, ::BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    peffect->Render(apGeometry, pparam);

    pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.m_pBase[1]);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 1, fPixelX, fPixelXSkew, fPixelY, fSamples);
    ImageSpaceTexture_SetTextureRenderTarget(&psrc, 0x54);
    ImageSpaceTexture_SetTextureRenderTarget(&pdst, 0x55);
    peffect = pEffectList.m_pBase[1];
    ImageSpaceEffect_SetTexture(peffect, 0, &pdst, ::BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture(peffect, 1, &psrc, ::BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    peffect->Render(apGeometry, pparam);

    pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.m_pBase[2]);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 1, fPixelX, fPixelXSkew, fPixelY, fSamples);
    ImageSpaceTexture_SetTextureRenderTarget(&psrc, 0x55);
    ImageSpaceTexture_SetTextureRenderTarget(&pdst, 0x54);
    peffect = pEffectList.m_pBase[2];
    ImageSpaceEffect_SetTexture(peffect, 0, &pdst, ::BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture(peffect, 1, &psrc, ::BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    peffect->Render(apGeometry, pparam);

    pparam = static_cast<ImageSpaceShaderParam*>(bOverride ? pEffectParamList.m_pBase[4] : pEffectParamList.m_pBase[3]);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 0, fNearEdge, fFarEdge, fRange, fRange);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 1, fPixelX, fPixelXSkew, fPixelY, fSamples);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 2, fVignetteRadius, fVignetteStrength, fStrength, fBlurFar);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 3, fDepthScale, fDepthSum, fDepthRange, fFar);
    if (bOverride) {
        NiColorA tint = BSWaterShader_kUnderwaterFogColor * BSWaterShaderProperty_WaterColorMult;
        ImageSpaceShaderParam_SetPixelConstant_2(pparam, 4, tint.r, tint.g, tint.b, tint.a);
        ImageSpaceShaderParam_SetPixelConstant_2(pparam, 5, BSWaterShader_kUnderwaterFogParams.r, BSWaterShader_kUnderwaterFogParams.g, BSWaterShader_kUnderwaterFogParams.b, 0.0f);
    }
    ImageSpaceShaderParam_SetVertexConstant(pparam, 0, fWidth, fHeight, fHalfWidth, fHalfHeight);
    ImageSpaceTexture_SetTextureRenderTarget(&psrc, ImageSpaceTexture_GetRenderTarget(textures.m_pBase[1]));
    ImageSpaceTexture_SetTextureRenderTarget(&psrc2, 0x54);
    ImageSpaceTexture_SetTextureRenderTarget(&pdst, ImageSpaceTexture_GetRenderTarget(textures.m_pBase[0]));
    peffect = bOverride ? pEffectList.m_pBase[4] : pEffectList.m_pBase[3];
    ImageSpaceEffect_SetTexture(peffect, 0, &pdst, ::BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture(peffect, 1, &psrc, ::BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture(peffect, 2, &psrc2, ::BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture(peffect, 3, &depthtex, ::BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    peffect->Render(apGeometry, pparam);
    ImageSpaceTexture_ClearTexture(&depthtex);
    textures.SetAt(3, 0);

    ImageSpaceTexture_dtor(&depthtex);
    ImageSpaceTexture_dtor(&pdst);
    ImageSpaceTexture_dtor(&psrc2);
    ImageSpaceTexture_dtor(&psrc);
}
}   // namespace ns_ImageSpaceEffectBokehDepthOfField_Render

// @f4 0x142875c10  bsshader/ImageSpaceEffectBokehDepthOfField.cpp:328
namespace ns_DOFIsActive {
struct DOFTarget
{
    char pad00[0x40];
    float fStrength;
};

struct ImageSpaceState
{
    char pad00[0x70];
    DOFTarget* pTarget;
    char pad78[0x10c - 0x78];
    float fBlurRadius;
    char pad110[0x11c - 0x110];
    float fNearBlur;
    char pad120[0x1b0 - 0x120];
    int iMode;
    char pad1b4[2];
    bool bEnabled;
};

extern int BSShaderManager_St_uiCameraInWaterState;
extern ImageSpaceState* ImageSpaceManager_pInstance;
extern bool bScreenSpaceBokeh_uValue_str;
extern bool ImageSpaceEffectHDR_UsePipboyScreenMask;

// src: PC_PDB_2019 0x142875c10
bool DOFIsActive()
{
    const bool bSpecialMode = (unsigned int)(BSShaderManager_St_uiCameraInWaterState - 1) <= 1;
    ImageSpaceState* pState = ImageSpaceManager_pInstance;
    const bool bBlur = pState->fBlurRadius > 0.0f;
    const bool bTarget = pState->pTarget ? pState->pTarget->fStrength > 0.0f : false;
    if (!(pState->fNearBlur > 0.0f) && !((bBlur || bTarget) && !bSpecialMode))
        return false;
    return bScreenSpaceBokeh_uValue_str && pState->bEnabled && pState->iMode == 0 && ImageSpaceEffectHDR_UsePipboyScreenMask;
}
}   // namespace ns_DOFIsActive
