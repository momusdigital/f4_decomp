// Functions of bsshader/ImageSpaceEffectDepthOfFieldSplitScreen in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiTPrimitiveArray.h"
#include "shared/Texture.h"
#include "shared/ImageSpaceEffectParam.h"
#include "shared/Shader.h"
#include "fields/ImageSpaceEffectDepthOfFieldSplitScreen.h"
#include "types/ImageSpaceTexture.h"
#include "enums/BSGraphics.h"

// @f4 0x1428d1810  bsshader/ImageSpaceEffectDepthOfFieldSplitScreen.cpp:50
namespace ns_ImageSpaceEffectDepthOfFieldSplitScreen_dtor {
struct Object;
struct Object2;
struct ImageSpaceEffectParam;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0;
    uint8_t pad8[0x28];
    Object2* m30;
    uint8_t pad38[0x2];
    unsigned short m3a;
    unsigned short m3c;
    uint8_t pad3e[0x72];
    void* mb0;
    void* mb8;
    uint8_t padc0[0x8];
    unsigned char mc8;
    uint8_t padc9[0xc7];
    unsigned char m190;
    uint8_t pad191[0x27];
    unsigned char m1b8;
};

struct Object2
{
    Object7* m0;
    Object5* m8;
    Object6* m10;
    ImageSpaceEffectParam* m18;
    Object4* m20;
};

struct ImageSpaceEffectParam
{
    virtual void vf0(int);
};

struct Object4
{
    virtual void vf0(int);
};

struct Object5
{
    virtual void vf0(int);
};

struct Object6
{
    virtual void vf0(int);
};

struct Object7
{
    virtual void vf0(int);
};

extern unsigned char NiTArray_bool_NiTMallocInterface_bool_vftable[];
extern unsigned char ImageSpaceEffectDepthOfFieldSplitScreen_vftable[];
void NiFree_NiMemoryDefines(void*);
void ImageSpaceTexture_dtor(void*);
void ImageSpaceEffect_dtor(void*);

void ImageSpaceEffectDepthOfFieldSplitScreen_dtor(Object* apArg1)
{
    apArg1->m0 = ImageSpaceEffectDepthOfFieldSplitScreen_vftable;
    if (apArg1->m30->m18 != 0)
    {
        apArg1->m30->m18->vf0(4 - 3);
        if (((unsigned short)(4 - 1)) >= apArg1->m3a)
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
    if (apArg1->m30->m20 != 0)
    {
        apArg1->m30->m20->vf0(4 - 3);
        if (4 >= apArg1->m3a)
        {
            apArg1->m3a = 5;
        }
        else
        {
            if (apArg1->m30->m20 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m20 = 0;
    }
    if (apArg1->m30->m8 != 0)
    {
        apArg1->m30->m8->vf0(4 - 3);
        if (((unsigned short)(4 - 3)) >= apArg1->m3a)
        {
            apArg1->m3a = 2;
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
    if (apArg1->m30->m10 != 0)
    {
        apArg1->m30->m10->vf0(4 - 3);
        if (2 >= apArg1->m3a)
        {
            apArg1->m3a = 4 - 1;
        }
        else
        {
            if (apArg1->m30->m10 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m10 = 0;
    }
    if (apArg1->m30->m0 != 0)
    {
        apArg1->m30->m0->vf0(4 - 3);
        if (0 >= apArg1->m3a)
        {
            apArg1->m3a = 4 - 3;
        }
        else
        {
            if (apArg1->m30->m0 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m0 = 0;
    }
    void* cur = &apArg1->m1b8;
    int cur2 = 4;
    do
    {
        cur = (uint8_t*)cur - 0x28;
        ImageSpaceTexture_dtor(cur);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    ImageSpaceTexture_dtor(&apArg1->mc8);
    void* value13 = apArg1->mb8;
    apArg1->mb0 = NiTArray_bool_NiTMallocInterface_bool_vftable;
    NiFree_NiMemoryDefines(value13);
    ImageSpaceEffect_dtor(apArg1);
}
}   // namespace ns_ImageSpaceEffectDepthOfFieldSplitScreen_dtor

// @f4 0x1428d19f0  bsshader/ImageSpaceEffectDepthOfFieldSplitScreen.cpp:84
namespace ns_ImageSpaceEffectDepthOfFieldSplitScreen_Setup {
struct ImageSpaceEffect;
struct ShaderPass {
    struct Stencil { bool enabled; unsigned mode, mask; };
    Stencil& StencilState() { return *reinterpret_cast<Stencil*>(reinterpret_cast<char*>(this) + 0x20); }
};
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
    ImageSpaceEffect** pEffectList_m_pBase;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;
    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) { if (!entries[index]) ++occupied; }
        else if (entries[index]) --occupied;
        entries[index] = pass;
    }
};
struct ImageSpaceEffectDepthOfFieldSplitScreen {
    PassArray& Passes() { return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x30); }
};
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern float fDownSample1024[];
void MemoryManager_UpdateInitState(MemoryManager*, int*);
void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
ShaderPass* ImageSpaceShaderParam_ctor(void*);
void ImageSpaceShaderParam_SetBlurClearMode(ShaderPass*);
void ImageSpaceShaderParam_SetPixelConstant_3(ShaderPass*,unsigned,const float*,unsigned);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*,unsigned,unsigned);
void ImageSpaceEffect_SetEffectCount(ImageSpaceEffectDepthOfFieldSplitScreen*,unsigned);
void ImageSpaceEffect_SetEffect(ImageSpaceEffectDepthOfFieldSplitScreen*,unsigned,ImageSpaceEffect&,ShaderPass*,unsigned);
void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffectDepthOfFieldSplitScreen*,unsigned,unsigned,unsigned);
void ImageSpaceEffect_SetEffectInputs_2(ImageSpaceEffectDepthOfFieldSplitScreen*,unsigned,unsigned,unsigned,unsigned,unsigned);
void ImageSpaceEffect_SetEffectInputs_3(ImageSpaceEffectDepthOfFieldSplitScreen*,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned);
static inline ShaderPass* NewPass() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer,0x90,0,false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}
void ImageSpaceEffectDepthOfFieldSplitScreen_Setup(ImageSpaceEffectDepthOfFieldSplitScreen* effect, ImageSpaceManager* apManager) {
    ImageSpaceEffect_SetEffectCount(effect,7);
    {
        ShaderPass* pass=NewPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader=static_cast<ImageShader*>(apManager->pEffectList_m_pBase[102]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        ImageSpaceShaderParam_SetPixelConstant_3(pass,2,fDownSample1024,64);
        ImageSpaceEffect_SetEffect(effect,0,*shader,pass,2);
        effect->Passes().SetAt(0,pass);
        ImageSpaceEffect_SetEffectInputs(effect,0,1,BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    }
    {
        ShaderPass* pass=NewPass();
        effect->Passes().SetAt(1,pass);
        ImageSpaceEffect_SetEffectInputs_2(effect,1,2,5,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,1,*apManager->pEffectList_m_pBase[25],pass,3);
    }
    {
        ShaderPass* pass=NewPass();
        effect->Passes().SetAt(2,pass);
        ImageSpaceEffect_SetEffectInputs_2(effect,2,2,5,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,2,*apManager->pEffectList_m_pBase[25],pass,4);
    }
    {
        ShaderPass* pass=NewPass();
        ImageShader* shader=static_cast<ImageShader*>(apManager->pEffectList_m_pBase[86]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        pass->StencilState().enabled=true;
        pass->StencilState().mask=255;
        pass->StencilState().mode=21;
        effect->Passes().SetAt(3,pass);
        ImageSpaceEffect_SetEffectInputs_3(effect,3,1,3,6,BSGraphics::TEXTURE_FILTER_MODE_ANISO,BSGraphics::TEXTURE_FILTER_MODE_BILERP,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,3,*shader,pass,0);
        effect->Passes().SetAt(5,pass);
        ImageSpaceEffect_SetEffectInputs(effect,5,1,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,5,*apManager->pEffectList_m_pBase[72],pass,0);
    }
    {
        ShaderPass* pass=NewPass();
        ImageShader* shader=static_cast<ImageShader*>(apManager->pEffectList_m_pBase[87]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        pass->StencilState().enabled=true;
        pass->StencilState().mode=21;
        pass->StencilState().mask=0;
        effect->Passes().SetAt(4,pass);
        ImageSpaceEffect_SetEffectInputs_3(effect,4,1,4,6,BSGraphics::TEXTURE_FILTER_MODE_ANISO,BSGraphics::TEXTURE_FILTER_MODE_BILERP,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,4,*shader,pass,0);
        effect->Passes().SetAt(6,pass);
        ImageSpaceEffect_SetEffectInputs(effect,6,1,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,6,*apManager->pEffectList_m_pBase[72],pass,0);
    }
}
}   // namespace ns_ImageSpaceEffectDepthOfFieldSplitScreen_Setup

// @f4 0x1428d24c0  bsshader/ImageSpaceEffectDepthOfFieldSplitScreen.cpp:150
namespace ns_ImageSpaceEffectDepthOfFieldSplitScreen_UpdateParams {
struct ImageSpaceShaderParam { char shaderData[0x2c]; float kernelRadius; };
template<class T>
struct EffectList {
    T** entries;
    uint16_t capacity, size, occupied, growBy;
    void SetAt(uint16_t index, T* item) {
        if (index >= size) {
            size = index + 1;
            if (item) ++occupied;
        } else if (item) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) --occupied;
        entries[index] = item;
    }
};
struct Stage {
    char effectState[0x18];
    EffectList<Shader> shaders;
};
struct PassMode { uint32_t flags; bool masked; };
struct ImageEffect {
    char effectState[0x18];
    EffectList<Stage> stages;
    void* passAllocator;
    EffectList<ImageSpaceShaderParam> passes;
    void* textureAllocator;
    EffectList<Texture> textures;
    char additionalTargets[0x60];
    PassMode* mode;
};
struct Camera { char frustum[0x170]; float nearPlane, farPlane; };
struct FocusOverride {
    char imageSpaceValues[0x40];
    float strength, distance, range, mode;
};
struct ImageManager {
    char state[0x18];
    Stage** effects;
    char imageData[0x50];
    FocusOverride* overrideParams;
    char postProcessSettings[0x94];
    float strength, distance, range, fade, radius, mode;
};
extern ImageManager* ImageSpaceManager_pInstance;
extern Camera* BSShaderManager_spCamera;
extern float fRenderDepthMaxDepth_uValue_str, BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
struct Color { float r, g, b, a; };
extern Color BSWaterShader_kUnderwaterFogColor, BSWaterShaderProperty_WaterColorMult;
extern float BSWaterShader_kUnderwaterFogParams[3];
extern bool ImageSpaceEffectBlur_bForceBlurInComputeShaders;
extern float ImageSpaceEffectBlur_fBlurRadius;
void ImageSpaceShaderParam_SetPixelConstant_2(ImageSpaceShaderParam* buffer, uint32_t slot, float x, float y, float z, float w);
void ImageSpaceShaderParam_SetBlurClearMode(ImageSpaceShaderParam* buffer);
void ImageSpaceTexture_GetDimensions(Texture* texture, int32_t* width, int32_t* height);
void ImageSpaceEffect_SetEffect(ImageEffect* effect, uint32_t slot, Stage* stage, ImageSpaceShaderParam* setup, uint32_t flags);

bool ImageSpaceEffectDepthOfFieldSplitScreen_UpdateParams(ImageEffect* effect, const ImageSpaceEffectParam*) {
    const float nearPlane = BSShaderManager_spCamera->nearPlane;
    const float farPlane = BSShaderManager_spCamera->farPlane;
    const float depthRange = farPlane - nearPlane;
    const float depthProduct = farPlane * nearPlane;
    ImageManager* manager = ImageSpaceManager_pInstance;
    float strength = manager->strength;
    float distance = manager->distance;
    float range = manager->range;
    uint32_t settings = static_cast<uint32_t>(manager->mode);
    uint32_t mode = settings & 3;
    float nearEnabled = mode > 1 ? 0.0f : 1.0f;
    float farEnabled = (mode == 0 || mode == 2) ? 1.0f : 0.0f;
    const float useMask = (settings & 4) > 0 ? 1.0f : 0.0f;
    ImageSpaceShaderParam* pass = effect->passes.entries[3];
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 0, distance - (distance - range), (range + distance) - distance, distance, fRenderDepthMaxDepth_uValue_str);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 1, strength, nearEnabled, farEnabled, useMask);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 2, -100000000.0f, nearPlane, depthRange, depthProduct);
    {
        ImageSpaceShaderParam* blur = effect->passes.entries[1];
        uint32_t kernel = settings >> 3;
        if (!kernel) kernel = 3;
        blur->kernelRadius = static_cast<float>(kernel);
        const uint32_t variant = (ImageSpaceEffectBlur_bForceBlurInComputeShaders ? 47 : 23) - 1 + kernel;
        ImageSpaceEffect_SetEffect(effect, 1, ImageSpaceManager_pInstance->effects[variant], blur, 3);
        Stage* composite = mode == 2 ? ImageSpaceManager_pInstance->effects[94] : ImageSpaceManager_pInstance->effects[86];
        effect->stages.SetAt(3, composite);
    }
    if (FocusOverride* params = ImageSpaceManager_pInstance->overrideParams) {
        strength = params->strength;
        distance = params->distance;
        range = params->range;
        settings = static_cast<uint32_t>(params->mode);
    }
    mode = settings & 3;
    nearEnabled = mode > 1 ? 0.0f : 1.0f;
    farEnabled = (mode == 0 || mode == 2) ? 1.0f : 0.0f;
    pass = effect->passes.entries[4];
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 0, distance - (distance - range), (range + distance) - distance, distance, fRenderDepthMaxDepth_uValue_str);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 1, strength, nearEnabled, farEnabled, useMask);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 2, -100000000.0f, nearPlane, depthRange, depthProduct);
    const Color tint = {
        BSWaterShaderProperty_WaterColorMult.r * BSWaterShader_kUnderwaterFogColor.r, BSWaterShaderProperty_WaterColorMult.g * BSWaterShader_kUnderwaterFogColor.g,
        BSWaterShaderProperty_WaterColorMult.b * BSWaterShader_kUnderwaterFogColor.b, BSWaterShaderProperty_WaterColorMult.a * BSWaterShader_kUnderwaterFogColor.a
    };
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 4, tint.r, tint.g, tint.b, tint.a);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 5, BSWaterShader_kUnderwaterFogParams[0], BSWaterShader_kUnderwaterFogParams[1], BSWaterShader_kUnderwaterFogParams[2], 0);
    int32_t iheight, iwidth;
    ImageSpaceTexture_GetDimensions(effect->textures.entries[1], &iwidth, &iheight);
    const float pixelWidth = static_cast<float>(iwidth);
    const float pixelHeight = static_cast<float>(iheight);
    pass = effect->passes.entries[0];
    ImageSpaceShaderParam_SetBlurClearMode(pass);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 1, 1.0f / pixelWidth, 1.0f / pixelHeight, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 0, 1.0f / BSGraphics_gRenderTargetManager_fDynamicWidthRatio, 1.0f / BSGraphics_gRenderTargetManager_fDynamicHeightRatio, 2.0f / (iwidth * BSGraphics_gRenderTargetManager_fDynamicWidthRatio), 2.0f / (iheight * BSGraphics_gRenderTargetManager_fDynamicHeightRatio));
    {
        ImageSpaceShaderParam* blur = effect->passes.entries[2];
        uint32_t kernel = settings >> 3;
        if (!kernel) kernel = 3;
        blur->kernelRadius = static_cast<float>(kernel);
        const uint32_t variant = (ImageSpaceEffectBlur_bForceBlurInComputeShaders ? 47 : 23) - 1 + kernel;
        ImageSpaceEffect_SetEffect(effect, 2, ImageSpaceManager_pInstance->effects[variant], blur, 4);
        Stage* composite = mode == 2 ? ImageSpaceManager_pInstance->effects[95] : ImageSpaceManager_pInstance->effects[87];
        effect->stages.SetAt(4, composite);
    }
    return true;
}
}   // namespace ns_ImageSpaceEffectDepthOfFieldSplitScreen_UpdateParams

// @f4 0x1428d2a80  bsshader/ImageSpaceEffectDepthOfFieldSplitScreen.cpp:235
namespace ns_ImageSpaceEffectDepthOfFieldSplitScreen_SetRenderStates {
extern unsigned tls_index;                  // thread-local storage index  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pCurContext;  // renderer context bound to this thread  // src: PDB 1.10.155
extern void* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext  // src: CommonLibF4
extern unsigned char BSGraphics_gRenderTargetManager[];           // BSGraphics::gRenderTargetManager  // src: PDB 1.10.155
extern float ImageSpaceEffectBlur_fBlurRadius;                     // ImageSpaceEffectBlur::fBlurRadius  // src: PDB 1.10.155

// BSGraphics::RenderTargetManager::SetCurrentDepthStencilTarget  // src: PDB 1.10.155
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(__int64 aManager, int aTarget, int aMode, int aStencilRef, bool aUnknown);

// Parameters handed to one image-space effect; the split-screen depth of field reads its own fields.
struct ImageSpaceEffectParam
{
    void* __vftable;                        // 0x00
    char pad_0008[0x18];
    bool bSplitScreen;                      // 0x20  // src: PDB 1.10.155
    char pad_0021[3];
    unsigned int eDepthStencilStencilMode;  // 0x24  // src: PDB 1.10.155
    unsigned int uiStencilRef;              // 0x28  // src: PDB 1.10.155
    float fBlurRadius;                      // 0x2C  // src: PDB 1.10.155
};

// Shadow copy of the pipeline state the renderer keeps in sync lazily.
struct BSGraphicsRendererShadowState
{
    int uiDirty;                            // 0x0000
    char pad_0004[0xA8];
    unsigned int eDepthStencilStencilMode;  // 0x00AC  // src: PDB 1.10.155
    char pad_00B0[4];
    unsigned int uiStencilRef;              // 0x00B4  // src: PDB 1.10.155
};

// BSGraphics::Renderer  // src: PDB 1.10.155
struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState;  // 0x1B70
};

class ImageSpaceEffectDepthOfFieldSplitScreen
{
public:
    virtual bool SetRenderStates(ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x1428d2a80
bool ImageSpaceEffectDepthOfFieldSplitScreen::SetRenderStates(ImageSpaceEffectParam* apParam)
{
    if (apParam != nullptr)
    {
        if (apParam->bSplitScreen)
        {
            BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget((__int64)BSGraphics_gRenderTargetManager, 1, BSGraphics::SRTM_NO_CLEAR, 0, false);

            unsigned int uiStencilRef = apParam->uiStencilRef;
            unsigned int eStencilMode = apParam->eDepthStencilStencilMode;

            BSGraphicsRendererShadowState* shadowState;
            if (BSGraphics_pCurContext != nullptr)
                shadowState = &((BSGraphicsRenderer*)BSGraphics_pCurContext)->shadowState;
            else
                shadowState = &((BSGraphicsRenderer*)BSGraphics_pDefaultContext)->shadowState;

            if (shadowState->eDepthStencilStencilMode != eStencilMode || shadowState->uiStencilRef != uiStencilRef)
            {
                shadowState->uiDirty |= 4;
                shadowState->eDepthStencilStencilMode = eStencilMode;
                shadowState->uiStencilRef = uiStencilRef;
            }
        }
        ImageSpaceEffectBlur_fBlurRadius = apParam->fBlurRadius;
    }
    return true;
}
}   // namespace ns_ImageSpaceEffectDepthOfFieldSplitScreen_SetRenderStates

// @f4 0x1428d2b30  bsshader/ImageSpaceEffectDepthOfFieldSplitScreen.cpp:251
namespace ns_ImageSpaceEffectDepthOfFieldSplitScreen_RestoreRenderStates {
// src: PC_PDB_2019 0x1428d2b30

// Private stand-ins until include/ has the types.

namespace BSGraphics
{
// src: PDB 1.10.155 (enumerators)
enum SetRenderTargetMode
{
    SRTM_CLEAR = 0,
    SRTM_CLEAR_DEPTH = 1,
    SRTM_CLEAR_STENCIL = 2,
    SRTM_NO_CLEAR = 3,
    SRTM_RESTORE = 3,
    SRTM_FORCE_COPY_RESTORE = 4,
    SRTM_INIT = 5
};

// src: PDB 1.10.155 (SetCurrentDepthStencilTarget with its parameters)
class RenderTargetManager
{
public:
    void SetCurrentDepthStencilTarget(int aiTarget, SetRenderTargetMode aeMode, int aiIndex, bool abCopy);
};

// src: PDB 1.10.155 (members, size 0x910)
struct RendererShadowState
{
    unsigned int uiDirty;
    uint8_t unknown004[0xA8];
    int eDepthStencilStencilMode;
    uint8_t unknown0B0[4];
    unsigned int uiStencilRef;
    uint8_t unknown0B8[0x858];
};

// src: PDB 1.10.155 (member)
class Context
{
public:
    uint8_t unknown0000[0x1B70];
    RendererShadowState ShadowState;
    uint8_t unknown2480[0xB70];
};
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;          // the renderer's render target manager

namespace BSGraphics
{
// The renderer state of this thread's context, else of the default context.
inline RendererShadowState& GetRendererShadowState()
{
    Context* pcontext = BSGraphics_pCurContext;
    return pcontext ? pcontext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
}
}

// src: PDB 1.10.155 (the class and its virtual destructor)
class ImageSpaceEffectParam
{
public:
    virtual ~ImageSpaceEffectParam();
};

// the effect's own parameter type, which the PDB does not list (the name is ours); the function reads its byte at 0x20
class DepthOfFieldSplitScreenParam : public ImageSpaceEffectParam
{
public:
    uint8_t unknown008[0x18];
    bool bRestoreDepthStencil;
};

// src: PDB 1.10.155 (RestoreRenderStates with its parameter)
class ImageSpaceEffectDepthOfFieldSplitScreen
{
public:
    virtual bool RestoreRenderStates(ImageSpaceEffectParam* apParam);
};

bool ImageSpaceEffectDepthOfFieldSplitScreen::RestoreRenderStates(ImageSpaceEffectParam* apParam)
{
    const DepthOfFieldSplitScreenParam* pParam = static_cast<const DepthOfFieldSplitScreenParam*>(apParam);
    if (pParam && pParam->bRestoreDepthStencil)
    {
        BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_RESTORE, 0, false);
        BSGraphics::RendererShadowState& rState = BSGraphics::GetRendererShadowState();
        if (rState.eDepthStencilStencilMode != ::BSGraphics::DEPTH_STENCIL_STENCIL_MODE_DISABLED || rState.uiStencilRef != 0xFF)
        {
            rState.uiDirty |= 4;
            rState.eDepthStencilStencilMode = ::BSGraphics::DEPTH_STENCIL_STENCIL_MODE_DISABLED;
            rState.uiStencilRef = 0xFF;
        }
    }
    return true;
}
}   // namespace ns_ImageSpaceEffectDepthOfFieldSplitScreen_RestoreRenderStates

// @f4 0x1428d2bd0  bsshader/ImageSpaceEffectDepthOfFieldSplitScreen.cpp:266
namespace ns_ImageSpaceEffectDepthOfFieldSplitScreen_BorrowTextures {
struct ImageSpaceEffectParam;
class NiTexture;

template <class T>
struct EffectArray {
    void* vtable;
    T* entries;
    unsigned short capacity, extent, occupied, growBy;

    void setAt(unsigned short index, T value) {
        if (index >= extent) {
            extent = index + 1;
            if (value) ++occupied;
        } else if (value) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = value;
    }
};

struct ImageSpaceEffectDepthOfFieldSplitScreen {
    void* vtable;
    bool isActive, paramsChanged;
    EffectArray<void*> effects, parameters;
    EffectArray<ImageSpaceTexture*> textures, vsTextures;
    EffectArray<void*> inputs, outputs;
    bool isComputeShader;
    unsigned outputCount;
    bool useDynamicResolution;
    unsigned char effectParameters[0x47];
    ImageSpaceTexture targets[4], depth;

    void BorrowTextures(ImageSpaceEffectParam*);
};

// src: RTTI class and virtual slot in ImageSpaceEffect
void ImageSpaceEffectDepthOfFieldSplitScreen::BorrowTextures(ImageSpaceEffectParam*) {
    targets[0].SetTextureRenderTarget(70);
    textures.setAt(2, &targets[0]);
    targets[1].SetTextureRenderTarget(70);
    textures.setAt(3, &targets[1]);
    targets[2].SetTextureRenderTarget(70);
    textures.setAt(4, &targets[2]);
    targets[3].SetTextureRenderTarget(68);
    textures.setAt(5, &targets[3]);
    textures.setAt(7, 0);
    depth.SetTextureDepthBuffer(1);
    textures.setAt(6, &depth);
}
}   // namespace ns_ImageSpaceEffectDepthOfFieldSplitScreen_BorrowTextures

// @f4 0x1428d2e00  bsshader/ImageSpaceEffectDepthOfFieldSplitScreen.cpp:298
// src: PC_PDB_2019 (class name)
class NiTexture;

// src: PC_PDB_2019 (class name)
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();

    uint8_t unk08[0x40 - 0x08];
    NiTPrimitiveArray<ImageSpaceTexture*> kTextures;
    uint8_t unk58[0xb0 - 0x58];
};

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectOption : public ImageSpaceEffect {
public:
    uint8_t unkB0[0xc8 - 0xb0];
};

// src: PC_PDB_2019 (class layout)
class ImageSpaceEffectDepthOfFieldSplitScreen : public ImageSpaceEffectOption {
public:
    virtual void ReturnTextures();

    ImageSpaceTexture MaskBuffer;
    ImageSpaceTexture pBufferA[5];
};

// src: PC_PDB_2019 0x1428d2e00
void ImageSpaceEffectDepthOfFieldSplitScreen::ReturnTextures()
{
    kTextures.SetAt(2, nullptr);
    kTextures.SetAt(3, nullptr);
    kTextures.SetAt(4, nullptr);
    kTextures.SetAt(5, nullptr);
    kTextures.GetAt(6)->ClearTexture();
    kTextures.SetAt(6, nullptr);
    if (kTextures.GetAt(7)) {
        kTextures.SetAt(7, nullptr);
    }
}

// @f4 0x1428d2f40
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectDepthOfFieldSplitScreen_dtor(void*, int);

void* ImageSpaceEffectDepthOfFieldSplitScreen_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectDepthOfFieldSplitScreen_dtor(apArg1, apArg2);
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

// @f4 0x1428d2fa0  bsshader/ImageSpaceEffectDepthOfFieldSplitScreen.h:107
// src: PC_PDB_2019 0x1428d2fa0 (declaration types; members are read and written at byte offsets)

void ImageSpaceEffectDepthOfFieldSplitScreen_DoStandard(uint8_t* self)
{
    uint64_t v0;
    if (((uint16_t)0x0 >= ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usSize)) {
        ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usSize = (uint16_t)(0 + 1);
        ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
        v0 = 0;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase) == (uint8_t)0x0)) {
            ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
        }
        v0 = *(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase;
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase) = (uint8_t)(0 + 1);
    if (((uint16_t)(0 + 1) >= ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usSize)) {
        ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usSize = (uint16_t)0x2;
        ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase + 0x1) == (uint8_t)0x0)) {
            ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase + 0x1) = (uint8_t)(0 + 1);
    if (((uint16_t)0x2 >= ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usSize)) {
        ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usSize = (uint16_t)0x3;
        ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase + 0x2) == (uint8_t)0x0)) {
            ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase + 0x2) = (uint8_t)0x1;
    if (((uint16_t)0x3 >= ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usSize)) {
        ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usSize = (uint16_t)0x4;
        ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase + 0x3) == (uint8_t)0x0)) {
            ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase + 0x3) = (uint8_t)0x1;
    if (((uint16_t)0x4 >= ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usSize)) {
        ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usSize = (uint16_t)0x5;
        ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase + 0x4) == (uint8_t)0x0)) {
            ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase + 0x4) = (uint8_t)0x1;
    if (((uint16_t)0x5 >= ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usSize)) {
        ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usSize = (uint16_t)0x6;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase + 0x5) != (uint8_t)0x0)) {
            ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize + (uint16_t)0xffff);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase + 0x5) = (uint8_t)0x0;
    if (((uint16_t)0x6 >= ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usSize)) {
        ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usSize = (uint16_t)0x7;
        *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase + 0x6) = (uint8_t)0x0;
        return;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase + 0x6) != (uint8_t)0x0)) {
            ((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_usESize + (uint16_t)0xffff);
        }
        *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfFieldSplitScreen *)self)->pEffectOn_m_pBase + 0x6) = (uint8_t)0x0;
        return;
    }
}
