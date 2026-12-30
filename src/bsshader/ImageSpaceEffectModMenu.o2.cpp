// Functions of bsshader/ImageSpaceEffectModMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "shared/HandleOwner.h"
#include "shared/Texture.h"
#include "shared/Shader.h"
#include "types/ImageSpaceEffectModMenu.h"
#include "types/MemoryManager.h"
#include "enums/BSGraphics.h"

// @f4 0x142890090  bsshader/ImageSpaceEffectModMenu.cpp:43
namespace ns_ImageSpaceEffectModMenu_ctor {
struct ImageSpaceEffectModMenu
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 spEffectsTexture;
	unsigned __int64 spVScanTexture;
};
extern void* ImageSpaceEffectModMenu_vftable[];
void ImageSpaceEffect_ctor(ImageSpaceEffectModMenu* apThis);

ImageSpaceEffectModMenu* ImageSpaceEffectModMenu_ctor(ImageSpaceEffectModMenu* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = ImageSpaceEffectModMenu_vftable;
	apThis->spEffectsTexture = 0;
	apThis->spVScanTexture = 0;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectModMenu_ctor

// @f4 0x1428900d0  bsshader/ImageSpaceEffectModMenu.cpp:49
namespace ns_ImageSpaceEffectModMenu_dtor {
struct ImageSpaceEffectModMenu;
struct Object2;
struct ImageSpaceEffectParam;
struct Object4;
struct NiTexture;
struct NiRefObject;

struct ImageSpaceEffectModMenu
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    Object2* pEffectParamList_m_pBase; // +0x30
    uint8_t pad38[0x2];
    unsigned short pEffectParamList_m_usSize; // +0x3a
    unsigned short pEffectParamList_m_usESize; // +0x3c
    uint8_t pad3e[0x72];
    NiRefObject* spEffectsTexture; // +0xb0
    NiTexture* spVScanTexture; // +0xb8
};

struct Object2
{
    ImageSpaceEffectParam* m0; // +0x0
    Object4* m8; // +0x8
};

struct ImageSpaceEffectParam
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
};

struct NiTexture
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char ImageSpaceEffectModMenu_vftable[];
void ImageSpaceEffect_dtor(void*);

void ImageSpaceEffectModMenu_dtor(ImageSpaceEffectModMenu* apArg1)
{
    apArg1->m0 = ImageSpaceEffectModMenu_vftable;
    if (apArg1->pEffectParamList_m_pBase->m0 != 0)
    {
        apArg1->pEffectParamList_m_pBase->m0->vf0(1);
        if (0 >= apArg1->pEffectParamList_m_usSize)
        {
            apArg1->pEffectParamList_m_usSize = 1;
        }
        else
        {
            if (apArg1->pEffectParamList_m_pBase->m0 != 0)
            {
                apArg1->pEffectParamList_m_usESize += 0xffff;
            }
        }
        apArg1->pEffectParamList_m_pBase->m0 = 0;
    }
    if (apArg1->pEffectParamList_m_pBase->m0 != 0)
    {
        if (apArg1->pEffectParamList_m_pBase->m8 != 0)
        {
            apArg1->pEffectParamList_m_pBase->m8->vf0(1);
        }
        if (1 >= apArg1->pEffectParamList_m_usSize)
        {
            apArg1->pEffectParamList_m_usSize = 2;
        }
        else
        {
            if (apArg1->pEffectParamList_m_pBase->m8 != 0)
            {
                apArg1->pEffectParamList_m_usESize += 0xffff;
            }
        }
        apArg1->pEffectParamList_m_pBase->m8 = 0;
    }
    if (apArg1->spVScanTexture != 0)
    {
        NiTexture* value7 = apArg1->spVScanTexture;
        long count0 = _InterlockedDecrement((long*)&apArg1->spVScanTexture->m_uiRefCount);
        if (count0 == 0)
        {
            value7->DeleteThis();
        }
    }
    if (apArg1->spEffectsTexture != 0)
    {
        NiRefObject* value9 = apArg1->spEffectsTexture;
        if (_InterlockedDecrement((long*)&apArg1->spEffectsTexture->m_uiRefCount) == 0)
        {
            value9->DeleteThis();
        }
    }
    ImageSpaceEffect_dtor(apArg1);
}
}   // namespace ns_ImageSpaceEffectModMenu_dtor

// @f4 0x1428901d0  bsshader/ImageSpaceEffectModMenu.cpp:64
namespace ns_ImageSpaceEffectModMenu_Setup {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int* state);
void* MemoryManager_Allocate(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass;
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageSpaceEffect { const void* dispatch; };
struct ImageShader : ShaderBase, ImageSpaceEffect {
    bool enabled;
    char textureState[0xcf];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageSpaceManager {
    char managerState[0x18];
    ImageSpaceEffect** effects;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct ImageSpaceTexture;
struct RenderTargets {
    const void* dispatch;
    ImageSpaceTexture** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageSpaceEffectModMenu {
    char effectState[0x30];
    PassArray passes;
    RenderTargets targets;
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);

void ImageSpaceEffect_SetEffectCount(ImageSpaceEffectModMenu*, unsigned passCount);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(RenderTargets*, unsigned count);
void ImageSpaceEffect_SetEffect(ImageSpaceEffectModMenu*, unsigned index, ImageSpaceEffect& shader, ShaderPass* pass, unsigned flags);


static inline ShaderPass* NewShaderPass() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}


class NiTexture;
struct ImageSpaceTexture {
    bool active;
    NiTexture* texture;
    int colorTarget, depthTarget, cubeTarget;
    unsigned filter, addressMode;
    bool external;
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer,size,0,false);
    }
    ImageSpaceTexture() : active(false), texture(0), colorTarget(-1), depthTarget(-1), cubeTarget(-1),
                     filter(0), addressMode(0), external(false) {}
};
void ImageSpaceEffect_SetTexture(ImageSpaceEffectModMenu*,unsigned,ImageSpaceTexture*,unsigned);
void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture*,int);
void ImageSpaceTexture_SetTextureDepthBuffer(ImageSpaceTexture*,int);
void ImageSpaceTexture_SetClampMode(ImageSpaceTexture*,unsigned);
void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture*,unsigned);
void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffectModMenu*,unsigned,unsigned,unsigned);
void ImageSpaceEffect_SetEffectInputs_4(ImageSpaceEffectModMenu*,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned);
void ImageSpaceEffect_SetEffectInputs_5(ImageSpaceEffectModMenu*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void ImageSpaceEffect_SetEffectInputs_3(ImageSpaceEffectModMenu*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void ImageSpaceEffect_SetEffectInputs_2(ImageSpaceEffectModMenu*, unsigned, unsigned, unsigned, unsigned, unsigned);
void ImageSpaceEffectModMenu_Setup(ImageSpaceEffectModMenu* effect, ImageSpaceManager* apManager) {
    ImageSpaceEffect_SetEffectCount(effect, 2);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&effect->targets, 6);
    {
        ImageSpaceEffect_SetTexture(effect, 2, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[2];
        ImageSpaceTexture_SetTextureRenderTarget(target, 15);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 3, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[3];
        ImageSpaceTexture_SetTextureRenderTarget(target, 27);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 4, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[4];
        ImageSpaceTexture_SetTextureRenderTarget(target, 37);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 5, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[5];
        ImageSpaceTexture_SetTextureRenderTarget(target, 52);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->effects[163]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(0, pass);
        ImageSpaceEffect_SetEffectInputs_4(effect, 0, 1, 2, 3, 4, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect, 0, *shader, pass, 5);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->effects[164]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(1, pass);
        ImageSpaceEffect_SetEffectInputs_5(effect, 1, 1, 2, 3, 4, 5, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect, 1, *shader, pass, 0);
    }
}
}   // namespace ns_ImageSpaceEffectModMenu_Setup

// @f4 0x1428906b0  bsshader/ImageSpaceEffectModMenu.cpp:108
namespace ns_ImageSpaceEffectModMenu_UpdateParams {
struct Color {
  float r, g, b;
  Color(float r, float g, float b) : r(r), g(g), b(b) {}
};
struct Target {
  unsigned width, height;
  char properties[24];
};
struct ImageSpaceEffectModMenu {
  char setup[48];
  Shader **shaders;
  char parameters[16];
  Texture **textures;
};

extern int BSImagespaceShader_kAlphaBlendWriteMode;
extern const Target BSGraphics_gRenderTargetManager[];
extern const float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern bool ImageSpaceEffectModMenu_UsePowerArmorColor, ImageSpaceEffectModMenu_bHighlightAll, ImageSpaceEffectModMenu_LoadingMenu, ImageSpaceEffectModMenu_bPulse,
    ImageSpaceEffectModMenu_bScanlines;
extern float ImageSpaceEffectModMenu_fTime;
extern void ImageSpaceTexture_SetFilterMode(Texture *, unsigned);
extern int ImageSpaceTexture_GetRenderTarget(Texture *);
extern void ImageSpaceShaderParam_SetPixelConstant_2(Shader *, unsigned, float, float, float, float);

extern float fModMenuEffectPAColorR_uValue_str, fModMenuEffectPAColorG_uValue_str, fModMenuEffectPAColorB_uValue_str;
extern float fModMenuEffectColorR_uValue_str, fModMenuEffectColorG_uValue_str, fModMenuEffectColorB_uValue_str;
extern float fModMenuEffectHighlightPAColorR_uValue_str, fModMenuEffectHighlightPAColorG_uValue_str, fModMenuEffectHighlightPAColorB_uValue_str;
extern float fModMenuEffectHighlightColorR_uValue_str, fModMenuEffectHighlightColorG_uValue_str, fModMenuEffectHighlightColorB_uValue_str;

bool ImageSpaceEffectModMenu_UpdateParams(ImageSpaceEffectModMenu *effect) {
  BSImagespaceShader_kAlphaBlendWriteMode = 2;
  ImageSpaceTexture_SetFilterMode(effect->textures[1], 1);
  Shader *first = effect->shaders[0];
  int target = ImageSpaceTexture_GetRenderTarget(effect->textures[0]);
  bool alternate = ImageSpaceEffectModMenu_UsePowerArmorColor;
  float dx =
      1.0f / static_cast<unsigned>(BSGraphics_gRenderTargetManager[target].width * BSGraphics_gRenderTargetManager_fDynamicWidthRatio);
  float dy = 1.0f / static_cast<unsigned>(BSGraphics_gRenderTargetManager[target].height *
                                          BSGraphics_gRenderTargetManager_fDynamicHeightRatio);
  const Color &foreground =
      alternate ? Color(powf(fModMenuEffectPAColorR_uValue_str, 2.2f), powf(fModMenuEffectPAColorG_uValue_str, 2.2f),
                        powf(fModMenuEffectPAColorB_uValue_str, 2.2f))
                : Color(powf(fModMenuEffectColorR_uValue_str, 2.2f), powf(fModMenuEffectColorG_uValue_str, 2.2f),
                        powf(fModMenuEffectColorB_uValue_str, 2.2f));
  const Color &background =
      alternate ? Color(powf(fModMenuEffectHighlightPAColorR_uValue_str, 2.2f), powf(fModMenuEffectHighlightPAColorG_uValue_str, 2.2f),
                        powf(fModMenuEffectHighlightPAColorB_uValue_str, 2.2f))
                : Color(powf(fModMenuEffectHighlightColorR_uValue_str, 2.2f), powf(fModMenuEffectHighlightColorG_uValue_str, 2.2f),
                        powf(fModMenuEffectHighlightColorB_uValue_str, 2.2f));
  ImageSpaceShaderParam_SetPixelConstant_2(first, 0, foreground.r, foreground.g, foreground.b, 1.0f);
  ImageSpaceShaderParam_SetPixelConstant_2(first, 1, background.r, background.g, background.b, 1.0f);
  ImageSpaceShaderParam_SetPixelConstant_2(first, 2, ImageSpaceEffectModMenu_fTime, ImageSpaceEffectModMenu_bHighlightAll ? 1.0f : 0.0f,
                ImageSpaceEffectModMenu_bPulse ? 0.0f : 1.0f, 0.0f);
  ImageSpaceShaderParam_SetPixelConstant_2(first, 3, dx, dy, 0.0f, 0.0f);
  Shader *second = effect->shaders[1];
  ImageSpaceShaderParam_SetPixelConstant_2(second, 0, foreground.r, foreground.g, foreground.b, 1.0f);
  ImageSpaceShaderParam_SetPixelConstant_2(second, 1, background.r, background.g, background.b, 1.0f);
  ImageSpaceShaderParam_SetPixelConstant_2(second, 2, ImageSpaceEffectModMenu_fTime, ImageSpaceEffectModMenu_bHighlightAll ? 1.0f : 0.0f,
                ImageSpaceEffectModMenu_bScanlines ? 0.0f : 1.0f, ImageSpaceEffectModMenu_LoadingMenu ? 1.0f : 0.0f);
  ImageSpaceShaderParam_SetPixelConstant_2(second, 3, dx, dy, 0.0f, 0.0f);
  return true;
}
}   // namespace ns_ImageSpaceEffectModMenu_UpdateParams

// @f4 0x142890a80  bsshader/ImageSpaceEffectModMenu.cpp:149

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectModMenu::ReturnTextures()
{
}

// @f4 0x142890a90  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ImageSpaceEffectModMenu_lambda_4b4ee6bf_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x142890aa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ImageSpaceEffectModMenu_lambda_4b4ee6bf_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ImageSpaceEffectModMenu_lambda_4b4ee6bf_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ImageSpaceEffectModMenu_lambda_4b4ee6bf_operator_call

// @f4 0x142890b30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ImageSpaceEffectModMenu_lambda_2f188e25_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ImageSpaceEffectModMenu_lambda_2f188e25_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ImageSpaceEffectModMenu_lambda_2f188e25_operator_call

// @f4 0x142890b50  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool ImageSpaceEffectModMenu_lambda_2f188e25_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x142890b80
namespace ns_ImageSpaceEffectModMenu_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectModMenu_dtor(void*, int);

void* ImageSpaceEffectModMenu_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectModMenu_dtor(apArg1, apArg2);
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
}   // namespace ns_ImageSpaceEffectModMenu_scalar_deleting_dtor
