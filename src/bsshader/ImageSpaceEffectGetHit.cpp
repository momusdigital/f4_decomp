// Functions of bsshader/ImageSpaceEffectGetHit in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include "shared/ImageSpaceEffectParam.h"
#include "enums/BSGraphics.h"

// @f4 0x1428996a0  bsshader/ImageSpaceEffectGetHit.cpp:42
namespace ns_ImageSpaceEffectGetHit_dtor {
struct Object;
struct Object2;
struct Object3;
struct ImageSpaceEffectParam;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x28];
    Object3* m30;
    uint8_t pad38[0x2];
    unsigned short m3a;
    unsigned short m3c;
    uint8_t pad3e[0xa];
    Object2* m48;
    uint8_t pad50[0x2];
    unsigned short m52;
    unsigned short m54;
    uint8_t pad56[0xb2];
    unsigned char m108;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    void* m18;
};

struct Object3
{
    uint8_t pad0[0x8];
    ImageSpaceEffectParam* m8;
    uint8_t pad10[0x8];
    Object5* m18;
};

struct ImageSpaceEffectParam
{
    virtual void* vf0(int);
};

struct Object5
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ImageSpaceEffectGetHit_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* ImageSpaceTexture_dtor(void*);
void ImageSpaceEffect_dtor(void*);

void ImageSpaceEffectGetHit_dtor(Object* apArg1)
{
    apArg1->m0 = ImageSpaceEffectGetHit_vftable;
    void* value7 = apArg1->m48->m10;
    if (apArg1->m48->m10 != 0)
    {
        void* value = apArg1->m48->m10;
        ImageSpaceTexture_dtor(apArg1->m48->m10);
        if (MemoryManager_Instance_uiinitFence != (0 + 2))
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        if (((unsigned short)(0 + 2)) >= apArg1->m52)
        {
            apArg1->m52 = 0 + 3;
        }
        else
        {
            if (apArg1->m48->m10 != 0)
            {
                apArg1->m54 += 0xffff;
            }
        }
        apArg1->m48->m10 = 0;
        value7 = value;
    }
    void* value14 = apArg1->m48->m18;
    if (apArg1->m48->m18 != 0)
    {
        void* value8 = apArg1->m48->m18;
        ImageSpaceTexture_dtor(apArg1->m48->m18);
        if (MemoryManager_Instance_uiinitFence != (0 + 2))
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value8, 0);
        if (((unsigned short)(0 + 3)) >= apArg1->m52)
        {
            apArg1->m52 = 4;
        }
        else
        {
            if (apArg1->m48->m18 != 0)
            {
                apArg1->m54 += 0xffff;
            }
        }
        apArg1->m48->m18 = 0;
        value14 = value8;
    }
    if (apArg1->m30->m8 != 0)
    {
        apArg1->m30->m8->vf0(1);
        if (1 >= apArg1->m3a)
        {
            apArg1->m3a = 0 + 2;
        }
        else
        {
            if (apArg1->m30->m8 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m8 = 0;
    }
    if (apArg1->m30->m18 != 0)
    {
        apArg1->m30->m18->vf0(1);
        if (((unsigned short)(0 + 3)) >= apArg1->m3a)
        {
            apArg1->m3a = 4;
        }
        else
        {
            if (apArg1->m30->m18 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m18 = 0;
    }
    void* cur = &apArg1->m108;
    int cur2 = 1;
    do
    {
        cur = (uint8_t*)cur - 0x28;
        ImageSpaceTexture_dtor(cur);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    ImageSpaceEffect_dtor(apArg1);
}
}   // namespace ns_ImageSpaceEffectGetHit_dtor

// @f4 0x142899870  bsshader/ImageSpaceEffectGetHit.cpp:68
namespace ns_ImageSpaceEffectGetHit_Setup {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct InputSlots {
    void* items[4];
};

struct TextureArray {
    uint8_t unk00[0x10];
};

struct ImageSpaceEffectGetHit {
    uint8_t unk00[0x30];
    InputSlots* inputs;
    uint8_t unk38[2];
    uint16_t slotCount;
    uint16_t activeCount;
    uint8_t unk3e[2];
    TextureArray textures;
};

struct CameraPrefix {
    uint8_t unk00[0x118];
};

struct CameraBase {
    uint8_t unk00[0x1f0];
    uint32_t first;
    uint8_t unk1f4[0x14];
    uint32_t second;
};

struct Manager {
    uint8_t unk00[0xc0];
    void* effectC0;
    uint8_t unkC8[0x178];
    void* effect240;
    uint8_t unk248[0x40];
    CameraPrefix* camera;
};

struct ImageSpaceManager {
    uint8_t unk00[0x18];
    Manager* pEffectList_m_pBase;
};

struct ImageSpaceShaderParam {
    uint8_t unk00[0x90];
};

static inline void SetInput(ImageSpaceEffectGetHit* effect, uint16_t index, void* value)
{
    if (index >= effect->slotCount) {
        effect->slotCount = index + 1;
        if (value)
            ++effect->activeCount;
    } else if (value) {
        if (!effect->inputs->items[index])
            ++effect->activeCount;
    } else if (effect->inputs->items[index]) {
        --effect->activeCount;
    }
    effect->inputs->items[index] = value;
}

void ImageSpaceEffect_SetEffectCount(ImageSpaceEffectGetHit* effect, int count);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(TextureArray* array, uint32_t count);
void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffectGetHit* effect, int slot, int input, uint32_t filter);
void ImageSpaceEffect_SetEffect(ImageSpaceEffectGetHit* effect, int slot, void* source, void* param, int filter);
void ImageSpaceEffect_SetEffectInputs_2(ImageSpaceEffectGetHit* effect, int slot, int inputA, int inputB, uint32_t filterA, uint32_t filterB);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
ImageSpaceShaderParam* ImageSpaceShaderParam_ctor(ImageSpaceShaderParam* shader);
void ImageSpaceShaderParam_ResizeConstantGroup(ImageSpaceShaderParam* shader, int countA, int countB);

void ImageSpaceEffectGetHit_Setup(ImageSpaceEffectGetHit* effect, ImageSpaceManager* apManager)
{
    ImageSpaceEffect_SetEffectCount(effect, 4);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&effect->textures, 4);

    SetInput(effect, 0, 0);
    ImageSpaceEffect_SetEffectInputs(effect, 0, 1, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect, 0, apManager->pEffectList_m_pBase->effect240, 0, 2);

    SetInput(effect, 1, 0);
    ImageSpaceEffect_SetEffectInputs_2(effect, 1, 2, 3, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect, 1, apManager->pEffectList_m_pBase->effectC0, 0, 2);

    SetInput(effect, 2, 0);
    ImageSpaceEffect_SetEffectInputs_2(effect, 2, 2, 3, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect, 2, apManager->pEffectList_m_pBase->effectC0, 0, 2);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, false);
    ImageSpaceShaderParam* shader;
    if (memory)
        shader = ImageSpaceShaderParam_ctor(static_cast<ImageSpaceShaderParam*>(memory));
    else
        shader = 0;

    CameraPrefix* camera = apManager->pEffectList_m_pBase->camera;
    CameraBase* base = camera ? reinterpret_cast<CameraBase*>(camera - 1)
                                        : reinterpret_cast<CameraBase*>(0);
    uint32_t first = base->first;
    uint32_t second = base->second;

    ImageSpaceShaderParam_ResizeConstantGroup(shader, static_cast<int>(first - 1), static_cast<int>(second));

    SetInput(effect, 3, shader);
    ImageSpaceEffect_SetEffectInputs_2(effect, 3, 1, 2, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);

    void* target = reinterpret_cast<CameraPrefix*>(base) + 1;
    ImageSpaceEffect_SetEffect(effect, 3, target, shader, 0);
}
}   // namespace ns_ImageSpaceEffectGetHit_Setup

// @f4 0x142899ae0  bsshader/ImageSpaceEffectGetHit.cpp:100
namespace ns_ImageSpaceEffectGetHit_BorrowTextures {
struct ImageSpaceEffectGetHit;
struct Object2;

struct ImageSpaceEffectGetHit
{
    uint8_t pad0[0x48];
    Object2* m48;
    uint8_t pad50[0x2];
    unsigned short m52;
    unsigned short m54;
    uint8_t pad56[0x62];
    unsigned char mb8;
    uint8_t padb9[0x27];
    unsigned char me0;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    void* m18;
};

void ImageSpaceTexture_SetTextureRenderTarget(void*, int);

void ImageSpaceEffectGetHit_BorrowTextures(ImageSpaceEffectGetHit* apArg1)
{
    void* value;
    void* value2;
    void* value3;
    ImageSpaceTexture_SetTextureRenderTarget(&apArg1->mb8, 0x46);
    if (2 >= apArg1->m52)
    {
        apArg1->m52 = 2 + 1;
        if (&apArg1->mb8 == 0)
        {
            goto L_6e;
        }
        ++apArg1->m54;
    }
    else
    {
        if (&apArg1->mb8 != 0)
        {
            if (apArg1->m48->m10 != 0)
            {
                goto L_6e;
            }
            value = apArg1->m48;
            ++apArg1->m54;
        }
        else
        {
            if (apArg1->m48->m10 != 0)
            {
                value2 = apArg1->m48;
                apArg1->m54 += 0xffff;
            }
        }
    }
    L_6e: ;
    value3 = apArg1->m48;
    (&apArg1->m48->m10)[0] = &apArg1->mb8;
    ImageSpaceTexture_SetTextureRenderTarget(&apArg1->me0, 0x44);
    if (((unsigned short)(2 + 1)) >= apArg1->m52)
    {
        apArg1->m52 = 4;
        if (&apArg1->me0 == 0)
        {
            goto L_c5;
        }
        ++apArg1->m54;
        goto L_c5;
    }
    else
    {
        if (&apArg1->me0 != 0)
        {
            if (apArg1->m48->m18 != 0)
            {
                goto L_c5;
            }
            ++apArg1->m54;
            goto L_c5;
        }
        else
        {
            if (apArg1->m48->m18 != 0)
            {
                apArg1->m54 += 0xffff;
            }
        }
    }
    L_c5: ;
    (&apArg1->m48->m18)[0] = &apArg1->me0;
}
}   // namespace ns_ImageSpaceEffectGetHit_BorrowTextures

// @f4 0x142899bd0  bsshader/ImageSpaceEffectGetHit.cpp:114
uint64_t ImageSpaceEffectGetHit_ReturnTextures(uint64_t self)
{
    uint64_t result;
    const uint16_t value151 = *reinterpret_cast<const uint16_t*>(self + 0x52);
    if (!(static_cast<uint16_t>(2) < value151)) {
        *reinterpret_cast<uint16_t*>(self + 0x52) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint64_t>(2) + 0x1));
    } else {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(self + 0x48);
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value281 + 0x10);
        if (!(value321 == 0)) {
            *reinterpret_cast<uint16_t*>(self + 0x54) = (*reinterpret_cast<const uint16_t*>(self + 0x54) + static_cast<uint16_t>(0xffff));
        }
    }
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(self + 0x48);
    *reinterpret_cast<uint64_t*>(value441 + 0x10) = static_cast<uint64_t>(0);
    const uint16_t value541 = *reinterpret_cast<const uint16_t*>(self + 0x52);
    if (!(static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint64_t>(2) + 0x1)) < value541)) {
        *reinterpret_cast<uint16_t*>(self + 0x52) = static_cast<uint16_t>(4);
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(self + 0x48);
        *reinterpret_cast<uint64_t*>(value701 + 0x18) = static_cast<uint64_t>(0);
        result = value701;
    } else {
        const uint64_t value791 = *reinterpret_cast<const uint64_t*>(self + 0x48);
        const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value791 + 0x18);
        if (!(value831 == static_cast<uint64_t>(0))) {
            *reinterpret_cast<uint16_t*>(self + 0x54) = (*reinterpret_cast<const uint16_t*>(self + 0x54) + static_cast<uint16_t>(0xffff));
        }
        *reinterpret_cast<uint64_t*>(value791 + 0x18) = static_cast<uint64_t>(0);
        result = value791;
    }
    return result;
}

// @f4 0x142899c70  bsshader/ImageSpaceEffectGetHit.cpp:125
// src: PC_PDB_2019 0x142899c70 (BSShader/ImageSpaceEffectGetHit.cpp)
// ImageSpaceEffectGetHit::UpdateParams: sets the blur strength constant, then the hit direction (an angle that
// turns once an hour of game time, scaled by the hit strength), and resets the blend factor to 2.


// src: PC_PDB_2019 (ImageSpaceShaderParam, reduced)
class ImageSpaceShaderParam
{
public:
    void SetPixelConstant(int aiIndex, float afX, float afY, float afZ, float afW);
};

// The shader the effect drives, reduced to its parameter block (reasoned name).
struct ImageSpaceEffectShader
{
    void* pVTable;                          // 00
    void* pShader;                          // 08
    void* pTechnique;                       // 10
    ImageSpaceShaderParam* pShaderParam;    // 18
};

extern float ImageSpaceEffectGetHit_fBlurAmount;           // blur scale
extern float ImageSpaceEffectGetHit_fTriggerValue;           // blur strength
extern float BSShaderManager_St_fTimerValues_0;           // game hour time
extern float ImageSpaceEffectBlur_fBlurRadius;           // blend factor
extern char* ImageSpaceManager_pInstance;           // the hit state object

// src: PC_PDB_2019 (ImageSpaceEffect, reduced)
class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();

    bool bIsActive;                         // 08
    bool bParamsChanged;                    // 09
    void* pEffectList;                      // 10
    uint64_t uiEffectListCapacity;          // 18
    uint64_t uiEffectListSize;              // 20
    void* pParent;                          // 28
    ImageSpaceEffectShader* pShaderInfo;    // 30
};

// src: RTTI (ImageSpaceEffectGetHit)
class ImageSpaceEffectGetHit : public ImageSpaceEffect
{
public:
    virtual bool UpdateParams(ImageSpaceEffectParam*);
};

bool ImageSpaceEffectGetHit::UpdateParams(ImageSpaceEffectParam*)
{
    ImageSpaceShaderParam* pParam = pShaderInfo->pShaderParam;
    float fAngle = BSShaderManager_St_fTimerValues_0 * 0.00027777778f * 6.28318f;
    float fStrength = *(float*)(ImageSpaceManager_pInstance + 0xec);
    pParam->SetPixelConstant(0, 0.0f, 0.0f, ImageSpaceEffectGetHit_fBlurAmount * ImageSpaceEffectGetHit_fTriggerValue, ImageSpaceEffectGetHit_fTriggerValue);

    pParam->SetPixelConstant(1, sinf(fAngle) * fStrength, cosf(fAngle) * fStrength, 1.0f, 1.0f);

    ImageSpaceEffectBlur_fBlurRadius = 2.0f;
    return true;
}

// @f4 0x142899d60
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectGetHit_dtor(void*, int);

void* ImageSpaceEffectGetHit_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectGetHit_dtor(apArg1, apArg2);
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
