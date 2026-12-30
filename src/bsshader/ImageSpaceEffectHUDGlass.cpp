// Functions of bsshader/ImageSpaceEffectHUDGlass in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <emmintrin.h>
#include <new>
#include "BSTArray.h"
#include "shared/HandleOwner.h"
#include "shared/ImageSpaceEffectParam.h"
#include "shared/Shader.h"
#include "Setting.h"
#include "types/BSDynamicTriShape.h"
#include "enums/BSGraphics.h"

// @f4 0x1428d65d0  bsshader/ImageSpaceEffectHUDGlass.cpp:354
// Does nothing (an empty override or callback).
void ImageSpaceEffectHUDGlass_KillSDM()
{
}

// @f4 0x1428d65e0  bsshader/ImageSpaceEffectHUDGlass.cpp:87
namespace ns_ImageSpaceEffectHUDGlass_ctor {
struct ImageSpaceTexture;
struct BSDynamicTriShape;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t BSGraphics_gRenderer; // the renderer
extern ImageSpaceTexture Blur1Tex; // Blur1Tex
extern ImageSpaceTexture Blur2Tex; // Blur2Tex
extern void* ImageSpaceEffectHUDGlass_vftable[]; // ImageSpaceEffectHUDGlass vtable

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateAligned(size_t size, uint32_t alignment)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, alignment, true);
}

// NiTArray<ImageSpaceTexture*>: the element setter is inline.
struct ImageSpaceTextureArray
{
    void* vtable;
    ImageSpaceTexture** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;

    void SetAt(uint32_t index, ImageSpaceTexture* element)
    {
        if (index >= m_usSize) {
            m_usSize = static_cast<uint16_t>(index + 1);
            if (element)
                ++m_usESize;
        } else if (element && !m_pBase[index]) {
            ++m_usESize;
        }
        m_pBase[index] = element;
    }
};

struct ImageSpaceEffectHUDGlass
{
    void** vtable;
    uint8_t effectData[0x38];
    ImageSpaceTextureArray textures;
    uint8_t effectState[0x50];
    bool bIsActive;
    uint8_t unkA9[7];
    bool bClearMode;
    uint32_t uiCurrentGeometry;
    BSDynamicTriShape* pGeometry[5];
    BSDynamicTriShape* pClearGeometry[5];
    const void* pUIShaderFXInfoArray;
    bool UsedQuads;
};

void ImageSpaceEffect_ctor(ImageSpaceEffectHUDGlass* effect);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(ImageSpaceTextureArray* textures, uint32_t size);
void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture* texture, uint32_t format);
void ImageSpaceEffect_SetEffectCount(ImageSpaceEffectHUDGlass* effect, int32_t count);
BSDynamicTriShape* BSDynamicTriShape_ctor_uint64(void* memory, uint64_t vertexDesc, uint32_t vertexCount, uint32_t triangleCount, uint32_t dataSize);
void* BSGraphics_Renderer_CreateDynamicTriShape(void* renderer, uint64_t vertexDesc, uint32_t vertexCount);
void BSGeometry_SetRendererData(BSDynamicTriShape* shape, void* rendererData);

inline BSDynamicTriShape* CreateQuadGeometry(uint64_t vertexDesc)
{
    void* memory = AllocateAligned(0x1b0, 0x10);
    BSDynamicTriShape* shape = memory ? BSDynamicTriShape_ctor_uint64(memory, vertexDesc, 0x400, 0x200, 0x3000) : 0;
    return shape;
}

// Builds the HUD glass effect: two blur textures and five pairs of dynamic quad shapes.
ImageSpaceEffectHUDGlass* ImageSpaceEffectHUDGlass_ctor(ImageSpaceEffectHUDGlass* effect)
{
    ImageSpaceEffect_ctor(effect);
    effect->vtable = ImageSpaceEffectHUDGlass_vftable;
    effect->pUIShaderFXInfoArray = 0;
    effect->UsedQuads = false;

    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&effect->textures, 4);
    ImageSpaceTexture_SetTextureRenderTarget(&Blur1Tex, 0x18);
    ImageSpaceTexture_SetTextureRenderTarget(&Blur2Tex, 0x19);
    effect->textures.SetAt(2, &Blur1Tex);
    effect->textures.SetAt(3, &Blur2Tex);
    ImageSpaceEffect_SetEffectCount(effect, 8);

    const uint64_t vertexDesc = 0x840000002000030ull;
    for (size_t index = 0; index < 5; ++index) {
        effect->pGeometry[index] = CreateQuadGeometry(vertexDesc);
        BSGeometry_SetRendererData(effect->pGeometry[index], BSGraphics_Renderer_CreateDynamicTriShape(&BSGraphics_gRenderer, vertexDesc, 0x400));
        effect->pClearGeometry[index] = CreateQuadGeometry(vertexDesc);
        BSGeometry_SetRendererData(effect->pClearGeometry[index], BSGraphics_Renderer_CreateDynamicTriShape(&BSGraphics_gRenderer, vertexDesc, 0x400));
    }

    effect->bIsActive = false;
    effect->bClearMode = false;
    effect->uiCurrentGeometry = 0;
    return effect;
}
}   // namespace ns_ImageSpaceEffectHUDGlass_ctor

// @f4 0x1428d6810  bsshader/ImageSpaceEffectHUDGlass.cpp:109
namespace ns_ImageSpaceEffectHUDGlass_dtor {
struct ImageSpaceEffectHUDGlass;
struct ImageSpaceEffectParam;

struct ImageSpaceEffectHUDGlass
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* pEffectParamList_m_pBase; // +0x30
    uint8_t pad38[0x2];
    unsigned short pEffectParamList_m_usSize; // +0x3a
    unsigned short pEffectParamList_m_usESize; // +0x3c
};

struct ImageSpaceEffectParam
{
    virtual void vf0(int);
};

extern unsigned char ImageSpaceEffectHUDGlass_vftable[];
void ImageSpaceEffect_dtor(void*);

void ImageSpaceEffectHUDGlass_dtor(ImageSpaceEffectHUDGlass* apArg1)
{
    apArg1->m0 = ImageSpaceEffectHUDGlass_vftable;
    int cur = 0;
    do
    {
        if ((*(void**)((uint8_t*)apArg1->pEffectParamList_m_pBase + (((unsigned __int64)(unsigned int)cur) * 8))) != 0)
        {
            ImageSpaceEffectParam* sub = (ImageSpaceEffectParam*)(*(void**)((uint8_t*)apArg1->pEffectParamList_m_pBase + (((unsigned __int64)(unsigned int)cur) * 8)));
            sub->vf0(1);
            if ((unsigned int)cur >= (unsigned int)apArg1->pEffectParamList_m_usSize)
            {
                apArg1->pEffectParamList_m_usSize = cur + 1;
            }
            else
            {
                if ((*(void**)((uint8_t*)apArg1->pEffectParamList_m_pBase + (((unsigned __int64)(unsigned int)cur) * 8))) != 0)
                {
                    apArg1->pEffectParamList_m_usESize += 0xffff;
                }
            }
            (*(void**)((uint8_t*)apArg1->pEffectParamList_m_pBase + (((unsigned __int64)(unsigned int)cur) * 8))) = 0;
        }
        cur = cur + 1;
    } while ((cur) < 8);
    ImageSpaceEffect_dtor(apArg1);
}
}   // namespace ns_ImageSpaceEffectHUDGlass_dtor

// @f4 0x1428d68c0  bsshader/ImageSpaceEffectHUDGlass.cpp:121
namespace ns_ImageSpaceEffectHUDGlass_SetupHelper {
// MemoryManager instance storage  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(unsigned char* buffer, __int64 size, unsigned int flags, bool clear);
// ImageSpaceShaderParam constructor  // src: PDB 1.10.155
extern void* ImageSpaceShaderParam_ctor(void* block);
// ImageSpaceShaderParam::SetBlurClearMode  // src: PDB 1.10.155
extern void ImageSpaceShaderParam_SetBlurClearMode(void* param);
// ImageSpaceShaderParam::ResizeConstantGroup  // src: PDB 1.10.155
extern void ImageSpaceShaderParam_ResizeConstantGroup(void* param, unsigned int vertexSize, unsigned int pixelSize);
// ImageSpaceEffect::SetEffect  // src: PDB 1.10.155
extern void ImageSpaceEffect_SetEffect(void* self, unsigned int index, void* effect, void* param, unsigned int destTarget);
// ImageSpaceEffect::SetEffectInputs  // src: PDB 1.10.155
extern void ImageSpaceEffect_SetEffectInputs(void* self, unsigned int index, unsigned int input, unsigned int filter);
extern void ImageSpaceEffect_SetEffectInputs_2(void* self, unsigned int index, unsigned int input1, unsigned int input2, unsigned int filter1, unsigned int filter2);

struct ImageSpaceEffect;
struct ImageSpaceShaderParam;

// NiTArray<ImageSpaceEffect *>  // src: PDB 1.10.155
struct EffectArray {
    void* vftable;              // 0x00
    ImageSpaceEffect** m_pBase; // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

// NiTArray<ImageSpaceEffectParam *>  // src: PDB 1.10.155
struct ParamArray {
    void* vftable;  // 0x00
    void** m_pBase; // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

// ImageSpaceEffect  // src: PDB 1.10.155
struct ImageSpaceEffect {
    void* vftable;             // 0x00
    char pad[0x08];            // 0x08
    EffectArray pEffectList;   // 0x10
    ParamArray pEffectParamList; // 0x28
    ParamArray pTextures;      // 0x40
    char tail[0x58];           // 0x58
};

// Constant group state following an effect's texture array  // src: PDB 1.10.155
struct EffectConstants {
    char pad0[0x1c0];        // 0x000
    unsigned char bClear;    // 0x1c0
    char pad1[0x2f];         // 0x1c1
    unsigned int uiVSize;    // 0x1f0
    char pad2[0x14];         // 0x1f4
    unsigned int uiPSize;    // 0x208
};

// ImageSpaceManager  // src: PDB 1.10.155
struct ImageSpaceManager {
    char pad0[0x10];          // 0x00
    EffectArray pEffectList;  // 0x10
    char tail[0x100];         // 0x28
};

// ImageSpaceEffectHUDGlass  // src: PDB 1.10.155
struct ImageSpaceEffectHUDGlass {
    char pad0[0x28];              // 0x00
    ParamArray pEffectParamList;  // 0x28
    char tail[0x100];             // 0x40

    ImageSpaceShaderParam* SetupHelper(ImageSpaceManager* apManager, unsigned int auiIndex,
        unsigned int auiEffectIndex, unsigned int auiDestTarget,
        unsigned int auiInputTarget1, unsigned int auiInputTarget2);
};

// ImageSpaceEffectHUDGlass::SetupHelper  // src: PC_PDB_2019 0x1428d68c0
ImageSpaceShaderParam* ImageSpaceEffectHUDGlass::SetupHelper(
    ImageSpaceManager* apManager,
    unsigned int auiIndex,
    unsigned int auiEffectIndex,
    unsigned int auiDestTarget,
    unsigned int auiInputTarget1,
    unsigned int auiInputTarget2)
{
    if (MemoryManager_Instance_uiinitFence != 2u)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* block = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x90, 0, false);
    void*** pTextureBases = nullptr;
    ImageSpaceShaderParam* param;
    if (block != nullptr)
        param = (ImageSpaceShaderParam*)ImageSpaceShaderParam_ctor(block);
    else
        param = nullptr;
    ImageSpaceShaderParam_SetBlurClearMode(param);

    ImageSpaceEffect* effect = apManager->pEffectList.m_pBase[auiEffectIndex];
    if (effect != nullptr)
        pTextureBases = &effect[-2].pTextures.m_pBase;

    unsigned int vertexSize = ((EffectConstants*)pTextureBases)->uiVSize - 1u;
    unsigned int pixelSize = ((EffectConstants*)pTextureBases)->uiPSize;
    ((EffectConstants*)pTextureBases)->bClear = 0;
    ImageSpaceShaderParam_ResizeConstantGroup(param, vertexSize, pixelSize);

    if (auiIndex >= this->pEffectParamList.m_usSize) {
        this->pEffectParamList.m_usSize = (unsigned short)(auiIndex + 1u);
        if (param != nullptr)
            ++this->pEffectParamList.m_usESize;
    } else {
        if (param != nullptr) {
            if (this->pEffectParamList.m_pBase[auiIndex] == nullptr)
                ++this->pEffectParamList.m_usESize;
        } else if (this->pEffectParamList.m_pBase[auiIndex] != nullptr) {
            --this->pEffectParamList.m_usESize;
        }
    }
    this->pEffectParamList.m_pBase[auiIndex] = param;
    ImageSpaceEffect_SetEffect(this, auiIndex, (void*)(pTextureBases + 35), param, auiDestTarget);

    if (auiInputTarget1 != 0xffffffffu) {
        if (auiInputTarget2 == 0xffffffffu)
            ImageSpaceEffect_SetEffectInputs(this, auiIndex, auiInputTarget1, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
        else
            ImageSpaceEffect_SetEffectInputs_2(this, auiIndex, auiInputTarget1, auiInputTarget2, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    }
    return param;
}
}   // namespace ns_ImageSpaceEffectHUDGlass_SetupHelper

// @f4 0x1428d6a30  bsshader/ImageSpaceEffectHUDGlass.cpp:142
namespace ns_ImageSpaceEffectHUDGlass_Setup {
struct ImageSpaceEffectHUDGlass;

struct ImageSpaceEffectHUDGlass
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

extern unsigned char fDownSample1024[];
void* NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void*, int);
void ImageSpaceShaderParam_SetPixelConstant_3(void*, int, void*, int);
void* ImageSpaceEffect_SetEffectCount(void*, int);
void* ImageSpaceEffectHUDGlass_SetupHelper(void*, void*, int, int, int, int, int);

void ImageSpaceEffectHUDGlass_Setup(ImageSpaceEffectHUDGlass* apArg1, void* apManager)
{
    ImageSpaceEffect_SetEffectCount(apArg1, 8);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&apArg1->m40, 4);
    ImageSpaceEffectHUDGlass_SetupHelper(apArg1, apManager, 0, 0x9d, 0, 1, -1);
    void* result4 = ImageSpaceEffectHUDGlass_SetupHelper(apArg1, apManager, 0 + 1, 0 + 0x66, 2, 0, -1);
    ImageSpaceEffectHUDGlass_SetupHelper(apArg1, apManager, 0 + 2, 0x9e, 3, 2, -1);
    ImageSpaceEffectHUDGlass_SetupHelper(apArg1, apManager, 0 + 3, 0x9f, 2, 3, -1);
    ImageSpaceEffectHUDGlass_SetupHelper(apArg1, apManager, 0 + 4, 0x9c, 1, 0, 2);
    ImageSpaceEffectHUDGlass_SetupHelper(apArg1, apManager, 0 + 5, 0 + 0x48, 0, 1, -1);
    ImageSpaceEffectHUDGlass_SetupHelper(apArg1, apManager, 0 + 7, 0xce, 0, -1, -1);
    ImageSpaceShaderParam_SetPixelConstant_3(result4, 0 + 2, fDownSample1024, 0 + 0x40);
}
}   // namespace ns_ImageSpaceEffectHUDGlass_Setup

// @f4 0x1428d6bc0  bsshader/ImageSpaceEffectHUDGlass.cpp:274
namespace ns_ImageSpaceEffectHUDGlass_Render {
// ImageSpaceEffectHUDGlass::Render  // src: PDB 1.10.155

extern "C" const char str_HUDGlass_Clear[];    // "HUDGlass Clear"
extern "C" void* BSGraphics_pDefaultContext;           // BSGraphics::pDefaultContext  // src: CommonLibF4
extern "C" unsigned char BSGraphics_gRenderer[]; // BSGraphics::gRenderer  // src: PDB 1.10.155
extern "C" unsigned tls_index;        // _tls_index  // src: PDB 1.10.155

namespace BSGraphics
{
enum RasterStateCullMode : int
{
    RASTER_STATE_CULL_MODE_NONE = 0,
    RASTER_STATE_CULL_MODE_BACK = 1,
    RASTER_STATE_CULL_MODE_FRONT = 2,
};

struct RendererShadowState
{
    int uiDirty;                                          // 0x00
    char pad_0004[0x10];                                  // 0x04
    int uiPSTextureDirty;                                 // 0x14
    char pad_0018[0xA4];                                  // 0x18
    BSGraphics::RasterStateCullMode eRasterStateCullMode; // 0xBC
    char pad_00C0[0x320];                                 // 0xC0
    void* pPSTexture[16];                                 // 0x3E0
};

struct Context
{
    char pad_0000[0x1B70];
    RendererShadowState ShadowState;                      // 0x1B70
};
}

extern "C" __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext; // BSGraphics::pCurrentContext  // src: PDB 1.10.155


struct ImageSpaceManager
{
    char pad_0000[0x30];
    BSDynamicTriShape* spScreenTriShapeColors;            // 0x30
};
extern "C" ImageSpaceManager* ImageSpaceManager_pInstance;

struct ImageSpaceEffect
{
    virtual ~ImageSpaceEffect();                          // slot 0
    virtual void Render(BSDynamicTriShape* apGeometry, ImageSpaceEffectParam* apParam); // slot 1
    virtual void Dispatch();                              // slot 2
    virtual void Setup();                                 // slot 3
    virtual void Shutdown();                              // slot 4
    virtual void BorrowTextures();                        // slot 5
    virtual void ReturnTextures();                        // slot 6
    virtual void UpdateComputeShaderParam();              // slot 7
    virtual bool IsActive();                              // slot 8
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam); // slot 9
    virtual bool SetRenderStates();                       // slot 10
    virtual bool RestoreRenderStates();                   // slot 11

    bool bIsActive;                                       // 0x08
    bool bParamsChanged;                                  // 0x09
    char pad_000A[6];                                     // 0x0A
    void* pEffectList_vtbl;                               // 0x10
    ImageSpaceEffect** pEffectList_base;                  // 0x18
    char pad_0020[0x10];                                  // 0x20
    ImageSpaceEffectParam** pEffectParamList_base;        // 0x30
    char pad_0038[0x78];                                  // 0x38
};

struct ImageSpaceEffectHUDGlass : ImageSpaceEffect
{
    bool bClearMode;                                      // 0xB0
    unsigned int uiCurrentGeoemtry;                       // 0xB4
    BSDynamicTriShape* pGeometry[5];                      // 0xB8
    BSDynamicTriShape* pClearGeometry[5];                 // 0xE0

    // src: PDB 1.10.155
    void Render(BSDynamicTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// BSGraphics::Renderer::PushDebugMarker  // src: PDB 1.10.155
extern "C" void BSGraphics_Renderer_PushDebugMarker(void* apRenderer, const char* apText);

// BSGraphics::Renderer::PopDebugMarker  // src: PDB 1.10.155
extern "C" void BSGraphics_Renderer_PopDebugMarker(void* apRenderer);

// ImageSpaceEffect::ApplyEffectTextures  // src: PDB 1.10.155
extern "C" void ImageSpaceEffect_ApplyEffectTextures(ImageSpaceEffect* apEffect, unsigned int auiStage);

// ImageSpaceEffectHUDGlass::UpdateGeometry  // src: PDB 1.10.155
extern "C" bool ImageSpaceEffectHUDGlass_UpdateGeometry(ImageSpaceEffectHUDGlass* apThis, BSDynamicTriShape* apGeometry);

// src: PDB 1.10.155
void ImageSpaceEffectHUDGlass::Render(BSDynamicTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    if (this->bClearMode)
    {
        if (++this->uiCurrentGeoemtry == 5)
            this->uiCurrentGeoemtry = 0;
    }

    BSDynamicTriShape* shape = this->bClearMode ? this->pClearGeometry[this->uiCurrentGeoemtry] : this->pGeometry[this->uiCurrentGeoemtry];
    if (!ImageSpaceEffectHUDGlass_UpdateGeometry(this, shape))
    {
        shape = ImageSpaceManager_pInstance->spScreenTriShapeColors;
    }

    if (this->bClearMode)
    {
        BSGraphics_Renderer_PushDebugMarker(BSGraphics_gRenderer, str_HUDGlass_Clear);
        ImageSpaceEffect_ApplyEffectTextures(this, 7);

        for (int i = 0; i < 15; ++i)
        {
            BSGraphics::RendererShadowState* shadowState;
            if (BSGraphics_pCurContext != nullptr)
                shadowState = &BSGraphics_pCurContext->ShadowState;
            else
                shadowState = &((BSGraphics::Context*)BSGraphics_pDefaultContext)->ShadowState;

            if (shadowState->pPSTexture[i] != nullptr)
            {
                shadowState->pPSTexture[i] = nullptr;
                shadowState->uiPSTextureDirty |= (1 << i);
            }
        }

        ImageSpaceEffect* effect = this->pEffectList_base[7];
        BSGraphics::RendererShadowState* shadowState;
        if (BSGraphics_pCurContext != nullptr)
            shadowState = &BSGraphics_pCurContext->ShadowState;
        else
            shadowState = &((BSGraphics::Context*)BSGraphics_pDefaultContext)->ShadowState;

        if (shadowState->eRasterStateCullMode != BSGraphics::RASTER_STATE_CULL_MODE_NONE)
        {
            shadowState->uiDirty |= 8;
            shadowState->eRasterStateCullMode = BSGraphics::RASTER_STATE_CULL_MODE_NONE;
        }

        effect->Render(shape, this->pEffectParamList_base[7]);

        if (BSGraphics_pCurContext != nullptr)
            shadowState = &BSGraphics_pCurContext->ShadowState;
        else
            shadowState = &((BSGraphics::Context*)BSGraphics_pDefaultContext)->ShadowState;

        if (shadowState->eRasterStateCullMode != BSGraphics::RASTER_STATE_CULL_MODE_BACK)
        {
            shadowState->uiDirty |= 8;
            shadowState->eRasterStateCullMode = BSGraphics::RASTER_STATE_CULL_MODE_BACK;
        }

        BSGraphics_Renderer_PopDebugMarker(BSGraphics_gRenderer);
    }
    else
    {
        this->UpdateParams(apParam);

        for (int i = 0; i < 5; ++i)
        {
            ImageSpaceEffect_ApplyEffectTextures(this, i);

            ImageSpaceEffect* effect = this->pEffectList_base[i];

            BSGraphics::RendererShadowState* shadowState;
            if (BSGraphics_pCurContext != nullptr)
                shadowState = &BSGraphics_pCurContext->ShadowState;
            else
                shadowState = &((BSGraphics::Context*)BSGraphics_pDefaultContext)->ShadowState;

            if (shadowState->eRasterStateCullMode != BSGraphics::RASTER_STATE_CULL_MODE_NONE)
            {
                shadowState->uiDirty |= 8;
                shadowState->eRasterStateCullMode = BSGraphics::RASTER_STATE_CULL_MODE_NONE;
            }

            BSDynamicTriShape* renderGeo = shape;
            if (i == 1)
            {
                renderGeo = apGeometry;
            }
            else if ((unsigned int)(i - 2) <= 1 && shape != apGeometry)
            {
                renderGeo = this->pClearGeometry[this->uiCurrentGeoemtry];
            }

            effect->Render(renderGeo, this->pEffectParamList_base[i]);

            if (BSGraphics_pCurContext != nullptr)
                shadowState = &BSGraphics_pCurContext->ShadowState;
            else
                shadowState = &((BSGraphics::Context*)BSGraphics_pDefaultContext)->ShadowState;

            if (shadowState->eRasterStateCullMode != BSGraphics::RASTER_STATE_CULL_MODE_BACK)
            {
                shadowState->uiDirty |= 8;
                shadowState->eRasterStateCullMode = BSGraphics::RASTER_STATE_CULL_MODE_BACK;
            }
        }
    }
}
}   // namespace ns_ImageSpaceEffectHUDGlass_Render

// @f4 0x1428d6e60  bsshader/ImageSpaceEffectHUDGlass.cpp:329
namespace ns_ImageSpaceEffectHUDGlass_UpdateParams {
// src: PC_PDB_2019 (class name)
class ImageSpaceTexture {
public:
    void GetDimensions(int& aiWidth, int& aiHeight) const;
};

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam {
public:
    void SetPixelConstant(int aiIndex, float afX, float afY, float afZ, float afW);
};

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectParam;

extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;   // dynamic resolution width scale
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;   // dynamic resolution height scale

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectHUDGlass {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);

    uint8_t unk08[0x30 - 0x08];
    ImageSpaceShaderParam** pShaderParams;   // BSTArray data
    uint8_t unk38[0x48 - 0x38];
    ImageSpaceTexture** pTextures;           // BSTArray data
};

extern float fSrcWidth;   // fSrcWidth
extern float fSrcHeight;   // fSrcHeight

// src: PC_PDB_2019 0x1428d6e60
bool ImageSpaceEffectHUDGlass::UpdateParams(ImageSpaceEffectParam* apParam)
{
    const float fOne = 1.0f;
    const float fZero = 0.0f;
    int iwidth;
    int iheight;
    pTextures[1]->GetDimensions(iwidth, iheight);
    fSrcWidth = fOne / static_cast<float>(iwidth);
    fSrcHeight = fOne / static_cast<float>(iheight);
    ImageSpaceShaderParam* param = pShaderParams[1];
    param->SetPixelConstant(1, fSrcWidth, fSrcHeight, fZero, fZero);
    param->SetPixelConstant(0, BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, 2.0f / (static_cast<float>(iwidth) * BSGraphics_gRenderTargetManager_fDynamicWidthRatio),
                            2.0f / (static_cast<float>(iheight) * BSGraphics_gRenderTargetManager_fDynamicHeightRatio));

    pTextures[2]->GetDimensions(iwidth, iheight);
    const float fWidth = static_cast<float>(iwidth);
    const float fHeight = static_cast<float>(iheight);
    pShaderParams[3]->SetPixelConstant(0, fOne / fWidth, fOne / fHeight, fZero, fZero);
    pShaderParams[2]->SetPixelConstant(0, fOne / fWidth, fOne / fHeight, fZero, fZero);
    return false;
}
}   // namespace ns_ImageSpaceEffectHUDGlass_UpdateParams

// @f4 0x1428d6ff0  bsshader/ImageSpaceEffectHUDGlass.cpp:158
namespace ns_ImageSpaceEffectHUDGlass_UpdateGeometry {
struct ScreenElement {
  float bounds[4];
  float parameters[8];
  float red, green, blue, alpha;
  unsigned mode, flags;
  unsigned trailing[2];
  static unsigned channel(float value) {
    return static_cast<unsigned>(value * 255.0f);
  }
  static unsigned byteValue(float value) {
    return static_cast<unsigned char>(channel(value));
  }
  static unsigned finishColor(unsigned ab, unsigned g, unsigned r) {
    return (((ab << 8) | g) << 8) | r;
  }
  unsigned packedColor() const {
    return hasAlpha() ? finishColor(((channel(alpha) << 8) | byteValue(blue)),
                                    byteValue(green), byteValue(red))
                      : finishColor((0xffffff00u | channel(blue)),
                                    byteValue(green), byteValue(red));
  }

  bool hasAlpha() const { return ((flags >> 3) & 1) != 0; }
};

struct ScreenElements {
  ScreenElement *data;
  unsigned capacity;
  unsigned allocatorState;
  unsigned size;
};

struct ImageSpaceEffectHUDGlass {
  char passState[0xb0];
  bool bClearMode;
  char renderState[0x57];
  ScreenElements *pUIShaderFXInfoArray;
  bool UsedQuads;
};

struct BSDynamicTriShape {
  char geometry[0x160];
  unsigned TriangleCount;
  char drawState[0x10];
  unsigned uiFrameCount;
};

struct QuadVertex {
  unsigned short x, y, z, w;
  unsigned color;
  void set(unsigned short horizontal, unsigned short vertical,
           unsigned short scale, unsigned rgba) {
    x = horizontal;
    y = vertical;
    z = 0;
    w = scale;
    color = rgba;
  }
};

extern bool bDoHUDQuads_uValue_str, b49909_warnOnce;
extern float fHUDQuadsOffset_uValue_str, fSrcWidth, fSrcHeight;
extern const __m128 anonymous_namespace_CreateQuadData_XMTwo, DirectX_g_XMNegativeOne, anonymous_namespace_CreateQuadData_g_XMNegateZW;
extern QuadVertex *BSDynamicTriShape_LockDynamicData(BSDynamicTriShape *);
extern void BSDynamicTriShape_UnlockDynamicData(BSDynamicTriShape *);
extern unsigned short DirectX_PackedVector_XMConvertFloatToHalf(float);

bool ImageSpaceEffectHUDGlass_UpdateGeometry(ImageSpaceEffectHUDGlass *pass, BSDynamicTriShape *apGeom) {
  pass->UsedQuads = false;
  ScreenElements *elements = pass->pUIShaderFXInfoArray;
  if (elements && elements->size && bDoHUDQuads_uValue_str) {
    pass->UsedQuads = true;
    float scale = pass->bClearMode ? 2.0f : 1.0f;
    unsigned count = elements->size;
    scale *= fHUDQuadsOffset_uValue_str;
    __declspec(align(16)) float offsets[4] = {
        -(fSrcWidth * scale), fSrcWidth * scale,
        -(fSrcHeight * scale), fSrcHeight * scale};
    __m128 offset = _mm_load_ps(offsets);
    if (count > 256)
      count = 256;
    if (b49909_warnOnce)
      b49909_warnOnce = elements->size > 256 ? false : b49909_warnOnce;
    __m128 enlargedQuads[256];
    for (unsigned i = 0; i < count; ++i)
      enlargedQuads[i] = _mm_add_ps(_mm_loadu_ps(elements->data[i].bounds), offset);

    apGeom->TriangleCount = count * 2 < 2 ? 2 : count * 2;
    QuadVertex *vertices = BSDynamicTriShape_LockDynamicData(apGeom);
    if (vertices) {
      unsigned one = DirectX_PackedVector_XMConvertFloatToHalf(1.0f);
      for (unsigned i = 0; i < count; ++i) {
        __m128 clip = _mm_mul_ps(
            _mm_add_ps(_mm_mul_ps(anonymous_namespace_CreateQuadData_XMTwo, enlargedQuads[i]), DirectX_g_XMNegativeOne),
            anonymous_namespace_CreateQuadData_g_XMNegateZW);
        unsigned short left = DirectX_PackedVector_XMConvertFloatToHalf(clip.m128_f32[0]);
        unsigned short right = DirectX_PackedVector_XMConvertFloatToHalf(clip.m128_f32[1]);
        unsigned short top = DirectX_PackedVector_XMConvertFloatToHalf(clip.m128_f32[2]);
        unsigned short bottom = DirectX_PackedVector_XMConvertFloatToHalf(clip.m128_f32[3]);
        const ScreenElement &element = pass->pUIShaderFXInfoArray->data[i];
        unsigned color = element.packedColor();
        vertices->set(left, bottom, static_cast<unsigned short>(one), color);
        ++vertices;
        vertices->set(left, top, static_cast<unsigned short>(one), color);
        ++vertices;
        vertices->set(right, top, static_cast<unsigned short>(one), color);
        ++vertices;
        vertices->set(right, bottom, static_cast<unsigned short>(one), color);
        ++vertices;
      }
      BSDynamicTriShape_UnlockDynamicData(apGeom);
      apGeom->uiFrameCount = 0;
    }
  }
  return pass->UsedQuads;
}
}   // namespace ns_ImageSpaceEffectHUDGlass_UpdateGeometry

// @f4 0x1428d7370  bsshader/ImageSpaceEffectHUDGlass.cpp:359
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
    void SetDepthStencilMode(uint32_t mode, uint32_t stencilRef)
    {
        const size_t modeOffset = 0xac;
        const size_t refOffset = 0xb4;
        uint32_t& currentMode = RenderField<uint32_t>(this, modeOffset);
        uint32_t& currentRef = RenderField<uint32_t>(this, refOffset);
        if (currentMode != mode || currentRef != stencilRef) {
            RenderField<uint32_t>(this, 0) |= 4;
            currentMode = mode;
            currentRef = stencilRef;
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

struct BSImagespaceShaderHUDGlassCopy {
    void SetupGeometry(uint32_t technique);
};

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
};

struct ImageResource;

struct ShaderImages {
    ImageResource* dimensionsSource;
    ImageResource* sourceImage;
};

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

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

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern Float4 BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
struct ShaderPassState;
extern ShaderPassState BSGraphics_gRenderTargetManager;
extern float BSShaderManager_St_fPipboyScreenEmitIntensity;
extern float BSShaderManager_St_fMenuScreenAlpha;
extern uint32_t BSShaderManager_St_uiPipboyScreenTarget;
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(ShaderPassState* state, uint32_t a, uint32_t b, uint32_t c, bool d);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(ShaderPassState* state, uint32_t a, uint32_t b, uint32_t c);

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer_PixelShader(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();

void BSImagespaceShaderHUDGlassCopy::SetupGeometry(uint32_t)
{
    ShaderBufferLayout* layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* slot = BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    float* fallback = &BSGraphics_Renderer_GetShaderConstantPointer_tmp_2.x;
    const Float4& tint = RenderField<Float4>(this, 0x240);
    float* color = slot->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0), fallback);
    color[0] = BSShaderManager_St_fPipboyScreenEmitIntensity;
    color[2] = BSShaderManager_St_fPipboyScreenEmitIntensity;
    color[1] = BSShaderManager_St_fPipboyScreenEmitIntensity;
    color[3] = BSShaderManager_St_fMenuScreenAlpha;
    color[0] *= tint.x;
    color[1] *= tint.y;
    color[2] *= tint.z;
    color[3] *= tint.w;
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, BSGraphics::SRTM_CLEAR_STENCIL, 0, false);
    GetTextureStage().SetDepthStencilMode(0x1e, 0);

    BSGraphics_CheckCurrentThread();
    if (slot->buffer)
        BSGraphics_pContext->Unmap(slot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
    GetTextureStage().SetFilterMode(0, 1);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0, BSShaderManager_St_uiPipboyScreenTarget, 0);
}

// @f4 0x1428d75e0  bsshader/ImageSpaceEffectHUDGlass.cpp:381
namespace ns_BSImagespaceShaderHUDGlassCopy_RestoreGeometry {
// Render state block of a renderer thread context (+0x1b70).
struct RenderStateBlock {
    uint32_t dirtyFlags;
    uint8_t unk04[0xa8];
    uint32_t depthBiasMode;
    uint32_t unkB0;
    uint32_t depthBiasLevel;

    void SetDepthBias(uint32_t mode, uint32_t level) {
        if (depthBiasMode != mode || depthBiasLevel != level) {
            depthBiasMode = mode;
            depthBiasLevel = level;
            dirtyFlags |= 4;
        }
    }
};

struct RendererThreadContext;

extern __declspec(thread) RendererThreadContext* BSGraphics_pCurContext;
extern RendererThreadContext* BSGraphics_pDefaultContext;

inline RenderStateBlock* GetRenderStateBlock() {
    RendererThreadContext* context = BSGraphics_pCurContext;
    if (context)
        return reinterpret_cast<RenderStateBlock*>(reinterpret_cast<uint8_t*>(context) + 0x1b70);
    return reinterpret_cast<RenderStateBlock*>(reinterpret_cast<uint8_t*>(BSGraphics_pDefaultContext) + 0x1b70);
}

struct BSGraphicsRenderer {
    void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(int32_t mode, uint32_t function, uint32_t reference, bool enable);
};

extern BSGraphicsRenderer BSGraphics_gRenderTargetManager;

class BSImagespaceShaderHUDGlassCopy {
public:
    void BSImagespaceShader_RestoreGeometry();
    void RestoreGeometry();
};

// src: RTTI
void BSImagespaceShaderHUDGlassCopy::RestoreGeometry() {
    BSImagespaceShader_RestoreGeometry();
    BSGraphics_gRenderTargetManager.BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(0, BSGraphics::SRTM_NO_CLEAR, 0, false);
    GetRenderStateBlock()->SetDepthBias(0, 0);
}
}   // namespace ns_BSImagespaceShaderHUDGlassCopy_RestoreGeometry

// @f4 0x1428d7660  bsshader/ImageSpaceEffectHUDGlass.cpp:388
namespace ns_BSImagespaceShaderHUDGlassCopy_Render {
class ImageSpaceEffectParam;
struct BSTriShape;

struct GeometryProvider
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    void* defaultGeometry;
};
struct RenderState
{
    uint32_t flags;
    uint32_t unk04, unk08, unk0c, unk10;
    uint32_t flags14;
    uint8_t unk18[0xa4];
    uint32_t mode;
    uint8_t unkc0[0x320];
    void* pointer3e0;
};
struct GlobalState { uint8_t unk00[0x1b70]; };
struct RenderPass { uint64_t unk00[12]; };
union TlsSlot { void* address; GlobalState** pointer; };

extern "C" __declspec(thread) GlobalState* BSGraphics_pCurContext;
extern GeometryProvider* ImageSpaceManager_pInstance;
extern uint8_t BSGraphics_gRenderer;
extern GlobalState* BSGraphics_pDefaultContext;

extern "C" void BSGraphics_Renderer_PushDebugMarker(void*, const char*);
extern "C" void BSGraphics_Renderer_PopDebugMarker(void*);
extern "C" void BSRenderPass_ctor_BSShader(void*, void*, void*, void*, uint32_t, uint8_t, void**);
extern "C" bool BSBatchRenderer_RenderPassImmediately(void*, uint32_t, bool);
extern "C" void BSBatchRenderer_EndPass();
extern "C" void BSRenderPass_dtor(void*);

static inline RenderState* getRenderState(GlobalState* state)
{
    return state ? (RenderState*)((char*)state + 0x1b70)
                 : (RenderState*)((char*)BSGraphics_pDefaultContext + 0x1b70);
}

// src: PC_PDB_2019 0x1428d7660
void BSImagespaceShaderHUDGlassCopy_Render(Shader* self, BSTriShape* apGeometry, ImageSpaceEffectParam* formal)
{
    void* geometry = apGeometry;
    if (!geometry)
        geometry = ImageSpaceManager_pInstance->defaultGeometry;

    BSGraphics_Renderer_PushDebugMarker(&BSGraphics_gRenderer, "BSImagespaceShaderHUDGlassCopy");

    RenderPass pass;
    BSRenderPass_ctor_BSShader(&pass, (void*)((char*)self - 0x118), 0, geometry, 0, 0, 0);

    GlobalState* base = BSGraphics_pCurContext;
    RenderState* state = getRenderState(base);
    if (state->mode != 0) { state->flags |= 8; state->mode = 0; }

    BSBatchRenderer_RenderPassImmediately(&pass, 0, false);

    base = BSGraphics_pCurContext;
    state = getRenderState(base);
    if (state->mode != 1) { state->flags |= 8; state->mode = 1; }

    base = BSGraphics_pCurContext;
    state = getRenderState(base);
    if (state->pointer3e0 != 0) { state->flags14 |= 1; state->pointer3e0 = 0; }

    BSBatchRenderer_EndPass();
    BSGraphics_Renderer_PopDebugMarker(&BSGraphics_gRenderer);
    BSRenderPass_dtor(&pass);
}
}   // namespace ns_BSImagespaceShaderHUDGlassCopy_Render

// @f4 0x1428d77c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ImageSpaceEffectHUDGlass_lambda_25963de8_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ImageSpaceEffectHUDGlass_lambda_25963de8_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ImageSpaceEffectHUDGlass_lambda_25963de8_operator_call

// @f4 0x1428d7850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ImageSpaceEffectHUDGlass_lambda_feff27c9_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ImageSpaceEffectHUDGlass_lambda_feff27c9_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ImageSpaceEffectHUDGlass_lambda_feff27c9_operator_call

// @f4 0x1428d7870  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool ImageSpaceEffectHUDGlass_lambda_feff27c9_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x1428d7900
namespace ns_ImageSpaceEffectHUDGlass_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectHUDGlass_dtor(void*, int);

void* ImageSpaceEffectHUDGlass_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectHUDGlass_dtor(apArg1, apArg2);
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
}   // namespace ns_ImageSpaceEffectHUDGlass_scalar_deleting_dtor

// @f4 0x1428d7960  bsshader/ImageSpaceEffectHUDGlass.cpp:62
namespace ns_CreateQuadData {
struct XMHALF4  // src: reasoned
{
    uint16_t x;
    uint16_t y;
    uint16_t z;
    uint16_t w;
};

extern const __m128 anonymous_namespace_CreateQuadData_XMTwo;  // XMTwo {2.0f, 2.0f, 2.0f, 2.0f}
extern const __m128 DirectX_g_XMNegativeOne;  // g_XMNegativeOne {-1.0f, -1.0f, -1.0f, -1.0f}
extern const __m128 anonymous_namespace_CreateQuadData_g_XMNegateZW;  // {0.5f, 0.5f, 0.5f, 0.5f}

short DirectX_PackedVector_XMConvertFloatToHalf(float value);  // DirectX::PackedVector::XMConvertFloatToHalf

void CreateQuadData(XMHALF4* aDest, const __m128* v1)  // src: PDB 1.10.155
{
    __m128 transformed = _mm_mul_ps(
        _mm_add_ps(_mm_mul_ps(*v1, anonymous_namespace_CreateQuadData_XMTwo), DirectX_g_XMNegativeOne),
        anonymous_namespace_CreateQuadData_g_XMNegateZW);

    aDest->x = DirectX_PackedVector_XMConvertFloatToHalf(transformed.m128_f32[0]);
    aDest->y = DirectX_PackedVector_XMConvertFloatToHalf(transformed.m128_f32[1]);
    aDest->z = DirectX_PackedVector_XMConvertFloatToHalf(transformed.m128_f32[2]);
    aDest->w = DirectX_PackedVector_XMConvertFloatToHalf(transformed.m128_f32[3]);
}
}   // namespace ns_CreateQuadData

// @f4 0x142b50050  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectHUDGlass {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectHUDGlass();

void init_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectHUDGlass()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectHUDGlass);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectHUDGlass

// @f4 0x142b50060  bsshader/ImageSpaceEffectHUDGlass.cpp:25
namespace ns_init_Blur1Tex {
void atexit_atonexit(void (*)());
void atexit_Blur1Tex();

void init_Blur1Tex()
{
    atexit_atonexit(atexit_Blur1Tex);
}
}   // namespace ns_init_Blur1Tex

// @f4 0x142b50070  bsshader/ImageSpaceEffectHUDGlass.cpp:26
void atexit_atonexit(void (*)());
void atexit_Blur2Tex();

void init_Blur2Tex()
{
    atexit_atonexit(atexit_Blur2Tex);
}

// @f4 0x142b50080  bsshader/ImageSpaceEffectHUDGlass.cpp:76
namespace ns_init_bDoHUDQuads {
struct IniSetting;

struct SettingCollection
{
    virtual void Destroy();
    virtual void Add(IniSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern IniSetting bDoHUDQuads;

void SettingT_INISettingCollection_InitCollection();
void atexit_bDoHUDQuads();
int atexit_atonexit(void (*cleanup)());

int init_bDoHUDQuads()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDoHUDQuads);
    *context = previous;

    return atexit_atonexit(atexit_bDoHUDQuads);
}
}   // namespace ns_init_bDoHUDQuads

// @f4 0x142b500e0  bsshader/ImageSpaceEffectHUDGlass.cpp:77
namespace ns_init_bDoHUDQuadsMerge {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDoHUDQuadsMerge;   // INISetting "bDoHUDQuadsMerge:Display"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDoHUDQuadsMerge();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDoHUDQuadsMerge:Display": registers it with the INISettingCollection.
// src: STRING "bDoHUDQuadsMerge:Display" (the key of the setting at bDoHUDQuadsMerge)
void InitINISetting_bDoHUDQuadsMerge_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDoHUDQuadsMerge);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bDoHUDQuadsMerge);
}
}   // namespace ns_init_bDoHUDQuadsMerge

// @f4 0x142c0ba80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectHUDGlass {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectHUDGlass()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectHUDGlass

// @f4 0x142c0ba90
namespace ns_atexit_Blur1Tex {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Blur1Tex;
void ImageSpaceTexture_dtor(void *object);

void atexit_Blur1Tex() { ImageSpaceTexture_dtor(&Blur1Tex); }
}   // namespace ns_atexit_Blur1Tex

// @f4 0x142c0baa0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Blur2Tex;
void ImageSpaceTexture_dtor(void *object);

void atexit_Blur2Tex() { ImageSpaceTexture_dtor(&Blur2Tex); }

// @f4 0x142c0bab0
namespace ns_atexit_bDoHUDQuads {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bDoHUDQuads;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDoHUDQuads:Display" (the key of the setting at bDoHUDQuads)
void DestroyINISetting_bDoHUDQuads_Display()
{
	bDoHUDQuads = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDoHUDQuads));
	Setting_dtor(&bDoHUDQuads);
}
}   // namespace ns_atexit_bDoHUDQuads

// @f4 0x142c0baf0
namespace ns_atexit_bDoHUDQuadsMerge {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bDoHUDQuadsMerge;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDoHUDQuadsMerge:Display" (the key of the setting at bDoHUDQuadsMerge)
void DestroyINISetting_bDoHUDQuadsMerge_Display()
{
	bDoHUDQuadsMerge = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDoHUDQuadsMerge));
	Setting_dtor(&bDoHUDQuadsMerge);
}
}   // namespace ns_atexit_bDoHUDQuadsMerge

// @f4 0x142c0bb30
namespace ns_atexit_fHUDQuadsOffset {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fHUDQuadsOffset;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fHUDQuadsOffset:Display" (the key of the setting at fHUDQuadsOffset)
void DestroyINISetting_fHUDQuadsOffset_Display()
{
	fHUDQuadsOffset = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fHUDQuadsOffset));
	Setting_dtor(&fHUDQuadsOffset);
}
}   // namespace ns_atexit_fHUDQuadsOffset
