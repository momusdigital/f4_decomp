// Functions of bsshader/ImageSpaceEffectHDR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdlib.h>
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/ImageSpaceEffectParam.h"
#include "types/MemoryManager.h"
#include "types/BSTriShape.h"
#include "types/ImageSpaceTexture.h"

// @f4 0x1428689f0  bsshader/ImageSpaceEffectHDR.cpp:97
namespace ns_ImageSpaceEffectHDR_ctor {
extern "C" void ImageSpaceEffect_ctor(void* self);
extern "C" void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void* self, int mode);
extern "C" void* ImageSpaceEffectHDR_vftable;
extern "C" uint8_t bHDRinCS_uValue_str;

struct ImageSpaceEffectHDR {
    void* vtable;
    uint8_t flag08;
    uint8_t unk09[0x37];
    uint8_t unk40[0x10];
};

extern "C" ImageSpaceEffectHDR* ImageSpaceEffectHDR_ctor(ImageSpaceEffectHDR* self)
{
    ImageSpaceEffect_ctor(self);
    self->vtable = &ImageSpaceEffectHDR_vftable;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&self->unk40, 3);
    self->flag08 = (bHDRinCS_uValue_str == 0) ? 1 : 0;
    return self;
}
}   // namespace ns_ImageSpaceEffectHDR_ctor

// @f4 0x142868a40  bsshader/ImageSpaceEffectHDR.cpp:103
namespace ns_ImageSpaceEffectHDR_dtor {
extern "C" void ImageSpaceEffect_dtor(void* self);
extern "C" void* ImageSpaceEffectHDR_vftable;

struct ImageSpaceEffectHDR {
    void* vtable;
    uint8_t unk08[0x28];
    void** pEffectParamList_m_pBase;
    uint16_t pEffectParamList_m_usMaxSize;
    uint16_t pEffectParamList_m_usSize;
    uint16_t pEffectParamList_m_usESize;
};

extern "C" void ImageSpaceEffectHDR_dtor(ImageSpaceEffectHDR* self)
{
    self->vtable = &ImageSpaceEffectHDR_vftable;
    uint32_t esi = 0;
    uint32_t edi = 0;
    do {
        void** arr = self->pEffectParamList_m_pBase;
        void* rcx = arr[edi];
        if (rcx != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            uint16_t ax = self->pEffectParamList_m_usSize;
            if (esi >= ax) {
                self->pEffectParamList_m_usSize = static_cast<uint16_t>(esi + 1);
            } else {
                void** arr2 = self->pEffectParamList_m_pBase;
                if (arr2[edi] != nullptr) {
                    self->pEffectParamList_m_usESize = static_cast<uint16_t>(self->pEffectParamList_m_usESize - 1);
                }
            }
            void** arr3 = self->pEffectParamList_m_pBase;
            arr3[edi] = nullptr;
        }
        ++esi;
        ++edi;
    } while (esi < 9);
    ImageSpaceEffect_dtor(self);
}
}   // namespace ns_ImageSpaceEffectHDR_dtor

// @f4 0x142868af0  bsshader/ImageSpaceEffectHDR.cpp:115
namespace ns_ImageSpaceEffectHDR_Setup {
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
    char effectState[0xa0];
    bool enabled;
    char textureState[0x2f];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageSpaceManager {
    char managerState[0x18];
    ImageSpaceEffect** pEffectList_m_pBase;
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
struct RenderTargets {
    const void* dispatch;
    void** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageSpaceEffectHDR {
    char effectState[0x30];
    PassArray passes;
    RenderTargets pTextures;
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_SetBlurClearMode(ShaderPass*);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);
void ImageSpaceShaderParam_SetPixelConstant_3(ShaderPass*, unsigned slot, const float* constants, unsigned size);
void ImageSpaceEffect_SetEffectCount(ImageSpaceEffectHDR*, unsigned passCount);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(RenderTargets*, unsigned count);
void ImageSpaceEffect_SetEffect(ImageSpaceEffectHDR*, unsigned index, ImageSpaceEffect& shader, ShaderPass* pass, unsigned flags);
extern const float fDownSample1024[];
extern const float fDownSample1024NoFiltering[];

static inline ShaderPass* NewShaderPass() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}

void ImageSpaceEffectHDR_Setup(ImageSpaceEffectHDR* effect, ImageSpaceManager* apManager)
{
    ImageSpaceEffect_SetEffectCount(effect, 9);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&effect->pTextures, 3);
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageSpaceEffect* const& base = apManager->pEffectList_m_pBase[102];
        ImageShader* shader = static_cast<ImageShader*>(base);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        ImageSpaceShaderParam_SetPixelConstant_3(pass, 2, fDownSample1024, 64);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 4, *shader, pass, 0);
        effect->passes.SetAt(4, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[104]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        ImageSpaceShaderParam_SetPixelConstant_3(pass, 2, fDownSample1024, 64);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 5, *shader, pass, 0);
        effect->passes.SetAt(5, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[103]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        ImageSpaceShaderParam_SetPixelConstant_3(pass, 2, fDownSample1024NoFiltering, 256);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 6, *shader, pass, 0);
        effect->passes.SetAt(6, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[108]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        ImageSpaceShaderParam_SetPixelConstant_3(pass, 3, fDownSample1024NoFiltering, 256);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 8, *shader, pass, 0);
        effect->passes.SetAt(8, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[99]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = true;
        ImageSpaceEffect_SetEffect(effect, 2, *shader, pass, 0);
        effect->passes.SetAt(2, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[100]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = true;
        ImageSpaceEffect_SetEffect(effect, 3, *shader, pass, 0);
        effect->passes.SetAt(3, pass);
    }
}
}   // namespace ns_ImageSpaceEffectHDR_Setup

// @f4 0x142869a30  bsshader/ImageSpaceEffectHDR.cpp:416
extern "C" {
    void ImageSpaceTexture_ClearTexture(void* param_rcx);
}

extern "C" {
    extern int32_t ImageSpaceEffectHDR_spAdaptedLight_iRenderTarget;
    extern uint8_t ImageSpaceEffectHDR_spAdaptedLight;
    extern uint8_t ImageSpaceEffectHDR_bClearAdaptedLight;
}

void ImageSpaceEffectHDR_ClearAdaptedLight()
{
    if (ImageSpaceEffectHDR_spAdaptedLight_iRenderTarget >= 0)
    {
        ImageSpaceTexture_ClearTexture(&ImageSpaceEffectHDR_spAdaptedLight);
    }

    ImageSpaceEffectHDR_bClearAdaptedLight = 0;
}

// @f4 0x142869a60  bsshader/ImageSpaceEffectHDR.cpp:426
namespace ns_ImageSpaceEffectHDR_UpdateParams {
class ImageSpaceManager;
struct EffectDesc;

// src: CommonLibF4 ImageSpaceEffect interface and array layout.
template<class T>
struct EffectArray {
    void* vtable;
    T* data;
    uint16_t capacity, end, size, growBy;
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    virtual void Dispatch(ImageSpaceEffectParam*, bool, uint32_t, EffectDesc*);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
    virtual void Shutdown();
    virtual void BorrowTextures(ImageSpaceEffectParam*);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam(uint32_t);
    virtual bool IsActive();
    virtual bool UpdateParams(ImageSpaceEffectParam*);

    bool isActive, paramsChanged;
    EffectArray<ImageSpaceEffect*> effectList;
    EffectArray<ImageSpaceEffectParam*> effectParamList;
    EffectArray<ImageSpaceTexture*> textures;
    EffectArray<ImageSpaceTexture*> vsTextures;
    EffectArray<void*> effectInputs;
    EffectArray<int32_t*> effectOutput;
    bool isComputeShader;
    uint32_t nbOutput;
    bool useDynamicResolution;
};

class ImageSpaceEffectHDR : public ImageSpaceEffect {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam*);
};

struct ImageSpaceData {
    float eyeAdaptSpeed, bloomBlurRadius, bloomThreshold, bloomScale;
    float receiveBloomThreshold, white, sunlightScale, skyScale, eyeAdaptStrength;
};
struct CinematicSettings { float saturation, brightness, contrast; };
struct ImageSpaceModData { float amount, r, g, b; };
class ImageSpaceManager {
public:
    uint8_t managerState[0x80];
    ImageSpaceData hdr;
    CinematicSettings cinematic;
    ImageSpaceModData tint;
    float depthOfField[6];
    ImageSpaceModData fade;
};
struct ImageSpaceTextureState {
    uint8_t state[0x10];
    int target;
};

extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern bool ImageSpaceEffectHDR_bEditor, ImageSpaceEffectHDR_bClearAdaptedLight;
extern ImageSpaceTextureState ImageSpaceEffectHDR_spAdaptedLight;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, BSShaderManager_St_fTimerValues_1;
void ImageSpaceTexture_ClearTexture(ImageSpaceTextureState*);
void ImageSpaceShaderParam_SetPixelConstant_2(ImageSpaceEffectParam*, int index, float x, float y, float z, float w);
void ImageSpaceShaderParam_SetBlurClearMode(ImageSpaceEffectParam*);

// src: ImageSpaceEffectHDR RTTI, UpdateParams virtual slot and CommonLibF4 image-space settings.
bool ImageSpaceEffectHDR::UpdateParams(ImageSpaceEffectParam*)
{
    if (ImageSpaceEffectHDR_bEditor) {
        if (ImageSpaceEffectHDR_spAdaptedLight.target >= 0)
            ImageSpaceTexture_ClearTexture(&ImageSpaceEffectHDR_spAdaptedLight);
        ImageSpaceEffectHDR_bClearAdaptedLight = false;
    }

    const ImageSpaceManager& settings = *ImageSpaceManager_pInstance;
    float saturation = settings.cinematic.saturation;
    float brightness = settings.cinematic.brightness;
    float contrast = settings.cinematic.contrast;
    float tintAmount = settings.tint.amount;
    float red = settings.tint.r, green = settings.tint.g, blue = settings.tint.b;
    float fadeAmount = settings.fade.amount;
    float fadeRed = settings.fade.r, fadeGreen = settings.fade.g, fadeBlue = settings.fade.b;

    float blur = settings.hdr.bloomBlurRadius;
    float threshold = settings.hdr.receiveBloomThreshold;
    float white = settings.hdr.white;
    float strength = settings.hdr.eyeAdaptStrength;
    if (blur > 1.0f)
        blur = 0.02f;
    ImageSpaceEffectParam* pass;
    if (fadeAmount > 0.0f) {
        pass = effectParamList.data[3];
        ImageSpaceShaderParam_SetPixelConstant_2(pass, 4, fadeRed, fadeGreen, fadeBlue, fadeAmount);
    } else {
        pass = effectParamList.data[2];
    }
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 0, threshold, white, strength, blur);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 1, saturation, 0.0f, contrast, brightness);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 2, red, green, blue, tintAmount);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 3, BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, 1.0f / BSGraphics_gRenderTargetManager_fDynamicWidthRatio, 1.0f / BSGraphics_gRenderTargetManager_fDynamicHeightRatio);

    ImageSpaceEffectParam* adapt = effectParamList.data[8];
    float frameTime = BSShaderManager_St_fTimerValues_1;
    ImageSpaceShaderParam_SetBlurClearMode(adapt);
    float fraction = 1.0f - powf(1.0f - ImageSpaceManager_pInstance->hdr.eyeAdaptSpeed * 0.01f, frameTime * 30.0f);
    ImageSpaceShaderParam_SetPixelConstant_2(adapt, 1, 0.0f, 0.0f, fraction, fraction);
    return true;
}
}   // namespace ns_ImageSpaceEffectHDR_UpdateParams

// @f4 0x142869d20
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectHDR_dtor(void*, int);

void* ImageSpaceEffectHDR_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectHDR_dtor(apArg1, apArg2);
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

// @f4 0x142869d80  bsshader/ImageSpaceTexture.h:96
namespace ns_ImageSpaceTexture_AcquireTarget {
struct ImageSpaceTexture;

struct ImageSpaceTexture
{
	char pad00[0x10];
	unsigned int iRenderTarget;
	unsigned int iDepthBuffer;
	unsigned int iStencilBuffer;
	char pad1c[0x8];
	unsigned char AcquiredTarget;
    void AcquireTarget();
};

extern char BSGraphics_gRenderTargetManager[];
unsigned char BSGraphics_RenderTargetManager_QIsAcquiredRenderTarget(void*, unsigned int);
void BSGraphics_RenderTargetManager_AcquireRenderTarget(void*, unsigned int);
unsigned char BSGraphics_RenderTargetManager_QIsAcquiredDepthStencil(void*, unsigned int);
void BSGraphics_RenderTargetManager_AcquireDepthStencil(void*, unsigned int);

void ImageSpaceTexture::AcquireTarget()
{
	unsigned int u102 = iRenderTarget;
	if ((int)u102 >= 0)
	{
	unsigned char isAcquiredRenderTarget = BSGraphics_RenderTargetManager_QIsAcquiredRenderTarget(BSGraphics_gRenderTargetManager, u102);
	unsigned char v1 = !(unsigned char)isAcquiredRenderTarget;
	AcquiredTarget = v1;
	if (!v1)
	{
	return;
	}
	BSGraphics_RenderTargetManager_AcquireRenderTarget(BSGraphics_gRenderTargetManager, iRenderTarget);
	return;
	}
	unsigned int u142 = iDepthBuffer;
	if ((int)u142 >= 0)
	{
	unsigned char isAcquiredDepthStencil = BSGraphics_RenderTargetManager_QIsAcquiredDepthStencil(BSGraphics_gRenderTargetManager, u142);
	unsigned char v3 = !(unsigned char)isAcquiredDepthStencil;
	AcquiredTarget = v3;
	if (!v3)
	{
	return;
	}
	BSGraphics_RenderTargetManager_AcquireDepthStencil(BSGraphics_gRenderTargetManager, iDepthBuffer);
	return;
	}
	unsigned int u182 = iStencilBuffer;
	if ((int)u182 >= 0)
	{
	unsigned char isAcquiredDepthStencil2 = BSGraphics_RenderTargetManager_QIsAcquiredDepthStencil(BSGraphics_gRenderTargetManager, u182);
	unsigned char v5 = !(unsigned char)isAcquiredDepthStencil2;
	AcquiredTarget = v5;
	if (v5)
	{
	BSGraphics_RenderTargetManager_AcquireDepthStencil(BSGraphics_gRenderTargetManager, iStencilBuffer);
	return;
	}
	}
}
}   // namespace ns_ImageSpaceTexture_AcquireTarget

// @f4 0x142869e60  bsshader/ImageSpaceTexture.h:127
namespace ns_ImageSpaceTexture_ReleaseTarget {
extern "C" void BSGraphics_RenderTargetManager_ReleaseRenderTarget(void* self, int value);
extern "C" void BSGraphics_RenderTargetManager_ReleaseDepthStencil(void* self, int value);
extern "C" char BSGraphics_gRenderTargetManager;


extern "C" void ImageSpaceTexture_ReleaseTarget(ImageSpaceTexture* self)
{
    if (self->AcquiredTarget != 0) {
        if (self->iRenderTarget >= 0) {
            BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, self->iRenderTarget);
            self->AcquiredTarget = 0;
            return;
        }
        if (self->iDepthBuffer >= 0) {
            BSGraphics_RenderTargetManager_ReleaseDepthStencil(&BSGraphics_gRenderTargetManager, self->iDepthBuffer);
            self->AcquiredTarget = 0;
            return;
        }
        if (self->iStencilBuffer >= 0) {
            BSGraphics_RenderTargetManager_ReleaseDepthStencil(&BSGraphics_gRenderTargetManager, self->iStencilBuffer);
            self->AcquiredTarget = 0;
            return;
        }
    }
    self->AcquiredTarget = 0;
}
}   // namespace ns_ImageSpaceTexture_ReleaseTarget

// @f4 0x142869ec0  bsshader/ImageSpaceEffectHDR.h:63
extern "C" {
    void ImageSpaceTexture_ClearTexture(void* param_rcx);
}

extern "C" {
    extern int32_t ImageSpaceEffectHDR_spAdaptedLight_iRenderTarget;
    extern uint8_t ImageSpaceEffectHDR_spAdaptedLight;
    extern uint8_t ImageSpaceEffectHDR_bClearAdaptedLight;
}

void ImageSpaceEffectHDR_Shutdown()
{
    if (ImageSpaceEffectHDR_spAdaptedLight_iRenderTarget >= 0)
    {
        ImageSpaceTexture_ClearTexture(&ImageSpaceEffectHDR_spAdaptedLight);
    }

    ImageSpaceEffectHDR_bClearAdaptedLight = 0;
}

// @f4 0x142b4cf90  bsshader/ImageSpaceEffectHDR.cpp:25
void atexit_atonexit(void (*)());
void atexit_ImageSpaceEffectHDR_spAdaptedLight();

void init_ImageSpaceEffectHDR_spAdaptedLight()
{
    atexit_atonexit(atexit_ImageSpaceEffectHDR_spAdaptedLight);
}

// @f4 0x142c0a260
namespace ns_atexit_ImageSpaceEffectHDR_spAdaptedLight {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ImageSpaceEffectHDR_spAdaptedLight;
void ImageSpaceTexture_dtor(void *object);

void atexit_ImageSpaceEffectHDR_spAdaptedLight() { ImageSpaceTexture_dtor(&ImageSpaceEffectHDR_spAdaptedLight); }
}   // namespace ns_atexit_ImageSpaceEffectHDR_spAdaptedLight
