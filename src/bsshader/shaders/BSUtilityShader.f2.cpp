// Functions of bsshader/shaders/BSUtilityShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include <math.h>
#include <float.h>
#include <d3d11.h>
#include <DirectXMath.h>
#include <emmintrin.h>
#include "shared/BSShader.h"
#include "shared/NiColorA.h"
#include "NiBound.h"
#include "types/BSLight.h"
#include "types/BSLeafAnimNode.h"
#include "types/BSFadeNode.h"
#include "types/NiTimeController.h"
#include "enums/BSGraphics.h"

// @f4 0x1428bab50  bsshader/shaders/BSUtilityShader.cpp:761
namespace ns_BSUtilityShader_SetupGeometry {

// Classes the shared headers do not declare yet. Names and offsets are the PDB layouts of these classes, cut down to
// what this function uses.
class BSInstanceGroupPass;
class BSMergeInstancedTriShape;



extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[]; // scratch vertex constants
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[]; // scratch pixel constants

namespace BSGraphics
{
    class StructuredBuffer;
    class ByteBuffer;
    class VertexBuffer;
    class IndexBuffer;

    enum ConstantGroupLevel
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE,
        CONSTANT_GROUP_LEVEL_MATERIAL,
        CONSTANT_GROUP_LEVEL_GEOMETRY
    };

    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    class VertexShader
    {
    public:
        unsigned int uiID;
        ID3D11VertexShader* pShader;
        unsigned int uiByteCodeSize;
        ConstantGroup ConstantBuffers[3];
        unsigned __int64 uiShaderDesc;
        unsigned char ConstantTable[32];
    };

    class PixelShader
    {
    public:
        unsigned int uiID;
        ID3D11PixelShader* pShader;
        ConstantGroup ConstantBuffers[3];
        unsigned char ConstantTable[32];
    };

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        char unknown08[0x34];
        unsigned char uiMinLOD;
    };

    class RendererShadowState
    {
    public:
        int uiDirty;                              // 0x0
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;                     // 0x14
        int uiPSTextureStateDirty;                // 0x18
        char unknown1C[0x8C];
        int eDepthStencilDepthMode;               // 0xA8
        int eDepthStencilStencilMode;             // 0xAC
        int eDepthStencilExMode;
        unsigned int uiStencilRef;                // 0xB4
        int eRasterStateFillMode;
        int eRasterStateCullMode;                 // 0xBC
        int eRasterStateDepthBiasMode;            // 0xC0
        int eRasterStateScissorMode;
        int eAlphaBlendMode;                      // 0xC8
        int eAlphaBlendAlphaToCoverage;
        int eAlphaBlendWriteMode;                 // 0xD0
        char unknownD4[0x28C];
        int ePSTextureAddressMode[16];            // 0x360
        int ePSTextureFilterMode[16];             // 0x3A0
        ID3D11ShaderResourceView* pPSTexture[16]; // 0x3E0
        unsigned int uiPSTextureMinLodMode[16];   // 0x460
        char unknown4A0[0x180];
        ID3D11Buffer* pVertexConstantBuffer[3];   // 0x620
        ID3D11Buffer* pPixelConstantBuffer[3];    // 0x638
    };

    class Context
    {
    public:
        char unknown0000[0x1B70];
        RendererShadowState ShadowState;
    };

    // Groups of render state the shadow copy marks as changed.
    enum ShadowStateDirty
    {
        DIRTY_DEPTH_STENCIL = 0x4,
        DIRTY_RASTER_STATE = 0x8,
        DIRTY_ALPHA_BLEND = 0x10
    };

    class Renderer
    {
    public:
        ConstantGroup* GetShaderConstantGroup(VertexShader* apShader, ConstantGroupLevel aeLevel);
        ConstantGroup* GetShaderConstantGroup(PixelShader* apShader, ConstantGroupLevel aeLevel);
        void VSSetBufferSR(unsigned int auiSlot, ByteBuffer* apBuffer);
        void VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);

        static RendererShadowState& GetShadowState();
        void SetDepthStencilDepthMode(int aeMode);
        void SetRasterStateCullMode(int aeMode);
        void SetRasterStateDepthBiasMode(int aeMode);
        void SetAlphaBlendMode(int aeMode);
        void SetAlphaBlendWriteMode(int aeMode);
        void SetTexture(unsigned int auiStage, Texture* apTexture);
        void SetTextureMode(unsigned int auiStage, int aeAddrMode, int aeFilterMode);
    };

    extern Renderer gRenderer;
    void CheckCurrentThread();
}

void BSGraphics_Renderer_VSSetBufferSR_VertexBuffer(BSGraphics::Renderer* pRenderer, unsigned int uiSlot, BSGraphics::VertexBuffer* pBuffer); // BSGraphics::Renderer::VSSetBufferSR
void BSGraphics_Renderer_VSSetBufferSR_IndexBuffer(BSGraphics::Renderer* pRenderer, unsigned int uiSlot, BSGraphics::IndexBuffer* pBuffer); // BSGraphics::Renderer::VSSetBufferSR
void* BSUtilityShaderVertexConstants_GetSize(int iConstant);

extern BSGraphics::VertexShader* BSShader_pCurrentVertexShader; // current vertex shader
extern BSGraphics::PixelShader* BSShader_pCurrentPixelShader;  // current pixel shader
extern unsigned int BSShaderManager_usRenderMode;
extern unsigned long long BSShaderManager_St_DebugTintColor_r;
extern unsigned long long BSShaderManager_St_DebugTintColor_b;
extern float BSShaderManager_St_fWaterIntersect;
extern float BSShaderManager_St_fLeafAnimDampenDistStartSPU;
extern float BSShaderManager_St_fLeafAnimDampenDistEndSPU;
extern float BSShaderManager_fWindAngle;
extern float BSShaderManager_St_fTimerValues_5;
extern float BSShaderManager_fWindMinSpeed;
extern class BSFadeNode* BSFadeNode_spNullFadeNode;
extern float real_3ada740e;
extern float real_40c90fd0;
extern float BSShaderManager_fWindMaxSpeed;
extern float BSShaderManager_fWindFrequency;

// Per-thread renderer state.
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;

namespace BSGraphics
{
    __forceinline RendererShadowState& Renderer::GetShadowState()
    {
        Context* pContext = BSGraphics_pCurContext;
        if (!pContext)
            return BSGraphics_pDefaultContext->ShadowState;
        return pContext->ShadowState;
    }

    __forceinline void Renderer::SetDepthStencilDepthMode(int aeMode)
    {
        RendererShadowState& State = GetShadowState();
        if (State.eDepthStencilDepthMode != aeMode)
        {
            State.uiDirty |= DIRTY_DEPTH_STENCIL;
            State.eDepthStencilDepthMode = aeMode;
        }
    }

    __forceinline void Renderer::SetRasterStateCullMode(int aeMode)
    {
        RendererShadowState& State = GetShadowState();
        if (State.eRasterStateCullMode != aeMode)
        {
            State.uiDirty |= DIRTY_RASTER_STATE;
            State.eRasterStateCullMode = aeMode;
        }
    }

    __forceinline void Renderer::SetRasterStateDepthBiasMode(int aeMode)
    {
        RendererShadowState& State = GetShadowState();
        if (State.eRasterStateDepthBiasMode != aeMode)
        {
            State.uiDirty |= DIRTY_RASTER_STATE;
            State.eRasterStateDepthBiasMode = aeMode;
        }
    }

    __forceinline void Renderer::SetAlphaBlendMode(int aeMode)
    {
        RendererShadowState& State = GetShadowState();
        if (State.eAlphaBlendMode != aeMode)
        {
            State.uiDirty |= DIRTY_ALPHA_BLEND;
            State.eAlphaBlendMode = aeMode;
        }
    }

    __forceinline void Renderer::SetAlphaBlendWriteMode(int aeMode)
    {
        RendererShadowState& State = GetShadowState();
        if (State.eAlphaBlendWriteMode != aeMode)
        {
            State.uiDirty |= DIRTY_ALPHA_BLEND;
            State.eAlphaBlendWriteMode = aeMode;
        }
    }

    __forceinline void Renderer::SetTexture(unsigned int auiStage, Texture* apTexture)
    {
        ID3D11ShaderResourceView* pResource = apTexture ? apTexture->pSRView : 0;
        RendererShadowState& State = GetShadowState();
        if (State.pPSTexture[auiStage] != pResource)
        {
            State.uiPSTextureDirty |= 1 << auiStage;
            State.pPSTexture[auiStage] = pResource;
            if (apTexture)
            {
                unsigned int uiMinLOD = apTexture->uiMinLOD;
                if (State.uiPSTextureMinLodMode[auiStage] != uiMinLOD)
                {
                    State.uiPSTextureMinLodMode[auiStage] = uiMinLOD;
                    State.uiPSTextureStateDirty |= 1 << auiStage;
                }
            }
        }
    }

    __forceinline void Renderer::SetTextureMode(unsigned int auiStage, int aeAddrMode, int aeFilterMode)
    {
        RendererShadowState& State = GetShadowState();
        if (State.ePSTextureAddressMode[auiStage] != aeAddrMode)
        {
            State.uiPSTextureStateDirty |= 1 << auiStage;
            State.ePSTextureAddressMode[auiStage] = aeAddrMode;
        }
        if (State.ePSTextureFilterMode[auiStage] != aeFilterMode)
        {
            State.uiPSTextureStateDirty |= 1 << auiStage;
            State.ePSTextureFilterMode[auiStage] = aeFilterMode;
        }
    }
}

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0A0();
    virtual void unknownVirtual0A8();
    virtual void unknownVirtual0B0();
    virtual void unknownVirtual0B8();
    virtual void unknownVirtual0C0();
    virtual void unknownVirtual0C8();
    virtual void unknownVirtual0D0();
    virtual void unknownVirtual0D8();
    virtual void unknownVirtual0E0();
    virtual void unknownVirtual0E8();
    virtual void unknownVirtual0F0();
    virtual void unknownVirtual0F8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1A0();
    virtual void unknownVirtual1A8();
    virtual void unknownVirtual1B0();
    virtual void unknownVirtual1B8();
    virtual void unknownVirtual1C0();
    virtual void unknownVirtual1C8();
    virtual void unknownVirtual1D0();
    virtual void unknownVirtual1D8();
    virtual void unknownVirtual1E0();
    virtual void unknownVirtual1E8();
    virtual void unknownVirtual1F0();
    virtual BSMergeInstancedTriShape* IsMergeInstancedTriShape();
    virtual void unknownVirtual200();
    virtual void unknownVirtual208();
    virtual void unknownVirtual210();
    virtual void unknownVirtual218();
    virtual const BSLeafAnimNode* IsLeafAnimNode() const;
    virtual BSLeafAnimNode* IsLeafAnimNode();

    char unknown008[0x68];
    NiTransform m_kWorld;         // 0x70
    NiBound m_kWorldBound;        // 0xB0
    char unknown0C0[0x60];
};



class BSGeometry : public NiAVObject
{
public:
    char unknown120[0x28];
    void* pRendererData;          // 0x148
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;         // 0x158
};

class BSMergeInstancedTriShape : public BSGeometry
{
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
    char unknown168[8];
    BSGraphics::StructuredBuffer* pShapeDataBuffer; // 0x170
    BSGraphics::ByteBuffer* pLookupTableBuffer;     // 0x178
    unsigned int pVertexShaderConstants[8];         // 0x180
};

class NiTexture
{
public:
    char unknown00[0x38];
    BSGraphics::Texture* pRendererTexture; // 0x38
};

class NiAlphaProperty
{
public:
    char unknown00[0x28];
    unsigned short m_uFlags;               // 0x28
    unsigned char m_ucAlphaTestRef;        // 0x2A
};

class BSEffectShaderData
{
public:
    char unknown00[0x20];
    NiTexture* spBlockOutTexture;          // 0x20
    char unknown28[0x54];
    unsigned char ucAlphaTestRef;          // 0x7C
};

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0A0();
    virtual void unknownVirtual0A8();
    virtual void unknownVirtual0B0();
    virtual void unknownVirtual0B8();
    virtual void unknownVirtual0C0();
    virtual void unknownVirtual0C8();
    virtual void unknownVirtual0D0();
    virtual void unknownVirtual0D8();
    virtual void unknownVirtual0E0();
    virtual void unknownVirtual0E8();
    virtual void unknownVirtual0F0();
    virtual void unknownVirtual0F8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1A0();
    virtual void unknownVirtual1A8();
    virtual unsigned int GetMaterialType();

    char unknown08[0x28];
    unsigned __int64 ulFlags;              // 0x30
    char unknown38[0x10];
    BSFadeNode* pFadeNode;                 // 0x48
    BSEffectShaderData* pEffectData;       // 0x50
    char unknown58[0x18];
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    char unknown70[0x64];
    float fEnvmapLODFade;                  // 0xD4
    char unknownD8[0x10];
};

class BSGrassShaderProperty : public BSLightingShaderProperty
{
public:
    char unknownE8[0xC];
    float fWavePeriod;                     // 0xF4
};

class BSRenderPass
{
public:
    NiAlphaProperty* GetAlphaProperty() const;

    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    BSInstanceGroupPass* pInstanceGroupPass;
    void* pDebrisInstanceGroupPass;
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
    unsigned char ucLODMode;
    bool bFirstPerson;
    unsigned char ucNumLights;
};

class BSShaderAccumulator
{
public:
    char unknown000[0xB4];
    NiColorA kSilhouetteColor;             // 0xB4
    char unknown0C4[0x4AC];
    __m128 kEyePosition;                   // 0x570
};

class BSUtilities
{
public:
    static void GetInverseWorldMatrix(const NiTransform& kTransform, bool bInvert, DirectX::XMMATRIX& kResult);
};

BSShaderAccumulator* BSShaderManager_GetCurrentAccumulator(); // the current accumulator

class BSUtilityShader
{
public:
    virtual ~BSUtilityShader();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void SetupGeometry(BSRenderPass* apCurrentPass);

    // Where a constant of the current shader lives in its constant group. Constants the shader does not use
    // go to a scratch array.
    __forceinline float* GetVertexConstant(BSGraphics::ConstantGroup* apGroup, unsigned int auiConstant)
    {
        unsigned char ucIndex = BSShader_pCurrentVertexShader->ConstantTable[auiConstant];
        if (ucIndex != 0xFF)
            return &apGroup->pData[ucIndex];
        return BSGraphics_Renderer_GetShaderConstantPointer_tmp;
    }

    __forceinline float* GetPixelConstant(BSGraphics::ConstantGroup* apGroup, unsigned int auiConstant)
    {
        unsigned char ucIndex = BSShader_pCurrentPixelShader->ConstantTable[auiConstant];
        if (ucIndex != 0xFF)
            return &apGroup->pData[ucIndex];
        return BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
    }

    char unknown008[0x110];
    unsigned int uiCurrentTechniqueID;     // 0x118
    unsigned int uiCurrentDecl;
};

// Copies one float4 of the eight-float geometry block (starting at uiFirst) into a constant.
static __forceinline void CopyGeometryConstant(float* pDest, const unsigned int* pSrc, unsigned int uiFirst)
{
    for (unsigned int i = uiFirst; i < 8; ++i)
    {
        if (i >= uiFirst + 4)
            break;
        reinterpret_cast<unsigned int*>(pDest)[i - uiFirst] = pSrc[i];
    }
}

// The world transform as a 4x4 matrix with the scale folded into the rotation.
static __forceinline DirectX::XMMATRIX ObjectMatrix(const NiTransform& kWorld)
{
    DirectX::XMVECTOR vTranslate = _mm_load_ps(&kWorld.m_Translate.x);
    DirectX::XMVECTOR vScale = DirectX::XMVectorSplatW(vTranslate);
    DirectX::XMMATRIX kMatrix(
        _mm_mul_ps(_mm_load_ps(kWorld.m_Rotate.m_pEntry[0].m_pt), vScale),
        _mm_mul_ps(_mm_load_ps(kWorld.m_Rotate.m_pEntry[1].m_pt), vScale),
        _mm_mul_ps(_mm_load_ps(kWorld.m_Rotate.m_pEntry[2].m_pt), vScale),
        DirectX::XMVectorOrInt(DirectX::XMVectorAndInt(vTranslate, DirectX::g_XMMask3), DirectX::g_XMIdentityR3));
    return kMatrix;
}

// Approximate 1/sqrt(x): bit-level first guess and one Newton step.
static __forceinline float FastInvSqrt(float x)
{
    float fHalf = 0.5f * x;
    int i = *reinterpret_cast<int*>(&x);
    i = 0x5F3759DF - (i >> 1);
    x = *reinterpret_cast<float*>(&i);
    return x * (1.5f - fHalf * x * x);
}

static __forceinline float FastSqrt(float fValue)
{
    return fValue * FastInvSqrt(fValue);
}

// src: PC_PDB_2019 0x1428bab50
void BSUtilityShader::SetupGeometry(BSRenderPass* apCurrentPass)
{
    BSShaderProperty* pProperty = apCurrentPass->pShaderProperty;

    if (pProperty)
    {
        if ((pProperty->ulFlags & 0x1000000000ull) > 0)
            BSGraphics::gRenderer.SetRasterStateCullMode(0);
    }

    if (apCurrentPass->pGeometry->ucType == 0xF)
        return;

    NiColorA silhouetteColor;
    BSGraphics::ConstantGroup* pVertexGroup = BSGraphics::gRenderer.GetShaderConstantGroup(BSShader_pCurrentVertexShader, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    BSGraphics::ConstantGroup* pPixelGroup = BSGraphics::gRenderer.GetShaderConstantGroup(BSShader_pCurrentPixelShader, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    BSGeometry* pGeometry = apCurrentPass->pGeometry;

    BSMergeInstancedTriShape* pMerged = pGeometry->IsMergeInstancedTriShape();
    if (pMerged)
    {
        BSGraphics::TriShape* pBuffers = static_cast<BSGraphics::TriShape*>(pMerged->pRendererData);
        BSGraphics_Renderer_VSSetBufferSR_VertexBuffer(&BSGraphics::gRenderer, 5, pBuffers->pVB);
        BSGraphics_Renderer_VSSetBufferSR_IndexBuffer(&BSGraphics::gRenderer, 6, pBuffers->pIB);
        BSGraphics::gRenderer.VSSetBufferSR(7, pMerged->pLookupTableBuffer);
        BSGraphics::gRenderer.VSSetStructuredBufferSR(8, pMerged->pShapeDataBuffer);

        if (BSShader_pCurrentVertexShader->ConstantTable[8] != 0xFF)
        {
            BSUtilityShaderVertexConstants_GetSize(8);
            float* pDest = GetVertexConstant(pVertexGroup, 8);
            const unsigned int* pSrc = pMerged->pVertexShaderConstants;
            CopyGeometryConstant(pDest, pSrc, 0);
        }

        if (BSShader_pCurrentVertexShader->ConstantTable[9] != 0xFF)
        {
            BSUtilityShaderVertexConstants_GetSize(9);
            float* pDest = GetVertexConstant(pVertexGroup, 9);
            const unsigned int* pSrc = pMerged->pVertexShaderConstants;
            CopyGeometryConstant(pDest, pSrc, 4);
        }
    }

    const NiTransform* pWorld = &pGeometry->m_kWorld;
    BSEffectShaderData* pEffectData = 0;
    if (BSShader_pCurrentVertexShader->ConstantTable[0] != 0xFF)
    {
        BSUtilityShaderVertexConstants_GetSize(0);
        float* pDest = GetVertexConstant(pVertexGroup, 0);
        *reinterpret_cast<DirectX::XMMATRIX*>(pDest) = DirectX::XMMatrixTranspose(ObjectMatrix(*pWorld));
    }
    unsigned int uiTechnique = uiCurrentTechniqueID;
    if ((uiTechnique & 0x1C000) == 0)
    {
        if (BSShaderManager_usRenderMode == 0x23)
            BSGraphics::gRenderer.SetAlphaBlendWriteMode(0);

        if (uiCurrentTechniqueID & 0x400000)
        {
            BSGraphics::gRenderer.SetDepthStencilDepthMode(1);
            BSGraphics::gRenderer.SetRasterStateDepthBiasMode(1);
            BSGraphics::gRenderer.SetAlphaBlendMode(1);
            unsigned long long* pDest = reinterpret_cast<unsigned long long*>(GetPixelConstant(pPixelGroup, 2));
            pDest[0] = BSShaderManager_St_DebugTintColor_r;
            pDest[1] = BSShaderManager_St_DebugTintColor_b;
        }

        if (uiCurrentTechniqueID & 0x100000)
        {
            pEffectData = pProperty->pEffectData;
            if (pEffectData)
            {
                NiTexture* pTexture = pEffectData->spBlockOutTexture;
                if (pTexture)
                {
                    BSGraphics::gRenderer.SetTexture(0, pTexture->pRendererTexture);
                    BSGraphics::gRenderer.SetTextureMode(0, 3, 3);
                    BSGraphics::gRenderer.SetRasterStateDepthBiasMode(1);
                    BSGraphics::gRenderer.SetDepthStencilDepthMode(1);
                    BSGraphics::gRenderer.SetAlphaBlendWriteMode(0);
                }
            }
        }

        uiTechnique = uiCurrentTechniqueID;
        if ((uiTechnique & 0x200) && (uiTechnique & 0x1000))
        {
            BSGraphics::RendererShadowState& State = BSGraphics::gRenderer.GetShadowState();
            if (State.eDepthStencilStencilMode != ::BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE || State.uiStencilRef != 0xFF)
            {
                State.uiDirty |= BSGraphics::DIRTY_DEPTH_STENCIL;
                State.eDepthStencilStencilMode = ::BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE;
                State.uiStencilRef = 0xFF;
            }
            BSGraphics::gRenderer.SetAlphaBlendWriteMode(0);
            BSGraphics::gRenderer.SetDepthStencilDepthMode(0);
            *GetVertexConstant(pVertexGroup, 7) = BSShaderManager_St_fWaterIntersect;
        }
        else
        {
            if (uiTechnique & 0x200)
            {
                float* pDest = GetVertexConstant(pVertexGroup, 2);
                if (uiTechnique & 0x400)
                {
                    DirectX::XMMATRIX d3dInvWorld;
                    BSUtilities::GetInverseWorldMatrix(*pWorld, false, d3dInvWorld);
                    __m128 vEye = BSShaderManager_GetCurrentAccumulator()->kEyePosition;
                    __m128 vResult = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vEye, vEye, 0xAA), d3dInvWorld.r[2]), d3dInvWorld.r[3]);
                    vResult = _mm_add_ps(vResult, _mm_mul_ps(_mm_shuffle_ps(vEye, vEye, 0x55), d3dInvWorld.r[1]));
                    vResult = _mm_add_ps(vResult, _mm_mul_ps(_mm_shuffle_ps(vEye, vEye, 0x00), d3dInvWorld.r[0]));
                    vResult = _mm_div_ps(vResult, _mm_shuffle_ps(vResult, vResult, 0xFF));
                    _mm_store_ss(&pDest[0], vResult);
                    __m128 vY = _mm_shuffle_ps(vResult, vResult, _MM_SHUFFLE(1, 1, 1, 1));
                    _mm_store_ss(&pDest[1], vY);
                    __m128 vZ = _mm_shuffle_ps(vResult, vResult, _MM_SHUFFLE(2, 2, 2, 2));
                    _mm_store_ss(&pDest[2], vZ);
                }
                if (pProperty->GetMaterialType() == 8)
                    pDest[3] = static_cast<BSLightingShaderProperty*>(pProperty)->fEnvmapLODFade;
                else
                    pDest[3] = 1.0f;

                // Depth mode 3 when the property's top flag bit is set, 1 otherwise.
                if ((pProperty->ulFlags & 0x8000000000000000ull) > 0)
                {
                    BSGraphics::RendererShadowState& State = BSGraphics::gRenderer.GetShadowState();
                    if (State.eDepthStencilDepthMode != ::BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE)
                    {
                        State.eDepthStencilDepthMode = ::BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE;
                        State.uiDirty |= BSGraphics::DIRTY_DEPTH_STENCIL;
                    }
                }
                else
                {
                    BSGraphics::RendererShadowState& State = BSGraphics::gRenderer.GetShadowState();
                    if (State.eDepthStencilDepthMode != ::BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST)
                    {
                        State.eDepthStencilDepthMode = ::BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST;
                        State.uiDirty |= BSGraphics::DIRTY_DEPTH_STENCIL;
                    }
                }
            }

            uiTechnique = uiCurrentTechniqueID;
            if (uiTechnique & 0x20000)
            {
                float fParam = static_cast<float>(apCurrentPass->ucExtraParam);
                float fLow = (128.0f - fParam) * (1.0f / 128.0f);
                if (fLow > 1.0f)
                    fLow = 1.0f;
                else if (fLow < 0.0f)
                    fLow = 0.0f;
                float fMid = (128.0f - fabsf(fParam - 128.0f)) * (1.0f / 128.0f);
                if (fMid > 1.0f)
                    fMid = 1.0f;
                else if (fMid < 0.0f)
                    fMid = 0.0f;
                float fHigh = (fParam - 128.0f) * (1.0f / 127.0f);
                if (fHigh > 1.0f)
                    fHigh = 1.0f;
                else if (fHigh < 0.0f)
                    fHigh = 0.0f;
                float* pDest = GetPixelConstant(pPixelGroup, 2);
                pDest[0] = fHigh;
                pDest[1] = fLow;
                pDest[2] = fMid;
                pDest[3] = 1.0f;
            }
            else if (uiTechnique & 0x80000)
            {
                float* pDest = GetPixelConstant(pPixelGroup, 2);
                silhouetteColor = BSShaderManager_GetCurrentAccumulator()->kSilhouetteColor;
                pDest[0] = silhouetteColor.r;
                pDest[1] = silhouetteColor.g;
                pDest[2] = silhouetteColor.b;
                pDest[3] = 1.0f;
            }
            else if (uiTechnique & 0x1000000)
            {
                if (BSShaderManager_usRenderMode != 0x23)
                    BSGraphics::gRenderer.SetAlphaBlendWriteMode(2);
                if (uiCurrentTechniqueID & 0x20000000)
                {
                    float* pDest = GetPixelConstant(pPixelGroup, 2);
                    pDest[0] = 1.0f;
                    pDest[1] = 1.0f;
                    pDest[2] = 1.0f;
                    pDest[3] = 1.0f;
                }
            }
        }
    }

    if ((uiCurrentTechniqueID & 0x4000000) && BSShader_pCurrentVertexShader->ConstantTable[6] != 0xFF)
    {
        float* pDest = &pVertexGroup->pData[BSShader_pCurrentVertexShader->ConstantTable[6]];
        BSFadeNode* pFadeNode = pProperty->pFadeNode;
        const BSLeafAnimNode* pLeaf = pFadeNode ? static_cast<const BSFadeNode*>(pFadeNode)->IsLeafAnimNode() : 0;
        float fDistance = pLeaf ? FastSqrt(pLeaf->fSqrDistanceToCamera) : 0.0f;
        float fNear = BSShaderManager_St_fLeafAnimDampenDistStartSPU;
        float fFar = BSShaderManager_St_fLeafAnimDampenDistEndSPU;
        float fAmplitude = pLeaf ? pLeaf->GetAdjustedAmplitude() : 1.0f;
        float fScaled = fAmplitude + (fDistance - fNear) / (fFar - fNear) * (0.0f - fAmplitude);
        if (fScaled < 0.0f)
            fScaled = 0.0f;
        if (fAmplitude >= fScaled)
            fAmplitude = fScaled;
        pDest[0] = (pFadeNode && pFadeNode->m_kWorldBound.m_fRadius > 0.0f) ? pFadeNode->m_kWorldBound.m_fRadius * 2.0f : FLT_MAX;
        pDest[1] = 0.0f;
        pDest[2] = pLeaf ? fAmplitude : 0.0f;
        pDest[3] = pLeaf ? pLeaf->fLeafFrequency : 1.0f;
    }

    if ((uiCurrentTechniqueID & 0x40000000) || (uiCurrentTechniqueID & 0x4000000))
    {
        if (BSShader_pCurrentVertexShader->ConstantTable[11] != 0xFF)
        {
            BSFadeNode* pFadeNode = pProperty->pFadeNode;
            BSLeafAnimNode* pLeaf = (pFadeNode != BSFadeNode_spNullFadeNode && pFadeNode) ? pFadeNode->IsLeafAnimNode() : 0;
            BSGrassShaderProperty* pPassProperty = static_cast<BSGrassShaderProperty*>(apCurrentPass->pShaderProperty);
            float* pDest = GetVertexConstant(pVertexGroup, 11);
            pDest[0] = BSShaderManager_fWindAngle;
            pDest[1] = pPassProperty->fWavePeriod;
            pDest[2] = pLeaf ? pLeaf->fPreviousTimer : 0.0f;
            pDest[3] = real_3ada740e * BSShaderManager_St_fTimerValues_5 * real_40c90fd0;
            float* pWind = GetVertexConstant(pVertexGroup, 12);
            pWind[0] = BSShaderManager_fWindMinSpeed * 300.0f;
            pWind[1] = BSShaderManager_fWindMaxSpeed * 300.0f;
            pWind[2] = BSShaderManager_fWindFrequency;
        }
    }

    float fAlphaScale = 1.0f / 255.0f;
    float fAlphaBias = 0.0039215293f;
    if (BSShader_pCurrentPixelShader->ConstantTable[0] != 0xFF)
    {
        NiAlphaProperty* pAlpha = apCurrentPass->GetAlphaProperty();
        if ((pAlpha && (pAlpha->m_uFlags & 1)) || (uiCurrentTechniqueID & 0x80))
        {
            float* pDest = GetPixelConstant(pPixelGroup, 0);
            if (pEffectData)
                pDest[0] = static_cast<float>(pEffectData->ucAlphaTestRef) * fAlphaScale;
            else if (pAlpha->m_uFlags & 1)
                pDest[0] = 254.0f / 255.0f;
            else
            {
                pDest[0] = static_cast<float>(pAlpha->m_ucAlphaTestRef) * fAlphaScale + fAlphaBias;
                if (pAlpha->m_ucAlphaTestRef == 4)
                    pDest[0] += fAlphaScale;
            }
        }
        else
        {
            *GetPixelConstant(pPixelGroup, 0) = 0.0f;
        }
    }

    if (uiCurrentTechniqueID & 0x10000000)
    {
        BSEffectShaderData* pBlockOutData = pProperty->pEffectData;
        if (pBlockOutData)
        {
            NiTexture* pTexture = pBlockOutData->spBlockOutTexture;
            BSGraphics::gRenderer.SetTexture(4, pTexture ? pTexture->pRendererTexture : 0);
            BSGraphics::gRenderer.SetTextureMode(4, 3, 3);
            float* pDest = GetPixelConstant(pPixelGroup, 0);
            pDest[3] = static_cast<float>(pBlockOutData->ucAlphaTestRef) * fAlphaScale + fAlphaBias;
        }
    }

    BSGraphics::CheckCurrentThread();
    if (pVertexGroup->pBuffer)
        BSGraphics_pContext->Unmap(pVertexGroup->pBuffer, 0);
    if (pPixelGroup->pBuffer)
        BSGraphics_pContext->Unmap(pPixelGroup->pBuffer, 0);
    BSGraphics::CheckCurrentThread();
    BSGraphics::RendererShadowState& State = BSGraphics::gRenderer.GetShadowState();
    if (pVertexGroup->pBuffer != State.pVertexConstantBuffer[2])
    {
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &pVertexGroup->pBuffer);
        State.pVertexConstantBuffer[2] = pVertexGroup->pBuffer;
    }
    if (pPixelGroup->pBuffer != State.pPixelConstantBuffer[2])
    {
        BSGraphics_pContext->PSSetConstantBuffers(2, 1, &pPixelGroup->pBuffer);
        State.pPixelConstantBuffer[2] = pPixelGroup->pBuffer;
    }
}
}   // namespace ns_BSUtilityShader_SetupGeometry

// @f4 0x1428bbb10  bsshader/shaders/BSUtilityShader.cpp:438
namespace ns_BSUtilityShader_CreateCommandBuffer {
class BSRenderPass;
struct NiAlphaProperty;
struct BSMergeInstancedTriShape;
class BSShader;
extern char bfail;
extern char BSGraphics_gRenderer[];
extern unsigned BSShaderManager_St_uiTextureTransformCurrentBuffer, BSShaderManager_usRenderMode;
extern const float real_3f800000, real_3b808081, real_3b80802c;
extern const __m128 DirectX_g_XMMask3;
extern const __m128i DirectX_g_XMIdentityR3;
extern NiAlphaProperty *BSRenderPass_GetAlphaProperty(const BSRenderPass *);
extern unsigned BSUtilityShaderMacros_GetVertexShaderID(unsigned), BSUtilityShaderMacros_GetPixelShaderID(unsigned);
extern unsigned BSUtilityShaderVertexConstants_GetSize(unsigned), BSUtilityShaderPixelConstants_GetSize(unsigned, unsigned);
extern void BSGraphics_Renderer_BuildTextureCommandBuffer(void *, unsigned, void *, int, int, void *);
extern void BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_VertexBuffer(void *, unsigned, void *, void *);
extern void BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_IndexBuffer(void *, unsigned, void *, void *);
extern void BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_ByteBuffer(void *, unsigned, void *, void *);
extern void BSGraphics_Renderer_BuildVSStructuredBufferSRCommandBuffer(void *, unsigned, void *, void *);
extern unsigned BSMergeInstancedTriShape_GetStartIndex(const BSMergeInstancedTriShape *, unsigned);
extern void *BSShader_BuildCommandBuffer(BSShader *, void *);
struct NiAlphaProperty {
  char object[0x18];
  NiTimeController* controller;
  char state[8];
  unsigned short flags;
  unsigned char threshold;
};
struct NiTexture {
  char state[0x38];
  void *pRendererTexture;
};
struct BSLightingShaderMaterialBase {
  char state[12];
  float offset[2][2], scale[2][2];
  char surface[0x1c];
  NiTexture *texture;
  char textures[0x20];
  int addressMode;
};
struct BSEffectShaderData {
  char state[0x20];
  NiTexture *spBlockOutTexture;
  char params[0x54];
  unsigned char ucAlphaTestRef;
};
struct BSLightingShaderProperty {
  char object[0x18];
  NiTimeController* controller;
  char property[0x10];
  unsigned __int64 flags;
  char state[0x18];
  BSEffectShaderData *effect;
  BSLightingShaderMaterialBase *material;
};
struct BSGeometry {
  struct Methods {
    void *base[63];
    BSMergeInstancedTriShape *(*AsMergeInstancedTriShape)(BSGeometry *);
  } *methods;
  char object[0x68];
  NiTransform world;
  char state[0x88];
  BSLightingShaderProperty *property;
  void *skin, *renderer;
  unsigned __int64 vertexDesc;
  unsigned char type;
};
struct BSMergeInstancedTriShape {
  char object[0x148];
  struct GeometryData {
    void *state, *vertices, *indices;
  } *data;
  char state[0x20];
  void *indirectArgs, *instanceData;
  enum { kConstantCount = 8, kVectorSize = 4 };
  unsigned instanceConstants[kConstantCount];
};
class BSRenderPass {
public:
  char state[0x18];
  BSGeometry *geometry;
  char passState[0x28];
  unsigned technique;
  unsigned char group, flags, lod;
};
namespace BSGraphics {
struct VertexShader {
  unsigned id;
  char state[0x64];
  unsigned char offsets[32];
};
struct PixelShader {
  unsigned id;
  char state[0x54];
  unsigned char offsets[32];
};
} // namespace BSGraphics
using BSGraphics::PixelShader;
using BSGraphics::VertexShader;

template <class Program> struct BSShaderTable {
  struct Entry {
    Program *program;
    Entry *next;
  };
  char state[12];
  unsigned capacity;
  void *allocator;
  Entry *sentinel;
  void *freeList;
  Entry *entries;
  __forceinline Entry *Find(unsigned id) const {
    Entry *foundEntry = 0;
    if (entries) {
      Entry *entry = entries + ((capacity - 1) & id);
      if (entry && entry->next) {
        do {
          if (entry->program->id == id) {
            foundEntry = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return foundEntry;
  }
  __forceinline bool GetAt(unsigned id, Program *&program) const {
    Entry *entry = Find(id);
    if (entry)
      program = entry->program;
    return entry != 0;
  }
};
class BSShader {
public:
  char base[0x20];
  BSShaderTable<VertexShader> vertexPrograms;
  char otherTables[0x60];
  BSShaderTable<PixelShader> pixelPrograms;
  char shaderState[0x38];
};
class BSUtilityShader : public BSShader {
public:
  void *CreateCommandBuffer(BSRenderPass *apCurrentPass);
  unsigned uiCurrentTechniqueID, uiCurrentDecl;
};
namespace BSGraphics {
struct CommandBufferShaderResource {
  char state[16];
};
struct CommandBufferTexture {
  char state[24];
};
} // namespace BSGraphics
using BSGraphics::CommandBufferShaderResource;
using BSGraphics::CommandBufferTexture;

struct BuildCommandBufferParam {
  BSGeometry *geometry;
  unsigned vertexCount, pixelCount, textureCount, resourceCount, lod;
  float *vertexData, *pixelData;
  CommandBufferTexture *textures;
  CommandBufferShaderResource *resources;
  VertexShader *shader;
  unsigned alphaMode, depthStencilMode, rasterMode, stencilRef, worldOffset, previousOffset;
  unsigned instanceCount, flags;
};
static __forceinline void ExtendVertex(unsigned &count, unsigned index, unsigned offset) {
  unsigned end = BSUtilityShaderVertexConstants_GetSize(index) + (offset >> 2);
  if (end > count)
    count = end;
}
// src: PC_PDB_2019 0x1428bbb10
void *BSUtilityShader::CreateCommandBuffer(BSRenderPass *apCurrentPass) {
  if (bfail)
    return 0;
  BSGeometry *geometry = apCurrentPass->geometry;
  BSLightingShaderProperty *property = geometry->property;
  BSLightingShaderMaterialBase *material = property->material;
  NiAlphaProperty *alpha = BSRenderPass_GetAlphaProperty(apCurrentPass);
  if ((geometry->type < 3 || geometry->type > 5) && geometry->type != 8)
    return 0;
  unsigned id = apCurrentPass->technique;
  if (apCurrentPass->group == 10 || property->controller || (alpha && alpha->controller) ||
      (id & (1u << 9)))
    return 0;
  if (id & (1u << 28))
    return 0;
  unsigned textureCount = 0, resourceCount = 0, vertexCount = 0, pixelCount = 0;
  unsigned vsid = BSUtilityShaderMacros_GetVertexShaderID(id), psid = BSUtilityShaderMacros_GetPixelShaderID(id);
  // Both programs must be present for this technique. GetAt leaves its output untouched on a miss.
  VertexShader *pvshader;
  PixelShader *ppshader;
  vertexPrograms.GetAt(vsid, pvshader);
  pixelPrograms.GetAt(psid, ppshader);
  CommandBufferTexture texbuf[16];
  CommandBufferShaderResource srbuf[16];
  __declspec(align(16)) float pvconstants[1024], ppconstants[1024];
  if ((id & 2) && (id & 0x2040280)) {
    unsigned uv = BSShaderManager_St_uiTextureTransformCurrentBuffer;
    if (material->offset[uv][0] != 0 || material->offset[uv][1] != 0 ||
        material->scale[uv][0] != real_3f800000 || material->scale[uv][1] != real_3f800000)
      return 0;
    if (id & 0x2040080) {
      BSGraphics_Renderer_BuildTextureCommandBuffer(BSGraphics_gRenderer, 0, material->texture ? &material->texture->pRendererTexture : 0,
                    material->addressMode, 3, texbuf);
      ++textureCount;
    }
  }
  BSEffectShaderData *effect = property->effect;
  if (!(id & 4)) {
    const __m128 *world = reinterpret_cast<const __m128 *>(&geometry->world);
    __m128 t = world[3];
    __m128 s = _mm_shuffle_ps(world[3], world[3], 255);
    t = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(_mm_and_ps(t, DirectX_g_XMMask3)), DirectX_g_XMIdentityR3));
    __m128 x = _mm_mul_ps(world[0], s);
    __m128 y = _mm_mul_ps(world[1], s);
    __m128 z = _mm_mul_ps(world[2], s);
    unsigned offset = pvshader->offsets[0];
    float *dest = pvconstants + offset;
    ExtendVertex(vertexCount, 0, offset);
    __m128 out[4];
    __m128 xylo = _mm_shuffle_ps(x, y, 0x44);
    __m128 xyhi = _mm_shuffle_ps(x, y, 0xee);
    __m128 ztlo = _mm_shuffle_ps(z, t, 0x44);
    __m128 zthi = _mm_shuffle_ps(z, t, 0xee);
    out[0] = _mm_shuffle_ps(xylo, ztlo, 0x88);
    out[1] = _mm_shuffle_ps(xylo, ztlo, 0xdd);
    out[2] = _mm_shuffle_ps(xyhi, zthi, 0x88);
    out[3] = _mm_shuffle_ps(xyhi, zthi, 0xdd);
    _mm_store_ps(dest + 4, out[1]);
    _mm_store_ps(dest, out[0]);
    _mm_store_ps(dest + 12, out[3]);
    _mm_store_ps(dest + 8, out[2]);
  }
  if (!(id & 0x1c000)) {
    if ((id & (1u << 20)) && effect && effect->spBlockOutTexture)
      return 0;
    if ((id & (1u << 17)) || (id & (1u << 19)) || ((id & (1u << 24)) && BSShaderManager_usRenderMode - 33 <= 2))
      return 0;
  }
  unsigned worldOffset = ~0u;
  if (pvshader->offsets[6] != 255) {
    unsigned offset = pvshader->offsets[6];
    ExtendVertex(vertexCount, 6, offset);
    worldOffset = 4 * offset;
  }
  unsigned previousOffset = ~0u;
  if (pvshader->offsets[11] != 255) {
    unsigned offset = pvshader->offsets[11];
    ExtendVertex(vertexCount, 11, offset);
    previousOffset = 4 * offset;
    ExtendVertex(vertexCount, 12, pvshader->offsets[12]);
  }
  BSMergeInstancedTriShape *shape = geometry->methods->AsMergeInstancedTriShape(geometry);
  if (shape) {
    const unsigned count = BSMergeInstancedTriShape::kConstantCount;
    const unsigned width = BSMergeInstancedTriShape::kVectorSize;
    BSMergeInstancedTriShape::GeometryData *data = shape->data;
    BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_VertexBuffer(BSGraphics_gRenderer, 5, data->vertices, &srbuf[0]);
    BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_IndexBuffer(BSGraphics_gRenderer, 6, data->indices, &srbuf[1]);
    BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_ByteBuffer(BSGraphics_gRenderer, 7, shape->instanceData, &srbuf[2]);
    BSGraphics_Renderer_BuildVSStructuredBufferSRCommandBuffer(BSGraphics_gRenderer, 8, shape->indirectArgs, &srbuf[3]);
    resourceCount = 4;
    if (pvshader->offsets[8] != 255) {
      unsigned offset = pvshader->offsets[8];
      unsigned *dest = reinterpret_cast<unsigned *>(pvconstants + offset);
      ExtendVertex(vertexCount, 8, offset);
      const unsigned *src = shape->instanceConstants;
      for (unsigned i = 0; i < count && i < width; ++i)
        dest[i] = src[i];
    }
    if (pvshader->offsets[9] != 255) {
      unsigned offset = pvshader->offsets[9];
      unsigned *dest = reinterpret_cast<unsigned *>(pvconstants + offset);
      ExtendVertex(vertexCount, 9, offset);
      const unsigned *src = shape->instanceConstants;
      for (unsigned i = width; i < count && i < 2 * width; ++i)
        dest[i - width] = src[i];
      dest[2] = BSMergeInstancedTriShape_GetStartIndex(shape, apCurrentPass->lod);
    }
  }
  if ((alpha && (alpha->flags & 1)) || (id & 128)) {
    unsigned offset = ppshader->offsets[0];
    float *dest = ppconstants + offset;
    unsigned end = BSUtilityShaderPixelConstants_GetSize(0, 0) + (offset >> 2);
    if (end > pixelCount)
      pixelCount = end;
    if (effect)
      *dest = effect->ucAlphaTestRef * real_3b808081;
    else if (alpha->flags & 1)
      *dest = 254.0f / 255;
    else {
      *dest = alpha->threshold * real_3b808081 + real_3b80802c;
      if (alpha->threshold == 4)
        *dest += real_3b808081;
    }
  }
  BuildCommandBufferParam param;
  unsigned depthStencilMode = 1;
  if ((id & (1u << 13)) || (id & (1u << 14)))
    depthStencilMode = 0;
  unsigned rasterMode = 1;
  if ((property->flags & (1ULL << 36)) > 0)
    rasterMode = 0;
  param.depthStencilMode = depthStencilMode;
  param.geometry = geometry;
  param.pixelData = ppconstants;
  param.textures = texbuf;
  param.alphaMode = 0;
  param.resources = srbuf;
  param.instanceCount = 0;
  param.flags = 0;
  param.rasterMode = rasterMode;
  param.vertexData = pvconstants;
  param.shader = pvshader;
  param.worldOffset = worldOffset;
  param.previousOffset = previousOffset;
  param.stencilRef = ~0u;
  param.textureCount = textureCount;
  param.pixelCount = pixelCount;
  param.resourceCount = resourceCount;
  param.vertexCount = vertexCount;
  param.lod = apCurrentPass->lod;
  return BSShader_BuildCommandBuffer(this, &param);
}
}   // namespace ns_BSUtilityShader_CreateCommandBuffer
