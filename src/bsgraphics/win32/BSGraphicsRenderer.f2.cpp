// Functions of bsgraphics/win32/BSGraphicsRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <emmintrin.h>
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "Setting.h"
#include <cmath>
#include "types/D3D11_MAPPED_SUBRESOURCE.h"
#include "types/ID3D11Resource.h"
#include "types/ID3D11Buffer.h"
#include "types/ShadowSceneNode.h"
#include "types/DXGI_RATIONAL.h"
#include "types/DXGI_SAMPLE_DESC.h"
#include "types/ID3D11Device.h"
#include "types/ID3D11DeviceContext.h"
#include "types/ScrapHeap.h"
#include "types/MemoryManager.h"
#include "enums/D3D_FEATURE_LEVEL.h"
#include "enums/DXGI_FORMAT.h"
#include "enums/DXGI_SWAP_EFFECT.h"

// @f4 0x141d11160  bsgraphics/win32/BSGraphicsRenderer.cpp:8534
namespace ns_BSGraphics_Renderer_SetPerFrameConstants {
typedef __m128 XMVECTOR;
namespace DirectX {
struct XMMATRIX {
    XMVECTOR r[4];
    XMMATRIX() {}
    XMMATRIX(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
    }
    XMMATRIX &operator=(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};
XMMATRIX XMMatrixInverse(XMVECTOR *pDeterminant, const XMMATRIX &M);
inline XMMATRIX XMMatrixTranspose(const XMMATRIX &M) {
    XMVECTOR vTemp1 = _mm_shuffle_ps(M.r[0], M.r[1], 0x44);
    XMVECTOR vTemp3 = _mm_shuffle_ps(M.r[0], M.r[1], 0xee);
    XMVECTOR vTemp2 = _mm_shuffle_ps(M.r[2], M.r[3], 0x44);
    XMVECTOR vTemp4 = _mm_shuffle_ps(M.r[2], M.r[3], 0xee);
    XMMATRIX mResult;
    mResult.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, 0x88);
    mResult.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, 0xdd);
    mResult.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, 0x88);
    mResult.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, 0xdd);
    return mResult;
}
}
using namespace DirectX;

enum D3D11_MAP { D3D11_MAP_WRITE_DISCARD = 4 };
struct ID3D11DeviceContext {
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers();
    virtual void PSSetShaderResources();
    virtual void PSSetShader();
    virtual void PSSetSamplers();
    virtual void VSSetShader();
    virtual void DrawIndexed();
    virtual void Draw();
    virtual long Map(ID3D11Resource *pResource, unsigned Subresource, D3D11_MAP MapType, unsigned MapFlags,
                     D3D11_MAPPED_SUBRESOURCE *pMappedResource);
    virtual void Unmap(ID3D11Resource *pResource, unsigned Subresource);
};

struct NiColor {
    float r, g, b;
    NiColor& operator=(const NiColor& c) {
        r = c.r;
        g = c.g;
        b = c.b;
        return *this;
    }
    NiColor() {}
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}
};

namespace BSGraphics {
struct ViewData {
    char viewParameters[0x50];
    XMMATRIX kViewMat;
    XMMATRIX kProjMat;
    XMMATRIX kViewProjMat;
    XMMATRIX kViewProjUnjittered;
    XMMATRIX kCurrentViewProjUnjittered;
    XMMATRIX kPreviousViewProjUnjittered;
    XMMATRIX kInv1stPersonProjMat;
};
struct RendererShadowState {
    char pipelineState[0x6b0];
    NiPoint3A PosAdjust;
    NiPoint3A PreviousPosAdjust;
    ViewData CameraData;
};
struct Context {
    char shaderBuffers[0x1b38];
    ID3D11Buffer *PerFrameConstantBuffer;
    char computeAndInstanceBuffers[0x30];
    RendererShadowState ShadowState;
};
struct FogStateType {
    // The range vectors start four bytes past a 16-byte boundary in State.
    NiPoint4::NiPoint4Struct RangeData;
    NiColor NearLowColor;
    float Power;
    NiColor NearHighColor;
    float Clamp;
    NiColor FarLowColor;
    float HighDensityScale;
    NiColor FarHighColor;
    float fpadding;
    NiPoint4::NiPoint4Struct HighLowRangeData;

    FogStateType(const FogStateType& fog) {
        RangeData.x = fog.RangeData.x;
        RangeData.y = fog.RangeData.y;
        RangeData.z = fog.RangeData.z;
        RangeData.w = fog.RangeData.w;
        NearLowColor = fog.NearLowColor;
        Power = fog.Power;
        NearHighColor = fog.NearHighColor;
        Clamp = fog.Clamp;
        FarLowColor = fog.FarLowColor;
        HighDensityScale = fog.HighDensityScale;
        FarHighColor = fog.FarHighColor;
        fpadding = fog.fpadding;
        HighLowRangeData.x = fog.HighLowRangeData.x;
        HighLowRangeData.y = fog.HighLowRangeData.y;
        HighLowRangeData.z = fog.HighLowRangeData.z;
        HighLowRangeData.w = fog.HighLowRangeData.w;
    }
};
struct State {
    unsigned iCurrentFrame;
    float fOffsetX, fOffsetY;
    unsigned iCurrentFrameOffset, iPreviousFrameOffset;
    FogStateType FogState;
    char screenParameters[0xa0 - 0x74];
    bool bInsideFrame;
};
struct Renderer {
    void SetPerFrameConstants();
};
}


extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern __declspec(thread) BSGraphics::Context *BSGraphics_pCurContext;
extern BSGraphics::Context *BSGraphics_pDefaultContext;
extern BSGraphics::State BSGraphics_gState;
extern ShadowSceneNode *BSShaderManager_St;
extern float fHairPrimSpecScale_uValue_str, fHairPrimSpecPow_uValue_str, fHairPrimSpecShift_uValue_str, fHairSecSpecScale_uValue_str, fHairSecSpecPow_uValue_str, fHairSecSpecShift_uValue_str;

static inline BSGraphics::RendererShadowState &GetShadowState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
}
static inline NiColor GammaColor(const NiColor &akColor) {
    return NiColor(powf(akColor.r, 2.2f), powf(akColor.g, 2.2f), powf(akColor.b, 2.2f));
}

// src: PC_PDB_2019 0x141d11160
void BSGraphics::Renderer::SetPerFrameConstants() {
    if (!BSGraphics_gState.bInsideFrame)
        return;

    D3D11_MAPPED_SUBRESOURCE mappedData;
    BSGraphics_pContext->Map(BSGraphics_pCurContext->PerFrameConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
    char *pCur = static_cast<char *>(mappedData.pData);
    RendererShadowState &kState = GetShadowState();

    XMMATRIX mtranspose = XMMatrixTranspose(kState.CameraData.kViewMat);
    memcpy_s(pCur, sizeof(XMMATRIX), &mtranspose, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);
    mtranspose = XMMatrixTranspose(kState.CameraData.kProjMat);
    memcpy_s(pCur, sizeof(XMMATRIX), &mtranspose, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);
    mtranspose = XMMatrixTranspose(kState.CameraData.kViewProjMat);
    memcpy_s(pCur, sizeof(XMMATRIX), &mtranspose, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);

    XMMATRIX mtransposeinv = XMMatrixTranspose(XMMatrixInverse(0, kState.CameraData.kViewMat));
    memcpy_s(pCur, sizeof(XMMATRIX), &mtransposeinv, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);
    mtransposeinv = XMMatrixTranspose(XMMatrixInverse(0, kState.CameraData.kViewProjMat));
    memcpy_s(pCur, sizeof(XMMATRIX), &mtransposeinv, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);
    mtransposeinv = XMMatrixTranspose(XMMatrixInverse(0, kState.CameraData.kProjMat));
    memcpy_s(pCur, sizeof(XMMATRIX), &mtransposeinv, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);

    memcpy_s(pCur, sizeof(XMMATRIX), &kState.CameraData.kInv1stPersonProjMat, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);

    float HairLightingParams[4] = { fHairPrimSpecScale_uValue_str, fHairPrimSpecPow_uValue_str, fHairSecSpecScale_uValue_str, fHairSecSpecPow_uValue_str };
    memcpy_s(pCur, sizeof(HairLightingParams), HairLightingParams, sizeof(HairLightingParams));
    pCur += sizeof(NiPoint4);
    float HairLightingShift[4] = { fHairPrimSpecShift_uValue_str, fHairSecSpecShift_uValue_str, 0.0f, 0.0f };
    memcpy_s(pCur, sizeof(HairLightingShift), HairLightingShift, sizeof(HairLightingShift));
    pCur += sizeof(NiPoint4);

    ShadowSceneNode *pScene = BSShaderManager_St;
    float *weather = reinterpret_cast<float *>(pCur);
    weather[0] = pScene ? pScene->fWorldWetnessLevel : 0.0f;
    weather[1] = pScene ? pScene->fWorldRainLevel : 0.0f;
    pCur += sizeof(NiPoint4);

    mtranspose = XMMatrixTranspose(kState.CameraData.kPreviousViewProjUnjittered);
    memcpy_s(pCur, sizeof(XMMATRIX), &mtranspose, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);
    memcpy_s(pCur, sizeof(NiPoint3), &GetShadowState().PosAdjust, sizeof(NiPoint3));
    pCur += sizeof(NiPoint4);
    memcpy_s(pCur, sizeof(NiPoint3), &GetShadowState().PreviousPosAdjust, sizeof(NiPoint3));
    pCur += sizeof(NiPoint4);
    mtranspose = XMMatrixTranspose(kState.CameraData.kViewProjUnjittered);
    memcpy_s(pCur, sizeof(XMMATRIX), &mtranspose, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);

    const FogStateType &fog = BSGraphics_gState.FogState;
    FogStateType fst(fog);
    float fNear = fog.RangeData.x;
    float fFar = fog.RangeData.y;
    float fHighNear = fog.HighLowRangeData.x - fog.HighLowRangeData.y;
    float fHighFar = fog.HighLowRangeData.x + fog.HighLowRangeData.y;
    float fHeightNear = fog.HighLowRangeData.z - fog.HighLowRangeData.w;
    float fHeightFar = fog.HighLowRangeData.z + fog.HighLowRangeData.w;

    if (fNear == 0.0f && fFar == 0.0f) {
        fNear = 100000000.0f;
        fFar = 1000000000.0f;
    }
    if (fHighFar == 0.0f && fHighNear == 0.0f) {
        fHighNear = 100000000.0f;
        fHighFar = 1000000000.0f;
    }
    if (fHeightFar == 0.0f && fHeightNear == 0.0f) {
        fHeightNear = 100000000.0f;
        fHeightFar = 1000000000.0f;
    }

    fst.RangeData.x = 1.0f / (fFar - fNear);
    fst.RangeData.y = 1.0f / (fHighFar - fHighNear);
    fst.RangeData.z = fst.RangeData.x * fNear;
    fst.RangeData.w = fst.RangeData.y * fHighNear;
    fst.NearHighColor = GammaColor(fst.NearHighColor);
    fst.NearLowColor = GammaColor(fst.NearLowColor);
    fst.FarHighColor = GammaColor(fst.FarHighColor);
    fst.FarLowColor = GammaColor(fst.FarLowColor);
    fst.HighLowRangeData.x = 1.0f / (fHighFar - fHighNear);
    fst.HighLowRangeData.y = 1.0f / (fHeightFar - fHeightNear);
    fst.HighLowRangeData.z = fHighNear / (fHighFar - fHighNear);
    fst.HighLowRangeData.w = fst.HighLowRangeData.y * fHeightNear;
    memcpy_s(pCur, sizeof(fst), &fst, sizeof(fst));

    BSGraphics_pContext->Unmap(BSGraphics_pCurContext->PerFrameConstantBuffer, 0);
}
}   // namespace ns_BSGraphics_Renderer_SetPerFrameConstants

// @f4 0x141d17460  bsgraphics/win32/BSGraphicsRenderer.cpp:1398
namespace ns_BSGraphics_CreateD3DAndSwapChain {
struct GUID_ {
  unsigned long Data1;
  unsigned short Data2;
  unsigned short Data3;
  unsigned char Data4[8];
};
typedef void *HWND_;
typedef void *HDC_;
typedef long HRESULT_;

extern "C" HRESULT_ __stdcall CreateDXGIFactory(const GUID_ &riid, void **ppFactory);
extern "C" __declspec(dllimport) HDC_ __stdcall GetDC(HWND_ hWnd);
extern "C" __declspec(dllimport) int __stdcall GetDeviceCaps(HDC_ hdc, int index);
extern "C" int NvAPI_Initialize();

struct DXGI_MODE_DESC {
  unsigned Width;
  unsigned Height;
  DXGI_RATIONAL RefreshRate;
  int Format;
  int ScanlineOrdering;
  int Scaling;
};
struct DXGI_SWAP_CHAIN_DESC {
  DXGI_MODE_DESC BufferDesc;
  DXGI_SAMPLE_DESC SampleDesc;
  unsigned BufferUsage;
  unsigned BufferCount;
  HWND_ OutputWindow;
  int Windowed;
  int SwapEffect;
  unsigned Flags;
};
struct _LUID {
  unsigned long LowPart;
  long HighPart;
};
struct DXGI_ADAPTER_DESC {
  wchar_t Description[128];
  unsigned VendorId;
  unsigned DeviceId;
  unsigned SubSysId;
  unsigned Revision;
  size_t DedicatedVideoMemory;
  size_t DedicatedSystemMemory;
  size_t SharedSystemMemory;
  _LUID AdapterLuid;
};

struct IUnknown {
  virtual HRESULT_ __stdcall QueryInterface(const GUID_ &riid, void **ppvObject) = 0;
  virtual unsigned long __stdcall AddRef() = 0;
  virtual unsigned long __stdcall Release() = 0;
};
struct IDXGIObject : IUnknown {
  virtual HRESULT_ __stdcall SetPrivateData(const GUID_ &Name, unsigned DataSize, const void *pData) = 0;
  virtual HRESULT_ __stdcall SetPrivateDataInterface(const GUID_ &Name, const IUnknown *pUnknown) = 0;
  virtual HRESULT_ __stdcall GetPrivateData(const GUID_ &Name, unsigned *pDataSize, void *pData) = 0;
  virtual HRESULT_ __stdcall GetParent(const GUID_ &riid, void **ppParent) = 0;
};
struct IDXGIOutput : IDXGIObject {
  virtual HRESULT_ __stdcall GetDesc(void *pDesc) = 0;
  virtual HRESULT_ __stdcall GetDisplayModeList(int EnumFormat, unsigned Flags, unsigned *pNumModes,
                                                DXGI_MODE_DESC *pDesc) = 0;
};
struct IDXGIAdapter : IDXGIObject {
  virtual HRESULT_ __stdcall EnumOutputs(unsigned Output, IDXGIOutput **ppOutput) = 0;
  virtual HRESULT_ __stdcall GetDesc(DXGI_ADAPTER_DESC *pDesc) = 0;
};
struct IDXGIFactory : IDXGIObject {
  virtual HRESULT_ __stdcall EnumAdapters(unsigned Adapter, IDXGIAdapter **ppAdapter) = 0;
  virtual HRESULT_ __stdcall MakeWindowAssociation(HWND_ WindowHandle, unsigned Flags) = 0;
};
struct IDXGISwapChain;

extern "C" HRESULT_ __stdcall D3D11CreateDeviceAndSwapChain(IDXGIAdapter *pAdapter, int DriverType, void *Software,
                                                           unsigned Flags, const int *pFeatureLevels,
                                                           unsigned FeatureLevels, unsigned SDKVersion,
                                                           const DXGI_SWAP_CHAIN_DESC *pSwapChainDesc,
                                                           IDXGISwapChain **ppSwapChain, ID3D11Device **ppDevice,
                                                           int *pFeatureLevel,
                                                           ID3D11DeviceContext **ppImmediateContext);

struct GFSDK_SSAO_Version {
  GFSDK_SSAO_Version() : Major(3), Minor(0), Branch(1), Revision(0x1313ef1) {}
  unsigned Major;
  unsigned Minor;
  unsigned Branch;
  unsigned Revision;
};
struct GFSDK_SSAO_CustomHeap {
  void *(*new_)(size_t);
  void (*delete_)(void *);
};
struct GFSDK_SSAO_Context_D3D11;
extern "C" int GFSDK_SSAO_CreateContext_D3D11(ID3D11Device *pDevice, GFSDK_SSAO_Context_D3D11 **ppContext,
                                              const GFSDK_SSAO_CustomHeap *pCustomHeap = 0,
                                              GFSDK_SSAO_Version HeaderVersion = GFSDK_SSAO_Version());

struct SSAOParameters {
  float fRadius;
  float fBias;
  float fDetailAO;
  float fCoarseAO;
  float fPowerExponent;
  int iDepthClampMode;
  float fForegroundViewDepth;
  int pad1c;
  int iBlurRadius;
  int bBlurSharpnessProfile;
  float fBlurSharpness;
  float fBlurForegroundScale;
  int bDepthThreshold;
  int iDepthStorage;
  float fDepthThresholdMaxViewDepth;
  int bBackgroundAO;
  float fDepthThresholdSharpness;
  float fBackgroundViewDepth;
  float fForegroundSharpnessScale;
  int pad4c;
  int iOutputMode;
};
extern SSAOParameters NVHBAO_Params;
extern Setting NVHBAO_bEnable;
extern Setting NVHBAO_fRadius;
extern Setting NVHBAO_fDetailAO;
extern Setting NVHBAO_fBias;
extern Setting NVHBAO_fPowerExponent;
extern Setting NVHBAO_bBlurEnable;
extern Setting NVHBAO_eBlurRadius;
extern Setting NVHBAO_fBlurSharpness;
extern Setting NVHBAO_bBlurSharpnessProfileEnable;
extern Setting NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale;
extern Setting NVHBAO_fBlurSharpnessProfileForegroundViewDepth;
extern Setting NVHBAO_fBlurSharpnessProfileBackgroundViewDepth;
extern Setting NVHBAO_fCoarseAO;
extern Setting NVHBAO_eDepthClampMode;
extern Setting NVHBAO_bDepthThresholdEnable;
extern Setting NVHBAO_fDepthThresholdMaxViewDepth;
extern Setting NVHBAO_fDepthThresholdSharpness;
extern Setting NVHBAO_bBackgroundAOEnable;
extern Setting NVHBAO_fBackgroundAOViewDepth;
extern void SettingHandlerMap_SettingUpdated(const Setting &arSetting);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);

static inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer;
}
static inline void *ScrapAllocate(size_t aSize) { return GetMemoryManager().GetThreadScrapHeap()->Allocate(aSize, 8); }
static inline void ScrapDeallocate(void *apMem) { GetMemoryManager().GetThreadScrapHeap()->Deallocate(apMem); }

extern void *operator_new(size_t aSize);
extern void operator_delete_BGSAIWorldLocation(void *apMem);
extern void NVGodrays_Initialize();

struct RendererResourceList {
  RendererResourceList() : pHead(0), pTail(this), p10(0), p18(0), p20(0), p28(0), uiCount(0) {}
  static void *operator new(size_t aSize) { return GetMemoryManager().Allocate(aSize, 0, false); }
  void *pHead;
  void *pTail;
  void *p10;
  void *p18;
  void *p20;
  void *p28;
  unsigned uiCount;
};

struct RendererData {
  char pad00[0x10];
  unsigned uiAdapter;
  DXGI_RATIONAL DesiredRefreshRate;
  DXGI_RATIONAL RefreshRate;
  int iScaling;
  int iScanlineOrdering;
  int pad2c;
  bool bFullScreen;
  bool b31;
  bool bLimitPresentInterval;
  char pad33[0xd];
  unsigned uiPresentInterval;
  int pad44;
  ID3D11Device *pDevice;
  ID3D11DeviceContext *pContext;
  HWND_ hWnd;
  char pad60[0x10];
  IDXGISwapChain *pSwapChain;
  char pad78[0x2540];
  bool bNvAPIInitialized;
};

extern RendererData *BSGraphics_pData;
extern ID3D11Device *BSGraphics_pDevice;
extern HWND_ *BSGraphics_pCurrentRenderWindow;
extern ID3D11DeviceContext *BSGraphics_pMainContext;
extern ID3D11DeviceContext *BSGraphics_pImmediateContext;
extern GFSDK_SSAO_Context_D3D11 *NVHBAO_pAOContext;
extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern RendererResourceList *BSGraphics_pPendingStructuredBuffer;
extern RendererResourceList *BSGraphics_pPendingStructuredBufferSwap;
extern size_t BSGraphics_uiTextureMemoryUpgradeLimit;
extern unsigned BSGraphics_gState_uiScreenWidth;
extern unsigned BSGraphics_gState_uiScreenHeight;
extern const GUID_ GUID_7b7166ec_21c7_44ae_b21a_c9ae321ae369;

namespace BSGraphics {
// src: PC_PDB_2019 0x141d17460
void CreateD3DAndSwapChain() {
  IDXGIFactory *pdxgifactory;
  CreateDXGIFactory(GUID_7b7166ec_21c7_44ae_b21a_c9ae321ae369, reinterpret_cast<void **>(&pdxgifactory));
  IDXGIAdapter *padapter = 0;
  pdxgifactory->EnumAdapters(BSGraphics_pData->uiAdapter, &padapter);

  if (BSGraphics_pData->bFullScreen) {
    IDXGIOutput *padapterOutput;
    padapter->EnumOutputs(0, &padapterOutput);
    unsigned uinummodes = 0;
    padapterOutput->GetDisplayModeList(0x1c, 1, &uinummodes, 0);
    DXGI_MODE_DESC *pmodes = static_cast<DXGI_MODE_DESC *>(GetMemoryManager().GetThreadScrapHeap()->Allocate(sizeof(DXGI_MODE_DESC) * uinummodes, 8));
    padapterOutput->GetDisplayModeList(0x1c, 1, &uinummodes, pmodes);
    bool bfound = false;
    for (unsigned i = 0; i < uinummodes; ++i) {
      if (pmodes[i].Width == BSGraphics_gState_uiScreenWidth && pmodes[i].Height == BSGraphics_gState_uiScreenHeight) {
        if (pmodes[i].Scaling != 0)
          BSGraphics_pData->iScaling = 2;
        if (!bfound) {
          BSGraphics_pData->RefreshRate = pmodes[i].RefreshRate;
          bfound = true;
        } else {
          unsigned numerator = pmodes[i].RefreshRate.Numerator;
          unsigned denominator = pmodes[i].RefreshRate.Denominator;
          float desired = static_cast<float>(BSGraphics_pData->DesiredRefreshRate.Numerator) /
                          static_cast<float>(BSGraphics_pData->DesiredRefreshRate.Denominator);
          float newDelta = fabsf(desired - fmodf(static_cast<float>(numerator) / static_cast<float>(denominator), desired));
          float curDelta = fabsf(desired - fmodf(static_cast<float>(BSGraphics_pData->RefreshRate.Numerator) /
                                                     static_cast<float>(BSGraphics_pData->RefreshRate.Denominator),
                                                 desired));
          if (newDelta < curDelta) {
            BSGraphics_pData->RefreshRate.Numerator = numerator;
            BSGraphics_pData->RefreshRate.Denominator = denominator;
          }
        }
      }
    }
    padapterOutput->Release();
    if (!bfound)
      BSGraphics_pData->bFullScreen = false;
    ScrapDeallocate(pmodes);
  } else {
    BSGraphics_pData->RefreshRate.Numerator = GetDeviceCaps(GetDC(BSGraphics_pData->hWnd), 0x74);
    BSGraphics_pData->RefreshRate.Denominator = 1;
  }

  if (BSGraphics_pData->bLimitPresentInterval) {
    unsigned interval = (BSGraphics_pData->RefreshRate.Numerator / BSGraphics_pData->RefreshRate.Denominator - 1 +
                         BSGraphics_pData->DesiredRefreshRate.Numerator) /
                        BSGraphics_pData->DesiredRefreshRate.Numerator;
    BSGraphics_pData->uiPresentInterval = interval < 1 ? 1 : interval;
  }

  DXGI_SWAP_CHAIN_DESC swapChainDesc;
  memset(&swapChainDesc, 0, sizeof(swapChainDesc));
  swapChainDesc.BufferCount = 2;
  swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  swapChainDesc.BufferDesc.Width = BSGraphics_gState_uiScreenWidth;
  swapChainDesc.BufferDesc.Height = BSGraphics_gState_uiScreenHeight;
  swapChainDesc.BufferDesc.RefreshRate = BSGraphics_pData->RefreshRate;
  swapChainDesc.BufferDesc.Scaling = BSGraphics_pData->iScaling;
  swapChainDesc.BufferDesc.ScanlineOrdering = BSGraphics_pData->iScanlineOrdering;
  swapChainDesc.BufferUsage = 0x430;
  swapChainDesc.OutputWindow = BSGraphics_pData->hWnd;
  swapChainDesc.SampleDesc.Count = 1;
  swapChainDesc.SampleDesc.Quality = 0;
  swapChainDesc.Windowed = 1;
  swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
  swapChainDesc.Flags = 2;
  int kfeaturelevel = D3D_FEATURE_LEVEL_9_1;
  D3D11CreateDeviceAndSwapChain(padapter, 0, 0, 0, 0, 0, 7, &swapChainDesc, &BSGraphics_pData->pSwapChain,
                                &BSGraphics_pData->pDevice, &kfeaturelevel, &BSGraphics_pData->pContext);

  BSGraphics_pCurrentRenderWindow = &BSGraphics_pData->hWnd;
  BSGraphics_pDevice = BSGraphics_pData->pDevice;
  BSGraphics_pMainContext = BSGraphics_pImmediateContext = BSGraphics_pContext = BSGraphics_pData->pContext;
  pdxgifactory->MakeWindowAssociation(*BSGraphics_pCurrentRenderWindow, 3);

  DXGI_ADAPTER_DESC desc;
  if (padapter->GetDesc(&desc) >= 0)
    BSGraphics_uiTextureMemoryUpgradeLimit = desc.DedicatedVideoMemory - 0x28000000;
  padapter->Release();
  pdxgifactory->Release();

  BSGraphics_pData->bNvAPIInitialized = NvAPI_Initialize() == 0;
  NVGodrays_Initialize();

  ID3D11Device *pDevice11 = 0;
  GFSDK_SSAO_CustomHeap CustomHeap;
  CustomHeap.new_ = operator_new;
  CustomHeap.delete_ = operator_delete_BGSAIWorldLocation;
  BSGraphics_pContext->GetDevice(&pDevice11);
  int status = GFSDK_SSAO_CreateContext_D3D11(BSGraphics_pDevice, &NVHBAO_pAOContext, &CustomHeap);
  if (pDevice11)
    pDevice11->Release();

  if (status == 0) {
    NVHBAO_Params.fRadius = NVHBAO_fRadius.uValue.f;
    NVHBAO_Params.iOutputMode = 0;
    NVHBAO_Params.fBias = NVHBAO_fBias.uValue.f;
    NVHBAO_Params.fPowerExponent = NVHBAO_fPowerExponent.uValue.f;
    NVHBAO_Params.bDepthThreshold = NVHBAO_bBlurEnable.uValue.b;
    NVHBAO_Params.iDepthStorage = NVHBAO_eBlurRadius.uValue.i;
    NVHBAO_Params.fDepthThresholdMaxViewDepth = NVHBAO_fBlurSharpness.uValue.f;
    NVHBAO_Params.bBackgroundAO = NVHBAO_bBlurSharpnessProfileEnable.uValue.b;
    NVHBAO_Params.fDepthThresholdSharpness = NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale.uValue.f;
    NVHBAO_Params.fBackgroundViewDepth = NVHBAO_fBlurSharpnessProfileForegroundViewDepth.uValue.f;
    NVHBAO_Params.fForegroundSharpnessScale = NVHBAO_fBlurSharpnessProfileBackgroundViewDepth.uValue.f;
    NVHBAO_Params.fDetailAO = NVHBAO_fDetailAO.uValue.f;
    NVHBAO_Params.fCoarseAO = NVHBAO_fCoarseAO.uValue.f;
    NVHBAO_Params.iBlurRadius = NVHBAO_eDepthClampMode.uValue.i;
    NVHBAO_Params.bBlurSharpnessProfile = NVHBAO_bDepthThresholdEnable.uValue.b;
    NVHBAO_Params.fBlurSharpness = NVHBAO_fDepthThresholdMaxViewDepth.uValue.f;
    NVHBAO_Params.fBlurForegroundScale = NVHBAO_fDepthThresholdSharpness.uValue.f;
    NVHBAO_Params.iDepthClampMode = NVHBAO_bBackgroundAOEnable.uValue.b;
    NVHBAO_Params.fForegroundViewDepth = NVHBAO_fBackgroundAOViewDepth.uValue.f;
  } else {
    NVHBAO_bEnable.uValue.b = false;
    SettingHandlerMap_SettingUpdated(NVHBAO_bEnable);
    NVHBAO_pAOContext = 0;
  }

  BSGraphics_pPendingStructuredBuffer = new RendererResourceList;
  BSGraphics_pPendingStructuredBufferSwap = new RendererResourceList;
}
} // namespace BSGraphics
}   // namespace ns_BSGraphics_CreateD3DAndSwapChain

// @f4 0x141d1dce0  WindowsKits/8.0/include/um/d3d11.h:1125
extern "C" bool operator_eq_D3D11_VIEWPORT(const float* self, const float* other)
{
    if (self[0] == other[0] &&
        self[1] == other[1] &&
        self[2] == other[2] &&
        self[3] == other[3] &&
        self[4] == other[4] &&
        self[5] == other[5])
    {
        return true;
    }
    return false;
}

// @f4 0x142af5b80  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_BSGraphicsRenderer;

void init_ISQRT_ADDITIVE_CONSTANT_BSGraphicsRenderer()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_BSGraphicsRenderer = result;
}

// @f4 0x142af5ba0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_BSGraphicsRenderer;

void init_ISQRT_FACTOR_BSGraphicsRenderer()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSGraphicsRenderer = result;
}
