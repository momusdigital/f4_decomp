// Functions of bsshader/shaders/BSLightingShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <math.h>
#include <string.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "shared/HandleOwner.h"
#include "shared/NiColor.h"
#include "shared/NiColorA.h"
#include "NiExtraData.h"
#include "NiPointer.h"
#include "fields/BSLightingShader.h"
#include "types/ID3D11Buffer.h"
#include "types/NiTimeController.h"
#include "types/BSRenderPass.h"
#include "types/BSFadeNode.h"
#include "types/BSEffectShaderData.h"
#include "types/BSShaderMaterial.h"
#include "NiObjectNET.h"
#include "types/NiProperty.h"
#include "types/NiShadeProperty.h"
#include "types/BSShaderProperty.h"
#include "types/BSLightingShaderProperty.h"
#include "NiPoint2.h"
#include "types/BSLightingShaderMaterialBase.h"
#include "enums/BSGraphics.h"

// @f4 0x14289ccf0  bsshader/shaders/BSLightingShader.cpp:135
namespace ns_BSLightingShader_ctor {
extern unsigned char str_Lighting[];
extern unsigned char BSLightingShader_vftable_NiRefObject[];
extern unsigned char BSLightingShader_vftable_BSReloadShaderI[];
extern unsigned char BSTScatterTableKernel_deadbeef[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern __int64 BSLightingShader_pInstance;
__int64 MemoryManager_Allocate(__int64, __int64, int, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSShader_ctor(__int64, __int64);

__int64 BSLightingShader_ctor(__int64 obj)
{
    unsigned int value;
    unsigned int count;
    unsigned int value2;
    __int64 ptr;
    unsigned int count2;
    __int64 cursor;
    BSShader_ctor(obj, (__int64)str_Lighting);
    value = 1;
    *(__int64*)obj = (__int64)BSLightingShader_vftable_NiRefObject;
    count = 31;
    *(__int64*)(obj + 0x10) = (__int64)BSLightingShader_vftable_BSReloadShaderI;
    again:
    value2 = count;
    --count;
    if (value2 != 0) {
        value += value;
        if (value < 256) goto again;
    }
    *(int *)&((fields::BSLightingShader *)obj)->PixelShaderPackageMap_uiSize = value;
    *(int *)&((fields::BSLightingShader *)obj)->PixelShaderPackageMap_uiFree = value;
    *(__int64 *)&((fields::BSLightingShader *)obj)->PixelShaderPackageMap_pTerminator = (__int64)BSTScatterTableKernel_deadbeef;
    *(int *)&((fields::BSLightingShader *)obj)->PixelShaderPackageMap_uiLastFree = value;
    if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
    }
    ptr = MemoryManager_Allocate((__int64)MemoryManager_Instance_cbuffer, (__int64)value << 4, 0, 0);
    *(__int64 *)&((fields::BSLightingShader *)obj)->PixelShaderPackageMap_pTable = ptr;
    if (ptr != 0) {
        count2 = *(int *)&((fields::BSLightingShader *)obj)->PixelShaderPackageMap_uiSize;
        if (count2 != 0) {
            cursor = ptr + 8;
            do {
                *(__int64*)cursor = 0;
                cursor += 16;
                --count2;
            } while (count2 != 0);
        }
    }
    ((fields::BSLightingShader *)obj)->iShaderType = 8;
    *(int *)&((fields::BSLightingShader *)obj)->uiFrameID = 0;
    BSLightingShader_pInstance = obj;
    return obj;
}
}   // namespace ns_BSLightingShader_ctor

// @f4 0x14289cdf0  bsshader/shaders/BSLightingShader.cpp:145
namespace ns_BSLightingShader_dtor {
struct BSLightingShader;

struct Member128_Object
{
	char data[0x8];
};

struct BSLightingShader
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x110];
	Member128_Object k128;
};

extern unsigned __int64 BSLightingShader_pInstance;
extern void* BSLightingShader_vftable_NiRefObject[];
extern void* BSLightingShader_vftable_BSReloadShaderI[];
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void*);
void BSShader_dtor(BSLightingShader*);

void BSLightingShader_dtor(BSLightingShader* apThis)
{
	apThis->pVtable = BSLightingShader_vftable_NiRefObject;
	apThis->pVtable10 = BSLightingShader_vftable_BSReloadShaderI;
	BSLightingShader_pInstance = 0;
	BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(&apThis->k128);
	BSShader_dtor(apThis);
}
}   // namespace ns_BSLightingShader_dtor

// @f4 0x14289ce40  bsshader/shaders/BSLightingShader.cpp:423
namespace ns_BSLightingShader_RestoreTechnique {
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

struct BSLightingShader {
    void RestoreTechnique(uint32_t technique);
};

extern char BSGraphics_gRenderTargetManager[];
void BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(void* target, int mode, int first, int second);
void BSShader_EndTechnique(BSLightingShader* shader);

void BSLightingShader::RestoreTechnique(uint32_t auiCurrentPass)
{
    BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(BSGraphics_gRenderTargetManager, 0xe, 0, 0);
    StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSLightingShader_RestoreTechnique

// @f4 0x14289cec0  bsshader/shaders/BSLightingShader.cpp:302
#pragma push_macro("WITH_STATE")
namespace ns_BSLightingShader_SetupTechnique {
// Sets up one image-space pass from a technique value: picks the two shaders, binds the
// vertex and pixel constant groups, sets per-technique texture and sampler state and
// uploads the constant buffers.

struct BSLightingShader {
    uint8_t unk00[0x11c];
    uint32_t uiCurrentTechniqueID;
};

struct ShaderLayout {
    uint8_t header[0x74];
    uint8_t extraSlot;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};

struct Texture {
    void* view;
    uint8_t unk08[0x34];
    uint8_t samplerMode;
};

struct TextureHolder {
    uint8_t unk00[0x38];
    Texture* texture;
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
    uint8_t unk1C[0x8c];
    uint32_t depthMode;
    uint8_t unkAC[0x24];
    uint32_t rasterMode;
    uint8_t unkD4[0x28c];
    uint32_t addressMode[16];
    uint32_t filterMode[16];
    void* textures[16];
    uint32_t samplerModes[16];
    uint8_t unk4A0[0x180];
    void* vertexBuffers[3];
    void* pixelBuffers[3];

    void SetRasterMode(uint32_t mode)
    {
        if (rasterMode != mode) {
            dirty |= 0x10;
            rasterMode = mode;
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
    void SetAddressModeB(uint32_t slot, uint32_t mode)
    {
        if (addressMode[slot] != mode) {
            addressMode[slot] = mode;
            samplersDirty |= 1u << slot;
        }
    }
    void SetFilterModeB(uint32_t slot, uint32_t mode)
    {
        if (filterMode[slot] != mode) {
            filterMode[slot] = mode;
            samplersDirty |= 1u << slot;
        }
    }
    void SetTexture(uint32_t slot, Texture* texture, void* view)
    {
        if (textures[slot] != view) {
            textures[slot] = view;
            texturesDirty |= 1u << slot;
            if (texture && samplerModes[slot] != texture->samplerMode) {
                samplerModes[slot] = texture->samplerMode;
                samplersDirty |= 1u << slot;
            }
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
extern ShaderLayout* BSShader_pCurrentVertexShader;
extern ShaderLayout* BSShader_pCurrentPixelShader;
extern TextureHolder* BSGraphics_gState_pDefaultHeightMap_m_pObject;
extern TextureHolder* BSGraphics_gState_pDefaultHighFreqNormalMap_m_pObject;
extern char BSShaderManager_bLODLandscapeNoise;
extern uint32_t BSShaderManager_St_uiPipboyScreenTarget;
extern float BSShaderManager_St_MenuScreenBlendParams_r[4];
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[4];
extern char BSGraphics_gRenderer;
extern char BSGraphics_gRenderTargetManager;

bool BSShader_BeginTechnique(void* pass, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
uint32_t BSLightingShaderMacros_GetVertexShaderID(uint32_t technique);
uint32_t BSLightingShaderMacros_GetPixelShaderID(uint32_t technique);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(void* owner, ShaderLayout* layout, uint32_t index);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(void* owner, ShaderLayout* layout, uint32_t index);
void BSLightingShader_MaterialSetupTextureFilterAniso(uint32_t mode);
void BSGraphics_Renderer_SetTexture_TextureAddressMode(void* owner, uint32_t slot, Texture* texture, uint32_t mode);
void BSGraphics_Renderer_SetTextureMode(void* owner, uint32_t slot, uint32_t address, uint32_t filter);
void BSLightingShader_TechniqueSetupConstantHighDetailRange(ConstantGroup* group);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(void* target, uint32_t slot, uint32_t id, uint32_t flags);
void BSGraphics_CheckCurrentThread();

#define WITH_STATE(call) { RenderState* st; if (BSGraphics_pCurContext) st = &BSGraphics_pCurContext->state; else st = &BSGraphics_pDefaultContext->state; st->call; }

uint32_t BSLightingShader_SetupTechnique(BSLightingShader* pass, uint32_t auiCurrentPass)
{
    uint32_t technique = auiCurrentPass;
    if ((technique & 0x3f00) == 0x1200 && !BSShaderManager_bLODLandscapeNoise)
        technique = (technique & 0xffffc9ff) | 0x900;
    uint32_t kind = (technique >> 8) & 0x3f;
    uint32_t vertexShader = BSLightingShaderMacros_GetVertexShaderID(technique);
    uint32_t pixelShader = BSLightingShaderMacros_GetPixelShaderID(technique);
    bool ready = BSShader_BeginTechnique(pass, vertexShader, 0, 0, pixelShader);
    if (ready) {
        pass->uiCurrentTechniqueID = technique;
        ConstantGroup* vertexGroup = BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);
        ConstantGroup* pixelGroup = BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);
        WITH_STATE(SetFilterMode(0, 3))
        WITH_STATE(SetFilterMode(1, 3))
        WITH_STATE(SetFilterMode(2, 3))
        switch (kind) {
        case 2:
            BSLightingShader_MaterialSetupTextureFilterAniso(6);
            break;
        case 1:
        case 16:
            BSLightingShader_MaterialSetupTextureFilterAniso(4);
            BSLightingShader_MaterialSetupTextureFilterAniso(5);
            break;
        case 3:
        case 7:
            BSLightingShader_MaterialSetupTextureFilterAniso(3);
            break;
        case 4:
            BSLightingShader_MaterialSetupTextureFilterAniso(12);
            break;
        case 14:
            BSGraphics_Renderer_SetTexture_TextureAddressMode(&BSGraphics_gRenderer, 10, BSGraphics_gState_pDefaultHighFreqNormalMap_m_pObject ? BSGraphics_gState_pDefaultHighFreqNormalMap_m_pObject->texture : 0, 3);
            { RenderState* st; if (BSGraphics_pCurContext) st = &BSGraphics_pCurContext->state; else st = &BSGraphics_pDefaultContext->state; uint32_t* f = &st->filterMode[10]; if (*f != 0) { *f = 0; st->samplersDirty |= 0x400; } }
            break;
        case 8:
        case 19: {
            for (uint32_t slot = 0; slot < 16; ++slot) {
                Texture* t = BSGraphics_gState_pDefaultHeightMap_m_pObject ? BSGraphics_gState_pDefaultHeightMap_m_pObject->texture : 0;
                void* view = t ? t->view : 0;
                WITH_STATE(SetTexture(slot, t, view))
                WITH_STATE(SetAddressModeB(slot, 3))
                WITH_STATE(SetFilterModeB(slot, 3))
            }
            RenderState& state = *(BSGraphics_pCurContext ? &BSGraphics_pCurContext->state : &BSGraphics_pDefaultContext->state);
            state.SetAddressMode(15, 3);
            state.SetFilterMode(15, 1);
            break;
        }
        case 9:
        case 18:
            BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 0, BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
            BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 1, BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
            BSLightingShader_TechniqueSetupConstantHighDetailRange(vertexGroup);
            break;
        }
        if ((technique & 0xa0) && kind != 12) {
            BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 12, BSShaderManager_St_uiPipboyScreenTarget, 0);
            uint8_t slot = BSShader_pCurrentPixelShader->extraSlot;
            float* target = slot != 0xff ? pixelGroup->data + slot : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
            memcpy_s(target, 16, BSShaderManager_St_MenuScreenBlendParams_r, 16);
        }
        BSGraphics_CheckCurrentThread();
        if (vertexGroup->buffer)
            BSGraphics_pContext->ops->unmap(BSGraphics_pContext, vertexGroup->buffer, 0);
        if (pixelGroup->buffer)
            BSGraphics_pContext->ops->unmap(BSGraphics_pContext, pixelGroup->buffer, 0);
        BSGraphics_CheckCurrentThread();
        RenderState& state = *(BSGraphics_pCurContext ? &BSGraphics_pCurContext->state : &BSGraphics_pDefaultContext->state);
        if (vertexGroup->buffer != state.vertexBuffers[0]) {
            BSGraphics_pContext->ops->vertexBuffer(BSGraphics_pContext, 0, 1, vertexGroup);
            state.vertexBuffers[0] = vertexGroup->buffer;
        }
        if (pixelGroup->buffer != state.pixelBuffers[0]) {
            BSGraphics_pContext->ops->pixelBuffer(BSGraphics_pContext, 0, 1, pixelGroup);
            state.pixelBuffers[0] = pixelGroup->buffer;
        }
    }
    WITH_STATE(SetRasterMode(2))
    return ready;
}
}   // namespace ns_BSLightingShader_SetupTechnique
#pragma pop_macro("WITH_STATE")

// @f4 0x14289d410  bsshader/shaders/BSLightingShader.cpp:439
namespace ns_BSLightingShader_SetupMaterial {
// BSLightingShader, virtual function slot 4: maps the shader constant buffers, sets the
// textures and constants each lighting technique needs for one material, then binds the buffers.

struct TextureView;
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureBinding {
    TextureView* view;

    uint8_t GetFormat()
    {
        const size_t formatOffset = 0x3c;
        return RenderField<uint8_t>(this, formatOffset);
    }
};

// A texture of a material: the renderer's binding sits at +0x38.
struct NiTexture {
    TextureBinding* GetBinding()
    {
        const size_t bindingOffset = 0x38;
        return RenderField<TextureBinding*>(this, bindingOffset);
    }
};

struct TextureStage {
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
    GpuBuffer* pBuffer;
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


// The lighting material (BSLightingShaderMaterialBase and its technique subclasses).
struct BSShaderMaterial {
    const void* methods;              // 00
    uint32_t uiRefCount;                // 08
    NiPoint2 texCoordOffset[2];         // 0c
    NiPoint2 texCoordScale[2];          // 1c

    BSShaderMaterial* GetLinkedMaterial()
    {
        typedef BSShaderMaterial* (*Method)(BSShaderMaterial*);
        return static_cast<const Method*>(methods)[9](this);
    }
    NiTexture*& GetTexture(size_t offset) { return RenderField<NiTexture*>(this, offset); }
    float& GetFloat(size_t offset) { return RenderField<float>(this, offset); }
};

struct BSLightingShader {
    uint32_t GetFlags() { return RenderField<uint32_t>(this, 0x11c); }
    void SetupMaterial(BSShaderMaterial* material);
};

struct Renderer;
extern Renderer BSGraphics_gRenderer;
extern ShaderBufferLayout* BSShader_pCurrentVertexShader;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[4];
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[4];
extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;
extern NiTexture* BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern float real_3f800000;
extern float real_400ccccd;
extern bool BSShaderManager_bDoLODTexBlend;
extern uint8_t* BSShaderManager_St;

void BSGraphics_CheckCurrentThread();
ConstantGroup* BSGraphics_Context_GetConstantBuffer_VertexShader(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
ConstantGroup* BSGraphics_Context_GetConstantBuffer_PixelShader(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_Renderer_SetTextureMode(Renderer* renderer, uint32_t slot, uint32_t addressMode, uint32_t filterMode);
void BSLightingShader_MaterialSetupTexture(uint32_t slot, NiTexture* texture, BSShaderMaterial* material, bool srgb);
void BSLightingShader_MaterialSetupVertexConstant_NiPoint3(ConstantGroup* slot, uint32_t parameter, const float* values);
void BSLightingShader_MaterialSetupMultiTextureLandscapeTextures(BSShaderMaterial* material);
void BSLightingShader_MaterialSetupConstantSpecular(ConstantGroup* slot, BSShaderMaterial* material);

static inline void MapSlot(ConstantGroup* slot)
{
    if (slot->pBuffer) {
        MappedBuffer mapped;
        BSGraphics_pContext->Map(slot->pBuffer, 0, 4, 0, &mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }
}

static inline NiTexture* TextureOrDefault(NiTexture* texture)
{
    if (texture)
        return texture;
    return BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
}

static inline void BindTextureOrDefault(uint32_t slot, NiTexture* const& texture, BSShaderMaterial* material)
{
    if (texture)
        BSLightingShader_MaterialSetupTexture(slot, texture, material, false);
    else
        BSLightingShader_MaterialSetupTexture(slot, BSGraphics_gState_pDefaultTextureNormalMap_m_pObject, material, false);
}

static inline void SetPixelFloat2(ConstantGroup* pixel, uint32_t parameter, float x, float y)
{
    float* values = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(parameter), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
    values[0] = x;
    values[1] = y;
}

static inline void SetPixelFloat4(ConstantGroup* pixel, uint32_t parameter, float x, float y, float z, float w)
{
    float* values = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(parameter), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
    values[0] = x;
    values[1] = y;
    values[2] = z;
    values[3] = w;
}

void BSLightingShader::SetupMaterial(BSShaderMaterial* apMaterial)
{
    ShaderBufferLayout* vertexLayout = BSShader_pCurrentVertexShader;
    BSGraphics_CheckCurrentThread();
    ConstantGroup* vertex = BSGraphics_Context_GetConstantBuffer_VertexShader(BSGraphics_pCurContext, vertexLayout, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    MapSlot(vertex);
    ShaderBufferLayout* pixelLayout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ConstantGroup* pixel = BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, pixelLayout, BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL);
    MapSlot(pixel);

    bool bindBaseTextures = true;
    switch ((GetFlags() >> 8) & 0x3f) {
    case 2:
        BSLightingShader_MaterialSetupTexture(6, apMaterial->GetTexture(0xc0), apMaterial, false);
        break;
    case 16:
        BSLightingShader_MaterialSetupTexture(4, apMaterial->GetTexture(0xc0), apMaterial, true);
        BindTextureOrDefault(5, apMaterial->GetTexture(0xc8), apMaterial);
        BSLightingShader_MaterialSetupVertexConstant_NiPoint3(vertex, 10, &apMaterial->GetFloat(0xd0));
        BSLightingShader_MaterialSetupVertexConstant_NiPoint3(vertex, 11, &apMaterial->GetFloat(0xdc));
        SetPixelFloat2(pixel, 0x13, apMaterial->GetFloat(0xe8), apMaterial->GetTexture(0xc8) ? real_3f800000 : 0.0f);
        break;
    case 1:
        if (BSShaderMaterial* linked = apMaterial->GetLinkedMaterial()) {
            BSLightingShader_MaterialSetupTexture(4, linked->GetTexture(0xc0), apMaterial, true);
            BindTextureOrDefault(5, linked->GetTexture(0xc8), apMaterial);
            SetPixelFloat2(pixel, 0x13, linked->GetFloat(0xd0), linked->GetTexture(0xc8) ? real_3f800000 : 0.0f);
        }
        break;
    case 3:
        BSLightingShader_MaterialSetupTexture(3, apMaterial->GetTexture(0xc0), apMaterial, false);
        break;
    case 7:
        BSLightingShader_MaterialSetupTexture(3, apMaterial->GetTexture(0xc0), apMaterial, false);
        SetPixelFloat2(pixel, 0x14, apMaterial->GetFloat(0xcc), apMaterial->GetFloat(0xc8));
        break;
    case 5: {
        float r = powf(apMaterial->GetFloat(0xc0), real_400ccccd);
        float g = powf(apMaterial->GetFloat(0xc4), real_400ccccd);
        float b = powf(apMaterial->GetFloat(0xc8), real_400ccccd);
        SetPixelFloat4(pixel, 0x15, r, g, b, apMaterial->GetFloat(0xcc));
        break;
    }
    case 6: {
        float r = powf(apMaterial->GetFloat(0xc0), real_400ccccd);
        float g = powf(apMaterial->GetFloat(0xc4), real_400ccccd);
        float b = powf(apMaterial->GetFloat(0xc8), real_400ccccd);
        float* values = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x15), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
        values[0] = r;
        values[1] = g;
        values[2] = b;
        break;
    }
    case 8:
    case 19:
        SetPixelFloat4(pixel, 0x18, apMaterial->GetFloat(0x180), apMaterial->GetFloat(0x184),
                       BSShaderManager_bDoLODTexBlend ? real_3f800000 : 0.0f, apMaterial->GetFloat(0x188));
        BSLightingShader_MaterialSetupMultiTextureLandscapeTextures(apMaterial);
        if (NiTexture* texture = apMaterial->GetTexture(0x160))
            BSLightingShader_MaterialSetupTexture(15, texture, apMaterial, false);
        bindBaseTextures = false;
        break;
    case 9:
    case 18:
        SetPixelFloat4(pixel, 0x18, apMaterial->GetFloat(0xe0), apMaterial->GetFloat(0xe4),
                       BSShaderManager_bDoLODTexBlend ? real_3f800000 : 0.0f, apMaterial->GetFloat(0xe8));
        if ((GetFlags() & 0x3f00) == 0x1200) {
            if (NiTexture* texture = apMaterial->GetTexture(0xd0))
                BSLightingShader_MaterialSetupTexture(15, texture, apMaterial, false);
            BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 15, BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
        }
        break;
    }

    if (GetFlags() & 0x40) {
        *pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x15), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2) = apMaterial->GetFloat(0xb8);
        NiTexture* texture = apMaterial->GetTexture(0x68);
        TextureBinding* binding;
        TextureView* view;
        if (texture) {
            binding = texture->GetBinding();
            view = binding ? binding->view : 0;
        } else {
            binding = 0;
            view = 0;
        }
        GetTextureStage().BindTexture(15, binding, view);
        GetTextureStage().SetAddressMode(15, 0);
        TextureStage& stage = GetTextureStage();
        stage.SetAddressMode(15, 0);
        stage.SetFilterMode(15, 1);
    }

    if (BSShader_pCurrentPixelShader->GetParameterIndex(0x16) != UINT8_MAX) {
        uint8_t* lighting = BSShaderManager_St;
        const float ambient = RenderField<float>(lighting, 0x2f8);
        float* first = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x16), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
        first[0] = ambient;
        first[1] = 0.0f;
        first[2] = 0.0f;
        first[3] = 0.0f;
        const float ambientScale = RenderField<float>(lighting, 0x2fc);
        float* second = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x17), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
        second[0] = ambientScale;
        second[1] = 0.0f;
        second[2] = 0.0f;
        second[3] = 0.0f;
    }

    float* texCoords = vertex->GetParameter(BSShader_pCurrentVertexShader->GetParameterIndex(0x15), BSGraphics_Renderer_GetShaderConstantPointer_tmp);
    texCoords[0] = apMaterial->texCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
    texCoords[1] = apMaterial->texCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
    texCoords[2] = apMaterial->texCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
    texCoords[3] = apMaterial->texCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
    BSLightingShader_MaterialSetupConstantSpecular(pixel, apMaterial);

    float* specular = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x1b), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
    specular[0] = apMaterial->GetFloat(0xac);
    specular[1] = apMaterial->GetFloat(0xb4);
    if (bindBaseTextures) {
        BSLightingShader_MaterialSetupTexture(0, apMaterial->GetTexture(0x48), apMaterial, false);
        BSLightingShader_MaterialSetupTexture(1, apMaterial->GetTexture(0x50), apMaterial, false);
        BSLightingShader_MaterialSetupTexture(2, apMaterial->GetTexture(0x60), apMaterial, false);
    }

    BSGraphics_CheckCurrentThread();
    if (vertex->pBuffer)
        BSGraphics_pContext->Unmap(vertex->pBuffer);
    if (pixel->pBuffer)
        BSGraphics_pContext->Unmap(pixel->pBuffer);
    BSGraphics_CheckCurrentThread();
    TextureStage& stage = GetTextureStage();
    const uint32_t constantBufferSlot = 1;
    if (vertex->pBuffer != stage.GetVertexConstantBuffer(constantBufferSlot)) {
        BSGraphics_pContext->BindVertexConstantBuffer(constantBufferSlot, &vertex->pBuffer);
        stage.GetVertexConstantBuffer(constantBufferSlot) = vertex->pBuffer;
    }
    if (pixel->pBuffer != stage.GetPixelConstantBuffer(constantBufferSlot)) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &pixel->pBuffer);
        stage.GetPixelConstantBuffer(constantBufferSlot) = pixel->pBuffer;
    }
}
}   // namespace ns_BSLightingShader_SetupMaterial

// @f4 0x14289dd00  bsshader/shaders/BSLightingShader.cpp:586
namespace ns_BSLightingShader_RestoreMaterial {
class BSShaderMaterial;

class BSLightingShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSLightingShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSLightingShader_RestoreMaterial

// @f4 0x14289e500  bsshader/shaders/BSLightingShader.cpp:771
namespace ns_BSLightingShader_RestoreGeometry {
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
    uint32_t& ModeBc() { return RenderField<uint32_t>(this, 0xbc); }
    uint32_t& StateAc() { return RenderField<uint32_t>(this, 0xac); }
    uint32_t& StateB4() { return RenderField<uint32_t>(this, 0xb4); }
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

struct LightingMaterial {
    uint64_t& Flags() { return RenderField<uint64_t>(this, 0x30); }
};

struct BSRenderPass {
    LightingMaterial*& Material() { return RenderField<LightingMaterial*>(this, 0x10); }
    uint8_t& Mode() { return RenderField<uint8_t>(this, 0x4c); }
};

struct BSLightingShader {
    void RestoreGeometry(BSRenderPass* pass);
};

void BSLightingShader::RestoreGeometry(BSRenderPass* apCurrentPass)
{
    LightingMaterial* material = apCurrentPass->Material();
    if (!((material->Flags() & 0x100000000ull) > 0) && apCurrentPass->Mode() != 3)
        StateOf(BSGraphics_pCurContext).SetBlendMode(3);
    if (!((material->Flags() & 0x80000000ull) > 0))
        StateOf(BSGraphics_pCurContext).SetBlendMode(3);
    if ((material->Flags() & 0x1000000000ull) > 0) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.ModeBc() != 1) {
            state.Dirty() |= 8;
            state.ModeBc() = 1;
        }
    }
    if (apCurrentPass->Mode() == 10) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.StateAc() != 0 || state.StateB4() != 0xff) {
            state.Dirty() |= 4;
            state.StateAc() = 0;
            state.StateB4() = 0xff;
        }
    }
    StateOf(BSGraphics_pCurContext).ClearViewAndSlot(14);
    StateOf(BSGraphics_pCurContext).ClearViewAndSlot(8);
}
}   // namespace ns_BSLightingShader_RestoreGeometry

// @f4 0x14289e6d0  bsshader/shaders/BSLightingShader.cpp:226
int BSLightingShader_FindLoadedTechniqueID(int callerValue, int value)
{
    (void)callerValue;
    return value;
}

// @f4 0x14289e6e0  bsshader/shaders/BSLightingShader.cpp:161
// inc dword ptr [rcx + 0x150]. // src: reasoned name

void BSLightingShader_IncrementFrameID(void* self, void* a2)
{
    ++(*(int *)&((fields::BSLightingShader *)self)->uiFrameID);
}

// @f4 0x14289e6f0  bsshader/shaders/BSLightingShader.cpp:1307
namespace ns_BSLightingShader_GetTechniqueName {
extern int BSsprintf(char * apDest, unsigned __int64 auiSize, char const * apFormat, ...);

class BSLightingShader
{
public:
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
};

// src: PC_PDB_2019 0x14289e6f0
void BSLightingShader::GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize)
{
    BSsprintf(apBuffer, auiBufferSize, "BSLighting");
    if (auiTechniqueID & 0x1)
        strcat_s(apBuffer, auiBufferSize, "Vc");
    if (auiTechniqueID & 0x2)
        strcat_s(apBuffer, auiBufferSize, "Sk");
    if (auiTechniqueID & 0x4)
        strcat_s(apBuffer, auiBufferSize, "Msn");
    if (auiTechniqueID & 0x8)
        strcat_s(apBuffer, auiBufferSize, "Projuv");
    if (auiTechniqueID & 0x20)
        strcat_s(apBuffer, auiBufferSize, "Pipboy");
    if (auiTechniqueID & 0x80)
        strcat_s(apBuffer, auiBufferSize, "Menu");
    switch ((auiTechniqueID >> 8) & 0x3F)
    {
    case 0:
        break;
    case 1:
        strcat_s(apBuffer, auiBufferSize, "Envmap");
        break;
    case 2:
        strcat_s(apBuffer, auiBufferSize, "Glowmap");
        break;
    case 3:
        strcat_s(apBuffer, auiBufferSize, "Parallax");
        break;
    case 4:
        strcat_s(apBuffer, auiBufferSize, "Face");
        break;
    case 5:
        strcat_s(apBuffer, auiBufferSize, "SkinTint");
        break;
    case 6:
        strcat_s(apBuffer, auiBufferSize, "Hair");
        break;
    case 7:
        strcat_s(apBuffer, auiBufferSize, "ParallaxOcc");
        break;
    case 8:
        strcat_s(apBuffer, auiBufferSize, "MTLand");
        break;
    case 19:
        strcat_s(apBuffer, auiBufferSize, "MTLandLODBlend");
        break;
    case 9:
        strcat_s(apBuffer, auiBufferSize, "LODLand");
        break;
    case 18:
        strcat_s(apBuffer, auiBufferSize, "LODLandNoise");
        break;
    case 11:
        strcat_s(apBuffer, auiBufferSize, "MultiLayerParallax");
        break;
    case 12:
        strcat_s(apBuffer, auiBufferSize, "Tree");
        break;
    case 13:
        strcat_s(apBuffer, auiBufferSize, "LODObj");
        break;
    case 15:
        strcat_s(apBuffer, auiBufferSize, "LODObjHD");
        break;
    case 14:
        strcat_s(apBuffer, auiBufferSize, "MultiIndexTriShapeSnow");
        break;
    case 16:
        strcat_s(apBuffer, auiBufferSize, "Eye");
        break;
    default:
        strcat_s(apBuffer, auiBufferSize, "?");
        break;
    }
}
}   // namespace ns_BSLightingShader_GetTechniqueName

// @f4 0x14289e900  bsshader/shaders/BSLightingShader.cpp:813
namespace ns_BSLightingShader_GeometrySetupConstantWorldViewProj {

namespace DirectX
{
    typedef __m128 XMVECTOR;

    struct XMMATRIX
    {
        XMVECTOR r[4];

        XMMATRIX() {}
        XMMATRIX(XMVECTOR R0, XMVECTOR R1, XMVECTOR R2, XMVECTOR R3)
        {
            r[0] = R0;
            r[1] = R1;
            r[2] = R2;
            r[3] = R3;
        }
        XMMATRIX& operator=(const XMMATRIX& M)
        {
            r[0] = M.r[0];
            r[1] = M.r[1];
            r[2] = M.r[2];
            r[3] = M.r[3];
            return *this;
        }
    };

    XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX& M1, const XMMATRIX& M2);
}

class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };
}

// Renderer shadow state; only the fields used here are named.
struct RendererShadowState
{
    uint8_t unk000[0x6b0];
    DirectX::XMVECTOR PosAdjust;
    uint8_t unk6c0[0xe0];
    DirectX::XMMATRIX CameraViewProj;
};

struct RendererContext
{
    uint8_t unk0000[0x1b70];
    RendererShadowState state;
};

extern __declspec(thread) RendererContext* BSGraphics_pCurContext;
extern RendererContext* BSGraphics_pDefaultContext;

inline RendererShadowState* GetShadowState()
{
    RendererContext* context = BSGraphics_pCurContext;
    return context ? &context->state : &BSGraphics_pDefaultContext->state;
}

struct ShaderProgram
{
    uint8_t unk00[0x68];
    uint8_t WorldViewProjOffset;
};

extern ShaderProgram* BSShader_pCurrentVertexShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[16];
extern const DirectX::XMVECTOR DirectX_g_XMOne;

inline DirectX::XMVECTOR VectorSetWOne(DirectX::XMVECTOR v)
{
    DirectX::XMVECTOR result = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
    result = _mm_move_ss(result, DirectX_g_XMOne);
    return _mm_shuffle_ps(result, result, _MM_SHUFFLE(0, 2, 1, 3));
}

class BSLightingShader
{
public:
    static void GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld);
};

// src: PC_PDB_2019 0x14289e900
void BSLightingShader::GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld)
{
    DirectX::XMVECTOR translate = _mm_load_ps(&aWorld.m_Translate.x);
    DirectX::XMVECTOR position = _mm_sub_ps(translate, GetShadowState()->PosAdjust);
    DirectX::XMVECTOR scale = _mm_shuffle_ps(translate, translate, _MM_SHUFFLE(3, 3, 3, 3));

    DirectX::XMMATRIX world(_mm_mul_ps(_mm_load_ps(aWorld.m_Rotate.m_pEntry[0]), scale),
                            _mm_mul_ps(_mm_load_ps(aWorld.m_Rotate.m_pEntry[1]), scale),
                            _mm_mul_ps(_mm_load_ps(aWorld.m_Rotate.m_pEntry[2]), scale),
                            VectorSetWOne(position));

    ShaderProgram* __restrict p = BSShader_pCurrentVertexShader;
    uint8_t offset = p->WorldViewProjOffset;
    float* dest = offset != 0xff ? apPerGeometryVS->pData + offset : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
    *(DirectX::XMMATRIX*)dest = DirectX::XMMatrixMultiplyTranspose(world, GetShadowState()->CameraViewProj);
}
}   // namespace ns_BSLightingShader_GeometrySetupConstantWorldViewProj

// @f4 0x14289ea10  bsshader/shaders/BSLightingShader.cpp:826
namespace ns_BSLightingShader_GeometrySetupConstantWorld {

namespace BSGraphics {
class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

class NiMatrix3 {
public:
    __m128 row[3];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    __m128 m_TranslateScale;
};

struct CameraData {
    char pad0[0x6b0];
    __m128 cameraPos;
};

struct RendererState {
    char pad0[0x1b70];
    CameraData data;
};

struct ShaderSlot {
    char pad[0x69];
    unsigned char index;
};

class BSLightingShader {
public:
    static void GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld);
};

extern ShaderSlot* BSShader_pCurrentVertexShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[];
extern RendererState* BSGraphics_pDefaultContext;
extern __declspec(thread) RendererState* BSGraphics_pCurContext;
namespace DirectX {
__declspec(align(16)) struct XMVECTORF32 { union { float f[4]; __m128 v; }; };
extern const XMVECTORF32 g_XMOne;
}

inline CameraData* GetCameraData()
{
    if (BSGraphics_pCurContext)
        return &BSGraphics_pCurContext->data;
    return &BSGraphics_pDefaultContext->data;
}

// src: PC_PDB_2019 0x14289ea10
void BSLightingShader::GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld)
{
    float* dest;
    if (BSShader_pCurrentVertexShader->index != 0xff)
        dest = apPerGeometryVS->pData + BSShader_pCurrentVertexShader->index;
    else
        dest = BSGraphics_Renderer_GetShaderConstantPointer_tmp;
    __m128 world = aWorld.m_TranslateScale;
    CameraData* state = GetCameraData();
    __m128 s = _mm_shuffle_ps(world, world, 0xff);
    __m128 t = _mm_sub_ps(world, state->cameraPos);
    __m128 r0 = _mm_mul_ps(aWorld.m_Rotate.row[0], s);
    __m128 r2 = _mm_mul_ps(aWorld.m_Rotate.row[2], s);
    t = _mm_shuffle_ps(t, t, 0x27);
    t = _mm_move_ss(t, DirectX::g_XMOne.v);
    t = _mm_shuffle_ps(t, t, 0x27);
    __m128 r1 = _mm_mul_ps(aWorld.m_Rotate.row[1], s);
    __m128 rows[4];
    rows[0] = r0;
    rows[1] = r1;
    rows[2] = r2;
    rows[3] = t;
    _MM_TRANSPOSE4_PS(rows[0], rows[1], rows[2], rows[3]);
    _mm_store_ps(dest, rows[0]);
    _mm_store_ps(dest + 4, rows[1]);
    _mm_store_ps(dest + 8, rows[2]);
    _mm_store_ps(dest + 12, rows[3]);
}
}   // namespace ns_BSLightingShader_GeometrySetupConstantWorld

// @f4 0x14289f360  bsshader/shaders/BSLightingShader.cpp:1007
namespace ns_BSLightingShader_GeometrySetupConstantDirectionalAmbientLight {
namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        void* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };
}

class NiPoint4 { public: float x, y, z, w; };
class NiMatrix3 { public: __declspec(align(16)) NiPoint4 m_pEntry[3]; };

struct AmbientMatrix
{
    __declspec(align(16)) float m[4][4];
};

struct PixelShaderLayout
{
    unsigned char pad5c[0x5c];
    unsigned char ambientOffset;
};

extern "C"
{
    extern PixelShaderLayout* BSShader_pCurrentPixelShader;
    extern AmbientMatrix BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
    extern float real_3f800000;
}

class BSLightingShader
{
public:
    enum Space
    {
        SPACE_WORLD = 0,
        SPACE_MODEL = 1
    };

private:
    static void GeometrySetupConstantDirectionalAmbientLight(BSGraphics::ConstantGroup* apPerGeometryPS, NiMatrix3 const& aModelToWorld, Space aeSpace);
};

// src: PC_PDB_2019 0x14289f360
void BSLightingShader::GeometrySetupConstantDirectionalAmbientLight(BSGraphics::ConstantGroup* apPerGeometryPS, NiMatrix3 const& aModelToWorld, Space aeSpace)
{
    unsigned char slotByte = BSShader_pCurrentPixelShader->ambientOffset;
    if (slotByte == 0xff)
        return;
    size_t slot = slotByte;

    float* output = apPerGeometryPS->pData;
    AmbientMatrix const* source = &BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
    AmbientMatrix modelToColor;

    modelToColor.m[3][3] = real_3f800000;

    if (aeSpace == SPACE_MODEL)
    {
        __m128 v0 = _mm_load_ps(&aModelToWorld.m_pEntry[0].x);
        __m128 v1 = _mm_load_ps(&aModelToWorld.m_pEntry[1].x);

        __m128 col0 = _mm_load_ps(source->m[0]);
        __m128 col1 = _mm_load_ps(source->m[1]);
        __m128 col2 = _mm_load_ps(source->m[2]);

        // r0: a0 = shuffle(v0,0)*col0
        __m128 a0 = _mm_mul_ps(_mm_shuffle_ps(v0, v0, 0x00), col0);
        // r0: b0 = shuffle(v0,0x55)*col1
        __m128 b0 = _mm_mul_ps(_mm_shuffle_ps(v0, v0, 0x55), col1);
        // r0: c0 = shuffle(v0,0xaa)*col2
        __m128 c0 = _mm_mul_ps(_mm_shuffle_ps(v0, v0, 0xaa), col2);
        // r0 result
        __m128 r0 = _mm_add_ps(_mm_add_ps(b0, a0), c0);

        // r1: a1 = shuffle(v1,0)*col0
        __m128 a1 = _mm_mul_ps(_mm_shuffle_ps(v1, v1, 0x00), col0);
        // r1: b1 = shuffle(v1,0x55)*col1
        __m128 b1 = _mm_mul_ps(_mm_shuffle_ps(v1, v1, 0x55), col1);
        // r1: c1 = shuffle(v1,0xaa)*col2
        __m128 c1 = _mm_mul_ps(_mm_shuffle_ps(v1, v1, 0xaa), col2);
        __m128 r1 = _mm_add_ps(_mm_add_ps(b1, a1), c1);

        // r2
        __m128 v2 = _mm_load_ps(&aModelToWorld.m_pEntry[2].x);
        __m128 a2 = _mm_mul_ps(_mm_shuffle_ps(v2, v2, 0x00), col0);
        __m128 b2 = _mm_mul_ps(_mm_shuffle_ps(v2, v2, 0x55), col1);
        __m128 c2 = _mm_mul_ps(_mm_shuffle_ps(v2, v2, 0xaa), col2);
        __m128 r2 = _mm_add_ps(_mm_add_ps(b2, a2), c2);

        _mm_store_ss(&modelToColor.m[0][0], r0);
        _mm_store_ss(&modelToColor.m[0][1], _mm_shuffle_ps(r0, r0, 0x55));
        _mm_store_ss(&modelToColor.m[0][2], _mm_shuffle_ps(r0, r0, 0xaa));
        _mm_store_ss(&modelToColor.m[0][3], _mm_shuffle_ps(r0, r0, 0xff));

        _mm_store_ss(&modelToColor.m[1][0], r1);
        _mm_store_ss(&modelToColor.m[1][1], _mm_shuffle_ps(r1, r1, 0x55));
        _mm_store_ss(&modelToColor.m[1][2], _mm_shuffle_ps(r1, r1, 0xaa));
        _mm_store_ss(&modelToColor.m[1][3], _mm_shuffle_ps(r1, r1, 0xff));

        _mm_store_ss(&modelToColor.m[2][0], r2);
        _mm_store_ss(&modelToColor.m[2][1], _mm_shuffle_ps(r2, r2, 0x55));
        float t0 = source->m[3][0];
        _mm_store_ss(&modelToColor.m[2][2], _mm_shuffle_ps(r2, r2, 0xaa));
        float t1 = source->m[3][1];
        modelToColor.m[3][0] = t0;
        float t2 = source->m[3][2];
        modelToColor.m[3][1] = t1;
        float r2w = _mm_cvtss_f32(_mm_shuffle_ps(r2, r2, 0xff));
        modelToColor.m[2][3] = r2w;
        modelToColor.m[3][2] = t2;
        source = &modelToColor;
    }

    float* dest = output + slot;
    dest[0] = source->m[0][0];
    dest[1] = source->m[1][0];
    dest[2] = source->m[2][0];
    dest[3] = source->m[3][0];
    dest[4] = source->m[0][1];
    dest[5] = source->m[1][1];
    dest[6] = source->m[2][1];
    dest[7] = source->m[3][1];
    dest[8] = source->m[0][2];
    dest[9] = source->m[1][2];
    dest[10] = source->m[2][2];
    dest[11] = source->m[3][2];
}
}   // namespace ns_BSLightingShader_GeometrySetupConstantDirectionalAmbientLight

// @f4 0x14289f550  bsshader/shaders/BSLightingShader.cpp:1049
namespace ns_BSLightingShader_GeometrySetupConstantPointLights {
extern "C" float powf(float, float);

struct LightVector {
    float x, y, z;
    LightVector operator-(const LightVector &v) const {
        LightVector result = {x - v.x, y - v.y, z - v.z};
        return result;
    }
};
struct LightConstant {
    LightVector xyz;
    float w;
};
struct XMMATRIX {
    __m128 rows[4];
    __m128 project(const LightVector &p) const {
        __m128 v = _mm_movelh_ps(_mm_unpacklo_ps(_mm_load_ss(&p.x), _mm_load_ss(&p.y)), _mm_load_ss(&p.z));
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
        __m128 h = _mm_add_ps(_mm_add_ps(_mm_add_ps(z, rows[3]), y), x);
        return _mm_div_ps(h, _mm_shuffle_ps(h, h, 0xff));
    }
    static void store(LightVector &out, __m128 h) {
        _mm_store_ss(&out.x, h);
        _mm_store_ss(&out.y, _mm_shuffle_ps(h, h, 0x55));
        _mm_store_ss(&out.z, _mm_shuffle_ps(h, h, 0xaa));
    }
};
struct NiLight {
    char sceneData[0xa0];
    LightVector position;
    char lightState[0x12c - 0xac];
    LightVector color;
    float radius, properties[2], intensity;
};
struct BSLight {
    char sceneState[0x10];
    float fLODDimmer;
    char lightState[0xb8 - 0x14];
    NiLight *shape;
};
struct BSRenderPass {
    char passData[0x30];
    BSLight **ppSceneLights;
};
struct LightSlotLayout {
    char shaderData[0x58];
    unsigned char position, color;
};
extern LightSlotLayout *BSShader_pCurrentPixelShader;
extern LightConstant BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[];
struct ConstantGroup {
    void *buffer;
    float *data;
    LightConstant *slot(unsigned char offset) const {
        return offset != 255 ? reinterpret_cast<LightConstant *>(data + offset) : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
    }
};
struct LightShaderManager;
extern LightShaderManager BSGraphics_gRenderer;
extern const LightVector &BSGraphics_Renderer_QPosAdjust(LightShaderManager *);
extern LightVector BSShaderManager_St_ForwardLightOffset_x;

void BSLightingShader_GeometrySetupConstantPointLights(ConstantGroup *apPerGeometryPS, BSRenderPass* apPass, const XMMATRIX &aInvworld,
                   int aiNumPointLights, int, float afWorldScale, int aeSpace) {
    LightConstant *colors = apPerGeometryPS->slot(BSShader_pCurrentPixelShader->color);
    LightConstant *positions = apPerGeometryPS->slot(BSShader_pCurrentPixelShader->position);
    const int limit = aiNumPointLights < 6 ? aiNumPointLights : 6;
    colors[0].w = float(aiNumPointLights);
    for (int i = 0; i < limit; ++i) {
        const BSLight *light = apPass->ppSceneLights[i + 1];
        const NiLight *shape = light->shape;
        LightVector linear = {powf(shape->color.x, 2.2f), powf(shape->color.y, 2.2f),
                              powf(shape->color.z, 2.2f)};
        const float intensity = shape->intensity * light->fLODDimmer;
        linear.x *= intensity;
        linear.y *= intensity;
        linear.z *= intensity;
        colors[i].xyz.x = linear.x;
        colors[i].xyz.y = linear.y;
        colors[i].xyz.z = linear.z;
        LightVector pos = shape->position - BSShaderManager_St_ForwardLightOffset_x;
        if (aeSpace == 1) {
            __m128 projected = aInvworld.project(pos);
            XMMATRIX::store(positions[i].xyz, projected);
            positions[i].w = shape->radius / afWorldScale;
        } else {
            const LightVector &eye = BSGraphics_Renderer_QPosAdjust(&BSGraphics_gRenderer);
            pos.x -= eye.x;
            pos.y -= eye.y;
            pos.z -= eye.z;
            positions[i].xyz.x = pos.x;
            positions[i].xyz.y = pos.y;
            positions[i].xyz.z = pos.z;
            positions[i].w = shape->radius;
        }
    }
}
}   // namespace ns_BSLightingShader_GeometrySetupConstantPointLights

// @f4 0x14289fa10  bsshader/shaders/BSLightingShader.cpp:855
namespace ns_BSLightingShader_MaterialSetupConstantSpecular {
namespace BSGraphics
{
class ConstantGroup
{
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

class NiColor
{
public:
    NiColor() {}
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}
    NiColor operator*(float fScalar) const
    {
        NiColor kResult(*this);
        kResult.r *= fScalar;
        kResult.g *= fScalar;
        kResult.b *= fScalar;
        return kResult;
    }

    float r;
    float g;
    float b;
};

static inline NiColor SRGBToLinear(const NiColor& akColor)
{
    NiColor kResult;
    kResult.r = powf(akColor.r, 2.2f);
    kResult.g = powf(akColor.g, 2.2f);
    kResult.b = powf(akColor.b, 2.2f);
    return kResult;
}

class BSLightingShaderMaterialBase
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    NiColor kSpecularColor;
    uint32_t unk44;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    float fSmoothness;
    float fSpecularColorScale;
};

struct ConstantIndices
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint8_t unk70;
    unsigned char ucSpecularColor;
};

extern ConstantIndices* BSShader_pCurrentPixelShader;

class BSLightingShader
{
protected:
    static void MaterialSetupConstantSpecular(BSGraphics::ConstantGroup* apPerMaterialGroupPS, BSLightingShaderMaterialBase const* apShaderMat);
};

// src: PC_PDB_2019 0x14289fa10
void BSLightingShader::MaterialSetupConstantSpecular(BSGraphics::ConstantGroup* apPerMaterialGroupPS, BSLightingShaderMaterialBase const* apShaderMat)
{
    unsigned char ucIndex = BSShader_pCurrentPixelShader->ucSpecularColor;
    if (ucIndex != 0xff)
    {
        float* pData = apPerMaterialGroupPS->pData + ucIndex;
        NiColor kColor;
        kColor = SRGBToLinear(apShaderMat->kSpecularColor);
        *reinterpret_cast<NiColor*>(pData) = kColor * apShaderMat->fSpecularColorScale;
        pData[3] = apShaderMat->fSmoothness;
    }
}
}   // namespace ns_BSLightingShader_MaterialSetupConstantSpecular

// @f4 0x14289fb40  bsshader/shaders/BSLightingShader.cpp:1157
namespace ns_BSLightingShader_GeometrySetupConstantEmit {
struct ID3D11PixelShader;

namespace BSGraphics
{
    // src: PC_PDB_2019, constant group layout
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    // src: modding community, shader metadata and constant offset table
    class PixelShader
    {
    public:
        unsigned int id;
        ID3D11PixelShader* shader;
        ConstantGroup constantGroups[3];
        uint8_t constantOffsets[64];
    };
}

// src: modding community, scene object and shader property layouts






extern BSGraphics::PixelShader* BSShader_pCurrentPixelShader; // src: reasoned, current pixel shader
extern NiColor BSGraphics_Renderer_GetShaderConstantPointer_tmp_2; // src: PC_PDB_2019, tmp
extern const float real_400ccccd; // src: reasoned, emissive color exponent

class BSLightingShader
{
protected:
    static void GeometrySetupConstantEmit(
        BSGraphics::ConstantGroup* apPerGeometryPS, BSLightingShaderProperty* apProperty);
};

// src: PC_PDB_2019 0x14289fb40
void BSLightingShader::GeometrySetupConstantEmit(
    BSGraphics::ConstantGroup* apPerGeometryPS, BSLightingShaderProperty* apProperty)
{
    const unsigned int emitColorConstant = 7; // src: reasoned, emissive color constant index
    const uint8_t offset = BSShader_pCurrentPixelShader->constantOffsets[emitColorConstant];
    NiColor* destination = offset != UINT8_MAX
        ? reinterpret_cast<NiColor*>(apPerGeometryPS->pData + offset)
        : &BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;

    const NiColor& source = *apProperty->pEmitColor;
    // Q14: Preserve the channel as the first operand of the scalar products.
    NiColor color;
    color.g = source.g;
    const float scale = apProperty->fEmitColorScale;
    color.r = _mm_cvtss_f32(_mm_mul_ss(_mm_load_ss(&source.r), _mm_set_ss(scale)));
    color.g = color.g * scale;
    color.r = powf(color.r, real_400ccccd);
    color.g = powf(color.g, real_400ccccd);
    color.b = powf(source.b * scale, real_400ccccd);
    *destination = color;
}
}   // namespace ns_BSLightingShader_GeometrySetupConstantEmit

// @f4 0x14289fd50  bsshader/shaders/BSLightingShader.cpp:1136
namespace ns_BSLightingShader_TechniqueSetupConstantHighDetailRange {
struct ID3D11VertexShader;

class NiColorA
{
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
    float r, g, b, a;
};

namespace BSGraphics
{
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

    struct RendererShadowState
    {
        unsigned char pad00[0x6b0];
        float fPosAdjustX;
        float fPosAdjustY;
    };

    struct RenderContext
    {
        unsigned char pad00[0x1b70];
        RendererShadowState kShadowState;
    };

    namespace Utility
    {
        void CopyNiColorAToFloat(float* apDst, const NiColorA& arSrc);
    }
}

extern __declspec(thread) BSGraphics::RenderContext* BSGraphics_pCurContext;
extern BSGraphics::RenderContext* BSGraphics_pDefaultContext;
extern "C" BSGraphics::VertexShader* BSShader_pCurrentVertexShader;
extern "C" float BSGraphics_Renderer_GetShaderConstantPointer_tmp[4];
extern "C" float BSShaderManager_St_LoadedRange_r;
extern "C" float BSShaderManager_St_LoadedRange_g;
extern "C" float BSShaderManager_St_LoadedRange_b;
extern "C" float BSShaderManager_St_LoadedRange_a;
extern "C" float real_41700000;

static inline BSGraphics::RendererShadowState* GetShadowState()
{
    BSGraphics::RenderContext* ctx = BSGraphics_pCurContext;
    if (ctx) {
        return &ctx->kShadowState;
    }
    return &BSGraphics_pDefaultContext->kShadowState;
}

class BSLightingShader
{
protected:
    static void TechniqueSetupConstantHighDetailRange(BSGraphics::ConstantGroup* apPerTechniqueVS);
};

// src: PC_PDB_2019 0x14289fd50
void BSLightingShader::TechniqueSetupConstantHighDetailRange(BSGraphics::ConstantGroup* apPerTechniqueVS)
{
    NiColorA highdetailrange;
    BSGraphics::RendererShadowState* pState = GetShadowState();
    highdetailrange.r = BSShaderManager_St_LoadedRange_r - pState->fPosAdjustX;
    highdetailrange.g = BSShaderManager_St_LoadedRange_g - pState->fPosAdjustY;
    highdetailrange.b = BSShaderManager_St_LoadedRange_b - real_41700000;
    highdetailrange.a = BSShaderManager_St_LoadedRange_a - real_41700000;

    const unsigned char offset = BSShader_pCurrentVertexShader->ConstantTable[8];
    BSGraphics::Utility::CopyNiColorAToFloat(
        offset != 0xff ? apPerTechniqueVS->pData + offset : BSGraphics_Renderer_GetShaderConstantPointer_tmp,
        highdetailrange);
}
}   // namespace ns_BSLightingShader_TechniqueSetupConstantHighDetailRange

// @f4 0x1428a0040  bsshader/shaders/BSLightingShader.cpp:1410
namespace ns_BSLightingShader_GeometrySetupConstantProjectedUVData {

class NiPoint4 {
public:
    float x, y, z, w;
};

class NiColorA {
public:
    float r, g, b, a;

    void Set(float red, float green, float blue, float alpha)
    {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }

    void SetLinear(const NiColorA& gamma)
    {
        const float red = powf(gamma.r, 2.2f);
        const float green = powf(gamma.g, 2.2f);
        const float blue = powf(gamma.b, 2.2f);
        Set(red, green, blue, gamma.a);
    }
};

extern "C" float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[16];

namespace BSGraphics {
struct PixelShader {
    unsigned char stateBeforeProjectedUV[0x62];
    enum Constant { ProjectedUVParams, ProjectedUVColor };
    unsigned char projectedUVOffsets[2];
};
}

extern "C" BSGraphics::PixelShader* BSShader_pCurrentPixelShader;

namespace BSGraphics {
class ConstantGroup {
public:
    float* GetPixelConstant(PixelShader::Constant index) const
    {
        const unsigned char offset = BSShader_pCurrentPixelShader->projectedUVOffsets[index];
        return offset != 0xff ? data + offset : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
    }

private:
    ID3D11Buffer* buffer;
    float* data;
};
}

class BSMultiIndexTriShape {
    friend class BSLightingShader;

    unsigned char geometryState[0x1cc];
    NiPoint4 projectedUVParams;
    float projectedUVColorParameters[2];
};

class BSLightingShaderProperty {
    friend class BSLightingShader;

    unsigned char propertyState[0x70];
    NiPoint4 projectedUVParams;
    NiColorA projectedUVColor;
};

class BSLightingShader {
protected:
    static void GeometrySetupConstantProjectedUVData(BSGraphics::ConstantGroup* constants, BSMultiIndexTriShape* geometry,
                                                     BSLightingShaderProperty* property);
};

// src: PC_PDB_2019 0x1428a0040
void BSLightingShader::GeometrySetupConstantProjectedUVData(BSGraphics::ConstantGroup* apPerGeometryPS,
                                                           BSMultiIndexTriShape* apTriShape,
                                                           BSLightingShaderProperty* apProperty)
{
    using BSGraphics::PixelShader;
    float* params = apPerGeometryPS->GetPixelConstant(PixelShader::ProjectedUVParams);
    const NiPoint4& point = apTriShape ? apTriShape->projectedUVParams : apProperty->projectedUVParams;
    const float scale = 1.0f - point.w;
    params[0] = scale * point.x;
    params[2] = point.z;
    params[3] = scale * point.y + point.w;

    float* color = apPerGeometryPS->GetPixelConstant(PixelShader::ProjectedUVColor);
    if (apTriShape) {
        color[0] = apTriShape->projectedUVColorParameters[1];
        color[1] = apTriShape->projectedUVColorParameters[0];
    } else {
        NiColorA converted;
        converted.SetLinear(apProperty->projectedUVColor);
        color[0] = converted.r;
        color[1] = converted.g;
        color[2] = converted.b;
        color[3] = converted.a;
    }
}
}   // namespace ns_BSLightingShader_GeometrySetupConstantProjectedUVData

// @f4 0x1428a0430  bsshader/shaders/BSLightingShader.cpp:1514
namespace ns_BSLightingShader_MaterialSetupVertexConstant_NiPoint3 {
// src: PC_PDB_2019 0x1428a0430

namespace BSGraphics {
class ConstantGroup {
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

// Owner of the per-constant slot table; the byte array sits at offset 0x68.
struct ConstantSlotMap {
    unsigned char pad_00[0x68];
    unsigned char slots[256];
};

extern ConstantSlotMap* BSShader_pCurrentVertexShader;
// Fallback write target used when a constant has no slot.
extern NiPoint3 BSGraphics_Renderer_GetShaderConstantPointer_tmp;

class BSLightingShader {
public:
    static void MaterialSetupVertexConstant(BSGraphics::ConstantGroup* apGroup, unsigned int uiConstant, NiPoint3 const& xyz);
};

void BSLightingShader::MaterialSetupVertexConstant(BSGraphics::ConstantGroup* apGroup, unsigned int uiConstant, NiPoint3 const& xyz)
{
    float z = xyz.z;
    float y = xyz.y;
    float x = xyz.x;
    unsigned char slot = BSShader_pCurrentVertexShader->slots[uiConstant];
    float* dst;
    if (slot != 0xff) {
        dst = apGroup->pData + slot;
    } else {
        dst = &BSGraphics_Renderer_GetShaderConstantPointer_tmp.x;
    }
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}
}   // namespace ns_BSLightingShader_MaterialSetupVertexConstant_NiPoint3

// @f4 0x1428a0490  bsshader/shaders/BSLightingShader.cpp:1522
namespace ns_BSLightingShader_MaterialSetupVertexConstant_NiColorA {

struct SlotMap {
    uint8_t unk00[0x68];
    uint8_t slots[0x100];
};

extern SlotMap* BSShader_pCurrentVertexShader;
extern NiColorA BSGraphics_Renderer_GetShaderConstantPointer_tmp;

struct ConstantGroup {
    void BSLightingShader_MaterialSetupVertexConstant_NiColorA(uint32_t slot, const NiColorA& color);

    uint64_t pBuffer;
    float* pData;
};

// Stores color in the table entry mapped to slot.
void ConstantGroup::BSLightingShader_MaterialSetupVertexConstant_NiColorA(uint32_t uiConstant, const NiColorA& xyzw) {
    float a = xyzw.a;
    float b = xyzw.b;
    float g = xyzw.g;
    float r = xyzw.r;
    uint8_t index = BSShader_pCurrentVertexShader->slots[uiConstant];
    NiColorA* target = index != 0xff ? reinterpret_cast<NiColorA*>(&pData[index]) : &BSGraphics_Renderer_GetShaderConstantPointer_tmp;
    target->r = r;
    target->g = g;
    target->b = b;
    target->a = a;
}
}   // namespace ns_BSLightingShader_MaterialSetupVertexConstant_NiColorA

// @f4 0x1428a0500  bsshader/shaders/BSLightingShader.cpp:1234
namespace ns_BSLightingShader_MaterialSetupTexture {
struct Texture {
    char pad00[0x3c];
    uint8_t slot;               // 0x3c
};

struct NiTexture {
    char pad00[0x38];
    Texture* pRendererTexture;   // 0x38
};


struct RenderState {
    char pad00[0x14];
    uint32_t dirtyA;            // 0x14
    uint32_t dirtyB;            // 0x18
    char pad1c[0x360 - 0x1c];
    uint32_t values[32];        // 0x360
    void* pointers[16];         // 0x3e0
    uint32_t slots[16];         // 0x460
};

struct Context {
    char pad[0x1b70];
    RenderState state;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

void BSLightingShader_MaterialSetupTexture(uint32_t auiSampler, NiTexture* apTexture, const BSLightingShaderMaterialBase* apShaderMat, bool abForceClamp)
{
    uint32_t value = abForceClamp ? 0 : apShaderMat->eTextureClampMode;
    Texture* source = apTexture ? apTexture->pRendererTexture : 0;
    void* pointer = source ? *(void**)source : 0;
    {
        RenderState& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
        if (s.pointers[auiSampler] != pointer)
        {
            s.pointers[auiSampler] = pointer;
            s.dirtyA |= 1 << auiSampler;
            if (source && s.slots[auiSampler] != source->slot)
            {
                s.slots[auiSampler] = source->slot;
                s.dirtyB |= 1 << auiSampler;
            }
        }
    }
    {
        RenderState& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
        if (s.values[auiSampler] != value)
        {
            s.values[auiSampler] = value;
            s.dirtyB |= 1 << auiSampler;
        }
    }
}
}   // namespace ns_BSLightingShader_MaterialSetupTexture

// @f4 0x1428a05f0  bsshader/shaders/BSLightingShader.cpp:1241
namespace ns_BSLightingShader_MaterialSetupTextureFilterAniso {
struct RenderState {
    char pad00[0x18];
    uint32_t dirty;             // 0x18
    char pad1c[0x3a0 - 0x1c];
    uint32_t values[32];        // 0x3a0
};

struct Context {
    char pad[0x1b70];
    RenderState state;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

void BSLightingShader_MaterialSetupTextureFilterAniso(uint32_t auiSampler)
{
    RenderState& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (s.values[auiSampler] != 3) {
        s.values[auiSampler] = 3;
        s.dirty |= 1 << auiSampler;
    }
}
}   // namespace ns_BSLightingShader_MaterialSetupTextureFilterAniso

// @f4 0x1428a0650  bsshader/shaders/BSLightingShader.cpp:1252
namespace ns_BSLightingShader_MaterialSetupMultiTextureLandscapeTextures {
// src: PC_PDB_2019 0x1428a0650 (function name)
// src: PDB 1.10.155 (class, member, parameter, enumerator and helper names, layouts; the bodies of the renderer's
//      inline helpers as brief 021's verified BSDFPrePassShader::SetupMaterial has them)

// Private stand-ins until include/ has the types.

struct ID3D11ShaderResourceView;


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
        TEXTURE_FILTER_MODE_NEAREST = 0
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;  // 00
        uint8_t unknown008[0x34];
        unsigned char uiMinLOD;             // 3C
    };

    struct RendererShadowState
    {
        void SetTextureDirty(int aiIndex) { uiPSTextureDirty |= 1 << aiIndex; }
        void SetTextureStateDirty(int aiIndex) { uiPSTextureStateDirty |= 1 << aiIndex; }

        uint8_t unknown000[0x14];
        int uiPSTextureDirty;                          // 014
        int uiPSTextureStateDirty;                     // 018
        uint8_t unknown01C[0x344];
        TextureAddressMode ePSTextureAddressMode[16];  // 360
        TextureFilterMode ePSTextureFilterMode[16];    // 3A0
        ID3D11ShaderResourceView* pPSTexture[16];      // 3E0
        unsigned int uiPSTextureMinLodMode[16];        // 460
    };

    class Context
    {
    public:
        uint8_t unknown0000[0x1B70];
        RendererShadowState ShadowState;  // 1B70
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)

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

        void SetTexture(unsigned int auiStage, Texture* apTexture, TextureAddressMode aeMode)
        {
            SetTexture(auiStage, apTexture);
            SetTextureAddressMode(auiStage, aeMode);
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

class BSLightingShaderMaterialBase
{
public:
    NiTexture* QDiffuseTexture() const { return spDiffuseTexture; }
    NiTexture* QNormalTexture() const { return spNormalTexture; }

    uint8_t unknown000[0x48];
    NiPointer<NiTexture> spDiffuseTexture;  // 48
    NiPointer<NiTexture> spNormalTexture;   // 50
    uint8_t unknown058[0x68];
};

class BSLightingShaderMaterialLandscape : public BSLightingShaderMaterialBase
{
public:
    NiTexture* QLandscapeDiffuseTexture(unsigned int auiIndex) const { return spLandscapeDiffuseTexture[auiIndex]; }
    NiTexture* QLandscapeNormalTexture(unsigned int auiIndex) const { return spLandscapeNormalTexture[auiIndex]; }
    NiTexture* QLandscapeLODBlendTexture() const { return spLandscapeLODBlendTexture; }

    uint8_t unknown0C0[0x4C];
    unsigned int uiNumLandscapeTextures;                // 10C
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3];  // 110
    NiPointer<NiTexture> spLandscapeNormalTexture[3];   // 128
    uint8_t unknown140[0x18];
    NiPointer<NiTexture> spLandscapeLODBlendTexture;    // 158
};

class BSShader
{
public:
    static BSGraphics::Texture* QBSGraphicsTexture(NiTexture* apTexture)
    {
        return apTexture ? apTexture->QRendererTexture() : 0;
    }
};

class BSLightingShader : public BSShader
{
protected:
    static void MaterialSetupMultiTextureLandscapeTextures(const BSLightingShaderMaterialLandscape* apShaderMat);
};

// Binds a landscape material's textures: the base diffuse and normal textures, the diffuse and normal texture of
// each blended layer (wrapping), and the LOD blend texture when there is one (clamped).
void BSLightingShader::MaterialSetupMultiTextureLandscapeTextures(const BSLightingShaderMaterialLandscape* apShaderMat)
{
    BSGraphics_gRenderer.SetTexture(0, QBSGraphicsTexture(apShaderMat->QDiffuseTexture()));
    BSGraphics_gRenderer.SetTexture(7, QBSGraphicsTexture(apShaderMat->QNormalTexture()));
    for (unsigned int layer = 0; layer < apShaderMat->uiNumLandscapeTextures; ++layer) {
        BSGraphics_gRenderer.SetTexture(layer + 1, QBSGraphicsTexture(apShaderMat->QLandscapeDiffuseTexture(layer)),
                                 BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
        BSGraphics_gRenderer.SetTexture(layer + 8, QBSGraphicsTexture(apShaderMat->QLandscapeNormalTexture(layer)),
                                 BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
    }
    if (apShaderMat->QLandscapeLODBlendTexture())
        BSGraphics_gRenderer.SetTexture(13, QBSGraphicsTexture(apShaderMat->QLandscapeLODBlendTexture()),
                                 BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
}
}   // namespace ns_BSLightingShader_MaterialSetupMultiTextureLandscapeTextures

// @f4 0x1428a09e0  bsshader/shaders/BSLightingShader.cpp:803
class BSLightingShader;

unsigned int BSLightingShader_GetBonesVertexConstant(const BSLightingShader*)
{
    return 2u;
}

// @f4 0x1428a0ba0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSLightingShader_lambda_0b08dc26_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSLightingShader_lambda_0b08dc26_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSLightingShader_lambda_0b08dc26_operator_call

// @f4 0x1428a0c30  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSLightingShader_lambda_1c0507eb_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x1428a0c50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLightingShader_lambda_1c0507eb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSLightingShader_lambda_1c0507eb_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSLightingShader_lambda_1c0507eb_helper_func_cdecl

// @f4 0x1428a0c80
namespace ns_BSLightingShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSLightingShader (src: RTTI)
struct BSLightingShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
    char unknown18[0x110];
    char member128[8];
};

// src: RTTI vtable ??_7BSLightingShader@@6B@
extern const void* const BSLightingShader_vftable_NiRefObject[];
// src: RTTI vtable ??_7BSLightingShader@@6BBSReloadShaderI@@@
extern const void* const BSLightingShader_vftable_BSReloadShaderI[];
extern void* BSLightingShader_pInstance;
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void* object);
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSLightingShader vtable)
BSLightingShader* BSLightingShader_ScalarDeletingDestructor(BSLightingShader* object, uint32_t flags)
{
    object->vtable = BSLightingShader_vftable_NiRefObject;
    object->vtableBSReloadShaderI = BSLightingShader_vftable_BSReloadShaderI;
    BSLightingShader_pInstance = 0;
    BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(object->member128);
    BSShader_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSLightingShader_scalar_deleting_dtor
