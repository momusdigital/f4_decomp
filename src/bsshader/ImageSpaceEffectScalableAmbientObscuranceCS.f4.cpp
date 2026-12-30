// Functions of bsshader/ImageSpaceEffectScalableAmbientObscuranceCS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "shared/ImageSpaceEffectParam.h"
#include "types/BSTriShape.h"
#include "types/ImageSpaceTexture.h"
#include "types/ImageSpaceManager.h"
#include "types/IUnknown.h"
#include "types/ID3D11Device.h"
#include "types/ID3D11DeviceChild.h"
#include "types/ID3D11Resource.h"
#include "types/ID3D11View.h"
#include "types/ID3D11ShaderResourceView.h"
#include "types/NV_GET_CURRENT_SLI_STATE.h"

// @f4 0x14286c600  bsshader/ImageSpaceEffectScalableAmbientObscuranceCS.cpp:648
namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_Render {

template <class T> struct NiTPrimitiveArray {
  virtual ~NiTPrimitiveArray();
  T &GetAt(unsigned index) const { return data[index]; }
  T *data;
  unsigned short capacity, end, count, growBy;
};
class ImageSpaceEffect {
public:
  struct EffectInput {
    int index, mode;
  };
  virtual ~ImageSpaceEffect();
  virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
  struct EffectDesc {
    unsigned startEffect, endEffect;
    ImageSpaceEffect *effect;
    void *inputs;
    void *outputs;
  };
  void AcquireRenderTargets();
  void ApplyEffectTextures(int);
  void ReleaseRenderTargets();
  virtual void Dispatch(ImageSpaceEffectParam *, bool, unsigned, EffectDesc *);
  virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
  virtual void Shutdown();
  virtual void BorrowTextures(ImageSpaceEffectParam *);
  virtual void ReturnTextures();
  virtual void UpdateComputeShaderParam(unsigned);
  virtual bool IsActive();
  virtual bool UpdateParams(ImageSpaceEffectParam *);
  virtual bool SetRenderStates(ImageSpaceEffectParam *);
  virtual bool RestoreRenderStates(ImageSpaceEffectParam *);

  ImageSpaceTexture *GetOutputTexture(unsigned pass, unsigned slot) const {
    int *outputs = pEffectOutput.GetAt(pass);
    return pTextures.GetAt(outputs[slot]);
  }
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
typedef struct NvResourceHandle__ *NvResourceHandle;
extern "C" int NvAPI_D3D_GetCurrentSLIState(IUnknown *,
                                            NV_GET_CURRENT_SLI_STATE *);
extern "C" int NvAPI_D3D_GetObjectHandleForResource(IUnknown *,
                                                    ID3D11Resource *,
                                                    NvResourceHandle *);
extern "C" int NvAPI_D3D_BeginResourceRendering(IUnknown *, NvResourceHandle,
                                                unsigned);
extern "C" int NvAPI_D3D_EndResourceRendering(IUnknown *, NvResourceHandle,
                                              unsigned);

extern int ImageSpaceTexture_GetRenderTarget(const ImageSpaceTexture *);
namespace BSShaderRenderTargets {
unsigned GetSAOZMipCount();
}
namespace BSGraphics {
class RenderTargetManager;
}
extern unsigned BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(BSGraphics::RenderTargetManager *, int);
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern bool BSGraphics_gRenderer_Data_bNVAPIEnabled, ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync;
extern ID3D11Device *BSGraphics_gRenderer_Data_pDevice;
struct RenderTargetView {
  ID3D11View *view;
  void *remainingViews[5];
};
extern RenderTargetView BSGraphics_gRenderer_Data_pRenderTargetsA_0_pUAView[];
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryContext {
  unsigned previous;
  explicit ScopedMemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~ScopedMemoryContext() { etMemContextS = previous; }
};
class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect {
public:
  char RawAOData[64], CameraZAndMipsData[16], BlurData[16];
  int m_CurrentFrame;
  bool EditorMode;
  float previousDynamicWidthRatio, previousDynamicHeightRatio;
  bool DepthBufferRendering, AOEnabled;
  virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};

// src: PC_PDB_2019 0x14286c600
void ImageSpaceEffectScalableAmbientObscuranceCS::Render(
    BSTriShape *apGeometry, ImageSpaceEffectParam *apParam) {
  ScopedMemoryContext context(31);
  if (++m_CurrentFrame >= 2)
    m_CurrentFrame = 0;
  BorrowTextures(apParam);
  AcquireRenderTargets();
  EffectDesc effectDesc;
  effectDesc.inputs = 0;
  effectDesc.outputs = 0;
  effectDesc.startEffect = 0;
  effectDesc.endEffect = 9;
  effectDesc.effect = this;
  unsigned count = DepthBufferRendering && !AOEnabled ? 5 : pEffectList.end;
  for (unsigned i = 0; i < count; ++i) {
    if ((i == 6 || i == 8) && m_CurrentFrame == 0)
      continue;
    if ((i == 5 || i == 7) && m_CurrentFrame == 1)
      continue;
    if (i >= 1 && i <= 4 &&
        (i + 1) * 2 >= BSShaderRenderTargets::GetSAOZMipCount())
      continue;
    ApplyEffectTextures(i);
    UpdateParams(apParam);
    ImageSpaceEffectParam *pass = pEffectParamList.data[i];
    SetRenderStates(pass);
    ImageSpaceEffect *effect = pEffectList.data[i];
    if (!effect->bIsComputeShader)
      effect->Render(apGeometry, pass);
    else {
      NvResourceHandle nvHandle = 0;
      ID3D11Resource *pSAOTexture = 0;
      if ((i == 5 || i == 6) && BSGraphics_gRenderer_Data_bNVAPIEnabled) {
        NV_GET_CURRENT_SLI_STATE sliState;
        sliState.version = sizeof(sliState) | 0x10000;
        NvAPI_D3D_GetCurrentSLIState(BSGraphics_gRenderer_Data_pDevice, &sliState);
        if (sliState.numAFRGroups > 1) {
          int target = ImageSpaceTexture_GetRenderTarget(GetOutputTexture(i, 0));
          unsigned platformTarget = BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(&BSGraphics_gRenderTargetManager, target);
          BSGraphics_gRenderer_Data_pRenderTargetsA_0_pUAView[platformTarget].view->GetResource(&pSAOTexture);
          NvAPI_D3D_GetObjectHandleForResource(BSGraphics_gRenderer_Data_pDevice, pSAOTexture,
                                               &nvHandle);
          NvAPI_D3D_BeginResourceRendering(BSGraphics_gRenderer_Data_pDevice, nvHandle, 1);
        }
      }
      effect->Dispatch(pass, ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync, i, &effectDesc);
      if (nvHandle) {
        NvAPI_D3D_EndResourceRendering(BSGraphics_gRenderer_Data_pDevice, nvHandle, 0);
        pSAOTexture->Release();
      }
    }
    RestoreRenderStates(pass);
  }
  ReleaseRenderTargets();
  ReturnTextures();
  previousDynamicWidthRatio = BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
  previousDynamicHeightRatio = BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_Render

// @f4 0x142b4d190  bsshader/ImageSpaceEffectScalableAmbientObscuranceCS.cpp:46
namespace ns_init_bUseAsyncComputeAO {
// src: PC_PDB_2019 0x142b4d190: bUseAsyncComputeAO. One definition, two functions: its dynamic initializer 0x142b4d190 and its atexit
// destructor 0x142c0a3e0.
SettingT<INISettingCollection> bUseAsyncComputeAO("bUseAsyncComputeAO:Display", false);
}   // namespace ns_init_bUseAsyncComputeAO

// @f4 0x142c0a3e0
// src: PC_PDB_2019 0x142b4d190: bUseAsyncComputeAO. One definition, two functions: its dynamic initializer 0x142b4d190 and its atexit
// destructor 0x142c0a3e0.
SettingT<INISettingCollection> bUseAsyncComputeAO("bUseAsyncComputeAO:Display", false);
