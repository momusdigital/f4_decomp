// Functions of bsshader/shaders/BSDistantTreeShader in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <d3d11.h>
#include <math.h>
#include "types/BSShaderManager.h"
#include "shared/BSShader.h"
#include "types/BSDistantTreeShader.h"

// @f4 0x142889440  bsshader/shaders/BSDistantTreeShader.cpp:108
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// Gamebryo colour and point types.
class NiColor {
public:
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}

    float r, g, b;
};

class NiColorA {
public:
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}

    float r, g, b, a;
};

// Fog parameters of the current scene (layout as used here).
class BSFogProperty {
public:
    char pad00[0x30];
    NiColor kNearColor;   // 30
    NiColor kFarColor;    // 3C
    float fStartDistance; // 48
    float fEndDistance;   // 4C
    char pad50[0x7c - 0x50];
    float fPower;         // 7C
    float fMax;           // 80
};

// The scene's directional (sun) light (layout as used here).
class NiDirectionalLight {
public:
    char pad000[0x120];
    NiColor kDiffuse;     // 120
    NiColor kAmbient;     // 12C
    char pad138[0x170 - 0x138];
    NiPoint3 kWorldDir;   // 170
};


namespace BSGraphics {
    enum ConstantGroupLevel {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0
    };

    // A shader's constant buffer and its mapped data.
    class ConstantGroup {
    public:
        ID3D11Buffer* m_Buffer;  // 00
        float* m_Data;           // 08
    };

    class VertexShader {
    public:
        char pad00[0x58];
        unsigned char m_ConstantOffsets[0x20];  // 58
    };

    class PixelShader {
    public:
        char pad00[0x58];
        unsigned char m_ConstantOffsets[0x20];  // 58
    };

    class Texture {
    public:
        ID3D11ShaderResourceView* m_pResourceView;  // 00
        char pad08[0x3c - 0x08];
        unsigned char m_ucAddressMode;              // 3C
    };

    // The renderer's cached pipeline state (layout as used here).
    struct RendererShadowState {
        char pad000[0x14];
        unsigned int m_PSTextureUpdateMask;         // 014
        unsigned int m_PSSamplerUpdateMask;         // 018
        char pad01c[0x360 - 0x1c];
        unsigned int m_PSTextureFilterMode[0x20];   // 360
        ID3D11ShaderResourceView* m_PSTexture[0x10];  // 3E0
        unsigned int m_PSTextureAddressMode[0x20];  // 460
        char pad4e0[0x620 - 0x4e0];
        ID3D11Buffer* m_VSConstantBuffer;           // 620
        char pad628[0x638 - 0x628];
        ID3D11Buffer* m_PSConstantBuffer;           // 638
    };

    struct RenderContext {
        char pad0000[0x1b70];
        RendererShadowState kShadowState;
    };

    void CheckCurrentThread();

    namespace Utility {
        void CopyNiColorAToFloat(float* pDest, const NiColorA& kSrc);
        void CopyNiColorToFloat(float* pDest, const NiColor& kSrc);
    }

    class Renderer {
    public:
        ConstantGroup* GetShaderConstantGroup(VertexShader* pShader, ConstantGroupLevel eLevel);
        ConstantGroup* GetShaderConstantGroup(PixelShader* pShader, ConstantGroupLevel eLevel);
    };
}

extern __declspec(thread) BSGraphics::RenderContext* BSGraphics_pCurContext;  // this thread's render context
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;        // this thread's device context
extern BSGraphics::RenderContext* BSGraphics_pDefaultContext;                     // the default render context
extern BSGraphics::Renderer BSGraphics_gRenderer;                           // the renderer
extern BSGraphics::VertexShader* BSShader_pCurrentVertexShader;                      // the current vertex shader
extern BSGraphics::PixelShader* BSShader_pCurrentPixelShader;                       // the current pixel shader
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[4];                                       // scratch for absent vertex constants
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[4];                                       // scratch for absent pixel constants
extern NiColorA NiColorA_BLACK;                                       // (0, 0, 0, 1)
extern unsigned char BSShaderManager_St_cSceneGraph;                                  // fog type in use

struct SunLightHolder {
    char pad00[0xb8];
    NiDirectionalLight* pLight;  // B8
};

struct SceneLightState {
    char pad000[0x1f8];
    SunLightHolder* pSun;  // 1F8
};

extern SceneLightState* BSShaderManager_St;

struct PassTextureHolder {
    char pad00[0x38];
    BSGraphics::Texture* pTexture;  // 38
};

extern PassTextureHolder* BSDistantTreeShader_spTextureAtlas;

namespace BSGraphics {
    __forceinline RendererShadowState& GetShadowState()
    {
        RenderContext* context = BSGraphics_pCurContext;
        if (context) {
            return context->kShadowState;
        }
        return BSGraphics_pDefaultContext->kShadowState;
    }

    __forceinline float* VSConstant(ConstantGroup* pGroup, unsigned int uiIndex)
    {
        unsigned char ucOffset = BSShader_pCurrentVertexShader->m_ConstantOffsets[uiIndex];
        if (ucOffset != 0xff) {
            return &pGroup->m_Data[ucOffset];
        }
        return BSGraphics_Renderer_GetShaderConstantPointer_tmp;
    }

    __forceinline float* PSConstant(ConstantGroup* pGroup, unsigned int uiIndex)
    {
        unsigned char ucOffset = BSShader_pCurrentPixelShader->m_ConstantOffsets[uiIndex];
        if (ucOffset != 0xff) {
            return &pGroup->m_Data[ucOffset];
        }
        return BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
    }

    __forceinline void SetPSTexture(unsigned int uiSlot, Texture* pTexture)
    {
        ID3D11ShaderResourceView* pView = pTexture ? pTexture->m_pResourceView : 0;
        RendererShadowState& kState = GetShadowState();
        if (kState.m_PSTexture[uiSlot] != pView) {
            kState.m_PSTextureUpdateMask |= 1 << uiSlot;
            kState.m_PSTexture[uiSlot] = pView;
            if (pTexture) {
                unsigned int uiMode = pTexture->m_ucAddressMode;
                if (kState.m_PSTextureAddressMode[uiSlot] != uiMode) {
                    kState.m_PSTextureAddressMode[uiSlot] = uiMode;
                    kState.m_PSSamplerUpdateMask |= 1 << uiSlot;
                }
            }
        }
    }

    __forceinline void SetPSTextureFilterMode(unsigned int uiSlot, unsigned int uiMode)
    {
        RendererShadowState& kState = GetShadowState();
        if (kState.m_PSTextureFilterMode[uiSlot] != uiMode) {
            kState.m_PSSamplerUpdateMask |= 1 << uiSlot;
            kState.m_PSTextureFilterMode[uiSlot] = uiMode;
        }
    }

    __forceinline void UnmapConstantGroup(ConstantGroup* pGroup)
    {
        CheckCurrentThread();
        if (pGroup->m_Buffer) {
            BSGraphics_pContext->Unmap(pGroup->m_Buffer, 0);
        }
    }

    __forceinline void FlushConstantGroupVSPS(ConstantGroup* pVSGroup, ConstantGroup* pPSGroup)
    {
        UnmapConstantGroup(pVSGroup);
        UnmapConstantGroup(pPSGroup);
        CheckCurrentThread();
        RendererShadowState& kState = GetShadowState();
        if (pVSGroup->m_Buffer != kState.m_VSConstantBuffer) {
            BSGraphics_pContext->VSSetConstantBuffers(0, 1, &pVSGroup->m_Buffer);
            kState.m_VSConstantBuffer = pVSGroup->m_Buffer;
        }
        if (pPSGroup->m_Buffer != kState.m_PSConstantBuffer) {
            BSGraphics_pContext->PSSetConstantBuffers(0, 1, &pPSGroup->m_Buffer);
            kState.m_PSConstantBuffer = pPSGroup->m_Buffer;
        }
    }
}


namespace BSDistantTreeShaderMacros {
    unsigned int GetVertexShaderID(unsigned int uiTechnique);
    unsigned int GetPixelShaderID(unsigned int uiTechnique);
}


// src: PC_PDB_2019 0x142889440
bool BSDistantTreeShader::SetupTechnique(unsigned int auiCurrentPass)
{
    unsigned int uiVertexShader = BSDistantTreeShaderMacros::GetVertexShaderID(auiCurrentPass);
    unsigned int uiPixelShader = BSDistantTreeShaderMacros::GetPixelShaderID(auiCurrentPass);
    bool bResult = BeginTechnique(uiVertexShader, 0, 0, uiPixelShader);
    if (bResult) {
    uiCurrentTechnique = auiCurrentPass;
    BSFogProperty* pFog = BSShaderManager::GetFogProperty(BSShaderManager_St_cSceneGraph);
    BSGraphics::ConstantGroup* pVSGroup =
        BSGraphics_gRenderer.GetShaderConstantGroup(BSShader_pCurrentVertexShader, BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);
    BSGraphics::ConstantGroup* pPSGroup =
        BSGraphics_gRenderer.GetShaderConstantGroup(BSShader_pCurrentPixelShader, BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);

    float* pFogNearColor = BSGraphics::VSConstant(pVSGroup, 0x13);
    float* pFogFarColor = BSGraphics::VSConstant(pVSGroup, 0x14);
    float* pFogParam = BSGraphics::VSConstant(pVSGroup, 0x12);
    if (pFog) {
        float fEnd = pFog->fEndDistance;
        float fStart = pFog->fStartDistance;
        float fPower = pFog->fPower;
        float fMax = pFog->fMax;
        if (fEnd == 0.0f && fStart == 0.0f) {
            BSGraphics::Utility::CopyNiColorAToFloat(pFogParam, NiColorA(500000.0f, 0.0f, fPower, 0.0f));
            BSGraphics::Utility::CopyNiColorAToFloat(pFogNearColor, NiColorA_BLACK);
            BSGraphics::Utility::CopyNiColorAToFloat(pFogFarColor, NiColorA_BLACK);
        } else {
            float fInvRange = 1.0f / (fEnd - fStart);
            BSGraphics::Utility::CopyNiColorAToFloat(pFogParam, NiColorA(fInvRange * fStart, fInvRange, fPower, fMax));
            BSGraphics::Utility::CopyNiColorToFloat(pFogNearColor, NiColor(pFog->kNearColor.r, pFog->kNearColor.g, pFog->kNearColor.b));
            { const NiColor& kF = pFog->kFarColor; BSGraphics::Utility::CopyNiColorAToFloat(pFogFarColor, NiColorA(kF.r, kF.g, kF.b, 1.0f)); }
        }
    }

    NiDirectionalLight* pLight = BSShaderManager_St->pSun->pLight;
    float* pDiffuse = BSGraphics::PSConstant(pPSGroup, 1);
    float* pAmbient = BSGraphics::PSConstant(pPSGroup, 0);
    float* pLightDir = BSGraphics::VSConstant(pVSGroup, 0x15);
    if (pLight) {
        NiPoint3 kDir = pLight->kWorldDir;
        kDir.Unitize();
        { NiColor kD = pLight->kDiffuse; BSGraphics::Utility::CopyNiColorToFloat(pDiffuse, NiColor(kD.r, kD.g, kD.b)); }
        { NiColor kA = pLight->kAmbient; BSGraphics::Utility::CopyNiColorAToFloat(pAmbient, NiColorA(kA.r, kA.g, kA.b, 1.0f)); }
        BSGraphics::Utility::CopyNiColorAToFloat(pLightDir, NiColorA(-kDir.x, -kDir.y, -kDir.z, 1.0f));
    }

    PassTextureHolder* pHolder = BSDistantTreeShader_spTextureAtlas;
    BSGraphics::SetPSTexture(0, pHolder ? pHolder->pTexture : 0);
    BSGraphics::SetPSTextureFilterMode(0, 0);
    BSGraphics::FlushConstantGroupVSPS(pVSGroup, pPSGroup);
    }
    return bResult;
}
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
