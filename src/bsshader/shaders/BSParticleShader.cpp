// Functions of bsshader/shaders/BSParticleShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "shared/BSShader.h"
#include "types/ID3D11Buffer.h"
#include "enums/BSGraphics.h"

// @f4 0x1428bee80  bsshader/shaders/BSParticleShader.cpp:48
uint64_t BSShader_ctor(uint64_t, uint64_t);

extern unsigned char str_Particle[];
extern unsigned char BSParticleShader_vftable_NiRefObject[];
extern unsigned char BSParticleShader_vftable_BSReloadShaderI[];
extern uint64_t BSParticleShader_pInstance;

uint64_t BSParticleShader_ctor(uint64_t self)
{
    BSShader_ctor(self, reinterpret_cast<uintptr_t>(str_Particle));
    *reinterpret_cast<uint32_t*>(self + 0x18) = 3;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSParticleShader_vftable_NiRefObject);
    *reinterpret_cast<uint64_t*>(self + 0x10) = reinterpret_cast<uintptr_t>(BSParticleShader_vftable_BSReloadShaderI);
    BSParticleShader_pInstance = self;
    return self;
}

// @f4 0x1428beed0  bsshader/shaders/BSParticleShader.cpp:59
namespace ns_BSParticleShader_dtor {
extern void* BSParticleShader_vftable_NiRefObject[]; // ??_7BSParticleShader@@6B@
extern void* BSParticleShader_vftable_BSReloadShaderI[]; // the vtable of the reload interface part at 0x10

class BSParticleShader;
extern BSParticleShader* BSParticleShader_pInstance; // BSParticleShader::pInstance

void BSShader_DeleteShaders();                         // releases the shared particle resources
void BSShader_dtor(BSParticleShader* shader); // BSShader destructor

// src: RTTI
class BSParticleShader
{
public:
    void BSParticleShader_dtor();

    void**   vtable;       // 0x00
    uint64_t unk08;
    void**   reloadVtable; // 0x10, the BSReloadShaderI part
};

// Destructor: reinstalls this class's vtables, clears the instance pointer, releases the shared resources, then
// destroys the base part.
void BSParticleShader::BSParticleShader_dtor()
{
    vtable = BSParticleShader_vftable_NiRefObject;
    reloadVtable = BSParticleShader_vftable_BSReloadShaderI;
    BSParticleShader_pInstance = NULL;
    BSShader_DeleteShaders();
    BSShader_dtor(this);
}
}   // namespace ns_BSParticleShader_dtor

// @f4 0x1428bef20  bsshader/shaders/BSParticleShader.cpp:122
namespace ns_BSParticleShader_RestoreTechnique {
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

struct BSParticleShader {
    void RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSParticleShader* shader);

void BSParticleShader::RestoreTechnique(uint32_t auiCurrentPass)
{
    if (auiCurrentPass != 4 && auiCurrentPass != 5) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.BlendMode() != 3) {
            state.Dirty() |= 4;
            state.BlendMode() = 3;
        }
    }
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSParticleShader_RestoreTechnique

// @f4 0x1428bef80  bsshader/shaders/BSParticleShader.cpp:70
namespace ns_BSParticleShader_SetupTechnique {
struct RenderPassState {
  unsigned int dirty;
  unsigned char stateData[0xa8 - 4];
  unsigned int depthMode;
  unsigned char pipelineBindings[0x620 - 0xac];
  void *geometryConstantBuffer;
};

struct RenderPassContext {
  unsigned char contextData[0x1b70];
  RenderPassState state;
};

struct ContextMethods {
  void *deviceMethods[7];
  void (*VSSetConstantBuffers)(void *, unsigned, unsigned, void **);
  void *shaderMethods[7];
  void (*Unmap)(void *, void *, unsigned);
};
struct DeviceContext {
  ContextMethods *methods;
};

struct ConstantGroup {
  void *buffer;
  float *data;
};
struct VertexShaderInfo {
  unsigned char shaderData[0x73];
  unsigned char constantIndex;
};

extern __declspec(thread) RenderPassContext *BSGraphics_pCurContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern RenderPassContext *BSGraphics_pDefaultContext;
extern VertexShaderInfo *BSShader_pCurrentVertexShader;
extern char BSGraphics_gRenderer;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[];
extern unsigned BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth;
extern unsigned BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern float BSParticleShader_fFOVAdjust;

inline RenderPassState &CurrentPassState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

extern unsigned int BSParticleShaderMacros_GetVertexShaderID(unsigned int auiID);
extern unsigned int BSParticleShaderMacros_GetPixelShaderID(unsigned int auiID);
extern bool BSShader_BeginTechnique(BSShader *self, unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(void *self, void *apShader, int aeLevel);
extern void BSGraphics_CheckCurrentThread();

class BSParticleShader : public BSShader {
public:
  unsigned int uiCurrentTechniqueID;
  virtual bool SetupTechnique(unsigned int auiCurrentPass);
};

// src: PC_PDB_2019 0x1428bef80
bool BSParticleShader::SetupTechnique(unsigned int auiCurrentPass) {
  unsigned int vertexShaderID = BSParticleShaderMacros_GetVertexShaderID(auiCurrentPass);
  unsigned int pixelShaderID = BSParticleShaderMacros_GetPixelShaderID(auiCurrentPass);
  bool result = BSShader_BeginTechnique(this, vertexShaderID, 0, 0, pixelShaderID);
  if (result) {
    ConstantGroup *group = BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);
    uiCurrentTechniqueID = auiCurrentPass;
    unsigned int width = (unsigned int)((float)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth * BSGraphics_gRenderTargetManager_fDynamicWidthRatio);
    unsigned int height = (unsigned int)((float)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight * BSGraphics_gRenderTargetManager_fDynamicHeightRatio);
    float aspect = (float)width / (float)height;
    unsigned char index = BSShader_pCurrentVertexShader->constantIndex;
    float *constants = index != 0xff ? group->data + index : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
    float scale = 1.0f / BSParticleShader_fFOVAdjust;
    constants[0] = scale;
    constants[1] = scale * aspect;
    constants[2] = 1.0f;
    constants[3] = 1.0f;
    if (auiCurrentPass - 4 > 1) {
      RenderPassState &state = CurrentPassState();
      if (state.depthMode != 1) {
        state.dirty |= 4;
        state.depthMode = 1;
      }
    }
    BSGraphics_CheckCurrentThread();
    if (group->buffer)
      BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group->buffer, 0);
    BSGraphics_CheckCurrentThread();
    RenderPassState &state = CurrentPassState();
    if (group->buffer != state.geometryConstantBuffer) {
      BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 0, 1, &group->buffer);
      state.geometryConstantBuffer = group->buffer;
    }
  }
  return result;
}
}   // namespace ns_BSParticleShader_SetupTechnique

// @f4 0x1428bfc00  bsshader/shaders/BSParticleShader.cpp:305
namespace ns_BSParticleShader_RestoreGeometry {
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
extern uint32_t BSShaderManager_St_uiCameraInWaterState;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(BSGraphics_pDefaultContext, stateOffset);
}

struct ParticleMaterial {
    uint64_t& Flags() { return RenderField<uint64_t>(this, 0x30); }
    void*& Texture() { return RenderField<void*>(this, 0x178); }
};

struct BSRenderPass {
    ParticleMaterial*& Material() { return RenderField<ParticleMaterial*>(this, 0x10); }
};

struct BSParticleShader {
    uint32_t& Technique() { return RenderField<uint32_t>(this, 0x118); }
    void RestoreGeometry(BSRenderPass* pass);
};

void BSParticleShader::RestoreGeometry(BSRenderPass* apCurrentPass)
{
    ParticleMaterial* material = apCurrentPass->Material();
    if (!((material->Flags() & 0x80000000ull) > 0))
        StateOf(BSGraphics_pCurContext).SetBlendMode(3);
    if (material->Texture() != 0) {
        {
            RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
            if (state.ModeC8() != 0) {
                state.Dirty() |= 0x10;
                state.ModeC8() = 0;
            }
        }
        {
            RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
            if (state.ModeBc() != 1) {
                state.Dirty() |= 8;
                state.ModeBc() = 1;
            }
        }
    }
    switch (Technique()) {
    case 4:
    case 5:
        if (BSShaderManager_St_uiCameraInWaterState != 0) {
            RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
            if (state.StateAc() != 0 || state.StateB4() != 0xff) {
                state.Dirty() |= 4;
                state.StateAc() = 0;
                state.StateB4() = 0xff;
            }
        }
        break;
    }
}
}   // namespace ns_BSParticleShader_RestoreGeometry

// @f4 0x1428bfd40  bsshader/shaders/BSParticleShader.cpp:333
const char* BSParticleShaderTechniques_GetString(uint32_t kind);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);

// Writes "Particle<name>" for the kind into the buffer.
void BSParticleShader_GetTechniqueName(void* self, uint32_t kind, char* buffer, uint32_t size)
{
    BSsprintf_char_uint64(buffer, size, "Particle%s", BSParticleShaderTechniques_GetString(kind));
}

// @f4 0x1428bfd90  bsshader/shaders/BSParticleShader.cpp:378

namespace DirectX {
struct __declspec(align(16)) XMMATRIX {
    __m128 r[4];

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

struct VertexShader {
    unsigned char stateBeforeConstantOffsets[0x68];
    unsigned char worldViewProjOffset;
};

struct RendererShadowState {
    unsigned char stateBeforePositionAdjust[0x6b0];
    __m128 positionAdjust;
    unsigned char stateBeforeViewProjection[0xe0];
    DirectX::XMMATRIX viewProjection;
};

struct RendererContext {
    unsigned char stateBeforeShadowState[0x1b70];
    RendererShadowState shadowState;
};
}

extern "C" {
extern BSGraphics::VertexShader* BSShader_pCurrentVertexShader;
extern BSGraphics::RendererContext* BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::RendererContext* BSGraphics_pCurContext;
extern DirectX::XMMATRIX BSGraphics_Renderer_GetShaderConstantPointer_tmp;
extern const __m128 DirectX_g_XMOne;
}

class BSParticleShader {
protected:
    void GeometrySetupConstantWorldViewProj(unsigned int technique, BSGraphics::ConstantGroup* constants,
                                           const NiTransform& world);
};

static inline BSGraphics::RendererShadowState& GetShadowState()
{
    BSGraphics::RendererContext* context = BSGraphics_pCurContext;
    return context ? context->shadowState : BSGraphics_pDefaultContext->shadowState;
}

// src: PC_PDB_2019 0x1428bfd90
void BSParticleShader::GeometrySetupConstantWorldViewProj(unsigned int technique,
                                                          BSGraphics::ConstantGroup* constants,
                                                          const NiTransform& world)
{
    const unsigned char offset = BSShader_pCurrentVertexShader->worldViewProjOffset;
    DirectX::XMMATRIX* destination = offset != 0xff
        ? reinterpret_cast<DirectX::XMMATRIX*>(constants->GetConstant(offset)) : &BSGraphics_Renderer_GetShaderConstantPointer_tmp;

    if (technique - 4 > 1) {
        const __m128 translation = world.translationAndScale;
        const __m128& positionAdjust = GetShadowState().positionAdjust;
        const __m128 scale = _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
        __m128 relativeTranslation = _mm_sub_ps(translation, positionAdjust);
        relativeTranslation = _mm_shuffle_ps(relativeTranslation, relativeTranslation, _MM_SHUFFLE(0, 2, 1, 3));
        relativeTranslation = _mm_move_ss(relativeTranslation, DirectX_g_XMOne);
        relativeTranslation = _mm_shuffle_ps(relativeTranslation, relativeTranslation, _MM_SHUFFLE(0, 2, 1, 3));

        DirectX::XMMATRIX worldMatrix;
        worldMatrix.r[1] = _mm_mul_ps(world.rotation[1], scale);
        worldMatrix.r[0] = _mm_mul_ps(world.rotation[0], scale);
        worldMatrix.r[3] = relativeTranslation;
        worldMatrix.r[2] = _mm_mul_ps(world.rotation[2], scale);
        *destination = DirectX::XMMatrixMultiplyTranspose(worldMatrix, GetShadowState().viewProjection);
    } else {
        const DirectX::XMMATRIX& viewProjection = GetShadowState().viewProjection;
        const __m128 low01 = _mm_shuffle_ps(viewProjection.r[0], viewProjection.r[1], 0x44);
        const __m128 high01 = _mm_shuffle_ps(viewProjection.r[0], viewProjection.r[1], 0xee);
        const __m128 low23 = _mm_shuffle_ps(viewProjection.r[2], viewProjection.r[3], 0x44);
        const __m128 high23 = _mm_shuffle_ps(viewProjection.r[2], viewProjection.r[3], 0xee);
        DirectX::XMMATRIX transpose;
        transpose.r[0] = _mm_shuffle_ps(low01, low23, 0x88);
        transpose.r[1] = _mm_shuffle_ps(low01, low23, 0xdd);
        transpose.r[2] = _mm_shuffle_ps(high01, high23, 0x88);
        transpose.r[3] = _mm_shuffle_ps(high01, high23, 0xdd);
        *destination = transpose;
    }
}

// @f4 0x1428bff30
namespace ns_BSParticleShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSParticleShader (src: RTTI)
struct BSParticleShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSParticleShader@@6B@
extern const void* const BSParticleShader_vftable_NiRefObject[];
// src: RTTI vtable ??_7BSParticleShader@@6BBSReloadShaderI@@@
extern const void* const BSParticleShader_vftable_BSReloadShaderI[];
extern void* BSParticleShader_pInstance;
void BSShader_DeleteShaders(void* object);
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSParticleShader vtable)
BSParticleShader* BSParticleShader_ScalarDeletingDestructor(BSParticleShader* object, uint32_t flags)
{
    object->vtable = BSParticleShader_vftable_NiRefObject;
    object->vtableBSReloadShaderI = BSParticleShader_vftable_BSReloadShaderI;
    BSParticleShader_pInstance = 0;
    BSShader_DeleteShaders(object);
    BSShader_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSParticleShader_scalar_deleting_dtor
