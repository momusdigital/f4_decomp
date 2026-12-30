// Functions of bsshader/shaders/BSUtilityShader in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <string.h>
#include <intrin.h>
#include <DirectXMath.h>
#include "shared/BSShader.h"
#include "types/BSShaderMaterial.h"
#include "types/NiSkinInstance.h"
#include "shared/Texture.h"
#include "NiPoint2.h"
#include "types/BSShaderProperty.h"
#include "types/BSRenderPass.h"

// @f4 0x1428ba060  bsshader/shaders/BSUtilityShader.cpp:71
namespace ns_BSUtilityShader_ctor {
uint64_t BSShader_ctor(uint64_t, uint64_t);

extern unsigned char str_Utility[];
extern unsigned char BSUtilityShader_vftable_NiRefObject[];
extern unsigned char BSUtilityShader_vftable_BSReloadShaderI[];
extern uint64_t BSUtilityShader_pInstance;

uint64_t BSUtilityShader_ctor(uint64_t self)
{
    BSShader_ctor(self, reinterpret_cast<uintptr_t>(str_Utility));
    *reinterpret_cast<uint32_t*>(self + 0x18) = 1;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSUtilityShader_vftable_NiRefObject);
    *reinterpret_cast<uint64_t*>(self + 0x10) = reinterpret_cast<uintptr_t>(BSUtilityShader_vftable_BSReloadShaderI);
    BSUtilityShader_pInstance = self;
    return self;
}
}   // namespace ns_BSUtilityShader_ctor

// @f4 0x1428ba0e0  bsshader/shaders/BSUtilityShader.cpp:276
namespace ns_BSUtilityShader_RestoreTechnique {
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
    uint32_t& StateB0() { return RenderField<uint32_t>(this, 0xb0); }
    uint32_t& StateAc() { return RenderField<uint32_t>(this, 0xac); }
    uint32_t& StateB4() { return RenderField<uint32_t>(this, 0xb4); }
    uint32_t& ModeC0() { return RenderField<uint32_t>(this, 0xc0); }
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

struct BSUtilityShader {
    void RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSUtilityShader* shader);

void BSUtilityShader::RestoreTechnique(uint32_t auiCurrentPass)
{
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.StateAc() != 0 || state.StateB4() != 0xff) {
            state.Dirty() |= 4;
            state.StateAc() = 0;
            state.StateB4() = 0xff;
        }
    }
    StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    if ((auiCurrentPass & 0x2000) || (auiCurrentPass & 0x4000)) {
        {
            RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
            if (state.ModeC0() != 0) {
                state.Dirty() |= 8;
                state.ModeC0() = 0;
            }
        }
        StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.AlphaToCoverage() != 1) {
            state.Dirty() |= 0x20;
            state.AlphaToCoverage() = 1;
        }
    }
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSUtilityShader_RestoreTechnique

// @f4 0x1428ba230  bsshader/shaders/BSUtilityShader.cpp:158
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS

struct ShaderVector {
  float x, y, z, w;
};
namespace BSGraphics {
class ConstantGroup {
public:
  void *buffer;
  float *data;
};
class VertexShader {
public:
  char shaderData[0x58];
  unsigned char offsets[32];
};
class PixelShader {
public:
  char shaderData[0x58];
  unsigned char offsets[16];
};
enum ConstantGroupLevel { Technique, Material };
class Renderer {
public:
  ConstantGroup *GetShaderConstantGroup(VertexShader *, ConstantGroupLevel);
  ConstantGroup *GetShaderConstantGroup(PixelShader *, ConstantGroupLevel);
  void ClearPixelShader();
};
void CheckCurrentThread();
} // namespace BSGraphics
using BSGraphics::ConstantGroup;
using BSGraphics::PixelShader;
using BSGraphics::VertexShader;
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
struct RenderState {
  unsigned uiDirty;
  char depthState[0x26];
  bool UsesVertexIndexBuffer;
  char blendState[0xc0 - 0x2b];
  unsigned eRasterStateDepthBiasMode;
  unsigned eRasterStateScissorMode, eAlphaBlendMode, eAlphaBlendAlphaToCoverage, eAlphaBlendWriteMode;
  char shaderState[0x620 - 0xd4];
  void *pVertexConstantBuffer[3];
  void *pPixelConstantBuffer[3];
  char cameraState[0x6b0 - 0x650];
  NiPoint3 PosAdjust;
};
struct RendererData {
  char rendererData[0x1b70];
  RenderState state;
};
extern RendererData *BSGraphics_pDefaultContext;
extern __declspec(thread) RendererData *BSGraphics_pCurContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern VertexShader *BSShader_pCurrentVertexShader;
extern PixelShader *BSShader_pCurrentPixelShader;
extern ShaderVector BSGraphics_Renderer_GetShaderConstantPointer_tmp, BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
extern BSGraphics::Renderer BSGraphics_gRenderer;
namespace BSUtilityShaderMacros {
unsigned GetVertexShaderID(unsigned);
unsigned GetPixelShaderID(unsigned);
} // namespace BSUtilityShaderMacros
class BSUtilityShader : public BSShader {
public:
  unsigned uiCurrentTechniqueID, uiCurrentDecl;
  virtual bool SetupTechnique(unsigned auiCurrentPass);
};
struct ShadowLight {
  char lightData[0x190];
  unsigned numSplits;
  char shadowData[0xbc];
  float distances[4];
};
struct ShadowScene {
  char scene[0x208];
  ShadowLight *sun;
};
extern ShadowScene *BSShaderManager_St;

extern float BSShadowParabolicLight_fCurrentRenderRadius, BSShadowParabolicLight_fCurrentDir;
inline NiPoint3 operator-(const NiPoint3 &lhs, const NiPoint3 &rhs) {
  NiPoint3 result;
  result.x = lhs.x - rhs.x;
  result.y = lhs.y - rhs.y;
  result.z = lhs.z - rhs.z;
  return result;
}
struct ClipVolume {
  NiPoint3 center, extents;
};
extern ClipVolume BSShaderManager_St_ClipVolume_0_x;
inline RenderState &currentState() { return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state; }
template <class T> inline void changeState(T RenderState::*field, T value, unsigned dirty) {
  RenderState &state = currentState();
  if (value != state.*field) {
    state.uiDirty |= dirty;
    state.*field = value;
  }
}
inline ShaderVector &constant(ConstantGroup *group, unsigned char offset, ShaderVector &fallback) {
  return offset != 255 ? *reinterpret_cast<ShaderVector *>(group->data + offset) : fallback;
}
inline void unmap(ConstantGroup *group) {
  if (group->buffer)
    BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group->buffer, 0);
}
inline void bindVertex(RenderState &state, ConstantGroup *group, unsigned level) {
  if (group->buffer != state.pVertexConstantBuffer[level]) {
    BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, level, 1, &group->buffer);
    state.pVertexConstantBuffer[level] = group->buffer;
  }
}
inline void bindPixel(RenderState &state, ConstantGroup *group, unsigned level) {
  if (group->buffer != state.pPixelConstantBuffer[level]) {
    BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, level, 1, &group->buffer);
    state.pPixelConstantBuffer[level] = group->buffer;
  }
}
// src: PC_PDB_2019 0x1428ba230
bool BSUtilityShader::SetupTechnique(unsigned auiCurrentPass) {
  unsigned vs = BSUtilityShaderMacros::GetVertexShaderID(auiCurrentPass);
  unsigned ps = BSUtilityShaderMacros::GetPixelShaderID(auiCurrentPass);
  bool success = BeginTechnique(vs, 0, 0, ps);
  if (success) {
    ConstantGroup *vertex = BSGraphics_gRenderer.GetShaderConstantGroup(BSShader_pCurrentVertexShader, BSGraphics::Technique);
    ConstantGroup *pixel = BSGraphics_gRenderer.GetShaderConstantGroup(BSShader_pCurrentPixelShader, BSGraphics::Technique);
    uiCurrentTechniqueID = auiCurrentPass;
    uiCurrentDecl = auiCurrentPass & 127;
    bool vertexID = (auiCurrentPass & (1 << 21)) && (auiCurrentPass & (1 << 23));
    changeState(&RenderState::UsesVertexIndexBuffer, !vertexID, 0x20);
    if (auiCurrentPass & (1 << 18)) {
      ShadowLight *light = BSShaderManager_St->sun;
      float fsplitdistances[4] = {0.0f, 0.0f, 0.0f, 0.0f};
      unsigned count = light->numSplits > 4 ? 4 : light->numSplits;
      for (unsigned i = 0; i < count; ++i)
        fsplitdistances[i] = light->distances[i];
      ShaderVector &splits = constant(pixel, BSShader_pCurrentPixelShader->offsets[8], BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
      splits.x = fsplitdistances[0];
      splits.y = fsplitdistances[1];
      splits.z = fsplitdistances[2];
      splits.w = fsplitdistances[3];
    }
    if (auiCurrentPass & 0x1c000) {
      changeState(&RenderState::eAlphaBlendMode, 0u, 16);
      if (auiCurrentPass & (1 << 16)) {
        ShaderVector &shadow = constant(vertex, BSShader_pCurrentVertexShader->offsets[20], BSGraphics_Renderer_GetShaderConstantPointer_tmp);
        shadow.x = 1.0f / BSShadowParabolicLight_fCurrentRenderRadius;
        shadow.y = BSShadowParabolicLight_fCurrentDir;
      }
    }
    if ((auiCurrentPass & (1 << 13)) || (auiCurrentPass & (1 << 14))) {
      changeState(&RenderState::eRasterStateDepthBiasMode, 8u, 8);
      changeState(&RenderState::eAlphaBlendWriteMode, 0u, 16);
      if (!(auiCurrentPass & 0x10000080) && !(auiCurrentPass & (1 << 16)))
        BSGraphics_gRenderer.ClearPixelShader();
    }
    if ((auiCurrentPass & (1 << 8)) && BSShader_pCurrentVertexShader->offsets[29] != 255) {
      unsigned char offset = BSShader_pCurrentVertexShader->offsets[29];
      const NiPoint3 &adjustment = currentState().PosAdjust;
      float *dest = vertex->data + offset;
      const NiPoint3 center = BSShaderManager_St_ClipVolume_0_x.center - adjustment;
      ClipVolume adjustedClipVolume;
      adjustedClipVolume.center.z = center.z;
      adjustedClipVolume.center.y = center.y;
      adjustedClipVolume.center.x = center.x;
      adjustedClipVolume.extents = BSShaderManager_St_ClipVolume_0_x.extents;
      memcpy_s(dest, sizeof(NiPoint3), &adjustedClipVolume.center, sizeof(NiPoint3));
      memcpy_s(dest + 4, sizeof(NiPoint3), &adjustedClipVolume.extents, sizeof(NiPoint3));
    }
    BSGraphics::CheckCurrentThread();
    unmap(vertex);
    unmap(pixel);
    BSGraphics::CheckCurrentThread();
    RenderState &state = currentState();
    bindVertex(state, vertex, 0);
    bindPixel(state, pixel, 0);
    if (BSShader_pCurrentVertexShader->offsets[17] != 255) {
      ConstantGroup *material = BSGraphics_gRenderer.GetShaderConstantGroup(BSShader_pCurrentVertexShader, BSGraphics::Material);
      ShaderVector &uv = constant(material, BSShader_pCurrentVertexShader->offsets[17], BSGraphics_Renderer_GetShaderConstantPointer_tmp);
      uv.x = 0;
      uv.y = 0;
      uv.z = 1;
      uv.w = 1;
      BSGraphics::CheckCurrentThread();
      unmap(material);
      BSGraphics::CheckCurrentThread();
      bindVertex(currentState(), material, 1);
    }
  }
  return success;
}
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1428ba800  bsshader/shaders/BSUtilityShader.cpp:300
namespace ns_BSUtilityShader_SetupMaterial {
// BSUtilityShader, virtual function slot 4: maps the shader constant buffers, sets the
// textures and texture coordinate constants of one material, then binds the buffers.

struct TextureView;
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}


// A texture of a material: the renderer's binding sits at +0x38.
struct MaterialTexture {
    Texture* GetBinding()
    {
        const size_t bindingOffset = 0x38;
        return RenderField<Texture*>(this, bindingOffset);
    }
};

struct TextureStage {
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

struct ConstantGroup {
    GpuBuffer* buffer;
    float* constants;

    float* GetParameter(uint8_t index, float* fallback)
    {
        return index != UINT8_MAX ? constants + index : fallback;
    }
};

// What a buffer map hands back (D3D11_MAPPED_SUBRESOURCE).
struct MappedBuffer {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, uint32_t subresource, uint32_t mapType, uint32_t mapFlags, MappedBuffer* mapped)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedBuffer*);
        static_cast<const Method*>(methods)[14](this, buffer, subresource, mapType, mapFlags, mapped);
    }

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


// The material drawn by the utility shader.
struct BSShaderMaterial {
    const void* methods;              // 00
    uint32_t uiRefCount;                // 08
    NiPoint2 texCoordOffset[2];         // 0c
    NiPoint2 texCoordScale[2];          // 1c

    int32_t GetFeature()
    {
        typedef int32_t (*Method)(BSShaderMaterial*);
        return static_cast<const Method*>(methods)[6](this);
    }
    MaterialTexture*& GetTexture(size_t offset) { return RenderField<MaterialTexture*>(this, offset); }
    uint32_t GetAddressMode() { return RenderField<uint32_t>(this, 0x70); }
    float GetAlpha() { return RenderField<float>(this, 0x84); }
    float GetFeatureAlpha() { return RenderField<float>(this, 0xb0); }
    uint8_t GetFeatureAddressMode() { return RenderField<uint8_t>(this, 0xb4); }
};

struct BSUtilityShader {
    uint32_t GetFlags() { return RenderField<uint32_t>(this, 0x118); }
    void SetupMaterial(BSShaderMaterial* material);
};

struct Renderer;
extern Renderer BSGraphics_gRenderer;
extern ShaderBufferLayout* BSShader_pCurrentVertexShader;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[4];
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[4];
extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;

void BSGraphics_CheckCurrentThread();
ConstantGroup* BSGraphics_Context_GetConstantBuffer_VertexShader(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
ConstantGroup* BSGraphics_Context_GetConstantBuffer_PixelShader(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_Renderer_SetTexture_Interface3DRenderer(Renderer* renderer, uint32_t slot, Texture* binding);
void BSGraphics_Renderer_SetTextureMode(Renderer* renderer, uint32_t slot, uint32_t addressMode, uint32_t filterMode);

static inline Texture* BindingOf(MaterialTexture* texture)
{
    return texture ? texture->GetBinding() : 0;
}

static inline void MapSlot(ConstantGroup* slot)
{
    if (slot->buffer) {
        MappedBuffer mapped;
        BSGraphics_pContext->Map(slot->buffer, 0, 4, 0, &mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }
}

void BSUtilityShader::SetupMaterial(BSShaderMaterial* apMaterial)
{
    ShaderBufferLayout* vertexLayout = BSShader_pCurrentVertexShader;
    BSGraphics_CheckCurrentThread();
    ConstantGroup* vertex = BSGraphics_Context_GetConstantBuffer_VertexShader(BSGraphics_pCurContext, vertexLayout, 1);
    MapSlot(vertex);
    ShaderBufferLayout* pixelLayout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ConstantGroup* pixel = BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, pixelLayout, 1);
    MapSlot(pixel);

    uint32_t flags = GetFlags();
    if ((flags & 2) && (flags & 0x2040280)) {
        float* texCoords = vertex->GetParameter(BSShader_pCurrentVertexShader->GetParameterIndex(0x11), BSGraphics_Renderer_GetShaderConstantPointer_tmp);
        texCoords[0] = apMaterial->texCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
        texCoords[1] = apMaterial->texCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
        texCoords[2] = apMaterial->texCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
        texCoords[3] = apMaterial->texCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
        if (GetFlags() & 0x2040080) {
            BSGraphics_Renderer_SetTexture_Interface3DRenderer(&BSGraphics_gRenderer, 0, BindingOf(apMaterial->GetTexture(0x48)));
            BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 0, apMaterial->GetAddressMode(), 3);
        }
        if (GetFlags() & 0x200) {
            float* alpha = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(1), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
            if (apMaterial->GetFeature() == 1) {
                BSGraphics_Renderer_SetTexture_Interface3DRenderer(&BSGraphics_gRenderer, 1, BindingOf(apMaterial->GetTexture(0x58)));
                BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 1, apMaterial->GetFeatureAddressMode(), 3);
                *alpha = apMaterial->GetFeatureAlpha();
            } else {
                BSGraphics_Renderer_SetTexture_Interface3DRenderer(&BSGraphics_gRenderer, 1, BindingOf(apMaterial->GetTexture(0x48)));
                BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 1, apMaterial->GetAddressMode(), 3);
                *alpha = apMaterial->GetAlpha();
            }
        }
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
}   // namespace ns_BSUtilityShader_SetupMaterial

// @f4 0x1428bab40  bsshader/shaders/BSUtilityShader.cpp:434
namespace ns_BSUtilityShader_RestoreMaterial {

class BSUtilityShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSUtilityShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSUtilityShader_RestoreMaterial

// @f4 0x1428bc260  bsshader/shaders/BSUtilityShader.cpp:1131
namespace ns_BSUtilityShader_GeometrySetupShadowMapTexture {
namespace BSGraphics
{
class RenderTargetManager
{
 public:
    void SetTextureRenderTarget(unsigned int a, int b, bool c);
};
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;


struct StateBlock
{
    char pad0[0x18];
    unsigned int dirty;
    char pad1[0x36c - 0x1c];
    int a;
    char pad2[0x3ac - 0x370];
    int b;
};

struct Context
{
    char pad[0x1b70];
    StateBlock state;
};

extern Context* BSGraphics_pDefaultContext;
extern __declspec(thread) Context* BSGraphics_pCurContext;

struct Inner
{
    char pad[0x54];
    int target;
};

struct Item
{
    char pad[0x198];
    Inner* inner;
};

struct BSRenderPass
{
    char pad[0x30];
    Item** ppSceneLights;
};

void BSUtilityShader_GeometrySetupShadowMapTexture(BSRenderPass* apPass, unsigned int auiLightIndex)
{
    BSGraphics_gRenderTargetManager.SetTextureRenderTarget(3, apPass->ppSceneLights[auiLightIndex]->inner->target, false);
    Context* ctx = BSGraphics_pCurContext;
    StateBlock* s = ctx ? &ctx->state : &BSGraphics_pDefaultContext->state;
    if (s->a != 0)
    {
        s->dirty |= 8;
        s->a = 0;
    }
    if (s->b != 0)
    {
        s->dirty |= 8;
        s->b = 0;
    }
}
}   // namespace ns_BSUtilityShader_GeometrySetupShadowMapTexture

// @f4 0x1428bc2f0  bsshader/shaders/BSUtilityShader.cpp:1148
namespace ns_BSUtilityShader_GeometrySetupConstantShadowMap {
using namespace DirectX;

extern float BSShadowLight_fSecondSplitBiasScale;
extern float BSShadowLight_fDepthBiasScale;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[];


// src: reasoned
class BSGeometry
{
public:
    unsigned char unk000[0x140];
    NiSkinInstance* spSkinInstance;
};

// src: reasoned
class BSLight
{
public:
    virtual ~BSLight();
    virtual void DeleteThis();
    virtual void SetLight();
    virtual void GetIsShadowLight();
    virtual void GetProjection(unsigned int auiIndex, XMFLOAT4X4A& arMatrix);
    virtual bool IsFrustumLight() const;
    virtual void GetIsDirectionalLight();
    virtual bool IsParabolicLight() const;
};

// src: reasoned
class BSShadowLight : public BSLight
{
public:
    unsigned char unk008[0x188];
    unsigned int uiNumProjections;
    unsigned char unk194[0x3C];
    float fShadowBias;
};

// src: PDB 1.10.155
class BSRenderPass
{
public:
    char* pCommandBuffer;
    void* pShader;
    void* pShaderProperty;
    BSGeometry* pGeometry;
    void* pInstanceGroupPass;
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

namespace BSGraphics
{
class ConstantGroup
{
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

class PixelShader
{
public:
    unsigned char unk00[0x58];
    unsigned char ConstantTable[4];
};

class RendererShadowState
{
public:
    unsigned char unk000[0x6B0];
    XMVECTOR PosAdjust;
};

class Context
{
public:
    unsigned char unk0000[0x1B70];
    RendererShadowState kShadowState;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;
extern PixelShader* BSShader_pCurrentPixelShader;

inline RendererShadowState* GetShadowState()
{
    Context* pContext = BSGraphics_pCurContext;
    return pContext ? &pContext->kShadowState : &BSGraphics_pDefaultContext->kShadowState;
}
}


class BSUtilityShader : public BSShader
{
public:
    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;

    static void GeometrySetupConstantShadowMap(BSRenderPass* apPass, unsigned int auiLightIndex, BSGraphics::ConstantGroup* apPixelGroup);
};

inline float* GetPSConstant(BSGraphics::ConstantGroup* apGroup, unsigned int auiIndex)
{
    unsigned char ucOffset = BSGraphics::BSShader_pCurrentPixelShader->ConstantTable[auiIndex];
    if (ucOffset != 0xFF)
        return apGroup->pData + ucOffset;
    return BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
}

__forceinline XMVECTOR TransformPos(FXMVECTOR P, const XMMATRIX& M)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(P), M.r[1]), _mm_mul_ps(XMVectorSplatX(P), M.r[0])), _mm_add_ps(_mm_mul_ps(XMVectorSplatZ(P), M.r[2]), M.r[3]));
}

__forceinline XMMATRIX LoadXfer(const XMFLOAT4X4A& m)
{
    XMMATRIX M;
    M.r[0] = _mm_load_ps(&m._11);
    M.r[1] = _mm_load_ps(&m._21);
    M.r[2] = _mm_load_ps(&m._31);
    M.r[3] = _mm_load_ps(&m._41);
    return M;
}

__forceinline XMMATRIX ShadowXfer(FXMVECTOR P, CXMMATRIX M)
{
    return XMMatrixTranspose(XMMATRIX(M.r[0], M.r[1], M.r[2], TransformPos(P, M)));
}

// src: PC_PDB_2019 0x1428bc2f0
void BSUtilityShader::GeometrySetupConstantShadowMap(BSRenderPass* apPass, unsigned int auiLightIndex, BSGraphics::ConstantGroup* apPixelGroup)
{
    BSShadowLight* pLight = (BSShadowLight*)apPass->ppSceneLights[auiLightIndex];
    XMVECTOR kPosAdjust = BSGraphics::GetShadowState()->PosAdjust;
    XMFLOAT4X4A kxfer;
    if (!pLight->IsFrustumLight() && !pLight->IsParabolicLight())
    {
        float* pOut = GetPSConstant(apPixelGroup, 3);
        for (unsigned int i = 0; i < pLight->uiNumProjections; ++i)
        {
            unsigned int uiOffset = i * 12;
            if (apPass->ucExtraParam & (1 << i))
            {
                XMVECTOR* pDst = (XMVECTOR*)(pOut + uiOffset);
                pLight->GetProjection(i, kxfer);
XMMATRIX kT;
if (apPass->pGeometry->spSkinInstance) kT = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
else kT = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
pDst[0] = kT.r[0]; pDst[1] = kT.r[1]; pDst[2] = kT.r[2];
            }
        }
    }
    else
    {
        XMMATRIX& kOut = *(XMMATRIX*)GetPSConstant(apPixelGroup, 3);
        pLight->GetProjection(0, kxfer);
if (apPass->pGeometry->spSkinInstance) kOut = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
else kOut = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
    }
    float* pParams = GetPSConstant(apPixelGroup, 0);
    pParams[1] = pLight->fShadowBias * 0.00025f * BSShadowLight_fDepthBiasScale;
    pParams[2] = pLight->fShadowBias * 0.00025f * 0.33333334f * BSShadowLight_fSecondSplitBiasScale;
}
}   // namespace ns_BSUtilityShader_GeometrySetupConstantShadowMap

// @f4 0x1428bc630  bsshader/shaders/BSUtilityShader.cpp:1277
namespace ns_BSUtilityShader_RestoreGeometry {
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

struct BSUtilityShader {
    unsigned char propertyData[0x118];
    unsigned int uiCurrentTechniqueID;
};



void BSUtilityShader_RestoreGeometry(BSUtilityShader* property, BSRenderPass* apCurrentPass)
{
    bool special = (property->uiCurrentTechniqueID & (1u << 9)) && (property->uiCurrentTechniqueID & (1u << 12));
    if (apCurrentPass->pShaderProperty && (apCurrentPass->pShaderProperty->ulFlags & (1ULL << 36)) > 0) {
        RenderPassState& state = CurrentPassState();
        if (state.cullMode != 1) {
            state.dirty |= 8;
            state.cullMode = 1;
        }
    }
    if (property->uiCurrentTechniqueID & (1u << 9)) {
        RenderPassState& state = CurrentPassState();
        if (state.depthMode != 3) {
            state.dirty |= 4;
            state.depthMode = 3;
        }
    }
    if (property->uiCurrentTechniqueID & (1u << 24)) {
        RenderPassState& state = CurrentPassState();
        if (state.writeMode != 1) {
            state.dirty |= 16;
            state.writeMode = 1;
        }
    }
    if (property->uiCurrentTechniqueID & (1u << 20)) {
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
        RenderPassState& blend = CurrentPassState();
        if (blend.writeMode != 1) {
            blend.dirty |= 16;
            blend.writeMode = 1;
        }
    }
    if (!special && apCurrentPass->eAccumulationHint == 10) {
        RenderPassState& state = CurrentPassState();
        if (state.stencilMode != 0 || state.stencilReference != 255) {
            state.dirty |= 4;
            state.stencilMode = 0;
            state.stencilReference = 255;
        }
    }
    if (property->uiCurrentTechniqueID & (1u << 22)) {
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
}
}   // namespace ns_BSUtilityShader_RestoreGeometry

// @f4 0x1428bc8d0  bsshader/shaders/BSUtilityShader.cpp:1327
extern int BSsprintf_char_uint64(char* name, size_t capacity, const char* format, ...);

void BSUtilityShader_GetTechniqueName(const void* shader, unsigned flags, char* name, unsigned capacity)
{
    BSsprintf_char_uint64(name, capacity, "BSUtility");
    if (flags & (1u << 0))
        strcat_s(name, capacity, "Vc");
    if (flags & (1u << 1))
        strcat_s(name, capacity, "T");
    if (flags & (1u << 2))
        strcat_s(name, capacity, "Sk");
    if (flags & (1u << 3))
        strcat_s(name, capacity, "N");
    if (flags & (1u << 4))
        strcat_s(name, capacity, "BT");
    if (flags & (1u << 5))
        strcat_s(name, capacity, "L");
    if (flags & (1u << 7))
        strcat_s(name, capacity, "At");
    if ((flags & (1u << 9)) && !(flags & (1u << 12)))
        strcat_s(name, capacity, "Norm");
    if (flags & (1u << 10))
        strcat_s(name, capacity, "NFall");
    if (flags & (1u << 11))
        strcat_s(name, capacity, "NClamp");
    if ((flags & (1u << 12)) && !(flags & (1u << 9)))
        strcat_s(name, capacity, "NClear");
    if (flags & (1u << 13))
        strcat_s(name, capacity, "Depth");
    if (flags & (1u << 14))
        strcat_s(name, capacity, "Sm");
    if (flags & (1u << 15))
        strcat_s(name, capacity, "Smclamp");
    if (flags & (1u << 16))
        strcat_s(name, capacity, "Smpb");
    if (flags & (1u << 17))
        strcat_s(name, capacity, "DbgCol");
    if (flags & (1u << 22))
        strcat_s(name, capacity, "Tint");
    if (flags & (1u << 18))
        strcat_s(name, capacity, "Pssm");
    if (flags & (1u << 19))
        strcat_s(name, capacity, "SilCol");
    if (flags & (1u << 20))
        strcat_s(name, capacity, "GryMsk");
    if (flags & (1u << 25))
        strcat_s(name, capacity, "BaseTex");
    if (flags & (1u << 28))
        strcat_s(name, capacity, "AdditionalAlphaMask");
    if ((flags & (1u << 9)) && (flags & (1u << 12)))
        strcat_s(name, capacity, "Stencil");
    if (flags & (1u << 31))
        strcat_s(name, capacity, "Tess");
}

// @f4 0x1428bcba0  bsshader/shaders/BSUtilityShader.cpp:1315
namespace ns_BSUtilityShader_GetBonesVertexConstant {
class BSUtilityShader;

unsigned int BSUtilityShader_GetBonesVertexConstant(const BSUtilityShader*)
{
    return 10u;
}
}   // namespace ns_BSUtilityShader_GetBonesVertexConstant

// @f4 0x1428bcbb0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSUtilityShader_lambda_5147d0be_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1428bcbc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSUtilityShader_lambda_5147d0be_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSUtilityShader_lambda_5147d0be_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSUtilityShader_lambda_5147d0be_operator_call

// @f4 0x1428bcc50  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSUtilityShader_lambda_25792863_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x1428bcc70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSUtilityShader_lambda_25792863_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSUtilityShader_lambda_25792863_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSUtilityShader_lambda_25792863_helper_func_cdecl

// @f4 0x1428bcca0
namespace ns_BSUtilityShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSUtilityShader (src: RTTI)
struct BSUtilityShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSUtilityShader@@6B@
extern const void* const BSUtilityShader_vftable_NiRefObject[];
// src: RTTI vtable ??_7BSUtilityShader@@6BBSReloadShaderI@@@
extern const void* const BSUtilityShader_vftable_BSReloadShaderI[];
extern void* BSUtilityShader_pInstance;
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSUtilityShader vtable)
BSUtilityShader* BSUtilityShader_ScalarDeletingDestructor(BSUtilityShader* object, uint32_t flags)
{
    object->vtable = BSUtilityShader_vftable_NiRefObject;
    object->vtableBSReloadShaderI = BSUtilityShader_vftable_BSReloadShaderI;
    BSUtilityShader_pInstance = 0;
    BSShader_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSUtilityShader_scalar_deleting_dtor

// @f4 0x142b4f940  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSUtilityShader;

void init_BSResource_StreamerTraits_MaxKeyValue_BSUtilityShader()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSUtilityShader);
}

// @f4 0x142c0b720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSUtilityShader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSUtilityShader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSUtilityShader
