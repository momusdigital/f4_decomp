// Functions of bsshader/shaders/BSSkyShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/NiColorA.h"
#include "types/BSSkyShader.h"
#include "enums/BSGraphics.h"

// @f4 0x14287abf0  bsshader/shaders/BSSkyShader.cpp:52
namespace ns_BSSkyShader_ctor {

class BSSkyShader;

extern const void* BSSkyShader_vftable_NiRefObject[];
extern const void* BSSkyShader_vftable_BSReloadShaderI[];
extern NiColorA NiColorA_BLACK;
extern NiColorA BSSkyShader_pSkyColor;
extern NiColorA BSSkyShader_pSkyColor_1_r;
extern NiColorA BSSkyShader_pSkyColor_2_r;
extern BSSkyShader* BSSkyShader_pInstance;

class BSSkyShader
{
public:
    const void* const* vtable;
    uint64_t unk08;
    const void* const* vtable10;
    uint32_t iShaderType;

    BSSkyShader* BSSkyShader_ctor();
    void BSShader_ctor(const char* name);
};

// Builds the sky shader on top of the base shader and resets the shared colours.
BSSkyShader* BSSkyShader::BSSkyShader_ctor()
{
    BSShader_ctor("Sky");
    iShaderType = 7;
    vtable = BSSkyShader_vftable_NiRefObject;
    vtable10 = BSSkyShader_vftable_BSReloadShaderI;
    BSSkyShader_pSkyColor = NiColorA_BLACK;
    BSSkyShader_pSkyColor_1_r = NiColorA_BLACK;
    BSSkyShader_pSkyColor_2_r = NiColorA_BLACK;
    BSSkyShader_pInstance = this;
    return this;
}
}   // namespace ns_BSSkyShader_ctor

// @f4 0x14287acd0  bsshader/shaders/BSSkyShader.cpp:189
namespace ns_BSSkyShader_RestoreTechnique {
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

struct BSSkyShader {
    void RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSSkyShader* shader);

void BSSkyShader::RestoreTechnique(uint32_t auiCurrentPass)
{
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.ModeC8() != 0) {
            state.Dirty() |= 0x10;
            state.ModeC8() = 0;
        }
    }
    StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.BlendMode() != 3) {
            state.Dirty() |= 4;
            state.BlendMode() = 3;
        }
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.ModeC0() != 0) {
            state.Dirty() |= 8;
            state.ModeC0() = 0;
        }
    }
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSSkyShader_RestoreTechnique

// @f4 0x14287add0  bsshader/shaders/BSSkyShader.cpp:105
namespace ns_BSSkyShader_SetupTechnique {
struct SlotMask {
    unsigned value;
    void set(unsigned slot) { value |= 1u << slot; }
};
struct SkyRenderState {
    unsigned dirty;
    unsigned otherDirtyFlags[4];
    SlotMask viewsDirty, samplersDirty;
    unsigned char fixedState[0xa8 - 0x1c];
    unsigned depthMode, stencilMode, stencilState, stencilReference, rasterState, cullMode;
    unsigned depthBias, rasterOptions, blendMode, blendOptions, writeMode;
    unsigned char pipelineState[0x360 - 0xd4];
    unsigned addressMode[16], filterMode[16];
    void* views[16];
    unsigned minimumLod[16];
};
struct SkyRenderer {
    unsigned char contextData[0x1b70];
    SkyRenderState state;
};
struct SkyResource {
    void* view;
    unsigned char descriptor[0x34];
    unsigned char minimumLod;
};
struct SkyTexture {
    unsigned char textureInfo[0x38];
    SkyResource* resource;
};
extern SkyTexture* BSGraphics_gState_pDefaultTextureWhiteNoiseMapSmall_m_pObject;
extern SkyRenderer* BSGraphics_pDefaultContext;
extern __declspec(thread) SkyRenderer* BSGraphics_pCurContext;

inline SkyRenderState& currentState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

inline void setDepthMode(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.depthMode != mode) {
        state.dirty |= 4;
        state.depthMode = mode;
    }
}

inline void setDepthBias(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.depthBias != mode) {
        state.dirty |= 8;
        state.depthBias = mode;
    }
}

inline void setBlendMode(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.blendMode != mode) {
        state.blendMode = mode;
        state.dirty |= 16;
    }
}

inline void setWriteMode(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.writeMode != mode) {
        state.writeMode = mode;
        state.dirty |= 16;
    }
}

struct BSSkyShader {
    unsigned char shaderData[0x118];
    unsigned technique;
    bool SetupTechnique(unsigned mode);
};
unsigned BSSkyShaderMacros_GetVertexShaderID(unsigned);
unsigned BSSkyShaderMacros_GetPixelShaderID(unsigned);
bool BSShader_BeginTechnique(BSSkyShader*, unsigned, unsigned, unsigned, unsigned);

// src: RTTI BSSkyShader, shader setup in virtual slot 2.
bool BSSkyShader::SetupTechnique(unsigned auiCurrentPass) {
    unsigned vertex = BSSkyShaderMacros_GetVertexShaderID(auiCurrentPass);
    unsigned pixel = BSSkyShaderMacros_GetPixelShaderID(auiCurrentPass);
    bool success = BSShader_BeginTechnique(this, vertex, 0, 0, pixel);
    if (success) {
        technique = auiCurrentPass;
        setDepthMode(1);
        switch (auiCurrentPass) {
        case 0:
            setWriteMode(0);
            break;
        case 8:
            setDepthMode(0);
            setBlendMode(2);
            break;
        case 2:
            setWriteMode(0);
            setDepthMode(3);
            setDepthBias(5);
            break;
        case 3:
            setBlendMode(2);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            setBlendMode(1);
            setDepthBias(4);
            break;
        case 1:
            setBlendMode(0);
            break;
        }
        SkyResource* resource = BSGraphics_gState_pDefaultTextureWhiteNoiseMapSmall_m_pObject ? BSGraphics_gState_pDefaultTextureWhiteNoiseMapSmall_m_pObject->resource : 0;
        void* view = resource ? resource->view : 0;
        SkyRenderState& textureState = currentState();
        if (textureState.views[2] != view) {
            textureState.viewsDirty.set(2);
            textureState.views[2] = view;
            if (resource && textureState.minimumLod[2] != resource->minimumLod) {
                textureState.minimumLod[2] = resource->minimumLod;
                textureState.samplersDirty.set(2);
            }
        }
        SkyRenderState& sampler = currentState();
        if (sampler.addressMode[2] != 3) {
            sampler.samplersDirty.set(2);
            sampler.addressMode[2] = 3;
        }
        if (sampler.filterMode[2] != 0) {
            sampler.samplersDirty.set(2);
            sampler.filterMode[2] = 0;
        }
    }
    return success;
}
}   // namespace ns_BSSkyShader_SetupTechnique

// @f4 0x14287b130  bsshader/shaders/BSSkyShader.cpp:206
namespace ns_BSSkyShader_SetupGeometry {
extern "C" float powf(float, float);

struct SkyColor {
    float r, g, b, a;
    SkyColor linear() const {
        SkyColor result = {powf(r, 2.2f), powf(g, 2.2f), powf(b, 2.2f), a};
        return result;
    }
};
struct SkyMatrix {
    __m128 row[4];
    void storeTransposed3(__m128 *dst) const {
        __m128 loXY = _mm_shuffle_ps(row[0], row[1], 0x44);
        __m128 hiXY = _mm_shuffle_ps(row[0], row[1], 0xee);
        __m128 loZW = _mm_shuffle_ps(row[2], row[3], 0x44);
        __m128 hiZW = _mm_shuffle_ps(row[2], row[3], 0xee);
        SkyMatrix m;
        m.row[0] = _mm_shuffle_ps(loXY, loZW, 0x88);
        m.row[1] = _mm_shuffle_ps(loXY, loZW, 0xdd);
        m.row[2] = _mm_shuffle_ps(hiXY, hiZW, 0x88);
        m.row[3] = _mm_shuffle_ps(hiXY, hiZW, 0xdd);
        _mm_store_ps(dst[0].m128_f32, m.row[0]);
        _mm_store_ps(dst[1].m128_f32, m.row[1]);
        _mm_store_ps(dst[2].m128_f32, m.row[2]);
    }
};
extern const __m128 DirectX_g_XMOne;
struct SkyTransform {
    __m128 rotation[3], translationScale;
    SkyMatrix relativeTo(__m128 origin) const {
        __m128 scale = _mm_shuffle_ps(translationScale, translationScale, 0xff);
        __m128 pos = _mm_sub_ps(translationScale, origin);
        pos = _mm_shuffle_ps(pos, pos, 0x27);
        pos = _mm_move_ss(pos, DirectX_g_XMOne);
        pos = _mm_shuffle_ps(pos, pos, 0x27);
        __m128 basis0 = _mm_mul_ps(rotation[0], scale);
        __m128 basis1 = _mm_mul_ps(rotation[1], scale);
        __m128 basis2 = _mm_mul_ps(rotation[2], scale);
        SkyMatrix m = {{basis0, basis1, basis2, pos}};
        return m;
    }
};
struct __declspec(align(16)) NiTransform {
    __m128 rotation[3];
    float x, y, z, scale;
    NiTransform() : scale(1.0f) {}
    NiTransform &operator=(const NiTransform &rhs) {
        rotation[0] = rhs.rotation[0];
        rotation[1] = rhs.rotation[1];
        rotation[2] = rhs.rotation[2];
        _mm_store_ps(&x, _mm_load_ps(&rhs.x));
        return *this;
    }
    SkyTransform packed() const {
        SkyTransform t = {{rotation[0], rotation[1], rotation[2]}, _mm_load_ps(&x)};
        return t;
    }
};
struct BSGeometry {
    char sceneAndLocal[0x70];
    NiTransform m_kWorld;
    float worldBound[4];
    NiTransform m_kPreviousWorld;
    NiTransform getWorld() const { return m_kWorld; }
    NiTransform getPrevious() const { return m_kPreviousWorld; }
};
struct SkyTexture {
    char textureInfo[0x38];
    void *rendererTexture;
};
struct SkyProperty {
    char shaderProperty[0x70];
    SkyColor color;
    SkyTexture *base, *blend;
    char textureState[0x10];
    float blendFactor;
    unsigned short layer;
    bool useBlend;
    int type;
};
struct BSRenderPass {
    char linkAndShader[0x10];
    SkyProperty *property;
    BSGeometry *geometry;
};
struct BSSkyShader {
    char shaderData[0x118];
    unsigned technique;
    void SetupGeometry(BSRenderPass *pass);
};
struct SkySamplerMask {
    unsigned bits;
    void set(unsigned slot) { bits |= 1u << slot; }
};
struct SkyState {
    unsigned dirty;
    char shaderState[0x14];
    SkySamplerMask samplerDirty;
    char renderState[0xc8 - 0x1c];
    unsigned blendMode;
    char textures[0x360 - 0xcc];
    unsigned addressMode[16], filterMode[16];
    char resourceState[0x630 - 0x3e0];
    void *vertexConstants;
    void *otherBuffers[2];
    void *pixelConstants;
    char cameraState[0x6b0 - 0x650];
    __m128 origin, previousOrigin;
    char cameraMatrices[0x7a0 - 0x6d0];
    SkyMatrix viewProjection;
};
struct SkyRenderer {
    char deviceData[0x1b70];
    SkyState state;
};
struct SkyCamera {
    char cameraData[0x570];
    __m128 position;
};
struct SkySettings {
    char materialData[0x9c];
    float scale;
};
struct SkyLayout {
    unsigned char slots[0x80];
};
struct SkyGroup {
    void *buffer;
    float *data;
};
struct SkyMappedResource {
    void *data;
    unsigned rowPitch, depthPitch;
};
struct SkyDevice;
typedef void (*SkyBind)(SkyDevice *, unsigned, unsigned, void *const *);
struct SkyDeviceMethods {
    void *baseMethods[7];
    SkyBind VSSetConstantBuffers;
    void *drawMethods[6];
    long (*Map)(SkyDevice *, void *, unsigned, unsigned, unsigned, SkyMappedResource *);
    void (*Unmap)(SkyDevice *, void *, unsigned);
    SkyBind PSSetConstantBuffers;
};
struct SkyDevice {
    SkyDeviceMethods *methods;
};
struct SkyShaderManager;
struct SkyOffset { float x, y; };
extern SkyOffset BSSkyShader_pCloudTexCoordOffset[], BSGraphics_Renderer_GetShaderConstantPointer_tmp;
extern SkyShaderManager BSGraphics_gRenderer;
extern SkyRenderer *BSGraphics_pDefaultContext;
extern __declspec(thread) SkyRenderer *BSGraphics_pCurContext;
extern __declspec(thread) SkyDevice *BSGraphics_pContext;
extern SkyLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern SkyTexture *BSGraphics_gState_pDefaultHeightMap_m_pObject, *BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
extern SkySettings *ImageSpaceManager_pInstance;
extern SkyColor NiColorA_BLACK, BSSkyShader_pSkyColor, BSSkyShader_pSkyColor_1_r, BSSkyShader_pSkyColor_2_r;
extern void BSGraphics_CheckCurrentThread();
extern SkyGroup *BSGraphics_Context_GetConstantBuffer_VertexShader(SkyRenderer *, SkyLayout *, unsigned);
extern SkyGroup *BSGraphics_Context_GetConstantBuffer_PixelShader(SkyRenderer *, SkyLayout *, unsigned);
extern SkyMatrix &DirectX_XMMatrixMultiplyTranspose(SkyMatrix &, const SkyMatrix &, const SkyMatrix &);
extern SkyCamera *BSShaderManager_GetCurrentAccumulator();
extern void BSGraphics_Renderer_SetTexture_Interface3DRenderer(SkyShaderManager *, unsigned, void *);
extern void BSGraphics_Renderer_SetTextureMode(SkyShaderManager *, unsigned, unsigned, unsigned);

static inline SkyState &currentState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline void mapGroup(SkyGroup *group) {
    if (group->buffer) {
        SkyMappedResource mapped;
        BSGraphics_pContext->methods->Map(BSGraphics_pContext, group->buffer, 0, 4, 0, &mapped);
        group->data = static_cast<float *>(mapped.data);
    }
}
static inline void bindSkyTexture(unsigned slot, SkyTexture *texture) {
    BSGraphics_Renderer_SetTexture_Interface3DRenderer(&BSGraphics_gRenderer, slot, texture ? texture->rendererTexture : 0);
}

static inline void storeProjected(SkyMatrix *projected, SkyMatrix value, SkyState &viewState) {
    if (projected) {
        SkyMatrix productStorage;
        const SkyMatrix &product = DirectX_XMMatrixMultiplyTranspose(productStorage, value, viewState.viewProjection);
        *projected = product;
    }
}

static inline void finishSkyState(int type) {
    if (type == 0 || type == 6) {
        SkyState &state = currentState();
        if (state.blendMode != 2) {
            state.blendMode = 2;
            state.dirty |= 16;
        }
    }
}

// src: RTTI BSSkyShader and BSShader virtual slot 7
void BSSkyShader::SetupGeometry(BSRenderPass *apCurrentPass) {
    SkyLayout *layout = BSShader_pCurrentVertexShader;
    BSGraphics_CheckCurrentThread();
    SkyGroup *vertex = BSGraphics_Context_GetConstantBuffer_VertexShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    mapGroup(vertex);
    layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    SkyGroup *pixel = BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    mapGroup(pixel);
    unsigned mode = technique;
    NiTransform worldSource, previousSource;
    worldSource = apCurrentPass->geometry->getWorld();
    previousSource = apCurrentPass->geometry->getPrevious();
    SkyTransform world = worldSource.packed();
    SkyTransform previous = previousSource.packed();
    SkyProperty *property = apCurrentPass->property;
    SkyMatrix *projected = 0;
    __m128 *rows = 0;
    __m128 *oldRows = 0;
    if (BSShader_pCurrentVertexShader->slots[0x68] != 255)
        projected = reinterpret_cast<SkyMatrix *>(vertex->data + BSShader_pCurrentVertexShader->slots[0x68]);
    if (BSShader_pCurrentVertexShader->slots[0x69] != 255)
        rows = reinterpret_cast<__m128 *>(vertex->data + BSShader_pCurrentVertexShader->slots[0x69]);
    if (BSShader_pCurrentVertexShader->slots[0x6d] != 255)
        oldRows = reinterpret_cast<__m128 *>(vertex->data + BSShader_pCurrentVertexShader->slots[0x6d]);
    SkyMatrix relative = world.relativeTo(currentState().origin);
    storeProjected(projected, relative, currentState());
    if (rows)
        relative.storeTransposed3(rows);
    if (oldRows)
        previous.relativeTo(currentState().previousOrigin).storeTransposed3(oldRows);
    unsigned char eyeSlot = BSShader_pCurrentVertexShader->slots[0x6b];
    if (eyeSlot != 255) {
        float *eye = vertex->data + eyeSlot;
        const __m128 &origin = currentState().origin;
        __m128 diff = _mm_sub_ps(BSShaderManager_GetCurrentAccumulator()->position, origin);
        eye[0] = diff.m128_f32[0];
        eye[1] = diff.m128_f32[1];
        eye[2] = diff.m128_f32[2];
    }
    int type = property->type;
    unsigned char paramsSlot = BSShader_pCurrentPixelShader->slots[0x58];
    if (paramsSlot != 255) {
        float *params = pixel->data + paramsSlot;
        if (property->type == 3) {
            params[0] = property->blendFactor;
            if (mode == 7 && !property->useBlend)
                params[0] = 1.0f - params[0];
            unsigned char slot = BSShader_pCurrentVertexShader->slots[0x6c];
            SkyOffset &offset = slot != 255 ? *reinterpret_cast<SkyOffset *>(vertex->data + slot) : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
            offset = BSSkyShader_pCloudTexCoordOffset[property->layer];
        }
        if (type != 6 && type != 1)
            params[1] = ImageSpaceManager_pInstance->scale;
        else
            params[1] = 0.0f;
    }
    unsigned char colorsSlot = BSShader_pCurrentVertexShader->slots[0x6a];
    if (colorsSlot != 255) {
        SkyColor *colors = reinterpret_cast<SkyColor *>(vertex->data + colorsSlot);
        switch (type) {
        case 0: case 1: case 3: case 5: case 6: case 7:
            colors[0] = property->color.linear();
            colors[1] = NiColorA_BLACK;
            colors[2] = NiColorA_BLACK;
            break;
        case 2:
            colors[0] = BSSkyShader_pSkyColor.linear();
            colors[1] = BSSkyShader_pSkyColor_1_r.linear();
            colors[2] = BSSkyShader_pSkyColor_2_r.linear();
            break;
        default:
            colors[0].r = 0.0f;
            colors[0].g = 0.0f;
            colors[0].b = 0.0f;
            colors[0].a = 1.0f;
            colors[1].r = 0.0f;
            colors[1].g = 0.0f;
            colors[1].b = 0.0f;
            colors[2].r = 0.0f;
            colors[2].g = 0.0f;
            colors[2].b = 0.0f;
            break;
        }
    }
    BSGraphics_CheckCurrentThread();
    if (vertex->buffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, vertex->buffer, 0);
    if (pixel->buffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, pixel->buffer, 0);
    BSGraphics_CheckCurrentThread();
    SkyState &bindings = currentState();
    if (vertex->buffer != bindings.vertexConstants) {
        BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1, &vertex->buffer);
        bindings.vertexConstants = vertex->buffer;
    }
    if (pixel->buffer != bindings.pixelConstants) {
        BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1, &pixel->buffer);
        bindings.pixelConstants = pixel->buffer;
    }
    bool applyPrimarySampler = false;
    switch (mode) {
    case 0: case 3:
        if (property->base)
            bindSkyTexture(0, property->base);
        else
            bindSkyTexture(0, BSGraphics_gState_pDefaultHeightMap_m_pObject);
        applyPrimarySampler = true;
        break;
    case 2: case 4: case 5: case 6: case 8: {
        if (property->base)
            bindSkyTexture(0, property->base);
        else
            bindSkyTexture(0, BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject);
        SkyState &state = currentState();
        if (state.addressMode[0] != 3) {
            state.addressMode[0] = 3;
            state.samplerDirty.set(0);
        }
        if (state.filterMode[0] != 1) {
            state.samplerDirty.set(0);
            state.filterMode[0] = 1;
        }
        if (mode == 6) {
            SkyTexture *texture = property->blend ? property->blend : property->base;
            if (texture) {
                bindSkyTexture(1, texture);
                BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 1, BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
            }
        }
        break;
    }
    case 7: {
        SkyTexture *texture = property->base;
        if (property->useBlend)
            texture = property->blend;
        if (texture)
            bindSkyTexture(0, texture);
        else
            bindSkyTexture(0, BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject);
        applyPrimarySampler = true;
        break;
    }
    default:
        finishSkyState(type);
        return;
    }
    if (applyPrimarySampler)
        BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 0, BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    finishSkyState(type);
}
}   // namespace ns_BSSkyShader_SetupGeometry

// @f4 0x14287bad0  bsshader/shaders/BSSkyShader.cpp:433
namespace ns_BSSkyShader_RestoreGeometry {
extern uint64_t volatile BSGraphics_pDefaultContext;
extern __declspec(thread) bool BSGraphics_pCurContext[];

static __forceinline void Help_1(__int64 v1001)
{
    if ((unsigned int)*(int*)(200 + (char*)(v1001)) != (int)0)
    {
        *(unsigned int*)((char*)(v1001)) |= (unsigned int)16;
        *(int*)((char*)(v1001) + 200u) = (unsigned int)((unsigned int)0);
    }
}

static __forceinline char Cond_1(int v1002)
{
    return v1002 != (unsigned int)0;
}

static inline void Help_2(__int64& v1001, __int64 v1007)
{
    v1001 = (__int64)(v1007 + (__int64)7024);
}

__int64 BSSkyShader_RestoreGeometry(__int64 self, __int64 apCurrentPass)
{
    __int64 v1007;
    __int64 v1001;
    v1001 = ((*(__int64*)((char*)((__int64)(apCurrentPass)) + 0x10)));
    unsigned int v1002 = (unsigned int)((*(int*)((char*)(v1001) + 168)));
    if (Cond_1(v1002))
    {
        if (v1002 != (unsigned int)0x6u)
        {
            return (__int64)((v1001));
        }
    }
    v1007 = (__int64)(((__int64)(*(__int64*)BSGraphics_pCurContext)));
    if (v1007 == (__int64)0)
    {
        v1007 = (__int64)BSGraphics_pDefaultContext;
    }
    Help_2(v1001, v1007);
    Help_1(v1001);
    return (__int64)((v1001));
}
}   // namespace ns_BSSkyShader_RestoreGeometry

// @f4 0x14287bb30  bsshader/shaders/BSSkyShader.cpp:453
namespace ns_BSSkyShader_GetTechniqueName {
int BSsprintf_char_uint64(char* buffer, size_t bufferSize, const char* format, ...);

class BSSkyShader {
public:
    virtual void GetTechniqueName(uint32_t techniqueID, char* buffer, uint32_t bufferSize);
};

// src: reasoned name from the technique name strings; stand-in class declaration
void BSSkyShader::GetTechniqueName(uint32_t auiTechniqueID, char* apBuffer, uint32_t auiBufferSize) {
    switch (auiTechniqueID) {
        case 0:
            BSsprintf_char_uint64(apBuffer, auiBufferSize, "BSSkySunOcclude");
            break;
        case 8:
            BSsprintf_char_uint64(apBuffer, auiBufferSize, "BSSkySunGlare");
            break;
        case 2:
            BSsprintf_char_uint64(apBuffer, auiBufferSize, "BSSkyMoonAndStarsMask");
            break;
        case 3:
            BSsprintf_char_uint64(apBuffer, auiBufferSize, "BSSkyStars");
            break;
        case 5:
            BSsprintf_char_uint64(apBuffer, auiBufferSize, "BSSkyClouds");
            break;
        case 6:
            BSsprintf_char_uint64(apBuffer, auiBufferSize, "BSSkyCloudsLerp");
            break;
        case 7:
            BSsprintf_char_uint64(apBuffer, auiBufferSize, "BSSkyCloudsFade");
            break;
        case 4:
            BSsprintf_char_uint64(apBuffer, auiBufferSize, "BSSkyTexture");
            break;
        case 1:
            BSsprintf_char_uint64(apBuffer, auiBufferSize, "BSSky");
            break;
    }
}
}   // namespace ns_BSSkyShader_GetTechniqueName

// @f4 0x14287bc30  bsshader/shaders/BSSkyShader.cpp:506
// src: PC_PDB_2019 0x14287bc30

extern volatile __int64 BSSkyShader_pCloudTexCoordOffset[32];


void BSSkyShader::ResetCloudTexcoordOffsets()
{
	for (int i = 0; i < 32; ++i)
	{
		BSSkyShader_pCloudTexCoordOffset[i] = 0;
	}
}

// @f4 0x14287bc60  bsshader/shaders/BSSkyShader.cpp:499
// Returns argument 1 unchanged.
int BSSkyShader_GetTechniqueID(int value) { return value; }

// @f4 0x14287bc70  bsshader/shaders/BSSkyShader.cpp:493
int BSSkyShader_GetTechniqueCount(void* self) { return 9; }

// @f4 0x14287bc80  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSSkyShader_lambda_d82c530f_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14287bc90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSSkyShader_lambda_d82c530f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSSkyShader_lambda_d82c530f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSSkyShader_lambda_d82c530f_operator_call

// @f4 0x14287bd20  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSSkyShader_lambda_fdbdf0e6_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x14287bd40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSSkyShader_lambda_fdbdf0e6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSSkyShader_lambda_fdbdf0e6_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSSkyShader_lambda_fdbdf0e6_helper_func_cdecl

// @f4 0x14287bd70
namespace ns_BSSkyShader_scalar_deleting_dtor {
extern const unsigned char BSSkyShader_vftable_NiRefObject[];
extern const unsigned char BSSkyShader_vftable_BSReloadShaderI[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void* BSSkyShader_pInstance;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence);

// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero);

// BSShader::~BSShader  // src: PDB 1.10.155
extern void BSShader_dtor(void* self);

struct BSSkyShader {
    const void* vftableNiRefObject;     // 0x00 // src: PDB 1.10.155
    char pad08[0x08];                   // 0x08
    const void* vftableBSReloadShaderI; // 0x10 // src: PDB 1.10.155
};

// BSSkyShader::`scalar deleting destructor'  // src: PDB 1.10.155
BSSkyShader* BSSkyShader_scalar_deleting_dtor(BSSkyShader* self, unsigned int flags)
{
    self->vftableNiRefObject = BSSkyShader_vftable_NiRefObject;
    self->vftableBSReloadShaderI = BSSkyShader_vftable_BSReloadShaderI;
    BSSkyShader_pInstance = nullptr;
    BSShader_dtor(self);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}
}   // namespace ns_BSSkyShader_scalar_deleting_dtor

// @f4 0x142b4deb0  bsshader/shaders/BSSkyShader.cpp:37
namespace ns_init_BSSkyShader_pSkyColor {
struct GlobalBlock {
  float f[12];
};

extern GlobalBlock BSSkyShader_pSkyColor;

void init_BSSkyShader_pSkyColor(void)
{
  BSSkyShader_pSkyColor.f[0] = 0.0f;
  BSSkyShader_pSkyColor.f[1] = 0.0f;
  BSSkyShader_pSkyColor.f[2] = 0.0f;
  BSSkyShader_pSkyColor.f[3] = 0.0f;
  BSSkyShader_pSkyColor.f[4] = 0.0f;
  BSSkyShader_pSkyColor.f[5] = 0.0f;
  BSSkyShader_pSkyColor.f[6] = 0.0f;
  BSSkyShader_pSkyColor.f[7] = 0.0f;
  BSSkyShader_pSkyColor.f[8] = 0.0f;
  BSSkyShader_pSkyColor.f[9] = 0.0f;
  BSSkyShader_pSkyColor.f[10] = 0.0f;
  BSSkyShader_pSkyColor.f[11] = 0.0f;
}
}   // namespace ns_init_BSSkyShader_pSkyColor
