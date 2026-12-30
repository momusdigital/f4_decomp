// src: PC_PDB_2019 0x142878fe0
#define NDEBUG
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <math.h>
#include <DirectXMath.h>
#include <d3d11.h>
#include "shared/NiColor.h"
#include "NiObjectNET.h"

static const float NI_PI = 3.1415927f;

inline float NiACos(float fValue)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f)
            return acosf(fValue);
        else
            return 0.0f;
    }
    else
    {
        return NI_PI;
    }
}


template <class T>
class NiRect
{
public:
    NiRect(T left = T(0), T right = T(0), T top = T(0), T bottom = T(0))
        : m_left(left), m_right(right), m_top(top), m_bottom(bottom) {}

    T GetWidth() const { return m_right - m_left; }
    T GetHeight() const { return m_top - m_bottom; }

    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

class NiFrustum
{
public:
    NiFrustum(bool bOrtho = false);
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

class NiCamera;

class NiUpdateData
{
public:
    NiUpdateData()
        : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};


class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData& arData);
    void CopyTransforms(const NiAVObject* apSrc);

    unsigned char pad28[0x08];
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    unsigned char padB0[0x70];
};

class NiLight : public NiAVObject
{
public:
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    unsigned char pad148[0x28];
};

class NiCamera : public NiAVObject
{
public:
    NiCamera();
    virtual ~NiCamera();

    void SetViewFrustum(const NiFrustum& kFrustum);
    const NiFrustum& GetViewFrustum() const { return m_kViewFrustum; }

    NiPoint3 GetWorldDirection() const
    {
        return NiPoint3(m_kWorld.m_Rotate.m_pEntry[0].v.x, m_kWorld.m_Rotate.m_pEntry[0].v.y, m_kWorld.m_Rotate.m_pEntry[0].v.z);
    }
    NiPoint3 GetWorldUpVector() const
    {
        return NiPoint3(m_kWorld.m_Rotate.m_pEntry[1].v.x, m_kWorld.m_Rotate.m_pEntry[1].v.y, m_kWorld.m_Rotate.m_pEntry[1].v.z);
    }
    NiPoint3 GetWorldRightVector() const
    {
        return NiPoint3(m_kWorld.m_Rotate.m_pEntry[2].v.x, m_kWorld.m_Rotate.m_pEntry[2].v.y, m_kWorld.m_Rotate.m_pEntry[2].v.z);
    }

    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
    float m_fMinNearPlaneDist;
    float m_fMaxFarNearRatio;
    NiRect<float> m_kPort;
    float m_fLODAdjust;
    unsigned char pad198[0x08];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int idx) { return reinterpret_cast<T*>(data)[idx]; }
    const T& operator[](unsigned int idx) const { return data[idx]; }
};

class BSLight : public NiRefObject
{
public:
    virtual bool GetIsShadowLight() const;
    virtual void GetProjection(unsigned int, DirectX::XMFLOAT4X4A&);
    virtual void vslot4();
    virtual bool GetIsFrustumLight() const;
    virtual bool GetIsDirectionalLight() const;

    void SetFrustumFOV(float afFOVX, float afFOVY, NiCamera* apCamera, float afNear, float afFar);

    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    unsigned char pad1C[0x04];
    DirectX::XMFLOAT4X4A kGoboProjection;
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    union
    {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    unsigned char padC0[0xD0];
};

class BSShadowLight : public BSLight
{
public:
    struct ShadowMapData
    {
        DirectX::XMFLOAT4X4A kProjection;
        NiPointer<NiCamera> spCamera;
        void* spAccumulator;
        int iShadowMap;
        int iShadowMapIndex;
        unsigned char kClipPlanes[0x70];
        float fUnitsPerTexel;
        int iUnitsPerTexel;
        NiRect<unsigned int> kShadowMapRect;
        void* pCullingProcess;
        bool bVisible;
        bool bClearRenderTarget;
        bool bResolveRenderTarget;
        unsigned char padEB[0x05];
    };

    float QGodrayIntensity() const;

    unsigned int uiShadowMapCount;
    BSTArray<ShadowMapData, BSTArrayHeapAllocator> lShadowMapData;
    unsigned char pad1B0[0x30];
    float fGodrayIntensity;
    float fGodrayNearClipDistance;
    unsigned int uiGodrayGridResolution;
    NiRect<unsigned int> kProjectedBoundingBox;
    unsigned char pad1FC[0x04];
};

class BSFadeNode;
class BSShadowFrustumLight : public BSShadowLight
{
public:
    float fNearClip;
    float fFarClip;
    BSFadeNode* pFocusObject;
};

struct gfsdk_float3
{
    float x;
    float y;
    float z;
};

struct gfsdk_float4x4
{
    float _11, _12, _13, _14;
    float _21, _22, _23, _24;
    float _31, _32, _33, _34;
    float _41, _42, _43, _44;
};

enum GFSDK_GodraysLib_Status : int
{
    GFSDK_GodraysLib_Status_Ok = 0,
};

enum GFSDK_GodraysLib_ShadowMapType : int
{
    GFSDK_GodraysLib_ShadowMapType_Simple = 0,
    GFSDK_GodraysLib_ShadowMapType_2_Cascades = 1,
    GFSDK_GodraysLib_ShadowMapType_3_Cascades = 2,
    GFSDK_GodraysLib_ShadowMapType_4_Cascades = 3,
    GFSDK_GodraysLib_ShadowMapType_Max = 4,
    GFSDK_GodraysLib_ShadowMapType_Array_1_Cascade = 5,
    GFSDK_GodraysLib_ShadowMapType_Array_2_Cascades = 6,
    GFSDK_GodraysLib_ShadowMapType_Array_3_Cascades = 7,
    GFSDK_GodraysLib_ShadowMapType_Array_4_Cascades = 8,
};

enum GFSDK_GodraysLib_LightType : int
{
    GFSDK_GodraysLib_LightType_Directional = 0,
    GFSDK_GodraysLib_LightType_Spot = 1,
    GFSDK_GodraysLib_LightType_Omni = 2,
    GFSDK_GodraysLib_LightType_Max = 3,
};

struct GFSDK_GodraysLib_ShadowMapCascadeDesc
{
    unsigned int uOffsetX;
    unsigned int uOffsetY;
    unsigned int uWidth;
    unsigned int uHeight;
    gfsdk_float4x4 mViewProj;
    unsigned int mArrayIndex;
};

struct GFSDK_GodraysLib_ShadowMapDesc
{
    GFSDK_GodraysLib_ShadowMapType eType;
    unsigned int uWidth;
    unsigned int uHeight;
    GFSDK_GodraysLib_ShadowMapCascadeDesc Cascades[4];
};

struct GFSDK_GodraysLib_LightDesc
{
    GFSDK_GodraysLib_LightType eType;
    gfsdk_float4x4 mLightToWorld;
    gfsdk_float3 vIntensity;
    union
    {
        struct
        {
            gfsdk_float3 vDirection;
            float fLightToEyeDepth;
        } Directional;
        struct
        {
            gfsdk_float3 vDirection;
            gfsdk_float3 vPosition;
            float fFalloff_CosTheta;
            float fFalloff_Power;
            float fAttenuationFactors[4];
        } Spotlight;
        struct
        {
            gfsdk_float3 vPosition;
            float fAttenuationFactors[4];
        } Omni;
    };
};

struct GFSDK_GodraysLib_Ctx;

__declspec(dllimport) GFSDK_GodraysLib_Status __cdecl GFSDK_GodraysLib_SetDebugMode(GFSDK_GodraysLib_Ctx*, unsigned int);
__declspec(dllimport) GFSDK_GodraysLib_Status __cdecl GFSDK_GodraysLib_RenderVolume(
    GFSDK_GodraysLib_Ctx*,
    ID3D11DeviceContext*,
    const GFSDK_GodraysLib_ShadowMapDesc*,
    ID3D11ShaderResourceView*,
    const GFSDK_GodraysLib_LightDesc*,
    float,
    float,
    unsigned int,
    float);

namespace BSGraphics
{
    class VertexShader;
    class HullShader;
    class DomainShader;
    class PixelShader;

    enum TextureAddressMode : int
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T = 0,
        TEXTURE_ADDRESS_MODE_DEFAULT = 0,
    };

    enum TextureFilterMode : int
    {
        TEXTURE_FILTER_MODE_ANISO = 3,
        TEXTURE_FILTER_MODE_DEFAULT = 3,
    };

    struct DepthStencilTargetProperties
    {
        unsigned int uiWidth;
        unsigned int uiHeight;
        unsigned int uiArraySize;
        unsigned int uiMultiSample;
        int iAlias;
        bool bSampleable;
        bool bHTILE;
        bool Stencil;
        bool Use16BitsDepth;
    };

    class RenderTargetManager
    {
    public:
        unsigned int QShadowMapArrayDepthStencil();

        unsigned char pad00[0xC80];
        DepthStencilTargetProperties pDepthStencilTargetDataA[12];
        unsigned char padDA0[0x220];
    };

    class State
    {
    public:
        void CalculateCameraViewProj(
            DirectX::XMMATRIX& arView,
            DirectX::XMMATRIX& arProj,
            DirectX::XMMATRIX& arViewProj,
            const NiPoint3& arDir,
            const NiPoint3& arUp,
            const NiPoint3& arRight,
            const NiFrustum& arFrustum) const;
    };

    struct RenderTarget
    {
        ID3D11Texture2D* pTexture;
        ID3D11Texture2D* pCopyTexture;
        ID3D11RenderTargetView* pRTView;
        ID3D11ShaderResourceView* pSRView;
        ID3D11ShaderResourceView* pCopySRView;
        ID3D11UnorderedAccessView* pUAView;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* pTexture;
        ID3D11DepthStencilView* pDSView[4];
        ID3D11DepthStencilView* pDSViewReadOnlyDepth[4];
        ID3D11DepthStencilView* pDSViewReadOnlyStencil[4];
        ID3D11DepthStencilView* pDSViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* pSRViewDepth;
        ID3D11ShaderResourceView* pSRViewStencil;
    };

    struct RendererData
    {
        unsigned char pad00[0xA58];
        RenderTarget pRenderTargetsA[101];
        DepthStencilTarget pDepthStencilTargetsA[13];
        unsigned char pad2500[0xC0];
    };

    struct RendererShadowState
    {
        void Invalidate();

        void SetPSTextureAddressMode(unsigned int auiSlot, TextureAddressMode aeMode)
        {
            if (ePSTextureAddressMode[auiSlot] != aeMode)
            {
                ePSTextureAddressMode[auiSlot] = aeMode;
                uiPSTextureStateDirty |= (1 << auiSlot);
            }
        }

        void SetPSTextureFilterMode(unsigned int auiSlot, TextureFilterMode aeMode)
        {
            if (ePSTextureFilterMode[auiSlot] != aeMode)
            {
                ePSTextureFilterMode[auiSlot] = aeMode;
                uiPSTextureStateDirty |= (1 << auiSlot);
            }
        }

        unsigned char pad00[0x18];
        int uiPSTextureStateDirty;
        unsigned char pad1C[0x344];
        TextureAddressMode ePSTextureAddressMode[16];
        TextureFilterMode ePSTextureFilterMode[16];
        unsigned char pad3E0[0x530];
    };

    class Context
    {
    public:
        unsigned char pad00[0x1B70];
        RendererShadowState ShadowState;
    };

    class Renderer
    {
    public:
        void SetShaders(VertexShader*, HullShader*, DomainShader*, PixelShader*);

        unsigned char pad00[0x10];
        RendererData Data;
    };

    extern Renderer gRenderer;
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::State BSGraphics_gState;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;

extern "C"
{
    float BSShadowLight_QGodrayNearClipDistance(const BSShadowLight*);
    unsigned int BSShadowLight_QGodrayGridResolution(const BSShadowLight*);
    unsigned int BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(BSGraphics::RenderTargetManager*, int);
    unsigned int BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(BSGraphics::RenderTargetManager*, int);
}

namespace NVGodrays
{
    struct QualityDesc
    {
        int buffer_size;
        int msaa_samples;
        float tessellation_target;
        int upsample_quality;
    };
}

extern float NVGodrays_DEPTH_BIAS;
extern unsigned int NVGodrays_MAX_CASCADE;
extern unsigned int NVGodrays_grid_scale;
extern const NVGodrays::QualityDesc* NVGodrays_quality_settings;
extern unsigned int NVGodrays_debug_mode;
extern float NVGodrays_override_near_distance;
extern int NVGodrays_override_grid_resolution;
extern GFSDK_GodraysLib_Ctx* NVGodrays_godrays_ctx;

static __forceinline BSGraphics::RendererShadowState& GetShadowState()
{
    BSGraphics::Context* pCtx = BSGraphics_pCurContext;
    return pCtx ? pCtx->ShadowState : BSGraphics_pDefaultContext->ShadowState;
}

namespace NVGodrays
{
    void RenderVolume(BSShadowLight* apShadowLight, int iDepthSourceOverride)
    {
        ID3D11DeviceContext* pContext = BSGraphics_pContext;
        int depth_source = iDepthSourceOverride;
        if (depth_source < 0)
            depth_source = apShadowLight->lShadowMapData[0].iShadowMap;

        GFSDK_GodraysLib_ShadowMapDesc shadowmapDesc;
        shadowmapDesc.uWidth = BSGraphics_gRenderTargetManager.pDepthStencilTargetDataA[depth_source].uiWidth;
        shadowmapDesc.uHeight = BSGraphics_gRenderTargetManager.pDepthStencilTargetDataA[depth_source].uiHeight;

        if (depth_source == static_cast<int>(BSGraphics_gRenderTargetManager.QShadowMapArrayDepthStencil()))
        {
            unsigned int uiCount = apShadowLight->uiShadowMapCount < NVGodrays_MAX_CASCADE ? apShadowLight->uiShadowMapCount : NVGodrays_MAX_CASCADE;
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                NiCamera* pCam = apShadowLight->lShadowMapData[i].spCamera;
                DirectX::XMMATRIX shadowmap_view;
                DirectX::XMMATRIX shadowmap_proj;
                DirectX::XMMATRIX shadowmap_viewproj;
                BSGraphics_gState.CalculateCameraViewProj(
                    shadowmap_view,
                    shadowmap_proj,
                    shadowmap_viewproj,
                    pCam->GetWorldDirection(),
                    pCam->GetWorldUpVector(),
                    pCam->GetWorldRightVector(),
                    pCam->GetViewFrustum());

                NiPoint3 pos = pCam->m_kWorld.m_Translate;
                DirectX::XMMATRIX shift = DirectX::XMMatrixTranslation(-pos.x, -pos.y, -pos.z);
                DirectX::XMMATRIX shifted = DirectX::XMMatrixMultiply(shift, shadowmap_viewproj);
                DirectX::XMStoreFloat4x4(reinterpret_cast<DirectX::XMFLOAT4X4*>(&shadowmapDesc.Cascades[i].mViewProj), shifted);

                NiRect<unsigned int> shadowmap_rect = apShadowLight->lShadowMapData[i].kShadowMapRect;
                shadowmapDesc.Cascades[i].uWidth = shadowmap_rect.GetWidth();
                shadowmapDesc.Cascades[i].uHeight = shadowmap_rect.GetHeight();
                shadowmapDesc.Cascades[i].uOffsetX = shadowmap_rect.m_left;
                shadowmapDesc.Cascades[i].uOffsetY = shadowmapDesc.uHeight - shadowmap_rect.m_top;
                shadowmapDesc.Cascades[i].mArrayIndex = i;
            }
            shadowmapDesc.eType = static_cast<GFSDK_GodraysLib_ShadowMapType>(GFSDK_GodraysLib_ShadowMapType_Max + uiCount);
        }
        else
        {
            unsigned int idx = apShadowLight->uiShadowMapCount - 1;
            NiCamera* pCam = apShadowLight->lShadowMapData[idx].spCamera;
            DirectX::XMMATRIX shadowmap_view;
            DirectX::XMMATRIX shadowmap_proj;
            DirectX::XMMATRIX shadowmap_viewproj;
            BSGraphics_gState.CalculateCameraViewProj(
                shadowmap_view,
                shadowmap_proj,
                shadowmap_viewproj,
                pCam->GetWorldDirection(),
                pCam->GetWorldUpVector(),
                pCam->GetWorldRightVector(),
                pCam->GetViewFrustum());

            DirectX::XMMATRIX shift = DirectX::XMMatrixTranslation(
                -pCam->m_kWorld.m_Translate.x,
                -pCam->m_kWorld.m_Translate.y,
                -pCam->m_kWorld.m_Translate.z);
            DirectX::XMMATRIX shifted = DirectX::XMMatrixMultiply(shift, shadowmap_viewproj);
            DirectX::XMStoreFloat4x4(reinterpret_cast<DirectX::XMFLOAT4X4*>(&shadowmapDesc.Cascades[0].mViewProj), shifted);

            NiRect<unsigned int> shadowmap_rect = apShadowLight->lShadowMapData[idx].kShadowMapRect;
            shadowmapDesc.Cascades[0].uWidth = shadowmap_rect.GetWidth();
            shadowmapDesc.Cascades[0].uHeight = shadowmap_rect.GetHeight();
            shadowmapDesc.Cascades[0].uOffsetX = shadowmap_rect.m_left;
            shadowmapDesc.Cascades[0].uOffsetY = shadowmapDesc.uHeight - shadowmap_rect.m_top;
            shadowmapDesc.Cascades[0].mArrayIndex = 0;
            shadowmapDesc.eType = GFSDK_GodraysLib_ShadowMapType_Simple;
        }

        GFSDK_GodraysLib_LightDesc lightDesc;
        NiLight* pLight = apShadowLight->spLight;
        float fDimmer = pLight->m_fDimmer;
        float fGodray = apShadowLight->QGodrayIntensity();
        NiColor kDiff = pLight->m_kDiff;
        float fScale = fGodray * fDimmer;
        lightDesc.vIntensity.x = kDiff.r * fScale;
        lightDesc.vIntensity.y = kDiff.g * fScale;
        lightDesc.vIntensity.z = kDiff.b * fScale;

        {
            NiCamera light_camera;
            if (apShadowLight->GetIsDirectionalLight())
            {
                lightDesc.eType = GFSDK_GodraysLib_LightType_Directional;
                NiFrustum lightview_frustum(false);
                unsigned int uiCount = apShadowLight->uiShadowMapCount < NVGodrays_MAX_CASCADE ? apShadowLight->uiShadowMapCount : NVGodrays_MAX_CASCADE;
                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    NiFrustum cascade_frustum = apShadowLight->lShadowMapData[i].spCamera->GetViewFrustum();
                    if (i == 0)
                    {
                        lightview_frustum = cascade_frustum;
                    }
                    else
                    {
                        lightview_frustum.m_fLeft = lightview_frustum.m_fLeft < cascade_frustum.m_fLeft ? lightview_frustum.m_fLeft : cascade_frustum.m_fLeft;
                        lightview_frustum.m_fRight = lightview_frustum.m_fRight > cascade_frustum.m_fRight ? lightview_frustum.m_fRight : cascade_frustum.m_fRight;
                        lightview_frustum.m_fBottom = lightview_frustum.m_fBottom < cascade_frustum.m_fBottom ? lightview_frustum.m_fBottom : cascade_frustum.m_fBottom;
                        lightview_frustum.m_fTop = lightview_frustum.m_fTop > cascade_frustum.m_fTop ? lightview_frustum.m_fTop : cascade_frustum.m_fTop;
                        lightview_frustum.m_fNear = lightview_frustum.m_fNear < cascade_frustum.m_fNear ? lightview_frustum.m_fNear : cascade_frustum.m_fNear;
                        lightview_frustum.m_fFar = lightview_frustum.m_fFar > cascade_frustum.m_fFar ? lightview_frustum.m_fFar : cascade_frustum.m_fFar;
                    }
                }
                NiPoint3 pos = apShadowLight->lShadowMapData[0].spCamera->m_kWorld.m_Translate;
                lightview_frustum.m_fFar *= 2.0f;
                light_camera.SetViewFrustum(lightview_frustum);
                light_camera.m_kLocal.m_Translate = pos;
                light_camera.m_kLocal.m_Rotate = apShadowLight->lShadowMapData[0].spCamera->m_kLocal.m_Rotate;
                light_camera.m_kPort = NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f);
                NiUpdateData updatedata;
                light_camera.Update(updatedata);

                NiPoint3 light_dir = apShadowLight->lShadowMapData[0].spCamera->GetWorldDirection();
                lightDesc.Directional.vDirection = *reinterpret_cast<gfsdk_float3*>(&light_dir);
                lightDesc.Directional.fLightToEyeDepth = 5000.0f;
            }
            else if (apShadowLight->GetIsFrustumLight())
            {
                lightDesc.eType = GFSDK_GodraysLib_LightType_Spot;
                light_camera.CopyTransforms(apShadowLight->lShadowMapData[0].spCamera);

                BSShadowFrustumLight* pFrustum = static_cast<BSShadowFrustumLight*>(apShadowLight);
                float fNear = pFrustum->fNearClip;
                float fFar = pFrustum->fFarClip;

                gfsdk_float3 light_pos = { light_camera.m_kWorld.m_Translate.x, light_camera.m_kWorld.m_Translate.y, light_camera.m_kWorld.m_Translate.z };
                NiPoint3 light_dir = light_camera.GetWorldDirection();
                lightDesc.Spotlight.vDirection = *reinterpret_cast<gfsdk_float3*>(&light_dir);
                lightDesc.Spotlight.vPosition = light_pos;
                lightDesc.Spotlight.fFalloff_CosTheta = apShadowLight->fSpotParam[1];
                lightDesc.Spotlight.fFalloff_Power = apShadowLight->fSpotParam[0];
                lightDesc.Spotlight.fAttenuationFactors[0] = 0.0f;
                lightDesc.Spotlight.fAttenuationFactors[1] = 1.0f;
                lightDesc.Spotlight.fAttenuationFactors[2] = 2.0f;
                lightDesc.Spotlight.fAttenuationFactors[3] = fFar;

                float fFOV = 2.0f * NiACos(lightDesc.Spotlight.fFalloff_CosTheta);
                if (BSShadowLight_QGodrayNearClipDistance(apShadowLight) >= 0.0f)
                    fNear = BSShadowLight_QGodrayNearClipDistance(apShadowLight);
                if (NVGodrays_override_near_distance >= 0.0f)
                    fNear = NVGodrays_override_near_distance;

                apShadowLight->SetFrustumFOV(fFOV, fFOV, &light_camera, fNear, fFar);
                NiUpdateData updatedata;
                light_camera.Update(updatedata);
            }
            else
            {
                return;
            }

            NiPoint3 light_pos = light_camera.m_kWorld.m_Translate;
            NiPoint3 light_dir = light_camera.GetWorldDirection();
            DirectX::XMMATRIX light_view;
            DirectX::XMMATRIX light_proj;
            DirectX::XMMATRIX light_viewproj;
            BSGraphics_gState.CalculateCameraViewProj(
                light_view,
                light_proj,
                light_viewproj,
                light_dir,
                light_camera.GetWorldUpVector(),
                light_camera.GetWorldRightVector(),
                light_camera.GetViewFrustum());

            DirectX::XMMATRIX shift = DirectX::XMMatrixTranslation(
                -light_pos.x,
                -light_pos.y,
                -light_pos.z);
            DirectX::XMMATRIX light_viewproj_shifted = DirectX::XMMatrixMultiply(shift, light_viewproj);
            DirectX::XMVECTOR det;
            DirectX::XMMATRIX light_viewproj_shifted_inv = DirectX::XMMatrixInverse(&det, light_viewproj_shifted);
            DirectX::XMStoreFloat4x4(reinterpret_cast<DirectX::XMFLOAT4X4*>(&lightDesc.mLightToWorld), light_viewproj_shifted_inv);
        }

        GFSDK_GodraysLib_SetDebugMode(NVGodrays_godrays_ctx, NVGodrays_debug_mode);

        unsigned int uiDSIdx = BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(&BSGraphics_gRenderTargetManager, depth_source);
        ID3D11ShaderResourceView* pDepthSRV = BSGraphics::gRenderer.Data.pDepthStencilTargetsA[uiDSIdx].pSRViewDepth;

        unsigned int uiGridRes = NVGodrays_override_grid_resolution > 0 ? static_cast<unsigned int>(NVGodrays_override_grid_resolution) : BSShadowLight_QGodrayGridResolution(apShadowLight);
        uiGridRes /= NVGodrays_grid_scale;

        ID3D11RenderTargetView* old_rtv = 0;
        ID3D11DepthStencilView* old_dsv = 0;
        if ((NVGodrays_debug_mode & 1) != 0)
        {
            pContext->OMGetRenderTargets(1, &old_rtv, &old_dsv);
            unsigned int uiRTIdx = BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(&BSGraphics_gRenderTargetManager, 26);
            unsigned int uiDS1Idx = BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1);
            ID3D11RenderTargetView* rtv = BSGraphics::gRenderer.Data.pRenderTargetsA[uiRTIdx].pRTView;
            ID3D11DepthStencilView* dsv = BSGraphics::gRenderer.Data.pDepthStencilTargetsA[uiDS1Idx].pDSView[0];
            pContext->OMSetRenderTargets(1, &rtv, dsv);
        }

        GFSDK_GodraysLib_RenderVolume(
            NVGodrays_godrays_ctx,
            pContext,
            &shadowmapDesc,
            pDepthSRV,
            &lightDesc,
            1.0f,
            NVGodrays_quality_settings->tessellation_target,
            uiGridRes,
            NVGodrays_DEPTH_BIAS);

        if ((NVGodrays_debug_mode & 1) != 0)
        {
            pContext->OMSetRenderTargets(1, &old_rtv, old_dsv);
            if (old_rtv)
                old_rtv->Release();
            if (old_dsv)
                old_dsv->Release();
        }

        for (unsigned int i = 0; i < 8; ++i)
        {
            BSGraphics::RendererShadowState& shadowState = GetShadowState();
            shadowState.SetPSTextureAddressMode(i, BSGraphics::TEXTURE_ADDRESS_MODE_DEFAULT);
            shadowState.SetPSTextureFilterMode(i, BSGraphics::TEXTURE_FILTER_MODE_DEFAULT);
        }

        BSGraphics::gRenderer.SetShaders(0, 0, 0, 0);
        GetShadowState().Invalidate();
    }
}
