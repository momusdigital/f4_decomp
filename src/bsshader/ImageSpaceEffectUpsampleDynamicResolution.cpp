// Functions of bsshader/ImageSpaceEffectUpsampleDynamicResolution in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "fields/ImageSpaceEffectUpsampleDynamicResolution.h"

// @f4 0x1428d8da0  bsshader/ImageSpaceEffectUpsampleDynamicResolution.cpp:12
namespace ns_ImageSpaceEffectUpsampleDynamicResolution_ctor {
struct ImageSpaceEffectUpsampleDynamicResolution
{
	void** pVtable;
	unsigned char bIsActive;
	char pad09[0x9f];
	unsigned char bUseDynamicResolution;
};
extern void* ImageSpaceEffectUpsampleDynamicResolution_vftable[];
void ImageSpaceEffect_ctor(ImageSpaceEffectUpsampleDynamicResolution* apThis);

ImageSpaceEffectUpsampleDynamicResolution* ImageSpaceEffectUpsampleDynamicResolution_ctor(ImageSpaceEffectUpsampleDynamicResolution* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = ImageSpaceEffectUpsampleDynamicResolution_vftable;
	apThis->bUseDynamicResolution = 0;
	apThis->bIsActive = 1;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectUpsampleDynamicResolution_ctor

// @f4 0x1428d8de0  bsshader/ImageSpaceEffectUpsampleDynamicResolution.cpp:20
namespace ns_ImageSpaceEffectUpsampleDynamicResolution_dtor {
// An object held in an image space effect's array, deleted through its virtual destructor.  src: reasoned
class ImageSpaceEffectParam {
public:
    virtual ~ImageSpaceEffectParam();
};

// NiTArray<ImageSpaceEffectItem*> (Gamebryo array: base, max size, size, used size, grow-by).  src: reasoned (layout)
struct ImageSpaceEffectItemArray {
    void SetAt(uint16_t index, ImageSpaceEffectParam* element)
    {
        if (index >= m_usSize) {
            m_usSize = index + 1;
            if (element) ++m_usESize;
        } else if (element) {
            if (!m_pBase[index]) ++m_usESize;
        } else if (m_pBase[index]) {
            --m_usESize;
        }
        m_pBase[index] = element;
    }

    const void* const* vtable;
    ImageSpaceEffectParam** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// ImageSpaceEffectUpsampleDynamicResolution over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectUpsampleDynamicResolution_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectUpsampleDynamicResolution (src: RTTI)
extern const void* const ImageSpaceEffectUpsampleDynamicResolution_vftable[];
// ImageSpaceEffect destructor
void ImageSpaceEffect_dtor(void* effect);

// src: RTTI (ImageSpaceEffectUpsampleDynamicResolution vtable): its destructor
void DestroyImageSpaceEffectUpsampleDynamicResolution(ImageSpaceEffectUpsampleDynamicResolution_Object* effect)
{
    effect->vtable = ImageSpaceEffectUpsampleDynamicResolution_vftable;
    if (ImageSpaceEffectParam* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    ImageSpaceEffect_dtor(effect);
}
}   // namespace ns_ImageSpaceEffectUpsampleDynamicResolution_dtor

// @f4 0x1428d8fa0  bsshader/ImageSpaceEffectUpsampleDynamicResolution.cpp:48
// src: PC_PDB_2019 0x1428d8fa0 (declaration types; members are read and written at byte offsets)

extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern uint32_t BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth;
extern uint32_t BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight;
void ImageSpaceShaderParam_SetPixelConstant_2(uint8_t*, int32_t, float, float, float, float);

bool ImageSpaceEffectUpsampleDynamicResolution_UpdateParams(uint8_t* self, uint8_t* a1)
{
    ImageSpaceShaderParam_SetPixelConstant_2((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectUpsampleDynamicResolution *)self)->pEffectParamList_m_pBase), 0, BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, ((float)(int64_t)((uint32_t)(int64_t)((float)(int64_t)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth * BSGraphics_gRenderTargetManager_fDynamicWidthRatio) - 1) / (float)(int64_t)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth), ((float)(int64_t)((uint32_t)(int64_t)((float)(int64_t)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight * BSGraphics_gRenderTargetManager_fDynamicHeightRatio) - 1) / (float)(int64_t)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight));
    return true;
}

// @f4 0x1428d9030  bsshader/ImageSpaceEffectUpsampleDynamicResolution.cpp:98
class ImageSpaceEffectUpsampleDynamicResolution;

bool ImageSpaceEffectUpsampleDynamicResolution_IsActive(const ImageSpaceEffectUpsampleDynamicResolution*)
{
    return false;
}

// @f4 0x1428d9110
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectUpsampleDynamicResolution_dtor(void*, int);

void* ImageSpaceEffectUpsampleDynamicResolution_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectUpsampleDynamicResolution_dtor(apArg1, apArg2);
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
