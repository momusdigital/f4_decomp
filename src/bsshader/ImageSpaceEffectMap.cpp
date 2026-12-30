// Functions of bsshader/ImageSpaceEffectMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <stdlib.h>

// @f4 0x1428d4e00  bsshader/ImageSpaceEffectMap.cpp:19
namespace ns_ImageSpaceEffectMap_ctor {
// src: RTTI vtable ??_7ImageSpaceEffectMap@@6B@ (ImageSpaceEffectMap's virtual function table)
extern void* ImageSpaceEffectMap_vftable[];

// src: RTTI (ImageSpaceEffect); its constructor, which sets up the effect's arrays.
void ImageSpaceEffect_ctor(void* effect);

// src: RTTI (ImageSpaceEffectMap, derived from ImageSpaceEffect)
struct ImageSpaceEffectMap {
    void** vtbl;
};

// Constructor of ImageSpaceEffectMap: builds the ImageSpaceEffect base, then installs the map effect's vtable.
ImageSpaceEffectMap* ImageSpaceEffectMap_ctor(ImageSpaceEffectMap* self)
{
    ImageSpaceEffect_ctor(self);
    self->vtbl = ImageSpaceEffectMap_vftable;
    return self;
}
}   // namespace ns_ImageSpaceEffectMap_ctor

// @f4 0x1428d4e30  bsshader/ImageSpaceEffectMap.cpp:24
namespace ns_ImageSpaceEffectMap_dtor {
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

// ImageSpaceEffectMap over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectMap_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectMap (src: RTTI)
extern const void* const ImageSpaceEffectMap_vftable[];
// ImageSpaceEffect destructor
void ImageSpaceEffect_dtor(void* effect);

// src: RTTI (ImageSpaceEffectMap vtable): its destructor
void DestroyImageSpaceEffectMap(ImageSpaceEffectMap_Object* effect)
{
    effect->vtable = ImageSpaceEffectMap_vftable;
    if (ImageSpaceEffectParam* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    ImageSpaceEffect_dtor(effect);
}
}   // namespace ns_ImageSpaceEffectMap_dtor

// @f4 0x1428d4fe0  bsshader/ImageSpaceEffectMap.cpp:47
// src: reasoned layout from this function: the effect's input texture holder (the texture at +8)
struct MapEffectInput {
    void* unk00;
    void* texture;  // 08
};

// src: RTTI (.?AVImageSpaceEffectMap@@, an ImageSpaceEffect); fields from this function
struct ImageSpaceEffectMapView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void** shaders;           // 30 the effect's shader list (first entry used)
    void* unk38;
    void* unk40;
    MapEffectInput* input;    // 48
};

void ImageSpaceTexture_GetDimensions(void* texture, int* width, int* height);  // the texture's size in pixels
void ImageSpaceShaderParam_SetPixelConstant_2(void* shader, int index, float x, float y, float z, float w);  // sets a four-float shader constant

// src: RTTI (slot 9 of ImageSpaceEffectMap's vtable); the function's name is not known. It sets the first shader's
// constant 0 to one texel of the input texture (1/width, 1/height, 0, 0) and reports success. The second argument
// (the effect parameters the slot is given) is not used here.
bool ImageSpaceEffectMap_UpdateParams(ImageSpaceEffectMapView* effect, void* parameters)
{
    void* shader = effect->shaders[0];
    int width;
    int height;
    ImageSpaceTexture_GetDimensions(effect->input->texture, &width, &height);
    ImageSpaceShaderParam_SetPixelConstant_2(shader, 0, 1.0f / (float)width, 1.0f / (float)height, 0.0f, 0.0f);
    return true;
}

// @f4 0x1428d5050
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectMap_dtor(void*, int);

void* ImageSpaceEffectMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectMap_dtor(apArg1, apArg2);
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

// @f4 0x1428d50b0  bsshader/ImageSpaceEffectMap.h:44
class Target {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Run();  // slot 8
};
struct Object {
    char pad00[0x18];
    Target** target;  // 18
};

// Calls slot 8 of the object behind the pointer at +0x18.
void ImageSpaceEffectMap_IsActive(Object* object)
{
    (*object->target)->Run();
}
