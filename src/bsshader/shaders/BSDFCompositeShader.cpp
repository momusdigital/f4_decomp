// Functions of bsshader/shaders/BSDFCompositeShader in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiTransform.h"
#include "shared/BSShader.h"
#include "shared/RenderTargetManager.h"
#include "types/BSTriShape.h"
#include "enums/BSGraphics.h"

// @f4 0x142876370  bsshader/shaders/BSDFCompositeShader.cpp:125
namespace ns_BSDFCompositeShader_dtor {
uint64_t BSShader_dtor(uint64_t);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern unsigned char BSDFCompositeShader_vftable_NiRefObject[];
extern unsigned char BSDFCompositeShader_vftable_BSReloadShaderI[];
extern uint64_t BSDFCompositeShader_pInstance;

uint64_t BSDFCompositeShader_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSDFCompositeShader_vftable_NiRefObject);
    *reinterpret_cast<uint64_t*>(self + 0x10) = reinterpret_cast<uintptr_t>(BSDFCompositeShader_vftable_BSReloadShaderI);
    BSDFCompositeShader_pInstance = 0;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x120);
    if (value4 == 0) {
        return BSShader_dtor(self);
    }
    const uint32_t atomicValue5 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue5 != 0) {
        return BSShader_dtor(self);
    }
    reinterpret_cast<NiRefObject*>(value4)->DeleteThis();
    return BSShader_dtor(self);
}
}   // namespace ns_BSDFCompositeShader_dtor

// @f4 0x1428763d0  bsshader/shaders/BSDFCompositeShader.cpp:394
namespace ns_BSDFCompositeShader_RestoreTechnique {
struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned vertexSamplersDirty;
    unsigned char shaderBindings[0xc];
    bool useTexture;
    unsigned char renderBindings[0xa8 - 0x29];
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
    unsigned char pipelineBindings[0x3e0 - 0xd4];
    void* vertexViews[16];

    void clearVertexView(unsigned slot) {
        if (vertexViews[slot]) {
            vertexViewsDirty |= 1u << slot;
            vertexViews[slot] = 0;
        }
    }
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

struct BSDFCompositeShader {
    void RestoreTechnique(unsigned currentPass);
};
extern void BSShader_EndTechnique(BSDFCompositeShader*);

// src: RTTI BSDFCompositeShader, BSShader virtual slot 3
void BSDFCompositeShader::RestoreTechnique(unsigned) {
    {
        RenderPassState& state = CurrentPassState();
        if (state.blendMode != 0) {
            state.dirty |= 16;
            state.blendMode = 0;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.writeMode != 1) {
            state.dirty |= 16;
            state.writeMode = 1;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.depthMode != 3) {
            state.dirty |= 4;
            state.depthMode = 3;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.vertexViews[7]) {
            state.vertexViewsDirty |= 1u << 7;
            state.dirty |= 1;
            state.vertexViews[7] = 0;
            state.useTexture = false;
        }
    }
    CurrentPassState().clearVertexView(0);
    CurrentPassState().clearVertexView(1);
    CurrentPassState().clearVertexView(2);
    CurrentPassState().clearVertexView(3);
    CurrentPassState().clearVertexView(5);
    CurrentPassState().clearVertexView(7);
    CurrentPassState().clearVertexView(8);
    CurrentPassState().clearVertexView(10);
    CurrentPassState().clearVertexView(13);
    CurrentPassState().clearVertexView(14);
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSDFCompositeShader_RestoreTechnique

// @f4 0x1428766f0  bsshader/shaders/BSDFCompositeShader.cpp:178
#pragma push_macro("CURRENT_STAGE")
namespace ns_BSDFCompositeShader_SetupTechnique {
struct GpuBuffer;
struct TextureStage;
struct TextureView;
struct RendererState;
struct RendererData;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct RenderContext {
    TextureStage* GetStage() { return &RenderField<TextureStage>(this, 0x1b70); }
};

struct TextureBinding {
    TextureView* view;

    uint8_t GetFormat()
    {
        const size_t formatOffset = 0x3c;
        return RenderField<uint8_t>(this, formatOffset);
    }
};

struct TextureStage {
    void SetState(size_t offset, uint32_t value, uint32_t mask)
    {
        uint32_t& current = RenderField<uint32_t>(this, offset);
        if (value != current) {
            current = value;
            RenderField<uint32_t>(this, 0) |= mask;
        }
    }

    void MarkState(size_t offset, uint32_t value, uint32_t mask)
    {
        uint32_t& current = RenderField<uint32_t>(this, offset);
        if (value != current) {
            RenderField<uint32_t>(this, 0) |= mask;
            current = value;
        }
    }

    void SetDepthMode(uint32_t mode) { SetState(0xd0, mode, 0x10); }
    void MarkStencilMode(uint32_t mode) { MarkState(0xc8, mode, 0x10); }
    void SetCullMode(uint32_t mode) { SetState(0xa8, mode, 4); }
    void SetStencilMode(uint32_t mode) { SetState(0xc8, mode, 0x10); }

    void BindTexture(uint32_t slot, TextureBinding* binding, TextureView* view)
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
        if (mode != current) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        const size_t filterModesOffset = 0x3a0;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, filterModesOffset + slot * sizeof(mode));
        if (mode != current) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    void SetSampler(uint32_t slot, uint32_t address, uint32_t filter)
    {
        SetAddressMode(slot, address);
        SetFilterMode(slot, filter);
    }

    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

// Picks the thread's render state when the thread has one, else the shared one.
#define CURRENT_STAGE(s) TextureStage* s; if (BSGraphics_pCurContext) s = BSGraphics_pCurContext->GetStage(); else s = BSGraphics_pDefaultContext->GetStage();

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
};

struct GraphicsDevice {
    const void* methods;

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

struct BSDFCompositeShader {
    bool SetupTechnique(uint32_t technique);
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern RendererState BSGraphics_gRenderTargetManager;
extern RendererData BSGraphics_gRenderer;
extern uint8_t BSShaderManager_St_bDeferredRGBEmit;
extern uint8_t BSShaderManager_St_bDeferredRGBSpec;
extern uint8_t ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled;
extern float fSSLRIntensity_uValue_str;
extern float fSSLRAngleThreshold_uValue_str;
extern float fSSLREdgeFadeFactor_uValue_str;
extern float fSSLRVerticalBlurPower_uValue_str;
extern float fSSLRVerticalAlignmentPower_uValue_str;
extern float fSSLRRayStepScale_uValue_str;
extern float fSSLRBlendingPower_uValue_str;
extern float fSSLRVerticalStretchingPower_uValue_str;
extern float fSSSSSPower_uValue_str;
extern float fSSSSSDepthCorrection_uValue_str;
extern float fSSSSS1stPersonDepthMultiplier_uValue_str;

uint32_t BSDFCompositeShaderMacros_GetVertexShaderID(uint32_t technique);
uint32_t BSDFCompositeShaderMacros_GetPixelShaderID(uint32_t technique);
bool BSShader_BeginTechnique(BSDFCompositeShader* owner, uint32_t vertexShader, uint32_t a, uint32_t b, uint32_t pixelShader);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(RendererState* state, uint32_t slot, uint32_t value, uint32_t flags);
void BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(RendererState* state, uint32_t slot, uint32_t value);
void BSGraphics_Renderer_SetTextureMode(RendererData* renderer, uint32_t slot, uint32_t a, uint32_t b);
ShaderBufferSlot* BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(RendererData* renderer, const ShaderBufferLayout* layout, uint32_t bank);
TextureBinding* BSDFCompositeShaderEnvmapAccumulator_GetTextureArray();
bool NVHBAO_QEnabled();
void BSGraphics_CheckCurrentThread();

// src: RTTI (BSDFCompositeShader, virtual slot 2): sets up the shaders and render state for a technique
bool BSDFCompositeShader::SetupTechnique(uint32_t auiCurrentPass)
{
    uint32_t vertexShader = BSDFCompositeShaderMacros_GetVertexShaderID(auiCurrentPass);
    uint32_t pixelShader = BSDFCompositeShaderMacros_GetPixelShaderID(auiCurrentPass);
    bool ok = BSShader_BeginTechnique(this, vertexShader, 0, 0, pixelShader);
    if (ok) {

        RenderField<uint32_t>(this, 0x118) = auiCurrentPass;
        RenderField<uint32_t>(this, 0x11c) = auiCurrentPass & 7;

        if (auiCurrentPass & 0x100000) {
            CURRENT_STAGE(s);
            s->SetDepthMode(2);
        } else {
            CURRENT_STAGE(s);
            s->SetDepthMode(1);
        }
        if (auiCurrentPass & 0x10) {
            CURRENT_STAGE(s);
            s->SetCullMode(1);
        } else {
            CURRENT_STAGE(s);
            s->SetCullMode(6);
        }
        if (!(auiCurrentPass & 8) && !(auiCurrentPass & 0x20)) {
            if (auiCurrentPass & 0x800) {
                {
                    CURRENT_STAGE(s);
                    s->MarkStencilMode(0);
                }
                CURRENT_STAGE(s);
                s->SetDepthMode(2);
            } else {
                CURRENT_STAGE(s);
                s->SetStencilMode(1);
            }
        } else {
            CURRENT_STAGE(s);
            s->SetStencilMode(0);
        }

        BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0, 0x1a, 0);
        BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 1, 0x1b, 0);
        BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 2, 0x1d, 0);
        BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 3, 0x1e, 0);
        if (BSShaderManager_St_bDeferredRGBEmit) {
            BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 4, 0x1f, 0);
            CURRENT_STAGE(s);
            s->SetSampler(4, 0, 0);
        }
        BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 5, 0x21, 0);
        uint32_t fog = pixelShader & 0x10000;
        if (fog && !(pixelShader & 0x800))
            BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0xb, 0x23, 0);
        if (BSShaderManager_St_bDeferredRGBSpec) {
            BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 6, 0x22, 0);
            {
                CURRENT_STAGE(s);
                s->SetSampler(6, 0, 0);
            }
            if (fog && !(pixelShader & 0x800)) {
                BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0xc, 0x24, 0);
                BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 0xc, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
            }
        }

        ShaderBufferSlot* slot = BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);
        if ((auiCurrentPass & 0x800) || (auiCurrentPass & 0x100)) {
            BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0xa, 2, 0);
            {
                CURRENT_STAGE(s);
                s->SetSampler(10, 0, 0);
            }
            if (fog)
                BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0xb, 0x23, 0);
        }
        BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 7, 1);
        {
            CURRENT_STAGE(s);
            s->SetSampler(7, 0, 0);
        }

        if (RenderField<uint32_t>(this, 0x118) & 0x800) {
            uint8_t index = BSShader_pCurrentPixelShader->GetParameterIndex(9);
            if (index != UINT8_MAX) {
                float* values = slot->constants + index;
                values[0] = fSSLRIntensity_uValue_str;
                values[1] = fSSLRAngleThreshold_uValue_str;
                values[2] = fSSLREdgeFadeFactor_uValue_str;
                values[3] = fSSLRVerticalBlurPower_uValue_str;
            }
            index = BSShader_pCurrentPixelShader->GetParameterIndex(10);
            if (index != UINT8_MAX) {
                float* values = slot->constants + index;
                values[0] = fSSLRVerticalAlignmentPower_uValue_str;
                values[1] = fSSLRRayStepScale_uValue_str;
                values[2] = fSSLRBlendingPower_uValue_str;
                values[3] = fSSLRVerticalStretchingPower_uValue_str;
            }
        }
        if (RenderField<uint32_t>(this, 0x118) & 0x100) {
            uint8_t index = BSShader_pCurrentPixelShader->GetParameterIndex(7);
            if (index != UINT8_MAX) {
                float* values = slot->constants + index;
                values[0] = fSSSSSPower_uValue_str;
                values[1] = fSSSSSDepthCorrection_uValue_str;
                values[2] = fSSSSS1stPersonDepthMultiplier_uValue_str;
            }
        }

        {
            CURRENT_STAGE(s);
            s->SetSampler(0, 0, 0);
        }
        {
            CURRENT_STAGE(s);
            s->SetSampler(1, 0, 0);
        }
        {
            CURRENT_STAGE(s);
            s->SetSampler(2, 0, 0);
        }
        {
            CURRENT_STAGE(s);
            s->SetSampler(3, 0, 0);
        }
        {
            CURRENT_STAGE(s);
            s->SetSampler(5, 0, 0);
        }
        {
            CURRENT_STAGE(s);
            s->SetSampler(7, 0, 0);
        }
        {
            CURRENT_STAGE(s);
            s->SetFilterMode(9, 3);
        }

        if (auiCurrentPass & 0x20) {
            TextureBinding* texture = BSDFCompositeShaderEnvmapAccumulator_GetTextureArray();
            TextureView* view = texture ? texture->view : 0;
            {
                CURRENT_STAGE(s);
                s->BindTexture(8, texture, view);
            }
            {
                CURRENT_STAGE(s);
                s->SetAddressMode(8, 0);
            }
            {
                CURRENT_STAGE(s);
                s->SetFilterMode(8, 3);
            }
            if (RenderField<uint32_t>(this, 0x118) & 0x800) {
                BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0xe, 7, 0);
                CURRENT_STAGE(s);
                s->SetSampler(14, 0, 2);
            }
        }
        if (auiCurrentPass & 0x200) {
            uint32_t mode = (!ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled || NVHBAO_QEnabled()) ? 0x25 : 0x27;
            BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 9, mode, 0);
            CURRENT_STAGE(s);
            s->SetSampler(9, 0, 1);
        }

        BSGraphics_CheckCurrentThread();
        if (slot->buffer)
            BSGraphics_pContext->Unmap(slot->buffer);

        BSGraphics_CheckCurrentThread();
        const uint32_t constantBufferSlot = 0;
        CURRENT_STAGE(s);
        GpuBuffer*& binding = s->GetPixelConstantBuffer(constantBufferSlot);
        if (slot->buffer != binding) {
            BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
            binding = slot->buffer;
        }
    }
    return ok;
}
}   // namespace ns_BSDFCompositeShader_SetupTechnique
#pragma pop_macro("CURRENT_STAGE")

// @f4 0x142877080  bsshader/shaders/BSDFCompositeShader.cpp:424
namespace ns_BSDFCompositeShader_SetupMaterial {
class BSShaderMaterial;

class BSDFCompositeShader {
public:
    virtual void SetupMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDFCompositeShader::SetupMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSDFCompositeShader_SetupMaterial

// @f4 0x142877090  bsshader/shaders/BSDFCompositeShader.cpp:432
namespace ns_BSDFCompositeShader_RestoreMaterial {
class BSShaderMaterial;

class BSDFCompositeShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDFCompositeShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSDFCompositeShader_RestoreMaterial

// @f4 0x1428770a0  bsshader/shaders/BSDFCompositeShader.cpp:439
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSDFCompositeShader_SetupGeometry {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
extern "C" float powf(float, float);
extern const __m128 DirectX_g_XMMask3;
extern const __m128i DirectX_g_XMIdentityR3;
struct ShaderMatrix {
  __m128 row[4];
  void storeTransposed(__m128 *dst) const {
    __m128 loXY = _mm_shuffle_ps(row[0], row[1], 0x44);
    __m128 hiXY = _mm_shuffle_ps(row[0], row[1], 0xee);
    __m128 loZW = _mm_shuffle_ps(row[2], row[3], 0x44);
    __m128 hiZW = _mm_shuffle_ps(row[2], row[3], 0xee);
    ShaderMatrix m;
    m.row[0] = _mm_shuffle_ps(loXY, loZW, 0x88);
    m.row[1] = _mm_shuffle_ps(loXY, loZW, 0xdd);
    m.row[2] = _mm_shuffle_ps(hiXY, hiZW, 0x88);
    _mm_store_ps(dst[0].m128_f32, m.row[0]);
    m.row[3] = _mm_shuffle_ps(hiXY, hiZW, 0xdd);
    _mm_store_ps(dst[1].m128_f32, m.row[1]);
    _mm_store_ps(dst[2].m128_f32, m.row[2]);
    _mm_store_ps(dst[3].m128_f32, m.row[3]);
  }
};

class NiColor {
public:
  float r, g, b;
  NiColor Linearize() const {
    return NiColor(powf(r, 2.2f), powf(g, 2.2f), powf(b, 2.2f));
  }
  NiColor() {}
  NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
  NiColor operator*(float scale) const {
    NiColor result = *this;
    result *= scale;
    return result;
  }
  NiColor &operator*=(float scale) {
    r *= scale;
    g *= scale;
    b *= scale;
    return *this;
  }
};

static inline ShaderMatrix AsMatrix(const NiTransform &world) {
  const NiPoint4 *row = world.m_Rotate.m_pEntry;
  __m128 posScale = _mm_load_ps(&world.m_Translate.x);
  __m128 scale = _mm_shuffle_ps(posScale, posScale, 0xff);
  ShaderMatrix result;
  result.row[3] = _mm_castsi128_ps(_mm_or_si128(
      _mm_castps_si128(_mm_and_ps(posScale, DirectX_g_XMMask3)), DirectX_g_XMIdentityR3));
  result.row[0] = _mm_mul_ps(_mm_load_ps(&row[0].v.x), scale);
  result.row[1] = _mm_mul_ps(_mm_load_ps(&row[1].v.x), scale);
  result.row[2] = _mm_mul_ps(_mm_load_ps(&row[2].v.x), scale);
  return result;
}
struct BSGeometry;
struct GeometryMethods {
  void *inherited[62];
  void *(*QueryGeometry)(BSGeometry *);
};
struct BSGeometry {
  GeometryMethods *methods;
  char scene[0x70 - 8];
  NiTransform world;
};
struct Texture {
  void *pSRView;
  char streamState[0x3c - 8];
  unsigned char uiMinLOD;
};
struct NiTexture {
  char textureState[0x38];
  Texture *rendererTexture;
};
struct Material {
  char state[0x48];
  NiTexture *diffuse;
  char properties[0x70 - 0x50];
  unsigned addressMode;
};
struct BSShaderProperty {
  char propertyState[0x58];
  Material *material;
};
class BSRenderPass {
public:
  char renderState[0x10];
  BSShaderProperty *pShaderProperty;
  BSGeometry *pGeometry;
};
class BSDFCompositeShader : public BSShader {
public:
  unsigned uiCurrentTechniqueID, uiCurrentDecl;
  BSTriShape* spScreenTriShape;
  virtual void SetupGeometry(BSRenderPass *);
};
struct RendererShadowState {
  unsigned uiDirty;
  char dirtyBits[0x14 - 4];
  unsigned uiPSTextureDirty, uiPSTextureStateDirty;
  char renderTargets[0xa8 - 0x1c];
  unsigned depthMode;
  char rasterSetup[0xc0 - 0xac];
  unsigned depthBias;
  char stateModes[0x360 - 0xc4];
  unsigned ePSTextureAddressMode[16], ePSTextureFilterMode[16];
  void *pPSTexture[16];
  unsigned uiPSTextureMinLodMode[16];
  void SetMinLod(unsigned stage, unsigned mode) {
    if (uiPSTextureMinLodMode[stage] != mode) {
      uiPSTextureMinLodMode[stage] = mode;
      uiPSTextureStateDirty |= 1 << stage;
    }
  }
  char otherStages[0x630 - 0x4a0];
  void *vertexConstants, *otherBuffers[2], *pixelConstants;
  char cameraState[0x720 - 0x650];
  ShaderMatrix view;
};
struct NiDirectionalLight {
  char lightData[0x12c];
  NiColor m_kDiff;
  char lightState[0x144 - 0x138];
  float m_fDimmer;
  char directionState[0x170 - 0x148];
  NiPoint3 m_kWorldDir;
};
struct BSLight {
  char state[0xb8];
  NiDirectionalLight *spLight;
};
struct ShadowSceneNode {
  char sceneData[0x1f8];
  BSLight *sun;
};
extern ShadowSceneNode *BSShaderManager_St;
extern float BSImagespaceShaderLensFlare_SunColor_a, BSDFCompositeShader_DirectionalFogPower;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[], BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[];

struct NiAlphaProperty {
  char state[0x28];
  unsigned short flags;
  unsigned char threshold;
};
// The pass is the only argument to the alpha property lookup.
extern NiAlphaProperty *BSRenderPass_GetAlphaProperty(const BSRenderPass *);
extern unsigned BSDFCompositeShaderPixelConstants_GetSize(unsigned, unsigned);
extern RenderTargetManager BSGraphics_gRenderTargetManager;
// Both dimension queries receive the render target manager as their object.
extern unsigned BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(RenderTargetManager *);
extern unsigned BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(RenderTargetManager *);
struct Renderer {
  char deviceData[0x1b70];
  RendererShadowState state;
};
struct ShaderLayout {
  unsigned char slots[0x80];
};
struct ConstantGroup {
  void *buffer;
  float *data;
};
struct MappedResource {
  void *data;
  unsigned rowPitch, depthPitch;
};
struct DeviceContext;
typedef void (*BindConstants)(DeviceContext *, unsigned, unsigned,
                              void *const *);
struct DeviceContextMethods {
  void *baseMethods[7];
  BindConstants VSSetConstantBuffers;
  void *drawMethods[6];
  long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*Unmap)(DeviceContext *, void *, unsigned);
  BindConstants PSSetConstantBuffers;
};
struct DeviceContext {
  DeviceContextMethods *methods;
};
extern Renderer *BSGraphics_pDefaultContext;
extern __declspec(thread) Renderer *BSGraphics_pCurContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern ShaderLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern void BSGraphics_CheckCurrentThread();
// Both stages pass the context, layout and 32-bit group level.
// The returned reference is used as a pointer to the buffer and its mapped data.
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_VertexShader(Renderer *, ShaderLayout *, unsigned);
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_PixelShader(Renderer *, ShaderLayout *, unsigned);
static inline RendererShadowState &currentState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline void mapGroup(ConstantGroup *group) {
  if (group->buffer) {
    MappedResource mapped;
    BSGraphics_pContext->methods->Map(BSGraphics_pContext, group->buffer, 0, 4, 0, &mapped);
    group->data = static_cast<float *>(mapped.data);
  }
}

static inline float *pixelConstant(ConstantGroup *group, unsigned slot) {
  unsigned char offset = BSShader_pCurrentPixelShader->slots[0x58 + slot];
  return offset != 255 ? group->data + offset : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
}
static __forceinline void SetTexture(Texture *texture,
                                     unsigned addressMode) {
  void *view = texture ? texture->pSRView : 0;
  RendererShadowState &resources = currentState();
  if (resources.pPSTexture[9] != view) {
    resources.uiPSTextureDirty |= 1 << 9;
    resources.pPSTexture[9] = view;
    if (texture)
      resources.SetMinLod(9, texture->uiMinLOD);
  }
  RendererShadowState &samplers = currentState();
  if (samplers.ePSTextureAddressMode[9] != addressMode) {
    samplers.uiPSTextureStateDirty |= 1 << 9;
    samplers.ePSTextureAddressMode[9] = addressMode;
  }
}
// src: PC_PDB_2019 0x1428770a0
void BSDFCompositeShader::SetupGeometry(BSRenderPass *apCurrentPass) {
  ShaderLayout *layout = BSShader_pCurrentVertexShader;
  BSGraphics_CheckCurrentThread();
  ConstantGroup *vertex = BSGraphics_Context_GetConstantBuffer_VertexShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
  mapGroup(vertex);
  layout = BSShader_pCurrentPixelShader;
  BSGraphics_CheckCurrentThread();
  ConstantGroup *pixel = BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
  mapGroup(pixel);

  unsigned char offset = BSShader_pCurrentPixelShader->slots[0x58];
  if (offset != 255) {
    float *p = pixel->data + offset;
    p[0] = 1.0f / BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(&BSGraphics_gRenderTargetManager);
    p[1] = 1.0f / BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(&BSGraphics_gRenderTargetManager);
    p[2] = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(&BSGraphics_gRenderTargetManager);
    p[3] = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(&BSGraphics_gRenderTargetManager);
  }
  if (uiCurrentTechniqueID & 16) {
    if (!apCurrentPass->pGeometry->methods->QueryGeometry(
            apCurrentPass->pGeometry)) {
      offset = BSShader_pCurrentVertexShader->slots[0x68];
      float *rows = offset != 255 ? vertex->data + offset : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
      ShaderMatrix matrix = AsMatrix(apCurrentPass->pGeometry->world);
      matrix.storeTransposed(reinterpret_cast<__m128 *>(rows));
    }
    if (uiCurrentTechniqueID & 1) {
      float *p = pixelConstant(pixel, 4);
      Material *material = apCurrentPass->pShaderProperty->material;
      Texture *texture =
          material->diffuse ? material->diffuse->rendererTexture : 0;
      SetTexture(texture, material->addressMode);
      NiAlphaProperty *alpha = BSRenderPass_GetAlphaProperty(apCurrentPass);
      if (alpha) {
        if (alpha->flags & 1)
          *p = 254.0f / 255.0f;
        else {
          float value = alpha->threshold * (1.0f / 255.0f) + 0.00392152928f;
          if (alpha->threshold == 4)
            value += 1.0f / 255.0f;
          *p = value;
        }
      }
    }
    RendererShadowState &raster = currentState();
    if (raster.depthBias != 0) {
      raster.depthBias = 0;
      raster.uiDirty |= 8;
    }
    RendererShadowState &depth = currentState();
    if (depth.depthMode != 1) {
      depth.uiDirty |= 4;
      depth.depthMode = 1;
    }
  } else {
    offset = BSShader_pCurrentVertexShader->slots[0x6a];
    if (offset != 255) {
      float *p = vertex->data + offset;
      p[0] = 1;
      p[1] = 1;
      p[2] = 0;
      p[3] = 0;
    }
  }
  if ((uiCurrentTechniqueID & 64) && BSShader_pCurrentPixelShader->slots[0x5a] != 255) {
    NiDirectionalLight *light = BSShaderManager_St->sun->spLight;
    BSDFCompositeShaderPixelConstants_GetSize(2, 0);
    float *direction = pixelConstant(pixel, 2);
    __declspec(align(16)) NiPoint3A vect(-light->m_kWorldDir);
    __m128 v = _mm_load_ps(&vect.x);
    ShaderMatrix &view = currentState().view;
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), view.row[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), view.row[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), view.row[2]);
    __declspec(align(16)) NiPoint3A xy(_mm_add_ps(y, x));
    __m128 result = _mm_add_ps(z, _mm_load_ps(&xy.x));
    _mm_store_ss(direction, result);
    _mm_store_ss(direction + 1, _mm_shuffle_ps(result, result, 0x55));
    _mm_store_ss(direction + 2, _mm_shuffle_ps(result, result, 0xaa));
    direction[3] = BSImagespaceShaderLensFlare_SunColor_a;
    BSDFCompositeShaderPixelConstants_GetSize(3, 0);
    float *color = pixelConstant(pixel, 3);
    float dimmer = light->m_fDimmer;
    NiColor kcolor = light->m_kDiff.Linearize() * dimmer;
    color[0] = kcolor.r;
    color[1] = kcolor.g;
    color[2] = kcolor.b;
    color[3] = BSDFCompositeShader_DirectionalFogPower;
  }
  BSGraphics_CheckCurrentThread();
  if (vertex->buffer)
    BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, vertex->buffer, 0);
  if (pixel->buffer)
    BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, pixel->buffer, 0);
  BSGraphics_CheckCurrentThread();
  RendererShadowState &bindings = currentState();
  if (vertex->buffer != bindings.vertexConstants) {
    BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1,
                                                 &vertex->buffer);
    bindings.vertexConstants = vertex->buffer;
  }
  if (pixel->buffer != bindings.pixelConstants) {
    BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1,
                                                 &pixel->buffer);
    bindings.pixelConstants = pixel->buffer;
  }
}
}   // namespace ns_BSDFCompositeShader_SetupGeometry
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x142877750  bsshader/shaders/BSDFCompositeShader.cpp:536
namespace ns_BSDFCompositeShader_SetupDecalGeometry {
// Selects the technique of an image-space pass, fills its shader constants and binds its
// textures and render states.  src: reasoned name

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

// The renderer's view of a texture.
struct Texture {
    void* pSRView;
    uint8_t textureData[0x34];
    uint8_t uiMinLOD;
};

struct NiTexture : NiRefObject {
    uint8_t textureHeader[0x24];
    Texture* rendererTexture;
};

struct StringEntry {
    StringEntry* next;
    uint32_t references;
    uint32_t flags;
};

struct TextureName {
    StringEntry* entry;
};

struct BSDFDecal {
    uint8_t materialHeader[0x10];
    TextureName baseTexture;
    TextureName maskTexture;
    uint8_t unknown20[8];
    TextureName overlayTexture;
    TextureName noiseTexture;
    uint8_t unknown38[0x10];
    TextureName blendTexture;
    uint8_t unknown50[0x10];
    void* spDynamicObject;
    uint8_t unknown68[0x54];
    float fParallaxOcclusionScale;
    uint8_t unknownC0[7];
    uint8_t maxParralaxOcclusionSteps;
    bool bMultiplicative;
    uint8_t unknownC9[2];
    bool bIntersectFrustrum;
    bool bParallaxOcclusionShadows;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};

struct VertexShader {
    uint8_t shaderHeader[0x58];
    uint8_t constantIndex[0x10];
};

struct ID3D11DeviceContext {
    virtual long QueryInterface(void*, void**);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void GetDevice(void**);
    virtual long GetPrivateData(void*, uint32_t*, void*);
    virtual long SetPrivateData(void*, uint32_t, const void*);
    virtual long SetPrivateDataInterface(void*, void*);
    virtual void VSSetConstantBuffers(uint32_t start, uint32_t count, void* const* buffers);
    virtual void PSSetShaderResources(uint32_t start, uint32_t count, void* const* views);
    virtual void PSSetShader(void*, void* const*, uint32_t);
    virtual void PSSetSamplers(uint32_t start, uint32_t count, void* const* samplers);
    virtual void VSSetShader(void*, void* const*, uint32_t);
    virtual void DrawIndexed(uint32_t, uint32_t, int32_t);
    virtual void Draw(uint32_t, uint32_t);
    virtual long Map(void*, uint32_t, uint32_t, uint32_t, void*);
    virtual void Unmap(void* resource, uint32_t subresource);
    virtual void PSSetConstantBuffers(uint32_t start, uint32_t count, void* const* buffers);
};

struct RendererState {
    uint32_t dirtyStates;
    uint32_t unknown04[4];
    uint32_t dirtyTextures;
    uint32_t dirtySamplers;
    uint8_t unknown1C[0x8c];
    uint32_t depthStencilMode;
    uint8_t unknownAC[0x10];
    uint32_t stencilMode;
    uint8_t unknownC0[8];
    uint32_t blendMode;
    uint32_t unknownCC;
    uint32_t alphaBlendWrite;
    uint8_t unknownD4[0x28c];
    uint32_t addressModes[16];
    uint32_t filterModes[16];
    void* textures[16];
    uint32_t textureSamplerFlags[16];
    uint8_t unknown4A0[0x180];
    void* vertexConstantBuffers[3];
    void* pixelConstantBuffers[3];

    void SetDepthStencilMode(uint32_t mode) {
        if (depthStencilMode != mode) {
            dirtyStates |= 4;
            depthStencilMode = mode;
        }
    }
    void SetStencilMode(uint32_t mode) {
        if (stencilMode != mode) {
            stencilMode = mode;
            dirtyStates |= 8;
        }
    }
    void SetBlendMode(uint32_t mode) {
        if (blendMode != mode) {
            blendMode = mode;
            dirtyStates |= 0x10;
        }
    }
    void SetAlphaBlendWrite(uint32_t enabled) {
        if (alphaBlendWrite != enabled) {
            dirtyStates |= 0x10;
            alphaBlendWrite = enabled;
        }
    }
    void SetTexture(uint32_t slot, void* resource, Texture* texture) {
        if (textures[slot] != resource) {
            dirtyTextures |= 1 << slot;
            textures[slot] = resource;
            if (texture) {
                uint32_t flags = texture->uiMinLOD;
                if (textureSamplerFlags[slot] != flags) {
                    textureSamplerFlags[slot] = flags;
                    dirtySamplers |= 1 << slot;
                }
            }
        }
    }
    void SetSamplerModes(uint32_t slot, uint32_t addressMode, uint32_t filterMode) {
        if (addressModes[slot] != addressMode) {
            dirtySamplers |= 1 << slot;
            addressModes[slot] = addressMode;
        }
        if (filterModes[slot] != filterMode) {
            dirtySamplers |= 1 << slot;
            filterModes[slot] = filterMode;
        }
    }
    void SetAddressMode(uint32_t slot, uint32_t mode) {
        if (addressModes[slot] != mode) {
            dirtySamplers |= 1 << slot;
            addressModes[slot] = mode;
        }
    }
    void SetFilterMode(uint32_t slot, uint32_t mode) {
        if (filterModes[slot] != mode) {
            dirtySamplers |= 1 << slot;
            filterModes[slot] = mode;
        }
    }
};

struct RenderContext {
    uint8_t contextState[0x1b70];
    RendererState state;
};
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern RenderContext* BSGraphics_pDefaultContext;

inline RendererState& GetState() {
    RenderContext* context = BSGraphics_pCurContext;
    if (context)
        return context->state;
    return BSGraphics_pDefaultContext->state;
}

inline void* GetResource(Texture* texture) {
    return texture ? texture->pSRView : 0;
}

struct ImageSpaceSettings {
    uint8_t settingsHeader[0x2f8];
    float effectStrength;
    uint8_t unknown2FC[0x24];
    NiTexture* defaultNoiseTexture;
};
extern ImageSpaceSettings* BSShaderManager_St;
extern float BSShaderManager_St_fTimerValues_5;

extern VertexShader* BSShader_pCurrentVertexShader;
extern VertexShader* BSShader_pCurrentPixelShader;
extern uint8_t BSGraphics_gRenderer;
extern uint8_t BSGraphics_gRenderTargetManager;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;

uint32_t BSDFCompositeShaderMacros_GetVertexShaderID(uint32_t technique);
uint32_t BSDFCompositeShaderMacros_GetPixelShaderID(uint32_t technique);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(void* renderer, VertexShader* shader, uint32_t mode);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(void* renderer, VertexShader* shader, uint32_t mode);
uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(void* target);
uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(void* target);
void BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(void* target, uint32_t index, uint32_t count);
void BSGraphics_CheckCurrentThread();
uint32_t BSDFCompositeShaderEnvmapAccumulator_AssignUsedTexture(Texture* texture);
void BSResource_RHandleType_operator_assign_TESDataHandler(TextureName* name, const char* value);

template <class T>
inline T Min(T a, T b) {
    return a >= b ? b : a;
}

template <class T>
inline T Max(T a, T b) {
    return a > b ? a : b;
}

inline Texture* GetRendererTexture(NiTexture* texture) {
    return texture ? texture->rendererTexture : 0;
}

// A reference-counted texture pointer.
struct TexturePointer {
    NiTexture* object;

    Texture* GetRendererTexture() const { return object ? object->rendererTexture : 0; }
    void Assign(NiTexture* source) {
        if (object != source) {
            NiTexture* previous = object;
            if (source)
                _InterlockedIncrement(&source->refCount);
            object = source;
            if (previous && !_InterlockedDecrement(&previous->refCount))
                previous->DeleteThis();
        }
    }
    void Assign(const TexturePointer& other) {
        NiTexture* previous = object;
        NiTexture* source = other.object;
        if (source)
            _InterlockedIncrement(&source->refCount);
        object = source;
        if (previous && !_InterlockedDecrement(&previous->refCount))
            previous->DeleteThis();
    }
    void Release() {
        NiTexture* released = object;
        if (released && !_InterlockedDecrement(&released->refCount))
            released->DeleteThis();
    }
};

void BSTextureDB_GetTextureFromHandle(TexturePointer* texture, const TextureName* name);
extern TexturePointer BSGraphics_gState_pDefaultTextureBlack_m_pObject; // the fallback blend texture

struct BSDFCompositeShader {
    uint8_t passHeader[0x118];
    uint32_t technique;

    bool BSShader_BeginTechnique(uint32_t vertexShader, void* vertexDescriptor, void* pixelDescriptor, uint32_t pixelShader);
    void BSDFCompositeShader_SetupDecalGeometry(BSDFDecal* material, unsigned int frame, bool flag);
};

void BSDFCompositeShader::BSDFCompositeShader_SetupDecalGeometry(BSDFDecal* material, unsigned int uiInstanceStartIdx, bool abDecalTSNormal) {
    bool masked = false;
    uint32_t newTechnique = 0x1010;
    StringEntry* overlay = material->overlayTexture.entry;
    if (overlay) {
        uint32_t kind = overlay->flags & 0x70000000;
        if (kind == 0x30000000 || kind == 0x40000000) {
            masked = true;
            newTechnique = material->bParallaxOcclusionShadows ? 0xc1010 : 0x41010;
        }
    }
    if (!(0.0f >= BSShaderManager_St->effectStrength))
        newTechnique |= 0x20000;
    if (abDecalTSNormal)
        newTechnique |= 0x2000;
    if (newTechnique != technique) {
        technique = newTechnique;
        uint32_t vertexShader = BSDFCompositeShaderMacros_GetVertexShaderID(newTechnique);
        if (!BSShader_BeginTechnique(vertexShader, 0, 0, BSDFCompositeShaderMacros_GetPixelShaderID(technique)))
            return;
    }
    ConstantGroup* vertexGroup = BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    ConstantGroup* pixelGroup = BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    uint8_t index = BSShader_pCurrentPixelShader->constantIndex[0];
    if (index != 0xff) {
        size_t slot = index;
        float* constants = pixelGroup->data;
        float width = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(&BSGraphics_gRenderTargetManager);
        float height = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(&BSGraphics_gRenderTargetManager);
        constants[slot] = 1.0f / width;
        constants[slot + 1] = 1.0f / height;
        constants[slot + 2] = width;
        constants[slot + 3] = height;
    }
    index = BSShader_pCurrentVertexShader->constantIndex[0x11];
    if (index != 0xff)
        ((int32_t*)vertexGroup->data)[index] = uiInstanceStartIdx;
    index = BSShader_pCurrentPixelShader->constantIndex[5];
    if (index != 0xff) {
        size_t slot = index;
        float* constants = pixelGroup->data;
        constants[slot] = 1.0f / BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
        constants[slot + 1] = 1.0f / BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
        constants[slot + 2] = BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
        constants[slot + 3] = BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
    }
    BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 7, 1);
    GetState().SetSamplerModes(7, 0, 0);
    GetState().SetAlphaBlendWrite(1);
    if (material->bMultiplicative)
        GetState().SetBlendMode(3);
    else
        GetState().SetBlendMode(1);
    if (!material->bIntersectFrustrum && !material->spDynamicObject) {
        GetState().SetDepthStencilMode(1);
        GetState().SetStencilMode(1);
    } else {
        GetState().SetDepthStencilMode(5);
        GetState().SetStencilMode(2);
    }
    BSGraphics_CheckCurrentThread();
    if (vertexGroup->buffer)
        BSGraphics_pContext->Unmap(vertexGroup->buffer, 0);
    if (pixelGroup->buffer)
        BSGraphics_pContext->Unmap(pixelGroup->buffer, 0);
    BSGraphics_CheckCurrentThread();
    RendererState& state = GetState();
    if (vertexGroup->buffer != state.vertexConstantBuffers[2]) {
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &vertexGroup->buffer);
        state.vertexConstantBuffers[2] = vertexGroup->buffer;
    }
    if (pixelGroup->buffer != state.pixelConstantBuffers[2]) {
        BSGraphics_pContext->PSSetConstantBuffers(2, 1, &pixelGroup->buffer);
        state.pixelConstantBuffers[2] = pixelGroup->buffer;
    }
    TexturePointer texture;
    texture.object = 0;
    BSTextureDB_GetTextureFromHandle(&texture, &material->baseTexture);
    {
        Texture* bound = texture.GetRendererTexture();
        GetState().SetTexture(9, GetResource(bound), bound);
    }
    GetState().SetAddressMode(9, 0);
    GetState().SetFilterMode(9, 3);
    if (masked) {
        BSTextureDB_GetTextureFromHandle(&texture, &material->overlayTexture);
        {
        Texture* bound = texture.GetRendererTexture();
        GetState().SetTexture(2, GetResource(bound), bound);
    }
        GetState().SetAddressMode(2, 3);
        GetState().SetFilterMode(2, 1);
    }
    BSTextureDB_GetTextureFromHandle(&texture, &material->blendTexture);
    if (!texture.object && BSGraphics_gState_pDefaultTextureBlack_m_pObject.object)
        texture.Assign(BSGraphics_gState_pDefaultTextureBlack_m_pObject);
    {
        Texture* bound = texture.GetRendererTexture();
        GetState().SetTexture(12, GetResource(bound), bound);
    }
    GetState().SetAddressMode(12, 0);
    GetState().SetFilterMode(12, 3);
    index = BSShader_pCurrentPixelShader->constantIndex[1];
    if (index != 0xff) {
        size_t slot = index;
        float* constants = pixelGroup->data;
        constants[slot] = 1.0f;
        BSTextureDB_GetTextureFromHandle(&texture, &material->noiseTexture);
        if (!texture.object)
            texture.Assign(BSShaderManager_St->defaultNoiseTexture);
        if (texture.object) {
            uint32_t levels = BSDFCompositeShaderEnvmapAccumulator_AssignUsedTexture(texture.object->rendererTexture);
            if (levels < 0xff) {
                constants[slot + 1] = levels + 1.0f;
            } else {
                BSResource_RHandleType_operator_assign_TESDataHandler(&material->noiseTexture, 0);
                constants[slot + 1] = 0.0f;
            }
        } else {
            constants[slot + 1] = 0.0f;
        }
    }
    index = BSShader_pCurrentPixelShader->constantIndex[6];
    if (index != 0xff) {
        float strength = material->fParallaxOcclusionScale;
        uint8_t samples = material->maxParralaxOcclusionSteps;
        size_t slot = index;
        float* constants = pixelGroup->data;
        constants[slot] = strength * 0.1f;
        constants[slot + 1] = Min(Max((float)samples, 16.0f), 72.0f);
    }
    BSTextureDB_GetTextureFromHandle(&texture, &material->maskTexture);
    {
        Texture* bound = GetRendererTexture(texture.object);
        GetState().SetTexture(11, GetResource(bound), bound);
    }
    GetState().SetAddressMode(11, 0);
    GetState().SetFilterMode(11, 3);
    if (technique & 0x20000) {
        index = BSShader_pCurrentPixelShader->constantIndex[8];
        if (index != 0xff) {
            size_t slot = index;
            float* constants = pixelGroup->data;
            constants[slot] = -1.0f;
            constants[slot + 1] = -1.0f;
            constants[slot + 2] = 0.0f;
            constants[slot + 3] = BSShaderManager_St_fTimerValues_5;
        }
    }
    texture.Release();
}
}   // namespace ns_BSDFCompositeShader_SetupDecalGeometry

// @f4 0x142878120  bsshader/shaders/BSDFCompositeShader.cpp:751
// Shader virtual function slot 3: render state setup for a technique,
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
    uint32_t& ModeC0() { return RenderField<uint32_t>(this, 0xc0); }
    uint32_t& ModeC8() { return RenderField<uint32_t>(this, 0xc8); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void ClearView(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            View(slot) = 0;
        }
    }

    void SetBlendMode(uint32_t mode)
    {
        if (BlendMode() != mode) {
            Dirty() |= 4;
            BlendMode() = mode;
        }
    }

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

struct BSDFCompositeShader {
    void RestoreGeometry();
};

void BSDFCompositeShader::RestoreGeometry()
{
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.ModeC0() != 0) {
            state.Dirty() |= 8;
            state.ModeC0() = 0;
        }
    }
    StateOf(BSGraphics_pCurContext).SetBlendMode(3);
}

// @f4 0x1428781b0  bsshader/shaders/BSDFCompositeShader.cpp:133
unsigned int BSDFCompositeShader_GetShaderDeclFromID(const void* context, unsigned int value)
{
    return value & 0x7u;
}

// @f4 0x1428781c0  bsshader/shaders/BSDFCompositeShader.cpp:775
namespace ns_BSDFCompositeShader_GetTechniqueName {
int __cdecl FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);


class BSDFCompositeShader : public BSShader {
public:
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char* apBuffer, unsigned int auiBufferSize);
};

// src: PC_PDB_2019 0x1428781c0
void BSDFCompositeShader::GetTechniqueName(unsigned int auiTechniqueID, char* apBuffer, unsigned int auiBufferSize)
{
    FormatTextBuffer(apBuffer, auiBufferSize, "BSDFComposite");
    if (auiTechniqueID & 0x1)
        strcat_s(apBuffer, auiBufferSize, "Tx");
    if (auiTechniqueID & 0x8)
        strcat_s(apBuffer, auiBufferSize, "Base");
    if (auiTechniqueID & 0x10)
        strcat_s(apBuffer, auiBufferSize, "Geom");
    if (auiTechniqueID & 0x20)
        strcat_s(apBuffer, auiBufferSize, "Envmap");
    if (auiTechniqueID & (1u << 0xb))
        strcat_s(apBuffer, auiBufferSize, "Sslr");
    if (auiTechniqueID & (1u << 0xc))
        strcat_s(apBuffer, auiBufferSize, "Decal");
    if (auiTechniqueID & (1u << 0x10))
        strcat_s(apBuffer, auiBufferSize, "Tilelight");
    if (auiTechniqueID & (1u << 0x11))
        strcat_s(apBuffer, auiBufferSize, "Wetness");
    if (auiTechniqueID & (1u << 0x9))
        strcat_s(apBuffer, auiBufferSize, "ApplyAO");
}
}   // namespace ns_BSDFCompositeShader_GetTechniqueName

// @f4 0x1428782f0  bsshader/shaders/BSDFCompositeShader.cpp:761
namespace ns_BSDFCompositeShader_GetBonesVertexConstant {
class BSDFCompositeShader;

unsigned int BSDFCompositeShader_GetBonesVertexConstant(const BSDFCompositeShader*)
{
    return 3u;
}
}   // namespace ns_BSDFCompositeShader_GetBonesVertexConstant

// @f4 0x142878300  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSDFCompositeShader_lambda_6a905d2e_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x142878310  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSDFCompositeShader_lambda_6a905d2e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x1428783a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDFCompositeShader_lambda_dba88a61_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSDFCompositeShader_lambda_dba88a61_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSDFCompositeShader_lambda_dba88a61_operator_call

// @f4 0x1428783c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDFCompositeShader_lambda_dba88a61_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSDFCompositeShader_lambda_dba88a61_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSDFCompositeShader_lambda_dba88a61_helper_func_cdecl

// @f4 0x1428783f0
namespace ns_BSDFCompositeShader_scalar_deleting_dtor {
struct BSDFCompositeShader;
struct BSTriShape;

struct BSDFCompositeShader
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x108];
    BSTriShape* spScreenTriShape; // +0x120
};

struct BSTriShape
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSDFCompositeShader_vftable_NiRefObject[];
extern unsigned char BSDFCompositeShader_vftable_BSReloadShaderI[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSDFCompositeShader_pInstance;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSShader_dtor(void*);

void* BSDFCompositeShader_scalar_deleting_dtor(BSDFCompositeShader* apArg1, int apArg2)
{
    apArg1->m0 = BSDFCompositeShader_vftable_NiRefObject;
    apArg1->m10 = BSDFCompositeShader_vftable_BSReloadShaderI;
    BSDFCompositeShader_pInstance = 0;
    if (apArg1->spScreenTriShape != 0)
    {
        BSTriShape* value = apArg1->spScreenTriShape;
        if (_InterlockedDecrement((long*)&apArg1->spScreenTriShape->m_uiRefCount) == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    BSShader_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSDFCompositeShader_scalar_deleting_dtor
