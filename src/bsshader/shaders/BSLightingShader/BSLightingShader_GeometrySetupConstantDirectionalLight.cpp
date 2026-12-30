#define NDEBUG
#include "f4_common.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <math.h>
#include "shared/NiColor.h"

extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[4];
extern float BSShadowLight_fDepthBiasScale;
extern float BSShadowLight_fSecondSplitBiasScale;
extern const __m128 DirectX_g_XMInfinity;
extern const __m128 DirectX_g_XMQNaN;

namespace BSGraphics {

class ConstantGroup {
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
class RendererShadowState;
class Context;

// Sizes of the depth-stencil targets the render target manager keeps.
struct DepthStencilTargetData {
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiArraySize;
    bool bStencil;
    bool bCPURead;
    bool bUse16BitsDepth;
    bool bSupportUnorderedAccess;
    int iAliasIndex;
    unsigned int uiMipLevels;
};

// Sizes and formats of the colour render targets.
struct RenderTargetData {
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int eFormat;
    bool bCopyable;
    bool bSupportUnorderedAccess;
    bool bAllowMipGeneration;
    bool bForceLinear;
    int iMipLevel;
    unsigned int uiTextureTarget;
    unsigned int uiArraySize;
    unsigned int uiFlags;
};

class RenderTargetManager {
public:
    void SetTextureDepth(unsigned int uiIndex, int iDepth);

    RenderTargetData RenderTargets[100];
    DepthStencilTargetData DepthStencilTargets[13];
};

} // namespace BSGraphics


class NiDirectionalLight;
class ShadowDepthTarget;
class PixelShaderConstantTable;
class ImageSpaceManager;

class BSLight {
public:
    virtual void VFunc00();
    virtual void DeleteThis();
    virtual void SetLight();
    virtual bool GetIsShadowLight();
    virtual void GetProjection(unsigned int uiSplit, DirectX::XMMATRIX& aOut);
    virtual void GetIsFrustumLight();
    virtual bool HasSplitDistances();
};

class BSGeometry;

class BSShader;
class BSShaderProperty;
class BSInstanceGroupPass;
class BSRenderPass {
public:
    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    BSInstanceGroupPass* pInstanceGroupPass;
    void* pDebrisInstanceGroupPass;
    BSLight** ppSceneLights;
};

// The classes above are not in the shared headers yet: the fields this function uses are read at their offsets.
template <class T, class O>
static __forceinline T& FieldAt(O* apObject, size_t auiOffset) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(apObject) + auiOffset);
}

static __forceinline NiDirectionalLight* GetNiLight(BSLight* apLight) { return FieldAt<NiDirectionalLight*>(apLight, 0xB8); }
static __forceinline unsigned int GetSplitCount(BSLight* apLight) { return FieldAt<unsigned int>(apLight, 0x190); }
static __forceinline ShadowDepthTarget* GetDepthTarget(BSLight* apLight) { return FieldAt<ShadowDepthTarget*>(apLight, 0x198); }
static __forceinline float GetDepthBias(BSLight* apLight) { return FieldAt<float>(apLight, 0x1D0); }
static __forceinline float* GetSplitDistances(BSLight* apLight) { return &FieldAt<float>(apLight, 0x250); }
static __forceinline int GetTargetIndex(ShadowDepthTarget* apTarget) { return FieldAt<int>(apTarget, 0x50); }
static __forceinline NiColor& GetDiffuse(NiDirectionalLight* apLight) { return FieldAt<NiColor>(apLight, 0x12C); }
static __forceinline float GetDimmer(NiDirectionalLight* apLight) { return FieldAt<float>(apLight, 0x144); }
static __forceinline NiPoint3& GetWorldDirection(NiDirectionalLight* apLight) { return FieldAt<NiPoint3>(apLight, 0x170); }
static __forceinline NiTransform& GetWorldTransform(BSGeometry* apGeometry) { return FieldAt<NiTransform>(apGeometry, 0x70); }
static __forceinline unsigned char* GetConstantTable(PixelShaderConstantTable* apTable) { return &FieldAt<unsigned char>(apTable, 0x58); }
static __forceinline float GetHDRScale(ImageSpaceManager* apManager) { return FieldAt<float>(apManager, 0x98); }
static __forceinline BSGraphics::RendererShadowState* GetShadowState(BSGraphics::Context* apContext) {
    return &FieldAt<BSGraphics::RendererShadowState>(apContext, 0x1B70);
}
static __forceinline unsigned int& StateUpdateFlags(BSGraphics::RendererShadowState* apState) { return FieldAt<unsigned int>(apState, 0x0); }
static __forceinline unsigned int& PSSamplerUpdateFlags(BSGraphics::RendererShadowState* apState) { return FieldAt<unsigned int>(apState, 0x18); }
static __forceinline bool& ReadOnlyDepth(BSGraphics::RendererShadowState* apState) { return FieldAt<bool>(apState, 0x28); }

// Filter and address mode of each pixel shader sampler.
struct PSSamplerModes {
    unsigned int eFilterMode[16];
    unsigned int eAddressMode[16];
};
static __forceinline PSSamplerModes& PSSamplers(BSGraphics::RendererShadowState* apState) { return FieldAt<PSSamplerModes>(apState, 0x360); }

extern PixelShaderConstantTable* BSShader_pCurrentPixelShader;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;

static __forceinline float* GetPSConstant(BSGraphics::ConstantGroup* apGroup, unsigned int auiSlot) {
    unsigned char ucOffset = GetConstantTable(BSShader_pCurrentPixelShader)[auiSlot];
    return ucOffset != 0xFF ? apGroup->pData + ucOffset : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
}

static __forceinline BSGraphics::RendererShadowState* GetCurrentShadowState() {
    BSGraphics::Context* pContext = BSGraphics_pCurContext;
    if (pContext)
        return GetShadowState(pContext);
    return GetShadowState(BSGraphics_pDefaultContext);
}

static __forceinline DirectX::XMVECTOR Normalize3(DirectX::FXMVECTOR aV) {
    DirectX::XMVECTOR vLengthSq = _mm_mul_ps(aV, aV);
    DirectX::XMVECTOR vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
    DirectX::XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);
    DirectX::XMVECTOR vZeroMask = _mm_setzero_ps();
    vZeroMask = _mm_cmpneq_ps(vZeroMask, vResult);
    vLengthSq = _mm_cmpneq_ps(vLengthSq, DirectX_g_XMInfinity);
    vResult = _mm_div_ps(aV, vResult);
    vResult = _mm_and_ps(vResult, vZeroMask);
    DirectX::XMVECTOR vTemp1 = _mm_andnot_ps(vLengthSq, DirectX_g_XMQNaN);
    DirectX::XMVECTOR vTemp2 = _mm_and_ps(vResult, vLengthSq);
    return _mm_or_ps(vTemp1, vTemp2);
}

class BSLightingShader {
protected:
    enum Space {
        WORLD_SPACE = 0,
        MODEL_SPACE = 1,
        VIEW_SPACE = 2
    };

    static void GeometrySetupConstantDirectionalLight(
        BSGraphics::ConstantGroup* apPerGeometryPS,
        BSRenderPass* apPass,
        DirectX::XMMATRIX& aInvworld,
        Space aeSpace);
};

// src: PC_PDB_2019 0x14289eaf0
void BSLightingShader::GeometrySetupConstantDirectionalLight(
    BSGraphics::ConstantGroup* apPerGeometryPS,
    BSRenderPass* apPass,
    DirectX::XMMATRIX& aInvworld,
    Space aeSpace)
{
    using namespace DirectX;

    XMMATRIX kxfer;
    float fsplitdistances[4];
    BSLight* pLight = *apPass->ppSceneLights;
    NiDirectionalLight* pNiLight = GetNiLight(pLight);

    float* pShadowFlag = GetPSConstant(apPerGeometryPS, 13);
    *pShadowFlag = pLight->GetIsShadowLight() ? 1.0f : 0.0f;

    float* pColor = GetPSConstant(apPerGeometryPS, 3);
    NiColor kColor;
    kColor.r = powf(GetDiffuse(pNiLight).r, 2.2f);
    kColor.g = powf(GetDiffuse(pNiLight).g, 2.2f);
    kColor.b = powf(GetDiffuse(pNiLight).b, 2.2f);
    float fScale = GetHDRScale(ImageSpaceManager_pInstance) * GetDimmer(pNiLight);
    kColor.r *= fScale;
    kColor.g *= fScale;
    kColor.b *= fScale;
    pColor[0] = kColor.r;
    pColor[1] = kColor.g;
    pColor[2] = kColor.b;

    float* pDirection = GetPSConstant(apPerGeometryPS, 2);
    XMVECTOR vDir = XMVectorNegate(XMLoadFloat3(reinterpret_cast<const XMFLOAT3*>(&GetWorldDirection(pNiLight))));
    if (aeSpace == MODEL_SPACE) {
        XMStoreFloat3(reinterpret_cast<XMFLOAT3*>(pDirection), Normalize3(XMVector3TransformNormal(vDir, aInvworld)));
    } else {
        XMStoreFloat3(reinterpret_cast<XMFLOAT3*>(pDirection), Normalize3(vDir));
    }

    if ((*apPass->ppSceneLights)->GetIsShadowLight()) {
        BSLight* pShadowLight = *apPass->ppSceneLights;
        int iDepthIndex = GetTargetIndex(GetDepthTarget(pShadowLight));
        float* pShadowParams = GetPSConstant(apPerGeometryPS, 15);
        pShadowParams[0] = GetDepthBias(pShadowLight) * 0.00025f * BSShadowLight_fDepthBiasScale;
        pShadowParams[1] = GetDepthBias(pShadowLight) * 0.00025f * 0.6333333f * BSShadowLight_fSecondSplitBiasScale;
        const BSGraphics::DepthStencilTargetData& rTarget = BSGraphics_gRenderTargetManager.DepthStencilTargets[iDepthIndex];
        unsigned int uiWidth = rTarget.uiWidth;
        unsigned int uiHeight = rTarget.uiHeight;
        pShadowParams[2] = 1.0f / static_cast<float>(uiWidth);
        pShadowParams[3] = 1.0f / static_cast<float>(uiHeight);

        float* pTransforms = GetPSConstant(apPerGeometryPS, 16);
        for (unsigned int i = 0; i < GetSplitCount(pShadowLight); ++i) {
            float* pDst = pTransforms + i * 12;
            pShadowLight->GetProjection(i, kxfer);
            const NiTransform& rWorld = GetWorldTransform(apPass->pGeometry);
            XMMATRIX mLightProj = XMLoadFloat4x4A(reinterpret_cast<const XMFLOAT4X4A*>(&kxfer));
            __m128 vTransScale = _mm_load_ps(&rWorld.m_Translate.x);
            __m128 vScale = _mm_shuffle_ps(vTransScale, vTransScale, _MM_SHUFFLE(3, 3, 3, 3));
            vTransScale = XMVectorOrInt(XMVectorAndInt(vTransScale, g_XMMask3), g_XMIdentityR3);
            XMMATRIX mWorld;
            mWorld.r[0] = _mm_mul_ps(_mm_load_ps(rWorld.m_Rotate.m_pEntry[0].m_pt), vScale);
            mWorld.r[1] = _mm_mul_ps(_mm_load_ps(rWorld.m_Rotate.m_pEntry[1].m_pt), vScale);
            mWorld.r[2] = _mm_mul_ps(_mm_load_ps(rWorld.m_Rotate.m_pEntry[2].m_pt), vScale);
            mWorld.r[3] = vTransScale;
            XMMATRIX mProj = XMMatrixMultiplyTranspose(mWorld, mLightProj);
            _mm_storeu_ps(pDst, mProj.r[0]);
            _mm_storeu_ps(pDst + 4, mProj.r[1]);
            _mm_storeu_ps(pDst + 8, mProj.r[2]);
        }

        if (pShadowLight->HasSplitDistances()) {
            fsplitdistances[0] = 0.0f;
            fsplitdistances[1] = 0.0f;
            fsplitdistances[2] = 0.0f;
            fsplitdistances[3] = 0.0f;
            unsigned int uiSplitCount = GetSplitCount(pShadowLight);
            unsigned int i = 0;
            for (; i < uiSplitCount; ++i)
                fsplitdistances[i] = GetSplitDistances(pShadowLight)[i];
            for (; i < 4; ++i)
                fsplitdistances[i] = fsplitdistances[i - 1];

            unsigned char ucSplitOffset = GetConstantTable(BSShader_pCurrentPixelShader)[17];
            if (ucSplitOffset != 0xFF) {
                float* pDest = apPerGeometryPS->pData + ucSplitOffset;
                pDest[0] = fsplitdistances[0];
                pDest[1] = fsplitdistances[1];
                pDest[2] = fsplitdistances[2];
                pDest[3] = fsplitdistances[3];
            }
        }

        BSGraphics_gRenderTargetManager.SetTextureDepth(14, iDepthIndex);
        {
            BSGraphics::RendererShadowState* pState = GetCurrentShadowState();
            unsigned int* __restrict pFlags = &PSSamplerUpdateFlags(pState);
            unsigned int* __restrict pFilter = &PSSamplers(pState).eFilterMode[14];
            if (*pFilter != 0) {
                *pFilter = 0;
                *pFlags |= 0x4000;
            }
            if (PSSamplers(pState).eAddressMode[14] != 0) {
                *pFlags |= 0x4000;
                PSSamplers(pState).eAddressMode[14] = 0;
            }
        }

        BSGraphics_gRenderTargetManager.SetTextureDepth(8, iDepthIndex);
        {
            BSGraphics::RendererShadowState* pState = GetCurrentShadowState();
            if (PSSamplers(pState).eFilterMode[8] != 0) {
                PSSamplerUpdateFlags(pState) |= 0x100;
                PSSamplers(pState).eFilterMode[8] = 0;
            }
            if (PSSamplers(pState).eAddressMode[8] != 4) {
                PSSamplerUpdateFlags(pState) |= 0x100;
                PSSamplers(pState).eAddressMode[8] = 4;
            }
        }
    }

    BSGraphics::Context* pContext = BSGraphics_pCurContext;
    if (pContext) {
        ReadOnlyDepth(GetShadowState(pContext)) = false;
        StateUpdateFlags(GetShadowState(pContext)) |= 1;
    } else {
        BSGraphics::Context* pMain = BSGraphics_pDefaultContext;
        StateUpdateFlags(GetShadowState(pMain)) |= 1;
        ReadOnlyDepth(GetShadowState(pMain)) = false;
    }
}
