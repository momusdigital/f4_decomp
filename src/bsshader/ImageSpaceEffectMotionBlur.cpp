// Functions of bsshader/ImageSpaceEffectMotionBlur in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142871590  bsshader/ImageSpaceEffectMotionBlur.cpp:17
namespace ns_ImageSpaceEffectMotionBlur_ctor {
struct ImageSpaceEffectMotionBlur;

struct ImageSpaceEffectMotionBlur
{
	void** pVtable;
	unsigned char u8;
};

extern float ImageSpaceEffectMotionBlur_fThreshold;
extern void* ImageSpaceEffectMotionBlur_vftable[];
void ImageSpaceEffect_ctor();

ImageSpaceEffectMotionBlur* ImageSpaceEffectMotionBlur_ctor(ImageSpaceEffectMotionBlur* apThis)
{
	ImageSpaceEffect_ctor();
	apThis->u8 = 1;
	apThis->pVtable = ImageSpaceEffectMotionBlur_vftable;
	ImageSpaceEffectMotionBlur_fThreshold = 70.0f;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectMotionBlur_ctor

// @f4 0x1428715d0  bsshader/ImageSpaceEffectMotionBlur.cpp:24
namespace ns_ImageSpaceEffectMotionBlur_dtor {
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

// ImageSpaceEffectMotionBlur over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectMotionBlur_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectMotionBlur (src: RTTI)
extern const void* const ImageSpaceEffectMotionBlur_vftable[];
// ImageSpaceEffect destructor
void ImageSpaceEffect_dtor(void* effect);

// src: RTTI (ImageSpaceEffectMotionBlur vtable): its destructor
void DestroyImageSpaceEffectMotionBlur(ImageSpaceEffectMotionBlur_Object* effect)
{
    effect->vtable = ImageSpaceEffectMotionBlur_vftable;
    if (ImageSpaceEffectParam* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    ImageSpaceEffect_dtor(effect);
}
}   // namespace ns_ImageSpaceEffectMotionBlur_dtor

// @f4 0x142871820  bsshader/ImageSpaceEffectMotionBlur.cpp:58
namespace ns_ImageSpaceEffectMotionBlur_UpdateParams {
struct ImageSpaceEffectMotionBlur;
struct Object2;
struct Object3;

struct ImageSpaceEffectMotionBlur
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x124];
    float m124; // +0x124
    uint8_t pad128[0x84];
    float m1ac; // +0x1ac
};

extern Object3* ImageSpaceManager_pInstance;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern float appTimer_fRealTimeDelta;
extern float ImageSpaceEffectMotionBlur_fThreshold;
extern int BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth;
extern int BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight;
void ImageSpaceShaderParam_SetPixelConstant_2(void*, int, float, float, float, float);

bool ImageSpaceEffectMotionBlur_UpdateParams(ImageSpaceEffectMotionBlur* apArg1)
{
    void* value = apArg1->m30->m0;
    ImageSpaceShaderParam_SetPixelConstant_2(apArg1->m30->m0, 0, (ImageSpaceManager_pInstance->m124 * 0.001f) * (1.0f / appTimer_fRealTimeDelta), ImageSpaceManager_pInstance->m1ac, ImageSpaceEffectMotionBlur_fThreshold, 0.0f);
    ImageSpaceShaderParam_SetPixelConstant_2(value, 1, BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, ((float)((__int64)((unsigned int)(((int)((__int64)(((float)((__int64)((unsigned int)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth))) * BSGraphics_gRenderTargetManager_fDynamicWidthRatio))) - 1)))) / ((float)((__int64)((unsigned int)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth))), ((float)((__int64)((unsigned int)(((int)((__int64)(((float)((__int64)((unsigned int)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight))) * BSGraphics_gRenderTargetManager_fDynamicHeightRatio))) - 1)))) / ((float)((__int64)((unsigned int)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight))));
    return true;
}
}   // namespace ns_ImageSpaceEffectMotionBlur_UpdateParams

// @f4 0x142871910  bsshader/ImageSpaceEffectMotionBlur.cpp:86
namespace ns_ImageSpaceEffectMotionBlur_IsActive {
extern bool bMBEnable_uValue_str;
struct ImageSpaceEffectMotionBlur {
    char pad00[8];
    bool enabled;  // 08
};

// True when both the global flag at 0x1438c9ad8 and the object's flag are set.
bool ImageSpaceEffectMotionBlur_IsActive(const ImageSpaceEffectMotionBlur* object)
{
    return bMBEnable_uValue_str && object->enabled;
}
}   // namespace ns_ImageSpaceEffectMotionBlur_IsActive

// @f4 0x142871930
class ImageSpaceEffectMotionBlur;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void ImageSpaceEffectMotionBlur_dtor(ImageSpaceEffectMotionBlur* effect);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

class ImageSpaceEffectMotionBlur
{
public:
    // Releases the base-class state and, when the delete flag is set, the object's memory. Returns this.
    ImageSpaceEffectMotionBlur* ImageSpaceEffectMotionBlur_scalar_deleting_dtor(uint32_t deleteFlags);
};

ImageSpaceEffectMotionBlur* ImageSpaceEffectMotionBlur::ImageSpaceEffectMotionBlur_scalar_deleting_dtor(uint32_t deleteFlags)
{
    ImageSpaceEffectMotionBlur_dtor(this);
    if (deleteFlags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
