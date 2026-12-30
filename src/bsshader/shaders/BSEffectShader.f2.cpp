// Functions of bsshader/shaders/BSEffectShader in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <string.h>
#include <stddef.h>
#include <DirectXMath.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "types/D3D11_MAPPED_SUBRESOURCE.h"
#include "types/BSEffectShader.h"
#include "types/ID3D11PixelShader.h"
#include "enums/BSGraphics.h"

// @f4 0x1428855a0  bsshader/shaders/BSEffectShader.cpp:178
#pragma push_macro("WITH_STATE")
namespace ns_BSEffectShader_SetupTechnique {
// Sets up one effect-shader pass from a technique value: picks the shaders, fills the
// pass constants (screen scale, a few optional vectors and arrays), sets blend and sampler
// state for the technique and uploads the constant buffers.


struct PixelLayout {
    uint8_t unk00[0x69];
    uint8_t screenSlot;
    uint8_t unk6A[4];
    uint8_t flagSlot;
    uint8_t vectorSlot;
    uint8_t arraySlot;
    uint8_t arrayExtraSlot;
};

struct VertexLayout {
    uint8_t unk00[0x74];
    uint8_t scaleSlot;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct ScreenInfo {
    uint8_t unk000[0x170];
    float x;
    float y;
};

struct Device;
struct DeviceOps {
    void* methods0[7];
    void (*vertexBuffer)(Device* device, uint32_t slot, uint32_t count, ConstantGroup* group);
    void* methods1[7];
    void (*unmap)(Device* device, void* buffer, uint32_t flags);
    void (*pixelBuffer)(Device* device, uint32_t slot, uint32_t count, ConstantGroup* group);
};
struct Device {
    DeviceOps* ops;
};

struct RenderState {
    uint32_t dirty;
    uint8_t unk04[0x10];
    uint32_t texturesDirty;
    uint32_t samplersDirty;
    uint8_t unk1C[0xe];
    uint8_t flagA;
    uint8_t unk2B[0x7d];
    uint32_t depthMode;
    uint8_t unkAC[0x18];
    uint32_t modeC4;
    uint8_t unkC8[8];
    uint32_t rasterMode;
    uint8_t unkD4[0x28c];
    uint32_t addressMode[16];
    uint32_t filterMode[16];
    void* textures[16];
    uint8_t unk460[0x1c0];
    void* vertexBuffers[3];
    void* pixelBuffers[3];

    void SetFlagA(uint8_t value)
    {
        if (value != flagA) {
            dirty |= 0x20;
            flagA = value;
        }
    }
    void SetModeC4(uint32_t mode)
    {
        if (modeC4 != mode) {
            dirty |= 8;
            modeC4 = mode;
        }
    }
    void SetRasterModeB(uint32_t mode)
    {
        if (rasterMode != mode) {
            rasterMode = mode;
            dirty |= 0x10;
        }
    }
    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        if (addressMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            addressMode[slot] = mode;
        }
    }
    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        if (filterMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            filterMode[slot] = mode;
        }
    }
    void ClearTexture(uint32_t slot)
    {
        if (textures[slot] != 0) {
            texturesDirty |= 1u << slot;
            textures[slot] = 0;
        }
    }
};

struct Renderer {
    uint8_t context[0x1b70];
    RenderState state;
};

extern __declspec(thread) Renderer* BSGraphics_pCurContext;
extern __declspec(thread) Device* BSGraphics_pContext;
extern Renderer* BSGraphics_pDefaultContext;
extern VertexLayout* BSShader_pCurrentVertexShader;
extern PixelLayout* BSShader_pCurrentPixelShader;
extern ScreenInfo* BSShaderManager_spCamera;
extern __declspec(align(16)) Vec4 BSShaderManager_St_MaskRectParams_r;
extern float BSShaderManager_St_pUIMaskRectsA_0_r[];
extern float BSShaderManager_St_pUIMaskRectColorsA_0_r[];
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[4];
extern char BSShaderManager_St_bMenuScreenPremultAlpha;
extern char BSShaderManager_St_bMenuScreenPostAA;
extern float BSShaderManager_St_fMenuScreenAlpha;
extern float BSShaderManager_St_fPipboyScreenEmitIntensity;
extern float BSShaderManager_St_fCameraNear;
extern float BSShaderManager_St_fCameraFar;
extern uint32_t BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth;
extern uint32_t BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight;
extern char BSGraphics_gRenderer;
extern char BSGraphics_gRenderTargetManager;

uint32_t BSEffectShaderMacros_GetVertexShaderID(uint32_t technique);
uint32_t BSEffectShaderMacros_GetPixelShaderID(uint32_t technique);
bool BSShader_BeginTechnique(void* pass, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(void* owner, VertexLayout* layout, uint32_t index);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(void* owner, PixelLayout* layout, uint32_t index);
void BSGraphics_Renderer_RasterStateSetScissorRect_float(void* owner, float x, float y, float z, float w);
void BSGraphics_RenderTargetManager_SetTextureDepth_TextureAddressMode(void* target, uint32_t a, uint32_t b, uint32_t c);
void BSGraphics_CheckCurrentThread();

#define WITH_STATE(call) { RenderState* st; if (BSGraphics_pCurContext) st = &BSGraphics_pCurContext->state; else st = &BSGraphics_pDefaultContext->state; st->call; }

bool BSEffectShader_SetupTechnique(BSEffectShader* pass, uint32_t auiCurrentPass)
{
    uint32_t vertexShader = BSEffectShaderMacros_GetVertexShaderID(auiCurrentPass);
    uint32_t pixelShader = BSEffectShaderMacros_GetPixelShaderID(auiCurrentPass);
    uint32_t wantsVector = auiCurrentPass & 0x8000000;
    if (wantsVector > 0 && BSShaderManager_St_MaskRectParams_r.x == 0.0f)
        return false;
    bool ready = BSShader_BeginTechnique(pass, vertexShader, 0, 0, pixelShader);
    if (ready) {
        pass->uiCurrentTechniqueID = auiCurrentPass;
        ConstantGroup* vertexGroup = BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);
        ConstantGroup* pixelGroup = BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);
        uint8_t flag = !((pass->uiCurrentTechniqueID >> 29) & 1);
        WITH_STATE(SetFlagA(flag))
        if (BSShader_pCurrentVertexShader->scaleSlot != 0xff) {
            float w = (float)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth;
            float h = (float)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight;
            float* c = vertexGroup->data + BSShader_pCurrentVertexShader->scaleSlot;
            c[0] = 1.0f;
            c[1] = w / h;
        }
        if (wantsVector) {
            float* vec = BSShader_pCurrentPixelShader->vectorSlot != 0xff ? pixelGroup->data + BSShader_pCurrentPixelShader->vectorSlot : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
            *(Vec4*)vec = BSShaderManager_St_MaskRectParams_r;
            uint32_t count = (uint32_t)BSShaderManager_St_MaskRectParams_r.x;
            uint32_t bytes = count << 4;
            float* arr = BSShader_pCurrentPixelShader->arraySlot != 0xff ? pixelGroup->data + BSShader_pCurrentPixelShader->arraySlot : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
            memcpy_s(arr, bytes, BSShaderManager_St_pUIMaskRectsA_0_r, bytes);
            if (count == 1) {
                BSGraphics_Renderer_RasterStateSetScissorRect_float(&BSGraphics_gRenderer, fabsf(arr[0]), arr[1], arr[2], arr[3]);
                WITH_STATE(SetModeC4(1))
            }
            if (BSShader_pCurrentPixelShader->arrayExtraSlot != 0xff)
                memcpy_s(pixelGroup->data + BSShader_pCurrentPixelShader->arrayExtraSlot, bytes, BSShaderManager_St_pUIMaskRectColorsA_0_r, bytes);
        }
        if (auiCurrentPass & 0x100000) {
            float* t = BSShader_pCurrentPixelShader->flagSlot != 0xff ? pixelGroup->data + BSShader_pCurrentPixelShader->flagSlot : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
            t[0] = BSShaderManager_St_bMenuScreenPremultAlpha ? 1.0f : 0.0f;
            t[1] = BSShaderManager_St_bMenuScreenPostAA ? 1.0f : 0.0f;
            t[2] = BSShaderManager_St_fMenuScreenAlpha;
            t[3] = BSShaderManager_St_fPipboyScreenEmitIntensity;
        }
        if (auiCurrentPass & 0x1000) {
            float* __restrict t = BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
            if (BSShader_pCurrentPixelShader->screenSlot != 0xff)
                t = pixelGroup->data + BSShader_pCurrentPixelShader->screenSlot;
            float y = BSShaderManager_spCamera->y;
            float x = BSShaderManager_spCamera->x;
            float d = y - x;
            t[1] = x;
            BSShaderManager_St_fCameraNear = x;
            t[2] = d;
            BSShaderManager_St_fCameraFar = y;
            BSGraphics_RenderTargetManager_SetTextureDepth_TextureAddressMode(&BSGraphics_gRenderTargetManager, 3, 1, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
            RenderState* st;
            if (BSGraphics_pCurContext)
                st = &BSGraphics_pCurContext->state;
            else
                st = &BSGraphics_pDefaultContext->state;
            st->SetAddressMode(3, 0);
            st->SetFilterMode(3, 0);
        }
        uint32_t current = pass->uiCurrentTechniqueID;
        if (current & 4)
            WITH_STATE(SetFilterMode(0, 3))
        else if (!(current & 0x1000))
            WITH_STATE(ClearTexture(0))
        if (auiCurrentPass & 0x10000000)
            WITH_STATE(SetRasterModeB(1))
        else if (auiCurrentPass & 0x40000000)
            WITH_STATE(SetRasterModeB(2))
        BSGraphics_CheckCurrentThread();
        if (vertexGroup->buffer)
            BSGraphics_pContext->ops->unmap(BSGraphics_pContext, vertexGroup->buffer, 0);
        if (pixelGroup->buffer)
            BSGraphics_pContext->ops->unmap(BSGraphics_pContext, pixelGroup->buffer, 0);
        BSGraphics_CheckCurrentThread();
        RenderState* state = BSGraphics_pCurContext ? &BSGraphics_pCurContext->state : &BSGraphics_pDefaultContext->state;
        if (pixelGroup->buffer != state->pixelBuffers[0]) {
            BSGraphics_pContext->ops->pixelBuffer(BSGraphics_pContext, 0, 1, pixelGroup);
            state->pixelBuffers[0] = pixelGroup->buffer;
        }
        BSGraphics_CheckCurrentThread();
        state = BSGraphics_pCurContext ? &BSGraphics_pCurContext->state : &BSGraphics_pDefaultContext->state;
        if (vertexGroup->buffer != state->vertexBuffers[0]) {
            BSGraphics_pContext->ops->vertexBuffer(BSGraphics_pContext, 0, 1, vertexGroup);
            state->vertexBuffers[0] = vertexGroup->buffer;
        }
    }
    return ready;
}
}   // namespace ns_BSEffectShader_SetupTechnique
#pragma pop_macro("WITH_STATE")

// @f4 0x142885b20  bsshader/shaders/BSEffectShader.cpp:346
namespace ns_BSEffectShader_SetupMaterial {
// BSEffectShader, virtual function slot 4: sets the textures, sampler states and shader
// constants of one effect material before it is drawn.

struct ImageResource;
struct TextureView;
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct Texture {
    TextureView* pSRView;

    uint8_t GetFormat()
    {
        const size_t formatOffset = 0x3c;
        return RenderField<uint8_t>(this, formatOffset);
    }
};

// A texture of a material: the renderer's binding sits at +0x38.
struct MaterialTexture {
    Texture* GetBinding()
    {
        const size_t bindingOffset = 0x38;
        return RenderField<Texture*>(this, bindingOffset);
    }
};

struct TextureStage {
    void BindTexture(uint32_t slot, Texture* binding, TextureView* view)
    {
        const size_t viewOffset = 0x3e0;
        const size_t formatOffset = 0x460;
        const size_t dirtyViewsOffset = 0x14;
        const size_t dirtySamplersOffset = 0x18;
        TextureView*& currentView = RenderField<TextureView*>(this, viewOffset + slot * sizeof(view));
        const uint32_t slotMask = 1u << slot;
        if (currentView != view) {
            RenderField<uint32_t>(this, dirtyViewsOffset) |= slotMask;
            currentView = view;
            if (binding) {
                const uint32_t format = binding->GetFormat();
                uint32_t& currentFormat = RenderField<uint32_t>(this, formatOffset + slot * sizeof(format));
                if (currentFormat != format) {
                    currentFormat = format;
                    RenderField<uint32_t>(this, dirtySamplersOffset) |= slotMask;
                }
            }
        }
    }

    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        const size_t addressModesOffset = 0x360;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, addressModesOffset + slot * sizeof(mode));
        if (current != mode) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        const size_t filterModesOffset = 0x3a0;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, filterModesOffset + slot * sizeof(mode));
        if (current != mode) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    uint32_t& FilterMode(uint32_t slot)
    {
        const size_t filterModesOffset = 0x3a0;
        return RenderField<uint32_t>(this, filterModesOffset + slot * sizeof(uint32_t));
    }

    uint32_t& DirtySamplers()
    {
        const size_t dirtySamplersOffset = 0x18;
        return RenderField<uint32_t>(this, dirtySamplersOffset);
    }

    GpuBuffer*& GetVertexConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x620;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }

    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;

    float* GetParameter(uint8_t index, float* fallback)
    {
        return index != UINT8_MAX ? constants + index : fallback;
    }

    void SetParameter(uint8_t index, float* fallback, const float& value)
    {
        *GetParameter(index, fallback) = value;
    }
};

struct GraphicsDevice {
    const void* methods;

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindVertexConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[7](this, slot, 1, buffer);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;

struct Float2 {
    float x;
    float y;
};

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

// The effect material (BSEffectShaderMaterial).
struct EffectMaterial {
    void* vtable;                     // 00
    uint32_t refCount;                // 08
    Float2 texCoordOffset[2];         // 0c
    Float2 texCoordScale[2];          // 1c
    uint32_t hash;                    // 2c
    uint32_t hashExtra;               // 30
    uint32_t unknown34;               // 34
    Float4 falloff;                   // 38
    Float4 baseColor;                 // 48
    MaterialTexture* textures[5];     // 58: base, grayscale, greyscale palette, environment, environment mask
    float softDepth;                  // 80
    float baseColorScale;             // 84
    MaterialTexture* lightingTextures[5]; // 88
    float environmentScale;           // b0
    uint8_t baseAddressMode;          // b4
    uint8_t alphaReference;           // b5
    uint8_t greyscaleAddressMode;     // b6

    Float2* GetTexCoordOffsets() { return texCoordOffset; }
    Float2* GetTexCoordScales() { return texCoordScale; }
    Float4& GetFalloff() { return falloff; }
    Float4& GetBaseColor() { return baseColor; }
    MaterialTexture*& GetTexture(size_t offset) { return RenderField<MaterialTexture*>(this, offset); }
    const float& GetSoftDepth() { return softDepth; }
    const float& GetBaseColorScale() { return baseColorScale; }
    const float& GetEnvironmentScale() { return environmentScale; }
    uint8_t GetBaseAddressMode() { return baseAddressMode; }
    uint8_t GetAlphaReference() { return alphaReference; }
    uint8_t GetGreyscaleAddressMode() { return greyscaleAddressMode; }
};
struct BSEffectShader {
    uint32_t GetFlags() { return RenderField<uint32_t>(this, 0x118); }
    void SetupMaterial(EffectMaterial* material);
};

struct Renderer;
extern Renderer BSGraphics_gRenderer;
struct ShaderState;
extern ShaderState BSGraphics_gRenderTargetManager;
extern ShaderBufferLayout* BSShader_pCurrentVertexShader;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern Float4 BSGraphics_Renderer_GetShaderConstantPointer_tmp;
extern Float4 BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;
extern float BSShaderManager_St_fCameraNear;
extern float BSShaderManager_St_fCameraFar;
extern int32_t BSShaderManager_St_uiPipboyScreenTarget;
extern float real_400ccccd;
extern float real_3b808081;

void BSGraphics_Renderer_SetTexture_Interface3DRenderer(Renderer* renderer, uint32_t slot, Texture* binding);
void BSGraphics_Renderer_SetTexture_BSEffectShader(Renderer* renderer, uint32_t slot, Texture* binding, uint8_t addressMode);
ShaderBufferSlot* BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(Renderer* renderer, ShaderBufferLayout* layout, int32_t bank);
ShaderBufferSlot* BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(Renderer* renderer, ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(ShaderState* state, uint32_t slot, uint32_t target);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(ShaderState* state, uint32_t slot, int32_t target, int32_t face);
void BSGraphics_CheckCurrentThread();

static inline Texture* BindingOf(MaterialTexture* texture)
{
    return texture ? texture->GetBinding() : 0;
}

void BSEffectShader::SetupMaterial(EffectMaterial* apMaterial)
{
    uint32_t flags = GetFlags();
    if (flags & 0x200) {
        if (!(flags & 0x800000)) {
            BSGraphics_Renderer_SetTexture_Interface3DRenderer(&BSGraphics_gRenderer, 1, BindingOf(apMaterial->GetTexture(0x50)));
            TextureStage& stage = GetTextureStage();
            stage.SetAddressMode(1, 3);
            stage.SetFilterMode(1, 3);
        }
        if (GetFlags() & 0x20000) {
            BSGraphics_Renderer_SetTexture_Interface3DRenderer(&BSGraphics_gRenderer, 2, BindingOf(apMaterial->GetTexture(0x48)));
            TextureStage& stage = GetTextureStage();
            stage.SetAddressMode(2, 3);
            if (stage.FilterMode(2) != 3) {
                stage.FilterMode(2) = 3;
                stage.DirtySamplers() |= 1u << 2;
            }
        }
        return;
    }

    ShaderBufferSlot* vertex = BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    float* vertexFallback = &BSGraphics_Renderer_GetShaderConstantPointer_tmp.x;
    if (GetFlags() & 4) {
        if (MaterialTexture* base = apMaterial->GetTexture(0x58)) {
            Texture* binding = base->GetBinding();
            uint32_t mode = apMaterial->GetBaseAddressMode();
            GetTextureStage().BindTexture(0, binding, binding ? binding->pSRView : 0);
            GetTextureStage().SetAddressMode(0, mode);
        }
        float* texCoords = vertex->GetParameter(BSShader_pCurrentVertexShader->GetParameterIndex(0x17), vertexFallback);
        texCoords[0] = apMaterial->GetTexCoordOffsets()[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
        texCoords[1] = apMaterial->GetTexCoordOffsets()[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
        texCoords[2] = apMaterial->GetTexCoordScales()[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
        texCoords[3] = apMaterial->GetTexCoordScales()[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
    }
    flags = GetFlags();
    if ((flags & 0x2000) || (flags & 0x4000)) {
        MaterialTexture* greyscale = apMaterial->GetTexture(0x60);
        Texture* binding;
        TextureView* view;
        if (greyscale) {
            binding = greyscale->GetBinding();
            view = binding ? binding->pSRView : 0;
        } else {
            binding = 0;
            view = 0;
        }
        GetTextureStage().BindTexture(4, binding, view);
        TextureStage& stage = GetTextureStage();
        stage.SetAddressMode(4, 0);
        stage.SetFilterMode(4, 1);
    }

    ShaderBufferSlot* pixel = BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    float* pixelFallback = &BSGraphics_Renderer_GetShaderConstantPointer_tmp_2.x;
    ShaderBufferLayout* pixelLayout = BSShader_pCurrentPixelShader;
    Float4* color = reinterpret_cast<Float4*>(pixel->GetParameter(pixelLayout->GetParameterIndex(0x12), pixelFallback));
    if (GetFlags() & 0x2000) {
        *color = apMaterial->GetBaseColor();
        pixel->SetParameter(pixelLayout->GetParameterIndex(0x13), pixelFallback, apMaterial->GetBaseColorScale());
        pixelLayout = BSShader_pCurrentPixelShader;
    } else {
        color->x = apMaterial->baseColor.x * apMaterial->baseColorScale;
        color->y = apMaterial->baseColor.y * apMaterial->baseColorScale;
        color->z = apMaterial->baseColor.z * apMaterial->baseColorScale;
        color->w = apMaterial->baseColor.w;
    }
    Float4 linear;
    linear.x = powf(color->x, real_400ccccd);
    linear.y = powf(color->y, real_400ccccd);
    linear.z = powf(color->z, real_400ccccd);
    linear.w = color->w;
    *color = linear;
    uint8_t alphaIndex = pixelLayout->GetParameterIndex(0x14);
    if (alphaIndex != UINT8_MAX) {
        float* alphaParams = pixel->constants + alphaIndex;
        alphaParams[0] = fabsf((float)apMaterial->GetAlphaReference() * real_3b808081);
        if (GetFlags() & 0x1000) {
            ShaderBufferLayout* vertexLayout = BSShader_pCurrentVertexShader;
            alphaParams[1] = BSShaderManager_St_fCameraNear * BSShaderManager_St_fCameraFar / apMaterial->GetSoftDepth();
            vertex->SetParameter(vertexLayout->GetParameterIndex(0x16), vertexFallback, apMaterial->GetSoftDepth());
        }
    }
    if (GetFlags() & 0x200010) {
        float* falloff = vertex->GetParameter(BSShader_pCurrentVertexShader->GetParameterIndex(0x15), vertexFallback);
        const Float4& source = apMaterial->GetFalloff();
        falloff[0] = source.x;
        falloff[1] = source.y;
        falloff[2] = source.z;
        falloff[3] = source.w;
    }
    if (GetFlags() & 0x80000) {
        BSGraphics_Renderer_SetTexture_BSEffectShader(&BSGraphics_gRenderer, 5, BindingOf(apMaterial->GetTexture(0x68)), apMaterial->GetGreyscaleAddressMode());
        TextureStage& greyscale = GetTextureStage();
        greyscale.SetAddressMode(5, 0);
        greyscale.SetFilterMode(5, 1);
        BSGraphics_Renderer_SetTexture_Interface3DRenderer(&BSGraphics_gRenderer, 7, BindingOf(apMaterial->GetTexture(0x70)));
        TextureStage& environment = GetTextureStage();
        environment.SetAddressMode(7, 3);
        environment.SetFilterMode(7, 1);
        BSGraphics_Renderer_SetTexture_Interface3DRenderer(&BSGraphics_gRenderer, 1, BindingOf(apMaterial->GetTexture(0x78)));
        TextureStage& mask = GetTextureStage();
        mask.SetAddressMode(1, 3);
        mask.SetFilterMode(1, 1);
        pixel->SetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x15), pixelFallback, apMaterial->GetEnvironmentScale());
    }
    if (GetFlags() & 0x1000000) {
        BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 8, 8);
        TextureStage& stage = GetTextureStage();
        stage.SetAddressMode(8, 3);
        stage.SetFilterMode(8, 1);
        *pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x1a), pixelFallback) = 512.0f;
    }
    if (GetFlags() & 0x400000) {
        BSGraphics_Renderer_SetTexture_Interface3DRenderer(&BSGraphics_gRenderer, 7, BindingOf(apMaterial->GetTexture(0x70)));
        TextureStage& environment = GetTextureStage();
        environment.SetAddressMode(7, 3);
        environment.SetFilterMode(7, 3);
        BSGraphics_Renderer_SetTexture_Interface3DRenderer(&BSGraphics_gRenderer, 1, BindingOf(apMaterial->GetTexture(0x78)));
        TextureStage& mask = GetTextureStage();
        mask.SetAddressMode(1, 3);
        mask.SetFilterMode(1, 3);
        pixel->SetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x15), pixelFallback, apMaterial->GetEnvironmentScale());
    }
    if (GetFlags() & 0x100000) {
        BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 6, BSShaderManager_St_uiPipboyScreenTarget, 0);
        TextureStage& stage = GetTextureStage();
        stage.SetAddressMode(6, 0);
        stage.SetFilterMode(6, 3);
    }

    BSGraphics_CheckCurrentThread();
    if (vertex->buffer)
        BSGraphics_pContext->Unmap(vertex->buffer);
    if (pixel->buffer)
        BSGraphics_pContext->Unmap(pixel->buffer);
    BSGraphics_CheckCurrentThread();
    TextureStage& stage = GetTextureStage();
    const uint32_t constantBufferSlot = 1;
    if (vertex->buffer != stage.GetVertexConstantBuffer(constantBufferSlot)) {
        BSGraphics_pContext->BindVertexConstantBuffer(constantBufferSlot, &vertex->buffer);
        stage.GetVertexConstantBuffer(constantBufferSlot) = vertex->buffer;
    }
    if (pixel->buffer != stage.GetPixelConstantBuffer(constantBufferSlot)) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &pixel->buffer);
        stage.GetPixelConstantBuffer(constantBufferSlot) = pixel->buffer;
    }
}
}   // namespace ns_BSEffectShader_SetupMaterial

// @f4 0x142886600  bsshader/shaders/BSEffectShader.cpp:499
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSEffectShader_SetupGeometry {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
enum D3D11_MAP { D3D11_MAP_WRITE_DISCARD = 4 };
struct ID3D11Resource {};
struct ID3D11Buffer : ID3D11Resource {};
struct ID3D11VertexShader;
class ID3D11DeviceContext
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers(unsigned int StartSlot, unsigned int NumBuffers, ID3D11Buffer* const* ppConstantBuffers);
    virtual void PSSetShaderResources();
    virtual void PSSetShader();
    virtual void PSSetSamplers();
    virtual void VSSetShader();
    virtual void DrawIndexed();
    virtual void Draw();
    virtual long Map(ID3D11Resource* pResource, unsigned int Subresource, D3D11_MAP MapType, unsigned int MapFlags, D3D11_MAPPED_SUBRESOURCE* pMappedResource);
    virtual void Unmap(ID3D11Resource* pResource, unsigned int Subresource);
    virtual void PSSetConstantBuffers(unsigned int StartSlot, unsigned int NumBuffers, ID3D11Buffer* const* ppConstantBuffers);
};

// BSEffectShader::SetupGeometry fills the effect shader's per-geometry vertex and pixel constants for one
// render pass (object matrices, scene lights, skinning bones, colour, UV animation, merged-instance data),
// sets the depth, stencil and blend states the property asks for, and binds the two constant groups.

class BSRenderPass;
class BSShaderProperty;
class NiAlphaProperty;
class BSMergeInstancedTriShape;

namespace BSGraphics
{
    class VertexBuffer;
    class IndexBuffer;
    class ByteBuffer;
    class StructuredBuffer;

    enum ConstantGroupLevel
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
        CONSTANT_GROUP_LEVEL_MATERIAL = 1,
        CONSTANT_GROUP_LEVEL_GEOMETRY = 2
    };

    enum StateUpdateFlags
    {
        UPDATE_DEPTH = 4,
        UPDATE_STENCIL_AND_RASTER = 8,
        UPDATE_ALPHA_BLEND = 0x10
    };

    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        bool bDataIsCPUWorkBuffer;
    };

    class VertexShader
    {
    public:
        uint32_t uiId;
        ID3D11VertexShader* pShader;
        uint32_t uiByteCodeSize;
        ConstantGroup kPerTechnique;
        ConstantGroup kPerMaterial;
        ConstantGroup kPerGeometry;
        uint64_t uiVertexDesc;
        uint8_t ucConstantTable[32];
    };

    class PixelShader
    {
    public:
        uint32_t uiId;
        ID3D11PixelShader* pShader;
        ConstantGroup kPerTechnique;
        ConstantGroup kPerMaterial;
        ConstantGroup kPerGeometry;
        uint8_t ucConstantTable[64];
    };

    static_assert(offsetof(VertexShader, ucConstantTable) == 0x68, "Vertex constant table");
    static_assert(offsetof(PixelShader, ucConstantTable) == 0x58, "Pixel constant table");

    class RendererShadowState
    {
    public:
        uint32_t uiStateUpdateFlags;
        unsigned char ucBindings[0xa4];
        uint32_t eDepthStencilDepthMode;
        unsigned char ucDepthData[0xc];
        uint32_t eDepthStencilStencilMode;
        uint32_t uiStencilRef;
        uint32_t eRasterStateCullMode;
        unsigned char ucRasterData[4];
        uint32_t eAlphaBlendMode;
        unsigned char ucResources[0x564];
        ID3D11Buffer* pVSConstantBuffer;
        unsigned char ucVSData[0x10];
        ID3D11Buffer* pPSConstantBuffer;
        unsigned char ucPSData[0x60];
        NiPoint3A kPosAdjust;
        unsigned char ucCameraData[0xe0];
        DirectX::XMMATRIX kViewProjMat;
    };

    static_assert(offsetof(RendererShadowState, pVSConstantBuffer) == 0x630, "Vertex constant binding");
    static_assert(offsetof(RendererShadowState, pPSConstantBuffer) == 0x648, "Pixel constant binding");
    static_assert(offsetof(RendererShadowState, kPosAdjust) == 0x6b0, "Camera position adjustment");
    static_assert(offsetof(RendererShadowState, kViewProjMat) == 0x7a0, "View projection matrix");

    class Context
    {
    public:
        ConstantGroup& GetConstantBuffer(VertexShader* apShader, ConstantGroupLevel aeLevel);
        ConstantGroup& GetConstantBuffer(PixelShader* apShader, ConstantGroupLevel aeLevel);

        ID3D11DeviceContext* pDeviceContext;
        ID3D11Buffer* pConstantBuffers[873];
        ConstantGroup kBonesConstantGroup;
        unsigned char ucContextData[8];
        RendererShadowState kShadowState;
    };

    static_assert(offsetof(Context, kBonesConstantGroup) == 0x1b50, "Bone constants");
    static_assert(offsetof(Context, kShadowState) == 0x1b70, "Shadow state");

}

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;

namespace BSGraphics
{
    // The current shadow state: the thread's own context when it has one, else the main one.
    inline RendererShadowState* ShadowState()
    {
        Context* context = BSGraphics_pCurContext;
        return context ? &context->kShadowState : &BSGraphics_pDefaultContext->kShadowState;
    }
    // Q14: bind the active shadow state via a __restrict pointer reference so kPosAdjust does not alias local kobjmat stores.
    inline void GetShadowState(const RendererShadowState* __restrict& arpState)
    {
        Context* context = BSGraphics_pCurContext;
        arpState = context ? &context->kShadowState : &BSGraphics_pDefaultContext->kShadowState;
    }

    class Renderer
    {
    public:
        const NiPoint3A& QPosAdjust() const { return ShadowState()->kPosAdjust; }
        void VSSetBufferSR(unsigned int auiSlot, ByteBuffer* apBuffer);
        void VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
    };

    extern Renderer gRenderer;

    void CheckCurrentThread();
}

class BSUtilities
{
public:
    static void GetInverseWorldMatrix(const NiTransform& arTransform, bool abUseSkin, DirectX::XMMATRIX& arMatrix)
    {
        using namespace DirectX;
        if (!abUseSkin) {
            XMVECTOR translate = _mm_load_ps(&arTransform.m_Translate.x);
            XMMATRIX rotation(_mm_load_ps(arTransform.m_Rotate.m_pEntry[0].m_pt), _mm_load_ps(arTransform.m_Rotate.m_pEntry[1].m_pt),
                _mm_load_ps(arTransform.m_Rotate.m_pEntry[2].m_pt), g_XMIdentityR3);
            rotation = XMMatrixTranspose(rotation);
            XMVECTOR invScale = XMVectorDivide(g_XMOne, XMVectorSplatW(translate));
            XMVECTOR position = XMVectorMultiply(XMVector3TransformNormal(XMVectorNegate(translate), rotation), invScale);
            arMatrix.r[0] = XMVectorMultiply(rotation.r[0], invScale);
            arMatrix.r[1] = XMVectorMultiply(rotation.r[1], invScale);
            arMatrix.r[2] = XMVectorMultiply(rotation.r[2], invScale);
            arMatrix.r[3] = XMVectorSelect(g_XMIdentityR3, position, g_XMMask3);
        } else {
            XMVECTOR determinant;
            arMatrix = XMMatrixInverse(&determinant, XMMatrixTranslationFromVector(BSGraphics::gRenderer.QPosAdjust()));
        }
    }
};

namespace BSEffectShaderVertexConstants
{
    unsigned int GetPerGeometryRegisterCount(unsigned int auiConstant);
}

class NiExtraData
{
public:
    unsigned char ucObjectData[0x20];
    float* pfValues;
};

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    NiExtraData* GetExtraData(const BSFixedString& arName) const;
};

class NiAlphaProperty
{
public:
    unsigned char ucObjectData[0x28];
    uint16_t m_uFlags;
    uint8_t m_ucAlphaTestRef;

    bool GetAlphaTesting() const { return static_cast<unsigned short>(m_uFlags >> 9) & 1; }
};

class NiLight
{
public:
    unsigned char ucObjectData[0x70];
    NiTransform m_kWorld;
    unsigned char ucLightData[0x7c];
    DirectX::XMFLOAT3 kDiffuse;
    float fRadius;
    unsigned char ucAttenuation[8];
    float fDimmer;
    unsigned char ucAmbientData[0x34];
    DirectX::XMFLOAT3 kAmbient;
};

static_assert(offsetof(NiLight, kDiffuse) == 0x12c, "Light diffuse colour");
static_assert(offsetof(NiLight, fDimmer) == 0x144, "Light dimmer");
static_assert(offsetof(NiLight, kAmbient) == 0x17c, "Light ambient colour");

class BSLight
{
public:
    unsigned char ucObjectData[0x10];
    float fLuminance;
    unsigned char ucVisibilityData[0x8c];
    float fSpotScale;
    float fSpotBias;
    unsigned char ucGeometryData[0x10];
    NiLight* pLight;
    unsigned char ucSceneData[0xc0];
    int32_t eType;
};

static_assert(offsetof(BSLight, fSpotScale) == 0xa0, "Spot scale");
static_assert(offsetof(BSLight, pLight) == 0xb8, "Scene light");
static_assert(offsetof(BSLight, eType) == 0x180, "Light type");

class BSGeometryBoneData
{
public:
    unsigned char ucObjectData[0x68];
    void* pBoneMatrices;
    uint64_t uiDataSize;
    uint32_t uiBoneCount;
};

class BSGeometry : public NiObjectNET
{
public:
    virtual void Vfn01(); virtual void Vfn02(); virtual void Vfn03(); virtual void Vfn04(); virtual void Vfn05();
    virtual void Vfn06(); virtual void Vfn07(); virtual void Vfn08(); virtual void Vfn09(); virtual void Vfn10();
    virtual void Vfn11(); virtual void Vfn12(); virtual void Vfn13(); virtual void Vfn14(); virtual void Vfn15();
    virtual void Vfn16(); virtual void Vfn17(); virtual void Vfn18(); virtual void Vfn19(); virtual void Vfn20();
    virtual void Vfn21(); virtual void Vfn22(); virtual void Vfn23(); virtual void Vfn24(); virtual void Vfn25();
    virtual void Vfn26(); virtual void Vfn27(); virtual void Vfn28(); virtual void Vfn29(); virtual void Vfn30();
    virtual void Vfn31(); virtual void Vfn32(); virtual void Vfn33(); virtual void Vfn34(); virtual void Vfn35();
    virtual void Vfn36(); virtual void Vfn37(); virtual void Vfn38(); virtual void Vfn39(); virtual void Vfn40();
    virtual void Vfn41(); virtual void Vfn42(); virtual void Vfn43(); virtual void Vfn44(); virtual void Vfn45();
    virtual void Vfn46(); virtual void Vfn47(); virtual void Vfn48(); virtual void Vfn49(); virtual void Vfn50();
    virtual void Vfn51(); virtual void Vfn52(); virtual void Vfn53(); virtual void Vfn54(); virtual void Vfn55();
    virtual void Vfn56(); virtual void Vfn57(); virtual void Vfn58(); virtual void Vfn59(); virtual void Vfn60();
    virtual void Vfn61(); virtual void Vfn62();
    virtual BSMergeInstancedTriShape* IsMergeInstancedTriShape();

    struct WorldAndBound
    {
        NiTransform kWorld;
        unsigned char ucData[0x70];
        NiPoint3 kWorldBoundCenter;
    };

    unsigned char ucObjectData[0x68];
    NiTransform m_kWorld;
    unsigned char ucAVObjectData[0x70];
    NiPoint3 m_kWorldBoundCenter;
    float m_fWorldBoundRadius;
    NiAlphaProperty* pAlphaProperty;
    BSShaderProperty* pShaderProperty;
    void* pSkinInstance;
    unsigned char ucRendererData[0x18];
    BSGeometryBoneData* pBoneData;
    unsigned char ucVertexData[0x14];
    float afPreviousWorld[16];
};

class BSMergeInstancedTriShape
{
public:
    class Buffers
    {
    public:
        uint64_t uiBufferData;
        BSGraphics::VertexBuffer* pVertexBuffer;
        BSGraphics::IndexBuffer* pIndexBuffer;
    };

    unsigned int GetStartIndex(unsigned int auiLODMode) const;

    unsigned char ucGeometryData[0x148];
    Buffers* pBuffers;
    unsigned char ucInstanceData[0x20];
    BSGraphics::StructuredBuffer* pShapeDataBuffer;
    BSGraphics::ByteBuffer* pLookupTableBuffer;
    uint32_t auiVertexShaderConstants[8];
};

static_assert(offsetof(BSMergeInstancedTriShape, auiVertexShaderConstants) == 0x180, "Merged shape constants");

class BSEffectUVData
{
public:
    unsigned char ucParticleData[0xed0];
    DirectX::XMMATRIX kTexMatrix;
    float fFalloffStartX;
    float fFalloffStartY;
    float fFalloffStartZ;
    unsigned char ucFalloffData[0xc];
    float fFalloffStopX;
    float fFalloffStopY;
    float fFalloffStopZ;
    float fScaleX;
    float fScaleY;
    float fScaleZ;
    unsigned char ucScaleData[0x18];
    float fFalloffW;
    uint32_t uiFrameData;
    float fFrame;
    float fFrameScale;
    NiPoint3 akOffsets[16];
};

static_assert(offsetof(BSEffectUVData, fFalloffStopX) == 0xf28, "Falloff stop");
static_assert(offsetof(BSEffectUVData, fFalloffW) == 0xf58, "Falloff width");
static_assert(offsetof(BSEffectUVData, akOffsets) == 0xf68, "Particle offsets");

class BSFadeNode
{
public:
    unsigned char ucNodeData[0x13c];
    float fCurrentFade;
};

class BSShaderProperty
{
public:
    unsigned char ucObjectData[0x28];
    float fAlpha;
    uint32_t uiAlphaData;
    uint64_t ulFlags;
    unsigned char ucPassData[0x10];
    BSFadeNode* pFadeNode;
    unsigned char ucMaterialData[0x20];
    BSEffectUVData* pUVData;
    NiPoint3* pPropertyColor;
};

static_assert(offsetof(BSShaderProperty, pFadeNode) == 0x48, "Fade node");
static_assert(offsetof(BSShaderProperty, pUVData) == 0x70, "UV data");

class BSInstanceGroupPass;
class BSRenderPass
{
public:
    NiAlphaProperty* GetAlphaProperty() const;

    char* pCommandBuffer;
    class BSShader* pShader;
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

class BSShader
{
public:
    virtual ~BSShader();
    virtual void SetupGeometry(BSRenderPass* apCurrentPass);
    void SetupGeometryAlphaBlending(const NiAlphaProperty* apAlphaProperty, BSShaderProperty* apShaderProperty);

    unsigned char ucShaderData[0x110];
};

class BSEffectShader : public BSShader
{
public:
    virtual void SetupGeometry(BSRenderPass* apCurrentPass);
    void SetupGeometryMembrane(BSShaderProperty* apProp, DirectX::XMMATRIX& aWorld, DirectX::XMMATRIX& aInvworld,
        NiAlphaProperty* apAlpha, BSGraphics::ConstantGroup* apVertexGroup, BSGraphics::ConstantGroup* apPixelGroup);

    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;
};

class BSShaderAccumulator
{
public:
    unsigned char ucAccumulatorData[0x570];
    NiPoint3A kEyePosition;
};

class BSShaderManagerState
{
public:
    unsigned char ucStateData[0x98];
    float fLightBrightness;
};

BSShaderAccumulator* BSShaderManager_GetCurrentAccumulator();
void* BSGraphics_Renderer_VSSetBufferSR_VertexBuffer(BSGraphics::Renderer* apRenderer, unsigned int auiSlot, BSGraphics::VertexBuffer* apBuffer);
void BSGraphics_Renderer_VSSetBufferSR_IndexBuffer(BSGraphics::Renderer* apRenderer, unsigned int auiSlot, BSGraphics::IndexBuffer* apBuffer);

extern BSGraphics::VertexShader* BSShader_pCurrentVertexShader;
extern BSGraphics::PixelShader* BSShader_pCurrentPixelShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[16];
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[16];
extern BSShaderManagerState* ImageSpaceManager_pInstance;
extern NiPoint3 BSShaderManager_St_ForwardLightOffset_x;
extern BSFixedString BSEyeCenterExtraData_Key;

namespace
{
using namespace BSGraphics;

const unsigned int uiMaxPointLights = 4;

// Maps a shader's constant group for writing.
template <class Shader>
__forceinline ConstantGroup& MapConstantGroup(Shader* apShader, ConstantGroupLevel aeLevel)
{
    CheckCurrentThread();
    ConstantGroup& group = BSGraphics_pCurContext->GetConstantBuffer(apShader, aeLevel);
    if (group.pBuffer) {
        D3D11_MAPPED_SUBRESOURCE mapped;
        BSGraphics_pContext->Map(group.pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
        group.pData = mapped.pData;
    }
    return group;
}

// A shader constant in the mapped group, or the scratch block when the shader does not use it.
inline float* VSConstant(ConstantGroup& arGroup, unsigned int auiConstant)
{
    unsigned char offset = BSShader_pCurrentVertexShader->ucConstantTable[auiConstant];
    return offset != 0xff ? static_cast<float*>(arGroup.pData) + offset : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
}

inline float* PSConstant(ConstantGroup& arGroup, unsigned int auiConstant)
{
    unsigned char offset = BSShader_pCurrentPixelShader->ucConstantTable[auiConstant];
    return offset != 0xff ? static_cast<float*>(arGroup.pData) + offset : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
}

// Points at a pixel shader constant in the mapped group, or at the scratch block when the shader does not use it.
inline void GetPSConstant(float* __restrict& arpConstant, ConstantGroup& arGroup, unsigned int auiConstant)
{
    unsigned char offset = BSShader_pCurrentPixelShader->ucConstantTable[auiConstant];
    if (offset != 0xff)
        arpConstant = static_cast<float*>(arGroup.pData) + offset;
    else
        arpConstant = BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
}

// A point with its w set to one.
inline DirectX::XMVECTOR SetWToOne(DirectX::FXMVECTOR aV)
{
    DirectX::XMVECTOR result = _mm_shuffle_ps(aV, aV, _MM_SHUFFLE(0, 2, 1, 3));
    result = _mm_move_ss(result, DirectX::g_XMOne);
    return _mm_shuffle_ps(result, result, _MM_SHUFFLE(0, 2, 1, 3));
}

class __declspec(align(16)) AlignedPoint : public NiPoint3A
{
public:
    AlignedPoint(const NiPoint3& arPoint) : NiPoint3A(arPoint) {}
};

// The object-to-world matrix with its translation relative to the camera.
inline DirectX::XMMATRIX ObjectMatrix(const NiTransform& arWorld, DirectX::FXMVECTOR aTranslate, const NiPoint3A& arPosAdjust)
{
    DirectX::XMVECTOR scale = _mm_shuffle_ps(aTranslate, aTranslate, _MM_SHUFFLE(3, 3, 3, 3));
    return DirectX::XMMATRIX(
        _mm_mul_ps(scale, _mm_load_ps(arWorld.m_Rotate.m_pEntry[0].m_pt)),
        _mm_mul_ps(scale, _mm_load_ps(arWorld.m_Rotate.m_pEntry[1].m_pt)),
        _mm_mul_ps(scale, _mm_load_ps(arWorld.m_Rotate.m_pEntry[2].m_pt)),
        SetWToOne(_mm_sub_ps(aTranslate, arPosAdjust)));
}

// The same matrix with its origin moved to the centre of the object's bound.
inline DirectX::XMMATRIX CenteredObjectMatrix(const NiTransform& arWorld, DirectX::FXMVECTOR aTranslate, const NiPoint3A& arPosAdjust, const NiPoint3& arCenter)
{
    DirectX::XMVECTOR scale = _mm_shuffle_ps(aTranslate, aTranslate, _MM_SHUFFLE(3, 3, 3, 3));
    DirectX::XMVECTOR position = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_set_ps1(arCenter.x), _mm_load_ps(arWorld.m_Rotate.m_pEntry[0].m_pt)),
        _mm_mul_ps(_mm_set_ps1(arCenter.y), _mm_load_ps(arWorld.m_Rotate.m_pEntry[1].m_pt))),
        _mm_mul_ps(_mm_set_ps1(arCenter.z), _mm_load_ps(arWorld.m_Rotate.m_pEntry[2].m_pt)));
    position = _mm_add_ps(_mm_mul_ps(position, scale), aTranslate);
    return DirectX::XMMATRIX(
        _mm_mul_ps(scale, _mm_load_ps(arWorld.m_Rotate.m_pEntry[0].m_pt)),
        _mm_mul_ps(scale, _mm_load_ps(arWorld.m_Rotate.m_pEntry[1].m_pt)),
        _mm_mul_ps(_mm_load_ps(arWorld.m_Rotate.m_pEntry[2].m_pt), scale),
        SetWToOne(_mm_sub_ps(position, arPosAdjust)));
}

// Copies one register (four values) of a block of merged-shape constants.
inline void CopyRegisterConstants(uint32_t* apDest, const uint32_t* apSource, unsigned int auiFirst, unsigned int auiLast)
{
    for (unsigned int i = auiFirst; i < auiLast; ++i) {
        if (i >= auiFirst + 4)
            break;
        apDest[i - auiFirst] = apSource[i];
    }
}

inline DirectX::XMVECTOR TransformPoint(DirectX::FXMVECTOR aPoint, DirectX::FXMVECTOR aRow0, DirectX::FXMVECTOR aRow1, DirectX::FXMVECTOR aRow2, const DirectX::XMVECTOR& aRow3)
{
    using namespace DirectX;
    XMVECTOR result = XMVectorMultiplyAdd(XMVectorSplatZ(aPoint), aRow2, aRow3);
    result = XMVectorMultiplyAdd(XMVectorSplatY(aPoint), aRow1, result);
    result = XMVectorMultiplyAdd(XMVectorSplatX(aPoint), aRow0, result);
    return XMVectorDivide(result, XMVectorSplatW(result));
}

inline DirectX::XMVECTOR TransformDirection(DirectX::FXMVECTOR aDirection, DirectX::FXMVECTOR aRow0, DirectX::FXMVECTOR aRow1, DirectX::FXMVECTOR aRow2)
{
    using namespace DirectX;
    XMVECTOR result = XMVectorMultiply(XMVectorSplatX(aDirection), aRow0);
    result = XMVectorAdd(result, XMVectorMultiply(XMVectorSplatY(aDirection), aRow1));
    return XMVectorAdd(result, XMVectorMultiply(XMVectorSplatZ(aDirection), aRow2));
}

inline DirectX::XMFLOAT3 LinearColor(const DirectX::XMFLOAT3& arColor)
{
    DirectX::XMFLOAT3 color;
    color.x = powf(arColor.x, 2.2f);
    color.y = powf(arColor.y, 2.2f);
    color.z = powf(arColor.z, 2.2f);
    return color;
}

inline DirectX::XMFLOAT3 ScaleColor(const DirectX::XMFLOAT3& arColor, float afScale)
{
    DirectX::XMFLOAT3 color;
    color.x = arColor.x * afScale;
    color.y = arColor.y * afScale;
    color.z = arColor.z * afScale;
    return color;
}

inline DirectX::XMFLOAT4 LinearColor(const DirectX::XMFLOAT4& arColor)
{
    DirectX::XMFLOAT4 color;
    color.x = powf(arColor.x, 2.2f);
    color.y = powf(arColor.y, 2.2f);
    color.z = powf(arColor.z, 2.2f);
    color.w = arColor.w;
    return color;
}
}

// src: PC_PDB_2019 0x142886600
void BSEffectShader::SetupGeometry(BSRenderPass* apCurrentPass)
{
    BSGeometry* pGeometry = apCurrentPass->pGeometry;
    BSShaderProperty* pProperty = apCurrentPass->pShaderProperty;
    ConstantGroup& vertexGroup = MapConstantGroup(BSShader_pCurrentVertexShader, CONSTANT_GROUP_LEVEL_GEOMETRY);
    ConstantGroup& pixelGroup = MapConstantGroup(BSShader_pCurrentPixelShader, CONSTANT_GROUP_LEVEL_GEOMETRY);

    DirectX::XMMATRIX d3dInvWorld;
    BSUtilities::GetInverseWorldMatrix(pGeometry->m_kWorld, false, d3dInvWorld);

    DirectX::XMMATRIX kobjmat;
    DirectX::XMMATRIX objectMatrix;
    if (!(uiCurrentTechniqueID & 2)) {
        DirectX::XMMATRIX& worldViewProj = *reinterpret_cast<DirectX::XMMATRIX*>(VSConstant(vertexGroup, 0));
        // Q14: read m_kWorldBoundCenter via the m_kWorld sublayout so pGeometry colors to r14 and zero colors to edi.
        const NiTransform& kWorld = pGeometry->m_kWorld;
        if (uiCurrentTechniqueID & 0x80) {
            DirectX::XMVECTOR translate = _mm_load_ps(&kWorld.m_Translate.x);
            const RendererShadowState* __restrict shadowState;
            GetShadowState(shadowState);
            objectMatrix = CenteredObjectMatrix(kWorld, translate, shadowState->kPosAdjust, reinterpret_cast<const BSGeometry::WorldAndBound*>(&kWorld)->kWorldBoundCenter);
            kobjmat = objectMatrix;
        } else {
            DirectX::XMVECTOR translate = _mm_load_ps(&kWorld.m_Translate.x);
            const RendererShadowState* __restrict shadowState;
            GetShadowState(shadowState);
            objectMatrix = ObjectMatrix(kWorld, translate, shadowState->kPosAdjust);
            kobjmat = objectMatrix;
        }
        worldViewProj = DirectX::XMMatrixMultiplyTranspose(kobjmat, ShadowState()->kViewProjMat);
    } else {
        objectMatrix = DirectX::XMMatrixIdentity();
        kobjmat = objectMatrix;
    }

    NiAlphaProperty* pAlpha = pGeometry->pAlphaProperty;
    float* alphaTest = PSConstant(pixelGroup, 1);
    alphaTest[1] = 1.0f;

    if (uiCurrentTechniqueID & 0x200) {
        SetupGeometryMembrane(pProperty, kobjmat, d3dInvWorld, pAlpha, &vertexGroup, &pixelGroup);
    } else {
        if ((uiCurrentTechniqueID & 0x200010) && !(uiCurrentTechniqueID & 2)) {
            DirectX::XMMATRIX* world = reinterpret_cast<DirectX::XMMATRIX*>(VSConstant(vertexGroup, 1));
            *world = DirectX::XMMatrixTranspose(objectMatrix);
        }

        if (uiCurrentTechniqueID & 0x400) {
            NiLight* pNiLight = apCurrentPass->ppSceneLights[0]->pLight;
            float* __restrict dirLightColor;
            GetPSConstant(dirLightColor, pixelGroup, 16);
            DirectX::XMFLOAT3 dirColor = LinearColor(pNiLight->kAmbient);
            float brightness = pNiLight->fDimmer * ImageSpaceManager_pInstance->fLightBrightness;
            dirColor = ScaleColor(dirColor, brightness);
            dirLightColor[0] = dirColor.x;
            dirLightColor[1] = dirColor.y;
            dirLightColor[2] = dirColor.z;

            float* __restrict colorR;
            GetPSConstant(colorR, pixelGroup, 13);
            float* __restrict colorG;
            GetPSConstant(colorG, pixelGroup, 14);
            float* __restrict colorB;
            GetPSConstant(colorB, pixelGroup, 15);
            float* __restrict positionX;
            GetPSConstant(positionX, pixelGroup, 4);
            float* __restrict positionY;
            GetPSConstant(positionY, pixelGroup, 5);
            float* __restrict positionZ;
            GetPSConstant(positionZ, pixelGroup, 6);
            float* __restrict invRadius;
            GetPSConstant(invRadius, pixelGroup, 12);
            float* __restrict directionX;
            GetPSConstant(directionX, pixelGroup, 7);
            float* __restrict directionY;
            GetPSConstant(directionY, pixelGroup, 8);
            float* __restrict directionZ;
            GetPSConstant(directionZ, pixelGroup, 9);
            float* __restrict spotScale;
            GetPSConstant(spotScale, pixelGroup, 10);
            float* __restrict spotBias;
            GetPSConstant(spotBias, pixelGroup, 11);

            unsigned int numLights = apCurrentPass->ucNumLights > uiMaxPointLights + 1 ? uiMaxPointLights + 1 : apCurrentPass->ucNumLights;
            unsigned int i = 0;
            unsigned int numPointLights = numLights - 1;
            if (numPointLights > 0) {
                const DirectX::XMVECTOR invRow2 = d3dInvWorld.r[2];
                const DirectX::XMVECTOR invRow1 = d3dInvWorld.r[1];
                const DirectX::XMVECTOR invRow0 = d3dInvWorld.r[0];
                for (; numPointLights > i; ++i) {
                    BSLight* pLight = apCurrentPass->ppSceneLights[i + 1];
                    pNiLight = pLight->pLight;
                    DirectX::XMFLOAT3 color = LinearColor(pNiLight->kDiffuse);
                    float luminance = pLight->fLuminance * pNiLight->fDimmer;
                    color = ScaleColor(color, luminance);
                    colorR[i] = color.x;
                    colorG[i] = color.y;
                    colorB[i] = color.z;

                    __declspec(align(16)) NiPoint3A pos(pNiLight->m_kWorld.m_Translate - BSShaderManager_St_ForwardLightOffset_x);
                    // Q14: keep full-width technique load and pGeometry live range across the centered light branch.
                    const unsigned int& techRef = uiCurrentTechniqueID;
                    if (techRef & 0x80) {
                        pos = TransformPoint(pos, invRow0, invRow1, invRow2, d3dInvWorld.r[3]);
                        pos = pos - AlignedPoint((pGeometry ? pGeometry : apCurrentPass->pGeometry)->m_kWorldBoundCenter);
                        const float& scaleRef = pGeometry->m_kWorld.m_fScale;
                        invRadius[i] = pNiLight->fRadius / (pGeometry ? scaleRef : scaleRef);
                    } else if (techRef & 2) {
                        pos = pos - gRenderer.QPosAdjust();
                        invRadius[i] = pNiLight->fRadius;
                    } else {
                        pos = TransformPoint(pos, invRow0, invRow1, invRow2, d3dInvWorld.r[3]);
                        invRadius[i] = pNiLight->fRadius / pGeometry->m_kWorld.m_fScale;
                    }
                    positionX[i] = pos.x;
                    positionY[i] = pos.y;
                    positionZ[i] = pos.z;
                    invRadius[i] = 1.0f / invRadius[i];

                    if (pLight->eType == 6) {
                        DirectX::XMVECTOR direction = TransformDirection(
                            _mm_load_ps(pNiLight->m_kWorld.m_Rotate.m_pEntry[0].m_pt), invRow0, invRow1, invRow2);
                        directionX[i] = DirectX::XMVectorGetX(direction);
                        directionY[i] = DirectX::XMVectorGetY(direction);
                        directionZ[i] = DirectX::XMVectorGetZ(direction);
                        spotScale[i] = pLight->fSpotScale + 0.001f;
                        spotBias[i] = pLight->fSpotBias;
                    } else {
                        directionX[i] = 0.0f;
                        directionY[i] = 0.0f;
                        directionZ[i] = 0.0f;
                        spotScale[i] = 0.0f;
                        spotBias[i] = 0.0f;
                    }
                }
            }
            for (unsigned int j = i; j < uiMaxPointLights; ++j) {
                colorR[j] = 0.0f;
                colorG[j] = 0.0f;
                colorB[j] = 0.0f;
                positionX[j] = 0.0f;
                positionY[j] = 0.0f;
                positionZ[j] = 0.0f;
                invRadius[j] = 0.0f;
                directionX[j] = 0.0f;
                directionY[j] = 0.0f;
                directionZ[j] = 0.0f;
                spotScale[j] = 0.001f;
                spotBias[j] = 0.0f;
            }
        }

        if (uiCurrentTechniqueID & 8) {
            unsigned int boneCount = pGeometry->pBoneData->uiBoneCount;
            CheckCurrentThread();
            Context* context = BSGraphics_pCurContext;
            ConstantGroup& bones = context->kBonesConstantGroup;
            bones.pBuffer = context->pConstantBuffers[boneCount];
            D3D11_MAPPED_SUBRESOURCE mapped;
            BSGraphics_pContext->Map(bones.pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
            memcpy_s(mapped.pData, boneCount * sizeof(DirectX::XMVECTOR), pGeometry->pBoneData->pBoneMatrices, boneCount * sizeof(DirectX::XMVECTOR));
            CheckCurrentThread();
            if (bones.pBuffer)
                BSGraphics_pContext->Unmap(bones.pBuffer, 0);
            CheckCurrentThread();
            BSGraphics_pContext->VSSetConstantBuffers(11, 1, &bones.pBuffer);
        }

        if (uiCurrentTechniqueID & 0x80000) {
            if (uiCurrentTechniqueID & 2) {
                BSUtilities::GetInverseWorldMatrix(pGeometry->m_kWorld, pGeometry->pSkinInstance != 0, d3dInvWorld);
                const NiTransform& kWorld = pGeometry->m_kWorld;
                DirectX::XMVECTOR translate = _mm_load_ps(&kWorld.m_Translate.x);
                objectMatrix = ObjectMatrix(kWorld, translate, ShadowState()->kPosAdjust);
            }
            unsigned char eyeOffset = BSShader_pCurrentVertexShader->ucConstantTable[4];
            if (eyeOffset != 0xff) {
                DirectX::XMVECTOR* eye = reinterpret_cast<DirectX::XMVECTOR*>(static_cast<float*>(vertexGroup.pData) + eyeOffset);
                *eye = DirectX::XMVector3TransformCoord(BSShaderManager_GetCurrentAccumulator()->kEyePosition, d3dInvWorld);
            }
            DirectX::XMMATRIX* world = reinterpret_cast<DirectX::XMMATRIX*>(VSConstant(vertexGroup, 1));
            *world = DirectX::XMMatrixTranspose(objectMatrix);
        }

        float* propertyColor = PSConstant(pixelGroup, 0);
        float red;
        float green;
        float blue;
        if (pProperty->pPropertyColor) {
            red = pProperty->pPropertyColor->x;
            green = pProperty->pPropertyColor->y;
            blue = pProperty->pPropertyColor->z;
        } else {
            red = 1.0f;
            green = 1.0f;
            blue = 1.0f;
        }
        const DirectX::XMFLOAT4 baseColor(red, green, blue, pProperty->fAlpha);
        const DirectX::XMFLOAT4 linearColor = LinearColor(baseColor);
        DirectX::XMFLOAT4 propColor = linearColor;
        if ((apCurrentPass->ucLODMode & 0x80) > 0)
            propColor.w *= pProperty->pFadeNode->fCurrentFade;
        memcpy(propertyColor, &propColor, sizeof(propColor));

        if (uiCurrentTechniqueID & 0x800) {
            DirectX::XMMATRIX* previousWorld = reinterpret_cast<DirectX::XMMATRIX*>(VSConstant(vertexGroup, 11));
            *previousWorld = DirectX::XMMatrixTranspose(DirectX::XMMATRIX(_mm_loadu_ps(&pGeometry->afPreviousWorld[0]), _mm_loadu_ps(&pGeometry->afPreviousWorld[4]), _mm_loadu_ps(&pGeometry->afPreviousWorld[8]), _mm_loadu_ps(&pGeometry->afPreviousWorld[12])));
        }

        if (uiCurrentTechniqueID & 0x3000000) {
            BSEffectUVData* pUVData = pProperty->pUVData;
            if (uiCurrentTechniqueID & 0x1000000) {
                float* scale = VSConstant(vertexGroup, 16);
                scale[0] = pUVData->fScaleX;
                scale[1] = pUVData->fScaleY;
                scale[2] = pUVData->fScaleZ;
                *reinterpret_cast<DirectX::XMMATRIX*>(VSConstant(vertexGroup, 21)) = pUVData->kTexMatrix;
            }
            float* falloffStop = VSConstant(vertexGroup, 13);
            float* falloffStart = VSConstant(vertexGroup, 14);
            falloffStop[0] = pUVData->fFalloffStopX - pUVData->fFalloffStartX + pUVData->akOffsets[apCurrentPass->ucExtraParam].x;
            falloffStop[1] = pUVData->fFalloffStopY - pUVData->fFalloffStartY + pUVData->akOffsets[apCurrentPass->ucExtraParam].y;
            falloffStop[2] = pUVData->fFalloffStopZ - pUVData->fFalloffStartZ + pUVData->akOffsets[apCurrentPass->ucExtraParam].z;
            falloffStop[3] = pUVData->fFalloffW;
            falloffStart[0] = pUVData->fFalloffStartX;
            falloffStart[1] = pUVData->fFalloffStartY;
            falloffStart[2] = pUVData->fFalloffStartZ;
            float frame = pUVData->fFrame - apCurrentPass->ucExtraParam;
            float lowClamped = frame < 0.0f ? 0.0f : frame;
            falloffStart[3] = lowClamped > 1.0f ? 1.0f : lowClamped;

            RendererShadowState* state = ShadowState();
            if (state->eAlphaBlendMode != ::BSGraphics::ALPHA_BLEND_MODE_SRCALPHA_ONE) {
                state->uiStateUpdateFlags |= UPDATE_ALPHA_BLEND;
                state->eAlphaBlendMode = ::BSGraphics::ALPHA_BLEND_MODE_SRCALPHA_ONE;
            }
            state = ShadowState();
            if (state->uiStencilRef != 0) {
                state->uiStateUpdateFlags |= UPDATE_STENCIL_AND_RASTER;
                state->uiStencilRef = 0;
            }
            VSConstant(vertexGroup, 15)[0] = pUVData->fFrameScale;
        }

        if (uiCurrentTechniqueID & 0x4000000) {
            NiExtraData* pExtra = pGeometry->GetExtraData(BSEyeCenterExtraData_Key);
            if (pExtra) {
                float* first = VSConstant(vertexGroup, 17);
                float* second = VSConstant(vertexGroup, 18);
                const float* values = pExtra->pfValues;
                first[0] = values[0];
                first[1] = values[1];
                first[2] = values[2];
                second[0] = values[3];
                second[1] = values[4];
                second[2] = values[5];
            }
        }

        BSMergeInstancedTriShape* pMerged = pGeometry->IsMergeInstancedTriShape();
        if (pMerged) {
            BSMergeInstancedTriShape::Buffers* pBuffers = pMerged->pBuffers;
            BSGraphics_Renderer_VSSetBufferSR_VertexBuffer(&gRenderer, 8, pBuffers->pVertexBuffer);
            BSGraphics_Renderer_VSSetBufferSR_IndexBuffer(&gRenderer, 9, pBuffers->pIndexBuffer);
            gRenderer.VSSetBufferSR(10, pMerged->pLookupTableBuffer);
            gRenderer.VSSetStructuredBufferSR(11, pMerged->pShapeDataBuffer);
            if (BSShader_pCurrentVertexShader->ucConstantTable[19] != 0xff) {
                BSEffectShaderVertexConstants::GetPerGeometryRegisterCount(19);
                uint32_t* shapeConstants = reinterpret_cast<uint32_t*>(VSConstant(vertexGroup, 19));
                // Q14: index merged-shape constants from destination pointer plus byte delta so base/index order matches.
                const uint32_t* pConstants = pMerged ? pMerged->auiVertexShaderConstants : reinterpret_cast<const uint32_t*>(BSGraphics_Renderer_GetShaderConstantPointer_tmp);
                unsigned int i = 0;
                size_t diff = reinterpret_cast<size_t>(pConstants) - reinterpret_cast<size_t>(shapeConstants);
                for (; i < 8; ++i) {
                    if (i >= 4)
                        break;
                    shapeConstants[i] = *reinterpret_cast<const uint32_t*>(reinterpret_cast<char*>(&shapeConstants[i]) + diff);
                }
            }
            if (BSShader_pCurrentVertexShader->ucConstantTable[20] != 0xff) {
                BSEffectShaderVertexConstants::GetPerGeometryRegisterCount(20);
                uint32_t* lodConstants = reinterpret_cast<uint32_t*>(VSConstant(vertexGroup, 20));
                CopyRegisterConstants(lodConstants, pMerged->auiVertexShaderConstants, 4, 8);
                lodConstants[2] = pMerged->GetStartIndex(apCurrentPass->ucLODMode);
            }
        }
    }

    if (pAlpha && pAlpha->GetAlphaTesting()) {
        float alphaRef = pAlpha->m_ucAlphaTestRef * (1.0f / 255.0f) + 0.00392152928f;
        if (pAlpha->m_ucAlphaTestRef == 4)
            alphaRef += 1.0f / 255.0f;
        alphaTest[0] = alphaRef;
    } else {
        alphaTest[0] = 0.0f;
    }

    if (!((pProperty->ulFlags & 0x100000000ull) > 0) && (pProperty->ulFlags & 0x80000000ull) > 0) {
        RendererShadowState* state = ShadowState();
        if (state->eDepthStencilDepthMode != ::BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST) {
            state->uiStateUpdateFlags |= UPDATE_DEPTH;
            state->eDepthStencilDepthMode = ::BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST;
        }
    }
    if (!((pProperty->ulFlags & 0x80000000ull) > 0)) {
        RendererShadowState* state = ShadowState();
        if (state->eDepthStencilDepthMode != ::BSGraphics::DEPTH_STENCIL_DEPTH_MODE_DISABLED) {
            state->uiStateUpdateFlags |= UPDATE_DEPTH;
            state->eDepthStencilDepthMode = ::BSGraphics::DEPTH_STENCIL_DEPTH_MODE_DISABLED;
        }
    }
    if ((pProperty->ulFlags & 0x1000000000000ull) > 0) {
        RendererShadowState* state = ShadowState();
        if (state->eDepthStencilStencilMode != ::BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE) {
            state->uiStateUpdateFlags |= UPDATE_STENCIL_AND_RASTER;
            state->eDepthStencilStencilMode = ::BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE;
        }
    }
    if (uiCurrentTechniqueID & 0x100000) {
        RendererShadowState* state = ShadowState();
        if (state->eDepthStencilDepthMode != ::BSGraphics::DEPTH_STENCIL_DEPTH_MODE_DISABLED) {
            state->uiStateUpdateFlags |= UPDATE_DEPTH;
            state->eDepthStencilDepthMode = ::BSGraphics::DEPTH_STENCIL_DEPTH_MODE_DISABLED;
        }
    }
    if ((pProperty->ulFlags & 0x200000000000ull) > 0) {
        RendererShadowState* state = ShadowState();
        if (state->eRasterStateCullMode != 4) {
            state->uiStateUpdateFlags |= UPDATE_STENCIL_AND_RASTER;
            state->eRasterStateCullMode = 4;
        }
        BSShaderProperty* pPassProperty = apCurrentPass->pShaderProperty;
        SetupGeometryAlphaBlending(apCurrentPass->GetAlphaProperty(), pPassProperty);
    }
    if (uiCurrentTechniqueID & 0x40000000) {
        RendererShadowState* state = ShadowState();
        if (state->eAlphaBlendMode != ::BSGraphics::ALPHA_BLEND_MODE_ONE_INVSRCALPHA) {
            state->uiStateUpdateFlags |= UPDATE_ALPHA_BLEND;
            state->eAlphaBlendMode = ::BSGraphics::ALPHA_BLEND_MODE_ONE_INVSRCALPHA;
        }
    }

    CheckCurrentThread();
    if (vertexGroup.pBuffer)
        BSGraphics_pContext->Unmap(vertexGroup.pBuffer, 0);
    if (pixelGroup.pBuffer)
        BSGraphics_pContext->Unmap(pixelGroup.pBuffer, 0);

    CheckCurrentThread();
    RendererShadowState* state = ShadowState();
    if (vertexGroup.pBuffer != state->pVSConstantBuffer) {
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &vertexGroup.pBuffer);
        state->pVSConstantBuffer = vertexGroup.pBuffer;
    }
    if (pixelGroup.pBuffer != state->pPSConstantBuffer) {
        BSGraphics_pContext->PSSetConstantBuffers(2, 1, &pixelGroup.pBuffer);
        state->pPSConstantBuffer = pixelGroup.pBuffer;
    }
}
}   // namespace ns_BSEffectShader_SetupGeometry
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
