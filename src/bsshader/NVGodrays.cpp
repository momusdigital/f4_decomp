// Functions of bsshader/NVGodrays in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <emmintrin.h>
#include "NiTransform.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "shared/NiFrustum.h"
#include "shared/RenderTargetManager.h"
#include "shared/NiColor.h"
#include "types/ID3D11DeviceContext.h"
#include "types/ID3D11ShaderResourceView.h"
#include "types/ID3D11RenderTargetView.h"
#include "enums/BSGraphics.h"

// @f4 0x142878490  bsshader/NVGodrays.cpp:248
namespace ns_NVGodrays_Initialize {
// NVIDIA GameWorks god rays library (import names from the executable).
struct ID3D11Device;
struct GFSDK_GodraysLib_Ctx;
struct gfsdk_new_delete_t;
enum GFSDK_GodraysLib_Status
{
    GFSDK_GodraysLib_Status_Ok = 0
};

__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_OpenDX(unsigned int version, GFSDK_GodraysLib_Ctx** ctx,
                                                                      ID3D11Device* const device, unsigned int flags,
                                                                      gfsdk_new_delete_t* allocator);

// One quality preset, 16 bytes.
struct GodraysQualityPreset
{
    uint32_t values[4];
};

extern bool bNVGodraysEnable_uValue_str;                     // god rays enabled
extern int iNVGodraysQuality_uValue_str;                      // god rays quality
extern ID3D11Device* BSGraphics_gRenderer_Data_pDevice;            // renderer device
extern GFSDK_GodraysLib_Ctx* NVGodrays_godrays_ctx;    // library context
extern GodraysQualityPreset QUALITY_SETTINGS[4];  // presets by quality
extern GodraysQualityPreset* NVGodrays_quality_settings;    // current preset
extern bool NVGodrays_override_disable;
extern bool NVGodrays_use_manual_settings;
extern bool NVGodrays_fog_enabled;
extern uint32_t NVGodrays_debug_mode;
extern float NVGodrays_distance_scale;
extern float NVGodrays_override_near_distance;
extern uint32_t NVGodrays_override_grid_resolution;
extern float NVGodrays_fog_multiscatter;
extern void* NVGodrays_absorption_color;
extern uint32_t NVGodrays_absorption_color_z;
extern const float real_3f800000;
extern const float real_bf800000;
extern const float real_3c23d70a;

// src: reasoned name (opens the NVIDIA god rays library and resets its settings).
void InitGodrays()
{
    if (bNVGodraysEnable_uValue_str) {
        GFSDK_GodraysLib_OpenDX(0x10002, &NVGodrays_godrays_ctx, BSGraphics_gRenderer_Data_pDevice, 0, 0);
        NVGodrays_override_disable = false;
        NVGodrays_use_manual_settings = false;
        NVGodrays_debug_mode = 0;
        NVGodrays_distance_scale = real_3f800000;
        NVGodrays_override_near_distance = real_bf800000;
        NVGodrays_fog_multiscatter = real_3c23d70a;
        NVGodrays_fog_enabled = false;
        NVGodrays_absorption_color = 0;
        NVGodrays_absorption_color_z = 0;
        NVGodrays_override_grid_resolution = 0;
        int quality = iNVGodraysQuality_uValue_str;
        if (quality > 3) {
            quality = 3;
        } else if (quality < 0) {
            quality = 0;
        }
        NVGodrays_quality_settings = &QUALITY_SETTINGS[quality];
    }
}
}   // namespace ns_NVGodrays_Initialize

// @f4 0x142878560  bsshader/NVGodrays.cpp:291
namespace ns_NVGodrays_Shutdown {
extern unsigned char bNVGodraysEnable_uValue_str;
extern unsigned __int64 NVGodrays_godrays_ctx;

struct GFSDK_GodraysLib_Ctx;                 // src: PDB 1.10.155
enum GFSDK_GodraysLib_Status { GFSDK_GodraysLib_OK = 0 }; // src: PDB 1.10.155

__declspec(dllimport) GFSDK_GodraysLib_Status __cdecl GFSDK_GodraysLib_Close(GFSDK_GodraysLib_Ctx* ctx); // src: PDB 1.10.155

// NVGodrays::Shutdown  // src: PDB 1.10.155
void NVGodrays_Shutdown()
{
    if (bNVGodraysEnable_uValue_str == 1)
        GFSDK_GodraysLib_Close((GFSDK_GodraysLib_Ctx*)NVGodrays_godrays_ctx);
}
}   // namespace ns_NVGodrays_Shutdown

// @f4 0x142878580  bsshader/NVGodrays.cpp:300
namespace ns_NVGodrays_IsEnabled {
extern uint8_t bNVGodraysEnable_uValue_str;
extern uint8_t NVGodrays_override_disable;

bool NVGodrays_IsEnabled()
{
    if (bNVGodraysEnable_uValue_str != 0) {
        if (NVGodrays_override_disable == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_NVGodrays_IsEnabled

// @f4 0x1428785a0  bsshader/NVGodrays.cpp:306
extern uint64_t NVGodrays_quality_settings;

void NVGodrays_GetBufferProperties(uint64_t out_downsampleSteps, uint64_t out_msaaSamples)
{
    if (!(out_downsampleSteps == 0)) {
        const uint64_t value1 = NVGodrays_quality_settings;
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1);
        *reinterpret_cast<uint32_t*>(out_downsampleSteps) = value2;
        if (!(out_msaaSamples == 0)) {
            const uint64_t value4 = NVGodrays_quality_settings;
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4 + 0x4);
            *reinterpret_cast<uint32_t*>(out_msaaSamples) = value5;
            return;
        }
        return;
    }
    if (!(out_msaaSamples == 0)) {
        const uint64_t value1 = NVGodrays_quality_settings;
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x4);
        *reinterpret_cast<uint32_t*>(out_msaaSamples) = value2;
        return;
    }
    return;
}

// @f4 0x142878dc0  bsshader/NVGodrays.cpp:411
namespace ns_NVGodrays_SetupDepthPass {
struct IUnknown {
    virtual long QueryInterface(void *, void **);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
struct ID3D11DepthStencilView : IUnknown {};
struct GFSDK_GodraysLib_Ctx;
enum GFSDK_GodraysLib_Status { GFSDK_GODRAYS_STATUS_OK = 0 };
__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_GetInternalDepth(
    GFSDK_GodraysLib_Ctx *, ID3D11DepthStencilView **);

struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned samplerDirty;
    unsigned char shaderBindings[0xc];
    bool useTexture;
    unsigned char renderBindings[0xa8 - 0x29];
    unsigned int depthMode;
};
struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};
extern __declspec(thread) RenderPassContext *BSGraphics_pCurContext;
extern RenderPassContext *BSGraphics_pDefaultContext;
inline RenderPassState &CurrentPassState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct DepthEntry {
    IUnknown *res;
    IUnknown *views[4][4];
    IUnknown *a, *b;
};
struct Quality {
    unsigned bufferSize;
};
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern DepthEntry BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pTexture[];
extern unsigned char BSGraphics_gRenderer;
extern GFSDK_GodraysLib_Ctx *NVGodrays_godrays_ctx;
extern const Quality *NVGodrays_quality_settings;
extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight;

extern unsigned int BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(void *self, int aTarget);
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void *self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void *self, int aIndex, int aRenderTarget, int aMode);
extern void BSGraphics_Renderer_UpdateViewPort(void *self, void *arShadowState, unsigned int aiWidth, unsigned int aiHeight, bool abForceMatchRenderTarget);

static inline void SafeRelease(IUnknown *&p) {
    if (p) {
        p->Release();
        p = 0;
    }
}

// src: PC_PDB_2019 0x142878dc0
namespace NVGodrays {
void SetupDepthPass() {
    ID3D11DepthStencilView *pLibDepthTarget;
    GFSDK_GodraysLib_GetInternalDepth(NVGodrays_godrays_ctx, &pLibDepthTarget);
    DepthEntry &e = BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pTexture[BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(&BSGraphics_gRenderTargetManager, 10)];
    if (e.views[0][0] != pLibDepthTarget) {
        IUnknown **p = &e.views[0][0];
        for (int i = 0; i < 4; i++, p++) {
            SafeRelease(p[0]);
            SafeRelease(p[4]);
            SafeRelease(p[8]);
            SafeRelease(p[12]);
        }
        SafeRelease(e.res);
        SafeRelease(e.a);
        SafeRelease(e.b);
        e.views[0][0] = pLibDepthTarget;
        pLibDepthTarget->AddRef();
    }
    {
        RenderPassState &state = CurrentPassState();
        if (state.depthMode != 3) {
            state.dirty |= 4;
            state.depthMode = 3;
        }
    }
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 10, BSGraphics::SRTM_NO_CLEAR, 0, false);
    {
        RenderPassState &state = CurrentPassState();
        state.dirty |= 1;
        state.useTexture = false;
    }
    for (unsigned i = 0; i < 8; i++)
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, i, -1, BSGraphics::SRTM_NO_CLEAR);
    unsigned shift = NVGodrays_quality_settings->bufferSize;
    unsigned w = BSGraphics_gState_uiBackBufferWidth >> shift;
    unsigned h = BSGraphics_gState_uiBackBufferHeight >> shift;
    BSGraphics_Renderer_UpdateViewPort(&BSGraphics_gRenderer, &CurrentPassState(), w, h, false);
}
}
}   // namespace ns_NVGodrays_SetupDepthPass

// @f4 0x14287a450  bsshader/NVGodrays.cpp:739
namespace ns_NVGodrays_EndAccumulation {
// src: PC_PDB_2019 0x14287a450
// NVGodrays::EndAccumulation
// Original source file: BSShader/NVGodrays.cpp
//
// Hands the frame accumulated on this thread to the Godrays library: the library context the shader
// system created at startup, and the D3D11 device context the thread submits with. Submitting is the
// last thing the function does, so it is reached as a tail call.

struct GFSDK_GodraysLib_Ctx;
struct ID3D11DeviceContext;

enum GFSDK_GodraysLib_Status
{
	GFSDK_GodraysLib_Status_OK = 0
};

__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_EndAccumulation(
	GFSDK_GodraysLib_Ctx* ctx, ID3D11DeviceContext* pDeviceContext);

// The godrays library context, created once at startup.
extern GFSDK_GodraysLib_Ctx* NVGodrays_godrays_ctx;

// The per-thread godrays state: the accumulation working area, and the device context this thread
// renders with.
extern __declspec(thread) char tls_start[0xb18];
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

class NVGodrays
{
public:
	static void EndAccumulation();
};

void NVGodrays::EndAccumulation()
{
	GFSDK_GodraysLib_EndAccumulation(NVGodrays_godrays_ctx, BSGraphics_pContext);
}
}   // namespace ns_NVGodrays_EndAccumulation

// @f4 0x14287a480  bsshader/NVGodrays.cpp:750
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NVGodrays_ApplyLighting {
#define NIPOINT3_SPECIAL_MEMBERS

namespace DirectX {
typedef __m128 XMVECTOR;
struct XMMATRIX {
  XMVECTOR r[4];
  XMMATRIX() {}
  XMMATRIX(const XMMATRIX &M) {
    r[0] = M.r[0];
    r[1] = M.r[1];
    r[2] = M.r[2];
    r[3] = M.r[3];
  }
};
inline XMMATRIX XMMatrixMultiply(const XMMATRIX &m1, const XMMATRIX &m2) {
  XMMATRIX result;
  {
    XMVECTOR w = m1.r[0];
    XMVECTOR x = _mm_shuffle_ps(w, w, 0x00);
    XMVECTOR y = _mm_shuffle_ps(w, w, 0x55);
    XMVECTOR z = _mm_shuffle_ps(w, w, 0xaa);
    w = _mm_shuffle_ps(w, w, 0xff);
    x = _mm_mul_ps(x, m2.r[0]);
    y = _mm_mul_ps(y, m2.r[1]);
    z = _mm_mul_ps(z, m2.r[2]);
    w = _mm_mul_ps(w, m2.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    result.r[0] = _mm_add_ps(x, y);
  }
  {
    XMVECTOR w = m1.r[1];
    XMVECTOR x = _mm_shuffle_ps(w, w, 0x00);
    XMVECTOR y = _mm_shuffle_ps(w, w, 0x55);
    XMVECTOR z = _mm_shuffle_ps(w, w, 0xaa);
    w = _mm_shuffle_ps(w, w, 0xff);
    x = _mm_mul_ps(x, m2.r[0]);
    y = _mm_mul_ps(y, m2.r[1]);
    z = _mm_mul_ps(z, m2.r[2]);
    w = _mm_mul_ps(w, m2.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    result.r[1] = _mm_add_ps(x, y);
  }
  {
    XMVECTOR w = m1.r[2];
    XMVECTOR x = _mm_shuffle_ps(w, w, 0x00);
    XMVECTOR y = _mm_shuffle_ps(w, w, 0x55);
    XMVECTOR z = _mm_shuffle_ps(w, w, 0xaa);
    w = _mm_shuffle_ps(w, w, 0xff);
    x = _mm_mul_ps(x, m2.r[0]);
    y = _mm_mul_ps(y, m2.r[1]);
    z = _mm_mul_ps(z, m2.r[2]);
    w = _mm_mul_ps(w, m2.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    result.r[2] = _mm_add_ps(x, y);
  }
  {
    XMVECTOR w = m1.r[3];
    XMVECTOR x = _mm_shuffle_ps(w, w, 0x00);
    XMVECTOR y = _mm_shuffle_ps(w, w, 0x55);
    XMVECTOR z = _mm_shuffle_ps(w, w, 0xaa);
    w = _mm_shuffle_ps(w, w, 0xff);
    x = _mm_mul_ps(x, m2.r[0]);
    y = _mm_mul_ps(y, m2.r[1]);
    z = _mm_mul_ps(z, m2.r[2]);
    w = _mm_mul_ps(w, m2.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    result.r[3] = _mm_add_ps(x, y);
  }
  return result;
}
extern __declspec(align(16)) const float DirectX_g_XMIdentityR0[4], DirectX_g_XMIdentityR1[4], DirectX_g_XMIdentityR2[4];
inline XMMATRIX XMMatrixTranslation(float x, float y, float z) {
  XMMATRIX m;
  m.r[0] = _mm_load_ps(DirectX_g_XMIdentityR0);
  m.r[1] = _mm_load_ps(DirectX_g_XMIdentityR1);
  m.r[2] = _mm_load_ps(DirectX_g_XMIdentityR2);
  m.r[3] = _mm_set_ps(1.0f, z, y, x);
  return m;
}
struct XMFLOAT4X4 {
  float m[4][4];
};
inline void XMStoreFloat4x4(XMFLOAT4X4 *d, XMMATRIX m) {
  _mm_storeu_ps(&d->m[0][0], m.r[0]);
  _mm_storeu_ps(&d->m[1][0], m.r[1]);
  _mm_storeu_ps(&d->m[2][0], m.r[2]);
  _mm_storeu_ps(&d->m[3][0], m.r[3]);
}
} // namespace DirectX
using namespace DirectX;

static inline NiPoint3 CameraAxis(const NiPoint4 &row) { return NiPoint3(row.v.x, row.v.y, row.v.z); }
class NiCamera {
public:
  char sceneObject[0x70];
  NiTransform m_kWorld;
  char boundsAndPreviousTransform[0x120 - 0xb0];
  float m_aafWorldToCam[4][4];
  NiFrustum m_kViewFrustum;
};
struct GFSDK_GodraysLib_Ctx;
enum GFSDK_GodraysLib_Status { GFSDK_GODRAYS_STATUS_OK = 0 };

struct ID3D11BlendState;
enum GFSDK_GodraysLib_UpsampleQuality { LowQuality };
struct GFSDK_GodraysLib_PostProcessDesc {
  NiColor fogLight;
  float blendFactor;
  bool applyFog, applySky;
  float fogLightScale, filterThreshold, filterScale;
  XMFLOAT4X4 viewProjection;
};
__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_ApplyLighting(
    GFSDK_GodraysLib_Ctx *, ID3D11DeviceContext *, ID3D11RenderTargetView *, ID3D11ShaderResourceView *,
    const GFSDK_GodraysLib_PostProcessDesc *, GFSDK_GodraysLib_UpsampleQuality, float, ID3D11BlendState *);

namespace BSGraphics {
struct RendererShadowState {
  char shaderState[0x18];
  unsigned uiPSTextureStateDirty;
  char beforeAddress[0x360 - 0x1c];
  unsigned ePSTextureAddressMode[16], ePSTextureFilterMode[16];
};
struct RendererContext {
  char contextData[0x1b70];
  RendererShadowState state;
};
struct ID3D11Texture2D;
struct ID3D11UnorderedAccessView;
struct ID3D11DepthStencilView;
struct RenderTarget {
  ID3D11Texture2D *pTexture, *pCopyTexture;
  ID3D11RenderTargetView *pRTView;
  ID3D11ShaderResourceView *pSRView, *pCopySRView;
  ID3D11UnorderedAccessView *pUAView;
};
struct DepthStencilTarget {
  ID3D11Texture2D *pTexture;
  ID3D11DepthStencilView *pDSView[4], *pDSViewReadOnlyDepth[4];
  ID3D11DepthStencilView *pDSViewReadOnlyStencil[4], *pDSViewReadOnlyDepthStencil[4];
  ID3D11ShaderResourceView *pSRViewDepth, *pSRViewStencil;
};
struct RendererData {
  char deviceAndWindows[0xa58];
  RenderTarget pRenderTargetsA[101];
  DepthStencilTarget pDepthStencilTargetsA[13];
};
struct Renderer {
  bool bSkipNextPresent;
  void (*ResetRenderTargets)();
  RendererData Data;
};
struct RenderTargetManager;
struct State;
} // namespace BSGraphics
using namespace BSGraphics;

struct Quality {
  unsigned bufferSize, sampleCount, technique;
  GFSDK_GodraysLib_UpsampleQuality upsample;
};
extern void BSGraphics_State_CalculateCameraViewProj(const State *self, XMMATRIX &aViewMat, XMMATRIX &aProjMat, XMMATRIX &aViewProjMat,
                          const NiPoint3 &kWorldDir, const NiPoint3 &kWorldUp, const NiPoint3 &kWorldRight,
                          const NiFrustum &kFrustum);
extern unsigned BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(RenderTargetManager *self, int aTarget);
extern unsigned BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(RenderTargetManager *self, int aTarget);
extern void BSGraphics_Renderer_SetShaders(Renderer *self, void *apVShader, void *apHShader, void *apDShader, void *apPShader);
extern void BSGraphics_RendererShadowState_Invalidate(RendererShadowState *self);

extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern __declspec(thread) RendererContext *BSGraphics_pCurContext;
extern RendererContext *BSGraphics_pDefaultContext;
extern Renderer BSGraphics_gRenderer;
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern State BSGraphics_gState;

extern const Quality *NVGodrays_quality_settings;
extern GFSDK_GodraysLib_Ctx *NVGodrays_godrays_ctx;
extern bool NVGodrays_fog_enabled;
extern float NVGodrays_fog_multiscatter, NVGodrays_TEMPORAL_FACTOR, NVGodrays_TEMPORAL_FILTER_THRESHOLD;
__forceinline RendererShadowState &CurrentState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
namespace NVGodrays {
struct PostprocessSettings {
  float fIntensity;
};
// src: PC_PDB_2019 0x14287a480
void ApplyLighting(NiCamera *apViewerCam, PostprocessSettings *apPost, NiColor *apFogLight) {
  ID3D11DeviceContext *context = BSGraphics_pContext;
  GFSDK_GodraysLib_PostProcessDesc postprocessDesc;
  postprocessDesc.blendFactor = apPost->fIntensity;
  if (apFogLight) {
    postprocessDesc.fogLight.r = apFogLight->r;
    postprocessDesc.fogLight.g = apFogLight->g;
    postprocessDesc.fogLight.b = apFogLight->b;
    postprocessDesc.applyFog = NVGodrays_fog_enabled;
  } else
    postprocessDesc.applyFog = false;
  postprocessDesc.fogLightScale = NVGodrays_fog_multiscatter;
  postprocessDesc.filterThreshold = NVGodrays_TEMPORAL_FACTOR;
  postprocessDesc.applySky = true;
  postprocessDesc.filterScale = NVGodrays_TEMPORAL_FILTER_THRESHOLD;
  XMMATRIX viewer_view, viewer_proj, viewer_viewproj;
  BSGraphics_State_CalculateCameraViewProj(&BSGraphics_gState, viewer_view, viewer_proj, viewer_viewproj,
                CameraAxis(apViewerCam->m_kWorld.m_Rotate.m_pEntry[0]),
                CameraAxis(apViewerCam->m_kWorld.m_Rotate.m_pEntry[1]),
                CameraAxis(apViewerCam->m_kWorld.m_Rotate.m_pEntry[2]), apViewerCam->m_kViewFrustum);

  NiPoint3 viewer_origin = apViewerCam->m_kWorld.m_Translate;
  XMMATRIX view = XMMatrixMultiply(XMMatrixTranslation(-viewer_origin.x, -viewer_origin.y, -viewer_origin.z),
                                   viewer_view);
  XMStoreFloat4x4(&postprocessDesc.viewProjection, XMMatrixMultiply(view, viewer_proj));
  unsigned sceneTarget = BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(&BSGraphics_gRenderTargetManager, 1);
  unsigned depthTarget = BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1);
  GFSDK_GodraysLib_ApplyLighting(NVGodrays_godrays_ctx, context,
                                 BSGraphics_gRenderer.Data.pRenderTargetsA[sceneTarget].pRTView,
                                 BSGraphics_gRenderer.Data.pDepthStencilTargetsA[depthTarget].pSRViewDepth,
                                 &postprocessDesc, NVGodrays_quality_settings->upsample, 1.0f, 0);
  for (unsigned i = 0, mask = 1; i < 8; ++i, mask = _rotl(mask, 1)) {
    RendererShadowState &state = CurrentState();
    if (state.ePSTextureAddressMode[i] != 0) {
      state.ePSTextureAddressMode[i] = 0;
      state.uiPSTextureStateDirty |= mask;
    }
    if (state.ePSTextureFilterMode[i] != 3) {
      state.ePSTextureFilterMode[i] = 3;
      state.uiPSTextureStateDirty |= mask;
    }
  }
  BSGraphics_Renderer_SetShaders(&BSGraphics_gRenderer, 0, 0, 0, 0);
  BSGraphics_RendererShadowState_Invalidate(&CurrentState());
}
} // namespace NVGodrays
}   // namespace ns_NVGodrays_ApplyLighting
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14287a9e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NVGodrays_lambda_5b7e26c9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool NVGodrays_lambda_5b7e26c9_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_NVGodrays_lambda_5b7e26c9_operator_call

// @f4 0x14287aa70  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool NVGodrays_lambda_5e0ff5a4_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x14287aa90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NVGodrays_lambda_5e0ff5a4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool NVGodrays_lambda_5e0ff5a4_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_NVGodrays_lambda_5e0ff5a4_helper_func_cdecl

// @f4 0x142b4ddd0  bsshader/NVGodrays.cpp:176
extern unsigned char NVGodrays_absorption_color[];
void BSTPoint3_float_BSTPointDefaultOps_float_ctor(void*);

void init_NVGodrays_absorption_color()
{
    BSTPoint3_float_BSTPointDefaultOps_float_ctor(NVGodrays_absorption_color);
}
