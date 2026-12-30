// Functions of bsshader/ImageSpaceEffectRefraction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "fields/ImageSpaceEffectRefraction.h"
#include "types/ImageSpaceTexture.h"
#include "enums/BSGraphics.h"

// @f4 0x1428d0320  bsshader/ImageSpaceEffectRefraction.cpp:32
namespace ns_ImageSpaceEffectRefraction_ctor {
#pragma pack(push, 1)
struct ImageSpaceEffectRefraction
{
	void** pVtable;
	char pad08[0xa8];
	unsigned char spRefractionNormalBuffer_bForceAniso;
	char padb1[0x7];
	unsigned __int64 spRefractionNormalBuffer_pTexture;
	unsigned __int64 uc0;
	unsigned int spRefractionNormalBuffer_iStencilBuffer;
	unsigned __int64 ucc;
	unsigned char spRefractionNormalBuffer_AcquiredTarget;
};
#pragma pack(pop)
void ImageSpaceEffect_ctor(ImageSpaceEffectRefraction* apThis);
extern void* ImageSpaceEffectRefraction_vftable[];

ImageSpaceEffectRefraction* ImageSpaceEffectRefraction_ctor(ImageSpaceEffectRefraction* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = ImageSpaceEffectRefraction_vftable;
	apThis->spRefractionNormalBuffer_bForceAniso = 0;
	apThis->spRefractionNormalBuffer_pTexture = 0;
	apThis->ucc = 0;
	apThis->spRefractionNormalBuffer_AcquiredTarget = 0;
	apThis->uc0 = 0xffffffffffffffff;
	apThis->spRefractionNormalBuffer_iStencilBuffer = 0xffffffff;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectRefraction_ctor

// @f4 0x1428d0380  bsshader/ImageSpaceEffectRefraction.cpp:36
namespace ns_ImageSpaceEffectRefraction_dtor {
struct ImageSpaceEffectRefraction;
struct Type1_30;
class ImageSpaceEffectParam;


struct ImageSpaceEffectRefraction
{
	void** pVtable;
	char pad08[0x28];
	Type1_30* pEffectParamList_m_pBase;
	char pad38[0x2];
	unsigned short pEffectParamList_m_usSize;
	unsigned short pEffectParamList_m_usESize;
	char pad3e[0x72];
	ImageSpaceTexture spRefractionNormalBuffer;
};

struct Type1_30
{
	ImageSpaceEffectParam* p0;
};

class ImageSpaceEffectParam
{

public:
	virtual void V0(unsigned int);
};

extern void* ImageSpaceEffectRefraction_vftable[];
unsigned __int64 ImageSpaceTexture_GetTexture(void*);
void ImageSpaceTexture_ClearTexture(void*);
void ImageSpaceTexture_dtor(void*);
void ImageSpaceEffect_dtor(ImageSpaceEffectRefraction*);

void ImageSpaceEffectRefraction_dtor(ImageSpaceEffectRefraction* apThis)
{
	apThis->pVtable = ImageSpaceEffectRefraction_vftable;
	ImageSpaceEffectParam* v0 = apThis->pEffectParamList_m_pBase->p0;
	if (v0)
	{
	v0->V0(1);
	if (0 >= apThis->pEffectParamList_m_usSize)
	{
	apThis->pEffectParamList_m_usSize = 1;
	}
	else
	{
	if (apThis->pEffectParamList_m_pBase->p0)
	{
	apThis->pEffectParamList_m_usESize = apThis->pEffectParamList_m_usESize + 0xffff;
	}
	}
	apThis->pEffectParamList_m_pBase->p0 = 0;
	}
	unsigned __int64 kb02 = ImageSpaceTexture_GetTexture(&apThis->spRefractionNormalBuffer);
	if (kb02)
	{
	ImageSpaceTexture_ClearTexture(&apThis->spRefractionNormalBuffer);
	}
	ImageSpaceTexture_dtor(&apThis->spRefractionNormalBuffer);
	ImageSpaceEffect_dtor(apThis);
}
}   // namespace ns_ImageSpaceEffectRefraction_dtor

// @f4 0x1428d0590  bsshader/ImageSpaceEffectRefraction.cpp:78
// src: PC_PDB_2019 0x1428d0590 (declaration types; members are read and written at byte offsets)

extern uint8_t ImageSpaceEffectRefraction_bClearedNormalsTexture;
extern uint8_t ImageSpaceEffectRefraction_bActive;
void ImageSpaceEffect_SetTexture(uint8_t*, int32_t, uint8_t*, int32_t);

void ImageSpaceEffectRefraction_Render(uint8_t* self, uint8_t* apGeometry, uint8_t* apParam)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    if ((*(uint8_t *)&((fields::ImageSpaceEffectRefraction *)self)->bParamsChanged != (uint8_t)0x0)) {
        t0 = *(uint64_t*)(self);
        r1 = ((uint64_t (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x48))(self, apParam);
        *(uint8_t *)&((fields::ImageSpaceEffectRefraction *)self)->bParamsChanged = (uint8_t)r1;
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectRefraction *)self)->pEffectList_m_pBase) != (uint64_t)0)) {
        v0 = (*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectRefraction *)self)->pEffectList_m_pBase) + 0xfffffffffffffee8ull);
    } else {
        v0 = 0;
    }
    t2 = *(uint64_t *)&((fields::ImageSpaceEffectRefraction *)self)->pEffectParamList_m_pBase;
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), 0, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectRefraction *)self)->pTextures_m_pBase), 0);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), 1, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectRefraction *)self)->pTextures_m_pBase + 0x8), 1);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), (int32_t)(0 + 2), (self + 0xb0), BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ((void (*)(uint64_t, uint8_t*, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)(v0 + (uint64_t)0x118)) + 0x8))((v0 + (uint64_t)0x118), apGeometry, t3);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), 0, 0, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), (int32_t)(0 + 1), 0, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), (int32_t)(0 + 2), 0, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffectRefraction_bClearedNormalsTexture = (uint8_t)0x0;
    ImageSpaceEffectRefraction_bActive = (uint8_t)0x0;
}

// @f4 0x1428d0690  bsshader/ImageSpaceEffectRefraction.cpp:68
namespace ns_ImageSpaceEffectRefraction_UpdateParams {
struct Settings {
    char pad00[0x50];
    float a;  // 50
    float b;  // 54
    float c;  // 58
    float d;  // 5C
};
extern Settings* ImageSpaceManager_pInstance;
struct ImageSpaceEffectRefraction {
    char pad00[0x30];
    void** pEffectParamList_m_pBase;  // 30
};
void ImageSpaceShaderParam_SetPixelConstant_2(void* shader, int index, float x, float y, float z, float w);

// Sets constant 0 of the target from the four settings at +0x50 of 0x1467220e8; true.
bool ImageSpaceEffectRefraction_UpdateParams(ImageSpaceEffectRefraction* object)
{
    Settings* settings = ImageSpaceManager_pInstance;
    ImageSpaceShaderParam_SetPixelConstant_2(*object->pEffectParamList_m_pBase, 0, settings->a, settings->b, settings->c, settings->d);
    return true;
}
}   // namespace ns_ImageSpaceEffectRefraction_UpdateParams

// @f4 0x1428d06d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectRefraction_dtor(void*, int);

void* ImageSpaceEffectRefraction_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectRefraction_dtor(apArg1, apArg2);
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

// @f4 0x1428d0740  bsshader/ImageSpaceEffectRefraction.h:55
extern uint8_t ImageSpaceEffectRefraction_bActive;

uint32_t ImageSpaceEffectRefraction_IsActive()
{
    return ImageSpaceEffectRefraction_bActive;
}

// @f4 0x142b4fef0  bsshader/ImageSpaceEffectRefraction.cpp:26
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax;
extern float ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax_y;
extern float ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax_z;

void init_ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax()
{
    ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax = NiPoint3_ZERO;
    ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax_y = NiPoint3_ZERO_y;
    ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax_z = NiPoint3_ZERO_z;
}

// @f4 0x142b4ff30  bsshader/ImageSpaceEffectRefraction.cpp:25
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin;
extern float ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin_y;
extern float ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin_z;

void init_ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin()
{
    ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin = NiPoint3_ZERO;
    ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin_y = NiPoint3_ZERO_y;
    ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin_z = NiPoint3_ZERO_z;
}
