// Functions of bsshader/shaders/BSImagespaceShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPointer.h"
#include "types/BSReloadShaderI.h"
#include "types/BSShaderProperty.h"
#include "types/BSGeometry.h"
#include "types/BSLight.h"
#include "types/ImageSpaceTexture.h"
#include "types/BSTriShape.h"
#include "types/ImageSpaceEffectParam.h"

// @f4 0x1428c8150  bsshader/shaders/BSImagespaceShader.cpp:73
namespace ns_BSImagespaceShader_ctor {
// src: PDB 1.10.155

extern "C" char str_GeometryOffset[];
extern "C" char str_ImagespaceShader[];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a);
void BSTArrayBase_ctor(BSTArrayBase* b);

template <class T>
struct ShaderList {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline ShaderList() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
    __forceinline void Push(const T& val) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(T));
        if (idx != (uint32_t)-1) {
            T* slot = &static_cast<T*>(alloc.data)[idx];
            if (slot) {
                *slot = val;
            }
        }
    }
};



class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint32_t shaderType;
    uint8_t unk1c[0xfc];
    BSShader(const char* name);
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk08[0xa8];
    ImageSpaceEffect();
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name1;
    const char* name2;
    uint32_t uiVersion;
    uint8_t ucMinTempRegisters;
    uint8_t unk1dd[3];
    ShaderList<const char*> arr1e0;
    ShaderList<const char*> arr1f8;
    ShaderList<const char*> arr210;
    ShaderList<const char*> arr228;

    BSImagespaceShader(const char* name);
};

BSImagespaceShader::BSImagespaceShader(const char* apFXPFilename)
    : BSShader(apFXPFilename)
    , ImageSpaceEffect()
{
    shaderType = 12;
    name2 = 0;
    arr1e0.Push(str_GeometryOffset);
    name1 = str_ImagespaceShader;
    uiVersion = 0;
    ucMinTempRegisters = 0;
}
}   // namespace ns_BSImagespaceShader_ctor

// @f4 0x1428c8b30  bsshader/shaders/BSImagespaceShader.cpp:402
namespace ns_BSImagespaceShader_Render {
class ImageSpaceEffect;

namespace BSGraphics {
enum SetRenderTargetMode {
    ClearTarget = 0,
    KeepTarget = 3
}; // src: inferred from the clear-color and unbind paths.

class Renderer {
public:
    void SetClearColor(float red, float green, float blue, float alpha);
    void RestorePreviousClearColor();
};

class RenderTargetManager {
public:
    void SetCurrentRenderTarget(int index, int target, SetRenderTargetMode mode);
    void SetCurrentViewportDefault();
    void SetCurrentViewportForceToRenderTargetDimensions();
};
}




// src: RTTI and the image-space effect array constructors.
template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();

    T* elements;
    unsigned short capacity;
    unsigned short size;
    unsigned short count;
    unsigned short growBy;
};


// src: RTTI for the class and the renderer's use of the clear color.
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    unsigned int passIndex;
    bool useClearColor;
    float clearRed;
    float clearGreen;
    float clearBlue;
    float clearAlpha;
};

// src: RTTI for the class and the geometry selected for each viewport.
class ImageSpaceManager {
public:
    ImageSpaceEffect** effects;
    ImageSpaceTexture* sourceTexture;
    ImageSpaceTexture* destinationTexture;
    BSTriShape* screenTriangle;
    NiPointer<BSTriShape> viewportTriangle;
    BSTriShape* screenQuad;
    NiPointer<BSTriShape> screenGeometry;
    BSTriShape* dynamicGeometry;
    NiPointer<BSTriShape> GetDynamicGeometry() const { return dynamicGeometry; }
};


// src: RTTI for the base classes and shader setup and restore entry points.
class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    virtual bool SetupTechnique(unsigned int technique);
    virtual void RestoreTechnique();
    virtual void SetupMaterial();
    virtual void RestoreMaterial();
    virtual void SetupGeometry();
    virtual void RestoreGeometry();
    virtual void SetupAlphaTest();
    virtual void RestoreAlphaTest();
    virtual void SetupAlphaBlend();
    virtual void RestoreAlphaBlend();
    virtual void SetupDepthState();
    virtual void RestoreDepthState();
    virtual void PreRender();
    virtual void PostRender();

private:
    struct TechniqueTable {
        void* entries;
        void* allocator;
        void* sentinel;
        unsigned int capacity;
        unsigned int freeEntries;
        unsigned int lastFreeEntry;
        unsigned int entryCount;
    };

    TechniqueTable vertexTechniques;
    TechniqueTable pixelTechniques;
    TechniqueTable computeTechniques;
    TechniqueTable vertexTechniqueNames;
    TechniqueTable pixelTechniqueNames;
    TechniqueTable computeTechniqueNames;
    const char* shaderName;
    unsigned int shaderType;
};
static_assert(sizeof(BSShader) == 0x118, "BSShader layout");

// src: RTTI and the effect input, output, and viewport fields.
class ImageSpaceEffect {
public:
    class EffectInput;
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);

protected:
    const char* effectName;
    NiTPrimitiveArray<ImageSpaceEffect*> effects;
    NiTPrimitiveArray<ImageSpaceEffectParam*> effectParams;
    NiTPrimitiveArray<EffectInput*> renderTargets;
    NiTPrimitiveArray<ImageSpaceTexture*> effectTextures;
    NiTPrimitiveArray<int> textureIndices;
    NiTPrimitiveArray<int> textureFilters;
    unsigned int effectCount;
    unsigned int renderTargetCount;
    bool useDefaultViewport;
};
static_assert(sizeof(ImageSpaceEffect) == 0xB0, "ImageSpaceEffect layout");

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 constructor signature and the render-pass state.
class BSRenderPass {
private:
    BSShader* shader;
    BSShaderProperty* shaderProperty;
    BSGeometry* geometry;
    unsigned int technique;
    unsigned char lightCount;
    unsigned char maxLights;
    BSLight** lights;
    BSRenderPass* next;
    BSRenderPass* nextInGroup;
    BSRenderPass* commandBuffer;
    BSRenderPass* vertexConstants;
    void* pixelConstants;
    unsigned int flags;
};

void BSRenderPass_ctor_BSShader(BSRenderPass* pass, BSShader* shader, BSShaderProperty* property,
                   BSGeometry* geometry, unsigned int technique, unsigned char lightCount, BSLight** lights);
void BSRenderPass_dtor(BSRenderPass* pass);

class BSBatchRenderer {
public:
    static bool RenderPassImmediately(BSRenderPass* pass, unsigned int flags, bool alphaTest);
    static void EndPass();
};

extern ImageSpaceShaderParam* pCurrentParam;
extern ImageSpaceShaderParam BSImagespaceShader_DefaultParam;
extern bool BSGraphics_gState_bLetterbox;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern const float real_3f800000;

int ImageSpaceTexture_GetRenderTarget(ImageSpaceEffect::EffectInput* input);

// src: PC_PDB_2019 0x1428c8b30
void BSImagespaceShader::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    pCurrentParam = apParam ? static_cast<ImageSpaceShaderParam*>(apParam) : &BSImagespaceShader_DefaultParam;

    const bool backBuffer = ImageSpaceTexture_GetRenderTarget(renderTargets.elements[0]) == 0;
    bool clearColor = pCurrentParam->useClearColor;
    if (backBuffer && BSGraphics_gState_bLetterbox) {
        const float alpha = real_3f800000;
        clearColor = true;
        BSGraphics_gRenderer.SetClearColor(0.0f, 0.0f, 0.0f, alpha);
    } else if (clearColor) {
        BSGraphics_gRenderer.SetClearColor(pCurrentParam->clearRed, pCurrentParam->clearGreen,
                                    pCurrentParam->clearBlue, pCurrentParam->clearAlpha);
    }

    for (unsigned int index = 0; index < renderTargetCount; ++index) {
        const int target = ImageSpaceTexture_GetRenderTarget(renderTargets.elements[index]);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(static_cast<int>(index), target,
                                             clearColor ? BSGraphics::ClearTarget : BSGraphics::KeepTarget);
    }

    if (useDefaultViewport)
        BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
    else
        BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();

    if (!useDefaultViewport && apGeometry == ImageSpaceManager_pInstance->GetDynamicGeometry())
        apGeometry = ImageSpaceManager_pInstance->screenQuad;

    PreRender();
    BSRenderPass pass;
    BSRenderPass_ctor_BSShader(&pass, this, 0, apGeometry, 0, 0, 0);
    BSBatchRenderer::RenderPassImmediately(&pass, 0, false);
    PostRender();

    for (unsigned int index = 1; index < renderTargetCount; ++index)
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(static_cast<int>(index), -1, BSGraphics::KeepTarget);

    if (clearColor || pCurrentParam->useClearColor)
        BSGraphics_gRenderer.RestorePreviousClearColor();

    pCurrentParam = 0;
    BSBatchRenderer::EndPass();
    BSRenderPass_dtor(&pass);
}
}   // namespace ns_BSImagespaceShader_Render
