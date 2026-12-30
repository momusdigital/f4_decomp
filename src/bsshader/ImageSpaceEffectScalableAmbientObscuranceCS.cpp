// Functions of bsshader/ImageSpaceEffectScalableAmbientObscuranceCS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "NiAVObject.h"
#include "NiObject.h"
#include "NiPointer_NiTexture.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "shared/NiFrustum.h"
#include "shared/NiTPrimitiveArray.h"
#include "shared/ImageSpaceEffectParam.h"
#include "shared/ImageSpaceEffect.h"
#include "shared/NiColorA.h"
#include "types/ImageSpaceTexture.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/NiCamera.h"
#include "enums/BSGraphics.h"

// @f4 0x14286b020  bsshader/ImageSpaceEffectScalableAmbientObscuranceCS.cpp:63
namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_ctor {
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures, pVSTextures;
    class EffectInput;
    NiTPrimitiveArray<EffectInput*> pEffectInputs;
    NiTPrimitiveArray<int*> pEffectOutput;
    bool bIsComputeShader;
    unsigned int iNbOutput;
    bool bUseDynamicResolution;
    ImageSpaceEffect();
};
extern bool bSAOEnable_uValue_str;
class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect {
public:
    struct ISSAORawAOCS_CB {
        float ProgInfos[4], SSAOInfos[4], ScreenInfos[4], DynamicResolutionInfo[4];
    } RawAOData;
    struct ISSAOCameraZAndMipsCS_CB { float ClipInfos[4]; } CameraZAndMipsData;
    struct ISAOBlurCS_CB { float ScreenInfos[4]; } BlurData;
    int m_CurrentFrame;
    bool EditorMode;
    float previousDynamicWidthRatio, previousDynamicHeightRatio;
    bool DepthBufferRendering, AOEnabled;
    ImageSpaceEffectScalableAmbientObscuranceCS();
    virtual ~ImageSpaceEffectScalableAmbientObscuranceCS();
};
// src: PC_PDB_2019 0x14286b020
ImageSpaceEffectScalableAmbientObscuranceCS::ImageSpaceEffectScalableAmbientObscuranceCS()
    : DepthBufferRendering(true)
{
    previousDynamicWidthRatio = 0;
    previousDynamicHeightRatio = 0;
    memset(&CameraZAndMipsData, 0, sizeof(CameraZAndMipsData));
    memset(RawAOData.ProgInfos, 0, sizeof(RawAOData.ProgInfos));
    memset(RawAOData.SSAOInfos, 0, sizeof(RawAOData.SSAOInfos));
    memset(RawAOData.ScreenInfos, 0, sizeof(RawAOData.ScreenInfos));
    memset(RawAOData.DynamicResolutionInfo, 0, sizeof(RawAOData.DynamicResolutionInfo));
    memset(&BlurData, 0, sizeof(BlurData));
    bIsActive = true;
    EditorMode = false;
    m_CurrentFrame = 0;
    AOEnabled = bSAOEnable_uValue_str;
    bIsActive = bSAOEnable_uValue_str || DepthBufferRendering;
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_ctor

// @f4 0x14286b0f0  bsshader/ImageSpaceEffectScalableAmbientObscuranceCS.cpp:80
namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_dtor {
struct ImageSpaceEffectParam {
    virtual ~ImageSpaceEffectParam();
};

template <class T>
struct EffectPassArray {
    void* vtable;
    T** data;
    unsigned short capacity, extent, occupied, growBy;


    void setAt(unsigned index, T* value) {
        if (index >= extent) {
            extent = static_cast<unsigned short>(index + 1);
            if (value) ++occupied;
        } else if (data[index]) {
            if (!value) --occupied;
        } else if (value) {
            ++occupied;
        }
        data[index] = value;
    }

};

struct ImageSpaceEffectScalableAmbientObscuranceCS;
extern void ImageSpaceEffect_dtor(ImageSpaceEffectScalableAmbientObscuranceCS*);

struct ImageSpaceEffectScalableAmbientObscuranceCS {
    virtual ~ImageSpaceEffectScalableAmbientObscuranceCS();
    bool isActive;
    bool paramsChanged;
    EffectPassArray<ImageSpaceEffect> effectList;
    EffectPassArray<ImageSpaceEffectParam> effectParamList;
};


// src: RTTI. Each owned pass releases its parameter block before the base effect is destroyed.
ImageSpaceEffectScalableAmbientObscuranceCS::~ImageSpaceEffectScalableAmbientObscuranceCS() {
    if (effectParamList.data[0]) {
        delete effectParamList.data[0];
        effectParamList.setAt(0, 0);
    }
    for (unsigned i = 1; i < 5; ++i) {
        if (effectParamList.data[i]) {
            delete effectParamList.data[i];
            effectParamList.setAt(i, 0);
        }
    }
    if (effectParamList.data[5]) {
        delete effectParamList.data[5];
        effectParamList.setAt(5, 0);
    }
    if (effectParamList.data[6]) {
        delete effectParamList.data[6];
        effectParamList.setAt(6, 0);
    }
    if (effectParamList.data[7]) {
        delete effectParamList.data[7];
        effectParamList.setAt(7, 0);
    }
    if (effectParamList.data[8]) {
        delete effectParamList.data[8];
        effectParamList.setAt(8, 0);
    }
    if (effectParamList.data[9]) {
        delete effectParamList.data[9];
        effectParamList.setAt(9, 0);
    }
    ImageSpaceEffect_dtor(this);
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_dtor

// @f4 0x14286b320  bsshader/ImageSpaceEffectScalableAmbientObscuranceCS.cpp:206
namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_Setup {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int* state);
void* MemoryManager_Allocate(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass;
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageEffectBase { const void* dispatch; };
struct ImageShader : ShaderBase, ImageEffectBase {
    bool enabled;
    char textureState[0xcf];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
class ImageSpaceManager {
public:
    char managerState[0x18];
    ImageEffectBase** effects;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned index, ShaderPass* pass) {
        if (index >= size) {
            size = static_cast<unsigned short>(index + 1);
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct ImageSpaceTexture;
struct RenderTargets {
    const void* dispatch;
    ImageSpaceTexture** entries;
    unsigned short capacity, size, occupied, growBy;
};
class ImageSpaceEffect {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*);
    char effectState[0x28];
    PassArray passes;
    RenderTargets targets;
};
class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*);
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);

void ImageSpaceEffect_SetEffectCount(ImageSpaceEffect*, unsigned passCount);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(RenderTargets*, unsigned count);
void ImageSpaceEffect_SetEffect(ImageSpaceEffect*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);

static inline ShaderPass* NewShaderPass() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}

class NiTexture;
struct ImageSpaceTexture {
    bool active;
    NiTexture* texture;
    int colorTarget, depthTarget, cubeTarget;
    unsigned filter, addressMode;
    bool external;
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    ImageSpaceTexture() : active(false), texture(0), colorTarget(-1), depthTarget(-1), cubeTarget(-1),
                     filter(0), addressMode(0), external(false) {}
};
void ImageSpaceEffect_SetTexture(ImageSpaceEffect*, unsigned, ImageSpaceTexture*, unsigned);
void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture*, int);
void ImageSpaceTexture_SetTextureDepthBuffer(ImageSpaceTexture*, int);
void ImageSpaceTexture_SetClampMode(ImageSpaceTexture*, unsigned);
void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture*, unsigned);
void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffect*, unsigned, unsigned, unsigned);
void ImageSpaceEffect_SetEffectInputs_4(ImageSpaceEffect*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void ImageSpaceEffect_SetEffect_3(ImageSpaceEffect*, unsigned, ImageEffectBase&, ShaderPass*, unsigned, unsigned, unsigned);
void ImageSpaceEffect_SetEffect_2(ImageSpaceEffect*, unsigned, ImageEffectBase&, ShaderPass*, unsigned, unsigned);

// src: PC_PDB_2019 0x14286b320
// Configures render targets, mip chain textures, and compute shader passes for
// scalable ambient obscurance.
void ImageSpaceEffectScalableAmbientObscuranceCS::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*) {
    ImageSpaceEffect_SetEffectCount(this, 10);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&targets, 18);
    {
        ImageSpaceEffect_SetTexture(this, 5, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = targets.entries[5];
        ImageSpaceTexture_SetTextureRenderTarget(target, 40);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    // Mip chain: texture slots 6..10 render into consecutive targets starting at 41.
    // Q14: the slot counter separate from the loop counter and the 64-bit target id
    // with a 32-bit increment are shaped for the bytes; the plain form
    // (one counter i, target 35 + i) compiles to a strength-reduced array pointer.
    unsigned slot = 6;
    unsigned __int64 targetId = 41;
    for (unsigned i = 6; i < 11; ++i, ++slot, targetId = static_cast<unsigned>(targetId + 1)) {
        ImageSpaceEffect_SetTexture(this, slot, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = targets.entries[slot];
        ImageSpaceTexture_SetTextureRenderTarget(target, static_cast<int>(targetId));
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(this, 11, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = targets.entries[11];
        ImageSpaceTexture_SetTextureRenderTarget(target, 52);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(this, 14, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = targets.entries[14];
        ImageSpaceTexture_SetTextureRenderTarget(target, 55);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(this, 12, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = targets.entries[12];
        ImageSpaceTexture_SetTextureRenderTarget(target, 53);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(this, 15, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = targets.entries[15];
        ImageSpaceTexture_SetTextureRenderTarget(target, 56);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(this, 13, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = targets.entries[13];
        ImageSpaceTexture_SetTextureRenderTarget(target, 54);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(this, 16, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = targets.entries[16];
        ImageSpaceTexture_SetTextureRenderTarget(target, 57);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(this, 2, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = targets.entries[2];
        ImageSpaceTexture_SetTextureDepthBuffer(target, 1);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(this, 3, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = targets.entries[3];
        ImageSpaceTexture_SetTextureRenderTarget(target, 27);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(this, 4, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = targets.entries[4];
        ImageSpaceTexture_SetTextureRenderTarget(target, 32);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(this, 17, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = targets.entries[17];
        ImageSpaceTexture_SetTextureRenderTarget(target, 39);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }

    ShaderPass* pass = NewShaderPass();
    ImageShader* shader = static_cast<ImageShader*>(apManager->effects[184]);
    shader->enabled = true;
    passes.SetAt(0, pass);
    ImageSpaceEffect_SetEffectInputs(this, 0, 2, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect_3(this, 0, *shader, pass, 6, 7, 8);
    // Each downsample pass reads the previous output and writes the next two textures.
    unsigned tex = 9;
    for (unsigned i = 1; i < 5; ++i) {
        pass = NewShaderPass();
        shader = static_cast<ImageShader*>(apManager->effects[185]);
        shader->enabled = true;
        passes.SetAt(i, pass);
        ImageSpaceEffect_SetEffectInputs(this, i, tex - 1, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect_2(this, i, *shader, pass, tex, tex + 1);
        tex += 2;
    }
    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(apManager->effects[186]);
    shader->enabled = true;
    passes.SetAt(5, pass);
    ImageSpaceEffect_SetEffectInputs_4(this, 5, 5, 3, 15, 4, BSGraphics::TEXTURE_FILTER_MODE_TRILERP, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    ImageSpaceEffect_SetEffect(this, 5, *shader, pass, 14);
    pass = NewShaderPass();
    shader->enabled = true;
    passes.SetAt(6, pass);
    ImageSpaceEffect_SetEffectInputs_4(this, 6, 5, 3, 14, 4, BSGraphics::TEXTURE_FILTER_MODE_TRILERP, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    ImageSpaceEffect_SetEffect(this, 6, *shader, pass, 15);
    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(apManager->effects[187]);
    shader->enabled = true;
    passes.SetAt(7, pass);
    ImageSpaceEffect_SetEffectInputs(this, 7, 14, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(this, 7, *shader, pass, 16);
    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(apManager->effects[187]);
    shader->enabled = true;
    passes.SetAt(8, pass);
    ImageSpaceEffect_SetEffectInputs(this, 8, 15, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(this, 8, *shader, pass, 16);
    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(apManager->effects[188]);
    shader->enabled = true;
    passes.SetAt(9, pass);
    ImageSpaceEffect_SetEffectInputs(this, 9, 16, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(this, 9, *shader, pass, 17);
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_Setup

// @f4 0x14286c140  bsshader/ImageSpaceEffectScalableAmbientObscuranceCS.cpp:387
namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_UpdateParams {
class NiTimeController;
class NiNode;


template <class T> class NiTMallocInterface;
template <class T> class NiTNewInterface;
template <class T, class Allocator> class NiTArray {
public:
  virtual ~NiTArray();
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
  T &operator[](unsigned index) { return m_pBase[index]; }
};
template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T>> {};
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

class ImageSpaceEffectParam {
public:
  virtual ~ImageSpaceEffectParam();
};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
  unsigned iFiltermode;
  bool bClear;
  NiColorA fClearColor;
  bool bStencil;
  unsigned eDepthStencilStencilMode, uiStencilTestRef;
  float fDOFBlurRadius;
  float *pfVertexConstantGroup;
  int iVSize;
  float *pfPixelConstantGroup;
  int iPSize;
  NiTObjectArray<NiPointer<NiTexture>> pInputTextures;
  NiTPrimitiveArray<unsigned> pInputFilterModes;
  unsigned uiDispatchX, uiDispatchY, uiSlice;
};

class ImageSpaceEffect {
public:
  class EffectInput;
  virtual bool UpdateParams(ImageSpaceEffectParam *);
  bool bIsActive, bParamsChanged;
  NiTPrimitiveArray<ImageSpaceEffect *> pEffectList;
  NiTPrimitiveArray<ImageSpaceEffectParam *> pEffectParamList;
  NiTPrimitiveArray<ImageSpaceTexture *> pTextures, pVSTextures;
  NiTPrimitiveArray<EffectInput *> pEffectInputs;
  NiTPrimitiveArray<int *> pEffectOutput;
  bool bIsComputeShader;
  unsigned iNbOutput;
  bool bUseDynamicResolution;

  ImageSpaceShaderParam *Shader(unsigned index) {
    return static_cast<ImageSpaceShaderParam *>(pEffectParamList[index]);
  }
};

class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect {
public:
  struct ISSAORawAOCS_CB {
    float ProgInfos[4], SSAOInfos[4], ScreenInfos[4], DynamicResolutionInfo[4];
  } RawAOData;
  struct ISSAOCameraZAndMipsCS_CB {
    float ClipInfos[4];
  } CameraZAndMipsData;
  struct ISAOBlurCS_CB {
    float ScreenInfos[4];
  } BlurData;
  int m_CurrentFrame;
  bool EditorMode;
  float previousDynamicWidthRatio, previousDynamicHeightRatio;
  bool DepthBufferRendering, AOEnabled;
  virtual bool UpdateParams(ImageSpaceEffectParam *);
};

extern NiCamera *BSShaderManager_spCamera;
extern unsigned int BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth, BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
namespace BSShaderRenderTargets {
unsigned int GetSAOZMipCount();
}
extern const unsigned int maxEffect[];
namespace BSRandom {
float Float(float aMin, float aMax);
}
extern bool ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled;
extern float ImageSpaceEffectScalableAmbientObscurance_fRadius, ImageSpaceEffectScalableAmbientObscurance_fBias, ImageSpaceEffectScalableAmbientObscurance_fIntensity;

// src: PC_PDB_2019 0x14286c140
bool ImageSpaceEffectScalableAmbientObscuranceCS::UpdateParams(
    ImageSpaceEffectParam *) {
  const NiFrustum &frustum = BSShaderManager_spCamera->m_kViewFrustum;
  float projX = 2.0f / (frustum.m_fRight - frustum.m_fLeft);
  float projY = 2.0f / (frustum.m_fTop - frustum.m_fBottom);
  float scaleX = BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
  float scaleY = BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
  float viewWidth = BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth * scaleX;
  float viewHeight = BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight * scaleY;
  unsigned int width = static_cast<unsigned int>(viewWidth);
  unsigned int height = static_cast<unsigned int>(viewHeight);
  // Halving an unsigned dimension puts it within the signed viewport range.
  const size_t halfHeight = static_cast<int>(height >> 1);
  const size_t halfWidth = static_cast<int>(width >> 1);
  const unsigned int eighthWidth = width >> 3;
  const unsigned int eighthHeight = height >> 3;

  const float nearClip = frustum.m_fNear;
  const float farClip = frustum.m_fFar;
  ImageSpaceShaderParam *first = Shader(0);
  CameraZAndMipsData.ClipInfos[0] = nearClip * farClip;
  CameraZAndMipsData.ClipInfos[1] = nearClip - farClip;
  CameraZAndMipsData.ClipInfos[2] = farClip;
  CameraZAndMipsData.ClipInfos[3] = 0.0f;
  first->uiDispatchX = static_cast<unsigned>(halfWidth + 7) / 8;
  first->uiDispatchY = static_cast<unsigned>(halfHeight + 7) / 8;

  const unsigned int end =
      maxEffect[BSShaderRenderTargets::GetSAOZMipCount() - 1] + 1;
  for (unsigned int i = 1; i < end; ++i) {
    unsigned int shift = (i - 1) * 2;
    ImageSpaceShaderParam *pass = Shader(i);
    pass->uiDispatchX = ((eighthWidth >> shift) + 7) / 8;
    pass->uiDispatchY = ((eighthHeight >> shift) + 7) / 8;
  }

  const float rotation = BSRandom::Float(0.0f, 3.14159265f);
  if (ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled) {
    width = static_cast<unsigned>(halfWidth);
    height = static_cast<unsigned>(halfHeight);
    viewWidth *= 0.5f;
    viewHeight *= 0.5f;
  }

  ImageSpaceShaderParam *obscurance = Shader(m_CurrentFrame ? 6 : 5);
  RawAOData.ProgInfos[0] = -2.0f / (width * projX);
  RawAOData.ProgInfos[1] = -2.0f / (height * projY);
  RawAOData.ProgInfos[2] = 1.0f / projX;
  RawAOData.ProgInfos[3] = 1.0f / projY;
  RawAOData.SSAOInfos[0] = rotation;
  RawAOData.SSAOInfos[1] = ImageSpaceEffectScalableAmbientObscurance_fRadius;
  RawAOData.SSAOInfos[2] = ImageSpaceEffectScalableAmbientObscurance_fBias;
  RawAOData.SSAOInfos[3] = ImageSpaceEffectScalableAmbientObscurance_fIntensity;
  RawAOData.ScreenInfos[0] = viewWidth;
  RawAOData.ScreenInfos[1] = viewHeight;
  RawAOData.ScreenInfos[2] = 1.0f / viewWidth;
  RawAOData.ScreenInfos[3] = 1.0f / viewHeight;
  RawAOData.DynamicResolutionInfo[0] = scaleX;
  RawAOData.DynamicResolutionInfo[1] = scaleY;
  RawAOData.DynamicResolutionInfo[2] = previousDynamicWidthRatio / scaleX;
  RawAOData.DynamicResolutionInfo[3] = previousDynamicHeightRatio / scaleY;
  obscurance->uiDispatchX = (width + 15) / 16;
  obscurance->uiDispatchY = (height + 15) / 16;

  ImageSpaceShaderParam *horizontal = Shader(m_CurrentFrame ? 8 : 7);
  BlurData.ScreenInfos[0] = static_cast<float>(width);
  BlurData.ScreenInfos[1] = static_cast<float>(height);
  BlurData.ScreenInfos[2] = 1.0f / width;
  BlurData.ScreenInfos[3] = 1.0f / height;
  horizontal->uiDispatchX = width / 960 + (width % 960 != 0);
  horizontal->uiDispatchY = height;
  ImageSpaceShaderParam *vertical = Shader(9);
  vertical->uiDispatchX = width;
  vertical->uiDispatchY = height / 540 + (height % 540 != 0);
  return true;
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_UpdateParams

// @f4 0x14286c540  bsshader/ImageSpaceEffectScalableAmbientObscuranceCS.cpp:75
struct Object {
    char pad00[8];
    bool visible;     // 08
    char pad09[0x117];
    bool forced;      // 120
    bool toggled;     // 121
};

// Flips the toggle and updates visibility (visible when forced or toggled).
void ImageSpaceEffectScalableAmbientObscuranceCS_ToggleSAO(Object* object)
{
    bool toggled = !object->toggled;
    object->toggled = toggled;
    if (object->forced || toggled) {
        object->visible = true;
    } else {
        object->visible = toggled;
    }
}

// @f4 0x14286c570  bsshader/ImageSpaceEffectScalableAmbientObscuranceCS.cpp:831
namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_UpdateComputeShaderParam {
class BSGraphicsRenderer;
extern BSGraphicsRenderer BSGraphics_gRenderer;  // the renderer

void BSGraphics_Renderer_SetComputeConstants(BSGraphicsRenderer* renderer, const void* data, uint32_t size);  // uploads shader constants

// src: RTTI (.?AVImageSpaceEffectScalableAmbientObscuranceCS@@); fields from this function
class ImageSpaceEffectScalableAmbientObscuranceCS {
public:
    virtual ~ImageSpaceEffectScalableAmbientObscuranceCS();

    void* unk08;
    void* unk10;
    void* pEffectList_m_pBase;
    void* unk20;
    void* unk28;
    void* pEffectParamList_m_pBase;
    void* unk38;
    void* unk40;
    void* pTextures_m_pBase;
    void* unk50;
    void* unk58;
    void* pVSTextures_m_pBase;
    void* unk68;
    void* unk70;
    void* pEffectInputs_m_pBase;
    void* unk80;
    void* unk88;
    void* pEffectOutput_m_pBase;
    void* unk98;
    void* unkA0;
    void* unkA8;
    float projection[16];   // B0
    float parameters[4];    // F0
    float viewParams[4];    // 100
};

// src: RTTI (slot 7 of ImageSpaceEffectScalableAmbientObscuranceCS's vtable) and a reasoned name. Hands the constants
// the given compute pass reads to the renderer: the parameters (passes 0-4), the projection (5-6) or the view
// parameters (7-9).
void SetupPassConstants(ImageSpaceEffectScalableAmbientObscuranceCS* effect, uint32_t aEffect)
{
    switch (aEffect) {
    case 5:
    case 6:
        BSGraphics_Renderer_SetComputeConstants(&BSGraphics_gRenderer, effect->projection, 0x40);
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        BSGraphics_Renderer_SetComputeConstants(&BSGraphics_gRenderer, effect->parameters, 0x10);
        break;
    case 7:
    case 8:
    case 9:
        BSGraphics_Renderer_SetComputeConstants(&BSGraphics_gRenderer, effect->viewParams, 0x10);
        break;
    }
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_UpdateComputeShaderParam

// @f4 0x14286c920  bsshader/ImageSpaceEffectScalableAmbientObscuranceCS.cpp:143
namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_ActivateEditorMode {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int* state);
void* MemoryManager_Allocate(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass;
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageEffectBase { const void* dispatch; };
struct ImageShader : ShaderBase, ImageEffectBase {
    bool active;
    char effectState[0x9f];
    bool enabled;
    char textureState[0x2f];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageManager {
    char managerState[0x18];
    ImageEffectBase** effects;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct RenderTargets {
    const void* dispatch;
    void** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageSpaceEffectScalableAmbientObscuranceCS {
    char effectState[0x30];
    PassArray passes;
    RenderTargets pTextures;
    char setupState[0xbc];
    bool EditorMode;
    void ActivateEditorMode();
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);
void ImageSpaceEffect_SetEffect(ImageSpaceEffectScalableAmbientObscuranceCS*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);

static inline ShaderPass* NewShaderPass() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}

extern ImageManager* ImageSpaceManager_pInstance;
void ImageSpaceEffect_SetEffectInputs_4(ImageSpaceEffectScalableAmbientObscuranceCS*, unsigned pass, unsigned inputs, unsigned input0, unsigned input1,
                   unsigned input2, unsigned input3, unsigned input4, unsigned mode, unsigned flags);
void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffectScalableAmbientObscuranceCS*, unsigned pass, unsigned target, unsigned flags);

extern float ImageSpaceEffectScalableAmbientObscurance_fBias;

void ImageSpaceEffectScalableAmbientObscuranceCS::ActivateEditorMode()
{
    if (EditorMode) return;
    ShaderPass* pass = NewShaderPass();
    ImageShader* shader = static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[186]);
    shader->active = true;
    passes.SetAt(5, pass);
    ImageSpaceEffect_SetEffectInputs_4(this, 5, 5, 3, 15, 4, BSGraphics::TEXTURE_FILTER_MODE_TRILERP, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    ImageSpaceEffect_SetEffect(this, 5, *shader, pass, 14);

    pass = NewShaderPass();
    shader->active = true;
    passes.SetAt(6, pass);
    ImageSpaceEffect_SetEffectInputs_4(this, 6, 5, 3, 14, 4, BSGraphics::TEXTURE_FILTER_MODE_TRILERP, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    ImageSpaceEffect_SetEffect(this, 6, *shader, pass, 15);

    pass = NewShaderPass();
    ImageEffectBase* const& entry = ImageSpaceManager_pInstance->effects[187];
    shader = static_cast<ImageShader*>(entry);
    shader->active = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    passes.SetAt(7, pass);
    ImageSpaceEffect_SetEffectInputs(this, 7, 14, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(this, 7, *shader, pass, 16);

    pass = NewShaderPass();
    ImageEffectBase* const& entry2 = ImageSpaceManager_pInstance->effects[187];
    shader = static_cast<ImageShader*>(entry2);
    shader->active = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    passes.SetAt(8, pass);
    ImageSpaceEffect_SetEffectInputs(this, 8, 15, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(this, 8, *shader, pass, 16);

    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[188]);
    shader->active = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    passes.SetAt(9, pass);
    ImageSpaceEffect_SetEffectInputs(this, 9, 16, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(this, 9, *shader, pass, 17);
    ImageSpaceEffectScalableAmbientObscurance_fBias = 5.0f;
    EditorMode = true;
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_ActivateEditorMode

// @f4 0x14286ceb0  bsshader/ImageSpaceEffectScalableAmbientObscuranceCS.cpp:542
namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_ActivateDownsample2X {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int* state);
void* MemoryManager_Allocate(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass;
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageEffectBase { const void* dispatch; };
struct ImageShader : ShaderBase, ImageEffectBase {
    bool active;
    char effectState[0x9f];
    bool enabled;
    char textureState[0x2f];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageManager {
    char managerState[0x18];
    ImageEffectBase** effects;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct RenderTargets {
    const void* dispatch;
    void** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageSpaceEffectScalableAmbientObscuranceCS {
    char effectState[0x30];
    PassArray passes;
    RenderTargets pTextures;
    void ActivateDownsample2X();
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);
void ImageSpaceEffect_SetEffect(ImageSpaceEffectScalableAmbientObscuranceCS*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);

static inline ShaderPass* NewShaderPass() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}

extern ImageManager* ImageSpaceManager_pInstance;
void ImageSpaceEffect_SetEffectInputs_4(ImageSpaceEffectScalableAmbientObscuranceCS*, unsigned pass, unsigned inputs, unsigned input0, unsigned input1,
                   unsigned input2, unsigned input3, unsigned input4, unsigned mode, unsigned flags);
void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffectScalableAmbientObscuranceCS*, unsigned pass, unsigned target, unsigned flags);

void ImageSpaceEffectScalableAmbientObscuranceCS::ActivateDownsample2X()
{
    ShaderPass* pass = passes.entries[5];
    ImageShader* shader = static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[178]);
    shader->active = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    passes.SetAt(5, pass);
    ImageSpaceEffect_SetEffectInputs_4(this, 5, 5, 3, 15, 4, BSGraphics::TEXTURE_FILTER_MODE_TRILERP, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    ImageSpaceEffect_SetEffect(this, 5, *shader, pass, 14);

    pass = passes.entries[6];
    shader->active = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    passes.SetAt(6, pass);
    ImageSpaceEffect_SetEffectInputs_4(this, 6, 5, 3, 14, 4, BSGraphics::TEXTURE_FILTER_MODE_TRILERP, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    ImageSpaceEffect_SetEffect(this, 6, *shader, pass, 15);

    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[187]);
    shader->active = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    passes.SetAt(7, pass);
    ImageSpaceEffect_SetEffectInputs(this, 7, 14, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(this, 7, *shader, pass, 16);

    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[187]);
    shader->active = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    passes.SetAt(8, pass);
    ImageSpaceEffect_SetEffectInputs(this, 8, 15, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(this, 8, *shader, pass, 16);

    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[188]);
    shader->active = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    passes.SetAt(9, pass);
    ImageSpaceEffect_SetEffectInputs(this, 9, 16, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(this, 9, *shader, pass, 17);
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_ActivateDownsample2X

// @f4 0x14286d3b0  bsshader/ImageSpaceEffectScalableAmbientObscuranceCS.cpp:593
namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_ActivateFullResolution {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int* state);
void* MemoryManager_Allocate(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass;
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageEffectBase { const void* dispatch; };
struct ImageShader : ShaderBase, ImageEffectBase {
    bool active;
    char effectState[0x9f];
    bool enabled;
    char textureState[0x2f];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageManager {
    char managerState[0x18];
    ImageEffectBase** effects;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct RenderTargets {
    const void* dispatch;
    void** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageSpaceEffectScalableAmbientObscuranceCS {
    char effectState[0x30];
    PassArray passes;
    RenderTargets pTextures;
    void ActivateFullResolution();
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);
void ImageSpaceEffect_SetEffect(ImageSpaceEffectScalableAmbientObscuranceCS*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);

static inline ShaderPass* NewShaderPass() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}

extern ImageManager* ImageSpaceManager_pInstance;
void ImageSpaceEffect_SetEffectInputs_4(ImageSpaceEffectScalableAmbientObscuranceCS*, unsigned pass, unsigned inputs, unsigned input0, unsigned input1,
                   unsigned input2, unsigned input3, unsigned input4, unsigned mode, unsigned flags);
void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffectScalableAmbientObscuranceCS*, unsigned pass, unsigned target, unsigned flags);

void ImageSpaceEffectScalableAmbientObscuranceCS::ActivateFullResolution()
{
    ShaderPass* pass = passes.entries[5];
    ImageShader* shader = static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[178]);
    shader->active = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    passes.SetAt(5, pass);
    ImageSpaceEffect_SetEffectInputs_4(this, 5, 5, 3, 12, 4, BSGraphics::TEXTURE_FILTER_MODE_TRILERP, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    ImageSpaceEffect_SetEffect(this, 5, *shader, pass, 11);

    pass = passes.entries[6];
    shader->active = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    passes.SetAt(6, pass);
    ImageSpaceEffect_SetEffectInputs_4(this, 6, 5, 3, 11, 4, BSGraphics::TEXTURE_FILTER_MODE_TRILERP, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    ImageSpaceEffect_SetEffect(this, 6, *shader, pass, 12);

    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[187]);
    shader->active = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    passes.SetAt(7, pass);
    ImageSpaceEffect_SetEffectInputs(this, 7, 11, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(this, 7, *shader, pass, 13);

    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[187]);
    shader->active = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    passes.SetAt(8, pass);
    ImageSpaceEffect_SetEffectInputs(this, 8, 12, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(this, 8, *shader, pass, 13);

    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[188]);
    shader->active = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    passes.SetAt(9, pass);
    ImageSpaceEffect_SetEffectInputs(this, 9, 13, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(this, 9, *shader, pass, 0);
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_ActivateFullResolution

// @f4 0x14286d8a0  bsshader/ImageSpaceEffectScalableAmbientObscuranceCS.cpp:50
extern uint8_t ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync;

void ImageSpaceEffectScalableAmbientObscuranceCS_Init()
{
    ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync = 0;
}

// @f4 0x14286d8b0  bsshader/ImageSpaceEffect.h:51
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* ImageSpaceEffect_EffectDesc_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}

// @f4 0x14286d8d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectScalableAmbientObscuranceCS_dtor(void*, int);

void* ImageSpaceEffectScalableAmbientObscuranceCS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectScalableAmbientObscuranceCS_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
