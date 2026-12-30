// Functions of bsshader/ImageSpaceEffectSunbeams in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <utility>
#include "shared/HandleOwner.h"
#include "shared/ImageSpaceEffectParam.h"
#include "shared/NiTPrimitiveArray.h"
#include "shared/NiColor.h"
#include "types/ImageSpaceEffectSunbeams.h"
#include "enums/BSGraphics.h"

// @f4 0x142870e60  bsshader/ImageSpaceEffectSunbeams.cpp:19
namespace ns_ImageSpaceEffectSunbeams_ctor {
struct ImageSpaceEffectSunbeams
{
	void** pVtable;
	unsigned char bIsActive;
};
extern void* ImageSpaceEffectSunbeams_vftable[];
void ImageSpaceEffect_ctor(ImageSpaceEffectSunbeams* apThis);

ImageSpaceEffectSunbeams* ImageSpaceEffectSunbeams_ctor(ImageSpaceEffectSunbeams* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = ImageSpaceEffectSunbeams_vftable;
	apThis->bIsActive = 0;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectSunbeams_ctor

// @f4 0x142870e90  bsshader/ImageSpaceEffectSunbeams.cpp:25
namespace ns_ImageSpaceEffectSunbeams_dtor {
struct ImageSpaceEffectSunbeams;
struct Type1_30;
class ImageSpaceEffectParam;

struct ImageSpaceEffectSunbeams
{
	void** pVtable;
	char pad08[0x28];
	Type1_30* pEffectParamList_m_pBase;
	char pad38[0x2];
	unsigned short pEffectParamList_m_usSize;
	unsigned short pEffectParamList_m_usESize;
};

struct Type1_30
{
	char pad00[0x8];
	ImageSpaceEffectParam* p8;
};

class ImageSpaceEffectParam
{

public:
	virtual void V0(unsigned int);
};

extern void* ImageSpaceEffectSunbeams_vftable[];
void ImageSpaceEffect_dtor(ImageSpaceEffectSunbeams*);

void ImageSpaceEffectSunbeams_dtor(ImageSpaceEffectSunbeams* apThis)
{
	apThis->pVtable = ImageSpaceEffectSunbeams_vftable;
	ImageSpaceEffectParam* v0 = apThis->pEffectParamList_m_pBase->p8;
	if (v0)
	{
	v0->V0(1);
	if (1 >= apThis->pEffectParamList_m_usSize)
	{
	apThis->pEffectParamList_m_usSize = 2;
	}
	else
	{
	if (apThis->pEffectParamList_m_pBase->p8)
	{
	apThis->pEffectParamList_m_usESize = apThis->pEffectParamList_m_usESize + 0xffff;
	}
	}
	apThis->pEffectParamList_m_pBase->p8 = 0;
	}
	ImageSpaceEffect_dtor(apThis);
}
}   // namespace ns_ImageSpaceEffectSunbeams_dtor

// @f4 0x142871280  bsshader/ImageSpaceEffectSunbeams.cpp:70
namespace ns_ImageSpaceEffectSunbeams_UpdateParams {
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    void SetPixelConstant(int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
};

class ImageSpaceTexture {
public:
    void SetClampMode(int aeMode);
    int GetStencilBuffer() const;
};


class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
};

class ImageSpaceEffectSunbeams : public ImageSpaceEffect {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam*);
};

extern void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture* self, int aiMode);
extern void ImageSpaceShaderParam_SetPixelConstant_2(ImageSpaceShaderParam* self, int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
extern int ImageSpaceTexture_GetRenderTarget(const ImageSpaceTexture* self);

struct CameraState {
    char unk000[0x170];
    float fNear;
    float fFar;
};
struct Target {
    unsigned width, height;
    char properties[24];
};

extern CameraState* BSShaderManager_spCamera;
extern const Target BSGraphics_gRenderTargetManager[];
extern const float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern float ImageSpaceEffectSunbeams_fIntensity;
extern NiPoint2 ImageSpaceEffectSunbeams_SunPos;
extern NiColor ImageSpaceEffectSunbeams_GlareColor;

// src: PC_PDB_2019 0x142871280
bool ImageSpaceEffectSunbeams::UpdateParams(ImageSpaceEffectParam*)
{
    ImageSpaceTexture_SetFilterMode(pTextures.m_pBase[1], BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    float fNear = BSShaderManager_spCamera->fNear;
    float fFar = BSShaderManager_spCamera->fFar;
    ImageSpaceShaderParam* pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.m_pBase[1]);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 1, -100000000.0f, fNear, fFar - fNear, fFar * fNear);
    int target = ImageSpaceTexture_GetRenderTarget(pTextures.m_pBase[0]);
    float fWidth = static_cast<float>(static_cast<unsigned>(BSGraphics_gRenderTargetManager[target].width * BSGraphics_gRenderTargetManager_fDynamicWidthRatio));
    float fHeight = static_cast<float>(static_cast<unsigned>(BSGraphics_gRenderTargetManager[target].height * BSGraphics_gRenderTargetManager_fDynamicHeightRatio));
    NiPoint2 kInvSize = { 1.0f / fWidth, 1.0f / fHeight };
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 0, kInvSize.x, kInvSize.y, fWidth, fHeight);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 2, ImageSpaceEffectSunbeams_SunPos.x, ImageSpaceEffectSunbeams_SunPos.y, ImageSpaceEffectSunbeams_fIntensity, 0.0f);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 3, ImageSpaceEffectSunbeams_GlareColor.r, ImageSpaceEffectSunbeams_GlareColor.g, ImageSpaceEffectSunbeams_GlareColor.b, 0.0f);
    ImageSpaceTexture_SetFilterMode(pTextures.m_pBase[3], BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    return true;
}
}   // namespace ns_ImageSpaceEffectSunbeams_UpdateParams

// @f4 0x142871410  bsshader/ImageSpaceEffectSunbeams.cpp:106

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectSunbeams::ReturnTextures()
{
}

// @f4 0x142871420  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ImageSpaceEffectSunbeams_lambda_006046ef_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x142871430  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ImageSpaceEffectSunbeams_lambda_006046ef_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ImageSpaceEffectSunbeams_lambda_006046ef_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ImageSpaceEffectSunbeams_lambda_006046ef_operator_call

// @f4 0x1428714c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ImageSpaceEffectSunbeams_lambda_a3af64d0_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ImageSpaceEffectSunbeams_lambda_a3af64d0_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ImageSpaceEffectSunbeams_lambda_a3af64d0_operator_call

// @f4 0x1428714e0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool ImageSpaceEffectSunbeams_lambda_a3af64d0_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x142871510
namespace ns_ImageSpaceEffectSunbeams_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectSunbeams_dtor(void*, int);

void* ImageSpaceEffectSunbeams_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectSunbeams_dtor(apArg1, apArg2);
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
}   // namespace ns_ImageSpaceEffectSunbeams_scalar_deleting_dtor

// @f4 0x142871570  bsshader/ImageSpaceEffectSunbeams.h:42
namespace ns_ImageSpaceEffectSunbeams_IsActive {
extern bool ImageSpaceEffectSunbeams_bEnabled;
struct ImageSpaceEffectSunbeams {
    char pad00[8];
    bool bIsActive;  // 08
};

// True when both the object's flag and the global flag at 0x146732914 are set.
bool ImageSpaceEffectSunbeams_IsActive(const ImageSpaceEffectSunbeams* object)
{
    return object->bIsActive && ImageSpaceEffectSunbeams_bEnabled;
}
}   // namespace ns_ImageSpaceEffectSunbeams_IsActive
