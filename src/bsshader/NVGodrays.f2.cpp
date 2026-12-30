// Functions of bsshader/NVGodrays in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include "NiTransform.h"
#include <math.h>
#include "shared/NiFrustum.h"
#include "types/NiCamera.h"
#include "types/ID3D11DeviceContext.h"
#include "types/ID3D11ShaderResourceView.h"
#include "types/ID3D11RenderTargetView.h"

// @f4 0x1428785d0  bsshader/NVGodrays.cpp:321
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NVGodrays_BeginAccumulation {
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
inline XMVECTOR XMMatrixRow(XMVECTOR w, const XMMATRIX &m) {
  XMVECTOR x = _mm_shuffle_ps(w, w, 0x00);
  XMVECTOR y = _mm_shuffle_ps(w, w, 0x55);
  XMVECTOR z = _mm_shuffle_ps(w, w, 0xaa);
  w = _mm_shuffle_ps(w, w, 0xff);
  x = _mm_mul_ps(x, m.r[0]);
  y = _mm_mul_ps(y, m.r[1]);
  z = _mm_mul_ps(z, m.r[2]);
  w = _mm_mul_ps(w, m.r[3]);
  x = _mm_add_ps(x, z);
  y = _mm_add_ps(y, w);
  return _mm_add_ps(x, y);
}
inline XMMATRIX XMMatrixMultiply(const XMMATRIX &m1, const XMMATRIX &m2) {
  XMMATRIX result;
  result.r[0] = XMMatrixRow(m1.r[0], m2);
  result.r[1] = XMMatrixRow(m1.r[1], m2);
  result.r[2] = XMMatrixRow(m1.r[2], m2);
  result.r[3] = XMMatrixRow(m1.r[3], m2);
  return result;
}
extern const XMVECTOR DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2;
inline XMMATRIX XMMatrixTranslation(float x, float y, float z) {
  XMMATRIX m;
  m.r[0] = DirectX_g_XMIdentityR0;
  m.r[1] = DirectX_g_XMIdentityR1;
  m.r[2] = DirectX_g_XMIdentityR2;
  m.r[3] = _mm_set_ps(1.0f, z, y, x);
  return m;
}
struct XMFLOAT4X4 {
  float m[4][4];
};
inline void XMStoreFloat4x4(XMFLOAT4X4 *d, const XMMATRIX &m) {
  _mm_storeu_ps(&d->m[0][0], m.r[0]);
  _mm_storeu_ps(&d->m[1][0], m.r[1]);
  _mm_storeu_ps(&d->m[2][0], m.r[2]);
  _mm_storeu_ps(&d->m[3][0], m.r[3]);
}
} // namespace DirectX
using namespace DirectX;

class NiColor {
public:
  float r, g, b;
  NiColor operator*(float s) const {
    NiColor c = *this;
    c.r *= s;
    c.g *= s;
    c.b *= s;
    return c;
  }
};
static inline NiPoint3 CameraAxis(const NiPoint4 &row) { return NiPoint3(row.v.x, row.v.y, row.v.z); }
namespace NVGodrays {
struct MediumSettings {
  NiColor vScatterAir, vScatterFwd, vScatterBack;
  float fScatterFwdPhase, fScatterBackPhase;
};
} // namespace NVGodrays

struct GFSDK_GodraysLib_Ctx;
enum GFSDK_GodraysLib_Status { GFSDK_GODRAYS_STATUS_OK = 0 };
enum GFSDK_GodraysLib_Technique { GFSDK_GODRAYS_TECHNIQUE_PHASE = 0 };
enum GFSDK_GodraysLib_BufferSize { GFSDK_GODRAYS_BUFFER_SIZE_FULL = 0 };
struct GFSDK_GodraysLib_ViewerDesc {
  XMFLOAT4X4 mProj;
  XMFLOAT4X4 mViewProj;
  NiPoint3 vEyePosition;
  unsigned uViewportWidth;
  unsigned uViewportHeight;
};
struct GFSDK_GodraysLib_MediumDesc {
  NiColor vAir;
  NiColor vFwd;
  NiColor vBack;
  float fPhaseFwd;
  float fPhaseBack;
  NiColor vExtra;
};
__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_BeginAccumulation(
    GFSDK_GodraysLib_Ctx *, ID3D11DeviceContext *, const GFSDK_GodraysLib_ViewerDesc *,
    ID3D11RenderTargetView *, ID3D11ShaderResourceView *, const GFSDK_GodraysLib_MediumDesc *, float,
    GFSDK_GodraysLib_Technique, GFSDK_GodraysLib_BufferSize, bool, unsigned);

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
struct RenderTargetProperties {
  unsigned uiWidth, uiHeight;
  char textureSettings[24];
};
struct RenderTargetManager {
  RenderTargetProperties pRenderTargetDataA[100];
};
struct State {
  unsigned iCurrentFrame;
  float fOffsetX, fOffsetY;
};
} // namespace BSGraphics
using namespace BSGraphics;

struct Quality {
  GFSDK_GodraysLib_BufferSize bufferSize;
  unsigned sampleCount;
  unsigned pad[2];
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

extern Quality QUALITY_SETTINGS[4];
extern const Quality *NVGodrays_quality_settings;
extern GFSDK_GodraysLib_Ctx *NVGodrays_godrays_ctx;
extern float NVGodrays_distance_scale;
extern NiColor NVGodrays_absorption_color;

extern int iNVGodraysQuality_uValue_str;
extern unsigned NVGodrays_grid_scale;

extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;

static inline RendererShadowState &CurrentState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
namespace NVGodrays {
// src: PC_PDB_2019 0x1428785d0
void BeginAccumulation(NiCamera *apViewerCam, unsigned aiViewerSceneIdx, unsigned aiViewerDepthIdx,
                       MediumSettings *apMedium) {
  ID3D11DeviceContext *context = BSGraphics_pContext;
  int quality = iNVGodraysQuality_uValue_str > 3 ? 3 : (iNVGodraysQuality_uValue_str < 0 ? 0 : iNVGodraysQuality_uValue_str);
  NVGodrays_quality_settings = &QUALITY_SETTINGS[quality];

  GFSDK_GodraysLib_MediumDesc mediumDesc;
  GFSDK_GodraysLib_ViewerDesc viewerDesc;
  viewerDesc.uViewportWidth =
      (unsigned)((float)BSGraphics_gRenderTargetManager.pRenderTargetDataA[(int)aiViewerDepthIdx].uiWidth * BSGraphics_gRenderTargetManager_fDynamicWidthRatio);
  viewerDesc.uViewportHeight =
      (unsigned)((float)BSGraphics_gRenderTargetManager.pRenderTargetDataA[(int)aiViewerDepthIdx].uiHeight * BSGraphics_gRenderTargetManager_fDynamicHeightRatio);

  XMMATRIX viewer_view, viewer_proj, viewer_viewproj;
  BSGraphics_State_CalculateCameraViewProj(&BSGraphics_gState, viewer_view, viewer_proj, viewer_viewproj,
                CameraAxis(apViewerCam->m_kWorld.m_Rotate.m_pEntry[0]),
                CameraAxis(apViewerCam->m_kWorld.m_Rotate.m_pEntry[1]),
                CameraAxis(apViewerCam->m_kWorld.m_Rotate.m_pEntry[2]), apViewerCam->m_kViewFrustum);

  XMMATRIX proj = XMMatrixMultiply(viewer_proj,
                                   XMMatrixTranslation(BSGraphics_gState.fOffsetX, BSGraphics_gState.fOffsetY, 0.0f));
  NiPoint3 viewer_origin(apViewerCam->m_kWorld.m_Translate.x, apViewerCam->m_kWorld.m_Translate.y,
                         apViewerCam->m_kWorld.m_Translate.z);
  XMMATRIX view = XMMatrixMultiply(XMMatrixTranslation(-viewer_origin.x, -viewer_origin.y, -viewer_origin.z),
                                   viewer_view);
  XMMATRIX viewproj = XMMatrixMultiply(view, proj);
  XMStoreFloat4x4(&viewerDesc.mViewProj, viewproj);
  XMStoreFloat4x4(&viewerDesc.mProj, proj);
  viewerDesc.vEyePosition = viewer_origin;
  NiFrustum frustum = apViewerCam->m_kViewFrustum;
  float tiles = floorf(2.6f / ((frustum.m_fRight - frustum.m_fLeft) + (frustum.m_fTop - frustum.m_fBottom)));
  unsigned n = (unsigned)tiles;
  n = n < 1 ? 1 : n;
  n = n < 8 ? n : 8;
  NVGodrays_grid_scale = n;

  const float scale = 0.0001f;
  NiColor air_scatter_value = apMedium->vScatterAir * scale;
  mediumDesc.vAir = air_scatter_value;
  mediumDesc.vFwd = apMedium->vScatterFwd * scale;
  NiColor back_scatter_value = apMedium->vScatterBack * scale;
  mediumDesc.vBack = back_scatter_value;
  mediumDesc.fPhaseFwd = apMedium->fScatterFwdPhase;
  mediumDesc.fPhaseBack = apMedium->fScatterBackPhase;
  NiColor vExtra = NVGodrays_absorption_color * scale;
  mediumDesc.vExtra.r = vExtra.r;
  mediumDesc.vExtra.g = vExtra.g;
  mediumDesc.vExtra.b = vExtra.b;

  unsigned sceneTarget = BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(&BSGraphics_gRenderTargetManager, aiViewerSceneIdx);
  unsigned depthTarget = BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(&BSGraphics_gRenderTargetManager, aiViewerDepthIdx);
  const Quality *q = NVGodrays_quality_settings;
  GFSDK_GodraysLib_BeginAccumulation(
      NVGodrays_godrays_ctx, context, &viewerDesc, BSGraphics_gRenderer.Data.pRenderTargetsA[sceneTarget].pRTView,
      BSGraphics_gRenderer.Data.pDepthStencilTargetsA[depthTarget].pSRViewDepth, &mediumDesc, NVGodrays_distance_scale,
      GFSDK_GODRAYS_TECHNIQUE_PHASE, q->bufferSize, true, q->sampleCount);
  BSGraphics_Renderer_SetShaders(&BSGraphics_gRenderer, 0, 0, 0, 0);
  BSGraphics_RendererShadowState_Invalidate(&CurrentState());
}
} // namespace NVGodrays
}   // namespace ns_NVGodrays_BeginAccumulation
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
