// Functions of bsshader/ImageSpaceEffectTemporalAA in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "shared/NiTPrimitiveArray.h"
#include "shared/ImageSpaceEffectParam.h"
#include "types/IUnknown.h"
#include "types/ID3D11Resource.h"
#include "types/ID3D11View.h"
#include "types/NV_GET_CURRENT_SLI_STATE.h"
#include "types/BSTriShape.h"
#include "types/ImageSpaceTexture.h"

// @f4 0x142874940  bsshader/ImageSpaceEffectTemporalAA.cpp:302




// NVAPI (nvapi.h declarations, only what this unit uses)
struct NVDX_ObjectHandle__;
typedef NVDX_ObjectHandle__* NVDX_ObjectHandle;


extern "C" {
int NvAPI_D3D_GetCurrentSLIState(IUnknown* pDevice, NV_GET_CURRENT_SLI_STATE* pSliState);
int NvAPI_D3D_GetObjectHandleForResource(IUnknown* pDevice, IUnknown* pResource, NVDX_ObjectHandle* pHandle);
int NvAPI_D3D_BeginResourceRendering(IUnknown* pDeviceOrContext, NVDX_ObjectHandle obj, unsigned int Flags);
int NvAPI_D3D_EndResourceRendering(IUnknown* pDeviceOrContext, NVDX_ObjectHandle obj, unsigned int Flags);
}

namespace BSGraphics {
    // A depth-stencil target's platform objects (48 bytes).  Reasoned layout.
    struct DepthStencilTarget {
        ID3D11View* pView;
        uint8_t unk08[0x30 - 0x08];
    };

    // src: PC_PDB_2019 (class name)
    class RenderTargetManager;
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;   // the render-target manager
// RenderTargetManager::GetPlatformTargetFromDepthStencilTarget (bound in the shared symbol map)
uint32_t BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(BSGraphics::RenderTargetManager* apManager, uint32_t auiTarget);
extern BSGraphics::DepthStencilTarget BSGraphics_gRenderer_Data_pRenderTargetsA_0_pRTView[];  // the renderer's depth-stencil targets
extern IUnknown* BSGraphics_gRenderer_Data_pDevice;                         // the D3D device
extern bool BSGraphics_gRenderer_Data_bNVAPIEnabled;                              // NVIDIA SLI is available
extern uint32_t ImageSpaceEffectTemporalAA_MaskS;                               // anti-aliasing mode
extern bool ImageSpaceEffectTemporalAA_HandleSceneChangeS;                              // reset the temporal history this frame
extern uint32_t BSGraphics_gState_iCurrentFrameOffset;                               // temporal frame parity


// src: PC_PDB_2019 (class name)

// An ImageSpaceTexture target getter (bound in the shared symbol map)
uint32_t ImageSpaceTexture_GetRenderTarget(ImageSpaceTexture* texture);


// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
};

// src: PC_PDB_2019 (class name).  Virtual slot names past Render are reasoned.
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
    virtual void Setup(void* apManager, ImageSpaceEffectParam* apParam);
    virtual void Shutdown();
    virtual void Unk04();
    virtual void BorrowTextures(ImageSpaceEffectParam* apParam);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam();
    virtual void IsActive();
    virtual void SetRenderStates(ImageSpaceEffectParam* apParam);
    virtual void SetShaderParam(ImageSpaceShaderParam* apParam);
    virtual void RestoreShaderParam(ImageSpaceShaderParam* apParam);

    void AcquireRenderTargets();
    void ReleaseRenderTargets();
    void ApplyEffectTextures(int aiIndex);

    uint8_t unk08[0x10 - 0x08];
    NiTPrimitiveArray<ImageSpaceEffect*> kEffects;
    NiTPrimitiveArray<ImageSpaceShaderParam*> kEffectParams;
    NiTPrimitiveArray<ImageSpaceTexture*> kTextures;
    uint8_t unk58[0x88 - 0x58];
    NiTPrimitiveArray<uint32_t*> kEffectInputs;      // per pass: the texture indices it reads
    uint8_t unkA0[0xb0 - 0xa0];
};

// src: PC_PDB_2019 (class layout)
class ImageSpaceEffectTemporalAA : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);

    float PreviousInvTexSizeX;
    float PreviousInvTexSizeY;
    float PreviousDynamicWidthRatio;
    float PreviousDynamicHeightRatio;
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x142874940
void ImageSpaceEffectTemporalAA::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    {
    ScopedMemoryContext context(31);

    BorrowTextures(apParam);
    AcquireRenderTargets();

    // Each anti-aliasing mode has its own pair of passes; a history reset uses the last pair.
    uint32_t uiTechnique;
    switch (ImageSpaceEffectTemporalAA_MaskS) {
    case 0:
        uiTechnique = 0;
        break;
    case 1:
        uiTechnique = 2;
        break;
    case 2:
        uiTechnique = 2;
        break;
    case 3:
    case 4:
        uiTechnique = 4;
        break;
    default:
        uiTechnique = 0;
        break;
    }
    if (ImageSpaceEffectTemporalAA_HandleSceneChangeS == true) {
        uiTechnique = 4;
    }
    const uint32_t uiPass = BSGraphics_gState_iCurrentFrameOffset + uiTechnique;

    ApplyEffectTextures(uiPass);
    SetRenderStates(apParam);
    ImageSpaceShaderParam* param = kEffectParams.m_pBase[uiPass];
    SetShaderParam(param);
    ImageSpaceEffect* shader = kEffects.m_pBase[uiPass];

    // Under SLI, tell the driver the depth target is rendered this frame.
    NVDX_ObjectHandle nvHandle = nullptr;
    ID3D11Resource* pTAATexture = nullptr;
    if (BSGraphics_gRenderer_Data_bNVAPIEnabled) {
        NV_GET_CURRENT_SLI_STATE sliState;
        sliState.version = 0x1001c;
        NvAPI_D3D_GetCurrentSLIState(BSGraphics_gRenderer_Data_pDevice, &sliState);
        if (sliState.numAFRGroups > 1) {
            const uint32_t uiTarget = ImageSpaceTexture_GetRenderTarget(kTextures.GetAt(*kEffectInputs.GetAt(uiPass)));
            const uint32_t uiPlatform = BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(&BSGraphics_gRenderTargetManager, uiTarget);
            BSGraphics_gRenderer_Data_pRenderTargetsA_0_pRTView[uiPlatform].pView->GetResource(&pTAATexture);
            NvAPI_D3D_GetObjectHandleForResource(BSGraphics_gRenderer_Data_pDevice, pTAATexture, &nvHandle);
            NvAPI_D3D_BeginResourceRendering(BSGraphics_gRenderer_Data_pDevice, nvHandle, 1);
        }
    }

    shader->Render(apGeometry, param);

    if (nvHandle) {
        NvAPI_D3D_EndResourceRendering(BSGraphics_gRenderer_Data_pDevice, nvHandle, 0);
        pTAATexture->Release();
    }

    RestoreShaderParam(param);
    ReleaseRenderTargets();
    ReturnTextures();

    }
    ImageSpaceEffectTemporalAA_HandleSceneChangeS = false;
}

// @f4 0x142c0a6f0
// src: PC_PDB_2019 0x142b4d5f0: fTAAHighFreq. One definition, two functions: its dynamic initializer 0x142b4d5f0 and its atexit
// destructor 0x142c0a6f0.
SettingT<INISettingCollection> fTAAHighFreq("fTAAHighFreq:Display", 0.8f);

// @f4 0x142c0a730
// src: PC_PDB_2019 0x142b4d660: fTAALowFreq. One definition, two functions: its dynamic initializer 0x142b4d660 and its atexit
// destructor 0x142c0a730.
SettingT<INISettingCollection> fTAALowFreq("fTAALowFreq:Display", 0.5f);

// @f4 0x142c0a770
// src: PC_PDB_2019 0x142b4d6d0: fTAAPostOverlay. One definition, two functions: its dynamic initializer 0x142b4d6d0 and its atexit
// destructor 0x142c0a770.
SettingT<INISettingCollection> fTAAPostOverlay("fTAAPostOverlay:Display", 0.21f);

// @f4 0x142c0a7b0
// src: PC_PDB_2019 0x142b4d740: fTAAPostSharpen. One definition, two functions: its dynamic initializer 0x142b4d740 and its atexit
// destructor 0x142c0a7b0.
SettingT<INISettingCollection> fTAAPostSharpen("fTAAPostSharpen:Display", 0.21f);

// @f4 0x142c0a7f0
// src: PC_PDB_2019 0x142b4d7b0: fTAASharpness. One definition, two functions: its dynamic initializer 0x142b4d7b0 and its atexit
// destructor 0x142c0a7f0.
SettingT<INISettingCollection> fTAASharpness("fTAASharpen:Display", 1.0f);
