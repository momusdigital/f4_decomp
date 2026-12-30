// Functions of bsshader/ImageSpaceEffectTemporalAA in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "shared/ImageSpaceEffectParam.h"
#include "shared/NiTPrimitiveArray.h"
#include "types/ImageSpaceTexture.h"

// @f4 0x1428742e0  bsshader/ImageSpaceEffectTemporalAA.cpp:235
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
  void SetPixelConstant(int aiIndex, float afVal0, float afVal1, float afVal2,
                        float afVal3);
};
extern int ImageSpaceTexture_GetRenderTarget(const ImageSpaceTexture *self);

class ImageSpaceEffect {
public:
  struct EffectInput;
  virtual ~ImageSpaceEffect();
  bool bIsActive, bParamsChanged;
  NiTPrimitiveArray<ImageSpaceEffect *> pEffectList;
  NiTPrimitiveArray<ImageSpaceEffectParam *> pEffectParamList;
  NiTPrimitiveArray<ImageSpaceTexture *> pTextures, pVSTextures;
  NiTPrimitiveArray<EffectInput *> pEffectInputs;
  NiTPrimitiveArray<int *> pEffectOutput;
  bool bIsComputeShader;
  unsigned iNbOutput;
  bool bUseDynamicResolution;
};

namespace BSGraphics {
enum Format : int;
struct RenderTargetProperties {
  unsigned uiWidth, uiHeight;
  Format eFormat;
  unsigned uiMultiSample;
  bool bCopyable, bSupportUnorderedAccess, bAllowMipGeneration, bForceLinear;
  int iMipLevel;
  unsigned uiTextureTarget;
  bool bEnableFastClear;
};
} // namespace BSGraphics
extern const BSGraphics::RenderTargetProperties BSGraphics_gRenderTargetManager[];
extern unsigned ImageSpaceEffectTemporalAA_MaskS;
extern unsigned BSGraphics_gState_iCurrentFrameOffset;
extern float BSGraphics_gState_fOffsetX;
extern float BSGraphics_gState_fOffsetY;
extern unsigned char ImageSpaceEffectTemporalAA_HandleSceneChangeS;
extern float ImageSpaceEffectTemporalAA_SharpnessS;
extern float ImageSpaceEffectTemporalAA_LowFreqS;
extern float ImageSpaceEffectTemporalAA_HighFreqS;
extern float ImageSpaceEffectTemporalAA_PostSharpenS;
extern float ImageSpaceEffectTemporalAA_PostOverlayS;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;

static inline float Tent(float x) {
  float t = (ImageSpaceEffectTemporalAA_SharpnessS * x + 1.0f) * 0.5f;
  if (t < 0.0f || t > 1.0f)
    return 0.0f;
  return 1.0f - fabsf(0.5f - t) * 2.0f;
}

class ImageSpaceEffectTemporalAA : public ImageSpaceEffect {
public:
  virtual bool UpdateParams(ImageSpaceEffectParam *);
  float PreviousInvTexSizeX, PreviousInvTexSizeY, PreviousDynamicWidthRatio,
      PreviousDynamicHeightRatio;
};

// src: PC_PDB_2019 0x1428742e0
bool ImageSpaceEffectTemporalAA::UpdateParams(ImageSpaceEffectParam *__formal) {
  unsigned index;
  unsigned mode = ImageSpaceEffectTemporalAA_MaskS;
  // Modes 1 and 2 share a shader pair, as do modes 3 and 4.
  if (mode) {
    if (mode != 1) {
      if (mode != 2)
        index = (mode - 3 <= 1) ? 4 : 0;
      else
        index = 2;
    } else
      index = 2;
  } else
    index = 0;
  if (ImageSpaceEffectTemporalAA_HandleSceneChangeS == 1)
    index = 4;
  ImageSpaceShaderParam *param = static_cast<ImageSpaceShaderParam *>(
      pEffectParamList.m_pBase[index + BSGraphics_gState_iCurrentFrameOffset]);
  int target = ImageSpaceTexture_GetRenderTarget(pTextures.m_pBase[0]);
  unsigned texWidth = BSGraphics_gRenderTargetManager[target].uiWidth;
  unsigned texHeight = BSGraphics_gRenderTargetManager[target].uiHeight;
  float width = float(texWidth);
  float invWidth = 1.0f / width;
  float height = float(texHeight);
  float invHeight = 1.0f / height;

  float jitterX = ceilf(BSGraphics_gState_fOffsetX) > 0.5f ? -1.0f : 1.0f;
  float jitterY = ceilf(BSGraphics_gState_fOffsetY) > 0.5f ? -1.0f : 1.0f;

  float px = BSGraphics_gState_fOffsetX * 0.5f * width;
  float py = BSGraphics_gState_fOffsetY * 0.5f * height;
  float weights[4];
  // Accumulate the four taps in column order.
  float sum = 0.0f;
  {
    float x = 0.0f * jitterX + px;
    float y = 0.0f * jitterY + py;
    weights[0] = Tent(x) * Tent(y);
    sum += weights[0];
  }
  {
    float x = 0.0f * jitterX + px;
    float y = py + jitterY;
    weights[1] = Tent(x) * Tent(y);
    sum += weights[1];
  }
  {
    float x = px + jitterX;
    float y = 0.0f * jitterY + py;
    weights[2] = Tent(x) * Tent(y);
    sum += weights[2];
  }
  {
    float x = px + jitterX;
    float y = py + jitterY;
    weights[3] = Tent(x) * Tent(y);
    sum += weights[3];
  }

  for (int i = 0; i < 4; i++)
    weights[i] /= sum;
  unsigned scaledWidth = unsigned(float(texWidth) * BSGraphics_gRenderTargetManager_fDynamicWidthRatio);
  unsigned scaledHeight = unsigned(float(texHeight) * BSGraphics_gRenderTargetManager_fDynamicHeightRatio);
  float dynWidth = float(scaledWidth) / float(texWidth);
  float dynHeight = float(scaledHeight) / float(texHeight);

  param->SetPixelConstant(0, invWidth, invHeight, dynWidth, dynHeight);
  param->SetPixelConstant(1, BSGraphics_gState_fOffsetX * 0.5f, BSGraphics_gState_fOffsetY * 0.5f, 0.0f,
                          0.0f);
  param->SetPixelConstant(2, weights[0], weights[1], weights[2], weights[3]);
  param->SetPixelConstant(3, jitterX * invWidth, jitterY * invHeight, 0.0f,
                          0.0f);
  param->SetPixelConstant(4, ImageSpaceEffectTemporalAA_LowFreqS, ImageSpaceEffectTemporalAA_HighFreqS, ImageSpaceEffectTemporalAA_PostSharpenS,
                          ImageSpaceEffectTemporalAA_PostOverlayS);
  param->SetPixelConstant(5, PreviousInvTexSizeX, PreviousInvTexSizeY,
                          PreviousDynamicWidthRatio / dynWidth,
                          PreviousDynamicHeightRatio / dynHeight);
  PreviousDynamicWidthRatio = dynWidth;
  PreviousDynamicHeightRatio = dynHeight;
  PreviousInvTexSizeX = invWidth;
  PreviousInvTexSizeY = invHeight;
  return true;
}
