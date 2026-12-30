// Functions of bsshader/ImageSpaceEffectBlur in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <math.h>
#include "shared/ImageSpaceEffectParam.h"
#include "types/ImageSpaceTexture.h"

// @f4 0x142897b10  bsshader/ImageSpaceEffectBlur.cpp:258
namespace ns_ImageSpaceEffectBlur_UpdateParams {
class ImageSpaceShaderParam {
public:
  char parameterData[0x80];
  int groupsX, groupsY;
  void SetBlurClearMode();
  void SetPixelConstant(int, float, float, float, float);
  void SetPixelConstant(int, float*, int);
};
extern float ImageSpaceEffectBlur_fBrightPassThresh, ImageSpaceEffectBlur_fBrightPassOffset, ImageSpaceEffectBlur_fBlurRadius;
extern float aBlurWeights[7][60];
extern float pgBlurWeightsXA[60], pgBlurWeightsYA[60];

template<class T> struct NiTPrimitiveArray {
  const void* methods;
  T* data;
  unsigned short capacity, end, size, growBy;
};
class ImageSpaceEffectBlur {
public:
  char effectState[0x20];
  NiTPrimitiveArray<ImageSpaceShaderParam*> effectParamList;
  NiTPrimitiveArray<ImageSpaceTexture*> textures;
  char otherState[0x58];
  int radius;
  bool hasExtraParameter;
  char option;
  bool compute;
  virtual bool UpdateParams(ImageSpaceEffectParam*);
};

// src: RTTI ImageSpaceEffectBlur, ImageSpaceEffect virtual slot 9
bool ImageSpaceEffectBlur::UpdateParams(ImageSpaceEffectParam*) {
  int iwidth, iheight;
  textures.data[2]->GetDimensions(iwidth, iheight);
  const float widthF = float(iwidth);
  const float heightF = float(iheight);
  int lower = radius - 1;
  int upper = lower + 1;
  if (upper > 7)
    upper = 7;
  if (lower < 1)
    lower = 1;
  const int first = (7 - upper) * 4;
  float blend = 1.0f - (float(radius) - ImageSpaceEffectBlur_fBlurRadius);
  if (blend == 0.0f)
    blend = 1.0f;
  const ptrdiff_t& upperIndex = upper;
  const float dx = 1.0f / widthF;
  const float dy = 1.0f / heightF;

  // The shader reads one offset and one interpolated weight per tap.
  for (int i = 0; i < 15; ++i) {
    const float offset = float(i) - 7.0f;
    pgBlurWeightsXA[4 * i + 0] = offset * dx;
    pgBlurWeightsXA[4 * i + 1] = 0.0f;
    pgBlurWeightsXA[4 * i + 2] =
        aBlurWeights[lower - 1][i * 4 + 2] +
        (aBlurWeights[upperIndex - 1][i * 4 + 2] - aBlurWeights[lower - 1][i * 4 + 2]) * blend;
    pgBlurWeightsYA[4 * i + 0] = 0.0f;
    pgBlurWeightsYA[4 * i + 1] = offset * dy;
    const float& lowerWeight = aBlurWeights[lower - 1][i * 4 + 2];
    const float& upperWeight = aBlurWeights[upperIndex - 1][i * 4 + 2];
    pgBlurWeightsYA[4 * i + 2] =
        lowerWeight + (upperWeight - lowerWeight) * blend;
  }

  ImageSpaceShaderParam* vertical = effectParamList.data[0];
  if (hasExtraParameter) {
    vertical->SetBlurClearMode();
    vertical->SetPixelConstant(compute ? 1 : 0, ImageSpaceEffectBlur_fBrightPassThresh, ImageSpaceEffectBlur_fBrightPassOffset, 0.0f, 0.0f);
    if (!compute)
      vertical->SetPixelConstant(1, 0.0f, dy, 0.0f, 0.0f);
    vertical->SetPixelConstant((compute ? 1 : 0) + 2, pgBlurWeightsYA + first, (2 * upper + 1) * (4 * sizeof(float)));
  } else {
    vertical->SetBlurClearMode();
    if (!compute)
      vertical->SetPixelConstant(0, 0.0f, dy, 0.0f, 0.0f);
    vertical->SetPixelConstant((compute ? 1 : 0) + 1, pgBlurWeightsYA + first, (2 * upper + 1) * (4 * sizeof(float)));
  }
  if (compute)
    vertical->SetPixelConstant(0, widthF, heightF, dx, dy);

  ImageSpaceShaderParam* horizontal = effectParamList.data[1];
  horizontal->SetBlurClearMode();
  if (!compute)
    horizontal->SetPixelConstant(0, dx, 0.0f, 0.0f, 0.0f);
  horizontal->SetPixelConstant((compute ? 1 : 0) + 1, pgBlurWeightsXA + first, (2 * upper + 1) * (4 * sizeof(float)));
  if (compute) {
    horizontal->SetPixelConstant(0, widthF, heightF, dx, dy);
    const int heightNow = iheight;
    horizontal->groupsX = iwidth / 480 + (iwidth % 480 != 0);
    horizontal->groupsY = heightNow;
    ImageSpaceShaderParam* firstPass = effectParamList.data[0];
    const int groupsY = iheight / 270 + (iheight % 270 != 0);
    firstPass->groupsX = iwidth;
    firstPass->groupsY = groupsY;
  }
  return false;
}
}   // namespace ns_ImageSpaceEffectBlur_UpdateParams

// @f4 0x1428984e0  bsshader/ImageSpaceEffectBlur.cpp:635
namespace ns_ImageSpaceEffectFullScreenBlur_IsActive {
struct Data
{
    uint8_t unknown000[0xe8];
    float unknown0e8;
};

extern bool ImageSpaceEffectFullScreenBlur_bDisable;
extern Data* ImageSpaceManager_pInstance;

bool ImageSpaceEffectFullScreenBlur_IsActive()
{
    if (ImageSpaceEffectFullScreenBlur_bDisable == 0)
    {
        if (ImageSpaceManager_pInstance->unknown0e8 > 0.0f)
            return true;
    }
    return false;
}
}   // namespace ns_ImageSpaceEffectFullScreenBlur_IsActive

// @f4 0x142898d30  bsshader/ImageSpaceEffectBlur.cpp:495
namespace ns_ImageSpaceEffectFullScreenBlur_Render {
class BSTriShape;
class ImageSpaceEffectParam;
struct RenderPassState {
  unsigned dirty;
  char modeData[0xc4];
  unsigned blendMode;
};
struct RenderContext {
  char renderer[0x1b70];
  RenderPassState state;
};
extern __declspec(thread) RenderContext *BSGraphics_pCurContext;
extern RenderContext *BSGraphics_pDefaultContext;
inline void SetBlendMode(unsigned mode) {
  RenderPassState &state = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
  if (state.blendMode != mode) {
    state.dirty |= 0x10;
    state.blendMode = mode;
  }
}
struct BlurControl {
  char effectData[0xe8];
  float radius;
};
extern BlurControl *ImageSpaceManager_pInstance;
extern float ImageSpaceEffectFullScreenBlur_kCamDir, ImageSpaceEffectFullScreenBlur_kCamDir_y, ImageSpaceEffectFullScreenBlur_kCamDir_z;
extern float NiPoint3_UNIT_ALL, NiPoint3_UNIT_ALL_y, NiPoint3_UNIT_ALL_z;
extern bool ImageSpaceEffectFullScreenBlur_bMoving, BSShaderManager_bFakeFullScreenMotionBlur, ImageSpaceEffectBlur_bForceBlurInComputeShaders;
struct ImageSpaceEffect;
struct EffectMethods {
  void *first;
  void (*render)(ImageSpaceEffect *, void *, void *);
};
struct ImageSpaceEffect {
  EffectMethods *methods;
};
struct ImageSpaceEffectFullScreenBlur {
  struct Methods {
    void *base[5];
    void (*begin)(ImageSpaceEffectFullScreenBlur *, void *);
    void (*end)(ImageSpaceEffectFullScreenBlur *);
    void *resources[2];
    void (*prepare)(ImageSpaceEffectFullScreenBlur *, void *);
  } *methods;
  void *data[2];
  ImageSpaceEffect **effects;
  void *bindings[2];
  void **parameters;
  void ImageSpaceEffect_AcquireRenderTargets();
  void ImageSpaceEffect_ReleaseRenderTargets();
  void ImageSpaceEffect_ApplyEffectTextures(unsigned);
  void draw(unsigned index, void *renderer, void *context) {
    ImageSpaceEffect_ApplyEffectTextures(index);
    methods->prepare(this,context);
    effects[index]->methods->render(effects[index],renderer,parameters[index]);
  }
  void Render(BSTriShape* renderer, ImageSpaceEffectParam* context);
};
// src: RTTI ImageSpaceEffectFullScreenBlur, render virtual
void ImageSpaceEffectFullScreenBlur::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam) {
  methods->begin(this,apParam);
  ImageSpaceEffect_AcquireRenderTargets();
  float radius = ImageSpaceManager_pInstance->radius;
  unsigned selected = static_cast<unsigned>(ceilf(radius));
  if ((ImageSpaceEffectFullScreenBlur_kCamDir != NiPoint3_UNIT_ALL || ImageSpaceEffectFullScreenBlur_kCamDir_y != NiPoint3_UNIT_ALL_y ||
       ImageSpaceEffectFullScreenBlur_kCamDir_z != NiPoint3_UNIT_ALL_z) && ImageSpaceEffectFullScreenBlur_bMoving && BSShaderManager_bFakeFullScreenMotionBlur)
    selected = selected < 2 ? 2 : selected;
  for (unsigned i=0; i<8; ++i) {
    if (i<1 || i==selected) {
      if (i==selected && ImageSpaceEffectBlur_bForceBlurInComputeShaders)
        i+=9;
      draw(i,apGeometry,apParam);
    }
  }
  if (radius<1.0f) {
    draw(9,apGeometry,apParam);
    SetBlendMode(1);
  }
  draw(8,apGeometry,apParam);
  if (radius<1.0f)
    SetBlendMode(0);
  ImageSpaceEffect_ReleaseRenderTargets();
  methods->end(this);
}
}   // namespace ns_ImageSpaceEffectFullScreenBlur_Render

// @f4 0x142898f80  bsshader/ImageSpaceEffectBlur.cpp:580
namespace ns_ImageSpaceEffectFullScreenBlur_UpdateParams {
// src: PC_PDB_2019 0x142898f80
// ImageSpaceEffectFullScreenBlur::UpdateParams: sets the texel sizes and blur amount for the two blur passes.


class ImageSpaceShaderParam
{
public:
    void SetBlurClearMode();
    void SetPixelConstant(int aiIndex, float afX, float afY, float afZ, float afW);
};


template <class T>
struct PointerArray
{
    T** data;
    unsigned int capacity;
    unsigned int capacityPadding;
    unsigned int size;
    unsigned int sizePadding;
};

class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);

    void* effectFields[5];                             // +0x08
    PointerArray<ImageSpaceShaderParam> ShaderParams;  // +0x30
    PointerArray<ImageSpaceTexture> Textures;          // +0x48
};

class ImageSpaceEffectFullScreenBlur : public ImageSpaceEffect
{
public:
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);
};

// The image-space state whose full-screen blur strength drives the second pass.
struct ImageSpaceBlurState
{
    uint8_t stateData[0xe8];
    float fFullScreenBlur; // +0xe8
};

extern ImageSpaceBlurState* ImageSpaceManager_pInstance;
// The blur buffer's scale relative to the screen, horizontally and vertically.
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
// The blur strength applied this frame.
extern float ImageSpaceEffectBlur_fBlurRadius;

bool ImageSpaceEffectFullScreenBlur::UpdateParams(ImageSpaceEffectParam* apParam)
{
    int iwidth;
    int iheight;
    Textures.data[1]->GetDimensions(iwidth, iheight);
    float fwidth = static_cast<float>(iwidth);
    float fheight = static_cast<float>(iheight);
    ImageSpaceShaderParam* param = ShaderParams.data[0];
    param->SetBlurClearMode();
    param->SetPixelConstant(1, 1.0f / fwidth, 1.0f / fheight, 0.0f, 0.0f);
    param->SetPixelConstant(0, BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, 2.0f / (static_cast<float>(iwidth) * BSGraphics_gRenderTargetManager_fDynamicWidthRatio),
                            2.0f / (static_cast<float>(iheight) * BSGraphics_gRenderTargetManager_fDynamicHeightRatio));

    Textures.data[0]->GetDimensions(iwidth, iheight);
    fwidth = static_cast<float>(iwidth);
    fheight = static_cast<float>(iheight);
    param = ShaderParams.data[8];
    param->SetBlurClearMode();
    float fblur = ImageSpaceManager_pInstance->fFullScreenBlur;
    param->SetPixelConstant(1, 1.0f / fwidth, 1.0f / fheight, fblur < 1.0f ? fblur : 1.0f, 0.0f);
    param->SetPixelConstant(0, 1.0f / BSGraphics_gRenderTargetManager_fDynamicWidthRatio, 1.0f / BSGraphics_gRenderTargetManager_fDynamicHeightRatio, 0.0f, 0.0f);
    ImageSpaceEffectBlur_fBlurRadius = fblur;
    return false;
}
}   // namespace ns_ImageSpaceEffectFullScreenBlur_UpdateParams
