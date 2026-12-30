// Functions of bsshader/shaders/BSDFPrePassShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <stdint.h>
#include "NiPointer.h"
#include "types/ID3D11ShaderResourceView.h"
#include "types/ID3D11Resource.h"
#include "types/ID3D11Buffer.h"
#include "types/ID3D11DeviceContext.h"

// @f4 0x142862870  bsshader/shaders/BSDFPrePassShader.cpp:443
// BSDFPrePassShader::SetupMaterial: binds a lighting material for the deferred pre-pass. It fetches the material
// constant groups of the current domain, hull and pixel shaders, then, by the bits of the current technique: writes
// the texture transform to the vertex shader (once while it stays the identity), binds the diffuse, normal and
// smoothness textures (and the lookup texture), the landscape layers with their blend, noise and detail textures,
// the distant-terrain noise and detail textures, the face texture, and the height texture and scale of the
// tessellated parallax material for the domain shader. At the end the three constant groups are flushed and applied.
//
// src: PC_PDB_2019 0x142862870 (function name)
// src: PDB 1.10.155 (class, member, parameter, enumerator and helper names, layouts, virtual slots; the bodies of
//      the renderer's inline helpers are written from the game's own out-of-line copies of them)
// src: Microsoft Direct3D 11 API (public: ID3D11Resource, ID3D11Buffer, ID3D11ShaderResourceView,
//      ID3D11DeviceContext::Unmap and the four SetConstantBuffers methods)


// Private stand-ins until include/ has the types.







namespace BSGraphics
{
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T = 0,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T = 1,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T = 2,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T = 3
    };

    enum TextureFilterMode
    {
        TEXTURE_FILTER_MODE_NEAREST = 0,
        TEXTURE_FILTER_MODE_BILERP = 1,
        TEXTURE_FILTER_MODE_TRILERP = 2,
        TEXTURE_FILTER_MODE_ANISO = 3,
        TEXTURE_FILTER_MODE_COMP_BILERP = 4
    };

    enum ConstantGroupLevel
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
        CONSTANT_GROUP_LEVEL_MATERIAL = 1,
        CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
        CONSTANT_GROUP_LEVEL_COUNT = 3
    };

    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;  // 00
        float* pData;           // 08
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;  // 00
        uint8_t unknown008[0x34];
        unsigned char uiMinLOD;             // 3C
    };

    class VertexShader
    {
    public:
        uint8_t unknown000[0x68];
        unsigned char ConstantTable[32];  // 68
    };

    class DomainShader
    {
    public:
        uint8_t unknown000[0x68];
        unsigned char ConstantTable[32];  // 68
    };

    class HullShader;
    class PixelShader;

    struct RendererShadowState
    {
        void SetDSTextureDirty(int aiIndex) { uiDSTextureDirty |= 1 << aiIndex; }
        void SetDSTextureStateDirty(int aiIndex) { uiDSTextureStateDirty |= 1 << aiIndex; }
        void SetTextureDirty(int aiIndex) { uiPSTextureDirty |= 1 << aiIndex; }
        void SetTextureStateDirty(int aiIndex) { uiPSTextureStateDirty |= 1 << aiIndex; }

        uint8_t unknown000[0xC];
        int uiDSTextureDirty;                          // 00C
        int uiDSTextureStateDirty;                     // 010
        int uiPSTextureDirty;                          // 014
        int uiPSTextureStateDirty;                     // 018
        uint8_t unknown01C[0x204];
        TextureAddressMode eDSTextureAddressMode[16];  // 220
        TextureFilterMode eDSTextureFilterMode[16];    // 260
        ID3D11ShaderResourceView* pDSTexture[16];      // 2A0
        unsigned int uiDSTextureMinLodMode[16];        // 320
        TextureAddressMode ePSTextureAddressMode[16];  // 360
        TextureFilterMode ePSTextureFilterMode[16];    // 3A0
        ID3D11ShaderResourceView* pPSTexture[16];      // 3E0
        unsigned int uiPSTextureMinLodMode[16];        // 460
        uint8_t unknown4A0[0x180];
        ID3D11Buffer* pVertexConstantBuffer[3];        // 620
        ID3D11Buffer* pPixelConstantBuffer[3];         // 638
    };

    class Context
    {
    public:
        uint8_t unknown0000[0x1B70];
        RendererShadowState ShadowState;  // 1B70
    };

    void CheckCurrentThread();
}

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;  // BSGraphics::pContext (src: PDB 1.10.155)
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
// the static array `tmp` inside Renderer::GetShaderConstantPointer for vertex shaders (src: PDB 1.10.155)
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[];

namespace BSGraphics
{
    // The renderer state of this thread's context, else of the default context.
    inline RendererShadowState& GetRendererShadowState()
    {
        Context* pcontext = BSGraphics_pCurContext;
        return pcontext ? pcontext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
    }

    class Renderer
    {
    public:
        ConstantGroup* GetShaderConstantGroup(VertexShader* apShader, ConstantGroupLevel aeLevel);
        ConstantGroup* GetShaderConstantGroup(PixelShader* apShader, ConstantGroupLevel aeLevel);
        ConstantGroup* GetShaderConstantGroup(DomainShader* apShader, ConstantGroupLevel aeLevel);
        ConstantGroup* GetShaderConstantGroup(HullShader* apShader, ConstantGroupLevel aeLevel);

        // Where a constant of the shader lives in the group's data; a constant the shader does not use lands in a
        // scratch array. The last parameter has no name and is not used, so the calls below pass 1 for it: the
        // value the game passes cannot be read from its code.
        float* GetShaderConstantPointer(VertexShader* apShader, ConstantGroup* apConstantGroup,
                                        unsigned int auiConstantIndex, unsigned int)
        {
            unsigned char offset = apShader->ConstantTable[auiConstantIndex];
            if (offset != 0xFF)
                return apConstantGroup->pData + offset;
            return BSGraphics_Renderer_GetShaderConstantPointer_tmp;
        }

        float* GetShaderConstantPointer(DomainShader* apShader, ConstantGroup* apConstantGroup,
                                        unsigned int auiConstantIndex, unsigned int)
        {
            return apConstantGroup->pData + apShader->ConstantTable[auiConstantIndex];
        }

        void FlushConstantGroup(ConstantGroup* apConstantGroup)
        {
            CheckCurrentThread();
            if (apConstantGroup->pBuffer)
                BSGraphics_pContext->Unmap(apConstantGroup->pBuffer, 0);
        }

        void ApplyConstantGroupVS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
        {
            CheckCurrentThread();
            RendererShadowState& state = GetRendererShadowState();
            if (aeLevel >= CONSTANT_GROUP_LEVEL_COUNT || apConstantGroup->pBuffer != state.pVertexConstantBuffer[aeLevel]) {
                BSGraphics_pContext->VSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
                if (aeLevel < CONSTANT_GROUP_LEVEL_COUNT)
                    state.pVertexConstantBuffer[aeLevel] = apConstantGroup->pBuffer;
            }
        }

        void ApplyConstantGroupPS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
        {
            CheckCurrentThread();
            RendererShadowState& state = GetRendererShadowState();
            if (aeLevel >= CONSTANT_GROUP_LEVEL_COUNT || apConstantGroup->pBuffer != state.pPixelConstantBuffer[aeLevel]) {
                BSGraphics_pContext->PSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
                if (aeLevel < CONSTANT_GROUP_LEVEL_COUNT)
                    state.pPixelConstantBuffer[aeLevel] = apConstantGroup->pBuffer;
            }
        }

        void ApplyConstantGroupDS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
        {
            CheckCurrentThread();
            BSGraphics_pContext->DSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
        }

        void ApplyConstantGroupHS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
        {
            CheckCurrentThread();
            BSGraphics_pContext->HSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
        }

        void SetTexture(unsigned int auiStage, Texture* apTexture)
        {
            ID3D11ShaderResourceView* pview = apTexture ? apTexture->pSRView : 0;
            RendererShadowState& state = GetRendererShadowState();
            if (state.pPSTexture[auiStage] != pview) {
                state.pPSTexture[auiStage] = pview;
                state.SetTextureDirty(auiStage);
                if (apTexture && state.uiPSTextureMinLodMode[auiStage] != apTexture->uiMinLOD) {
                    state.uiPSTextureMinLodMode[auiStage] = apTexture->uiMinLOD;
                    state.SetTextureStateDirty(auiStage);
                }
            }
        }

        void SetTextureAddressMode(unsigned int auiStage, TextureAddressMode aeAddrMode)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (state.ePSTextureAddressMode[auiStage] != aeAddrMode) {
                state.ePSTextureAddressMode[auiStage] = aeAddrMode;
                state.SetTextureStateDirty(auiStage);
            }
        }

        void SetTextureFilterMode(unsigned int auiStage, TextureFilterMode aeFilterMode)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (state.ePSTextureFilterMode[auiStage] != aeFilterMode) {
                state.ePSTextureFilterMode[auiStage] = aeFilterMode;
                state.SetTextureStateDirty(auiStage);
            }
        }

        void SetTextureMode(unsigned int auiStage, TextureAddressMode aeAddrMode, TextureFilterMode aeFilterMode)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (state.ePSTextureAddressMode[auiStage] != aeAddrMode) {
                state.ePSTextureAddressMode[auiStage] = aeAddrMode;
                state.SetTextureStateDirty(auiStage);
            }
            if (state.ePSTextureFilterMode[auiStage] != aeFilterMode) {
                state.ePSTextureFilterMode[auiStage] = aeFilterMode;
                state.SetTextureStateDirty(auiStage);
            }
        }

        void SetTexture(unsigned int auiStage, Texture* apTexture, TextureAddressMode aeMode)
        {
            SetTexture(auiStage, apTexture);
            SetTextureAddressMode(auiStage, aeMode);
        }

        void SetDSTexture(unsigned int auiStage, Texture* apTexture)
        {
            ID3D11ShaderResourceView* pview = apTexture ? apTexture->pSRView : 0;
            RendererShadowState& state = GetRendererShadowState();
            if (state.pDSTexture[auiStage] != pview) {
                state.pDSTexture[auiStage] = pview;
                state.SetDSTextureDirty(auiStage);
                if (apTexture && state.uiDSTextureMinLodMode[auiStage] != apTexture->uiMinLOD) {
                    state.uiDSTextureMinLodMode[auiStage] = apTexture->uiMinLOD;
                    state.SetDSTextureStateDirty(auiStage);
                }
            }
        }

        void SetDSTextureMode(unsigned int auiStage, TextureAddressMode aeAddrMode, TextureFilterMode aeFilterMode)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (state.eDSTextureAddressMode[auiStage] != aeAddrMode) {
                state.eDSTextureAddressMode[auiStage] = aeAddrMode;
                state.SetDSTextureStateDirty(auiStage);
            }
            if (state.eDSTextureFilterMode[auiStage] != aeFilterMode) {
                state.eDSTextureFilterMode[auiStage] = aeFilterMode;
                state.SetDSTextureStateDirty(auiStage);
            }
        }
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;  // BSGraphics::gRenderer (src: PDB 1.10.155)

class NiTexture
{
public:
    BSGraphics::Texture* QRendererTexture() const { return pRendererTexture; }

    uint8_t unknown000[0x38];
    BSGraphics::Texture* pRendererTexture;  // 38
};

class BSShaderManager
{
public:
    struct State
    {
        uint8_t unknown000[0x154];
        unsigned int uiTextureTransformCurrentBuffer;  // 154
    };

    static unsigned int QTextureTransformBufferIndex();
};

extern BSShaderManager::State BSShaderManager_St;  // BSShaderManager::St (src: PDB 1.10.155)

inline unsigned int BSShaderManager::QTextureTransformBufferIndex()
{
    return BSShaderManager_St.uiTextureTransformCurrentBuffer;
}

class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create() const;
    virtual void CopyMembers(const BSShaderMaterial*);
    virtual unsigned int ComputeCRC32(unsigned int, bool) const;
    virtual BSShaderMaterial* GetDefault() const;
    virtual unsigned int GetFeature() const;

    const NiPoint2& QTexCoordOffset() const { return kTexCoordOffset[BSShaderManager::QTextureTransformBufferIndex()]; }
    const NiPoint2& QTexCoordScale() const { return kTexCoordScale[BSShaderManager::QTextureTransformBufferIndex()]; }

    uint8_t unknown008[4];
    NiPoint2 kTexCoordOffset[2];  // 0C
    NiPoint2 kTexCoordScale[2];   // 1C
    uint8_t unknown02C[0xC];
};

class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    NiTexture* QDiffuseTexture() const { return spDiffuseTexture; }
    NiTexture* QNormalTexture() const { return spNormalTexture; }
    NiTexture* QSmoothnessSpecMaskTexture() const { return spSmoothnessSpecMaskTexture; }
    NiTexture* QLookupTexture() const { return spLookupTexture; }

    uint8_t unknown038[0x10];
    NiPointer<NiTexture> spDiffuseTexture;             // 48
    NiPointer<NiTexture> spNormalTexture;              // 50
    uint8_t VSSetShader[8];
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;  // 60
    NiPointer<NiTexture> spLookupTexture;              // 68
    BSGraphics::TextureAddressMode eTextureClampMode;  // 70
    uint8_t unknown074[0x4C];
};

class BSLightingShaderMaterialFace : public BSLightingShaderMaterialBase
{
public:
    NiTexture* QWrinkleTexture() const { return spWrinklesTexture; }

    NiPointer<NiTexture> spWrinklesTexture;  // C0
};

class BSLightingShaderMaterialParallaxOcc : public BSLightingShaderMaterialBase
{
public:
    NiTexture* QHeightTexture() const { return spHeightTexture; }

    NiPointer<NiTexture> spHeightTexture;  // C0
    uint8_t unknown0C8[4];
    float fParallaxOccScale;               // CC
};

class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase
{
public:
    NiTexture* QLandscapeNoiseTexture() const { return spLandscapeNoiseTexture; }
    NiTexture* QLandscapeDetailNormalTexture() const { return spLandscapeDetailNormalTexture; }

    uint8_t unknown0C0[0x10];
    NiPointer<NiTexture> spLandscapeNoiseTexture;         // D0
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;  // D8
};

class BSLightingShaderMaterialLandscape : public BSLightingShaderMaterialBase
{
public:
    NiTexture* QLandscapeDiffuseTexture(unsigned int auiIndex) const { return spLandscapeDiffuseTexture[auiIndex]; }
    NiTexture* QLandscapeNormalTexture(unsigned int auiIndex) const { return spLandscapeNormalTexture[auiIndex]; }
    NiTexture* QLandscapeSmoothSpecTexture(unsigned int auiIndex) const { return spLandscapeSmoothSpecTexture[auiIndex]; }
    NiTexture* QLandscapeLODBlendTexture() const { return spLandscapeLODBlendTexture; }
    NiTexture* QLandscapeNoiseTexture() const { return spLandscapeNoiseTexture; }
    NiTexture* QLandscapeDetailNormalTexture() const { return spLandscapeDetailNormalTexture; }

    uint8_t unknown0C0[0x4C];
    unsigned int uiNumLandscapeTextures;                   // 10C
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3];     // 110
    NiPointer<NiTexture> spLandscapeNormalTexture[3];      // 128
    NiPointer<NiTexture> spLandscapeSmoothSpecTexture[3];  // 140
    NiPointer<NiTexture> spLandscapeLODBlendTexture;       // 158
    NiPointer<NiTexture> spLandscapeNoiseTexture;          // 160
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;   // 168
};

extern BSGraphics::VertexShader* BSShader_pCurrentVertexShader;  // BSShader::pCurrentVertexShader (src: PDB 1.10.155)
extern BSGraphics::HullShader* BSShader_pCurrentHullShader;    // BSShader::pCurrentHullShader (src: PDB 1.10.155)
extern BSGraphics::DomainShader* BSShader_pCurrentDomainShader;  // BSShader::pCurrentDomainShader (src: PDB 1.10.155)
extern BSGraphics::PixelShader* BSShader_pCurrentPixelShader;   // BSShader::pCurrentPixelShader (src: PDB 1.10.155)
extern bool bTextureTransformOff;                       // bTextureTransformOff, a global of this file (src: PDB 1.10.155)

class BSShader
{
public:
    virtual ~BSShader();
    virtual void DeleteThis();
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupMaterial(const BSShaderMaterial* apMaterial);

    static BSGraphics::Texture* QBSGraphicsTexture(NiTexture* apTexture)
    {
        return apTexture ? apTexture->QRendererTexture() : 0;
    }

    uint8_t unknown008[0x110];
};

class BSDFPrePassShader : public BSShader
{
public:
    virtual void SetupMaterial(const BSShaderMaterial* apMaterial);

    unsigned int uiCurrentTechniqueID;  // 118
};

void BSDFPrePassShader::SetupMaterial(const BSShaderMaterial* apMaterial)
{
    BSGraphics::ConstantGroup* pdomainGroup = 0;
    if (BSShader_pCurrentDomainShader)
        pdomainGroup = BSGraphics_gRenderer.GetShaderConstantGroup(BSShader_pCurrentDomainShader, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    BSGraphics::ConstantGroup* phullGroup = 0;
    if (BSShader_pCurrentHullShader)
        phullGroup = BSGraphics_gRenderer.GetShaderConstantGroup(BSShader_pCurrentHullShader, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    BSGraphics::ConstantGroup* ppixelGroup = 0;
    if (BSShader_pCurrentPixelShader)
        ppixelGroup = BSGraphics_gRenderer.GetShaderConstantGroup(BSShader_pCurrentPixelShader, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);

    unsigned int technique = uiCurrentTechniqueID;
    bool blended = (technique & 0x10000000) && (technique & 0x8000000);

    if (technique & 2) {
        const BSLightingShaderMaterialBase* plighting = static_cast<const BSLightingShaderMaterialBase*>(apMaterial);
        if (apMaterial->QTexCoordOffset().x == 0.0f && apMaterial->QTexCoordOffset().y == 0.0f &&
            apMaterial->QTexCoordScale().x == 1.0f && apMaterial->QTexCoordScale().y == 1.0f) {
            // the identity transform is written once and then remembered
            if (!bTextureTransformOff) {
                BSGraphics::ConstantGroup* pvertexGroup =
                    BSGraphics_gRenderer.GetShaderConstantGroup(BSShader_pCurrentVertexShader, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
                float* ptransform = BSGraphics_gRenderer.GetShaderConstantPointer(BSShader_pCurrentVertexShader, pvertexGroup, 5, 1);
                ptransform[0] = 0.0f;
                ptransform[1] = 0.0f;
                ptransform[2] = 1.0f;
                ptransform[3] = 1.0f;
                BSGraphics_gRenderer.FlushConstantGroup(pvertexGroup);
                BSGraphics_gRenderer.ApplyConstantGroupVS(pvertexGroup, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
                bTextureTransformOff = true;
            }
        } else {
            BSGraphics::ConstantGroup* pvertexGroup =
                BSGraphics_gRenderer.GetShaderConstantGroup(BSShader_pCurrentVertexShader, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
            float* ptransform = BSGraphics_gRenderer.GetShaderConstantPointer(BSShader_pCurrentVertexShader, pvertexGroup, 5, 1);
            ptransform[0] = apMaterial->QTexCoordOffset().x;
            ptransform[1] = apMaterial->QTexCoordOffset().y;
            ptransform[2] = apMaterial->QTexCoordScale().x;
            ptransform[3] = apMaterial->QTexCoordScale().y;
            BSGraphics_gRenderer.FlushConstantGroup(pvertexGroup);
            BSGraphics_gRenderer.ApplyConstantGroupVS(pvertexGroup, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
            bTextureTransformOff = false;
        }
        BSGraphics_gRenderer.SetTexture(0, QBSGraphicsTexture(plighting->QDiffuseTexture()));
        BSGraphics_gRenderer.SetTextureMode(0, plighting->eTextureClampMode, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
        BSGraphics_gRenderer.SetTexture(1, QBSGraphicsTexture(plighting->QNormalTexture()));
        BSGraphics_gRenderer.SetTextureMode(1, plighting->eTextureClampMode, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
        BSGraphics_gRenderer.SetTexture(2, QBSGraphicsTexture(plighting->QSmoothnessSpecMaskTexture()));
        BSGraphics_gRenderer.SetTextureMode(2, plighting->eTextureClampMode, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
        if (technique & 0x4000000) {
            BSGraphics_gRenderer.SetTexture(5, QBSGraphicsTexture(plighting->QLookupTexture()),
                                     BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
            BSGraphics_gRenderer.SetTextureMode(5, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
                                         BSGraphics::TEXTURE_FILTER_MODE_BILERP);
        }
    }

    if (technique & 0x20) {
        const BSLightingShaderMaterialLandscape* pland = static_cast<const BSLightingShaderMaterialLandscape*>(apMaterial);
        if (blended || !(technique & 0x8000000)) {
            BSGraphics_gRenderer.SetTexture(0, QBSGraphicsTexture(pland->QDiffuseTexture()));
            BSGraphics_gRenderer.SetTexture(4, QBSGraphicsTexture(pland->QNormalTexture()));
            BSGraphics_gRenderer.SetTexture(8, QBSGraphicsTexture(pland->QSmoothnessSpecMaskTexture()));
            for (unsigned int layer = 0; layer < pland->uiNumLandscapeTextures; ++layer) {
                BSGraphics_gRenderer.SetTexture(layer + 1, QBSGraphicsTexture(pland->QLandscapeDiffuseTexture(layer)),
                                         BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
                BSGraphics_gRenderer.SetTexture(layer + 5, QBSGraphicsTexture(pland->QLandscapeNormalTexture(layer)),
                                         BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
                BSGraphics_gRenderer.SetTexture(layer + 9, QBSGraphicsTexture(pland->QLandscapeSmoothSpecTexture(layer)),
                                         BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
            }
            BSGraphics_gRenderer.SetTexture(13, QBSGraphicsTexture(pland->QLandscapeLODBlendTexture()),
                                     BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        }
        NiTexture* pnoise = pland->QLandscapeNoiseTexture();
        NiTexture* pdetail = pland->QLandscapeDetailNormalTexture();
        BSGraphics_gRenderer.SetTexture(13, QBSGraphicsTexture(pnoise), BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
        BSGraphics_gRenderer.SetTexture(15, QBSGraphicsTexture(pdetail), BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
        BSGraphics_gRenderer.SetTextureFilterMode(15, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
    }

    if (technique & 0x200) {
        const BSLightingShaderMaterialLODLandscape* pdistant =
            static_cast<const BSLightingShaderMaterialLODLandscape*>(apMaterial);
        NiTexture* pnoise = pdistant->QLandscapeNoiseTexture();
        NiTexture* pdetail = pdistant->QLandscapeDetailNormalTexture();
        BSGraphics_gRenderer.SetTexture(13, QBSGraphicsTexture(pnoise), BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
        BSGraphics_gRenderer.SetTexture(15, QBSGraphicsTexture(pdetail), BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
        BSGraphics_gRenderer.SetTextureFilterMode(15, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
    }

    if ((technique & 0x80000000) && apMaterial->GetFeature() == 4 && (technique & 0x40)) {
        const BSLightingShaderMaterialFace* pface = static_cast<const BSLightingShaderMaterialFace*>(apMaterial);
        BSGraphics_gRenderer.SetTexture(8, QBSGraphicsTexture(pface->QWrinkleTexture()),
                                 BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        BSGraphics_gRenderer.SetTextureMode(8, pface->eTextureClampMode, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
    }

    if (technique & 0x100000) {
        const BSLightingShaderMaterialParallaxOcc* pparallax =
            static_cast<const BSLightingShaderMaterialParallaxOcc*>(apMaterial);
        BSGraphics_gRenderer.SetDSTexture(7, QBSGraphicsTexture(pparallax->QHeightTexture()));
        BSGraphics_gRenderer.SetDSTextureMode(7, pparallax->eTextureClampMode, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
        *BSGraphics_gRenderer.GetShaderConstantPointer(BSShader_pCurrentDomainShader, pdomainGroup, 8, 1) = pparallax->fParallaxOccScale;
    }

    if (pdomainGroup) {
        BSGraphics_gRenderer.FlushConstantGroup(pdomainGroup);
        BSGraphics_gRenderer.ApplyConstantGroupDS(pdomainGroup, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    }
    if (phullGroup) {
        BSGraphics_gRenderer.FlushConstantGroup(phullGroup);
        BSGraphics_gRenderer.ApplyConstantGroupHS(phullGroup, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    }
    if (ppixelGroup) {
        BSGraphics_gRenderer.FlushConstantGroup(ppixelGroup);
        BSGraphics_gRenderer.ApplyConstantGroupPS(ppixelGroup, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    }
}
