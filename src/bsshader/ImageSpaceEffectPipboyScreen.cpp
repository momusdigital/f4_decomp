// Functions of bsshader/ImageSpaceEffectPipboyScreen in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include "types/ImageSpaceEffectPipboyScreen.h"
#include "types/ImageSpaceShaderParam.h"
#include "types/ImageSpaceEffectParam.h"
#include "enums/BSGraphics.h"

// @f4 0x142895e70  bsshader/ImageSpaceEffectPipboyScreen.cpp:37
namespace ns_ImageSpaceEffectPipboyScreen_ctor {
struct ImageSpaceEffectPipboyScreen
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 spScanlineTexture;
	unsigned __int64 spVScanTexture;
};
extern void* ImageSpaceEffectPipboyScreen_vftable[];
void ImageSpaceEffect_ctor(ImageSpaceEffectPipboyScreen* apThis);

ImageSpaceEffectPipboyScreen* ImageSpaceEffectPipboyScreen_ctor(ImageSpaceEffectPipboyScreen* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = ImageSpaceEffectPipboyScreen_vftable;
	apThis->spScanlineTexture = 0;
	apThis->spVScanTexture = 0;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectPipboyScreen_ctor

// @f4 0x142895eb0  bsshader/ImageSpaceEffectPipboyScreen.cpp:43
namespace ns_ImageSpaceEffectPipboyScreen_dtor {
struct ImageSpaceEffectPipboyScreen;
struct Object2;
struct ImageSpaceEffectParam;
struct Object4;
struct NiTexture;
struct NiRefObject;

struct ImageSpaceEffectPipboyScreen
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    Object2* pEffectParamList_m_pBase; // +0x30
    uint8_t pad38[0x2];
    unsigned short pEffectParamList_m_usSize; // +0x3a
    unsigned short pEffectParamList_m_usESize; // +0x3c
    uint8_t pad3e[0xa];
    Object4* pTextures_m_pBase; // +0x48
    uint8_t pad50[0x60];
    NiRefObject* spScanlineTexture; // +0xb0
    NiTexture* spVScanTexture; // +0xb8
};

struct Object2
{
    ImageSpaceEffectParam* m0; // +0x0
};

struct ImageSpaceEffectParam
{
    virtual void* vf0(int);
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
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


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ImageSpaceEffectPipboyScreen_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* ImageSpaceTexture_dtor(void*);
void ImageSpaceEffect_dtor(void*);

void ImageSpaceEffectPipboyScreen_dtor(ImageSpaceEffectPipboyScreen* apArg1)
{
    apArg1->m0 = ImageSpaceEffectPipboyScreen_vftable;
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
    void* value7 = apArg1->pTextures_m_pBase->m10;
    if (apArg1->pTextures_m_pBase->m10 != 0)
    {
        void* value3 = apArg1->pTextures_m_pBase->m10;
        ImageSpaceTexture_dtor(apArg1->pTextures_m_pBase->m10);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value3, 0);
        value7 = value3;
    }
    void* value12 = apArg1->pTextures_m_pBase->m18;
    if (apArg1->pTextures_m_pBase->m18 != 0)
    {
        void* value8 = apArg1->pTextures_m_pBase->m18;
        ImageSpaceTexture_dtor(apArg1->pTextures_m_pBase->m18);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value8, 0);
        value12 = value8;
    }
    if (apArg1->spVScanTexture != 0)
    {
        NiTexture* value13 = apArg1->spVScanTexture;
        long count0 = _InterlockedDecrement((long*)&apArg1->spVScanTexture->m_uiRefCount);
        if (count0 == 0)
        {
            value13->DeleteThis();
        }
    }
    if (apArg1->spScanlineTexture != 0)
    {
        NiRefObject* value15 = apArg1->spScanlineTexture;
        if (_InterlockedDecrement((long*)&apArg1->spScanlineTexture->m_uiRefCount) == 0)
        {
            value15->DeleteThis();
        }
    }
    ImageSpaceEffect_dtor(apArg1);
}
}   // namespace ns_ImageSpaceEffectPipboyScreen_dtor

// @f4 0x142896320  bsshader/ImageSpaceEffectPipboyScreen.cpp:88
namespace ns_ImageSpaceEffectPipboyScreen_UpdateParams {
// src: PC_PDB_2019 (class name)
class ImageSpaceTexture;

// ImageSpaceTexture members (bound in the shared symbol map)
void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture* texture, int aiMode);
int ImageSpaceTexture_GetRenderTarget(ImageSpaceTexture* texture);


// src: PC_PDB_2019 (class name)

// A render target's description in the render-target manager (32 bytes).  Reasoned layout.
struct RenderTargetProperties {
    unsigned int uiWidth;
    unsigned int uiHeight;
    uint8_t unk08[0x20 - 0x08];
};

extern RenderTargetProperties BSGraphics_gRenderTargetManager[];      // BSGraphics::RenderTargetManager render targets
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;                         // dynamic resolution width scale
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;                         // dynamic resolution height scale
extern float ImageSpaceEffectPipboyScreen_fBurstAmount;
extern float ImageSpaceEffectPipboyScreen_fVHoldAmount;
extern float ImageSpaceEffectPipboyScreen_fFlickerAmount;
extern bool ImageSpaceEffectPipboyScreen_bPowerArmorPipboy;
extern float ImageSpaceEffectPipboyScreen_fVScanState;
extern float ImageSpaceEffectPipboyScreen_fBrightness;
extern float ImageSpaceEffectPipboyScreen_fScanlineFrequency;
extern float fPipboyEffectColorR_uValue_str;
extern float fPipboyEffectColorG_uValue_str;
extern float fPipboyEffectColorB_uValue_str;
extern float fPAEffectColorR_uValue_str;
extern float fPAEffectColorG_uValue_str;
extern float fPAEffectColorB_uValue_str;

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectPipboyScreen {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);

    uint8_t unk08[0x30 - 0x08];
    ImageSpaceShaderParam** pShaderParams;   // BSTArray data
    uint8_t unk38[0x48 - 0x38];
    ImageSpaceTexture** pTextures;           // BSTArray data
};

// src: PC_PDB_2019 0x142896320
bool ImageSpaceEffectPipboyScreen::UpdateParams(ImageSpaceEffectParam* apParam)
{
    ImageSpaceTexture_SetFilterMode(pTextures[1], BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    ImageSpaceShaderParam* param = pShaderParams[0];
    param->SetPixelConstant(1, ImageSpaceEffectPipboyScreen_fBurstAmount, ImageSpaceEffectPipboyScreen_fVScanState, ImageSpaceEffectPipboyScreen_fVHoldAmount, ImageSpaceEffectPipboyScreen_fBrightness);
    param->SetPixelConstant(2, ImageSpaceEffectPipboyScreen_fFlickerAmount, ImageSpaceEffectPipboyScreen_fScanlineFrequency, 0.0f, 0.0f);
    const int iTarget = ImageSpaceTexture_GetRenderTarget(pTextures[0]);
    param->SetPixelConstant(0,
                            1.0f / static_cast<float>(static_cast<unsigned int>(static_cast<float>(BSGraphics_gRenderTargetManager[iTarget].uiWidth) * BSGraphics_gRenderTargetManager_fDynamicWidthRatio)),
                            1.0f / static_cast<float>(static_cast<unsigned int>(static_cast<float>(BSGraphics_gRenderTargetManager[iTarget].uiHeight) * BSGraphics_gRenderTargetManager_fDynamicHeightRatio)),
                            0.0f, 0.0f);
    if (ImageSpaceEffectPipboyScreen_bPowerArmorPipboy) {
        param->SetPixelConstant(3, fPAEffectColorR_uValue_str, fPAEffectColorG_uValue_str, fPAEffectColorB_uValue_str, 0.0f);
    } else {
        param->SetPixelConstant(3, fPipboyEffectColorR_uValue_str, fPipboyEffectColorG_uValue_str, fPipboyEffectColorB_uValue_str, 0.0f);
    }
    return true;
}
}   // namespace ns_ImageSpaceEffectPipboyScreen_UpdateParams

// @f4 0x1428964b0  bsshader/ImageSpaceEffectPipboyScreen.cpp:117

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectPipboyScreen::ReturnTextures()
{
}

// @f4 0x1428964c0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ImageSpaceEffectPipboyScreen_lambda_ed3ccf7f_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1428964d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ImageSpaceEffectPipboyScreen_lambda_ed3ccf7f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool ImageSpaceEffectPipboyScreen_lambda_ed3ccf7f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ImageSpaceEffectPipboyScreen_lambda_ed3ccf7f_operator_call

// @f4 0x142896560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ImageSpaceEffectPipboyScreen_lambda_bf49088c_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ImageSpaceEffectPipboyScreen_lambda_bf49088c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ImageSpaceEffectPipboyScreen_lambda_bf49088c_operator_call

// @f4 0x142896580  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool ImageSpaceEffectPipboyScreen_lambda_bf49088c_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x1428965b0
namespace ns_ImageSpaceEffectPipboyScreen_scalar_deleting_dtor {
struct ImageSpaceEffectPipboyScreen;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void ImageSpaceEffectPipboyScreen_dtor(ImageSpaceEffectPipboyScreen* effect);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

ImageSpaceEffectPipboyScreen* ImageSpaceEffectPipboyScreen_scalar_deleting_dtor(ImageSpaceEffectPipboyScreen* effect, uint32_t deletionFlags)
{
    ImageSpaceEffectPipboyScreen_dtor(effect);
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, effect, false);
    }
    return effect;
}
}   // namespace ns_ImageSpaceEffectPipboyScreen_scalar_deleting_dtor

// @f4 0x142896610
namespace ns_ImageSpaceTexture_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceTexture_dtor(void*, int);

void* ImageSpaceTexture_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceTexture_dtor(apArg1, apArg2);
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
}   // namespace ns_ImageSpaceTexture_scalar_deleting_dtor

// @f4 0x142c0b3a0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fPAEffectColorR;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPAEffectColorR:Pipboy" (the key of the setting at fPAEffectColorR)
void DestroyINISetting_fPAEffectColorR_Pipboy()
{
	fPAEffectColorR = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fPAEffectColorR));
	Setting_dtor(&fPAEffectColorR);
}
