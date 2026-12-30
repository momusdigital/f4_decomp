// Functions of bsshader/ImageSpaceEffectVatsTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <math.h>
#include "BSTArray.h"
#include "shared/NiColor.h"
#include "types/ImageSpaceEffectVatsTarget.h"
#include "types/ImageSpaceEffectParam.h"
#include "types/ImageSpaceTexture.h"

// @f4 0x142833a40  bsshader/ImageSpaceEffectVatsTarget.cpp:32
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 ub0;
	unsigned __int64 ub8;
};
extern void* ImageSpaceEffectVatsTarget_vftable[];
void ImageSpaceEffect_ctor(Object* apThis);

Object* ImageSpaceEffectVatsTarget_ctor(Object* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = ImageSpaceEffectVatsTarget_vftable;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	return apThis;
}

// @f4 0x142833a80  bsshader/ImageSpaceEffectVatsTarget.cpp:38
namespace ns_ImageSpaceEffectVatsTarget_dtor {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};


// src: Gamebryo (NiTArray)
struct ObjectArray
{
    void SetAt(uint16_t index, ImageSpaceEffectParam* element)
    {
        if (index >= highWater)
        {
            highWater = index + 1;
            if (element)
            {
                ++count;
            }
        }
        else if (element)
        {
            if (!items[index])
            {
                ++count;
            }
        }
        else if (items[index])
        {
            --count;
        }
        items[index] = element;
    }

    void*             vtable;    // 0x00
    ImageSpaceEffectParam** items;     // 0x08
    uint16_t          capacity;  // 0x10
    uint16_t          highWater; // 0x12
    uint16_t          count;     // 0x14
    uint16_t          growBy;    // 0x16
};

// src: RTTI
struct ImageSpaceEffectVatsTarget
{
    // Only installs the vtable: the base class is constructed and destroyed by address.
    ImageSpaceEffectVatsTarget() {}
    virtual void unk00();

    void ImageSpaceEffect_dtor(); // base class destructor
    void ImageSpaceEffectVatsTarget_dtor();

    uint8_t               unk08[0x20];
    ObjectArray effects;  // 0x28
    uint8_t               unk40[0x70];
    NiRefObject*          texture0; // 0xB0
    NiRefObject*          texture1; // 0xB8
};

inline void Release(NiRefObject* object)
{
    if (object)
    {
        long count = _InterlockedDecrement(&object->refCount);
        if (count == 0)
        {
            object->DeleteThis();
        }
    }
}

// Destructor, written out by hand: deletes the first effect, releases the two textures, then destroys
// the base class.
void ImageSpaceEffectVatsTarget::ImageSpaceEffectVatsTarget_dtor()
{
    this->ImageSpaceEffectVatsTarget::ImageSpaceEffectVatsTarget();
    if (effects.items[0])
    {
        delete effects.items[0];
        effects.SetAt(0, NULL);
    }
    Release(texture1);
    Release(texture0);
    ImageSpaceEffect_dtor();
}
}   // namespace ns_ImageSpaceEffectVatsTarget_dtor

// @f4 0x142833f00  bsshader/ImageSpaceEffectVatsTarget.cpp:101
namespace ns_ImageSpaceEffectVatsTarget_UpdateParams {
struct ModeEntry {
    uint32_t width;
    uint32_t height;
    char pad[24];
};

struct Vec3f {
    float x, y, z;
};

struct RenderTarget;
class NiTexture;
struct ViewHolder {
    void* mode;
    ImageSpaceTexture* source;
};

extern ModeEntry BSGraphics_gRenderTargetManager[];
extern float real_3f800000;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern float ImageSpaceEffectVatsTarget_fVScanState;
extern float ImageSpaceEffectVatsTarget_fBrightness;
extern float fVatsEffectScanlineFrequency_uValue_str;
extern Vec3f ImageSpaceEffectVatsTarget_VatsEffectColor_Linearized;
extern Vec3f ImageSpaceEffectVatsTarget_OverrideColor_Linearized;
extern float ImageSpaceEffectVatsTarget_fBurstAmount;
extern bool ImageSpaceEffectVatsTarget_UseOverrideColor;

void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture* source, int flag);
int ImageSpaceTexture_GetRenderTarget(void* mode);
void ImageSpaceShaderParam_SetPixelConstant_2(void* stage, int slot, float a, float b, float c, float d);

struct ImageSpaceEffectVatsTarget {
    char pad0[0x30];
    void** pEffectParamList_m_pBase;
    char pad1[0x10];
    ViewHolder* holder;

    bool ImageSpaceEffectVatsTarget_UpdateParams();
};

bool ImageSpaceEffectVatsTarget::ImageSpaceEffectVatsTarget_UpdateParams() {
    ImageSpaceTexture_SetFilterMode(holder->source, 1);
    void* stage = *pEffectParamList_m_pBase;
    int index = ImageSpaceTexture_GetRenderTarget(holder->mode);
    float one = real_3f800000;
    uint32_t h = (uint32_t)((float)BSGraphics_gRenderTargetManager[index].height * BSGraphics_gRenderTargetManager_fDynamicHeightRatio);
    uint32_t w = (uint32_t)((float)BSGraphics_gRenderTargetManager[index].width * BSGraphics_gRenderTargetManager_fDynamicWidthRatio);
    float invH = one / (float)h;
    float invW = one / (float)w;
    ImageSpaceShaderParam_SetPixelConstant_2(stage, 0, invW, invH, 0.0f, 0.0f);
    const Vec3f* color = ImageSpaceEffectVatsTarget_UseOverrideColor ? &ImageSpaceEffectVatsTarget_OverrideColor_Linearized : &ImageSpaceEffectVatsTarget_VatsEffectColor_Linearized;
    void* stage2 = *pEffectParamList_m_pBase;
    ImageSpaceShaderParam_SetPixelConstant_2(stage2, 1, ImageSpaceEffectVatsTarget_fBurstAmount, ImageSpaceEffectVatsTarget_fVScanState, ImageSpaceEffectVatsTarget_fBrightness, fVatsEffectScanlineFrequency_uValue_str);
    ImageSpaceShaderParam_SetPixelConstant_2(stage2, 2, color->x, color->y, color->z, one);
    return true;
}
}   // namespace ns_ImageSpaceEffectVatsTarget_UpdateParams

// @f4 0x142834060  bsshader/ImageSpaceEffectVatsTarget.cpp:155

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectVatsTarget::ReturnTextures()
{
}

// @f4 0x142834070  bsshader/ImageSpaceEffectVatsTarget.cpp:126
extern "C" float powf(float, float);


extern NiColor ImageSpaceEffectVatsTarget_VatsEffectColor_Linearized;

// src: PC_PDB_2019 0x142834070
void ImageSpaceEffectVatsTarget::SetVatsEffectColor(const NiColor& arColor) {
    const NiColor linear = { powf(arColor.r, 2.2f), powf(arColor.g, 2.2f), powf(arColor.b, 2.2f) };
    ImageSpaceEffectVatsTarget_VatsEffectColor_Linearized = linear;
}

// @f4 0x1428340f0  bsshader/ImageSpaceEffectVatsTarget.cpp:137
namespace ns_ImageSpaceEffectVatsTarget_SetOverrideColor {
extern "C" float powf_2(float x, float y);
extern "C" float ImageSpaceEffectVatsTarget_OverrideColor_Linearized;
extern "C" float ImageSpaceEffectVatsTarget_OverrideColor_Linearized_g;
extern "C" float ImageSpaceEffectVatsTarget_OverrideColor_Linearized_b;
extern "C" uint8_t ImageSpaceEffectVatsTarget_UseOverrideColor;

extern "C" void ImageSpaceEffectVatsTarget_SetOverrideColor(float aRed, float aGreen, float aBlue)
{
    float p0 = powf_2(aRed, 2.2f);
    float p1 = powf_2(aGreen, 2.2f);
    float p2 = powf_2(aBlue, 2.2f);
    ImageSpaceEffectVatsTarget_OverrideColor_Linearized = p0;
    ImageSpaceEffectVatsTarget_OverrideColor_Linearized_g = p1;
    ImageSpaceEffectVatsTarget_UseOverrideColor = 1;
    ImageSpaceEffectVatsTarget_OverrideColor_Linearized_b = p2;
}
}   // namespace ns_ImageSpaceEffectVatsTarget_SetOverrideColor

// @f4 0x142834180  bsshader/ImageSpaceEffectVatsTarget.cpp:146

extern uint8_t ImageSpaceEffectVatsTarget_UseOverrideColor;

void ImageSpaceEffectVatsTarget::ClearOverrideColor()
{
    ImageSpaceEffectVatsTarget_UseOverrideColor = 0;
}


// @f4 0x142834190  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ImageSpaceEffectVatsTarget_lambda_fdfb7d9b_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1428341a0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool ImageSpaceEffectVatsTarget_lambda_fdfb7d9b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x142834230  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ImageSpaceEffectVatsTarget_lambda_2c0e1d38_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ImageSpaceEffectVatsTarget_lambda_2c0e1d38_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ImageSpaceEffectVatsTarget_lambda_2c0e1d38_operator_call

// @f4 0x142834250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ImageSpaceEffectVatsTarget_lambda_2c0e1d38_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool ImageSpaceEffectVatsTarget_lambda_2c0e1d38_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_ImageSpaceEffectVatsTarget_lambda_2c0e1d38_helper_func_cdecl

// @f4 0x142834280
namespace ns_ImageSpaceEffectVatsTarget_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectVatsTarget_dtor(void*, int);

void* ImageSpaceEffectVatsTarget_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectVatsTarget_dtor(apArg1, apArg2);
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
}   // namespace ns_ImageSpaceEffectVatsTarget_scalar_deleting_dtor

// @f4 0x1428343b0  bsshader/ImageSpaceEffect.h:58
namespace ns_ImageSpaceEffect_Shutdown {
class ImageSpaceEffectVatsTarget {
public:
    virtual void Shutdown();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectVatsTarget::Shutdown()
{
}
}   // namespace ns_ImageSpaceEffect_Shutdown

// @f4 0x142b4bce0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectVatsTarget();

void init_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectVatsTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectVatsTarget);
}

// @f4 0x142c09420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectVatsTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectVatsTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectVatsTarget
