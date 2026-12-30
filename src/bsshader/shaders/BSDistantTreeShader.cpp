// Functions of bsshader/shaders/BSDistantTreeShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <d3d11.h>
#include <DirectXMath.h>
#include "NiPoint3A.h"
#include "BSTArray.h"
#include "shared/BSShader.h"
#include "types/BSRenderPass.h"
#include "types/BSDistantTreeShader.h"
#include "types/BSShaderProperty.h"

// @f4 0x142889380  bsshader/shaders/BSDistantTreeShader.cpp:48
namespace ns_BSDistantTreeShader_ctor {
extern "C" void BSShader_ctor(void* self, const char* name);
extern "C" void* BSDistantTreeShader_vftable_NiRefObject;
extern "C" void* BSDistantTreeShader_vftable_BSReloadShaderI;
extern "C" void* BSDistantTreeShader_pInstance;

struct BSDistantTreeShader {
    void* vtable;
    void* unk08;
    void* vtable10;
    uint32_t iShaderType;
    uint8_t unk1c[0x100];
    uint32_t uiNumInstances;
};

extern "C" BSDistantTreeShader* BSDistantTreeShader_ctor(BSDistantTreeShader* self)
{
    BSShader_ctor(self, "DistantTree");
    self->uiNumInstances = 0;
    self->vtable = &BSDistantTreeShader_vftable_NiRefObject;
    self->iShaderType = 2;
    self->vtable10 = &BSDistantTreeShader_vftable_BSReloadShaderI;
    BSDistantTreeShader_pInstance = self;
    return self;
}
}   // namespace ns_BSDistantTreeShader_ctor

// @f4 0x1428893e0  bsshader/shaders/BSDistantTreeShader.cpp:54
namespace ns_BSDistantTreeShader_dtor {
struct BSDistantTreeShader;

struct BSDistantTreeShader
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
};

extern unsigned __int64 BSDistantTreeShader_pInstance;
extern void* BSDistantTreeShader_vftable_NiRefObject[];
extern void* BSDistantTreeShader_vftable_BSReloadShaderI[];
void BSShader_DeleteShaders();
void BSShader_dtor(BSDistantTreeShader*);

void BSDistantTreeShader_dtor(BSDistantTreeShader* apThis)
{
	apThis->pVtable = BSDistantTreeShader_vftable_NiRefObject;
	apThis->pVtable10 = BSDistantTreeShader_vftable_BSReloadShaderI;
	BSDistantTreeShader_pInstance = 0;
	BSShader_DeleteShaders();
	BSShader_dtor(apThis);
}
}   // namespace ns_BSDistantTreeShader_dtor

// @f4 0x142889430  bsshader/shaders/BSDistantTreeShader.cpp:195
void BSShader_EndTechnique();

void BSDistantTreeShader_RestoreTechnique(void)
{
    BSShader_EndTechnique();
    return;
}

// @f4 0x1428899a0  bsshader/shaders/BSDistantTreeShader.cpp:206
namespace ns_BSDistantTreeShader_SetupGeometry {

// src: reasoned (NiAVObject world transform at 0x70: rotation rows, then translate with scale in w)
class BSGeometry {
public:
    uint8_t pad_0000[0x70];
    DirectX::XMVECTOR kWorldRotate[3];
    DirectX::XMVECTOR kWorldTranslateScale;
};

class BSRenderPass {
public:
    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
};

namespace BSGraphics {

enum ConstantGroupLevel {
    CONSTANT_GROUP_LEVEL_GEOMETRY = 2
};

class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
};

class VertexShader {
public:
    uint8_t pad_0000[0x58];
    uint8_t ucConstantOffsets[20];
};

struct RendererShadowState {
    uint8_t pad_0000[0x620];
    ID3D11Buffer* pVSConstantBuffers[3];
    uint8_t pad_0638[0x6b0 - 0x638];
    NiPoint3A kPosAdjust;
    uint8_t pad_06c0[0x7a0 - 0x6c0];
    DirectX::XMMATRIX kViewProj;
};

class Context {
public:
    ConstantGroup& GetConstantBuffer(VertexShader* apShader, ConstantGroupLevel aeLevel);

    uint8_t pad_0000[0x1b70];
    RendererShadowState kCurrentState;
};

void CheckCurrentThread();

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

class Renderer {
public:
    const NiPoint3A& QPosAdjust() const;
};

// @f4-second-body 0x141c95a70
inline const NiPoint3A& Renderer::QPosAdjust() const {
    Context* pContext = BSGraphics_pCurContext;
    RendererShadowState* pState = pContext ? &pContext->kCurrentState : &BSGraphics_pDefaultContext->kCurrentState;
    return pState->kPosAdjust;
}

} // namespace BSGraphics

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::VertexShader* BSShader_pCurrentVertexShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[];

class BSDistantTreeShader {
public:
    virtual void SetupGeometry(BSRenderPass* apCurrentPass);
};

// src: PC_PDB_2019 0x1428899a0
void BSDistantTreeShader::SetupGeometry(BSRenderPass* apCurrentPass) {
    using namespace DirectX;
    BSGeometry* pGeometry = apCurrentPass->pGeometry;

    XMMATRIX kobjmat;
    XMVECTOR kTranslateScale = pGeometry->kWorldTranslateScale;
    const NiPoint3A& kPosAdjust = BSGraphics_gRenderer.QPosAdjust();
    XMVECTOR kScale = XMVectorSplatW(kTranslateScale);
    XMVECTOR kPos = XMVectorSubtract(kTranslateScale, _mm_load_ps(&kPosAdjust.x));
    kPos = XM_PERMUTE_PS(kPos, _MM_SHUFFLE(0, 2, 1, 3));
    kPos = _mm_move_ss(kPos, g_XMOne);
    kobjmat.r[1] = XMVectorMultiply(pGeometry->kWorldRotate[1], kScale);
    kobjmat.r[0] = XMVectorMultiply(pGeometry->kWorldRotate[0], kScale);
    kobjmat.r[3] = XM_PERMUTE_PS(kPos, _MM_SHUFFLE(0, 2, 1, 3));
    kobjmat.r[2] = XMVectorMultiply(pGeometry->kWorldRotate[2], kScale);

    BSGraphics::VertexShader* pShader = BSShader_pCurrentVertexShader;
    BSGraphics::CheckCurrentThread();
    BSGraphics::ConstantGroup& kGroup = BSGraphics::BSGraphics_pCurContext->GetConstantBuffer(pShader, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    if (kGroup.pBuffer) {
        D3D11_MAPPED_SUBRESOURCE kMapped;
        BSGraphics::BSGraphics_pContext->Map(kGroup.pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &kMapped);
        kGroup.pData = static_cast<float*>(kMapped.pData);
    }

    uint8_t ucOffset = BSShader_pCurrentVertexShader->ucConstantOffsets[17];
    XMMATRIX* pDest = reinterpret_cast<XMMATRIX*>((ucOffset != 0xff) ? (kGroup.pData + ucOffset) : BSGraphics_Renderer_GetShaderConstantPointer_tmp);
    BSGraphics::Context* pContext = BSGraphics::BSGraphics_pCurContext;
    BSGraphics::RendererShadowState* pState = pContext ? &pContext->kCurrentState : &BSGraphics::BSGraphics_pDefaultContext->kCurrentState;
    *pDest = XMMatrixMultiplyTranspose(kobjmat, pState->kViewProj);

    BSGraphics::CheckCurrentThread();
    if (kGroup.pBuffer)
        BSGraphics::BSGraphics_pContext->Unmap(kGroup.pBuffer, 0);

    BSGraphics::CheckCurrentThread();
    pContext = BSGraphics::BSGraphics_pCurContext;
    BSGraphics::RendererShadowState* pCurrent = pContext ? &pContext->kCurrentState : &BSGraphics::BSGraphics_pDefaultContext->kCurrentState;
    if (kGroup.pBuffer != pCurrent->pVSConstantBuffers[BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY]) {
        BSGraphics::BSGraphics_pContext->VSSetConstantBuffers(BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY, 1, &kGroup.pBuffer);
        pCurrent->pVSConstantBuffers[BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY] = kGroup.pBuffer;
    }
}
}   // namespace ns_BSDistantTreeShader_SetupGeometry

// @f4 0x142889bb0  bsshader/shaders/BSDistantTreeShader.cpp:227


// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDistantTreeShader::RestoreGeometry(BSRenderPass* currentPass)
{
}

// @f4 0x142889bc0  bsshader/shaders/BSDistantTreeShader.cpp:239
void BSsprintf_char_uint64(void* buffer, uint32_t size, const char* text);

// Writes the name of distant-tree pass index into the buffer.
void BSDistantTreeShader_GetTechniqueName(void* unused, uint32_t index, void* buffer, uint32_t size)
{
    switch (index) {
    case 0:
        BSsprintf_char_uint64(buffer, size, "BSDistantTree");
        break;
    case 1:
        BSsprintf_char_uint64(buffer, size, "BSDistantTreeDepth");
        break;
    }
}

// @f4 0x142889c00  bsshader/shaders/BSDistantTreeShader.cpp:253
// Returns argument 1 unchanged.
int BSDistantTreeShader_GetTechniqueID(int value) { return value; }

// @f4 0x142889c10  bsshader/shaders/BSDistantTreeShader.cpp:63
void BSShader_DeleteShaders();

void BSDistantTreeShader_Shutdown(void)
{
    BSShader_DeleteShaders();
    return;
}

// @f4 0x142889c20  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSDistantTreeShader_lambda_3060215c_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x142889c30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDistantTreeShader_lambda_3060215c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSDistantTreeShader_lambda_3060215c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSDistantTreeShader_lambda_3060215c_operator_call

// @f4 0x142889cc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDistantTreeShader_lambda_3a27b8b2_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSDistantTreeShader_lambda_3a27b8b2_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSDistantTreeShader_lambda_3a27b8b2_operator_call

// @f4 0x142889ce0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSDistantTreeShader_lambda_3a27b8b2_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x142889d10
namespace ns_BSDistantTreeShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSDistantTreeShader (src: RTTI)
struct BSDistantTreeShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSDistantTreeShader@@6B@
extern const void* const BSDistantTreeShader_vftable_NiRefObject[];
// src: RTTI vtable ??_7BSDistantTreeShader@@6BBSReloadShaderI@@@
extern const void* const BSDistantTreeShader_vftable_BSReloadShaderI[];
extern void* BSDistantTreeShader_pInstance;
void BSShader_DeleteShaders(void* object);
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSDistantTreeShader vtable)
BSDistantTreeShader* BSDistantTreeShader_ScalarDeletingDestructor(BSDistantTreeShader* object, uint32_t flags)
{
    object->vtable = BSDistantTreeShader_vftable_NiRefObject;
    object->vtableBSReloadShaderI = BSDistantTreeShader_vftable_BSReloadShaderI;
    BSDistantTreeShader_pInstance = 0;
    BSShader_DeleteShaders(object);
    BSShader_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSDistantTreeShader_scalar_deleting_dtor

// @f4 0x142b4e350  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDistantTreeShader {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void atexit_atonexit(void (*callback)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDistantTreeShader();

void init_BSResource_StreamerTraits_MaxKeyValue_BSDistantTreeShader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSDistantTreeShader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDistantTreeShader

// @f4 0x142c0aea0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDistantTreeShader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDistantTreeShader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDistantTreeShader
