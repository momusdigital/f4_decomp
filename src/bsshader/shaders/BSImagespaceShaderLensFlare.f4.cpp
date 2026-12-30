// Functions of bsshader/shaders/BSImagespaceShaderLensFlare in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "Setting.h"
#include "shared/BSShader.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/NiColorA.h"
#include "shared/ImageSpaceEffectParam.h"
#include "shared/BSTArrayIterator.h"
#include "NiPointer.h"
#include "types/BSTriShape.h"
#include "enums/BSGraphics.h"

// @f4 0x1428185f0  bsshader/shaders/BSImagespaceShaderLensFlare.cpp:149
namespace ns_BSImagespaceShaderLensFlare_ctor {
struct ShaderNameArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Reserve(unsigned wanted) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    SetAllocSize(functor, capacity, wanted, sizeof(const char *));
  }
  void Append(const char *name) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, capacity, sizeof(name));
    if (index != ~0u)
      new (static_cast<const char **>(data) + index) const char *(name);
  }
};
class BSReloadShaderI {
public:
  virtual void Reload() = 0;
};
class BSShader : public NiRefObject, public BSReloadShaderI {
  int iShaderType;
  char techniqueMaps[240];
  const char *pFXPFilename;
};
struct EffectArray {
  void *vtable;
  void *data;
  unsigned short size, freeEntry, effectiveSize, growBy;
};
class ImageSpaceEffect {
public:
  virtual ~ImageSpaceEffect();
  bool bIsActive, bParamsChanged;
  EffectArray pEffectList, pEffectParamList, pTextures, pVSTextures,
      pEffectInputs, pEffectOutput;
  bool bIsComputeShader;
  int iNbOutput;
  bool bUseDynamicResolution;
};
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
  BSImagespaceShader(const char *);
  void Reload();
  const char *pTechniqueName;
  const char *pFXFilename;
  unsigned uiVersion;
  unsigned char ucMinTempRegisters;
  ShaderNameArray VertexConstantNamesA, PixelConstantNamesA, TextureNamesA,
      VSTextureNamesA;
};
class NiTexture;
class ImageSpaceTexture {
public:
  bool bForceAniso;
  NiTexture* pTexture;
  int iRenderTarget, iDepthBuffer, iStencilBuffer;
  int iFilterMode, iClampMode;
  bool AcquiredTarget;
  ImageSpaceTexture() : bForceAniso(false), pTexture(0), iRenderTarget(-1),
      iDepthBuffer(-1), iStencilBuffer(-1), iFilterMode(0), iClampMode(0), AcquiredTarget(false) {}
};
class ImageSpaceShaderParam {
  char paramState[144];
public:
  ImageSpaceShaderParam();
  void ResizeConstantGroup(int, int);
};
class BSImagespaceShaderLensFlare : public BSImagespaceShader {
public:
  ImageSpaceShaderParam Param;
  ImageSpaceTexture RenderTarget, LensFlareSampler, DepthSampler;
  float fAngle, fLensFlareAlignment;
  BSImagespaceShaderLensFlare();
};
extern void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(EffectArray *, unsigned);
extern void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture *, int);
extern void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture *, int);
extern void ImageSpaceTexture_SetClampMode(ImageSpaceTexture *, int);
extern void BSImagespaceShader_Initialize(BSImagespaceShader *);
// src: PC_PDB_2019 0x1428185f0
BSImagespaceShaderLensFlare::BSImagespaceShaderLensFlare()
    : BSImagespaceShader("LensFlare"), fAngle(0), fLensFlareAlignment(0) {
  pTechniqueName = "BSLensFlare";
  pFXFilename = "LensFlare";
  Param.ResizeConstantGroup(2, 3);
  NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&pTextures, 3);
  unsigned wanted = VertexConstantNamesA.size + 2;
  VertexConstantNamesA.Reserve(VertexConstantNamesA.capacity > wanted ? VertexConstantNamesA.capacity : wanted);
  VertexConstantNamesA.Append("UV");
  VertexConstantNamesA.Append("ScreenSpaceLightPos_PositionScale");
  wanted = PixelConstantNamesA.size + 3;
  PixelConstantNamesA.Reserve(PixelConstantNamesA.capacity > wanted ? PixelConstantNamesA.capacity : wanted);
  PixelConstantNamesA.Append("Color");
  PixelConstantNamesA.Append("LightIndex");
  PixelConstantNamesA.Append("VisScale");
  TextureNamesA.Append("LensFlareSampler");
  TextureNamesA.Append("VisSampler");
  ImageSpaceTexture_SetTextureRenderTarget(&RenderTarget, 1);
  ImageSpaceTexture_SetFilterMode(&LensFlareSampler, BSGraphics::TEXTURE_FILTER_MODE_TRILERP);
  ImageSpaceTexture_SetClampMode(&LensFlareSampler, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
  ImageSpaceTexture_SetTextureRenderTarget(&DepthSampler, 65);
  uiVersion = 1;
  BSImagespaceShader_Initialize(this);
}
}   // namespace ns_BSImagespaceShaderLensFlare_ctor

// @f4 0x1428189b0  bsshader/shaders/BSImagespaceShaderLensFlare.cpp:539
namespace ns_BSImagespaceShaderLensFlare_RenderLensFlare {
class BSTriShape;
namespace BSGraphics {
enum TextureFilterMode { TEXTURE_FILTER_MODE_NEAREST };
}
class ImageSpaceManager;
class ImageSpaceTexture {
    char textureState[0x28];
};

class ImageSpaceEffect {
public:
    struct EffectDesc;
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    void SetTexture(int aiIndex, ImageSpaceTexture* apTex, BSGraphics::TextureFilterMode aiFilterMode);
    char effectState[0xa8];
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    char imagespaceState[0x78];
};

class ImageSpaceShaderParam {
    char paramState[0x90];
};

class NiCamera;

class BSLight {
public:
    virtual ~BSLight();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T>
class NiPointer {
public:
    T* pObject;
    ~NiPointer()
    {
        T* pOld = pObject;
        if (pOld) {
            unsigned uiCount = _InterlockedDecrement(&pOld->refCount);
            if (uiCount == 0)
                pOld->DeleteThis();
        }
    }
    operator T*() const { return pObject; }
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline BSTArrayIterator<T> begin() const
    {
        T* first = static_cast<T*>(this->data);
        if (!size)
            first = 0;
        return BSTArrayIterator<T>(first);
    }
    __forceinline BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(!size ? 0 : static_cast<T*>(this->data) + size); }
    void DestructItems(unsigned aiStartIndex, unsigned aiCount)
    {
        T* next = static_cast<T*>(this->data) + aiStartIndex;
        for (unsigned i = 0; i < aiCount; ++i, ++next)
            next->~T();
    }
    void Clear()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }
};

template <class T>
struct NiTPrimitiveArray {
    void* vtable;
    T* data;
    unsigned short capacity, end, count, growBy;
};

class ImageSpaceManager {
public:
    int ScissorRect[4];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    BSTriShape* spScreenTriShape;
};

namespace BSGraphics {
class RenderTargetManager {
public:
    void AcquireRenderTarget(int aRenderTarget);
    void ReleaseRenderTarget(int aRenderTarget);
};
}

extern bool bLensFlare_uValue_str;
extern unsigned NumLensFlareLights;
extern unsigned WriteMode;
extern BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> BSImagespaceShaderLensFlare_SceneLights;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern void BSImagespaceShaderLensFlare_SetupRenderState();

class BSImagespaceShaderLensFlare : public BSImagespaceShader {
public:
    ImageSpaceShaderParam Param;
    ImageSpaceTexture RenderTarget;
    ImageSpaceTexture LensFlareSampler;
    ImageSpaceTexture DepthSampler;
    float fAngle;
    float fLensFlareAlignment;

    static void SetupVisLightData(const NiCamera& arCamera);
    static void RenderLensFlare(const NiCamera& arCamera);

private:
    static void RestoreRenderState();
    static void RenderLensFlareSprite(const NiCamera& arCamera, BSImagespaceShaderLensFlare* pshader, const BSLight* apLight);
};

// src: PC_PDB_2019 0x1428189b0
void BSImagespaceShaderLensFlare::RenderLensFlare(const NiCamera& arCamera)
{
    if (!bLensFlare_uValue_str)
        return;
    SetupVisLightData(arCamera);
    if (NumLensFlareLights) {
        BSGraphics_gRenderTargetManager.AcquireRenderTarget(65);
        ImageSpaceManager* pManager = ImageSpaceManager_pInstance;
        static_cast<BSImagespaceShader*>(pManager->pEffectList.data[203])->Render(pManager->spScreenTriShape, 0);
        BSImagespaceShaderLensFlare* pshader = static_cast<BSImagespaceShaderLensFlare*>(ImageSpaceManager_pInstance->pEffectList.data[199]);
        BSImagespaceShaderLensFlare_SetupRenderState();
        pshader->SetTexture(0, &pshader->RenderTarget, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        pshader->SetTexture(2, &pshader->DepthSampler, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        RenderLensFlareSprite(arCamera, pshader, 0);
        for (const NiPointer<BSLight>& light : BSImagespaceShaderLensFlare_SceneLights)
            RenderLensFlareSprite(arCamera, pshader, light);
        RestoreRenderState();
        BSGraphics_gRenderTargetManager.ReleaseRenderTarget(65);
        if (++WriteMode > 3)
            WriteMode = 0;
    }
    BSImagespaceShaderLensFlare_SceneLights.Clear();
}
}   // namespace ns_BSImagespaceShaderLensFlare_RenderLensFlare

// @f4 0x1428192e0  bsshader/shaders/BSImagespaceShaderLensFlare.cpp:108




namespace BSGraphics {
    namespace Utility {
        BSTriShape* CreateTriShape(unsigned int auiNumTris, uint16_t* apIndices, unsigned int auiNumVerts,
            NiPoint3* apPos, NiPoint2* apTexCoord0, NiColorA* apColor, NiPoint3* apNormal, NiPoint3* apTangent,
            NiPoint3* apBitangent, NiColorA* apA, NiColorA* apB, uint8_t* apC, NiColorA* apD, NiColorA* apE,
            float* apF, bool abG);
    }
}

// The thread's memory context id.
extern __declspec(thread) unsigned int etMemContextS;

// The lens flare quad.
extern NiPointer<BSTriShape> spLensFlareSprite;

// Sets the thread's memory context id for the scope and restores it after.
class MemoryContextScope {
public:
    MemoryContextScope(unsigned int auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    unsigned int uiSaved;
};

class BSImagespaceShaderLensFlare {
public:
    static void InitLensFlare();
};

// Builds the full-screen quad the lens flare is drawn on.
// src: PC_PDB_2019 0x1428192e0
void BSImagespaceShaderLensFlare::InitLensFlare()
{
    MemoryContextScope scope(0x1f);
    NiPoint3 pos[4] = {
        { -1.0f, 1.0f, 0.0f },
        { 1.0f, 1.0f, 0.0f },
        { 1.0f, -1.0f, 0.0f },
        { -1.0f, -1.0f, 0.0f },
    };
    NiPoint2 texcoord0[4] = {
        { 0.0f, 0.0f },
        { 1.0f, 0.0f },
        { 1.0f, 1.0f },
        { 0.0f, 1.0f },
    };
    uint16_t pindices[6] = { 0, 1, 2, 0, 2, 3 };
    spLensFlareSprite = BSGraphics::Utility::CreateTriShape(2, pindices, 4, pos, texcoord0, nullptr, nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, false);
}

// @f4 0x142819b10  bsshader/shaders/BSImagespaceShaderLensFlare.cpp:303
namespace ns_BSImagespaceShaderLensFlare_SetupLensFlareSprite {
struct NiTexture {
  virtual ~NiTexture();
  virtual void DeleteThis();
  long m_uiRefCount;
};
struct TextureRef {
  NiTexture *texture;
  TextureRef(const TextureRef &other) : texture(other.texture) {
    if (texture)
      _InterlockedIncrement(&texture->m_uiRefCount);
  }
  ~TextureRef() {
    NiTexture *held = texture;
    if (held) {
      long count = _InterlockedDecrement(&held->m_uiRefCount);
      if (!count)
        held->DeleteThis();
    }
  }
};
struct BSLensFlareSpriteData {
  float red, green, blue, width, height, position, falloff, brightness;
  unsigned uiFlags;
};
struct ImageSpaceTexture {
  NiTexture *texture;
};
struct ShaderInputs {
  char bindings[0x240 - 0x118];
};
struct ImageSpaceShaderParam {
  char values[0x30];
};
struct FlareDepth {
  float parameters[7], bias;
};
struct BSImagespaceShaderLensFlare {
  char shader[0x118];
  ShaderInputs inputs;
  ImageSpaceShaderParam Param;
  FlareDepth *Param_pfVertexConstantGroup;
  char state[0x2f8 - 0x278];
  ImageSpaceTexture LensFlareSampler;
  char flareState[0x348 - 0x300];
  float rotation, visibility;
    void SetupLensFlareSprite(const BSLensFlareSpriteData &sprite, TextureRef texture, bool tinted, unsigned int element, unsigned mode);
};
struct FlareVector {
  float x, y, z, w;
};
extern void ImageSpaceTexture_SetTexture(ImageSpaceTexture *, NiTexture *);
extern void ImageSpaceEffect_SetTexture(ShaderInputs *, unsigned, ImageSpaceTexture *,
                          unsigned);
extern void ImageSpaceShaderParam_SetVertexConstant(ImageSpaceShaderParam *, unsigned, float, float, float,
                          float);
extern void ImageSpaceShaderParam_SetPixelConstant_2(ImageSpaceShaderParam *, unsigned, float, float, float,
                          float);
extern void ImageSpaceShaderParam_SetPixelConstant(ImageSpaceShaderParam *, unsigned, const FlareVector &);
extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight, WriteMode;
extern float BSImagespaceShaderLensFlare_WeatherColor, BSImagespaceShaderLensFlare_WeatherColor_g, BSImagespaceShaderLensFlare_WeatherColor_b;
extern float InfluencedColor, InfluencedColor_g, InfluencedColor_b, fAlpha_2;
extern FlareVector VisScales[4][4];

void BSImagespaceShaderLensFlare::SetupLensFlareSprite(const BSLensFlareSpriteData &arSpriteData,
                   TextureRef arSpriteTexture, bool aUseWeatherColor, unsigned int aFrameCount,
                   unsigned aIndex) {
  ImageSpaceTexture_SetTexture(&LensFlareSampler, arSpriteTexture.texture);
  ImageSpaceEffect_SetTexture(&inputs, 1, &LensFlareSampler, BSGraphics::TEXTURE_FILTER_MODE_TRILERP);
  Param_pfVertexConstantGroup->bias = 1.0f - arSpriteData.position * 2.0f;
  float angle = arSpriteData.uiFlags & 1 ? rotation : 0.0f;
  float sine = sinf(angle), cosine = cosf(angle);
  float w = arSpriteData.width, h = arSpriteData.height;
  float inverse = 1.0f / (float(BSGraphics_gState_uiBackBufferWidth) / float(BSGraphics_gState_uiBackBufferHeight));
  FlareVector transform;
  transform.x = w * cosine;
  transform.y = w * sine;
  transform.z = h * sine;
  transform.w = h * cosine;
  transform.x *= inverse;
  transform.z = -(transform.z * inverse);
  ImageSpaceShaderParam_SetVertexConstant(&Param, 0, transform.x, transform.y, transform.z,
                transform.w);
  float gain = powf(visibility, powf(255.0f, arSpriteData.falloff) - 1.0f);
  float red, green, blue;
  if (aUseWeatherColor) {
    blue = BSImagespaceShaderLensFlare_WeatherColor_b;
    green = BSImagespaceShaderLensFlare_WeatherColor_g;
    red = BSImagespaceShaderLensFlare_WeatherColor;
  } else {
    blue = 1.0f;
    green = 1.0f;
    red = 1.0f;
  }
  float redOut = arSpriteData.brightness * arSpriteData.red * gain * fAlpha_2 * red *
                 InfluencedColor;
  float greenOut = arSpriteData.brightness * arSpriteData.green * gain * fAlpha_2 *
                   green * InfluencedColor_g;
  float blueOut = arSpriteData.brightness * arSpriteData.blue * gain * fAlpha_2 *
                  blue * InfluencedColor_b;
  ImageSpaceShaderParam_SetPixelConstant_2(&Param, 0, redOut, greenOut, blueOut,
                arSpriteData.uiFlags & 2 ? 1.0f : 0.0f);
  ImageSpaceShaderParam_SetPixelConstant_2(&Param, 1, float(aIndex), 0, 0, 0);
  int level = aFrameCount - 1;
  int upper = level < 3 ? level : 3;
  int index = upper < 0 ? 0 : upper;
  ImageSpaceShaderParam_SetPixelConstant(&Param, 2, VisScales[index][WriteMode]);
}
}   // namespace ns_BSImagespaceShaderLensFlare_SetupLensFlareSprite

// @f4 0x142c090d0
// src: PC_PDB_2019 0x142b4b710: fLensFlareFalloffRange. One definition, two functions: its dynamic initializer 0x142b4b710 and its atexit
// destructor 0x142c090d0.
SettingT<INISettingCollection> fLensFlareFalloffRange("fLensFlareFalloffRange:ImageSpace", 256.0f);
