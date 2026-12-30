// Functions of bsshader/ImageSpaceEffectWaterDisplacement in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <math.h>
#include "shared/ImageSpaceEffectParam.h"
#include "shared/NiColorA.h"
#include "NiObjectNET.h"
#include "types/BSTriShape.h"
#include "enums/BSGraphics.h"

// @f4 0x14288f6f0  bsshader/ImageSpaceEffectWaterDisplacement.cpp:203
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class ImageSpaceShaderParam : public ImageSpaceEffectParam {};
class NiTexture;
class ImageSpaceTexture {
    bool bForceAniso;
    NiTexture* pTexture;
    int iRenderTarget, iDepthBuffer, iStencilBuffer, iFilterMode, iClampMode;
    bool bAcquiredTarget;

  public:
    ImageSpaceTexture()
        : bForceAniso(false), pTexture(0), iRenderTarget(-1), iDepthBuffer(-1), iStencilBuffer(-1),
          iFilterMode(0), iClampMode(0), bAcquiredTarget(false) {}
    ~ImageSpaceTexture();
};
template <class T> struct EffectArray {
    void* allocator;
    T* data;
    unsigned short capacity, upperBound, size, growBy;
};
class ImageSpaceEffect {
  public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    bool bIsActive, bParamsChanged;
    EffectArray<ImageSpaceEffect*> pEffectList;
    EffectArray<ImageSpaceEffectParam*> pEffectParamList;
    unsigned char textureState[112];
};
class ImageSpaceEffectWaterDisplacement : public ImageSpaceEffect {
    NiPointer<BSTriShape> spPartialScreenTriShape;
    float fTime, fLastTime, fTimeBetweenRipples, fTimeFromLastRipple;
    float fTimeBetweenSimulations, fTimeFromLastSimulation;

  public:
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
};

extern void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture* self, int aiStencilBuffer);
extern void ImageSpaceShaderParam_SetPixelConstant_2(ImageSpaceShaderParam* self, int aiIndex, float afVal0, float afVal1,
                          float afVal2, float afVal3);
extern void ImageSpaceEffect_SetTexture(ImageSpaceEffect* self, int aiIndex, class ImageSpaceTexture* apTex,
                          int aiFilterMode);
extern class BSTriShape*
BSGraphics_Utility_CreateTriShape(unsigned int auiNumTriangles, unsigned short* apIndices, unsigned int auiNumVertices,
              NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
              NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors,
              NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices, NiColorA* apLandscapeData1,
              NiColorA* apLandscapeData2, float* apEyeData, bool aGeneratePositionData);
extern void NiObjectNET_SetName_2(NiObjectNET* self, class BSFixedString&& amName);
extern void ImageSpaceShaderParam_SetVertexConstant(ImageSpaceShaderParam* self, int aiIndex, float afVal0, float afVal1,
                          float afVal2, float afVal3);
extern class ImageSpaceTexture& ImageSpaceTexture_operator_assign(ImageSpaceTexture* self, class ImageSpaceTexture& aTex);
extern int ImageSpaceTexture_GetRenderTarget(ImageSpaceTexture const* self);

struct Pipeline {
    unsigned dirty;
    unsigned char otherState[0xa8];
    int stencilMode, stencilState, stencilReference;
};
struct RenderThread {
    unsigned char contextData[0x1b70];
    Pipeline pipeline;
};
extern __declspec(thread) RenderThread* BSGraphics_pCurContext;
extern RenderThread* BSGraphics_pDefaultContext;
extern float BSShaderManager_St_fTimerValues_1, ImageSpaceEffectWaterDisplacement_fBlendAmount;
extern bool ImageSpaceEffectWaterDisplacement_bWadingWater, ImageSpaceEffectWaterDisplacement_bRanSimulationThisFrame;
extern int ImageSpaceEffectWaterDisplacement_iNumRipplesThisFrame, ImageSpaceEffectWaterDisplacement_uiCurrDestRenderTarget, ImageSpaceEffectWaterDisplacement_uiCurrSwapRenderTarget;
extern NiPoint2 ImageSpaceEffectWaterDisplacement_fTextureOffset;
extern NiPoint2 *ImageSpaceEffectWaterDisplacement_fDisplaceOffset, *ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset;
extern int ImageSpaceEffectWaterDisplacement_fDisplaceOffset_iSize, ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset_iSize;
extern NiColorA ImageSpaceEffectWaterDisplacement_TransMatrixRowOne, ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo, ImageSpaceEffectWaterDisplacement_RainVariables, ImageSpaceEffectWaterDisplacement_WadingVariables;

static inline void ResetStencil() {
    Pipeline& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->pipeline : BSGraphics_pDefaultContext->pipeline;
    if (state.stencilMode != 0 || state.stencilReference != 255) {
        state.dirty |= 4;
        state.stencilMode = 0;
        state.stencilReference = 255;
    }
}

// src: PC_PDB_2019 0x14288f6f0
void ImageSpaceEffectWaterDisplacement::Render(BSTriShape* apGeometry, ImageSpaceEffectParam*) {
    ResetStencil();
    // Q14: The enable check precedes the interval store. Both paths use a 25 ms step.
    if (ImageSpaceEffectWaterDisplacement_bWadingWater)
        fTimeBetweenSimulations = 0.025f;
    else
        fTimeBetweenSimulations = 0.025f;
    fTime += BSShaderManager_St_fTimerValues_1;
    fTimeFromLastRipple += fTime;

    ImageSpaceTexture psrc, pdst, pswap;
    ImageSpaceTexture_SetTextureRenderTarget(&psrc, ImageSpaceEffectWaterDisplacement_uiCurrDestRenderTarget);
    ImageSpaceTexture_SetTextureRenderTarget(&pdst, ImageSpaceEffectWaterDisplacement_uiCurrSwapRenderTarget);
    if (ImageSpaceEffectWaterDisplacement_bWadingWater) {
        ImageSpaceEffect* effect = pEffectList.data[1];
        ImageSpaceShaderParam* param = static_cast<ImageSpaceShaderParam*>(pEffectParamList.data[1]);
        ImageSpaceShaderParam_SetPixelConstant_2(param, 0, fTime, 0, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_2(param, 1, ImageSpaceEffectWaterDisplacement_fBlendAmount, 0, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_2(param, 2, ImageSpaceEffectWaterDisplacement_fTextureOffset.x, ImageSpaceEffectWaterDisplacement_fTextureOffset.y, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_2(param, 4, ImageSpaceEffectWaterDisplacement_RainVariables.r, ImageSpaceEffectWaterDisplacement_RainVariables.g, ImageSpaceEffectWaterDisplacement_RainVariables.b, ImageSpaceEffectWaterDisplacement_RainVariables.a);
        ImageSpaceShaderParam_SetPixelConstant_2(param, 5, ImageSpaceEffectWaterDisplacement_WadingVariables.r, ImageSpaceEffectWaterDisplacement_WadingVariables.g, ImageSpaceEffectWaterDisplacement_WadingVariables.b, ImageSpaceEffectWaterDisplacement_WadingVariables.a);
        ImageSpaceEffect_SetTexture(effect, 0, &pdst, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetTexture(effect, 1, &psrc, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        effect->Render(apGeometry, param);
    }
    if (ImageSpaceEffectWaterDisplacement_bWadingWater) {
        ImageSpaceEffectWaterDisplacement_iNumRipplesThisFrame = 0;
        ImageSpaceEffect* effect = pEffectList.data[2];
        ImageSpaceShaderParam* param = static_cast<ImageSpaceShaderParam*>(pEffectParamList.data[2]);
        ImageSpaceEffect_SetTexture(effect, 0, &pdst, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        if (ImageSpaceEffectWaterDisplacement_fDisplaceOffset_iSize) {
            if (!spPartialScreenTriShape) {
                NiPoint3 pos[4] = {{0, 0.01f, 0}, {0, 0, 0}, {1, 0, 0}, {1, 0.01f, 0}};
                NiPoint2 texcoord[4] = {{0, 0}, {0, 1}, {1, 1}, {1, 0}};
                unsigned short pindices[6] = {0, 1, 2, 0, 2, 3};
                BSTriShape* shape =
                    BSGraphics_Utility_CreateTriShape(2, pindices, 4, pos, texcoord, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
                spPartialScreenTriShape = shape;
                BSTriShape* partialShape = spPartialScreenTriShape;
                NiObjectNET_SetName_2(partialShape, BSFixedString("Partial Screen Trishape"));
            }
            for (int i = 0; i < ImageSpaceEffectWaterDisplacement_fDisplaceOffset_iSize; ++i) {
                const NiPoint2 &cur = ImageSpaceEffectWaterDisplacement_fDisplaceOffset[static_cast<unsigned>(i)],
                               &prev = ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset[static_cast<unsigned>(i)];
                ImageSpaceEffectWaterDisplacement_TransMatrixRowOne.r = cur.x - prev.x;
                ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo.r = cur.y - prev.y;
                ImageSpaceEffectWaterDisplacement_TransMatrixRowOne.b = prev.x;
                NiPoint2 perp = {-ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo.r, ImageSpaceEffectWaterDisplacement_TransMatrixRowOne.r};
                float length = sqrtf(perp.x * perp.x + perp.y * perp.y);
                if (length > 0.000001f) {
                    float inv = 1.0f / length;
                    perp.x *= inv;
                    perp.y *= inv;
                } else {
                    perp.x = 0.0f;
                    perp.y = 0.0f;
                }
                ImageSpaceEffectWaterDisplacement_TransMatrixRowOne.g = perp.x;
                ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo.g = perp.y;
                ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo.b = prev.y;
                ImageSpaceShaderParam_SetVertexConstant(param, 0, ImageSpaceEffectWaterDisplacement_TransMatrixRowOne.r, ImageSpaceEffectWaterDisplacement_TransMatrixRowOne.g, ImageSpaceEffectWaterDisplacement_TransMatrixRowOne.b,
                              ImageSpaceEffectWaterDisplacement_TransMatrixRowOne.a);
                ImageSpaceShaderParam_SetVertexConstant(param, 1, ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo.r, ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo.g, ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo.b,
                              ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo.a);
                effect->Render(spPartialScreenTriShape, param);
                ++ImageSpaceEffectWaterDisplacement_iNumRipplesThisFrame;
            }
            if (ImageSpaceEffectWaterDisplacement_fDisplaceOffset)
                ImageSpaceEffectWaterDisplacement_fDisplaceOffset_iSize = 0;
            if (ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset)
                ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset_iSize = 0;
        }
    }
    ImageSpaceEffectWaterDisplacement_bRanSimulationThisFrame = false;
    ImageSpaceTexture_operator_assign(&pswap, psrc);
    ImageSpaceTexture_operator_assign(&psrc, pdst);
    ImageSpaceTexture_operator_assign(&pdst, pswap);
    while (fTime - fLastTime > fTimeBetweenSimulations) {
        fLastTime += fTimeBetweenSimulations;
        if (ImageSpaceEffectWaterDisplacement_bWadingWater) {
            ImageSpaceEffect* effect = pEffectList.data[4];
            ImageSpaceShaderParam* param = static_cast<ImageSpaceShaderParam*>(pEffectParamList.data[4]);
            ImageSpaceShaderParam_SetPixelConstant_2(param, 0, fTime, 0, 0, 0);
            ImageSpaceShaderParam_SetPixelConstant_2(param, 1, ImageSpaceEffectWaterDisplacement_fBlendAmount, 0, 0, 0);
            ImageSpaceShaderParam_SetPixelConstant_2(param, 2, ImageSpaceEffectWaterDisplacement_fTextureOffset.x, ImageSpaceEffectWaterDisplacement_fTextureOffset.y, 0, 0);
            ImageSpaceShaderParam_SetPixelConstant_2(param, 4, ImageSpaceEffectWaterDisplacement_RainVariables.r, ImageSpaceEffectWaterDisplacement_RainVariables.g, ImageSpaceEffectWaterDisplacement_RainVariables.b, ImageSpaceEffectWaterDisplacement_RainVariables.a);
            ImageSpaceShaderParam_SetPixelConstant_2(param, 5, ImageSpaceEffectWaterDisplacement_WadingVariables.r, ImageSpaceEffectWaterDisplacement_WadingVariables.g, ImageSpaceEffectWaterDisplacement_WadingVariables.b, ImageSpaceEffectWaterDisplacement_WadingVariables.a);
            ImageSpaceEffect_SetTexture(effect, 0, &pdst, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
            ImageSpaceEffect_SetTexture(effect, 1, &psrc, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
            effect->Render(apGeometry, param);
            ImageSpaceEffectWaterDisplacement_bRanSimulationThisFrame = true;
            ImageSpaceTexture_operator_assign(&pswap, psrc);
            ImageSpaceTexture_operator_assign(&psrc, pdst);
            ImageSpaceTexture_operator_assign(&pdst, pswap);
        }
    }
    ImageSpaceEffectWaterDisplacement_uiCurrDestRenderTarget = ImageSpaceTexture_GetRenderTarget(&psrc);
    ImageSpaceEffectWaterDisplacement_uiCurrSwapRenderTarget = ImageSpaceTexture_GetRenderTarget(&pdst);
    ResetStencil();
}
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
