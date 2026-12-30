// Functions of bsshader/ImageSpaceEffectAmbientOcclusion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>
#include "shared/HandleOwner.h"
#include "types/MemoryManager.h"
#include "enums/BSGraphics.h"

// @f4 0x142869ef0  bsshader/ImageSpaceEffectAmbientOcclusion.cpp:82
// Stand-in for ImageSpaceEffect (src: RTTI); its constructor is ImageSpaceEffect_ctor.
class ImageSpaceEffect_ctor_
{
public:
    ImageSpaceEffect_ctor_();
    virtual ~ImageSpaceEffect_ctor_();

    bool isActive;          // 0x08
};

// src: RTTI (class name)
class ImageSpaceEffectAmbientOcclusion : public ImageSpaceEffect_ctor_
{
public:
    ImageSpaceEffectAmbientOcclusion();
    virtual ~ImageSpaceEffectAmbientOcclusion();
};

// Starts inactive.
ImageSpaceEffectAmbientOcclusion::ImageSpaceEffectAmbientOcclusion()
{
    isActive = false;
}

// @f4 0x142869f20  bsshader/ImageSpaceEffectAmbientOcclusion.cpp:88
// An object held in an image space effect's array, deleted through its virtual destructor.  src: reasoned
class ImageSpaceEffectItem {
public:
    virtual ~ImageSpaceEffectItem();
};

// NiTArray<ImageSpaceEffectItem*> (Gamebryo array: base, max size, size, used size, grow-by).  src: reasoned (layout)
struct ImageSpaceEffectItemArray {
    void SetAt(uint16_t index, ImageSpaceEffectItem* element)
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
    ImageSpaceEffectItem** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// ImageSpaceEffectAmbientOcclusion over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectAmbientOcclusion_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectAmbientOcclusion (src: RTTI)
extern const void* const ImageSpaceEffectAmbientOcclusion_vftable[];
// ImageSpaceEffect destructor
void ImageSpaceEffect_dtor(void* effect);

// src: RTTI (ImageSpaceEffectAmbientOcclusion vtable): its destructor
void DestroyImageSpaceEffectAmbientOcclusion(ImageSpaceEffectAmbientOcclusion_Object* effect)
{
    effect->vtable = ImageSpaceEffectAmbientOcclusion_vftable;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    ImageSpaceEffect_dtor(effect);
}

// @f4 0x142869f90  bsshader/ImageSpaceEffectAmbientOcclusion.cpp:98
namespace ns_ImageSpaceEffectAmbientOcclusion_Setup {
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
struct ImageSpaceEffectAmbientOcclusion {
    char effectState[0x30];
    PassArray passes;
    RenderTargets targets;
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);

void ImageSpaceEffect_SetEffectCount(ImageSpaceEffectAmbientOcclusion*, unsigned passCount);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(RenderTargets*, unsigned count);
void ImageSpaceEffect_SetEffect(ImageSpaceEffectAmbientOcclusion*, unsigned index, ImageSpaceEffect& shader, ShaderPass* pass, unsigned flags);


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
void ImageSpaceEffect_SetTexture(ImageSpaceEffectAmbientOcclusion*,unsigned,ImageSpaceTexture*,unsigned);
void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture*,int);
void ImageSpaceTexture_SetTextureDepthBuffer(ImageSpaceTexture*,int);
void ImageSpaceTexture_SetClampMode(ImageSpaceTexture*,unsigned);
void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture*,unsigned);

void ComputeKernel(float radius);
void ImageSpaceEffect_SetEffectInputs_3(ImageSpaceEffectAmbientOcclusion*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void ImageSpaceEffect_SetEffectInputs_2(ImageSpaceEffectAmbientOcclusion*, unsigned, unsigned, unsigned, unsigned, unsigned);
extern float fAOLightingStrength_uValue_str, fAORadius_uValue_str, fAOBlurSigma_uValue_str;
extern float ImageSpaceEffectAmbientOcclusion_fLightingStrength, ImageSpaceEffectAmbientOcclusion_fRadius, ImageSpaceEffectAmbientOcclusion_fBlurSigma;

void ImageSpaceEffectAmbientOcclusion_Setup(ImageSpaceEffectAmbientOcclusion* effect, ImageSpaceManager* apManager) {
    ComputeKernel(fAOBlurSigma_uValue_str);
    ImageSpaceEffectAmbientOcclusion_fLightingStrength = fAOLightingStrength_uValue_str;
    ImageSpaceEffectAmbientOcclusion_fRadius = fAORadius_uValue_str;
    ImageSpaceEffectAmbientOcclusion_fBlurSigma = fAOBlurSigma_uValue_str;
    ImageSpaceEffect_SetEffectCount(effect, 4);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&effect->targets, 7);
    {
        ImageSpaceEffect_SetTexture(effect, 3, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[3];
        ImageSpaceTexture_SetTextureRenderTarget(target, 38);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 4, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[4];
        ImageSpaceTexture_SetTextureRenderTarget(target, 37);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 5, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[5];
        ImageSpaceTexture_SetTextureRenderTarget(target, 62);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target, BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 2, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[2];
        ImageSpaceTexture_SetTextureDepthBuffer(target, 1);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 6, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[6];
        ImageSpaceTexture_SetTextureRenderTarget(target, 27);
        ImageSpaceTexture_SetClampMode(target, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    ImageShader* shader;
    ShaderPass* pass;
    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(apManager->effects[165]);
    shader->enabled = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(0, pass);
    ImageSpaceEffect_SetEffectInputs_3(effect, 0, 1, 2, 6, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect, 0, *shader, pass, 3);
    shader = static_cast<ImageShader*>(apManager->effects[72]);
    shader->enabled = true;
    pass = NewShaderPass();
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(1, pass);
    ImageSpaceEffect_SetEffectInputs_2(effect, 1, 3, 2, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect, 1, *shader, pass, 4);
    shader = static_cast<ImageShader*>(apManager->effects[166]);
    shader->enabled = true;
    pass = NewShaderPass();
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(2, pass);
    ImageSpaceEffect_SetEffectInputs_3(effect, 2, 4, 2, 6, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect, 2, *shader, pass, 5);
    pass = NewShaderPass();
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(3, pass);
    ImageSpaceEffect_SetEffectInputs_3(effect, 3, 5, 2, 6, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect, 3, *shader, pass, 0);
}
}   // namespace ns_ImageSpaceEffectAmbientOcclusion_Setup

// @f4 0x14286a720  bsshader/ImageSpaceEffectAmbientOcclusion.cpp:171
namespace ns_ImageSpaceEffectAmbientOcclusion_UpdateParams {
struct Camera {
    char transformAndFrustum[0x170];
    float nearPlane, farPlane;
};
struct TargetInfo {
    uint32_t width, height;
    uint32_t renderProperties[6];
};
struct TextureBinding;
struct ConstantBuffer;
struct ImageSpaceEffectAmbientOcclusion {
    char effectState[0x30];
    ConstantBuffer** pEffectParamList_m_pBase;
    void* resources;
    void* renderTargets;
    TextureBinding** pTextures_m_pBase;
};
extern Camera* BSShaderManager_spCamera;
extern bool ImageSpaceEffectAmbientOcclusion_bBlurEnabled;
extern TargetInfo BSGraphics_gRenderTargetManager[];
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern uint32_t BSGraphics_gRenderTargetManager_pRenderTargetDataA_38_uiWidth, BSGraphics_gRenderTargetManager_pRenderTargetDataA_38_uiHeight;
extern float ImageSpaceEffectAmbientOcclusion_fRadius;
extern uint32_t BlurKernel_iSize;
extern const float* BlurKernel;
void ImageSpaceTexture_SetFilterMode(TextureBinding* texture, uint32_t mode);
int32_t ImageSpaceTexture_GetRenderTarget(TextureBinding* texture);
void ImageSpaceShaderParam_SetPixelConstant_2(ConstantBuffer* constants, uint32_t slot, float x, float y, float z, float w);
void ImageSpaceShaderParam_SetPixelConstant_3(ConstantBuffer* constants, uint32_t slot, const float* data, uint32_t size);

bool ImageSpaceEffectAmbientOcclusion_UpdateParams(ImageSpaceEffectAmbientOcclusion* effect) {
    const float nearPlane = BSShaderManager_spCamera->nearPlane;
    const float farPlane = BSShaderManager_spCamera->farPlane;
    const float depthRange = farPlane - nearPlane;
    const float depthProduct = farPlane * nearPlane;
    ImageSpaceTexture_SetFilterMode(effect->pTextures_m_pBase[3], ImageSpaceEffectAmbientOcclusion_bBlurEnabled ? 1 : 0);
    ImageSpaceTexture_SetFilterMode(effect->pTextures_m_pBase[4], ImageSpaceEffectAmbientOcclusion_bBlurEnabled ? 1 : 0);
    ImageSpaceTexture_SetFilterMode(effect->pTextures_m_pBase[5], ImageSpaceEffectAmbientOcclusion_bBlurEnabled ? 1 : 0);
    ImageSpaceShaderParam_SetPixelConstant_2(effect->pEffectParamList_m_pBase[0], 1, -100000000.0f, nearPlane, depthRange, depthProduct);

    ConstantBuffer* pass = effect->pEffectParamList_m_pBase[0];
    const int32_t targetIndex = ImageSpaceTexture_GetRenderTarget(effect->pTextures_m_pBase[0]);
    const float width = static_cast<float>(static_cast<uint32_t>(BSGraphics_gRenderTargetManager[targetIndex].width * BSGraphics_gRenderTargetManager_fDynamicWidthRatio));
    const float height = static_cast<float>(static_cast<uint32_t>(BSGraphics_gRenderTargetManager[targetIndex].height * BSGraphics_gRenderTargetManager_fDynamicHeightRatio));
    const float texelWidth = 1.0f / width, texelHeight = 1.0f / height;
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 0, texelWidth, texelHeight, width, height);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 2, ImageSpaceEffectAmbientOcclusion_fRadius, 0, 0, 0);
    const float inverseWidth = 1.0f / BSGraphics_gRenderTargetManager_pRenderTargetDataA_38_uiWidth;
    const float inverseHeight = 1.0f / BSGraphics_gRenderTargetManager_pRenderTargetDataA_38_uiHeight;
    float unitWeight = 1.0f;
    pass = effect->pEffectParamList_m_pBase[2];
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 0, texelWidth, texelHeight, inverseWidth, inverseHeight);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 1, -100000000.0f, nearPlane, depthRange, depthProduct);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 2, 1, 0, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 3, static_cast<float>(BlurKernel_iSize), 0, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_3(pass, 4, BlurKernel, BlurKernel_iSize * sizeof(float));
    if (ImageSpaceEffectAmbientOcclusion_bBlurEnabled) {
        ImageSpaceShaderParam_SetPixelConstant_2(pass, 3, static_cast<float>(BlurKernel_iSize), 0, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_3(pass, 4, BlurKernel, BlurKernel_iSize * sizeof(float));
    } else {
        ImageSpaceShaderParam_SetPixelConstant_2(pass, 3, 1, 0, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_3(pass, 4, &unitWeight, sizeof(unitWeight));
    }
    pass = effect->pEffectParamList_m_pBase[3];
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 0, texelWidth, texelHeight, inverseWidth, inverseHeight);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 1, -100000000.0f, nearPlane, depthRange, depthProduct);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 2, 0, 1, 0, 0);
    if (ImageSpaceEffectAmbientOcclusion_bBlurEnabled) {
        ImageSpaceShaderParam_SetPixelConstant_2(pass, 3, static_cast<float>(BlurKernel_iSize), 0, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_3(pass, 4, BlurKernel, BlurKernel_iSize * sizeof(float));
    } else {
        ImageSpaceShaderParam_SetPixelConstant_2(pass, 3, 1, 0, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_3(pass, 4, &unitWeight, sizeof(unitWeight));
    }
    return true;
}
}   // namespace ns_ImageSpaceEffectAmbientOcclusion_UpdateParams

// @f4 0x14286ab50  bsshader/ImageSpaceEffectAmbientOcclusion.cpp:264
namespace ns_ImageSpaceEffectAmbientOcclusion_SetBlurSigma {
extern "C" bool ComputeKernel();
extern "C" float ImageSpaceEffectAmbientOcclusion_fBlurSigma;

extern "C" bool ImageSpaceEffectAmbientOcclusion_SetBlurSigma(float afValue)
{
    float saved = ImageSpaceEffectAmbientOcclusion_fBlurSigma;
    ImageSpaceEffectAmbientOcclusion_fBlurSigma = afValue;
    if (!ComputeKernel()) {
        ImageSpaceEffectAmbientOcclusion_fBlurSigma = saved;
        return false;
    }
    return true;
}
}   // namespace ns_ImageSpaceEffectAmbientOcclusion_SetBlurSigma

// @f4 0x14286aee0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ImageSpaceEffectAmbientOcclusion_lambda_8799afb7_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ImageSpaceEffectAmbientOcclusion_lambda_8799afb7_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ImageSpaceEffectAmbientOcclusion_lambda_8799afb7_operator_call

// @f4 0x14286af70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ImageSpaceEffectAmbientOcclusion_lambda_d3cb5cbc_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ImageSpaceEffectAmbientOcclusion_lambda_d3cb5cbc_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ImageSpaceEffectAmbientOcclusion_lambda_d3cb5cbc_operator_call

// @f4 0x14286af90  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool ImageSpaceEffectAmbientOcclusion_lambda_d3cb5cbc_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x14286afc0
namespace ns_ImageSpaceEffectAmbientOcclusion_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectAmbientOcclusion_dtor(void*, int);

void* ImageSpaceEffectAmbientOcclusion_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectAmbientOcclusion_dtor(apArg1, apArg2);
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
}   // namespace ns_ImageSpaceEffectAmbientOcclusion_scalar_deleting_dtor

// @f4 0x142b4d010  bsshader/ImageSpaceEffectAmbientOcclusion.cpp:33
namespace ns_init_BlurKernel {
extern unsigned char BlurKernel[];
extern unsigned char BlurKernel_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BlurKernel();

void init_BlurKernel()
{
    BSTArrayHeapAllocator_ctor(BlurKernel);
    BSTArrayBase_ctor(BlurKernel_iSize);
    atexit_atonexit(atexit_BlurKernel);
}
}   // namespace ns_init_BlurKernel

// @f4 0x142c0a2c0
namespace ns_atexit_BlurKernel {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BlurKernel;
void BSTArray_float_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BlurKernel()
{
    if (BlurKernel.heap.data) {
        BSTArray_float_BSTArrayHeapAllocator_DestructItems(&BlurKernel, 0, BlurKernel.base.size);
        BlurKernel.heap.Deallocate();
        BlurKernel.base.size = 0;
    }
    BSTArrayBase_dtor(&BlurKernel.base);
    BSTArrayHeapAllocator_dtor(&BlurKernel.heap);
}
}   // namespace ns_atexit_BlurKernel
