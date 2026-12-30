// Functions of bsshader/ImageSpaceEffectScalableAmbientObscurance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"
#include "shared/ImageSpaceEffectParam.h"
#include "types/MemoryManager.h"
#include "enums/BSGraphics.h"

// @f4 0x1428719a0  bsshader/ImageSpaceEffectScalableAmbientObscurance.cpp:35
namespace ns_ImageSpaceEffectScalableAmbientObscurance_ctor {
struct ImageSpaceEffectScalableAmbientObscurance
{
	void** pVtable;
	unsigned char bIsActive;
	char pad09[0xa7];
	unsigned int m_CurrentFrame;
	unsigned char EditorMode;
};
extern void* ImageSpaceEffectScalableAmbientObscurance_vftable[];
void ImageSpaceEffect_ctor(ImageSpaceEffectScalableAmbientObscurance* apThis);

ImageSpaceEffectScalableAmbientObscurance* ImageSpaceEffectScalableAmbientObscurance_ctor(ImageSpaceEffectScalableAmbientObscurance* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = ImageSpaceEffectScalableAmbientObscurance_vftable;
	apThis->bIsActive = 0;
	apThis->EditorMode = 0;
	apThis->m_CurrentFrame = 0;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscurance_ctor

// @f4 0x1428719e0  bsshader/ImageSpaceEffectScalableAmbientObscurance.cpp:43
namespace ns_ImageSpaceEffectScalableAmbientObscurance_dtor {
struct ImageSpaceEffectParam {
    virtual ~ImageSpaceEffectParam();
};

template <class T>
struct EffectPassArray {
    void* vtable;
    T** data;
    unsigned short capacity, extent, occupied, growBy;


    void setAt(unsigned short index, T* value) {
        if (index >= extent) {
            extent = index + 1;
            if (value) ++occupied;
        } else if (data[index]) {
            if (!value) --occupied;
        } else if (value) {
            ++occupied;
        }
        data[index] = value;
    }

};

struct ImageSpaceEffectScalableAmbientObscurance;
extern void ImageSpaceEffect_dtor(ImageSpaceEffectScalableAmbientObscurance*);

struct ImageSpaceEffectScalableAmbientObscurance {
    virtual ~ImageSpaceEffectScalableAmbientObscurance();
    bool isActive;
    bool paramsChanged;
    EffectPassArray<ImageSpaceEffect> effectList;
    EffectPassArray<ImageSpaceEffectParam> effectParamList;
};


// src: RTTI. Each owned pass releases its parameter block before the base effect is destroyed.
ImageSpaceEffectScalableAmbientObscurance::~ImageSpaceEffectScalableAmbientObscurance() {
    if (effectParamList.data[0]) {
        delete effectParamList.data[0];
        effectParamList.setAt(0, 0);
    }
    if (effectParamList.data[1]) {
        delete effectParamList.data[1];
        effectParamList.setAt(1, 0);
    }
    if (effectParamList.data[2]) {
        delete effectParamList.data[2];
        effectParamList.setAt(2, 0);
    }
    if (effectParamList.data[3]) {
        delete effectParamList.data[3];
        effectParamList.setAt(3, 0);
    }
    if (effectParamList.data[4]) {
        delete effectParamList.data[4];
        effectParamList.setAt(4, 0);
    }
    if (effectParamList.data[5]) {
        delete effectParamList.data[5];
        effectParamList.setAt(5, 0);
    }
    if (effectParamList.data[7]) {
        delete effectParamList.data[7];
        effectParamList.setAt(7, 0);
    }
    if (effectParamList.data[8]) {
        delete effectParamList.data[8];
        effectParamList.setAt(8, 0);
    }
    if (effectParamList.data[9]) {
        delete effectParamList.data[9];
        effectParamList.setAt(9, 0);
    }
    ImageSpaceEffect_dtor(this);
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscurance_dtor

// @f4 0x142871c70  bsshader/ImageSpaceEffectScalableAmbientObscurance.cpp:129
namespace ns_ImageSpaceEffectScalableAmbientObscurance_Setup {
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
struct ImageSpaceEffectScalableAmbientObscurance {
    char effectState[0x30];
    PassArray passes;
    RenderTargets targets;
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);

void ImageSpaceEffect_SetEffectCount(ImageSpaceEffectScalableAmbientObscurance*, unsigned passCount);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(RenderTargets*, unsigned count);
void ImageSpaceEffect_SetEffect(ImageSpaceEffectScalableAmbientObscurance*, unsigned index, ImageSpaceEffect& shader, ShaderPass* pass, unsigned flags);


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
void ImageSpaceEffect_SetTexture(ImageSpaceEffectScalableAmbientObscurance*,unsigned,ImageSpaceTexture*,unsigned);
void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture*,int);
void ImageSpaceTexture_SetTextureDepthBuffer(ImageSpaceTexture*,int);
void ImageSpaceTexture_SetClampMode(ImageSpaceTexture*,unsigned);
void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture*,unsigned);
void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffectScalableAmbientObscurance*,unsigned,unsigned,unsigned);
void ImageSpaceEffect_SetEffectInputs_4(ImageSpaceEffectScalableAmbientObscurance*,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned);
extern float fSAOIntensity_uValue_str,fSAORadius_uValue_str,fSAOBias_uValue_str;
extern float ImageSpaceEffectScalableAmbientObscurance_fIntensity,ImageSpaceEffectScalableAmbientObscurance_fRadius,ImageSpaceEffectScalableAmbientObscurance_fBias;
// Configure the render targets and connect the image-processing passes.
void ImageSpaceEffectScalableAmbientObscurance_Setup(ImageSpaceEffectScalableAmbientObscurance* effect, ImageSpaceManager* apManager) {
    ImageSpaceEffectScalableAmbientObscurance_fIntensity = fSAOIntensity_uValue_str;
    ImageSpaceEffectScalableAmbientObscurance_fRadius = fSAORadius_uValue_str;
    ImageSpaceEffectScalableAmbientObscurance_fBias = fSAOBias_uValue_str;
    ImageSpaceEffect_SetEffectCount(effect,10);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&effect->targets,14);
    {
        ImageSpaceEffect_SetTexture(effect,5,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[5];
        ImageSpaceTexture_SetTextureRenderTarget(target,40);
        ImageSpaceTexture_SetClampMode(target,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,6,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[6];
        ImageSpaceTexture_SetTextureRenderTarget(target,41);
        ImageSpaceTexture_SetClampMode(target,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,7,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[7];
        ImageSpaceTexture_SetTextureRenderTarget(target,42);
        ImageSpaceTexture_SetClampMode(target,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,8,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[8];
        ImageSpaceTexture_SetTextureRenderTarget(target,43);
        ImageSpaceTexture_SetClampMode(target,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,9,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[9];
        ImageSpaceTexture_SetTextureRenderTarget(target,44);
        ImageSpaceTexture_SetClampMode(target,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,10,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[10];
        ImageSpaceTexture_SetTextureRenderTarget(target,45);
        ImageSpaceTexture_SetClampMode(target,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,11,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[11];
        ImageSpaceTexture_SetTextureRenderTarget(target,52);
        ImageSpaceTexture_SetClampMode(target,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,12,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[12];
        ImageSpaceTexture_SetTextureRenderTarget(target,53);
        ImageSpaceTexture_SetClampMode(target,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,13,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[13];
        ImageSpaceTexture_SetTextureRenderTarget(target,54);
        ImageSpaceTexture_SetClampMode(target,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(target,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,2,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[2];
        ImageSpaceTexture_SetTextureDepthBuffer(target,1);
        ImageSpaceTexture_SetClampMode(target,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(effect,3,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[3];
        ImageSpaceTexture_SetTextureRenderTarget(target,27);
        ImageSpaceTexture_SetClampMode(target,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(effect,4,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* target = effect->targets.entries[4];
        ImageSpaceTexture_SetTextureRenderTarget(target,32);
        ImageSpaceTexture_SetClampMode(target,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->effects[176]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(0,pass);
        ImageSpaceEffect_SetEffectInputs(effect,0,2,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,0,*shader,pass,5);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->effects[177]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(1,pass);
        ImageSpaceEffect_SetEffectInputs(effect,1,6,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,1,*shader,pass,7);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->effects[177]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(2,pass);
        ImageSpaceEffect_SetEffectInputs(effect,2,7,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,2,*shader,pass,8);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->effects[177]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(3,pass);
        ImageSpaceEffect_SetEffectInputs(effect,3,8,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,3,*shader,pass,9);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->effects[177]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(4,pass);
        ImageSpaceEffect_SetEffectInputs(effect,4,9,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,4,*shader,pass,10);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->effects[178]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(5,pass);
        ImageSpaceEffect_SetEffectInputs_4(effect,5,5,3,12,4,BSGraphics::TEXTURE_FILTER_MODE_TRILERP,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,5,*shader,pass,11);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(6,pass);
        ImageSpaceEffect_SetEffectInputs_4(effect,6,5,3,11,4,BSGraphics::TEXTURE_FILTER_MODE_TRILERP,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,6,*shader,pass,12);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->effects[179]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(7,pass);
        ImageSpaceEffect_SetEffectInputs(effect,7,11,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,7,*shader,pass,13);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->effects[179]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(8,pass);
        ImageSpaceEffect_SetEffectInputs(effect,8,12,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,8,*shader,pass,13);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->effects[180]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(9,pass);
        ImageSpaceEffect_SetEffectInputs(effect,9,13,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,9,*shader,pass,0);
    }
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscurance_Setup

// @f4 0x142872da0  bsshader/ImageSpaceEffectScalableAmbientObscurance.cpp:329
namespace ns_ImageSpaceEffectScalableAmbientObscurance_UpdateParams {

class BSTriShape;
class ImageSpaceManager;
struct EffectDesc;
class ImageSpaceTexture;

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

class ImageSpaceEffectScalableAmbientObscurance : public ImageSpaceEffect {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam*);
    uint32_t mode;
};

struct CameraFrustum {
    float left, right, top, bottom, nearPlane, farPlane;
};
struct SceneCamera {
    uint8_t beforeFrustum[0x160];
    CameraFrustum frustum;
};
extern SceneCamera* BSShaderManager_spCamera;
extern uint32_t BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth, BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern float ImageSpaceEffectScalableAmbientObscurance_fRadius, ImageSpaceEffectScalableAmbientObscurance_fIntensity, ImageSpaceEffectScalableAmbientObscurance_fBias;

void ImageSpaceShaderParam_SetPixelConstant_2(ImageSpaceEffectParam*, int index, float x, float y, float z, float w);
float BSRandom_Float(float minimum, float maximum);

static inline void SetDimensions(ImageSpaceEffectParam* pass, int index, uint32_t width, uint32_t height)
{
    ImageSpaceShaderParam_SetPixelConstant_2(pass, index, float(width), float(height), 1.0f / width, 1.0f / height);
}

// src: ImageSpaceEffectScalableAmbientObscurance RTTI, UpdateParams virtual slot.
// Supply the depth reconstruction, mip dimensions, and projection constants to the AO passes.
bool ImageSpaceEffectScalableAmbientObscurance::UpdateParams(ImageSpaceEffectParam*)
{
    const CameraFrustum& frustum = BSShaderManager_spCamera->frustum;
    const float nearPlane = frustum.nearPlane, farPlane = frustum.farPlane;
    const uint32_t width = uint32_t(BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth * BSGraphics_gRenderTargetManager_fDynamicWidthRatio);
    const uint32_t height = uint32_t(BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight * BSGraphics_gRenderTargetManager_fDynamicHeightRatio);
    const uint32_t halfWidth = width >> 1, halfHeight = height >> 1;
    const uint32_t quarterWidth = width >> 2, quarterHeight = height >> 2;
    const uint32_t eighthWidth = width >> 3, eighthHeight = height >> 3;
    const uint32_t sixteenthWidth = width >> 4, sixteenthHeight = height >> 4;
    const float xScale = 2.0f / (frustum.right - frustum.left);
    const float yScale = 2.0f / (frustum.top - frustum.bottom);

    ImageSpaceEffectParam* pass = effectParamList.data[0];
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 0, farPlane * nearPlane, nearPlane - farPlane,
                  farPlane, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 1, float(width), float(height), 0, 0);
    SetDimensions(effectParamList.data[1], 0, halfWidth, halfHeight);
    SetDimensions(effectParamList.data[2], 0, quarterWidth, quarterHeight);
    SetDimensions(effectParamList.data[3], 0, eighthWidth, eighthHeight);
    SetDimensions(effectParamList.data[4], 0, sixteenthWidth, sixteenthHeight);

    const float angle = BSRandom_Float(0, 3.14159265358979323846f);
    pass = effectParamList.data[5 + (mode != 0)];
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 0, -2.0f / (float(width) * xScale), -2.0f / (float(height) * yScale),
                  1.0f / xScale, 1.0f / yScale);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 1, angle, ImageSpaceEffectScalableAmbientObscurance_fRadius, ImageSpaceEffectScalableAmbientObscurance_fBias, ImageSpaceEffectScalableAmbientObscurance_fIntensity);
    SetDimensions(pass, 2, width, height);
    SetDimensions(effectParamList.data[7 + (mode != 0)], 0, width, height);
    SetDimensions(effectParamList.data[9], 0, width, height);
    return true;
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscurance_UpdateParams

// @f4 0x142873190  bsshader/ImageSpaceEffectScalableAmbientObscurance.cpp:406
namespace ns_ImageSpaceEffectScalableAmbientObscurance_IsActive {
extern bool bSAOEnable_uValue_str;
struct ImageSpaceEffectScalableAmbientObscurance {
    char pad00[8];
    bool bIsActive;  // 08
};

// True when both the global flag at 0x1438c9b28 and the object's flag are set.
bool ImageSpaceEffectScalableAmbientObscurance_IsActive(const ImageSpaceEffectScalableAmbientObscurance* object)
{
    return bSAOEnable_uValue_str && object->bIsActive;
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscurance_IsActive

// @f4 0x142873570
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectScalableAmbientObscurance_dtor(void*, int);

void* ImageSpaceEffectScalableAmbientObscurance_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectScalableAmbientObscurance_dtor(apArg1, apArg2);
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
