// Functions of bsshader/shaders/BSDFPrePassShader in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3A.h"
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include "shared/BSShader.h"
#include "types/BSDFPrePassShader.h"
#include "enums/BSGraphics.h"

// @f4 0x142861d60  bsshader/shaders/BSDFPrePassShader.cpp:2418

// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    virtual void Slot0();
    virtual void Slot1();
    long refc;          // +0x08
};

extern Rel* spBoneTintingMaskTexture;
extern Rel* spBoneTintingScanTexture;

void BSDFPrePassShader::KillSDM()
{
    Rel* o = spBoneTintingMaskTexture;
    if (o) {
        spBoneTintingMaskTexture = 0;
        if (_InterlockedDecrement(&o->refc) == 0) {
            o->Slot1();
        }
    }
    Rel* o2 = spBoneTintingScanTexture;
    if (o2) {
        spBoneTintingScanTexture = 0;
        if (_InterlockedDecrement(&o2->refc) == 0) {
            o2->Slot1();
        }
    }
}


// @f4 0x142861dc0  bsshader/shaders/BSDFPrePassShader.cpp:2423
namespace ns_BSDFPrePassShader_InitChargenBoneTintTextures {
extern void* sCharGenBoneTintMaskTexture_uValue_str;
extern void* sCharGenBoneTintScanTexture_uValue_str;
extern unsigned char spBoneTintingMaskTexture[];
extern unsigned char spBoneTintingScanTexture[];

void BSShaderManager_GetTexture(void*, bool, void*, int, uint8_t, uint8_t);

void BSDFPrePassShader_InitChargenBoneTintTextures()
{
    BSShaderManager_GetTexture(sCharGenBoneTintMaskTexture_uValue_str, true, spBoneTintingMaskTexture, 0, 0, 0);
    BSShaderManager_GetTexture(sCharGenBoneTintScanTexture_uValue_str, true, spBoneTintingScanTexture, 0, 0, 0);
}
}   // namespace ns_BSDFPrePassShader_InitChargenBoneTintTextures

// @f4 0x142861e20  bsshader/shaders/BSDFPrePassShader.cpp:2429
namespace ns_BSDFPrePassShader_FreeChargenBoneTintTextures {
extern "C" long _InterlockedDecrement(long* value);

struct NiRefObject
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

extern NiRefObject* spBoneTintingMaskTexture;
extern NiRefObject* spBoneTintingScanTexture;

void BSDFPrePassShader_FreeChargenBoneTintTextures()
{
    NiRefObject* first = spBoneTintingMaskTexture;
    if (first != NULL)
    {
        spBoneTintingMaskTexture = NULL;
        if (_InterlockedDecrement(&first->m_uiRefCount) == 0)
            first->DeleteThis();
    }
    NiRefObject* second = spBoneTintingScanTexture;
    if (second != NULL)
    {
        spBoneTintingScanTexture = NULL;
        if (_InterlockedDecrement(&second->m_uiRefCount) == 0)
            second->DeleteThis();
    }
}
}   // namespace ns_BSDFPrePassShader_FreeChargenBoneTintTextures

// @f4 0x142861e80  bsshader/shaders/BSDFPrePassShader.cpp:112
namespace ns_BSDFPrePassShader_ctor {
extern "C" void BSShader_ctor(void* self, const char* name);
extern "C" void* BSDFPrePassShader_vftable_NiRefObject;
extern "C" void* BSDFPrePassShader_vftable_BSReloadShaderI;
extern "C" void* BSDFPrePassShader_pInstance;

struct BSDFPrePassShader {
    void* vtable;
    uint64_t unk08;
    void* vtableReload;
    uint32_t iShaderType;
};

extern "C" BSDFPrePassShader* BSDFPrePassShader_ctor(BSDFPrePassShader* self)
{
    BSShader_ctor(self, "DFPrepass");
    self->iShaderType = 4;
    self->vtable = &BSDFPrePassShader_vftable_NiRefObject;
    self->vtableReload = &BSDFPrePassShader_vftable_BSReloadShaderI;
    BSDFPrePassShader_pInstance = self;
    return self;
}
}   // namespace ns_BSDFPrePassShader_ctor

// @f4 0x142861f00  bsshader/shaders/BSDFPrePassShader.cpp:419
namespace ns_BSDFPrePassShader_RestoreTechnique {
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
extern uint32_t DefaultDepthMode;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(BSGraphics_pDefaultContext, stateOffset);
}

struct BSDFPrePassShader {
    void RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSDFPrePassShader* shader);

void BSDFPrePassShader::RestoreTechnique(uint32_t auiCurrentPass)
{
    if (auiCurrentPass & 0x1000) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.StateB0() != 0) {
            state.Dirty() |= 4;
            state.StateB0() = 0;
        }
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        uint32_t mode = DefaultDepthMode;
        if (state.BlendMode() != mode) {
            state.Dirty() |= 4;
            state.BlendMode() = mode;
        }
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.StateAc() != 0 || state.StateB4() != 0xff) {
            state.Dirty() |= 4;
            state.StateAc() = 0;
            state.StateB4() = 0xff;
        }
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
}   // namespace ns_BSDFPrePassShader_RestoreTechnique

// @f4 0x142862000  bsshader/shaders/BSDFPrePassShader.cpp:235
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSDFPrePassShader_SetupTechnique {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct Vec4 {
  float x, y, z, w;
};
struct ClipVolume {
  NiPoint3 center, extent;
};
struct SourceResource {
  void *view;
  unsigned char descriptor[0x34];
  unsigned char minimumLod;
};
struct SourceTexture {
  unsigned char textureInfo[0x38];
  SourceResource *resource;
};
struct RendererShadowState {
  unsigned uiDirty, otherDirty[4], uiPSTextureDirty, uiPSTextureStateDirty;
  unsigned char bufferState[0x2a - 0x1c];
  bool UsesVertexIndexBuffer;
  unsigned char targetState[0xa8 - 0x2b];
  unsigned eDepthStencilDepthMode, eDepthStencilStencilMode,
      eDepthStencilExMode;
  unsigned char blendState[0xd0 - 0xb4];
  unsigned eAlphaBlendWriteMode;
  unsigned char textureState[0x360 - 0xd4];
  unsigned ePSTextureAddressMode[16], ePSTextureFilterMode[16];
  void *pPSTexture[16];
  unsigned uiPSTextureMinLodMode[16];
  unsigned char computeState[0x620 - 0x4a0];
  void *pVertexConstantBuffer[3], *pPixelConstantBuffer[3];
  unsigned char shaderState[0x6b0 - 0x650];
  NiPoint3A PosAdjust;
};
struct RenderThread {
  unsigned char rendererData[0x1b70];
  RendererShadowState state;
};
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
  void *base[7];
  BindBuffers VSSetConstantBuffers;
  void *drawAndMap[7];
  void (*Unmap)(DeviceContext *, void *, unsigned);
  BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
  DeviceMethods *methods;
};
struct ShaderLayout {
  unsigned char shaderData[0x58];
  unsigned char offset[48];
};
struct ConstantGroup {
  void *buffer;
  float *data;
  Vec4 &at(unsigned char offset) {
    return *reinterpret_cast<Vec4 *>(data + offset);
  }
};
struct SceneData {
  unsigned char scene[0x2fc];
  float scale;
};
class BSShader {
protected:
  bool BeginTechnique(unsigned, unsigned, unsigned, unsigned);
public:
  virtual bool SetupTechnique(unsigned);
  unsigned char shaderData[0x110];
};
class BSDFPrePassShader : public BSShader {
  unsigned uiCurrentTechniqueID, uiCurrentDecl;

public:
  virtual bool SetupTechnique(unsigned auiCurrentPass);
};

extern __declspec(thread) RenderThread *BSGraphics_pCurContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern RenderThread *BSGraphics_pDefaultContext;
extern char BSGraphics_gRenderer, BSGraphics_gRenderTargetManager;
extern SceneData *BSShaderManager_St;
extern ShaderLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern Vec4 BSGraphics_Renderer_GetShaderConstantPointer_tmp[4], BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[4], BSShaderManager_St_LoadedRange_r;
extern ClipVolume BSShaderManager_St_ClipVolume_0_x;
extern int BSShaderManager_St_uiPipboyScreenTarget;
extern bool ForceZWrites, bTextureTransformOff;
extern float fLODLandSpecPower_uValue_str, fLODLandSpecScale_uValue_str, fPipboyScreenGlassDepth_uValue_str, fPipboyScreenGlassRefractStrength_uValue_str,
    BSShaderManager_St_fPipboyScreenDiffuseIntensityWA, BSShaderManager_St_fPipboyScreenEmitIntensityWA;
extern SourceTexture *BSGraphics_gState_pDefaultHeightMap_m_pObject;
namespace BSDFPrePassShaderMacros {
  unsigned GetVertexShaderID(unsigned);
  unsigned GetPixelShaderID(unsigned);
}
extern unsigned BSDFPrePassShaderMacros_GetHullShaderID(unsigned), BSDFPrePassShaderMacros_GetDomainShaderID(unsigned);
// Both shader layouts supply the same table of byte offsets.
// The renderer and the render target manager are only passed by address.
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(void *, ShaderLayout *, int);
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(void *, ShaderLayout *, int);
namespace BSGraphics { void CheckCurrentThread(); }
extern void BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(void *, unsigned, int, bool);

__forceinline RendererShadowState &currentState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
inline void setIndexBuffer(bool enabled) {
  RendererShadowState &ia = currentState();
  if (enabled != ia.UsesVertexIndexBuffer) {
    ia.uiDirty |= 32;
    ia.UsesVertexIndexBuffer = enabled;
  }
}
inline void setWriteMode(unsigned mode) {
  RendererShadowState &state = currentState();
  if (state.eAlphaBlendWriteMode != mode) {
    state.eAlphaBlendWriteMode = mode;
    state.uiDirty |= 16;
  }
}
inline void setDepthEx(unsigned mode) {
  RendererShadowState &state = currentState();
  if (state.eDepthStencilExMode != mode) {
    state.eDepthStencilExMode = mode;
    state.uiDirty |= 4;
  }
}
inline void setResource(unsigned slot, SourceTexture *texture) {
  SourceResource *resource = texture ? texture->resource : 0;
  void *view = resource ? resource->view : 0;
  RendererShadowState &s = currentState();
  if (s.pPSTexture[slot] != view) {
    s.pPSTexture[slot] = view;
    s.uiPSTextureDirty |= 1u << slot;
    if (resource && s.uiPSTextureMinLodMode[slot] != resource->minimumLod) {
      s.uiPSTextureMinLodMode[slot] = resource->minimumLod;
      s.uiPSTextureStateDirty |= 1u << slot;
    }
  }
}
inline void setSampler(unsigned slot, unsigned address, unsigned filter) {
  RendererShadowState &s = currentState();
  if (s.ePSTextureAddressMode[slot] != address) {
    s.uiPSTextureStateDirty |= 1u << slot;
    s.ePSTextureAddressMode[slot] = address;
  }
  if (s.ePSTextureFilterMode[slot] != filter) {
    s.uiPSTextureStateDirty |= 1u << slot;
    s.ePSTextureFilterMode[slot] = filter;
  }
}
inline void setAddressMode(RendererShadowState &s, unsigned slot, unsigned address) {
  if (s.ePSTextureAddressMode[slot] != address) {
    s.ePSTextureAddressMode[slot] = address;
    s.uiPSTextureStateDirty |= 1u << slot;
  }
}
inline void setFilterMode(RendererShadowState &filterState, unsigned slot, unsigned filter) {
  if (filterState.ePSTextureFilterMode[slot] != filter) {
    filterState.ePSTextureFilterMode[slot] = filter;
    filterState.uiPSTextureStateDirty |= 1u << slot;
  }
}
inline void applyGroup(ConstantGroup *group, unsigned level, bool vertex) {
  BSGraphics::CheckCurrentThread();
  if (group->buffer)
    BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group->buffer, 0);
  BSGraphics::CheckCurrentThread();
  RendererShadowState &s = currentState();
  void *&bound =
      vertex ? s.pVertexConstantBuffer[level] : s.pPixelConstantBuffer[level];
  if (group->buffer != bound) {
    if (vertex)
      BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, level, 1,
                                                   &group->buffer);
    else
      BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, level, 1,
                                                   &group->buffer);
    bound = group->buffer;
  }
}

// src: PC_PDB_2019 0x142862000
bool BSDFPrePassShader::SetupTechnique(unsigned auiCurrentPass) {
  unsigned vs = BSDFPrePassShaderMacros::GetVertexShaderID(auiCurrentPass);
  unsigned hs = BSDFPrePassShaderMacros_GetHullShaderID(auiCurrentPass);
  unsigned ds = BSDFPrePassShaderMacros_GetDomainShaderID(auiCurrentPass);
  unsigned ps = BSDFPrePassShaderMacros::GetPixelShaderID(auiCurrentPass);
  bool success = BeginTechnique(vs, hs, ds, ps);
  if (success) {
    uiCurrentTechniqueID = auiCurrentPass;
    uiCurrentDecl = auiCurrentPass & 255;
    bool procedural =
        (auiCurrentPass & (1u << 28)) && (auiCurrentPass & (1u << 27));
    setIndexBuffer(!procedural);
    ConstantGroup *pixel = BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, ::BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);
    if (auiCurrentPass & (1u << 15))
      setWriteMode(1);
    else
      setWriteMode(2);
    unsigned mask = 0x234806a4 | (procedural ? 0u : (1u << 28));
    if (!(auiCurrentPass & mask) && !ForceZWrites) {
      RendererShadowState &s = currentState();
      if (s.eDepthStencilDepthMode != ::BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST) {
        s.uiDirty |= 4;
        s.eDepthStencilDepthMode = ::BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST;
      }
    }
    if (auiCurrentPass & (1u << 12)) {
      if (currentState().eDepthStencilDepthMode == 1)
        setDepthEx(13);
      else
        setDepthEx(12);
    }
    ConstantGroup *vertex = 0;
    if ((auiCurrentPass & (1u << 9)) && !(auiCurrentPass & (1u << 29))) {
      vertex = BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, ::BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);
      unsigned char slot = BSShader_pCurrentVertexShader->offset[22];
      Vec4 &out = slot != 255 ? vertex->at(slot) : BSGraphics_Renderer_GetShaderConstantPointer_tmp[0];
      const NiPoint3 &pos = currentState().PosAdjust;
      out.x = BSShaderManager_St_LoadedRange_r.x - pos.x;
      out.y = BSShaderManager_St_LoadedRange_r.y - pos.y;
      out.z = BSShaderManager_St_LoadedRange_r.z - 15.0f;
      out.w = BSShaderManager_St_LoadedRange_r.w - 15.0f;
    }
    if (auiCurrentPass & (1u << 29)) {
      if (!vertex)
        vertex = BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, ::BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);
      const NiPoint3 &pos = currentState().PosAdjust;
      unsigned char slot = BSShader_pCurrentVertexShader->offset[41];
      Vec4 *out = slot != 255 ? &vertex->at(slot) : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
      ClipVolume adjustedClipVolume;
      const float x = BSShaderManager_St_ClipVolume_0_x.center.x - pos.x;
      const float y = BSShaderManager_St_ClipVolume_0_x.center.y - pos.y;
      const float z = BSShaderManager_St_ClipVolume_0_x.center.z - pos.z;
      adjustedClipVolume.center = NiPoint3(x, y, z);
      adjustedClipVolume.extent = BSShaderManager_St_ClipVolume_0_x.extent;
      memcpy_s(out, sizeof(NiPoint3), &adjustedClipVolume.center,
               sizeof(NiPoint3));
      memcpy_s(out + 1, sizeof(NiPoint3), &adjustedClipVolume.extent,
               sizeof(NiPoint3));
    }
    if (vertex)
      applyGroup(vertex, 0, true);
    if (auiCurrentPass & (1u << 5)) {
      for (unsigned slot = 0; slot < 16; ++slot) {
        setResource(slot, BSGraphics_gState_pDefaultHeightMap_m_pObject);
        setAddressMode(currentState(), slot, 3);
        setFilterMode(currentState(), slot, 3);
      }
      setSampler(15, 3, 1);
    }
    unsigned char slot = BSShader_pCurrentPixelShader->offset[18];
    if (slot != 255) {
      Vec4 &out = pixel->at(slot);
      out.x = fLODLandSpecPower_uValue_str;
      out.y = fLODLandSpecScale_uValue_str;
      const NiPoint3 &pos = currentState().PosAdjust;
      out.z = pos.x;
      out.w = pos.y;
    }
    if ((auiCurrentPass & (1u << 16)) && !(auiCurrentPass & (1u << 11)))
      BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 4, BSShaderManager_St_uiPipboyScreenTarget, false);
    if (BSShader_pCurrentVertexShader->offset[21] != 255) {
      ConstantGroup *material = BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, ::BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
      unsigned char offset = BSShader_pCurrentVertexShader->offset[21];
      Vec4 &out = offset != 255 ? material->at(offset) : BSGraphics_Renderer_GetShaderConstantPointer_tmp[0];
      out.x = 0;
      out.y = 0;
      out.z = 1;
      out.w = 1;
      applyGroup(material, 1, true);
      bTextureTransformOff = true;
    }
    if ((auiCurrentPass & (1u << 23)) && !(auiCurrentPass & (1u << 10))) {
      unsigned char offset = BSShader_pCurrentPixelShader->offset[16];
      Vec4 &out = offset != 255 ? pixel->at(offset) : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[0];
      out.x = fPipboyScreenGlassDepth_uValue_str;
      out.y = fPipboyScreenGlassRefractStrength_uValue_str;
      out.z = BSShaderManager_St_fPipboyScreenDiffuseIntensityWA;
      out.w = BSShaderManager_St_fPipboyScreenEmitIntensityWA;
      BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 4, BSShaderManager_St_uiPipboyScreenTarget, false);
      setSampler(4, 0, 3);
    }
    slot = BSShader_pCurrentPixelShader->offset[6];
    if (slot != 255) {
      Vec4 &out = pixel->at(slot);
      out.x = BSShaderManager_St->scale;
      out.y = 0;
      out.z = 0;
      out.w = 0;
    }
    applyGroup(pixel, 0, false);
  }
  return success;
}
}   // namespace ns_BSDFPrePassShader_SetupTechnique
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142863910  bsshader/shaders/BSDFPrePassShader.cpp:665
namespace ns_BSDFPrePassShader_RestoreMaterial {
class BSShaderMaterial;

class BSDFPrePassShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDFPrePassShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSDFPrePassShader_RestoreMaterial

// @f4 0x142863920  bsshader/shaders/BSDFPrePassShader.cpp:669
namespace ns_BSDFPrePassShader_SetupMaterialSecondary {
struct TextureResource {
    void *view;
    unsigned char resourceData[0x34];
    unsigned char minimumLod;
};

struct SourceTexture {
    unsigned char textureData[0x38];
    TextureResource *resource;
};

struct MaterialTextures {
    unsigned char materialData[0x48];
    SourceTexture *slot9;
    SourceTexture *slot10;
    SourceTexture *otherTexture;
    SourceTexture *slot11;
    unsigned char textureData[0x58];
    SourceTexture *slot7;
};

struct TextureStageState {
    unsigned addressMode[16];
    unsigned filterMode[16];
    void *views[16];
    unsigned minimumLod[16];

    void setResource(unsigned slot, const TextureResource *resource, void *view, unsigned &viewsDirty,
                     unsigned &samplersDirty) {
        if (views[slot] != view) {
            viewsDirty |= 1u << slot;
            views[slot] = view;
            if (resource && minimumLod[slot] != resource->minimumLod) {
                minimumLod[slot] = resource->minimumLod;
                samplersDirty |= 1u << slot;
            }
        }
    }

    void setSampler(unsigned slot, unsigned address, unsigned filter, unsigned &dirty) {
        if (addressMode[slot] != address) {
            dirty |= 1u << slot;
            addressMode[slot] = address;
        }
        if (filterMode[slot] != filter) {
            dirty |= 1u << slot;
            filterMode[slot] = filter;
        }
    }
};

struct TexturePipelineState {
    unsigned renderFlags[3];
    unsigned pixelViewsDirty, pixelSamplersDirty;
    unsigned vertexViewsDirty, vertexSamplersDirty;
    unsigned char pipelineData[0x220 - 0x1c];
    TextureStageState pixel;
    TextureStageState vertex;
};

struct ShaderContext {
    unsigned char contextData[0x1b70];
    TexturePipelineState state;
};

extern __declspec(thread) ShaderContext *BSGraphics_pCurContext;
extern ShaderContext *BSGraphics_pDefaultContext;

inline TexturePipelineState &CurrentTextureState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct BSDFPrePassShader {
    unsigned char shaderData[0x118];
    unsigned flags;
    void SetupMaterial(const MaterialTextures *material);
};

// src: RTTI BSDFPrePassShader, material texture bindings in virtual slot 6
void BSDFPrePassShader::SetupMaterial(const MaterialTextures *apMaterial) {
    if ((flags & (1u << 21)) || (flags & (1u << 22))) {
        {
            const TextureResource *resource = apMaterial->slot9 ? apMaterial->slot9->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.vertex.setResource(9, resource, view, bindings.vertexViewsDirty, bindings.vertexSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.vertex.setSampler(9, 3, 1, samplers.vertexSamplersDirty);
        }
        {
            const TextureResource *resource = apMaterial->slot10 ? apMaterial->slot10->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.vertex.setResource(10, resource, view, bindings.vertexViewsDirty, bindings.vertexSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.vertex.setSampler(10, 3, 1, samplers.vertexSamplersDirty);
        }
        {
            const TextureResource *resource = apMaterial->slot11 ? apMaterial->slot11->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.vertex.setResource(11, resource, view, bindings.vertexViewsDirty, bindings.vertexSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.vertex.setSampler(11, 3, 1, samplers.vertexSamplersDirty);
        }
        {
            const TextureResource *resource = apMaterial->slot7 ? apMaterial->slot7->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.pixel.setResource(7, resource, view, bindings.pixelViewsDirty, bindings.pixelSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.pixel.setSampler(7, 3, 1, samplers.pixelSamplersDirty);
        }
    }
}
}   // namespace ns_BSDFPrePassShader_SetupMaterialSecondary

// @f4 0x142867750  bsshader/shaders/BSDFPrePassShader.cpp:2294
namespace ns_BSDFPrePassShader_RestoreGeometry {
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

namespace BSGraphics {
class StructuredBuffer;
class IndexBuffer;
class ByteBuffer;
class Renderer {
public:
    void VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
    void PSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
    void VSSetBufferSR(unsigned int aSlot, ByteBuffer* apBuffer);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSGraphics_Renderer_VSSetBufferSR_VertexBuffer(BSGraphics::Renderer* self, unsigned int aSlot, BSGraphics::IndexBuffer* apBuffer);
extern void BSGraphics_Renderer_VSSetBufferSR_IndexBuffer(BSGraphics::Renderer* self, unsigned int aSlot, BSGraphics::IndexBuffer* apBuffer);

class BSShaderProperty {
public:
    unsigned char propertyData[0x30];
    unsigned __int64 Flags;
};

class BSRenderPass {
public:
    void* pCommandBuffer;
    void* pShader;
    BSShaderProperty* pShaderProperty;
    void* pGeometry;
    void* pInstanceData;
    unsigned char passState[0x24];
    unsigned char ucPassType;
};


class BSDFPrePassShader : public BSShader {
public:
    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;
    virtual void RestoreGeometry(BSRenderPass* apCurrentPass);
};

// src: PC_PDB_2019 0x142867750
void BSDFPrePassShader::RestoreGeometry(BSRenderPass* apCurrentPass)
{
    if ((apCurrentPass->pShaderProperty->Flags & 0x2000000000000ull) > 0) {
        RenderPassState& state = CurrentPassState();
        if (state.blendMode != 0) {
            state.dirty |= 16;
            state.blendMode = 0;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.blendMode != 0) {
            state.dirty |= 16;
            state.blendMode = 0;
        }
    }
    if (apCurrentPass->ucPassType == 10) {
        RenderPassState& state = CurrentPassState();
        if (state.stencilMode != 0 || state.stencilReference != 255) {
            state.dirty |= 4;
            state.stencilMode = 0;
            state.stencilReference = 255;
        }
    }
    if ((apCurrentPass->pShaderProperty->Flags & 0x1000000000ull) > 0) {
        RenderPassState& state = CurrentPassState();
        if (state.cullMode != 1) {
            state.dirty |= 8;
            state.cullMode = 1;
        }
    }
    if (apCurrentPass->pInstanceData && (uiCurrentTechniqueID & 0x20)) {
        BSGraphics_gRenderer.VSSetStructuredBufferSR(6, 0);
        BSGraphics_gRenderer.VSSetStructuredBufferSR(5, 0);
        BSGraphics_gRenderer.PSSetStructuredBufferSR(6, 0);
        BSGraphics_gRenderer.PSSetStructuredBufferSR(5, 0);
    }
    if ((uiCurrentTechniqueID & (1u << 28)) && (uiCurrentTechniqueID & (1u << 27))) {
        BSGraphics_Renderer_VSSetBufferSR_VertexBuffer(&BSGraphics_gRenderer, 4, 0);
        BSGraphics_Renderer_VSSetBufferSR_IndexBuffer(&BSGraphics_gRenderer, 6, 0);
        BSGraphics_gRenderer.VSSetBufferSR(7, 0);
        BSGraphics_gRenderer.VSSetStructuredBufferSR(8, 0);
    }
}
}   // namespace ns_BSDFPrePassShader_RestoreGeometry

// @f4 0x142867950  bsshader/shaders/BSDFPrePassShader.cpp:2347
void BSDFPrePassShader_GetTechniqueName(const void* shader, unsigned int flags, char* name, unsigned int capacity)
{
    strcpy_s(name, capacity, "PP");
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
    if (flags & (1u << 6))
        strcat_s(name, capacity, "E");
    if (flags & (1u << 7))
        strcat_s(name, capacity, "G");
    if (flags & (1u << 8))
        strcat_s(name, capacity, "At");
    if (flags & (1u << 9))
        strcat_s(name, capacity, "Lodl");
    if (flags & (1u << 10))
        strcat_s(name, capacity, "Tree");
    if (flags & (1u << 11))
        strcat_s(name, capacity, "Lodi");
    if (flags & (1u << 12))
        strcat_s(name, capacity, "Clm");
    if (flags & (1u << 13))
        strcat_s(name, capacity, "Msn");
    if (flags & (1u << 14))
        strcat_s(name, capacity, "Glow");
    if (flags & (1u << 15))
        strcat_s(name, capacity, "Blnd");
    if (flags & (1u << 16))
        strcat_s(name, capacity, "Ms");
    if (flags & (1u << 17))
        strcat_s(name, capacity, "H");
    if (flags & (1u << 18))
        strcat_s(name, capacity, "St");
    if (flags & (1u << 19))
        strcat_s(name, capacity, "Th");
    if (flags & (1u << 20))
        strcat_s(name, capacity, "Tn");
    if (flags & (1u << 21))
        strcat_s(name, capacity, "D");
    if (flags & (1u << 22))
        strcat_s(name, capacity, "Dm");
    if (flags & (1u << 23))
        strcat_s(name, capacity, "Ps");
    if (flags & (1u << 24))
        strcat_s(name, capacity, "Aam");
    if (flags & (1u << 25))
        strcat_s(name, capacity, "Llodb");
    if (flags & (1u << 26))
        strcat_s(name, capacity, "Gr");
    if (flags & (1u << 27))
        strcat_s(name, capacity, "I");
    if (flags & (1u << 28))
        strcat_s(name, capacity, "C");
    if (flags & (1u << 29))
        strcat_s(name, capacity, "Cv");
    if (flags & (1u << 30))
        strcat_s(name, capacity, "Bt");
    if (flags & (1u << 31))
        strcat_s(name, capacity, "Face");
}

// @f4 0x142867cc0  bsshader/shaders/BSDFPrePassShader.cpp:225
namespace ns_BSDFPrePassShader_SetDefaultZMode {
// BSDFPrePassShader_SetDefaultZMode: stores the given 32-bit value in the global DefaultDepthMode.
// src: reasoned (name unknown)
extern uint32_t DefaultDepthMode;

void BSDFPrePassShader_SetDefaultZMode(uint32_t aMode)
{
    DefaultDepthMode = aMode;
}
}   // namespace ns_BSDFPrePassShader_SetDefaultZMode

// @f4 0x142867cd0  bsshader/shaders/BSDFPrePassShader.cpp:2334
class BSDFPrePassShader;

unsigned int BSDFPrePassShader_GetBonesVertexConstant(const BSDFPrePassShader*)
{
    return 26u;
}

// @f4 0x142867ce0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSDFPrePassShader_lambda_b1b998a0_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x142867cf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDFPrePassShader_lambda_b1b998a0_operator_call {
struct BSResource_Entry;

struct BSResource_RHandleType
{
    unsigned int pEntry; // src: PDB 1.10.155
};

extern void *BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_Streamer_RescheduleEntry_NiTexture(void *streamer, BSResource_Entry *entry, unsigned int pEntry);

bool __fastcall BSDFPrePassShader_lambda_b1b998a0_operator_call(  // src: PDB 1.10.155
    const BSResource_RHandleType *handle,
    BSResource_Entry **aHandle)
{
    BSResource_Entry *v2 = *aHandle;
    if (v2 != nullptr)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((void *)((uintptr_t)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200), v2, handle->pEntry);
    }
    return false;
}
}   // namespace ns_BSDFPrePassShader_lambda_b1b998a0_operator_call

// @f4 0x142867d80  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSDFPrePassShader_lambda_f86af920_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x142867da0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDFPrePassShader_lambda_f86af920_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSDFPrePassShader_lambda_f86af920_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSDFPrePassShader_lambda_f86af920_helper_func_cdecl

// @f4 0x142867ec0
namespace ns_BSDFPrePassShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSDFPrePassShader (src: RTTI)
struct BSDFPrePassShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSDFPrePassShader@@6B@
extern const void* const BSDFPrePassShader_vftable_NiRefObject[];
// src: RTTI vtable ??_7BSDFPrePassShader@@6BBSReloadShaderI@@@
extern const void* const BSDFPrePassShader_vftable_BSReloadShaderI[];
extern void* BSDFPrePassShader_pInstance;
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSDFPrePassShader vtable)
BSDFPrePassShader* BSDFPrePassShader_ScalarDeletingDestructor(BSDFPrePassShader* object, uint32_t flags)
{
    object->vtable = BSDFPrePassShader_vftable_NiRefObject;
    object->vtableBSReloadShaderI = BSDFPrePassShader_vftable_BSReloadShaderI;
    BSDFPrePassShader_pInstance = 0;
    BSShader_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSDFPrePassShader_scalar_deleting_dtor

// @f4 0x142867f40  bsgraphics/win32/BSGraphicsRenderer.inl:1747
namespace ns_BSGraphics_Renderer_ApplyConstantGroupDS {
class ID3D11DeviceContext;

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
	virtual void VSSetConstantBuffers();
	virtual void PSSetShaderResources();
	virtual void PSSetShader();
	virtual void PSSetSamplers();
	virtual void VSSetShader();
	virtual void DrawIndexed();
	virtual void Draw();
	virtual void Map();
	virtual void Unmap();
	virtual void PSSetConstantBuffers();
	virtual void IASetInputLayout();
	virtual void IASetVertexBuffers();
	virtual void IASetIndexBuffer();
	virtual void DrawIndexedInstanced();
	virtual void DrawInstanced();
	virtual void GSSetConstantBuffers();
	virtual void GSSetShader();
	virtual void IASetPrimitiveTopology();
	virtual void VSSetShaderResources();
	virtual void VSSetSamplers();
	virtual void Begin();
	virtual void End();
	virtual void GetData();
	virtual void SetPredication();
	virtual void GSSetShaderResources();
	virtual void GSSetSamplers();
	virtual void OMSetRenderTargets();
	virtual void OMSetRenderTargetsAndUnorderedAccessViews();
	virtual void OMSetBlendState();
	virtual void OMSetDepthStencilState();
	virtual void SOSetTargets();
	virtual void DrawAuto();
	virtual void DrawIndexedInstancedIndirect();
	virtual void DrawInstancedIndirect();
	virtual void Dispatch();
	virtual void DispatchIndirect();
	virtual void RSSetState();
	virtual void RSSetViewports();
	virtual void RSSetScissorRects();
	virtual void CopySubresourceRegion();
	virtual void CopyResource();
	virtual void UpdateSubresource();
	virtual void CopyStructureCount();
	virtual void ClearRenderTargetView();
	virtual void ClearUnorderedAccessViewUint();
	virtual void ClearUnorderedAccessViewFloat();
	virtual void ClearDepthStencilView();
	virtual void GenerateMips();
	virtual void SetResourceMinLOD();
	virtual void GetResourceMinLOD();
	virtual void ResolveSubresource();
	virtual void ExecuteCommandList();
	virtual void HSSetShaderResources();
	virtual void HSSetShader();
	virtual void HSSetSamplers();
	virtual void HSSetConstantBuffers();
	virtual void DSSetShaderResources();
	virtual void DSSetShader();
	virtual void DSSetSamplers();
	virtual void DSSetConstantBuffers(unsigned int, unsigned int, unsigned __int64);
};

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
void BSGraphics_CheckCurrentThread();

void BSGraphics_Renderer_ApplyConstantGroupDS(void*, unsigned __int64 apConstantGroup, unsigned int aeLevel)
{
	BSGraphics_CheckCurrentThread();
	BSGraphics_pContext->DSSetConstantBuffers((unsigned int)aeLevel, 1, apConstantGroup);
}
}   // namespace ns_BSGraphics_Renderer_ApplyConstantGroupDS

// @f4 0x142867f90  bsgraphics/win32/BSGraphicsRenderer.inl:1742
namespace ns_BSGraphics_Renderer_ApplyConstantGroupHS {
class ID3D11DeviceContext;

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
	virtual void VSSetConstantBuffers();
	virtual void PSSetShaderResources();
	virtual void PSSetShader();
	virtual void PSSetSamplers();
	virtual void VSSetShader();
	virtual void DrawIndexed();
	virtual void Draw();
	virtual void Map();
	virtual void Unmap();
	virtual void PSSetConstantBuffers();
	virtual void IASetInputLayout();
	virtual void IASetVertexBuffers();
	virtual void IASetIndexBuffer();
	virtual void DrawIndexedInstanced();
	virtual void DrawInstanced();
	virtual void GSSetConstantBuffers();
	virtual void GSSetShader();
	virtual void IASetPrimitiveTopology();
	virtual void VSSetShaderResources();
	virtual void VSSetSamplers();
	virtual void Begin();
	virtual void End();
	virtual void GetData();
	virtual void SetPredication();
	virtual void GSSetShaderResources();
	virtual void GSSetSamplers();
	virtual void OMSetRenderTargets();
	virtual void OMSetRenderTargetsAndUnorderedAccessViews();
	virtual void OMSetBlendState();
	virtual void OMSetDepthStencilState();
	virtual void SOSetTargets();
	virtual void DrawAuto();
	virtual void DrawIndexedInstancedIndirect();
	virtual void DrawInstancedIndirect();
	virtual void Dispatch();
	virtual void DispatchIndirect();
	virtual void RSSetState();
	virtual void RSSetViewports();
	virtual void RSSetScissorRects();
	virtual void CopySubresourceRegion();
	virtual void CopyResource();
	virtual void UpdateSubresource();
	virtual void CopyStructureCount();
	virtual void ClearRenderTargetView();
	virtual void ClearUnorderedAccessViewUint();
	virtual void ClearUnorderedAccessViewFloat();
	virtual void ClearDepthStencilView();
	virtual void GenerateMips();
	virtual void SetResourceMinLOD();
	virtual void GetResourceMinLOD();
	virtual void ResolveSubresource();
	virtual void ExecuteCommandList();
	virtual void HSSetShaderResources();
	virtual void HSSetShader();
	virtual void HSSetSamplers();
	virtual void HSSetConstantBuffers(unsigned int, unsigned int, unsigned __int64);
};

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
void BSGraphics_CheckCurrentThread();

void BSGraphics_Renderer_ApplyConstantGroupHS(void*, unsigned __int64 apConstantGroup, unsigned int aeLevel)
{
	BSGraphics_CheckCurrentThread();
	BSGraphics_pContext->HSSetConstantBuffers((unsigned int)aeLevel, 1, apConstantGroup);
}
}   // namespace ns_BSGraphics_Renderer_ApplyConstantGroupHS

// @f4 0x142868320  bsgraphics/win32/BSGraphicsRenderer.inl:1556
namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_DomainShader {
struct ConstantGroup;
class ID3D11DeviceContext;
struct Localm18;

struct ConstantGroup
{
	unsigned __int64 pBuffer;
	unsigned __int64 pData;
};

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
	virtual void VSSetConstantBuffers();
	virtual void PSSetShaderResources();
	virtual void PSSetShader();
	virtual void PSSetSamplers();
	virtual void VSSetShader();
	virtual void DrawIndexed();
	virtual void Draw();
	virtual void Map(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void Unmap();
	virtual void PSSetConstantBuffers();
	virtual void IASetInputLayout();
	virtual void IASetVertexBuffers();
	virtual void IASetIndexBuffer();
	virtual void DrawIndexedInstanced();
	virtual void DrawInstanced();
	virtual void GSSetConstantBuffers();
	virtual void GSSetShader();
	virtual void IASetPrimitiveTopology();
	virtual void VSSetShaderResources();
	virtual void VSSetSamplers();
	virtual void Begin();
	virtual void End();
	virtual void GetData();
	virtual void SetPredication();
	virtual void GSSetShaderResources();
	virtual void GSSetSamplers();
	virtual void OMSetRenderTargets();
	virtual void OMSetRenderTargetsAndUnorderedAccessViews();
	virtual void OMSetBlendState();
	virtual void OMSetDepthStencilState();
	virtual void SOSetTargets();
	virtual void DrawAuto();
	virtual void DrawIndexedInstancedIndirect();
	virtual void DrawInstancedIndirect();
	virtual void Dispatch();
	virtual void DispatchIndirect();
	virtual void RSSetState();
	virtual void RSSetViewports();
	virtual void RSSetScissorRects();
	virtual void CopySubresourceRegion();
	virtual void CopyResource();
	virtual void UpdateSubresource();
	virtual void CopyStructureCount();
	virtual void ClearRenderTargetView();
	virtual void ClearUnorderedAccessViewUint();
	virtual void ClearUnorderedAccessViewFloat();
	virtual void ClearDepthStencilView();
	virtual void GenerateMips();
	virtual void SetResourceMinLOD();
	virtual void GetResourceMinLOD();
	virtual void ResolveSubresource();
	virtual void ExecuteCommandList();
	virtual void HSSetShaderResources();
	virtual void HSSetShader();
	virtual void HSSetSamplers();
	virtual void HSSetConstantBuffers();
	virtual void DSSetShaderResources();
	virtual void DSSetShader();
	virtual void DSSetSamplers();
	virtual void DSSetConstantBuffers(unsigned int, unsigned int, ConstantGroup*);
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

extern __declspec(thread) unsigned __int64 BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
void BSGraphics_CheckCurrentThread();
ConstantGroup* BSGraphics_Context_GetConstantBuffer_DomainShader(unsigned __int64, unsigned __int64, unsigned int);

ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_DomainShader(void*, unsigned __int64 apShader, unsigned int aeLevel)
{
	Localm18 mappedData;
	BSGraphics_CheckCurrentThread();
	ConstantGroup* domainShader = BSGraphics_Context_GetConstantBuffer_DomainShader(BSGraphics_pCurContext, apShader, (unsigned int)aeLevel);
	if (domainShader->pBuffer)
	{
	BSGraphics_pContext->DSSetConstantBuffers((unsigned int)aeLevel, 1, domainShader);
	BSGraphics_pContext->Map(domainShader->pBuffer, 0, 4, 0, &mappedData);
	domainShader->pData = mappedData.u0;
	}
	return domainShader;
}
}   // namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_DomainShader

// @f4 0x1428683e0  bsgraphics/win32/BSGraphicsRenderer.inl:1538
namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_HullShader {
struct ConstantGroup;
class ID3D11DeviceContext;
struct Localm18;

struct ConstantGroup
{
	unsigned __int64 pBuffer;
	unsigned __int64 pData;
};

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
	virtual void VSSetConstantBuffers();
	virtual void PSSetShaderResources();
	virtual void PSSetShader();
	virtual void PSSetSamplers();
	virtual void VSSetShader();
	virtual void DrawIndexed();
	virtual void Draw();
	virtual void Map(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void Unmap();
	virtual void PSSetConstantBuffers();
	virtual void IASetInputLayout();
	virtual void IASetVertexBuffers();
	virtual void IASetIndexBuffer();
	virtual void DrawIndexedInstanced();
	virtual void DrawInstanced();
	virtual void GSSetConstantBuffers();
	virtual void GSSetShader();
	virtual void IASetPrimitiveTopology();
	virtual void VSSetShaderResources();
	virtual void VSSetSamplers();
	virtual void Begin();
	virtual void End();
	virtual void GetData();
	virtual void SetPredication();
	virtual void GSSetShaderResources();
	virtual void GSSetSamplers();
	virtual void OMSetRenderTargets();
	virtual void OMSetRenderTargetsAndUnorderedAccessViews();
	virtual void OMSetBlendState();
	virtual void OMSetDepthStencilState();
	virtual void SOSetTargets();
	virtual void DrawAuto();
	virtual void DrawIndexedInstancedIndirect();
	virtual void DrawInstancedIndirect();
	virtual void Dispatch();
	virtual void DispatchIndirect();
	virtual void RSSetState();
	virtual void RSSetViewports();
	virtual void RSSetScissorRects();
	virtual void CopySubresourceRegion();
	virtual void CopyResource();
	virtual void UpdateSubresource();
	virtual void CopyStructureCount();
	virtual void ClearRenderTargetView();
	virtual void ClearUnorderedAccessViewUint();
	virtual void ClearUnorderedAccessViewFloat();
	virtual void ClearDepthStencilView();
	virtual void GenerateMips();
	virtual void SetResourceMinLOD();
	virtual void GetResourceMinLOD();
	virtual void ResolveSubresource();
	virtual void ExecuteCommandList();
	virtual void HSSetShaderResources();
	virtual void HSSetShader();
	virtual void HSSetSamplers();
	virtual void HSSetConstantBuffers(unsigned int, unsigned int, ConstantGroup*);
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

extern __declspec(thread) unsigned __int64 BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
void BSGraphics_CheckCurrentThread();
ConstantGroup* BSGraphics_Context_GetConstantBuffer_HullShader(unsigned __int64, unsigned __int64, unsigned int);

ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_HullShader(void*, unsigned __int64 apShader, unsigned int aeLevel)
{
	Localm18 mappedData;
	BSGraphics_CheckCurrentThread();
	ConstantGroup* hullShader = BSGraphics_Context_GetConstantBuffer_HullShader(BSGraphics_pCurContext, apShader, (unsigned int)aeLevel);
	if (hullShader->pBuffer)
	{
	BSGraphics_pContext->HSSetConstantBuffers((unsigned int)aeLevel, 1, hullShader);
	BSGraphics_pContext->Map(hullShader->pBuffer, 0, 4, 0, &mappedData);
	hullShader->pData = mappedData.u0;
	}
	return hullShader;
}
}   // namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_HullShader

// @f4 0x1428688f0  bsgraphics/win32/BSGraphicsRenderer.inl:644
namespace ns_BSGraphics_Renderer_SetDSTextureMode {
extern unsigned __int64 BSGraphics_pDefaultContext;
extern __declspec(thread) void* BSGraphics_pCurContext;

namespace BSGraphics {

enum TextureAddressMode {
    TAM_WRAP = 0,
    TAM_CLAMP = 1,
    TAM_MIRROR = 2,
    TAM_BORDER = 3
};

enum TextureFilterMode {
    TFM_POINT = 0,
    TFM_BILINEAR = 1,
    TFM_TRILINEAR = 2,
    TFM_ANISOTROPIC = 3
};

struct RendererShadowState {
    unsigned char pad0[0x10];
    unsigned int uiDSTextureStateDirty;
    unsigned char pad14[0x20c];
    TextureAddressMode eDSTextureAddressMode[16];
    TextureFilterMode eDSTextureFilterMode[16];
};

struct Context {
    unsigned char pad[0x1b70];
    RendererShadowState ShadowState;
};

class Renderer {
public:
    void SetDSTextureMode(unsigned int auiStage, TextureAddressMode aeAddrMode, TextureFilterMode aeFilterMode);
};

} // namespace BSGraphics

void BSGraphics::Renderer::SetDSTextureMode(unsigned int auiStage, BSGraphics::TextureAddressMode aeAddrMode, BSGraphics::TextureFilterMode aeFilterMode) // src: PC_PDB_2019 0x1428688f0
{
    void* tlsContext = BSGraphics_pCurContext;
    BSGraphics::Context* context;
    BSGraphics::RendererShadowState* shadowState;
    if (tlsContext != nullptr) {
        context = (BSGraphics::Context*)tlsContext;
        shadowState = &context->ShadowState;
    } else {
        context = (BSGraphics::Context*)BSGraphics_pDefaultContext;
        shadowState = &context->ShadowState;
    }

    unsigned int bit = 1u;
    if (shadowState->eDSTextureAddressMode[auiStage] != aeAddrMode) {
        shadowState->eDSTextureAddressMode[auiStage] = aeAddrMode;
        shadowState->uiDSTextureStateDirty |= bit << auiStage;
    }
    if (shadowState->eDSTextureFilterMode[auiStage] != aeFilterMode) {
        shadowState->eDSTextureFilterMode[auiStage] = aeFilterMode;
        shadowState->uiDSTextureStateDirty |= bit << auiStage;
    }
}
}   // namespace ns_BSGraphics_Renderer_SetDSTextureMode

// @f4 0x142b4cf70  bsshader/shaders/BSDFPrePassShader.cpp:97
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void atexit_atonexit(void (*callback)());
void atexit_spBoneTintingMaskTexture();

void init_spBoneTintingMaskTexture()
{
    atexit_atonexit(atexit_spBoneTintingMaskTexture);
}

// @f4 0x142b4cf80  bsshader/shaders/BSDFPrePassShader.cpp:98
namespace ns_init_spBoneTintingScanTexture {
void atexit_atonexit(void (*)());
void atexit_spBoneTintingScanTexture();

void init_spBoneTintingScanTexture()
{
    atexit_atonexit(atexit_spBoneTintingScanTexture);
}
}   // namespace ns_init_spBoneTintingScanTexture

// @f4 0x142c0a210
namespace ns_atexit_spBoneTintingMaskTexture {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* spBoneTintingMaskTexture;

void atexit_spBoneTintingMaskTexture()
{
    NiRefObject* object = spBoneTintingMaskTexture;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_spBoneTintingMaskTexture

// @f4 0x142c0a230
namespace ns_atexit_spBoneTintingScanTexture {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* spBoneTintingScanTexture;

void atexit_spBoneTintingScanTexture()
{
    NiRefObject* object = spBoneTintingScanTexture;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_spBoneTintingScanTexture

// @f4 0x142c0a250
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strBoneTintingED_BSDFPrePassShader;
void BSFixedString_dtor(void *object);

void atexit_BSDFPrePassShader_SetupGeometry_strBoneTintingED() { BSFixedString_dtor(&strBoneTintingED_BSDFPrePassShader); }
