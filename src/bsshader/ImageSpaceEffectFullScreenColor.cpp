// Functions of bsshader/ImageSpaceEffectFullScreenColor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <string.h>
#include "NiTransform.h"
#include "NiPoint2.h"
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include "types/ImageSpaceEffectFullScreenColor.h"
#include "enums/BSGraphics.h"

// @f4 0x1428a0de0  bsshader/ImageSpaceEffectFullScreenColor.cpp:24
namespace ns_ImageSpaceEffectFullScreenColor_ctor {
struct ImageSpaceEffectFullScreenColor
{
	void** pVtable;
	unsigned char bIsActive;
};
extern void* ImageSpaceEffectFullScreenColor_vftable[];
void ImageSpaceEffect_ctor(ImageSpaceEffectFullScreenColor* apThis);

ImageSpaceEffectFullScreenColor* ImageSpaceEffectFullScreenColor_ctor(ImageSpaceEffectFullScreenColor* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = ImageSpaceEffectFullScreenColor_vftable;
	apThis->bIsActive = 0;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectFullScreenColor_ctor

// @f4 0x1428a0e10  bsshader/ImageSpaceEffectFullScreenColor.cpp:30
namespace ns_ImageSpaceEffectFullScreenColor_dtor {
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

// ImageSpaceEffectFullScreenColor over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectFullScreenColor_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectFullScreenColor (src: RTTI)
extern const void* const ImageSpaceEffectFullScreenColor_vftable[];
// ImageSpaceEffect destructor
void ImageSpaceEffect_dtor(void* effect);

// src: RTTI (ImageSpaceEffectFullScreenColor vtable): its destructor
void DestroyImageSpaceEffectFullScreenColor(ImageSpaceEffectFullScreenColor_Object* effect)
{
    effect->vtable = ImageSpaceEffectFullScreenColor_vftable;
    if (ImageSpaceEffectParam* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    ImageSpaceEffect_dtor(effect);
}
}   // namespace ns_ImageSpaceEffectFullScreenColor_dtor

// @f4 0x1428a0ff0  bsshader/ImageSpaceEffectFullScreenColor.cpp:56
extern "C" void ImageSpaceTexture_SetFilterMode(void* self, int flag);
extern "C" void ImageSpaceShaderParam_SetPixelConstant_2(void* self, int a, float b, float c, float d, float e);
extern "C" float ImageSpaceEffectFullScreenColor_FullScreenColorA;
extern "C" float ImageSpaceEffectFullScreenColor_FullScreenColorA_1;
extern "C" float ImageSpaceEffectFullScreenColor_FullScreenColorA_2;
extern "C" float ImageSpaceEffectFullScreenColor_FullScreenColorA_3;

struct Cls {
    uint8_t unk00[0x30];
    void* ptr30;
    uint8_t unk38[0x10];
    void* ptr48;
};

extern "C" bool ImageSpaceEffectFullScreenColor_UpdateParams(Cls* self)
{
    void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(self->ptr48) + 8);
    ImageSpaceTexture_SetFilterMode(p, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    void* q = *reinterpret_cast<void**>(self->ptr30);
    ImageSpaceShaderParam_SetPixelConstant_2(q, 0, ImageSpaceEffectFullScreenColor_FullScreenColorA, ImageSpaceEffectFullScreenColor_FullScreenColorA_1, ImageSpaceEffectFullScreenColor_FullScreenColorA_2, ImageSpaceEffectFullScreenColor_FullScreenColorA_3);
    return true;
}

// @f4 0x1428a1060  bsshader/ImageSpaceEffectFullScreenColor.cpp:71

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectFullScreenColor::ReturnTextures()
{
}

// @f4 0x1428a1070
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectFullScreenColor_dtor(void*, int);

void* ImageSpaceEffectFullScreenColor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectFullScreenColor_dtor(apArg1, apArg2);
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
