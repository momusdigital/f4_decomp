// Functions of bsshader/shaders/BSWaterShader in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint2.h"
#include "NiPoint3A.h"
#include <string.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/NiColorA.h"
#include "enums/BSGraphics.h"

// @f4 0x14288bc50  bsshader/shaders/BSWaterShader.cpp:68
namespace ns_BSWaterShader_ctor {
extern "C" void BSShader_ctor(void* self, const char* name);
extern "C" void* BSWaterShader_vftable_NiRefObject;
extern "C" void* BSWaterShader_vftable_BSReloadShaderI;
extern "C" void* BSWaterShader_pInstance;

struct BSWaterShader {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
    uint32_t iShaderType;
};

extern "C" BSWaterShader* BSWaterShader_ctor(BSWaterShader* self)
{
    BSShader_ctor(self, "Water");
    self->vtable = &BSWaterShader_vftable_NiRefObject;
    self->iShaderType = 0xA;
    self->vtable10 = &BSWaterShader_vftable_BSReloadShaderI;
    BSWaterShader_pInstance = self;
    return self;
}
}   // namespace ns_BSWaterShader_ctor

// @f4 0x14288bcd0  bsshader/shaders/BSWaterShader.cpp:292
namespace ns_BSWaterShader_RestoreTechnique {
struct WaterRenderState {
    unsigned dirty, stageMasks[4], vertexViewsDirty;
    char pipelineData[0xa8 - 0x18];
    unsigned depthMode, stencilMode, stencilState, stencilReference;
    unsigned rasterState, cullMode, depthBias, rasterOptions;
    unsigned blendMode, blendOptions, writeMode;
    char textureState[0x3e0 - 0xd4];
    void *vertexViews[16];
};
struct WaterRenderContext {
    char rendererData[0x1b70];
    WaterRenderState state;
};
extern __declspec(thread) WaterRenderContext *BSGraphics_pCurContext;
extern WaterRenderContext *BSGraphics_pDefaultContext;

static inline WaterRenderState &currentState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline void clearTexture(unsigned slot) {
    WaterRenderState &state = currentState();
    if (state.vertexViews[slot]) {
        state.vertexViewsDirty |= 1u << slot;
        state.vertexViews[slot] = 0;
    }
}
static inline void resetBlend() {
    WaterRenderState &state = currentState();
    if (state.blendMode != 0) {
        state.dirty |= 16;
        state.blendMode = 0;
    }
}
static inline void resetWriteMode() {
    WaterRenderState &state = currentState();
    if (state.writeMode != 1) {
        state.dirty |= 16;
        state.writeMode = 1;
    }
}
static inline unsigned specularLights(unsigned pass) {
    unsigned mode = (pass >> 13) & 15;
    return mode < 8 ? mode : 0;
}
enum WaterPassFlags {
    Reflection = 4, Depth = 16, Va = 128, ScreenSpaceReflection = 512
};

struct BSWaterShader {
    char shaderState[0x114];
    unsigned technique;
    virtual void RestoreTechnique(unsigned pass);
};
extern void BSShader_EndTechnique(BSWaterShader *);

// src: RTTI BSWaterShader, slot 3 of BSShader
void BSWaterShader::RestoreTechnique(unsigned auiCurrentPass) {
    unsigned techniqueMode = (auiCurrentPass >> 13) & 15;
    WaterRenderState &raster = currentState();
    if (raster.cullMode != 1) {
        raster.dirty |= 8;
        raster.cullMode = 1;
    }
    WaterRenderState &stencil = currentState();
    if (stencil.stencilMode != 0 || stencil.stencilReference != 255) {
        stencil.dirty |= 4;
        stencil.stencilMode = 0;
        stencil.stencilReference = 255;
    }
    unsigned specular = specularLights(auiCurrentPass);
    if (specular != 0)
        resetBlend();
    if (techniqueMode == 12) {
        resetWriteMode();
        resetBlend();
    } else if (techniqueMode == 9 || techniqueMode == 10) {
        WaterRenderState &depth = currentState();
        if (depth.depthMode != 3) {
            depth.dirty |= 4;
            depth.depthMode = 3;
        }
    }
    if (technique & Reflection) {
        clearTexture(0);
        clearTexture(3);
        clearTexture(9);
        clearTexture(10);
    } else if (technique & ScreenSpaceReflection) {
        resetBlend();
        resetWriteMode();
    }
    bool clearDepthTexture = !(auiCurrentPass & Reflection) && (auiCurrentPass & ScreenSpaceReflection);
    if (((technique & Depth) && (technique & ~static_cast<unsigned>(Va))) || clearDepthTexture)
        clearTexture(7);
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSWaterShader_RestoreTechnique

// @f4 0x14288c020  bsshader/shaders/BSWaterShader.cpp:125
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSWaterShader_SetupTechnique {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

extern "C" float __cdecl powf(float, float);

struct NiColor {
    float r, g, b;
    NiColor Linearize() const {
        NiColor result;
        result.r = powf(r, 2.2f);
        result.g = powf(g, 2.2f);
        result.b = powf(b, 2.2f);
        return result;
    }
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


struct ClipVolume {
    NiPoint3 kMin;
    NiPoint3 kMax;
};

struct WaterRenderState {
    unsigned dirty, stageMasks[4], vertexViewsDirty;
    char pipelineData[0xa8 - 0x18];
    unsigned depthMode, stencilMode, stencilState, stencilReference;
    unsigned rasterState, cullMode, depthBias, rasterOptions;
    unsigned blendMode, blendOptions, writeMode;
    char textureState[0x620 - 0xd4];
    void *vertexConstants;
    void *otherVertexConstants[2];
    void *pixelConstants;
    char bufferState[0x6b0 - 0x640];
    NiPoint3 posAdjust;
    char cameraState[0x720 - 0x6bc];
    __m128 viewMat[3];
};
struct WaterRenderContext {
    char rendererData[0x1b70];
    WaterRenderState state;
};

struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
    void *baseMethods[7];
    BindBuffers VSSetConstantBuffers;
    void *drawMethods[7];
    void (*Unmap)(DeviceContext *, void *, unsigned);
    BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
    DeviceMethods *methods;
};

struct WaterLayout {
    unsigned char shaderData[0x58];
    unsigned char offsets[0x20];
};
namespace BSGraphics {
class ConstantGroup {
  public:
    void *buffer;
    float *data;
};

class PixelShader : public WaterLayout {};
class VertexShader : public WaterLayout {};
enum ConstantGroupLevel { Technique = 0 };
class Renderer {
  public:
    void ClearPixelShader();
    ConstantGroup *GetShaderConstantGroup(PixelShader *apShader, ConstantGroupLevel aeLevel);
    ConstantGroup *GetShaderConstantGroup(VertexShader *apShader, ConstantGroupLevel aeLevel);
};
}
using BSGraphics::ConstantGroup;

struct SunLight {
    char lightData[0x12c];
    NiColor diffuse;
    char fadeData[0x144 - 0x138];
    float fade;
    char shadowData[0x170 - 0x148];
    NiPoint3 direction;
};
struct SunHolder {
    char holderData[0xb8];
    SunLight *light;
};
struct ShadowSceneState {
    char sceneData[0x1f8];
    SunHolder *sun;
};

namespace BSGraphics {
class RenderTargetManager {
  public:
    unsigned int QCurrentRenderTargetWidth() const;
    unsigned int QCurrentRenderTargetHeight() const;
};
void CheckCurrentThread();
}
using BSGraphics::Renderer;
using BSGraphics::RenderTargetManager;
extern Renderer BSGraphics_gRenderer;
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern WaterRenderContext *BSGraphics_pDefaultContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern __declspec(thread) WaterRenderContext *BSGraphics_pCurContext;
extern BSGraphics::VertexShader *BSShader_pCurrentVertexShader;
extern BSGraphics::PixelShader *BSShader_pCurrentPixelShader;
extern ShadowSceneState *BSShaderManager_St;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern float BSImagespaceShaderLensFlare_SunColor_a;
extern float BSWaterShader_DirectionalFogPower, fWaterBlurRatio_uValue_str, fSSLRAngleThreshold_uValue_str;
extern NiColorA BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[];
extern NiPoint3 BSShaderManager_St_ClipVolume_0_x, BSShaderManager_St_ClipVolume_1_x;

namespace BSWaterShaderMacros {
unsigned int GetVertexShaderID(unsigned int auiID);
unsigned int GetPixelShaderID(unsigned int auiID);
}

static __forceinline WaterRenderState &currentState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static __forceinline void setCullMode(unsigned mode) {
    WaterRenderState &state = currentState();
    if (state.cullMode != mode) {
        state.dirty |= 8;
        state.cullMode = mode;
    }
}
static __forceinline void setBlendMode(unsigned mode) {
    WaterRenderState &state = currentState();
    if (state.blendMode != mode) {
        state.dirty |= 16;
        state.blendMode = mode;
    }
}
static __forceinline void setWriteMode(unsigned mode) {
    WaterRenderState &state = currentState();
    if (state.writeMode != mode) {
        state.dirty |= 16;
        state.writeMode = mode;
    }
}
static __forceinline void setDepthMode(unsigned mode) {
    WaterRenderState &state = currentState();
    if (state.depthMode != mode) {
        state.dirty |= 4;
        state.depthMode = mode;
    }
}
static __forceinline void setStencil(unsigned mode, unsigned reference) {
    WaterRenderState &state = currentState();
    if (state.stencilMode != mode || state.stencilReference != reference) {
        state.dirty |= 4;
        state.stencilMode = mode;
        state.stencilReference = reference;
    }
}
static __forceinline unsigned specularLights(unsigned pass) {
    unsigned mode = (pass >> 13) & 15;
    return mode < 8 ? mode : 0;
}
static __forceinline void flushVertexConstants(ConstantGroup *group) {
    BSGraphics::CheckCurrentThread();
    if (group->buffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group->buffer, 0);
    BSGraphics::CheckCurrentThread();
    WaterRenderState &state = currentState();
    if (group->buffer != state.vertexConstants) {
        BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 0, 1, &group->buffer);
        state.vertexConstants = group->buffer;
    }
}
static __forceinline void flushPixelConstants(ConstantGroup *group) {
    BSGraphics::CheckCurrentThread();
    if (group->buffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group->buffer, 0);
    BSGraphics::CheckCurrentThread();
    WaterRenderState &state = currentState();
    if (group->buffer != state.pixelConstants) {
        BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 0, 1, &group->buffer);
        state.pixelConstants = group->buffer;
    }
}

enum WaterPassFlags {
    Reflection = 4,
    ScreenSpaceReflection = 0x200,
    Vertices = 0x400,
    DepthOnly = 0x800,
    DepthPixel = 0x1000
};

class BSShader {
  public:
    virtual bool SetupTechnique(unsigned int auiCurrentPass);

  protected:
    bool BeginTechnique(unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
    char shaderState[0x110];
};
class BSWaterShader : public BSShader {
  public:
    unsigned int uiCurrentDecl;
    unsigned int uiCurrentTechniqueID;
    virtual bool SetupTechnique(unsigned int auiCurrentPass);
};

// src: PC_PDB_2019 0x14288c020
bool BSWaterShader::SetupTechnique(unsigned int auiCurrentPass) {
    unsigned vertexShader = BSWaterShaderMacros::GetVertexShaderID(auiCurrentPass);
    unsigned pixelShader = BSWaterShaderMacros::GetPixelShaderID(auiCurrentPass);
    bool result = BeginTechnique(vertexShader, 0, 0, pixelShader);
    if (result) {
        bool vertexOnly = false;
        bool usePixel = true;
        uiCurrentTechniqueID = auiCurrentPass;
        unsigned mode = (auiCurrentPass >> 13) & 15;
        bool screenSpace;
        setCullMode(0);
        setBlendMode(0);
        if (specularLights(auiCurrentPass) != 0)
            setBlendMode(2);
        if (mode == 12) {
            setWriteMode(1);
            setBlendMode(1);
        }
        if (!(auiCurrentPass & Reflection) && (auiCurrentPass & ScreenSpaceReflection)) {
            screenSpace = true;
            setBlendMode(0);
            setWriteMode(2);
            setStencil(1, 1);
            setDepthMode(1);
        } else {
            screenSpace = false;
        }
        if (auiCurrentPass & DepthOnly) {
            setDepthMode(3);
            if (!(auiCurrentPass & DepthPixel)) {
                BSGraphics_gRenderer.ClearPixelShader();
                usePixel = false;
            }
        } else {
            setDepthMode(1);
            if (!screenSpace)
                setStencil(0, 255);
        }
        if (mode == 9 || mode == 10)
            vertexOnly = true;
        if (usePixel && !vertexOnly) {
            ConstantGroup *pixel = BSGraphics_gRenderer.GetShaderConstantGroup(BSShader_pCurrentPixelShader, BSGraphics::Technique);
            unsigned char slot = BSShader_pCurrentPixelShader->offsets[23];
            if (slot != 255) {
                // The mapped constant slot is separate from the renderer globals.
                float *__restrict sizes = pixel->data + slot;
                sizes[0] = 1.0f / (float)BSGraphics_gRenderTargetManager.QCurrentRenderTargetWidth();
                sizes[1] = 1.0f / (float)BSGraphics_gRenderTargetManager.QCurrentRenderTargetHeight();
                sizes[2] = 1.0f / BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
                sizes[3] = 1.0f / BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
            }
            slot = BSShader_pCurrentPixelShader->offsets[13];
            if (slot != 255) {
                SunLight *sun = BSShaderManager_St->sun->light;
                __declspec(align(16)) NiPoint3A vect(
                    NiPoint3(-sun->direction.x, -sun->direction.y, -sun->direction.z));
                __m128 v = _mm_load_ps(&vect.x);
                float *direction = pixel->data + slot;
                WaterRenderState &state = currentState();
                __m128 view = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0), state.viewMat[0]),
                                                    _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), state.viewMat[1])),
                                         _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), state.viewMat[2]));
                _mm_store_ss(&direction[0], view);
                _mm_store_ss(&direction[1], _mm_shuffle_ps(view, view, 0x55));
                _mm_store_ss(&direction[2], _mm_shuffle_ps(view, view, 0xaa));
                direction[3] = BSImagespaceShaderLensFlare_SunColor_a;

                slot = BSShader_pCurrentPixelShader->offsets[14];
                NiColorA &color = slot != 255 ? *reinterpret_cast<NiColorA *>(pixel->data + slot) : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
                float dimmer = sun->fade;
                NiColor kcolor = sun->diffuse.Linearize() * dimmer;
                color.r = kcolor.r;
                color.g = kcolor.g;
                color.b = kcolor.b;
                color.a = BSWaterShader_DirectionalFogPower;
            }
            slot = BSShader_pCurrentPixelShader->offsets[24];
            if (slot != 255) {
                NiPoint2 *params = reinterpret_cast<NiPoint2 *>(pixel->data + slot);
                if (params) {
                    params->x = fWaterBlurRatio_uValue_str;
                    params->y = fSSLRAngleThreshold_uValue_str;
                }
            }
            if (auiCurrentPass & Vertices) {
                ConstantGroup *vertex =
                    BSGraphics_gRenderer.GetShaderConstantGroup(BSShader_pCurrentVertexShader, BSGraphics::Technique);
                WaterRenderState &state = currentState();
                slot = BSShader_pCurrentVertexShader->offsets[23];
                float *volume = slot != 255 ? vertex->data + slot : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
                ClipVolume adjustedClipVolume;
                adjustedClipVolume.kMin = BSShaderManager_St_ClipVolume_0_x - state.posAdjust;
                adjustedClipVolume.kMax = BSShaderManager_St_ClipVolume_1_x * 1.5f;
                memcpy_s(volume, sizeof(NiPoint3), &adjustedClipVolume.kMin, sizeof(NiPoint3));
                memcpy_s(volume + 4, sizeof(NiPoint3), &adjustedClipVolume.kMax, sizeof(NiPoint3));
                flushVertexConstants(vertex);
            }
            flushPixelConstants(pixel);
        }
    }
    return result;
}
}   // namespace ns_BSWaterShader_SetupTechnique
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14288c850  bsshader/shaders/BSWaterShader.cpp:353
namespace ns_BSWaterShader_SetupMaterial {
struct NiColorA {
    float r, g, b, a;

    NiColorA operator*(const NiColorA &other) const {
        NiColorA result = *this;
        result.r *= other.r;
        result.g *= other.g;
        result.b *= other.b;
        result.a *= other.a;
        return result;
    }
};

struct BSShaderMaterial {
    char materialState[0x58];
};
struct BSWaterShaderMaterial : BSShaderMaterial {
    NiColorA shallow, deep, reflection, alternateShallow, refraction, specular;
    NiColorA surface, waveParameters[4], textureParameters[3], depthParameters;
};
struct BSWaterShader {
    char shaderState[0x11c];
    unsigned technique;
    void SetupMaterial(const BSShaderMaterial *material);
};
struct WaterLayout {
    unsigned char shaderData[0x58];
    unsigned char offsets[0x18];
};
struct ConstantGroup {
    void *buffer;
    float *data;
    NiColorA &at(unsigned char offset) {
        return *reinterpret_cast<NiColorA *>(data + offset);
    }
};
struct MappedResource {
    void *data;
    unsigned rowPitch, depthPitch;
};
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
    void *baseMethods[7];
    BindBuffers VSSetConstantBuffers;
    void *drawMethods[6];
    long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned, MappedResource *);
    void (*Unmap)(DeviceContext *, void *, unsigned);
    BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
    DeviceMethods *methods;
};
struct WaterBindings {
    char pipelineState[0x628];
    void *vertex;
    void *otherVertexBuffers[2];
    void *pixel;
};
struct WaterRenderer {
    char rendererData[0x1b70];
    WaterBindings bindings;
};
struct ShaderManager;
extern ShaderManager BSGraphics_gRenderer;
extern WaterRenderer *BSGraphics_pDefaultContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern __declspec(thread) WaterRenderer *BSGraphics_pCurContext;
extern WaterLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern NiColorA BSGraphics_Renderer_GetShaderConstantPointer_tmp_2, BSWaterShaderProperty_WaterColorMult;
extern NiColorA BSWaterShader_HorizonSkyColor, BSWaterShader_LowerSkyColor, BSWaterShader_UpperSkyColor, BSWaterShader_WorldSpaceDeepWaterColor;
extern bool BSWaterShader_bUnderWater;
extern void BSGraphics_CheckCurrentThread();
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_VertexShader(WaterRenderer *, WaterLayout *, unsigned);
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(ShaderManager *, WaterLayout *, unsigned);
extern void BSGraphics_Renderer_FlushConstantGroup(ShaderManager *, ConstantGroup *, ConstantGroup *);

static inline WaterBindings &currentBindings() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->bindings : BSGraphics_pDefaultContext->bindings;
}
static inline void copyConstant(ConstantGroup &group, unsigned char slot, const NiColorA &value) {
    if (slot != 255)
        group.at(slot) = value;
}

// src: RTTI BSWaterShader, slot 4 of BSShader
void BSWaterShader::SetupMaterial(const BSShaderMaterial *apMaterial) {
    const BSWaterShaderMaterial &water = *static_cast<const BSWaterShaderMaterial *>(apMaterial);
    unsigned mode = (technique >> 13) & 15;
    bool vertexOnly = false;
    bool usePixel = true;
    if ((technique & (1u << 11)) && !(technique & (1u << 12)))
        usePixel = false;
    if (mode == 9 || mode == 10)
        vertexOnly = true;
    WaterLayout *layout = BSShader_pCurrentVertexShader;
    BSGraphics_CheckCurrentThread();
    ConstantGroup &vertex = *BSGraphics_Context_GetConstantBuffer_VertexShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    if (vertex.buffer) {
        MappedResource mapped;
        BSGraphics_pContext->methods->Map(BSGraphics_pContext, vertex.buffer, 0, 4, 0, &mapped);
        vertex.data = static_cast<float *>(mapped.data);
    }
    ConstantGroup *pixel = 0;
    if (usePixel)
        pixel = BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    if (!vertexOnly) {
        if (mode != 12) {
            copyConstant(vertex, BSShader_pCurrentVertexShader->offsets[20], water.textureParameters[0]);
            copyConstant(vertex, BSShader_pCurrentVertexShader->offsets[21], water.textureParameters[1]);
            copyConstant(vertex, BSShader_pCurrentVertexShader->offsets[22], water.textureParameters[2]);
            if (BSShader_pCurrentPixelShader->offsets[5] != 255 && BSShader_pCurrentPixelShader->offsets[6] != 255 && usePixel) {
                unsigned char second = BSShader_pCurrentPixelShader->offsets[5];
                unsigned char third = BSShader_pCurrentPixelShader->offsets[6];
                unsigned char first = BSShader_pCurrentPixelShader->offsets[4];
                NiColorA &lo = first != 255 ? pixel->at(first) : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
                NiColorA &mid = pixel->at(second);
                NiColorA &hi = pixel->at(third);
                if (technique & 32) {
                    lo = water.reflection * BSWaterShaderProperty_WaterColorMult;
                    mid = water.reflection * BSWaterShaderProperty_WaterColorMult;
                    hi = water.reflection * BSWaterShaderProperty_WaterColorMult;
                } else {
                    lo = BSWaterShader_HorizonSkyColor;
                    mid = BSWaterShader_LowerSkyColor;
                    hi = BSWaterShader_UpperSkyColor;
                }
            }
            unsigned char slot = BSShader_pCurrentPixelShader->offsets[12];
            if (slot != 255 && usePixel)
                pixel->at(slot) = water.surface;
            slot = BSShader_pCurrentPixelShader->offsets[22];
            if (slot != 255 && usePixel)
                pixel->at(slot) = water.depthParameters;
        }
        if (usePixel) {
            copyConstant(*pixel, BSShader_pCurrentPixelShader->offsets[18], water.waveParameters[0]);
            copyConstant(*pixel, BSShader_pCurrentPixelShader->offsets[19], water.waveParameters[1]);
            copyConstant(*pixel, BSShader_pCurrentPixelShader->offsets[20], water.waveParameters[2]);
            copyConstant(*pixel, BSShader_pCurrentPixelShader->offsets[21], water.waveParameters[3]);
            unsigned char slot = BSShader_pCurrentPixelShader->offsets[1];
            if (slot != 255) {
                NiColorA &color = pixel->at(slot);
                if (BSWaterShader_bUnderWater)
                    color = water.alternateShallow * BSWaterShaderProperty_WaterColorMult;
                else
                    color = water.shallow * BSWaterShaderProperty_WaterColorMult;
            }
            slot = BSShader_pCurrentPixelShader->offsets[2];
            if (slot != 255)
                pixel->at(slot) = water.deep * BSWaterShaderProperty_WaterColorMult;
            slot = BSShader_pCurrentPixelShader->offsets[3];
            if (slot != 255)
                pixel->at(slot) = BSWaterShader_WorldSpaceDeepWaterColor * BSWaterShaderProperty_WaterColorMult;
            slot = BSShader_pCurrentPixelShader->offsets[7];
            if (slot != 255)
                pixel->at(slot) = water.refraction * BSWaterShaderProperty_WaterColorMult;
            slot = BSShader_pCurrentPixelShader->offsets[8];
            if (slot != 255)
                pixel->at(slot) = water.specular * BSWaterShaderProperty_WaterColorMult;
        }
    }
    if (usePixel && !vertexOnly) {
        BSGraphics_Renderer_FlushConstantGroup(&BSGraphics_gRenderer, &vertex, pixel);
        BSGraphics_CheckCurrentThread();
        WaterBindings &state = currentBindings();
        if (vertex.buffer != state.vertex) {
            BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 1, 1, &vertex.buffer);
            state.vertex = vertex.buffer;
        }
        if (pixel->buffer != state.pixel) {
            BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 1, 1, &pixel->buffer);
            state.pixel = pixel->buffer;
        }
    } else {
        BSGraphics_CheckCurrentThread();
        if (vertex.buffer)
            BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, vertex.buffer, 0);
        BSGraphics_CheckCurrentThread();
        WaterBindings &state = currentBindings();
        if (vertex.buffer != state.vertex) {
            BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 1, 1, &vertex.buffer);
            state.vertex = vertex.buffer;
        }
    }
}
}   // namespace ns_BSWaterShader_SetupMaterial

// @f4 0x14288d0f0  bsshader/shaders/BSWaterShader.cpp:503
namespace ns_BSWaterShader_RestoreMaterial {
class BSShaderMaterial;

class BSWaterShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSWaterShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSWaterShader_RestoreMaterial

// @f4 0x14288e5e0  bsshader/shaders/BSWaterShader.cpp:822
namespace ns_BSWaterShader_RestoreGeometry {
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

    void ClearViewAndSlot(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            Dirty() |= 1;
            View(slot) = 0;
            ViewSlotSet() = 0;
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

struct BSRenderPass {
    uint32_t& Flags() { return RenderField<uint32_t>(this, 0x48); }
};

struct BSWaterShader {
    uint32_t& Options() { return RenderField<uint32_t>(this, 0x11c); }
    void RestoreGeometry(BSRenderPass* pass);
};

void BSWaterShader::RestoreGeometry(BSRenderPass* apCurrentPass)
{
    uint32_t flags = apCurrentPass->Flags();
    uint32_t options = Options();
    uint32_t mode = (flags >> 13) & 0xf;
    if ((flags & 0x40) && mode == 9)
        StateOf(BSGraphics_pCurContext).SetBlendMode(3);
    if ((options & 0x90) || (mode - 9) <= 1)
        StateOf(BSGraphics_pCurContext).ClearViewAndSlot(7);
    if ((options >> 9) & 1)
        StateOf(BSGraphics_pCurContext).ClearViewAndSlot(8);
}
}   // namespace ns_BSWaterShader_RestoreGeometry

// @f4 0x14288e6f0  bsshader/shaders/BSWaterShader.cpp:853
namespace ns_BSWaterShader_GetTechniqueName {
// src: PC_PDB_2019 0x14288e6f0

class BSWaterShader {
public:
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char* apBuffer, unsigned int auiBufferSize);
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

void BSWaterShader::GetTechniqueName(unsigned int auiTechniqueID, char* apBuffer, unsigned int auiBufferSize)
{
    FormatTextBuffer(apBuffer, auiBufferSize, "BSWater");

    if (auiTechniqueID & 0x1)
        strcat_s(apBuffer, auiBufferSize, "Vc");
    if (auiTechniqueID & 0x2)
        strcat_s(apBuffer, auiBufferSize, "NTex");
    if (auiTechniqueID & 0x80)
        strcat_s(apBuffer, auiBufferSize, "Va");
    if (auiTechniqueID & 0x20)
        strcat_s(apBuffer, auiBufferSize, "Int");
    if (auiTechniqueID & 0x40)
        strcat_s(apBuffer, auiBufferSize, "Disp");
    if (auiTechniqueID & 0x4) {
        if (auiTechniqueID & 0x100)
            strcat_s(apBuffer, auiBufferSize, "Cube");
        else
            strcat_s(apBuffer, auiBufferSize, "Refl");
        if (auiTechniqueID & 0x200)
            strcat_s(apBuffer, auiBufferSize, "SSLR");
    }
    if (auiTechniqueID & 0x8)
        strcat_s(apBuffer, auiBufferSize, "Refr");
    if (auiTechniqueID & 0x10)
        strcat_s(apBuffer, auiBufferSize, "Dpth");
    if (auiTechniqueID & 0x1000)
        strcat_s(apBuffer, auiBufferSize, "Underwater");

    unsigned int uiSpecular = (auiTechniqueID >> 13) & 0xF;
    unsigned int uiSpec = uiSpecular < 8 ? uiSpecular : 0;
    if (uiSpec) {
        strcat_s(apBuffer, auiBufferSize, "Specular");
    } else {
        switch (uiSpecular) {
        case 8: strcat_s(apBuffer, auiBufferSize, "LOD"); break;
        case 9: strcat_s(apBuffer, auiBufferSize, "Stencil"); break;
        case 10: strcat_s(apBuffer, auiBufferSize, "StencilDisp"); break;
        case 11: strcat_s(apBuffer, auiBufferSize, "Simple"); break;
        }
    }
}
}   // namespace ns_BSWaterShader_GetTechniqueName

// @f4 0x14288e8a0  bsshader/shaders/BSWaterShader.cpp:940
namespace ns_BSWaterShader_GeometrySetupConstantWorldViewProj {
namespace DirectX {
struct XMMATRIX {
    __m128 r[4];
    XMMATRIX() {}
    XMMATRIX& operator=(const XMMATRIX& M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};
XMMATRIX XMMatrixMultiplyTranspose(XMMATRIX const& M1, XMMATRIX const& M2);
}

class NiTransform {
public:
    __m128 m_Rotate[3];
    __m128 m_TranslateAndScale;
};

namespace BSGraphics {
class ConstantGroup {
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

struct ShaderConstantOffsets {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint8_t worldViewProjOffset;
};

struct RenderState {
    uint8_t unk00[0x6b0];
    __m128 cameraPos;
    uint8_t unk6c0[0xe0];
    DirectX::XMMATRIX viewProj;
};

struct GraphicsContext {
    uint8_t unk00[0x1b70];
    RenderState state;
};

extern ShaderConstantOffsets* BSShader_pCurrentVertexShader;
extern DirectX::XMMATRIX BSGraphics_Renderer_GetShaderConstantPointer_tmp;
extern GraphicsContext* BSGraphics_pDefaultContext;
extern __declspec(thread) GraphicsContext* BSGraphics_pCurContext;

inline RenderState& GetRenderState() {
    GraphicsContext* pCtx = BSGraphics_pCurContext;
    return pCtx ? pCtx->state : BSGraphics_pDefaultContext->state;
}

class BSWaterShader {
protected:
    void GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld);
};

// src: PC_PDB_2019 0x14288e8a0
void BSWaterShader::GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld) {
    uint8_t offset = BSShader_pCurrentVertexShader->worldViewProjOffset;
    DirectX::XMMATRIX* pDest;
    if (offset != 0xFF) {
        pDest = reinterpret_cast<DirectX::XMMATRIX*>(apPerGeometryVS->pData + offset);
    } else {
        pDest = &BSGraphics_Renderer_GetShaderConstantPointer_tmp;
    }

    __m128 transAndScale = aWorld.m_TranslateAndScale;
    const __m128& camPos = GetRenderState().cameraPos;
    __m128 scale = _mm_shuffle_ps(transAndScale, transAndScale, 0xFF);
    __m128 relPos = _mm_sub_ps(transAndScale, camPos);
    __m128 one = _mm_set1_ps(1.0f);
    relPos = _mm_shuffle_ps(relPos, relPos, 0x27);
    relPos = _mm_move_ss(relPos, one);
    relPos = _mm_shuffle_ps(relPos, relPos, 0x27);

    DirectX::XMMATRIX world;
    world.r[1] = _mm_mul_ps(aWorld.m_Rotate[1], scale);
    world.r[0] = _mm_mul_ps(aWorld.m_Rotate[0], scale);
    world.r[3] = relPos;
    world.r[2] = _mm_mul_ps(aWorld.m_Rotate[2], scale);

    *pDest = DirectX::XMMatrixMultiplyTranspose(world, GetRenderState().viewProj);
}
}   // namespace ns_BSWaterShader_GeometrySetupConstantWorldViewProj

// @f4 0x14288e9b0  bsshader/shaders/BSWaterShader.cpp:953
namespace ns_BSWaterShader_GeometrySetupConstantTextureProj {
struct ID3D11Buffer;

namespace DirectX {
struct __declspec(align(16)) XMMATRIX {
    __m128 r[4];

    XMMATRIX() {}

    XMMATRIX(__m128 row0, __m128 row1, __m128 row2, const __m128& row3) {
        r[0] = row0;
        r[1] = row1;
        r[2] = row2;
        r[3] = row3;
    }

    XMMATRIX& operator=(const XMMATRIX& matrix) {
        r[0] = matrix.r[0];
        r[1] = matrix.r[1];
        r[2] = matrix.r[2];
        r[3] = matrix.r[3];
        return *this;
    }
};

XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX& left, const XMMATRIX& right);
}

class NiTransform {
public:
    __m128 rotation[3];
    __m128 translationAndScale;
};

namespace BSGraphics {
class ConstantGroup {
public:
    float* GetConstant(unsigned char offset) const { return data + offset; }

private:
    ID3D11Buffer* buffer;
    float* data;
};

struct PixelShader {
    unsigned char stateBeforeConstantOffsets[0x58];
    unsigned char textureProjectionOffset;
};

struct RendererShadowState {
    unsigned char stateBeforePositionAdjust[0x6b0];
    __m128 positionAdjust;
    unsigned char stateBeforeTextureProjection[0xe0];
    DirectX::XMMATRIX textureProjection;
};

struct RendererContext {
    unsigned char stateBeforeShadowState[0x1b70];
    RendererShadowState shadowState;
};
}

extern "C" {
extern BSGraphics::PixelShader* BSShader_pCurrentPixelShader;
extern BSGraphics::RendererContext* BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::RendererContext* BSGraphics_pCurContext;
extern DirectX::XMMATRIX BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
extern const __m128 DirectX_g_XMOne;
}

class BSWaterShader {
protected:
    void GeometrySetupConstantTextureProj(BSGraphics::ConstantGroup* constants, const NiTransform& world);
};

static inline BSGraphics::RendererShadowState& GetShadowState()
{
    BSGraphics::RendererContext* context = BSGraphics_pCurContext;
    return context ? context->shadowState : BSGraphics_pDefaultContext->shadowState;
}

// src: PC_PDB_2019 0x14288e9b0
void BSWaterShader::GeometrySetupConstantTextureProj(BSGraphics::ConstantGroup* apPerGeometryPS,
                                                      const NiTransform& aWorld)
{
    const unsigned char offset = BSShader_pCurrentPixelShader->textureProjectionOffset;
    DirectX::XMMATRIX* destination = offset != 0xff
        ? reinterpret_cast<DirectX::XMMATRIX*>(apPerGeometryPS->GetConstant(offset)) : &BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;

    const __m128 translation = aWorld.translationAndScale;
    const __m128& positionAdjust = GetShadowState().positionAdjust;
    const __m128 scale = _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
    __m128 relativeTranslation = _mm_sub_ps(translation, positionAdjust);
    relativeTranslation = _mm_shuffle_ps(relativeTranslation, relativeTranslation, _MM_SHUFFLE(0, 2, 1, 3));
    relativeTranslation = _mm_move_ss(relativeTranslation, DirectX_g_XMOne);
    relativeTranslation = _mm_shuffle_ps(relativeTranslation, relativeTranslation, _MM_SHUFFLE(0, 2, 1, 3));
    DirectX::XMMATRIX world;
    world.r[1] = _mm_mul_ps(aWorld.rotation[1], scale);
    world.r[0] = _mm_mul_ps(aWorld.rotation[0], scale);
    world.r[3] = relativeTranslation;
    world.r[2] = _mm_mul_ps(aWorld.rotation[2], scale);
    *destination = DirectX::XMMatrixMultiplyTranspose(world, GetShadowState().textureProjection);
}
}   // namespace ns_BSWaterShader_GeometrySetupConstantTextureProj

// @f4 0x14288eac0  bsshader/shaders/BSWaterShader.cpp:966
namespace DirectX
{
    struct XMVECTORF32
    {
        union
        {
            float f[4];
            __m128 v;
        };
    };

    struct XMMATRIX
    {
        __m128 r[4];
    };

    inline XMMATRIX XMMatrixTranspose(const XMMATRIX& M)
    {
        __m128 vTemp1 = _mm_shuffle_ps(M.r[0], M.r[1], _MM_SHUFFLE(1, 0, 1, 0));
        __m128 vTemp3 = _mm_shuffle_ps(M.r[0], M.r[1], _MM_SHUFFLE(3, 2, 3, 2));
        __m128 vTemp2 = _mm_shuffle_ps(M.r[2], M.r[3], _MM_SHUFFLE(1, 0, 1, 0));
        __m128 vTemp4 = _mm_shuffle_ps(M.r[2], M.r[3], _MM_SHUFFLE(3, 2, 3, 2));

        XMMATRIX mResult;
        mResult.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
        mResult.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
        mResult.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
        mResult.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));
        return mResult;
    }

    extern const XMVECTORF32 g_XMOne;
}

namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        void* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    struct CameraStateData
    {
        uint8_t m_kData[0x6b0];
        __m128 m_vWorldOffset;
    };

    struct RenderTargetState
    {
        uint8_t m_kData[0x1b70];
        CameraStateData m_kCameraState;
    };
}

struct ShaderTechniqueDesc
{
    uint8_t m_kPad[0x69];
    uint8_t m_ucWorldOffset;
};

extern "C" ShaderTechniqueDesc* BSShader_pCurrentVertexShader;
extern "C" __m128 BSGraphics_Renderer_GetShaderConstantPointer_tmp[3];
extern "C" __declspec(thread) BSGraphics::RenderTargetState* BSGraphics_pCurContext;
extern "C" BSGraphics::RenderTargetState* BSGraphics_pDefaultContext;

class NiTransform
{
public:
    __m128 m_RotateRow0;
    __m128 m_RotateRow1;
    __m128 m_RotateRow2;
    __m128 m_TranslateAndScale;
};

class BSWaterShader
{
protected:
    void GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld);
};

static inline BSGraphics::CameraStateData* GetCameraState()
{
    BSGraphics::RenderTargetState* pState = BSGraphics_pCurContext;
    if (pState)
        return &pState->m_kCameraState;
    return &BSGraphics_pDefaultContext->m_kCameraState;
}

// src: PC_PDB_2019 0x14288eac0
void BSWaterShader::GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld)
{
    uint8_t ucOffset = BSShader_pCurrentVertexShader->m_ucWorldOffset;
    __m128* pDest;
    if (ucOffset != 0xff)
        pDest = reinterpret_cast<__m128*>(apPerGeometryVS->pData + ucOffset);
    else
        pDest = BSGraphics_Renderer_GetShaderConstantPointer_tmp;

    __m128 vTransScale = aWorld.m_TranslateAndScale;
    BSGraphics::CameraStateData* pCam = GetCameraState();

    __m128 vScale = _mm_shuffle_ps(vTransScale, vTransScale, 0xff);
    __m128 vTrans = _mm_sub_ps(vTransScale, pCam->m_vWorldOffset);
    vTrans = _mm_shuffle_ps(vTrans, vTrans, 0x27);
    vTrans = _mm_move_ss(vTrans, DirectX::g_XMOne.v);
    vTrans = _mm_shuffle_ps(vTrans, vTrans, 0x27);

    DirectX::XMMATRIX mWorld;
    mWorld.r[0] = _mm_mul_ps(aWorld.m_RotateRow0, vScale);
    mWorld.r[1] = _mm_mul_ps(aWorld.m_RotateRow1, vScale);
    mWorld.r[2] = _mm_mul_ps(aWorld.m_RotateRow2, vScale);
    mWorld.r[3] = vTrans;

    DirectX::XMMATRIX mT = DirectX::XMMatrixTranspose(mWorld);
    pDest[0] = mT.r[0];
    pDest[1] = mT.r[1];
    pDest[2] = mT.r[2];
}

// @f4 0x14288eb90  bsshader/shaders/BSWaterShader.cpp:928
int BSWaterShader_GetTechniqueCount(void* self) { return 106496; }

// @f4 0x14288eba0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSWaterShader_lambda_a69708c8_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14288ebb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSWaterShader_lambda_a69708c8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSWaterShader_lambda_a69708c8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSWaterShader_lambda_a69708c8_operator_call

// @f4 0x14288ec40  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSWaterShader_lambda_e6b9693b_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x14288ec60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSWaterShader_lambda_e6b9693b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSWaterShader_lambda_e6b9693b_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSWaterShader_lambda_e6b9693b_helper_func_cdecl

// @f4 0x14288ec90
namespace ns_BSWaterShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSWaterShader (src: RTTI)
struct BSWaterShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSWaterShader@@6B@
extern const void* const BSWaterShader_vftable_NiRefObject[];
// src: RTTI vtable ??_7BSWaterShader@@6BBSReloadShaderI@@@
extern const void* const BSWaterShader_vftable_BSReloadShaderI[];
extern void* BSWaterShader_pInstance;
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSWaterShader vtable)
BSWaterShader* BSWaterShader_ScalarDeletingDestructor(BSWaterShader* object, uint32_t flags)
{
    object->vtable = BSWaterShader_vftable_NiRefObject;
    object->vtableBSReloadShaderI = BSWaterShader_vftable_BSReloadShaderI;
    BSWaterShader_pInstance = 0;
    BSShader_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSWaterShader_scalar_deleting_dtor

// @f4 0x142b4e380  bsresource/bsresourcestreamer.h:162
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void atexit_atonexit(void (*callback)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSWaterShader();

void init_BSResource_StreamerTraits_MaxKeyValue_BSWaterShader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSWaterShader);
}

// @f4 0x142c0aeb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSWaterShader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSWaterShader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSWaterShader
