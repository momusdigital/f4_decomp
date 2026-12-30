// Functions of bsshader/shaders/BSEffectShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <DirectXMath.h>
#include <math.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "types/BSShaderMaterial.h"
#include "types/NiAlphaProperty.h"
#include "types/BSShaderProperty.h"
#include "types/BSRenderPass.h"

// @f4 0x142885410  bsshader/shaders/BSEffectShader.cpp:84
namespace ns_BSEffectShader_ctor {
class BSEffectShader;
extern "C" void BSShader_ctor(void* self, const char* name);
extern "C" void* BSEffectShader_vftable_NiRefObject;
extern "C" void* BSEffectShader_vftable_BSReloadShaderI;
extern "C" void* BSEffectShader_pInstance;

extern "C" void* BSEffectShader_ctor(BSEffectShader* self)
{
    BSShader_ctor(self, "Effect");
    *reinterpret_cast<void**>(self) = &BSEffectShader_vftable_NiRefObject;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x18) = 0;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = &BSEffectShader_vftable_BSReloadShaderI;
    BSEffectShader_pInstance = self;
    return self;
}
}   // namespace ns_BSEffectShader_ctor

// @f4 0x142885490  bsshader/shaders/BSEffectShader.cpp:312
namespace ns_BSEffectShader_RestoreTechnique {
// BSEffectShader, virtual function slot 3: resets the render states a technique needs,
// then runs the shared technique setup.

struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// Render state block of a renderer context; the word at +0 records which states changed.
struct RenderStateBlock {
    uint32_t& Dirty() { return RenderField<uint32_t>(this, 0); }
    uint32_t& DirtyViews() { return RenderField<uint32_t>(this, 0x14); }
    uint8_t& ViewSlotSet() { return RenderField<uint8_t>(this, 0x28); }
    uint8_t& AlphaToCoverage() { return RenderField<uint8_t>(this, 0x2a); }
    uint32_t& StencilMode() { return RenderField<uint32_t>(this, 0xc4); }
    uint32_t& DepthMode() { return RenderField<uint32_t>(this, 0xd0); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void SetDepthMode(uint32_t mode)
    {
        if (DepthMode() != mode) {
            Dirty() |= 0x10;
            DepthMode() = mode;
        }
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(BSGraphics_pDefaultContext, stateOffset);
}

struct BSEffectShader {
    void RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSEffectShader* shader);

void BSEffectShader::RestoreTechnique(uint32_t auiCurrentPass)
{
    if (auiCurrentPass & 0x1000) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.View(3)) {
            state.DirtyViews() |= 8;
            state.Dirty() |= 1;
            state.View(3) = 0;
            state.ViewSlotSet() = 0;
        }
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.AlphaToCoverage() != 1) {
            state.Dirty() |= 0x20;
            state.AlphaToCoverage() = 1;
        }
    }
    if (auiCurrentPass & 0x10000000)
        StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    else if (auiCurrentPass & 0x40000000)
        StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    if (auiCurrentPass & 0x8000000) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.StencilMode() != 0) {
            state.Dirty() |= 8;
            state.StencilMode() = 0;
        }
    }
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSEffectShader_RestoreTechnique

// @f4 0x1428865a0  bsshader/shaders/BSEffectShader.cpp:489
namespace ns_BSEffectShader_RestoreMaterial {
struct RendererStateBlock
{
    uint32_t dirtyFlags;
    char pad04[0x10];
    uint32_t changeFlags;
    char pad18[0x10];
    bool active;
    char pad29[0x3f7];
    void* boundResource;
};

struct RendererContext
{
    char pad0000[0x1b70];
    RendererStateBlock state;
};

extern __declspec(thread) RendererContext* BSGraphics_pCurContext;
extern RendererContext* BSGraphics_pDefaultContext;

// src: reasoned name (clears the bound resource of the current thread's renderer context and marks it dirty)
void ClearBoundRendererResource()
{
    RendererContext* context = BSGraphics_pCurContext;
    RendererStateBlock* state = context ? &context->state : &BSGraphics_pDefaultContext->state;
    if (state->boundResource) {
        state->changeFlags |= 0x100;
        state->dirtyFlags |= 1;
        state->boundResource = 0;
        state->active = false;
    }
}
}   // namespace ns_BSEffectShader_RestoreMaterial

// @f4 0x142887ca0  bsshader/shaders/BSEffectShader.cpp:1140
namespace ns_BSEffectShader_RestoreGeometry {
struct RenderPassState {
    unsigned int dirty;
    unsigned char renderBindings[0xa4];
    unsigned int depthMode;
    unsigned int stencilMode;
    unsigned int stencilState;
    unsigned int stencilReference;
    unsigned int rasterState;
    unsigned int cullMode;
    unsigned int depthBias;
    unsigned int rasterOptions;
    unsigned int blendMode;
    unsigned int blendOptions;
    unsigned int writeMode;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

extern __declspec(thread) RenderPassContext* BSGraphics_pCurContext;
extern RenderPassContext* BSGraphics_pDefaultContext;

inline RenderPassState& CurrentPassState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct BSEffectShader {
    unsigned char propertyData[0x118];
    unsigned int flags;
};



void BSEffectShader_RestoreGeometry(BSEffectShader* shader, BSRenderPass* apCurrentPass)
{
    const BSShaderProperty* material = apCurrentPass->pShaderProperty;
    if (((material->ulFlags & (1ULL << 32)) <= 0) && apCurrentPass->eAccumulationHint != 3) {
        RenderPassState& depth = CurrentPassState();
        if (depth.depthMode != 3) {
            depth.dirty |= 4;
            depth.depthMode = 3;
        }
    }
    if (((material->ulFlags & (1ULL << 31)) <= 0)) {
        RenderPassState& depth = CurrentPassState();
        if (depth.depthMode != 3) {
            depth.dirty |= 4;
            depth.depthMode = 3;
        }
    }
    if ((material->ulFlags & (1ULL << 48)) > 0) {
        RenderPassState& raster = CurrentPassState();
        if (raster.rasterState != 0) {
            raster.dirty |= 8;
            raster.rasterState = 0;
        }
    }
    if (shader->flags & (1u << 9)) {
        RenderPassState& blend = CurrentPassState();
        if (blend.blendMode != 0) {
            blend.dirty |= 16;
            blend.blendMode = 0;
        }
        RenderPassState& raster = CurrentPassState();
        if (raster.depthBias != 0) {
            raster.dirty |= 8;
            raster.depthBias = 0;
        }
        RenderPassState& depth = CurrentPassState();
        if (depth.depthMode != 3) {
            depth.dirty |= 4;
            depth.depthMode = 3;
        }
    }
    if ((apCurrentPass->pShaderProperty->ulFlags & (1ULL << 45)) > 0) {
        RenderPassState& raster = CurrentPassState();
        if (raster.depthBias != 0) {
            raster.dirty |= 8;
            raster.depthBias = 0;
        }
        RenderPassState& blend = CurrentPassState();
        if (blend.blendMode != 0) {
            blend.dirty |= 16;
            blend.blendMode = 0;
        }
    }
    if (shader->flags & (1u << 30)) {
        RenderPassState& blend = CurrentPassState();
        if (blend.blendMode != 0) {
            blend.dirty |= 16;
            blend.blendMode = 0;
        }
    }
    if (shader->flags & (3u << 24)) {
        RenderPassState& blend = CurrentPassState();
        if (blend.blendMode != 0) {
            blend.dirty |= 16;
            blend.blendMode = 0;
        }
        RenderPassState& raster = CurrentPassState();
        if (raster.cullMode != 1) {
            raster.dirty |= 8;
            raster.cullMode = 1;
        }
    }
}
}   // namespace ns_BSEffectShader_RestoreGeometry

// @f4 0x142887f70  bsshader/shaders/BSEffectShader.cpp:1004
namespace ns_BSEffectShader_SetupGeometryMembrane {
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;

// Private stand-ins until include/ has the types; layouts from the game's
// own accesses in this function and the PDB records.

struct PixelConstantIndices
{
    uint8_t pad00[0x58];
    uint8_t constantOffsets[4];
};

struct VertexConstantIndices
{
    uint8_t pad00[0x68];
    uint8_t constantOffsets[12];
};

extern PixelConstantIndices* BSShader_pCurrentPixelShader;
extern VertexConstantIndices* BSShader_pCurrentVertexShader;

struct Texture
{
    void* pSRView;
    uint8_t pad08[0x34];
    uint8_t uiMinLOD;
};

struct NiTexture
{
    uint8_t pad00[0x38];
    Texture* pRendererTexture;
};

struct RenderState
{
    uint32_t uiStateUpdateFlags;
    uint8_t pad04[0x10];
    uint32_t uiPSTextureDirtyBits;
    uint32_t uiPSSamplerDirtyBits;
    uint8_t pad1C[0x8C];
    uint32_t setting0A8;
    uint8_t padAC[0x10];
    uint32_t setting0BC;
    uint32_t setting0C0;
    uint32_t unknown0C4;
    uint32_t eAlphaBlendMode;
    uint8_t padCC[0x294];
    uint32_t ePSTextureAddressMode[16];
    uint32_t ePSTextureFilterMode[16];
    void* pPSTexture[16];
    uint32_t uiPSTextureMinLodMode[16];
    uint8_t pad4A0[0x218];
    uint32_t value6B8;
};

struct RenderContext
{
    uint8_t pad00[0x1B70];
    RenderState state;
};

extern RenderContext* BSGraphics_pDefaultContext;
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;

static RenderState* QRenderState()
{
    RenderContext* context = BSGraphics_pCurContext;
    if (!context)
        return &BSGraphics_pDefaultContext->state;
    return &context->state;
}

// Stand-in for the renderer's pixel shader texture setter.
static void SetPSTexture(unsigned int auiSlot, Texture* apTexture)
{
    void* resource = apTexture ? apTexture->pSRView : 0;
    RenderState* state = QRenderState();
    if (state->pPSTexture[auiSlot] != resource) {
        state->uiPSTextureDirtyBits |= 1 << auiSlot;
        state->pPSTexture[auiSlot] = resource;
        if (apTexture) {
            uint32_t minLod = apTexture->uiMinLOD;
            if (state->uiPSTextureMinLodMode[auiSlot] != minLod) {
                state->uiPSTextureMinLodMode[auiSlot] = minLod;
                state->uiPSSamplerDirtyBits |= 1 << auiSlot;
            }
        }
    }
}

// Stand-in for the renderer's texture address mode setter.
static void SetPSTextureAddressMode(unsigned int auiSlot, uint32_t aeMode)
{
    RenderState* state = QRenderState();
    if (state->ePSTextureAddressMode[auiSlot] != aeMode) {
        state->uiPSSamplerDirtyBits |= 1 << auiSlot;
        state->ePSTextureAddressMode[auiSlot] = aeMode;
    }
}

// Stand-in for the renderer's texture filter mode setter.
static void SetPSTextureFilterMode(unsigned int auiSlot, uint32_t aeMode)
{
    RenderState* state = QRenderState();
    if (state->ePSTextureFilterMode[auiSlot] != aeMode) {
        state->uiPSSamplerDirtyBits |= 1 << auiSlot;
        state->ePSTextureFilterMode[auiSlot] = aeMode;
    }
}

// Stand-in for the renderer's alpha blend mode setter.
static void SetAlphaBlendMode(uint32_t aeMode)
{
    RenderState* state = QRenderState();
    if (state->eAlphaBlendMode != aeMode) {
        state->eAlphaBlendMode = aeMode;
        state->uiStateUpdateFlags |= 0x10;
    }
}

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    NiColorA operator*(float afScalar) const
    {
        NiColorA result = *this;
        result.r *= afScalar;
        result.g *= afScalar;
        result.b *= afScalar;
        result.a *= afScalar;
        return result;
    }
};

// Converts an sRGB/gamma color to linear space, preserving alpha.
static NiColorA LinearizeColor(const NiColorA& arColor)
{
    NiColorA result;
    result.r = powf(arColor.r, 2.2f);
    result.g = powf(arColor.g, 2.2f);
    result.b = powf(arColor.b, 2.2f);
    result.a = arColor.a;
    return result;
}

struct BSEffectShaderData
{
    void* pNodeFilterFunction;
    uint64_t unk08;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    uint32_t eTextureClampMode;
    NiColorA FillColor;
    NiColorA RimColor;
    float fBaseFillScale;
    float fBaseFillAlpha;
    float fBaseRimAlpha;
    float fUOffset;
    float fVOffset;
    float fUScale;
    float fVScale;
    float fEdgeExponent;
    float fBoundDiameter;
    uint32_t eSrcBlendMode;
    uint32_t eDestBlendMode;
    uint32_t eZTestFunc;
    uint8_t ucAlphaTestRef;
};

struct BSFadeNode
{
    uint8_t pad00[0xB8];
    float value0B8;
    float value0BC;
};

class BSShaderProperty
{
public:
    uint8_t pad00[0x28];
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    uint64_t kRenderPassList;
    uint64_t kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    uint64_t ClearRenderPassesLock;
};


namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        void* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
        uint8_t pad11[7];
    };
}

// Constant group accessor: an unused constant maps to a scratch buffer.
template <class T>
T& PixelConstant(BSGraphics::ConstantGroup* apGroup, unsigned int auiIndex)
{
    uint8_t offset = BSShader_pCurrentPixelShader->constantOffsets[auiIndex];
    if (offset != 0xff)
        return *reinterpret_cast<T*>(apGroup->pData + offset);
    return *reinterpret_cast<T*>(&BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
}

class BSShaderAccumulator
{
public:
    uint8_t pad00[0x570];
    __m128 unknown570;
};

// Returns the current BSShaderAccumulator.
BSShaderAccumulator* BSShaderManager_GetCurrentAccumulator();

class BSEffectShader
{
public:
    void SetupGeometryMembrane(BSShaderProperty* apProp, DirectX::XMMATRIX& aWorld, DirectX::XMMATRIX& aInvworld, NiAlphaProperty* apAlpha, BSGraphics::ConstantGroup* apVertexGroup, BSGraphics::ConstantGroup* apPixelGroup);

    uint8_t pad00[0x118];
    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;
};

// src: PC_PDB_2019 0x142887f70
void BSEffectShader::SetupGeometryMembrane(BSShaderProperty* apProp, DirectX::XMMATRIX& aWorld, DirectX::XMMATRIX& aInvworld, NiAlphaProperty* apAlpha, BSGraphics::ConstantGroup* apVertexGroup, BSGraphics::ConstantGroup* apPixelGroup)
{
    BSEffectShaderData* data = apProp->pEffectData;

    NiColorA* __restrict color = &PixelConstant<NiColorA>(apPixelGroup, 0);
    float* __restrict extra = &PixelConstant<float>(apPixelGroup, 3);
    extra[0] = data->fEdgeExponent;

    if (uiCurrentTechniqueID & 0x2000) {
        *color = LinearizeColor(data->FillColor);
        extra[2] = data->fBaseFillScale;
    } else {
        float scale = data->fBaseFillScale;
        *color = LinearizeColor(data->FillColor) * scale;
    }

    NiColorA* __restrict rimColor = &PixelConstant<NiColorA>(apPixelGroup, 2);
    *rimColor = LinearizeColor(data->RimColor);

    uint8_t worldOffset = BSShader_pCurrentVertexShader->constantOffsets[1];
    if (worldOffset != 0xff) {
        DirectX::XMMATRIX& world = *reinterpret_cast<DirectX::XMMATRIX*>(apVertexGroup->pData + worldOffset);
        world = DirectX::XMMatrixTranspose(aWorld);
    }

    uint8_t texCoordOffset = BSShader_pCurrentVertexShader->constantOffsets[8];
    if (texCoordOffset != 0xff) {
        float* __restrict texCoord = apVertexGroup->pData + texCoordOffset;
        texCoord[0] = data->fUOffset;
        texCoord[1] = data->fVOffset;
        texCoord[2] = data->fUScale;
        texCoord[3] = data->fVScale;
    }

    uint8_t eyeOffset = BSShader_pCurrentVertexShader->constantOffsets[4];
    if (eyeOffset != 0xff) {
        DirectX::XMVECTOR& eye = *reinterpret_cast<DirectX::XMVECTOR*>(apVertexGroup->pData + eyeOffset);
        eye = DirectX::XMVector3TransformCoord(BSShaderManager_GetCurrentAccumulator()->unknown570, aInvworld);
    }

    uint8_t fadeOffset = BSShader_pCurrentVertexShader->constantOffsets[10];
    if (fadeOffset != 0xff) {
        float* vertex = apVertexGroup->pData + fadeOffset;
        BSFadeNode* fade = apProp->pFadeNode;
        float fadeEnd = fade->value0BC;
        vertex[0] = fade->value0B8 - fadeEnd;
        vertex[1] = fadeEnd * 2.0f;
        RenderState* state = QRenderState();
        *reinterpret_cast<uint32_t*>(&vertex[2]) = state->value6B8;
    }

    SetPSTexture(0, data->spBaseTexture ? data->spBaseTexture->pRendererTexture : 0);
    SetPSTextureAddressMode(0, 3);

    if ((uiCurrentTechniqueID & 0x2000) || (uiCurrentTechniqueID & 0x4000)) {
        SetPSTexture(4, data->spPaletteTexture ? data->spPaletteTexture->pRendererTexture : 0);
        SetPSTextureAddressMode(4, 0);
        SetPSTextureFilterMode(4, 1);
    }

    if (BSShader_pCurrentPixelShader->constantOffsets[1] != 0xff) {
        float* alpha = apPixelGroup->pData + BSShader_pCurrentPixelShader->constantOffsets[1];
        if (uiCurrentTechniqueID & 0x20000) {
            if (apAlpha) {
                float value = static_cast<float>(apAlpha->m_ucAlphaTestRef) * (1.0f / 255.0f) + 0.00392152928f;
                if (apAlpha->m_ucAlphaTestRef == 4)
                    value += (1.0f / 255.0f);
                alpha[0] = value;
            }
        } else {
            alpha[0] = 1.0f;
        }
        if (data->spBlockOutTexture) {
            alpha[1] = static_cast<float>(data->ucAlphaTestRef) * (1.0f / 255.0f) + 0.00392152928f;
            SetPSTexture(0, data->spBlockOutTexture ? data->spBlockOutTexture->pRendererTexture : 0);
            SetPSTextureAddressMode(0, 3);
        } else {
            alpha[1] = 1.0f;
        }
    }

    if (data->spBlockOutTexture) {
        SetPSTexture(0, data->spBlockOutTexture->pRendererTexture);
        SetPSTextureAddressMode(0, 3);
    }

    if (data->eSrcBlendMode == 6 && data->eDestBlendMode == 7)
        SetAlphaBlendMode(1);
    else if (data->eSrcBlendMode == 6 && data->eDestBlendMode == 0)
        SetAlphaBlendMode(2);
    else if (data->eSrcBlendMode == 4 && data->eDestBlendMode == 1)
        SetAlphaBlendMode(3);
    else if (data->eSrcBlendMode == 0 && data->eDestBlendMode == 7)
        SetAlphaBlendMode(4);

    {
        RenderState* state = QRenderState();
        if (state->setting0C0 != 1) {
            state->uiStateUpdateFlags |= 8;
            state->setting0C0 = 1;
        }
    }
    {
        RenderState* state = QRenderState();
        if (state->setting0BC != 1) {
            state->uiStateUpdateFlags |= 8;
            state->setting0BC = 1;
        }
    }
    {
        RenderState* state = QRenderState();
        if (state->setting0A8 != 1) {
            state->uiStateUpdateFlags |= 4;
            state->setting0A8 = 1;
        }
    }
}
}   // namespace ns_BSEffectShader_SetupGeometryMembrane

// @f4 0x1428887a0  bsshader/shaders/BSEffectShader.cpp:1198
void BSEffectShader_GetTechniqueName(const void* shader, unsigned int flags, char* name, unsigned int capacity)
{
    strcpy_s(name, capacity, "BSEffect");
    if (flags & (1u << 0))
        strcat_s(name, capacity, "Vc");
    if (flags & (1u << 1))
        strcat_s(name, capacity, "Sk");
    if (flags & (1u << 2))
        strcat_s(name, capacity, "Tex");
    if (flags & (1u << 3))
        strcat_s(name, capacity, "I");
    if (flags & (1u << 4))
        strcat_s(name, capacity, "Fo");
    if (flags & (1u << 5))
        strcat_s(name, capacity, "Ab");
    if (flags & (1u << 6))
        strcat_s(name, capacity, "Mb");
    if (flags & (1u << 7))
        strcat_s(name, capacity, "Ptcl");
    if (flags & (1u << 8))
        strcat_s(name, capacity, "Sptcl");
    if (flags & (1u << 9))
        strcat_s(name, capacity, "Mem");
    if (flags & (1u << 10))
        strcat_s(name, capacity, "Lit");
    if (flags & (1u << 11))
        strcat_s(name, capacity, "Projuv");
    if (flags & (1u << 12))
        strcat_s(name, capacity, "Soft");
    if ((flags & (1u << 13)) && (flags & (1u << 14)))
        strcat_s(name, capacity, "Grayca");
    else if (flags & (1u << 13))
        strcat_s(name, capacity, "Grayc");
    else if (flags & (1u << 14))
        strcat_s(name, capacity, "Graya");
    if (flags & (1u << 15))
        strcat_s(name, capacity, "Notexa");
    if (flags & (1u << 16))
        strcat_s(name, capacity, "Mbdecal");
    if (flags & (1u << 17))
        strcat_s(name, capacity, "At");
    if (flags & (1u << 18))
        strcat_s(name, capacity, "Sky");
    if (flags & (1u << 19))
        strcat_s(name, capacity, "Env");
    if (flags & (1u << 20))
        strcat_s(name, capacity, "Pip");
    if (flags & (1u << 21))
        strcat_s(name, capacity, "Rgbfo");
    if (flags & (1u << 22))
        strcat_s(name, capacity, "Dist");
    if (flags & (1u << 23))
        strcat_s(name, capacity, "N");
    if (flags & (1u << 24))
        strcat_s(name, capacity, "Envr");
    if (flags & (1u << 25))
        strcat_s(name, capacity, "Envs");
    if (flags & (1u << 26))
        strcat_s(name, capacity, "Eye");
    if (flags & (1u << 27))
        strcat_s(name, capacity, "Uimr");
    if (flags & (1u << 28))
        strcat_s(name, capacity, "D");
    if (flags & (1u << 29))
        strcat_s(name, capacity, "Mi");
    if (flags & (1u << 30))
        strcat_s(name, capacity, "Pma");
}

// @f4 0x142888af0  bsshader/shaders/BSEffectShader.cpp:1278
extern float BSEffectShader_fFalloffThreshold;
extern float BSEffectShader_fAlphaToRGBScale;

void BSEffectShader_SetBloodParams(float value, float value2)
{
    BSEffectShader_fFalloffThreshold = value;
    BSEffectShader_fAlphaToRGBScale = value2;
}

// @f4 0x142888b10  bsshader/shaders/BSEffectShader.cpp:99
// Does nothing (an empty override or callback).
void BSEffectShader_Shutdown()
{
}

// @f4 0x142888b20  bsshader/shaders/BSEffectShader.cpp:1185
namespace ns_BSEffectShader_GetBonesVertexConstant {
class BSEffectShader;

unsigned int BSEffectShader_GetBonesVertexConstant(const BSEffectShader*)
{
    return 2u;
}
}   // namespace ns_BSEffectShader_GetBonesVertexConstant

// @f4 0x142888b30  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSEffectShader_lambda_438ac3e3_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x142888b40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSEffectShader_lambda_438ac3e3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSEffectShader_lambda_438ac3e3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSEffectShader_lambda_438ac3e3_operator_call

// @f4 0x142888bd0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSEffectShader_lambda_ec22a14b_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x142888bf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSEffectShader_lambda_ec22a14b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSEffectShader_lambda_ec22a14b_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSEffectShader_lambda_ec22a14b_helper_func_cdecl

// @f4 0x142888c20
namespace ns_BSEffectShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSEffectShader (src: RTTI)
struct BSEffectShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSEffectShader@@6B@
extern const void* const BSEffectShader_vftable_NiRefObject[];
// src: RTTI vtable ??_7BSEffectShader@@6BBSReloadShaderI@@@
extern const void* const BSEffectShader_vftable_BSReloadShaderI[];
extern void* BSEffectShader_pInstance;
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSEffectShader vtable)
BSEffectShader* BSEffectShader_ScalarDeletingDestructor(BSEffectShader* object, uint32_t flags)
{
    object->vtable = BSEffectShader_vftable_NiRefObject;
    object->vtableBSReloadShaderI = BSEffectShader_vftable_BSReloadShaderI;
    BSEffectShader_pInstance = 0;
    BSShader_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSEffectShader_scalar_deleting_dtor

// @f4 0x142888e20  bsgraphics/win32/BSGraphicsRenderer.inl:938
namespace ns_BSGraphics_Renderer_SetTexture_BSEffectShader {
struct Texture {
    void* pSRView;               // 0x0
    char pad08[0x3c - 0x8];
    uint8_t uiMinLOD;               // 0x3c
};

struct RenderState {
    char pad00[0x14];
    uint32_t dirtyA;            // 0x14
    uint32_t dirtyB;            // 0x18
    char pad1c[0x3e0 - 0x1c];
    void* pointers[16];         // 0x3e0
    uint32_t slots[16];         // 0x460
};

struct Context {
    char pad[0x1b70];
    RenderState state;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

void BSGraphics_Renderer_SetTexture_BSEffectShader(void* unused, uint32_t auiStage, Texture* apTexture, uint32_t auiMinLOD)
{
    void* pointer = apTexture ? apTexture->pSRView : 0;
    RenderState& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (s.pointers[auiStage] != pointer)
    {
        s.pointers[auiStage] = pointer;
        s.dirtyA |= 1 << auiStage;
    }
    uint32_t slot = apTexture->uiMinLOD;
    if (slot > auiMinLOD)
        auiMinLOD = slot;
    if (s.slots[auiStage] != auiMinLOD)
    {
        s.slots[auiStage] = auiMinLOD;
        s.dirtyB |= 1 << auiStage;
    }
}
}   // namespace ns_BSGraphics_Renderer_SetTexture_BSEffectShader

// @f4 0x142b4e240  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShader();

void init_BSResource_StreamerTraits_MaxKeyValue_BSEffectShader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShader);
}

// @f4 0x142c0ae10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShader
