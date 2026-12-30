// Functions of bsshader/BSShaderData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <type_traits>
#include <math.h>
#include "BSFixedString.h"
#include <string.h>
#include "MemoryManager.h"
#include "shared/ConstructedObject.h"
#include "shared/HandleOwner.h"
#include "shared/NiColor.h"
#include "shared/NiColorA.h"
#include "NiPointer.h"
#include "fields/BSLightingShaderProperty.h"
#include "types/BSEffectShaderPropertyFloatController.h"
#include "types/BSEffectShaderPropertyColorController.h"
#include "types/BSEffectShaderProperty.h"
#include "types/BSGeometry.h"
#include "types/BSLightingShaderProperty.h"
#include "types/BSShaderData.h"
#include "types/BSShaderProperty.h"
#include "NiAVObject.h"
#include "types/NiAlphaProperty.h"
#include "types/BSLightingShaderPropertyFloatController.h"
#include "types/BSLightingShaderPropertyUShortController.h"
#include "types/BSLightingShaderPropertyColorController.h"
#include "types/BSNiAlphaPropertyTestRefController.h"
#include "types/NiSkinInstance.h"
#include "types/BSWaterShaderProperty.h"
#include "NiPoint2.h"
#include "types/BSShaderMaterial.h"
#include "enums/BSGraphics.h"
#include "enums/BSVisit.h"
#include "enums/Json.h"
#include "types/BSShaderManager.h"

// @f4 0x1427bd630  bsshader/BSShaderData.cpp:265
namespace ns_BSShaderData_ctor {
extern "C" void BSTArrayBase_ctor(void* self) throw();
extern "C" void BSTArrayHeapAllocator_ctor(void* self) throw();

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* text) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    void* handle;
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};


struct NiPoint2 {
    NiPoint2() {}
    NiPoint2(float xx, float yy) : x(xx), y(yy) {}

    float x;
    float y;
};

extern "C" NiColor NiColor_BLACK;
extern "C" NiColorA NiColorA_BLACK;
extern "C" NiColor NiColor_GREY;

struct NiAlphaProperty {
    enum AlphaFunction : int {};
    enum TestFunction : int {};
};

struct BSGraphics {
    enum TextureAddressMode : int {};
};

class BSShaderTextureSet;

template <class T, class Allocator>
struct BSTArray {
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

inline const BSFixedString& BSShaderDataEmptyPath() {
    static BSFixedString empty("");
    return empty;
}

class BSShaderData : public BSIntrusiveRefCounted {
public:
    enum LightingShaderEnum : int {};

    BSShaderData();

    LightingShaderEnum eLightingShader;
    bool bSpecularEnabled;
    NiColor SpecularColor;
    float fSpecularMult;
    NiColor EmittanceColor;
    float fEmittanceColorScale;
    float fLightingInfluence;
    unsigned char ucEnvmapMinLOD;
    float fSmoothness;
    float fFresnelPower_ShaderDataEntry;
    float fWetnessControl_SpecScale_ShaderDataEntry;
    float fWetnessControl_SpecPowerScale_ShaderDataEntry;
    float fWetnessControl_SpecMin_ShaderDataEntry;
    float fWetnessControl_EnvMapScale_ShaderDataEntry;
    float fWetnessControl_FresnelPower_ShaderDataEntry;
    float fWetnessControl_Metalness_ShaderDataEntry;
    bool bWetnessControl_ScreenSpaceReflections;
    BSFixedString rootMaterialPath;
    float fAlpha;
    float fEmittanceMult;
    float fLookupScale;
    bool bEmitEnabled;
    BSFixedString materialPath;
    bool bAlphaBlend;
    NiAlphaProperty::AlphaFunction eAlphaSrcBlendMode;
    NiAlphaProperty::AlphaFunction eAlphaDestBlendMode;
    bool bAlphaTest;
    NiAlphaProperty::TestFunction eAlphaTestFunction;
    unsigned char ucAlphaTestRef;
    bool bEnableEditorAlphaRef;
    bool bVertexColors;
    bool bVertexAlpha;
    bool bModelSpaceNormals;
    bool bDecal;
    bool bExternalEmittance;
    bool bHideSecret;
    bool bNoFade;
    bool bDismemberment;
    bool bFacegen;
    bool SkinTint;
    bool bHair;
    bool bTwoSided;
    bool bTree;
    bool bBloodEnabled;
    bool bUniqueAlphaProperty;
    bool bEffectLightingEnabled;
    bool bCastShadows;
    bool bReceiveShadows;
    bool bDissolveFade;
    bool bGlowmap;
    bool bAssumeShadowmask;
    bool bScreenSpaceReflections;
    bool bNonOccluder;
    bool bSkewSpecularAlpha;
    bool Tessellate;
    bool bBackLighting;
    bool bSubSurfaceLighting;
    bool bRimLighting;
    float fSubSurfaceRolloff;
    float fRimPower;
    float fBackLightPower;
    bool bAnisoLighting;
    bool bZBufferWrite;
    bool bZBufferTest;
    bool bRefraction;
    float fRefractionPower;
    bool bRefractionFalloff;
    BSTArray<BSLightingShaderPropertyFloatController*, BSTArrayHeapAllocator> pLightingFloatControllerA;
    BSTArray<BSLightingShaderPropertyUShortController*, BSTArrayHeapAllocator> pLightingUShortControllerA;
    BSTArray<BSLightingShaderPropertyColorController*, BSTArrayHeapAllocator> pLightingColorControllerA;
    BSTArray<BSEffectShaderPropertyFloatController*, BSTArrayHeapAllocator> pEffectFloatControllerA;
    BSTArray<BSEffectShaderPropertyColorController*, BSTArrayHeapAllocator> pEffectColorControllerA;
    BSNiAlphaPropertyTestRefController* pAlphaRefTestController;
    bool bParallax;
    bool bParallaxOcclusion;
    bool bMultiLayerParallax;
    float fParallaxOcclusionHeightScale;
    float fParallaxOcclusionMaxPasses;
    float fParallaxLayerThickness;
    float fParallaxRefractionScale;
    float fParallaxInnerLayerUScale;
    float fParallaxInnerLayerVScale;
    float fDisplacementTextureBias;
    float fDisplacementTextureScale;
    float fTessellationPNScale;
    float fTessellationFadeDistance;
    float fTessellationBaseFactor;
    bool bTessellationNeedsDominantUVs;
    bool bTessellationNeedsCrackFreeNormals;
    bool bEnvironmentMapping;
    bool bEnvironmentMappingEye;
    bool bEnvironmentMappingWindow;
    float fEnvironmentMappingMaskScale;
    int iSkyTYpe;
    bool bReflectionsEnabled;
    bool bSilhouetteReflectionsEnabled;
    bool bRefractionsEnabled;
    bool bDepthEnabled;
    bool bVertexUVEnabled;
    bool bVertexAlphaDepthEnabled;
    bool bFoggingEnabled;
    bool bFalloffEnabled;
    bool bRGBFalloffEnabled;
    NiColorA FalloffData;
    bool bSoftEnabled;
    float fSoftDepth;
    NiPoint2 UVoffset;
    NiPoint2 UVScale;
    bool bGrayscaleToPaletteColor;
    bool bGrayscaleToPaletteAlpha;
    NiColor HairTintColor;
    BSShaderTextureSet* spTextureSet;
    BSGraphics::TextureAddressMode eClampMode;
};

// src: PC_PDB_2019 0x1427bd630
BSShaderData::BSShaderData()
    : BSIntrusiveRefCounted(),
      eLightingShader(static_cast<LightingShaderEnum>(0)),
      bSpecularEnabled(false),
      SpecularColor(NiColor_BLACK),
      fSpecularMult(0.0f),
      EmittanceColor(NiColor_BLACK),
      fEmittanceColorScale(1.0f),
      fLightingInfluence(1.0f),
      ucEnvmapMinLOD(0),
      fSmoothness(1.0f),
      fFresnelPower_ShaderDataEntry(5.0f),
      fWetnessControl_SpecScale_ShaderDataEntry(-1.0f),
      fWetnessControl_SpecPowerScale_ShaderDataEntry(-1.0f),
      fWetnessControl_SpecMin_ShaderDataEntry(-1.0f),
      fWetnessControl_EnvMapScale_ShaderDataEntry(-1.0f),
      fWetnessControl_FresnelPower_ShaderDataEntry(-1.0f),
      fWetnessControl_Metalness_ShaderDataEntry(-1.0f),
      bWetnessControl_ScreenSpaceReflections(false),
      rootMaterialPath(),
      fAlpha(1.0f),
      fEmittanceMult(1.0f),
      fLookupScale(1.0f),
      bEmitEnabled(false),
      materialPath(BSShaderDataEmptyPath()),
      bAlphaBlend(false),
      eAlphaSrcBlendMode(static_cast<NiAlphaProperty::AlphaFunction>(6)),
      eAlphaDestBlendMode(static_cast<NiAlphaProperty::AlphaFunction>(7)),
      bAlphaTest(false),
      eAlphaTestFunction(static_cast<NiAlphaProperty::TestFunction>(4)),
      ucAlphaTestRef(0),
      bEnableEditorAlphaRef(false),
      bVertexColors(true),
      bVertexAlpha(false),
      bModelSpaceNormals(false),
      bDecal(false),
      bExternalEmittance(false),
      bHideSecret(false),
      bNoFade(false),
      bDismemberment(false),
      bFacegen(false),
      SkinTint(false),
      bHair(false),
      bTwoSided(false),
      bTree(false),
      bBloodEnabled(false),
      bUniqueAlphaProperty(false),
      bEffectLightingEnabled(false),
      bCastShadows(false),
      bReceiveShadows(false),
      bDissolveFade(false),
      bGlowmap(false),
      bAssumeShadowmask(false),
      bScreenSpaceReflections(false),
      bNonOccluder(false),
      bSkewSpecularAlpha(false),
      Tessellate(false),
      bBackLighting(false),
      bSubSurfaceLighting(false),
      bRimLighting(false),
      fSubSurfaceRolloff(0.0f),
      fRimPower(0.0f),
      fBackLightPower(0.0f),
      bAnisoLighting(false),
      bZBufferWrite(true),
      bZBufferTest(true),
      bRefraction(false),
      fRefractionPower(0.0f),
      bRefractionFalloff(false),
      pLightingFloatControllerA(),
      pLightingUShortControllerA(),
      pLightingColorControllerA(),
      pEffectFloatControllerA(),
      pEffectColorControllerA(),
      pAlphaRefTestController(nullptr),
      bParallax(false),
      bParallaxOcclusion(false),
      bMultiLayerParallax(false),
      fParallaxOcclusionHeightScale(1.0f),
      fParallaxOcclusionMaxPasses(4.0f),
      fParallaxLayerThickness(5.0f),
      fParallaxRefractionScale(1.0f),
      fParallaxInnerLayerUScale(1.0f),
      fParallaxInnerLayerVScale(1.0f),
      fDisplacementTextureBias(0.0f),
      fDisplacementTextureScale(0.0f),
      fTessellationPNScale(0.0f),
      fTessellationFadeDistance(0.0f),
      fTessellationBaseFactor(0.0f),
      bTessellationNeedsDominantUVs(false),
      bTessellationNeedsCrackFreeNormals(false),
      bEnvironmentMapping(false),
      bEnvironmentMappingEye(false),
      bEnvironmentMappingWindow(false),
      fEnvironmentMappingMaskScale(1.0f),
      iSkyTYpe(0),
      bReflectionsEnabled(false),
      bSilhouetteReflectionsEnabled(false),
      bRefractionsEnabled(false),
      bDepthEnabled(false),
      bVertexUVEnabled(false),
      bVertexAlphaDepthEnabled(false),
      bFoggingEnabled(false),
      bFalloffEnabled(false),
      bRGBFalloffEnabled(false),
      FalloffData(NiColorA_BLACK),
      bSoftEnabled(false),
      fSoftDepth(100.0f),
      UVoffset(0.0f, 0.0f),
      UVScale(1.0f, 1.0f),
      bGrayscaleToPaletteColor(false),
      bGrayscaleToPaletteAlpha(false),
      HairTintColor(NiColor_GREY),
      spTextureSet(nullptr),
      eClampMode(static_cast<BSGraphics::TextureAddressMode>(0))
{
}
}   // namespace ns_BSShaderData_ctor

// @f4 0x1427be080  bsshader/BSShaderData.cpp:399
namespace ns_BSShaderData_SetupShaderFlags {
struct NiTriShape;
struct BSTriShape;
struct ShapeDispatch {
  void (*baseMethods[10])();
  BSTriShape *(*asTriShape)(void *);
  void (*geometryMethods[5])();
  NiTriShape *(*asNiTriShape)(void *);
};
struct NiAVObject {
  ShapeDispatch *dispatch;
  unsigned char sceneObject[0x100];
  unsigned __int64 m_uFlags;
};
struct NiTriShapeData {
  unsigned char geometry[0x40];
  NiColorA* colors;
};
struct NiTriShape : NiAVObject {
  unsigned char geometryState[0x20];
  NiTriShapeData *data;
  NiSkinInstance* skin;
};
struct BSTriShape : NiAVObject {
  unsigned char geometryState[0x30];
  void *skin;
  void *rendererData;
  unsigned __int64 vertexDesc;
  unsigned ColorOffset() const {
    return static_cast<unsigned>((vertexDesc >> 22) & 60);
  }
};
extern void BSShaderProperty_SetFlag(BSShaderProperty *, unsigned int, bool);

void BSShaderData_SetupShaderFlags(BSShaderData &options, BSShaderProperty *apShaderProp,
                   NiAVObject *apObject, bool abCheckVertexColors, bool abSwap) {
  bool skinned = false;
  if (apObject) {
    if (apObject->dispatch->asNiTriShape(apObject)) {
      NiTriShape *geometry = static_cast<NiTriShape *>(apObject);
      skinned = geometry->skin != 0;
      if (abCheckVertexColors)
        options.bVertexColors = geometry->data->colors != 0;
    } else if (apObject->dispatch->asTriShape(apObject)) {
      BSTriShape *geometry = static_cast<BSTriShape *>(apObject);
      skinned = geometry->skin != 0;
      if (abCheckVertexColors)
        options.bVertexColors = geometry->ColorOffset() != 0;
    }
    if (options.bNonOccluder)
      apObject->m_uFlags |= 1ULL << 48;
    else
      apObject->m_uFlags &= ~(1ULL << 48);
  }
  BSShaderProperty_SetFlag(apShaderProp, 1, skinned);
  if (abCheckVertexColors)
    BSShaderProperty_SetFlag(apShaderProp, 37, options.bVertexColors);
  BSShaderProperty_SetFlag(apShaderProp, 7,
                options.bEnvironmentMapping && !options.bMultiLayerParallax);
  BSShaderProperty_SetFlag(apShaderProp, 10, options.bFacegen);
  BSShaderProperty_SetFlag(apShaderProp, 21, options.SkinTint);
  BSShaderProperty_SetFlag(apShaderProp, 12, options.bModelSpaceNormals);
  BSShaderProperty_SetFlag(apShaderProp, 15, options.bRefraction);
  BSShaderProperty_SetFlag(apShaderProp, 16, options.bRefractionFalloff);
  BSShaderProperty_SetFlag(apShaderProp, 18, options.bHair);
  if (!abSwap) {
    BSShaderProperty_SetFlag(apShaderProp, 26, options.bDecal);
    BSShaderProperty_SetFlag(apShaderProp, 27, options.bDecal);
  }
  BSShaderProperty_SetFlag(apShaderProp, 31, options.bZBufferTest);
  BSShaderProperty_SetFlag(apShaderProp, 32, options.bZBufferWrite);
  BSShaderProperty_SetFlag(apShaderProp, 20, options.bHideSecret);
  BSShaderProperty_SetFlag(apShaderProp, 35, options.bNoFade);
  BSShaderProperty_SetFlag(apShaderProp, 47, options.bDismemberment);
  BSShaderProperty_SetFlag(apShaderProp, 62, options.bEffectLightingEnabled);
  BSShaderProperty_SetFlag(apShaderProp, 6, options.bFalloffEnabled);
  BSShaderProperty_SetFlag(apShaderProp, 8, options.bRGBFalloffEnabled);
  BSShaderProperty_SetFlag(apShaderProp, 56, options.bMultiLayerParallax);
  BSShaderProperty_SetFlag(apShaderProp, 61, options.bTree);
  BSShaderProperty_SetFlag(apShaderProp, 49, options.bBloodEnabled);
  BSShaderProperty_SetFlag(apShaderProp, 30, options.bSoftEnabled);
  BSShaderProperty_SetFlag(apShaderProp, 4, options.bGrayscaleToPaletteColor);
  BSShaderProperty_SetFlag(apShaderProp, 5, options.bGrayscaleToPaletteAlpha);
  BSShaderProperty_SetFlag(apShaderProp, 53, options.bAnisoLighting);
  BSShaderProperty_SetFlag(apShaderProp, 9, options.bCastShadows);
  BSShaderProperty_SetFlag(apShaderProp, 19, options.bDissolveFade);
  BSShaderProperty_SetFlag(apShaderProp, 38, options.bGlowmap);
  BSShaderProperty_SetFlag(apShaderProp, 36, options.bTwoSided);
  BSShaderProperty_SetFlag(apShaderProp, 0, options.bSpecularEnabled);
  BSShaderProperty_SetFlag(apShaderProp, 29, options.bExternalEmittance);
  BSShaderProperty_SetFlag(apShaderProp, 25, options.Tessellate);
  BSShaderProperty_SetFlag(apShaderProp, 54, options.bSkewSpecularAlpha);
}
}   // namespace ns_BSShaderData_SetupShaderFlags

// @f4 0x1427be450  bsshader/BSShaderData.cpp:526


void BSShaderData::SetupWaterShaderFlags(BSWaterShaderProperty* target)
{
    if (bReflectionsEnabled)
        target->uiWaterFlags |= 0x40;
    else
        target->uiWaterFlags &= ~0x40u;

    if (bRefractionsEnabled)
        target->uiWaterFlags |= 0x80;
    else
        target->uiWaterFlags &= ~0x80u;

    if (bDepthEnabled)
        target->uiWaterFlags |= 4;
    else
        target->uiWaterFlags &= ~4u;

    if (bVertexUVEnabled)
        target->uiWaterFlags |= 0x100;
    else
        target->uiWaterFlags &= ~0x100u;

    if (bVertexAlphaDepthEnabled)
        target->uiWaterFlags |= 0x200;
    else
        target->uiWaterFlags &= ~0x200u;
}


// @f4 0x1427be690  bsshader/BSShaderData.cpp:478
// src: PC_PDB_2019 BSShaderData::SetupTexturesLightingShader (bsshaderdata.cpp:478)
namespace ns_BSShaderData_SetupTexturesLightingShader {
// src: BSShaderData::ApplyMaterialData calls this method by name in ns_BSShaderData_ApplyMaterialData.
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis(uint64_t, uint64_t) = 0;
};

uint32_t SetupTexturesLightingShader(BSShaderData* self, uint64_t apShaderProp)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<char*>(self) + 0x1d0);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(apShaderProp + 0x58);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value171 + 0x78);
    if (!(value241 == value101)) {
        if (!(value101 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value101)->value);
        }
        *reinterpret_cast<uint64_t*>(value171 + 0x78) = value101;
        if (!(value241 == 0)) {
            const uint32_t atomicValue541 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value241)->value));
            if (!(atomicValue541 != 0)) {
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value241);
                reinterpret_cast<NiRefObject*>(value241)->DeleteThis(apShaderProp, value171);
            }
        }
    }
    const uint64_t value661 = *reinterpret_cast<const uint64_t*>(apShaderProp + 0x58);
    const uint32_t value701 = self->eClampMode;
    *reinterpret_cast<uint32_t*>(value661 + 0x70) = value701;
    return value701;
}
}   // namespace ns_BSShaderData_SetupTexturesLightingShader

// @f4 0x1427bef50  bsshader/BSShaderData.cpp:543
namespace ns_BSShaderData_SetupTexturesTallGrassShader {
struct BSShaderTextureSet {
    virtual void Unknown00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void GetTextureFilenameFS();
    virtual const char* GetName(uint32_t flags);
};

struct BSShaderData {
    uint8_t base[0x1d0];
    BSShaderTextureSet* spTextureSet;
};

class BSFixedString {
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

void BSFixedString_operator_assign(BSFixedString* destination, const BSFixedString& source) throw();

struct BSGrassShaderProperty {
    uint8_t base[0xe8];
    BSFixedString TextureFilename;
};

// Copies the diffuse texture's name from the source into the destination.
// BSShaderData::SetupTexturesTallGrassShader  // src: PDB 1.10.155
void BSShaderData_SetupTexturesTallGrassShader(BSShaderData* owner, BSGrassShaderProperty* pTGShaderProp)
{
    if (owner->spTextureSet) {
        BSFixedString_operator_assign(&pTGShaderProp->TextureFilename, BSFixedString(owner->spTextureSet->GetName(0)));
    }
}
}   // namespace ns_BSShaderData_SetupTexturesTallGrassShader

// @f4 0x1427befb0  bsshader/BSShaderData.cpp:556
namespace ns_BSShaderData_SetupTexturesSkyShader {
extern "C" void* BSFixedString_ctor_char(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSFixedString_operator_assign(void* self, void* str);

class BSShaderTextureSet;

extern "C" void BSShaderData_SetupTexturesSkyShader(BSShaderData* self, uint8_t* pSkyShaderProp)
{
    void* ptr = self->spTextureSet;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        const char* name = reinterpret_cast<const char* (*)(void*, int)>(vtbl[0x148 / 8])(ptr, 0);
        uint8_t buf[8];
        void* ret = BSFixedString_ctor_char(buf, name);
        BSFixedString_operator_assign(pSkyShaderProp + 0x98, ret);
        BSFixedString_dtor(buf);
    }
}
}   // namespace ns_BSShaderData_SetupTexturesSkyShader

// @f4 0x1427bf030  bsshader/BSShaderData.cpp:2194
namespace ns_BSShaderData_LoadBinary {


// A heap array of controller pointers: the allocator block, then the element count.
struct ControllerArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
};

struct StringPoolEntry;

// A pooled string.  src: symbol map (the bound path reader's signature names this type)
struct BSFixedString {
  StringPoolEntry *pData;
  const char *Text() const;
  uint32_t Length() const;
};

// src: RTTI
struct BSShaderTextureSet;

// The virtual table of the texture set, one named entry per slot.
struct TextureSetDispatch {
  const void *destructor;
  // reasoned name: called when the last reference goes away
  void (*unk08)(BSShaderTextureSet *);
  const void *unk010;
  const void *unk018;
  const void *unk020;
  const void *unk028;
  const void *unk030;
  const void *unk038;
  const void *unk040;
  const void *unk048;
  const void *unk050;
  const void *unk058;
  const void *unk060;
  const void *unk068;
  const void *unk070;
  const void *unk078;
  const void *unk080;
  const void *unk088;
  const void *unk090;
  const void *unk098;
  const void *unk0a0;
  const void *unk0a8;
  const void *unk0b0;
  const void *unk0b8;
  const void *unk0c0;
  const void *unk0c8;
  const void *unk0d0;
  const void *unk0d8;
  const void *unk0e0;
  const void *unk0e8;
  const void *unk0f0;
  const void *unk0f8;
  const void *unk100;
  const void *unk108;
  const void *unk110;
  const void *unk118;
  const void *unk120;
  const void *unk128;
  const void *unk130;
  const void *unk138;
  const void *unk140;
  const void *unk148;
  const void *unk150;
  const void *unk158;
  // reasoned name: stores the path of one texture slot
  void (*unk160)(BSShaderTextureSet *, int32_t, const char *);
};

// The texture set a material owns.
struct BSShaderTextureSet {
  const TextureSetDispatch *dispatch;
  long refCount;
  BSFixedString paths[10];

  uint32_t IncRef() { return (uint32_t)_InterlockedIncrement(&refCount); }

  uint32_t DecRef() {
    uint32_t remaining = (uint32_t)_InterlockedDecrement(&refCount);
    if (remaining == 0)
      dispatch->unk08(this);
    return remaining;
  }
};

// The serialized state of one shader material.
// src: PC_PDB_2019 0x1427bf030
struct BSShaderData {
  uint32_t refCount;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eLightingShader;
  // src: PC_PDB_2019 0x1427bf030
  bool bSpecularEnabled;
  // src: PC_PDB_2019 0x1427bf030
  NiColor SpecularColor;
  // src: PC_PDB_2019 0x1427bf030
  float fSpecularMult;
  // src: PC_PDB_2019 0x1427bf030
  NiColor EmittanceColor;
  // src: PC_PDB_2019 0x1427bf030
  float fEmittanceColorScale;
  // src: PC_PDB_2019 0x1427bf030
  float fLightingInfluence;
  // src: PC_PDB_2019 0x1427bf030
  uint8_t ucEnvmapMinLOD;
  // src: PC_PDB_2019 0x1427bf030
  float fSmoothness;
  // src: PC_PDB_2019 0x1427bf030
  float fFresnelPower_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_SpecScale_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_SpecPowerScale_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_SpecMin_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_EnvMapScale_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_FresnelPower_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_Metalness_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  bool bWetnessControl_ScreenSpaceReflections;
  // src: PC_PDB_2019 0x1427bf030
  BSFixedString rootMaterialPath;
  // src: PC_PDB_2019 0x1427bf030
  float fAlpha;
  // src: PC_PDB_2019 0x1427bf030
  float fEmittanceMult;
  // src: PC_PDB_2019 0x1427bf030
  float fLookupScale;
  // src: PC_PDB_2019 0x1427bf030
  bool bEmitEnabled;
  // src: PC_PDB_2019 0x1427bf030
  BSFixedString materialPath;
  // src: PC_PDB_2019 0x1427bf030
  bool bAlphaBlend;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eAlphaSrcBlendMode;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eAlphaDestBlendMode;
  // src: PC_PDB_2019 0x1427bf030
  bool bAlphaTest;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eAlphaTestFunction;
  // src: PC_PDB_2019 0x1427bf030
  uint8_t ucAlphaTestRef;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnableEditorAlphaRef;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexColors;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexAlpha;
  // src: PC_PDB_2019 0x1427bf030
  bool bModelSpaceNormals;
  // src: PC_PDB_2019 0x1427bf030
  bool bDecal;
  // src: PC_PDB_2019 0x1427bf030
  bool bExternalEmittance;
  // src: PC_PDB_2019 0x1427bf030
  bool bHideSecret;
  // src: PC_PDB_2019 0x1427bf030
  bool bNoFade;
  // src: PC_PDB_2019 0x1427bf030
  bool bDismemberment;
  // src: PC_PDB_2019 0x1427bf030
  bool bFacegen;
  // src: PC_PDB_2019 0x1427bf030
  bool SkinTint;
  // src: PC_PDB_2019 0x1427bf030
  bool bHair;
  // src: PC_PDB_2019 0x1427bf030
  bool bTwoSided;
  // src: PC_PDB_2019 0x1427bf030
  bool bTree;
  // src: PC_PDB_2019 0x1427bf030
  bool bBloodEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bUniqueAlphaProperty;
  // src: PC_PDB_2019 0x1427bf030
  bool bEffectLightingEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bCastShadows;
  // src: PC_PDB_2019 0x1427bf030
  bool bReceiveShadows;
  // src: PC_PDB_2019 0x1427bf030
  bool bDissolveFade;
  // src: PC_PDB_2019 0x1427bf030
  bool bGlowmap;
  // src: PC_PDB_2019 0x1427bf030
  bool bAssumeShadowmask;
  // src: PC_PDB_2019 0x1427bf030
  bool bScreenSpaceReflections;
  // src: PC_PDB_2019 0x1427bf030
  bool bNonOccluder;
  // src: PC_PDB_2019 0x1427bf030
  bool bSkewSpecularAlpha;
  // src: PC_PDB_2019 0x1427bf030
  bool Tessellate;
  // src: PC_PDB_2019 0x1427bf030
  bool bBackLighting;
  // src: PC_PDB_2019 0x1427bf030
  bool bSubSurfaceLighting;
  // src: PC_PDB_2019 0x1427bf030
  bool bRimLighting;
  // src: PC_PDB_2019 0x1427bf030
  float fSubSurfaceRolloff;
  // src: PC_PDB_2019 0x1427bf030
  float fRimPower;
  // src: PC_PDB_2019 0x1427bf030
  float fBackLightPower;
  // src: PC_PDB_2019 0x1427bf030
  bool bAnisoLighting;
  // src: PC_PDB_2019 0x1427bf030
  bool bZBufferWrite;
  // src: PC_PDB_2019 0x1427bf030
  bool bZBufferTest;
  // src: PC_PDB_2019 0x1427bf030
  bool bRefraction;
  // src: PC_PDB_2019 0x1427bf030
  float fRefractionPower;
  // src: PC_PDB_2019 0x1427bf030
  bool bRefractionFalloff;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray pLightingFloatControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray pLightingUShortControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray pLightingColorControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray pEffectFloatControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray pEffectColorControllerA;
  // src: PC_PDB_2019 0x1427bf030
  BSNiAlphaPropertyTestRefController* pAlphaRefTestController;
  // src: PC_PDB_2019 0x1427bf030
  bool bParallax;
  // src: PC_PDB_2019 0x1427bf030
  bool bParallaxOcclusion;
  // src: PC_PDB_2019 0x1427bf030
  bool bMultiLayerParallax;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxOcclusionHeightScale;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxOcclusionMaxPasses;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxLayerThickness;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxRefractionScale;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxInnerLayerUScale;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxInnerLayerVScale;
  // src: PC_PDB_2019 0x1427bf030
  float fDisplacementTextureBias;
  // src: PC_PDB_2019 0x1427bf030
  float fDisplacementTextureScale;
  // src: PC_PDB_2019 0x1427bf030
  float fTessellationPNScale;
  // src: PC_PDB_2019 0x1427bf030
  float fTessellationFadeDistance;
  // src: PC_PDB_2019 0x1427bf030
  float fTessellationBaseFactor;
  // src: PC_PDB_2019 0x1427bf030
  bool bTessellationNeedsDominantUVs;
  // src: PC_PDB_2019 0x1427bf030
  bool bTessellationNeedsCrackFreeNormals;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnvironmentMapping;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnvironmentMappingEye;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnvironmentMappingWindow;
  // src: PC_PDB_2019 0x1427bf030
  float fEnvironmentMappingMaskScale;
  // src: PC_PDB_2019 0x1427bf030
  int32_t iSkyTYpe;
  // src: PC_PDB_2019 0x1427bf030
  bool bReflectionsEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bSilhouetteReflectionsEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bRefractionsEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bDepthEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexUVEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexAlphaDepthEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bFoggingEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bFalloffEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bRGBFalloffEnabled;
  // src: PC_PDB_2019 0x1427bf030
  NiColorA FalloffData;
  // src: PC_PDB_2019 0x1427bf030
  bool bSoftEnabled;
  // src: PC_PDB_2019 0x1427bf030
  float fSoftDepth;
  // src: PC_PDB_2019 0x1427bf030
  NiPoint2 UVoffset;
  // src: PC_PDB_2019 0x1427bf030
  NiPoint2 UVScale;
  // src: PC_PDB_2019 0x1427bf030
  bool bGrayscaleToPaletteColor;
  // src: PC_PDB_2019 0x1427bf030
  bool bGrayscaleToPaletteAlpha;
  // src: PC_PDB_2019 0x1427bf030
  NiColor HairTintColor;
  // src: PC_PDB_2019 0x1427bf030
  BSShaderTextureSet *spTextureSet;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eClampMode;
};
static_assert(sizeof(BSShaderData) == 480, "shader data size");

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const char *BSShaderDataUtils_DefaultRootMaterialName;
extern const NiColor NiColor_BLACK;

void MemoryManager_UpdateInitState(void *, int *);
void *MemoryManager_Allocate(void *, size_t, uint32_t, bool);
BSShaderTextureSet *BSShaderTextureSet_ctor(void *);
void BSFixedString_ctor(BSFixedString *);
BSFixedString *BSFixedString_ctor_char(BSFixedString *, const char *);
BSFixedString *BSFixedString_operator_assign_2(BSFixedString *destination, BSFixedString *source);
const char *BSFixedString_QString(const BSFixedString *);
void BSFixedString_dtor(BSFixedString *);
void BSFixedString_operator_shl(BSFixedString *, const char *);
uint32_t BSFixedString_QLength(const BSFixedString *);

inline const char *BSFixedString::Text() const { return BSFixedString_QString(this); }

inline uint32_t BSFixedString::Length() const { return BSFixedString_QLength(this); }

// A read cursor over a block of serialized bytes.  src: symbol map (the bound colour and path
// readers' signatures name this type)
struct ScrapStreamer {
  const uint8_t *BufferA;
  const uint8_t *end;
  const uint8_t *pLoc;

  void ReadByte(uint8_t &value) {
    value = *pLoc;
    ++pLoc;
  }

  // Scalars are stored byte by byte.
  template <class T> void Read(T &value) {
    uint8_t *bytes = reinterpret_cast<uint8_t *>(&value);
    for (size_t index = 0; index < sizeof(T); ++index)
      ReadByte(bytes[index]);
  }

  // A path is a length followed by that many characters; an empty one leaves the destination alone.
  void ReadPath(BSFixedString &path) {
    uint32_t length;
    Read(length);
    if (length != 0) {
      BSFixedString temporary;
      BSFixedString *decoded =
          BSFixedString_ctor_char(&temporary, reinterpret_cast<const char *>(pLoc));
      BSFixedString_operator_assign_2(&path, decoded);
      BSFixedString_dtor(&temporary);
      pLoc += length;
    }
  }
};

ScrapStreamer *BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiColor(ScrapStreamer *, void *);
ScrapStreamer *BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_BSFixedString(ScrapStreamer *, BSFixedString *);

// Reads one texture path and hands it to the texture set.
inline void ReadTexture(ScrapStreamer *reader, BSFixedString &texName,
                        BSShaderData *shaderData, int32_t slot) {
  reader->ReadPath(texName);
  BSShaderTextureSet *textures = shaderData->spTextureSet;
  const TextureSetDispatch *dispatch = textures->dispatch;
  const char *text = texName.Text();
  dispatch->unk160(textures, slot, text);
}

// BSShaderData::LoadBinary: fills the material from its binary form; effect materials are type 0, lighting
// materials type 8.
// src: PC_PDB_2019 0x1427bf030
void BSShaderData_LoadBinary(BSShaderData *shaderData, ScrapStreamer &arStreamer,
                   uint32_t aeShaderType) {
  // src: PC_PDB_2019 0x1427bf030
  BSFixedString texName;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t version = 0;
  BSFixedString_ctor(&texName);
  if (!shaderData->spTextureSet) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSShaderTextureSet), 0, false);
    BSShaderTextureSet *textures = storage ? BSShaderTextureSet_ctor(storage) : nullptr;
    BSShaderTextureSet *oldTextures = shaderData->spTextureSet;
    if (oldTextures != textures) {
      if (textures)
        textures->IncRef();
      shaderData->spTextureSet = textures;
      if (oldTextures)
        oldTextures->DecRef();
    }
  }

  uint32_t signature;
  arStreamer.Read(signature);
  arStreamer.Read(version);
  arStreamer.Read(shaderData->eClampMode);
  arStreamer.Read(shaderData->UVoffset.x);
  arStreamer.Read(shaderData->UVoffset.y);
  arStreamer.Read(shaderData->UVScale.x);
  arStreamer.Read(shaderData->UVScale.y);
  arStreamer.Read(shaderData->fAlpha);
  arStreamer.Read(shaderData->bAlphaBlend);
  arStreamer.Read(shaderData->eAlphaSrcBlendMode);
  arStreamer.Read(shaderData->eAlphaDestBlendMode);
  arStreamer.Read(shaderData->ucAlphaTestRef);
  arStreamer.Read(shaderData->bAlphaTest);
  arStreamer.Read(shaderData->bZBufferWrite);
  arStreamer.Read(shaderData->bZBufferTest);
  arStreamer.Read(shaderData->bScreenSpaceReflections);
  arStreamer.Read(shaderData->bWetnessControl_ScreenSpaceReflections);
  arStreamer.Read(shaderData->bDecal);
  arStreamer.Read(shaderData->bTwoSided);
  arStreamer.Read(shaderData->bNoFade);
  arStreamer.Read(shaderData->bNonOccluder);
  arStreamer.Read(shaderData->bRefraction);
  arStreamer.Read(shaderData->bRefractionFalloff);
  arStreamer.Read(shaderData->fRefractionPower);
  arStreamer.Read(shaderData->bEnvironmentMapping);
  arStreamer.Read(shaderData->fEnvironmentMappingMaskScale);
  arStreamer.Read(shaderData->bGrayscaleToPaletteColor);


  if (aeShaderType == BSShaderManager::BSSM_SHADER_EFFECT) {
    shaderData->bNonOccluder = shaderData->bNonOccluder || !shaderData->bZBufferWrite;
    ReadTexture(&arStreamer, texName, shaderData, 0);
    ReadTexture(&arStreamer, texName, shaderData, 1);
    ReadTexture(&arStreamer, texName, shaderData, 2);
    ReadTexture(&arStreamer, texName, shaderData, 3);
    ReadTexture(&arStreamer, texName, shaderData, 4);
    arStreamer.Read(shaderData->bBloodEnabled);
    arStreamer.Read(shaderData->bEffectLightingEnabled);
    arStreamer.Read(shaderData->bFalloffEnabled);
    arStreamer.Read(shaderData->bRGBFalloffEnabled);
    arStreamer.Read(shaderData->bGrayscaleToPaletteAlpha);
    arStreamer.Read(shaderData->bSoftEnabled);
    arStreamer.Read(shaderData->EmittanceColor.r);
    arStreamer.Read(shaderData->EmittanceColor.g);
    arStreamer.Read(shaderData->EmittanceColor.b);
    arStreamer.Read(shaderData->fEmittanceColorScale);
    arStreamer.Read(shaderData->FalloffData.r);
    arStreamer.Read(shaderData->FalloffData.g);
    arStreamer.Read(shaderData->FalloffData.b);
    arStreamer.Read(shaderData->FalloffData.a);
    arStreamer.Read(shaderData->fLightingInfluence);
    arStreamer.Read(shaderData->ucEnvmapMinLOD);
    arStreamer.Read(shaderData->fSoftDepth);
  } else if (aeShaderType == BSShaderManager::BSSM_SHADER_LIGHTING) {
    ReadTexture(&arStreamer, texName, shaderData, 0);
    ReadTexture(&arStreamer, texName, shaderData, 1);
    ReadTexture(&arStreamer, texName, shaderData, 7);
    ReadTexture(&arStreamer, texName, shaderData, 3);
    ReadTexture(&arStreamer, texName, shaderData, 4);
    ReadTexture(&arStreamer, texName, shaderData, 2);
    ReadTexture(&arStreamer, texName, shaderData, 6);
    ReadTexture(&arStreamer, texName, shaderData, 5);
    ReadTexture(&arStreamer, texName, shaderData, 8);
    arStreamer.Read(shaderData->bEnableEditorAlphaRef);
    arStreamer.Read(shaderData->bRimLighting);
    arStreamer.Read(shaderData->fRimPower);
    arStreamer.Read(shaderData->fBackLightPower);
    arStreamer.Read(shaderData->bSubSurfaceLighting);
    arStreamer.Read(shaderData->fSubSurfaceRolloff);
    arStreamer.Read(shaderData->bSpecularEnabled);
    ScrapStreamer *section = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiColor(&arStreamer, &shaderData->SpecularColor);
    section->Read(shaderData->fSpecularMult);
    section->Read(shaderData->fSmoothness);
    section->Read(shaderData->fFresnelPower_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_SpecScale_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_SpecPowerScale_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_SpecMin_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_EnvMapScale_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_FresnelPower_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_Metalness_ShaderDataEntry);
    BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_BSFixedString(&arStreamer, &shaderData->rootMaterialPath);
    if (shaderData->rootMaterialPath.Length() == 0)
      BSFixedString_operator_shl(&shaderData->rootMaterialPath, BSShaderDataUtils_DefaultRootMaterialName);
    arStreamer.Read(shaderData->bAnisoLighting);
    arStreamer.Read(shaderData->bEmitEnabled);
    if (shaderData->bEmitEnabled) {
      arStreamer.Read(shaderData->EmittanceColor.r);
      arStreamer.Read(shaderData->EmittanceColor.g);
      arStreamer.Read(shaderData->EmittanceColor.b);
    } else {
      shaderData->EmittanceColor = NiColor_BLACK;
    }
    arStreamer.Read(shaderData->fEmittanceMult);
    arStreamer.Read(shaderData->bModelSpaceNormals);
    arStreamer.Read(shaderData->bExternalEmittance);
    arStreamer.Read(shaderData->bBackLighting);
    arStreamer.Read(shaderData->bReceiveShadows);
    arStreamer.Read(shaderData->bHideSecret);
    arStreamer.Read(shaderData->bCastShadows);
    arStreamer.Read(shaderData->bDissolveFade);
    arStreamer.Read(shaderData->bAssumeShadowmask);
    arStreamer.Read(shaderData->bGlowmap);
    arStreamer.Read(shaderData->bEnvironmentMappingWindow);
    arStreamer.Read(shaderData->bEnvironmentMappingEye);
    arStreamer.Read(shaderData->bHair);
    section = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiColor(&arStreamer, &shaderData->HairTintColor);
    section->Read(shaderData->bTree);
    section->Read(shaderData->bFacegen);
    section->Read(shaderData->SkinTint);
    section->Read(shaderData->Tessellate);
    section->Read(shaderData->fDisplacementTextureBias);
    section->Read(shaderData->fDisplacementTextureScale);
    section->Read(shaderData->fTessellationPNScale);
    section->Read(shaderData->fTessellationBaseFactor);
    section->Read(shaderData->fTessellationFadeDistance);
    section->Read(shaderData->fLookupScale);
    if (version >= 1) {
      arStreamer.Read(shaderData->bSkewSpecularAlpha);
    }
  }
  BSFixedString_dtor(&texName);
}
}   // namespace ns_BSShaderData_LoadBinary

// @f4 0x1427c0720  bsshader/BSShaderData.cpp:2309
namespace ns_BSShaderData_SaveBinary {


struct BSShaderTextureSet {
    const void* const* dispatch;

    const BSFixedString* GetPath(int32_t index) const
    {
        typedef const BSFixedString* (*GetTexturePath)(const BSShaderTextureSet*, int32_t);
        return reinterpret_cast<GetTexturePath>(dispatch[40])(this, index);
    }

};

struct BSShaderData {
    const void* dispatch;
    bool bSpecularEnabled;
    NiColor SpecularColor;
    float fSpecularMult;
    NiColor EmittanceColor;
    float fEmittanceColorScale;
    float fLightingInfluence;
    uint8_t ucEnvmapMinLOD;
    float fSmoothness;
    float fFresnelPower_ShaderDataEntry;
    float fWetnessControl_SpecScale_ShaderDataEntry;
    float fWetnessControl_SpecPowerScale_ShaderDataEntry;
    float fWetnessControl_SpecMin_ShaderDataEntry;
    float fWetnessControl_EnvMapScale_ShaderDataEntry;
    float fWetnessControl_FresnelPower_ShaderDataEntry;
    float fWetnessControl_Metalness_ShaderDataEntry;
    bool bWetnessControl_ScreenSpaceReflections;
    BSFixedString rootMaterialPath;
    float fAlpha;
    float fEmittanceMult;
    float fLookupScale;
    bool bEmitEnabled;
    std::aligned_storage<0xb, 1>::type materialState6d;
    bool bAlphaBlend;
    uint32_t eAlphaSrcBlendMode;
    uint32_t eAlphaDestBlendMode;
    bool bAlphaTest;
    std::aligned_storage<0x7, 1>::type materialState85;
    uint8_t ucAlphaTestRef;
    bool bEnableEditorAlphaRef;
    std::aligned_storage<0x2, 1>::type materialState8e;
    bool bModelSpaceNormals;
    bool bDecal;
    bool bExternalEmittance;
    bool bHideSecret;
    bool bNoFade;
    std::aligned_storage<1, 1>::type materialState95;
    bool bFacegen;
    bool SkinTint;
    bool bHair;
    bool bTwoSided;
    bool bTree;
    bool bBloodEnabled;
    std::aligned_storage<1, 1>::type materialState9c;
    bool bEffectLightingEnabled;
    bool bCastShadows;
    bool bReceiveShadows;
    bool bDissolveFade;
    bool bGlowmap;
    bool bAssumeShadowmask;
    bool bScreenSpaceReflections;
    bool bNonOccluder;
    bool bSkewSpecularAlpha;
    bool Tessellate;
    bool bBackLighting;
    bool bSubSurfaceLighting;
    bool bRimLighting;
    float fSubSurfaceRolloff;
    float fRimPower;
    float fBackLightPower;
    bool bAnisoLighting;
    bool bZBufferWrite;
    bool bZBufferTest;
    bool bRefraction;
    float fRefractionPower;
    bool bRefractionFalloff;
    std::aligned_storage<0x8b, 1>::type materialStatec1;
    float fParallaxOcclusionHeightScale;
    float fParallaxOcclusionMaxPasses;
    float fParallaxLayerThickness;
    float fParallaxRefractionScale;
    float fParallaxInnerLayerUScale;
    float fParallaxInnerLayerVScale;
    float fDisplacementTextureBias;
    float fDisplacementTextureScale;
    float fTessellationPNScale;
    float fTessellationFadeDistance;
    float fTessellationBaseFactor;
    bool bTessellationNeedsDominantUVs;
    bool bTessellationNeedsCrackFreeNormals;
    bool bEnvironmentMapping;
    bool bEnvironmentMappingEye;
    bool bEnvironmentMappingWindow;
    float fEnvironmentMappingMaskScale;
    std::aligned_storage<0xb, 1>::type materialState184;
    bool bFalloffEnabled;
    bool bRGBFalloffEnabled;
    float FalloffData_r;
    float FalloffData_g;
    float FalloffData_b;
    float FalloffData_a;
    bool bSoftEnabled;
    float fSoftDepth;
    float UVoffset_x;
    float UVoffset_y;
    float UVScale_x;
    float UVScale_y;
    bool bGrayscaleToPaletteColor;
    bool bGrayscaleToPaletteAlpha;
    NiColor HairTintColor;
    BSShaderTextureSet* spTextureSet;
    uint32_t eClampMode;
};

extern const char* BSShaderDataUtils_DefaultRootMaterialName;
void BSFixedString_ctor(BSFixedString*);
const char* BSFixedString_QString(const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);
void BSFixedString_operator_shl(BSFixedString*, const char*);
uint32_t BSFixedString_QLength(const BSFixedString*);

struct ScrapStreamer {
    uint8_t* BufferA;
    uint8_t* end;
    uint8_t* pLoc;

    template<class T> void Write(T value) {
        const uint8_t* source = reinterpret_cast<const uint8_t*>(&value);
        for (size_t i = 0; i < sizeof(T); ++i) {
            *pLoc = *source++;
            ++pLoc;
        }
    }

    ScrapStreamer& operator<<(NiColor color) {
        const uint8_t* source = reinterpret_cast<const uint8_t*>(&color);
        for (size_t i = 0; i < sizeof(color); ++i) {
            *pLoc = *source++;
            ++pLoc;
        }
        return *this;
    }

    template<class T> ScrapStreamer& operator<<(const T& field) {
        Write(field);
        return *this;
    }

    void WritePath(const BSFixedString& path) {
        uint32_t length = BSFixedString_QLength(&path) + 1;
        const char* text = BSFixedString_QString(&path);
        Write(length);
        for (uint32_t i = 0; i < length; ++i) {
            *pLoc = *text++;
            ++pLoc;
        }
    }
};

extern void BSFixedString_operator_assign(BSFixedString*, const BSFixedString*);
extern ScrapStreamer* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(ScrapStreamer*, const BSFixedString*);
extern bool operator_eq_BSFixedString_char(const BSFixedString*, const char*);
extern const BSFixedString* BSFixedString_QEmptyString();

inline void RelativePath(BSFixedString& output, const BSFixedString* path) {
    BSFixedString_ctor(&output);
    if (BSFixedString_QLength(path) && (*BSFixedString_QString(path) == '\\' || *BSFixedString_QString(path) == '/'))
        BSFixedString_operator_shl(&output, BSFixedString_QString(path) + 1);
    else
        BSFixedString_operator_assign(&output, path);
}

void BSShaderData_SaveBinary(const BSShaderData* material, ScrapStreamer* arStreamer, uint32_t aeShaderType)
{
    arStreamer->Write('B');
    arStreamer->Write('G');
    if (aeShaderType == BSShaderManager::BSSM_SHADER_EFFECT)
        arStreamer->Write('E');
    else
        arStreamer->Write('S');
    arStreamer->Write('M');
    arStreamer->Write(uint32_t(2));
    arStreamer->Write(material->eClampMode);
    arStreamer->Write(material->UVoffset_x);
    arStreamer->Write(material->UVoffset_y);
    arStreamer->Write(material->UVScale_x);
    arStreamer->Write(material->UVScale_y);
    arStreamer->Write(material->fAlpha);
    arStreamer->Write(material->bAlphaBlend);
    arStreamer->Write(material->eAlphaSrcBlendMode);
    arStreamer->Write(material->eAlphaDestBlendMode);
    arStreamer->Write(material->ucAlphaTestRef);
    arStreamer->Write(material->bAlphaTest);
    arStreamer->Write(material->bZBufferWrite);
    arStreamer->Write(material->bZBufferTest);
    arStreamer->Write(material->bScreenSpaceReflections);
    arStreamer->Write(material->bWetnessControl_ScreenSpaceReflections);
    arStreamer->Write(material->bDecal);
    arStreamer->Write(material->bTwoSided);
    arStreamer->Write(material->bNoFade);
    arStreamer->Write(material->bNonOccluder);
    arStreamer->Write(material->bRefraction);
    arStreamer->Write(material->bRefractionFalloff);
    arStreamer->Write(material->fRefractionPower);
    arStreamer->Write(material->bEnvironmentMapping);
    arStreamer->Write(material->fEnvironmentMappingMaskScale);
    arStreamer->Write(material->bGrayscaleToPaletteColor);

    BSFixedString texName;
    BSFixedString_ctor(&texName);
    if (aeShaderType == BSShaderManager::BSSM_SHADER_EFFECT) {
        {
            BSFixedString environment;
            BSFixedString grayscale;
            BSFixedString glow;
            BSFixedString normal;
            BSFixedString diffuse;
            BSShaderTextureSet* textures = material->spTextureSet;
            RelativePath(environment, textures->GetPath(4));
            RelativePath(grayscale, textures->GetPath(3));
            RelativePath(glow, textures->GetPath(2));
            RelativePath(normal, textures->GetPath(1));
            RelativePath(diffuse, textures->GetPath(0));
            arStreamer->WritePath(diffuse);
            arStreamer->WritePath(normal);
            arStreamer->WritePath(glow);
            arStreamer->WritePath(grayscale);
            arStreamer->WritePath(environment);
            BSFixedString_dtor(&diffuse);
            BSFixedString_dtor(&normal);
            BSFixedString_dtor(&glow);
            BSFixedString_dtor(&grayscale);
            BSFixedString_dtor(&environment);
        }
        arStreamer->Write(material->bBloodEnabled);
        arStreamer->Write(material->bEffectLightingEnabled);
        arStreamer->Write(material->bFalloffEnabled);
        arStreamer->Write(material->bRGBFalloffEnabled);
        arStreamer->Write(material->bGrayscaleToPaletteAlpha);
        arStreamer->Write(material->bSoftEnabled);
        arStreamer->Write(material->EmittanceColor.r);
        arStreamer->Write(material->EmittanceColor.g);
        arStreamer->Write(material->EmittanceColor.b);
        arStreamer->Write(material->fEmittanceColorScale);
        arStreamer->Write(material->FalloffData_r);
        arStreamer->Write(material->FalloffData_g);
        arStreamer->Write(material->FalloffData_b);
        arStreamer->Write(material->FalloffData_a);
        arStreamer->Write(material->fLightingInfluence);
        arStreamer->Write(material->ucEnvmapMinLOD);
        arStreamer->Write(material->fSoftDepth);
    } else if (aeShaderType == BSShaderManager::BSSM_SHADER_LIGHTING) {
        {
            BSFixedString displacement;
            BSFixedString flow;
            BSFixedString innerLayer;
            BSFixedString glow;
            BSFixedString environment;
            BSFixedString grayscale;
            BSFixedString smoothSpec;
            BSFixedString normal;
            BSFixedString diffuse;
            BSShaderTextureSet* textures = material->spTextureSet;
            RelativePath(displacement, textures->GetPath(8));
            RelativePath(flow, textures->GetPath(5));
            RelativePath(innerLayer, textures->GetPath(6));
            RelativePath(glow, textures->GetPath(2));
            RelativePath(environment, textures->GetPath(4));
            RelativePath(grayscale, textures->GetPath(3));
            RelativePath(smoothSpec, textures->GetPath(7));
            RelativePath(normal, textures->GetPath(1));
            RelativePath(diffuse, textures->GetPath(0));
            ScrapStreamer* output = arStreamer;
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &diffuse);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &normal);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &smoothSpec);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &grayscale);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &environment);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &glow);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &innerLayer);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &flow);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &displacement);
            BSFixedString_dtor(&diffuse);
            BSFixedString_dtor(&normal);
            BSFixedString_dtor(&smoothSpec);
            BSFixedString_dtor(&grayscale);
            BSFixedString_dtor(&environment);
            BSFixedString_dtor(&glow);
            BSFixedString_dtor(&innerLayer);
            BSFixedString_dtor(&flow);
            BSFixedString_dtor(&displacement);
        }
        *arStreamer << material->bEnableEditorAlphaRef
                << material->bRimLighting
                << material->fRimPower
                << material->fBackLightPower
                << material->bSubSurfaceLighting
                << material->fSubSurfaceRolloff
                << material->bSpecularEnabled
                << material->SpecularColor;
        arStreamer->Write(material->fSpecularMult);
        arStreamer->Write(material->fSmoothness);
        arStreamer->Write(material->fFresnelPower_ShaderDataEntry);
        arStreamer->Write(material->fWetnessControl_SpecScale_ShaderDataEntry);
        arStreamer->Write(material->fWetnessControl_SpecPowerScale_ShaderDataEntry);
        arStreamer->Write(material->fWetnessControl_SpecMin_ShaderDataEntry);
        arStreamer->Write(material->fWetnessControl_EnvMapScale_ShaderDataEntry);
        arStreamer->Write(material->fWetnessControl_FresnelPower_ShaderDataEntry);
        arStreamer->Write(material->fWetnessControl_Metalness_ShaderDataEntry);
        if (operator_eq_BSFixedString_char(&material->rootMaterialPath, BSShaderDataUtils_DefaultRootMaterialName))
            BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(arStreamer, BSFixedString_QEmptyString());
        else
            BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(arStreamer, &material->rootMaterialPath);
        arStreamer->Write(material->bAnisoLighting);
        arStreamer->Write(material->bEmitEnabled);
        if (material->bEmitEnabled) {
            arStreamer->Write(material->EmittanceColor.r);
            arStreamer->Write(material->EmittanceColor.g);
            arStreamer->Write(material->EmittanceColor.b);
        }
        *arStreamer << material->fEmittanceMult
                << material->bModelSpaceNormals
                << material->bExternalEmittance
                << material->bBackLighting
                << material->bReceiveShadows
                << material->bHideSecret
                << material->bCastShadows
                << material->bDissolveFade
                << material->bAssumeShadowmask
                << material->bGlowmap
                << material->bEnvironmentMappingWindow
                << material->bEnvironmentMappingEye
                << material->bHair
                << material->HairTintColor;
        arStreamer->Write(material->bTree);
        arStreamer->Write(material->bFacegen);
        arStreamer->Write(material->SkinTint);
        arStreamer->Write(material->Tessellate);
        arStreamer->Write(material->fDisplacementTextureBias);
        arStreamer->Write(material->fDisplacementTextureScale);
        arStreamer->Write(material->fTessellationPNScale);
        arStreamer->Write(material->fTessellationBaseFactor);
        arStreamer->Write(material->fTessellationFadeDistance);
        arStreamer->Write(material->fLookupScale);
        arStreamer->Write(material->bSkewSpecularAlpha);
    }
    BSFixedString_dtor(&texName);
}
}   // namespace ns_BSShaderData_SaveBinary

// @f4 0x1427c1fc0  bsshader/BSShaderData.cpp:2416
namespace ns_BSShaderData_LoadFromJSONStream {
class BSShaderData;
struct TempA
{
    char data[0x30];
};

struct TempB
{
    char data[0xc0];
};

TempA* Json_Value_ctor_ValueType(TempA* self, void* arg) throw();
void Json_Value_dtor(TempA* self) throw();
TempB* Json_Reader_ctor(TempB* self) throw();
void Json_Reader_dtor(TempB* self) throw();
bool Json_Reader_parse_jsoncpp(TempB* b, const char* s, const char* t, TempA* a, bool flag) throw();
bool BSShaderData_LoadFromJSON(void* self, TempA* a, uint32_t n) throw();

extern char* (*imp_strrchr)(const char*, int);

bool BSShaderData_LoadFromJSONStream(BSShaderData* self, const char* apJSONStream, uint32_t aeShaderType)
{
    bool result = false;
    TempA root;
    Json_Value_ctor_ValueType(&root, 0);
    TempB reader;
    Json_Reader_ctor(&reader);
    const char* p = imp_strrchr(apJSONStream, 0x7d);
    if (p) {
        if (Json_Reader_parse_jsoncpp(&reader, apJSONStream, p + 1, &root, result)) {
            result = BSShaderData_LoadFromJSON(self, &root, aeShaderType);
        }
    }
    Json_Reader_dtor(&reader);
    Json_Value_dtor(&root);
    return result;
}
}   // namespace ns_BSShaderData_LoadFromJSONStream

// @f4 0x1427c2080  bsshader/BSShaderData.cpp:1792
namespace ns_BSShaderData_LoadFromJSON {
struct Value {
    Value() {}
    Value(const Value& other);
    Value Json_Value_get_char(const char* key, const Value& fallback) const;
    Value& Json_Value_operator_assign(Value value);

    uint64_t value_;
    uint32_t type : 8;
    uint32_t ownsString : 1;
    void* comments_;
    int64_t start_;
    int64_t limit_;
};

static_assert(sizeof(Value) == 40, "JSON value layout");
static_assert(offsetof(Value, comments_) == 16, "JSON comments offset");
static_assert(offsetof(Value, start_) == 24, "JSON start offset");
static_assert(offsetof(Value, limit_) == 32, "JSON end offset");


struct StringPoolEntry;

struct BSTextureSet;
struct TextureSetDispatch {
    const void* slot0;
    void (*deleteThis)(BSTextureSet*);
    const void* slots2To40[39];
    const char* (*getPath)(const BSTextureSet*, int32_t);
};
static_assert(offsetof(TextureSetDispatch, getPath) == 0x148, "texture path getter");

struct BSTextureSet {
    const TextureSetDispatch* dispatch;
    long referenceCount;

    const char* GetPath(int32_t index) const { return dispatch->getPath(this, index); }
    void Retain() { uint32_t newRefCount = _InterlockedIncrement(&referenceCount); (void)newRefCount; }
    void Release() {
        uint32_t newRefCount = _InterlockedDecrement(&referenceCount);
        if (newRefCount == 0)
            dispatch->deleteThis(this);
    }
};

// src: the concrete constructor initializes ten pooled paths after the base.
struct BSShaderTextureSet : BSTextureSet { BSFixedString paths[10]; };
static_assert(sizeof(BSShaderTextureSet) == 0x60, "shader texture set size");

namespace EffectTexture {
    enum Slot { Base, Grayscale, Environment, Normal, EnvironmentMask };
}
namespace LightingTexture {
    enum Slot { Diffuse, Normal, Glow, Grayscale, Environment, Wrinkles,
                InnerLayer, SmoothSpecular, Displacement };
}

struct BSShaderData {
    const void* dispatch;
    bool bSpecularEnabled;
    NiColor SpecularColor;
    float fSpecularMult;
    NiColor EmittanceColor;
    float fEmittanceColorScale;
    float fLightingInfluence;
    uint8_t ucEnvmapMinLOD;
    float fSmoothness;
    float fFresnelPower_ShaderDataEntry;
    float fWetnessControl_SpecScale_ShaderDataEntry;
    float fWetnessControl_SpecPowerScale_ShaderDataEntry;
    float fWetnessControl_SpecMin_ShaderDataEntry;
    float fWetnessControl_EnvMapScale_ShaderDataEntry;
    float fWetnessControl_FresnelPower_ShaderDataEntry;
    float fWetnessControl_Metalness_ShaderDataEntry;
    bool bWetnessControl_ScreenSpaceReflections;
    BSFixedString rootMaterialPath;
    float fAlpha;
    float fEmittanceMult;
    float fLookupScale;
    bool bEmitEnabled;
    std::aligned_storage<0xb, 1>::type materialState6d;
    bool bAlphaBlend;
    uint32_t eAlphaSrcBlendMode;
    uint32_t eAlphaDestBlendMode;
    bool bAlphaTest;
    std::aligned_storage<0x7, 1>::type materialState85;
    uint8_t ucAlphaTestRef;
    bool bEnableEditorAlphaRef;
    std::aligned_storage<0x2, 1>::type materialState8e;
    bool bModelSpaceNormals;
    bool bDecal;
    bool bExternalEmittance;
    bool bHideSecret;
    bool bNoFade;
    std::aligned_storage<0x1, 1>::type materialState95;
    bool bFacegen;
    bool SkinTint;
    bool bHair;
    bool bTwoSided;
    bool bTree;
    bool bBloodEnabled;
    std::aligned_storage<0x1, 1>::type materialState9c;
    bool bEffectLightingEnabled;
    bool bCastShadows;
    bool bReceiveShadows;
    bool bDissolveFade;
    bool bGlowmap;
    bool bAssumeShadowmask;
    bool bScreenSpaceReflections;
    bool bNonOccluder;
    bool bSkewSpecularAlpha;
    bool Tessellate;
    bool bBackLighting;
    bool bSubSurfaceLighting;
    bool bRimLighting;
    float fSubSurfaceRolloff;
    float fRimPower;
    float fBackLightPower;
    bool bAnisoLighting;
    bool bZBufferWrite;
    bool bZBufferTest;
    bool bRefraction;
    float fRefractionPower;
    bool bRefractionFalloff;
    std::aligned_storage<0xa3, 1>::type materialStatec1;
    float fDisplacementTextureBias;
    float fDisplacementTextureScale;
    float fTessellationPNScale;
    float fTessellationFadeDistance;
    float fTessellationBaseFactor;
    bool bTessellationNeedsDominantUVs;
    bool bTessellationNeedsCrackFreeNormals;
    bool bEnvironmentMapping;
    bool bEnvironmentMappingEye;
    bool bEnvironmentMappingWindow;
    float fEnvironmentMappingMaskScale;
    std::aligned_storage<0xb, 1>::type materialState184;
    bool bFalloffEnabled;
    bool bRGBFalloffEnabled;
    float FalloffData_r;
    float FalloffData_g;
    float FalloffData_b;
    float FalloffData_a;
    bool bSoftEnabled;
    float fSoftDepth;
    float UVoffset_x;
    float UVoffset_y;
    float UVScale_x;
    float UVScale_y;
    bool bGrayscaleToPaletteColor;
    bool bGrayscaleToPaletteAlpha;
    NiColor HairTintColor;
    BSTextureSet* spTextureSet;
    uint32_t eClampMode;
    bool LoadFromJSON(Value* properties, int32_t materialType);
};

struct MemoryManager;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" const NiColor NiColor_BLACK;
const float degreesToRadians = 0.01745329252f;
extern "C" const char* TILE_U_JSON_NAME;
extern "C" const char* TILE_V_JSON_NAME;
extern "C" const char* U_OFFSET_JSON_NAME;
extern "C" const char* V_OFFSET_JSON_NAME;
extern "C" const char* U_SCALE_JSON_NAME;
extern "C" const char* V_SCALE_JSON_NAME;
extern "C" const char* ALPHA_JSON_NAME;
extern "C" const char* ALPHA_BLEND_MODE_JSON_NAME;
extern "C" const char* BLEND_MODE_NONE;
extern "C" const char* BLEND_MODE_STANDARD;
extern "C" const char* BLEND_MODE_ADDITIVE;
extern "C" const char* BLEND_MODE_MULTIPLICATIVE;
extern "C" const char* ALPHA_TEST_REF_JSON_NAME;
extern "C" const char* ALPHA_TEST_JSON_NAME;
extern "C" const char* ZBUFFER_WRITE_JSON_NAME;
extern "C" const char* ZBUFFER_TEST_JSON_NAME;
extern "C" const char* SCREENSPACEREFLECTION_JSON_NAME;
extern "C" const char* WETNESS_CONTROL_SCREENSPACEREFLECTION_JSON_NAME;
extern "C" const char* DECAL_JSON_NAME;
extern "C" const char* TWO_SIDED_JSON_NAME;
extern "C" const char* DECAL_NO_FADE_JSON_NAME;
extern "C" const char* NONOCCLUDER_JSON_NAME;
extern "C" const char* SKEW_SPECULAR_ALPHA_JSON_NAME;
extern "C" const char* REFRACTION_JSON_NAME;
extern "C" const char* REFRACTION_FALLOFF_JSON_NAME;
extern "C" const char* REFRACTION_POWER_JSON_NAME;
extern "C" const char* ENVIRONMENT_MAPPING_JSON_NAME;
extern "C" const char* ENVIRONMENT_MAPPING_MASK_SCALE_JSON_NAME;
extern "C" const char* GRAYSCALE_TO_PALETTE_COLOR_JSON_NAME;
extern "C" const char* BASE_TEXTURE_JSON_NAME;
extern "C" const char* GRAYSCALE_TEXTURE_JSON_NAME;
extern "C" const char* GRAYSCALE_TEXTURE_JSON_NAME_ALT;
extern "C" const char* ENVIRONMENT_MAP_TEXTURE_JSON_NAME;
extern "C" const char* NORMAL_TEXTURE_JSON_NAME;
extern "C" const char* ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME;
extern "C" const char* BLOOD_ENABLED_JSON_NAME;
extern "C" const char* EFFECT_LIGHTING_ENABLED_JSON_NAME;
extern "C" const char* FALLOFF_ENABLED_JSON_NAME;
extern "C" const char* FALLOFF_COLOR_JSON_NAME;
extern "C" const char* GRAYSCALE_TO_PALETTE_ALPHA_JSON_NAME;
extern "C" const char* SOFT_ENABLED_JSON_NAME;
extern "C" const char* BASE_COLOR_JSON_NAME;
extern "C" const char* BASE_COLOR_JSON_NAME_ALT;
extern "C" const char* BASE_COLOR_SCALE_JSON_NAME;
extern "C" const char* FALLOFF_START_ANGLE_JSON_NAME;
extern "C" const char* FALLOFF_STOP_ANGLE_JSON_NAME;
extern "C" const char* FALLOFF_START_OPACITY_JSON_NAME;
extern "C" const char* FALLOFF_STOP_OPACITY_JSON_NAME;
extern "C" const char* LIGHTING_INFLUENCE_JSON_NAME;
extern "C" const char* ENVMAP_MIN_LOD_JSON_NAME;
extern "C" const char* SOFT_DEPTH_JSON_NAME;
extern "C" const char* DIFFUSE_TEXTURE_JSON_NAME;
extern "C" const char* SMOOTHSPEC_TEXTURE_JSON_NAME;
extern "C" const char* GLOW_TEXTURE_JSON_NAME;
extern "C" const char* INNER_LAYER_TEXTURE_JSON_NAME;
extern "C" const char* WRINKLES_TEXTURE_JSON_NAME;
extern "C" const char* DISPLACEMENT_TEXTURE_JSON_NAME;
extern "C" const char* ENABLE_EDITOR_ALPHA_REF_JSON_NAME;
extern "C" const char* RIM_LIGHTING_JSON_NAME;
extern "C" const char* RIM_POWER_JSON_NAME;
extern "C" const char* BACK_LIGHT_POWER_JSON_NAME;
extern "C" const char* SUBSURFACE_LIGHTING_JSON_NAME;
extern "C" const char* SUBSURFACE_LIGHTING_ROLLOFF_JSON_NAME;
extern "C" const char* SPECULAR_ENABLED_JSON_NAME;
extern "C" const char* SPECULAR_COLOR_JSON_NAME;
extern "C" const char* SPECULAR_MULT_JSON_NAME;
extern "C" const char* SMOOTHNESS_JSON_NAME;
extern "C" const char* FRESNEL_POWER_JSON_NAME;
extern "C" const char* WETNESS_CONTROL_SPEC_SCALE_JSON_NAME;
extern "C" const char* WETNESS_CONTROL_SPEC_POWER_SCALE_JSON_NAME;
extern "C" const char* WETNESS_CONTROL_SPEC_MIN_JSON_NAME;
extern "C" const char* WETNESS_CONTROL_ENV_MAP_SCALE_JSON_NAME;
extern "C" const char* WETNESS_CONTROL_FRESNEL_POWER_JSON_NAME;
extern "C" const char* WETNESS_CONTROL_METALNESS_JSON_NAME;
extern "C" const char* ROOT_MATERIAL_PATH_JSON_NAME;
extern "C" const char* BSShaderDataUtils_DefaultRootMaterialName;
extern "C" const char* ANISO_LIGHTING_JSON_NAME;
extern "C" const char* EMIT_ENABLED_JSON_NAME;
extern "C" const char* EMIT_COLOR_JSON_NAME;
extern "C" const char* EMITTANCE_MULT_JSON_NAME;
extern "C" const char* MODEL_SPACE_NORMALS_JSON_NAME;
extern "C" const char* EXTERNAL_EMITTANCE_JSON_NAME;
extern "C" const char* BACK_LIGHTING_JSON_NAME;
extern "C" const char* RECEIVE_SHADOWS_JSON_NAME;
extern "C" const char* HIDE_SECRET_JSON_NAME;
extern "C" const char* CAST_SHADOWS_JSON_NAME;
extern "C" const char* DISSOLVE_FADE_JSON_NAME;
extern "C" const char* ASSUME_SHADOWMASK_JSON_NAME;
extern "C" const char* GLOWMAP_JSON_NAME;
extern "C" const char* PARALLAX_TYPE_JSON_NAME;
extern "C" const char* PARALLAX_OCCLUSION_HEIGHT_SCALE_JSON_NAME;
extern "C" const char* PARALLAX_OCCLUSION_MAX_PASSES_JSON_NAME;
extern "C" const char* PARALLAX_INNER_LAYER_USCALE_JSON_NAME;
extern "C" const char* PARALLAX_INNER_LAYER_VSCALE_JSON_NAME;
extern "C" const char* PARALLAX_REFRACTION_SCALE_JSON_NAME;
extern "C" const char* PARALLAX_LAYER_THICKNESS_JSON_NAME;
extern "C" const char* ENVIRONMENT_MAPPING_WINDOW_JSON_NAME;
extern "C" const char* ENVIRONMENT_MAPPING_EYE_JSON_NAME;
extern "C" const char* ENVIRONMENT_MAPPING_LIGHT_FADE_JSON_NAME;
extern "C" const char* HAIR_JSON_NAME;
extern "C" const char* HAIR_TINT_COLOR_JSON_NAME;
extern "C" const char* TREE_JSON_NAME;
extern "C" const char* FACEGEN_JSON_NAME;
extern "C" const char* SKINTINT_JSON_NAME;
extern "C" const char* TESSELLATE_JSON_NAME;
extern "C" const char* DISPLACEMENT_BIAS_JSON_NAME;
extern "C" const char* DISPLACEMENT_SCALE_JSON_NAME;
extern "C" const char* TESSELLATION_PNSCALE_JSON_NAME;
extern "C" const char* TESSELLATION_BASEFACTOR_JSON_NAME;
extern "C" const char* TESSELLATION_FADEDISTANCE_JSON_NAME;
extern "C" const char* TESSELLATION_DOMINANTUV_JSON_NAME;
extern "C" const char* TESSELLATION_NORMALS_JSON_NAME;
extern "C" const char* GRAYSCALE_TO_PALETTE_SCALE_JSON_NAME;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSShaderTextureSet* BSShaderTextureSet_ctor(void* storage);
void LoadJSONTexture(const char* property, int32_t index, Value* properties, BSTextureSet* textures);
void ParseColor(const char* text, NiColor* color);

Value* Json_Value_ctor_ValueType(Value* value, int32_t type);
Value* Json_Value_ctor_bool(Value* value, bool fallback);
Value* Json_Value_ctor_int(Value* value, int32_t fallback);
Value* Json_Value_ctor_double(Value* value, double fallback);
Value* Json_Value_ctor_char_jsoncpp_2(Value* value, const char* fallback);


Value* Json_Value_operator_index_char_jsoncpp(Value* value, const char* key);
void Json_Value_dtor(Value* value);
bool Json_Value_isMember_jsoncpp_2(Value* value, const char* key);
bool Json_Value_asBool(const Value* value);
float Json_Value_asFloat(const Value* value);
uint32_t Json_Value_asInt(const Value* value);
const char* Json_Value_asCString(const Value* value);

BSFixedString* BSFixedString_ctor_char(BSFixedString* path, const char* text);
BSFixedString* BSFixedString_operator_assign_2(BSFixedString* destination, BSFixedString* source);
void BSFixedString_dtor(BSFixedString* path);
uint32_t BSFixedString_QLength(const BSFixedString* path);
void BSFixedString_operator_shl(BSFixedString* path, const char* text);

inline void BuildFallback(Value& value, bool fallback) { Json_Value_ctor_bool(&value, fallback); }
inline void BuildFallback(Value& value, int32_t fallback) { Json_Value_ctor_int(&value, fallback); }
inline void BuildFallback(Value& value, double fallback) { Json_Value_ctor_double(&value, fallback); }
inline void BuildFallback(Value& value, const char* fallback) { Json_Value_ctor_char_jsoncpp_2(&value, fallback); }

template <class T>
inline void ReadMaterialProperty(Value* properties, Value& current, const char* const& key, T fallback)
{
    Value defaultValue;
    BuildFallback(defaultValue, fallback);
    current.Json_Value_operator_assign(properties->Json_Value_get_char(key, defaultValue));
    Json_Value_dtor(&defaultValue);
}

inline bool ReadToggle(Value* properties, Value& current, const char* const& key, bool fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return Json_Value_asBool(&current);
}

inline float ReadFloat(Value* properties, Value& current, const char* const& key, double fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return Json_Value_asFloat(&current);
}

inline uint32_t ReadInteger(Value* properties, Value& current, const char* const& key, int32_t fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return Json_Value_asInt(&current);
}

inline const char* ReadText(Value* properties, Value& current, const char* const& key, const char* fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return Json_Value_asCString(&current);
}

inline bool HasTexture(BSTextureSet* textures, int32_t index)
{
    const char* path = textures->GetPath(index);
    return path && *path;
}

// src: JSON property reads for the lighting and effect material branches.
bool BSShaderData::LoadFromJSON(Value* root, int32_t aeShaderType)
{
    Value dummy;
    Value val;
    Json_Value_ctor_ValueType(&dummy, Json::nullValue);
    Json_Value_ctor_ValueType(&val, Json::nullValue);

    if (!spTextureSet) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSShaderTextureSet), 0, false);
        BSTextureSet* textureSet = storage ? BSShaderTextureSet_ctor(storage) : nullptr;
        BSTextureSet* previous = spTextureSet;
        if (previous != textureSet) {
            if (textureSet)
                textureSet->Retain();
            spTextureSet = textureSet;
            if (previous)
                previous->Release();
        }
    }

    const bool tileU = ReadToggle(root, val, TILE_U_JSON_NAME, true);
    const bool tileV = ReadToggle(root, val, TILE_V_JSON_NAME, true);
    if (tileU)
        eClampMode = (tileV ? 1u : 0u) + 2;
    else
        eClampMode = tileV ? 1u : 0u;

    if (Json_Value_isMember_jsoncpp_2(root, U_OFFSET_JSON_NAME))
        UVoffset_x = Json_Value_asFloat(Json_Value_operator_index_char_jsoncpp(root, U_OFFSET_JSON_NAME));
    if (Json_Value_isMember_jsoncpp_2(root, V_OFFSET_JSON_NAME))
        UVoffset_y = Json_Value_asFloat(Json_Value_operator_index_char_jsoncpp(root, V_OFFSET_JSON_NAME));
    if (Json_Value_isMember_jsoncpp_2(root, U_SCALE_JSON_NAME))
        UVScale_x = Json_Value_asFloat(Json_Value_operator_index_char_jsoncpp(root, U_SCALE_JSON_NAME));
    if (Json_Value_isMember_jsoncpp_2(root, V_SCALE_JSON_NAME))
        UVScale_y = Json_Value_asFloat(Json_Value_operator_index_char_jsoncpp(root, V_SCALE_JSON_NAME));

    fAlpha = ReadFloat(root, val, ALPHA_JSON_NAME, 1.0);
    const char* blendMode = ReadText(root, val, ALPHA_BLEND_MODE_JSON_NAME, BLEND_MODE_NONE);
    bAlphaBlend = blendMode && *blendMode && _stricmp(blendMode, BLEND_MODE_NONE) != 0;
    if (_stricmp(blendMode, BLEND_MODE_STANDARD) == 0) {
        eAlphaSrcBlendMode = 6;
        eAlphaDestBlendMode = 7;
    } else if (_stricmp(blendMode, BLEND_MODE_ADDITIVE) == 0) {
        eAlphaSrcBlendMode = 6;
        eAlphaDestBlendMode = 0;
    } else if (_stricmp(blendMode, BLEND_MODE_MULTIPLICATIVE) == 0) {
        eAlphaSrcBlendMode = 4;
        eAlphaDestBlendMode = 1;
    }

    ucAlphaTestRef = static_cast<uint8_t>(ReadInteger(root, val, ALPHA_TEST_REF_JSON_NAME, 128));
    bAlphaTest = ReadToggle(root, val, ALPHA_TEST_JSON_NAME, false);
    bZBufferWrite = ReadToggle(root, val, ZBUFFER_WRITE_JSON_NAME, true);
    bZBufferTest = ReadToggle(root, val, ZBUFFER_TEST_JSON_NAME, true);
    bScreenSpaceReflections = ReadToggle(root, val, SCREENSPACEREFLECTION_JSON_NAME, false);
    bWetnessControl_ScreenSpaceReflections = ReadToggle(root, val, WETNESS_CONTROL_SCREENSPACEREFLECTION_JSON_NAME, false);
    bDecal = ReadToggle(root, val, DECAL_JSON_NAME, false);
    bTwoSided = ReadToggle(root, val, TWO_SIDED_JSON_NAME, false);
    bNoFade = ReadToggle(root, val, DECAL_NO_FADE_JSON_NAME, false);
    bNonOccluder = ReadToggle(root, val, NONOCCLUDER_JSON_NAME, false);
    bSkewSpecularAlpha = ReadToggle(root, val, SKEW_SPECULAR_ALPHA_JSON_NAME, false);
    bRefraction = ReadToggle(root, val, REFRACTION_JSON_NAME, false);
    bRefractionFalloff = ReadToggle(root, val, REFRACTION_FALLOFF_JSON_NAME, false);
    fRefractionPower = ReadFloat(root, val, REFRACTION_POWER_JSON_NAME, 0.0);
    bEnvironmentMapping = ReadToggle(root, val, ENVIRONMENT_MAPPING_JSON_NAME, false);
    fEnvironmentMappingMaskScale = ReadFloat(root, val, ENVIRONMENT_MAPPING_MASK_SCALE_JSON_NAME, 1.0);
    bGrayscaleToPaletteColor = ReadToggle(root, val, GRAYSCALE_TO_PALETTE_COLOR_JSON_NAME, false);

    if (aeShaderType == BSShaderManager::BSSM_SHADER_EFFECT) {
        bNonOccluder = bNonOccluder || !bZBufferWrite;
        LoadJSONTexture(BASE_TEXTURE_JSON_NAME, EffectTexture::Base, root, spTextureSet);
        if (Json_Value_isMember_jsoncpp_2(root, GRAYSCALE_TEXTURE_JSON_NAME))
            LoadJSONTexture(GRAYSCALE_TEXTURE_JSON_NAME, EffectTexture::Grayscale, root, spTextureSet);
        else
            LoadJSONTexture(GRAYSCALE_TEXTURE_JSON_NAME_ALT, EffectTexture::Grayscale, root, spTextureSet);
        LoadJSONTexture(ENVIRONMENT_MAP_TEXTURE_JSON_NAME, EffectTexture::Environment, root, spTextureSet);
        if (HasTexture(spTextureSet, EffectTexture::Environment))
            bEnvironmentMapping = true;
        LoadJSONTexture(NORMAL_TEXTURE_JSON_NAME, EffectTexture::Normal, root, spTextureSet);
        LoadJSONTexture(ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME, EffectTexture::EnvironmentMask, root, spTextureSet);

        bBloodEnabled = ReadToggle(root, val, BLOOD_ENABLED_JSON_NAME, false);
        bEffectLightingEnabled = ReadToggle(root, val, EFFECT_LIGHTING_ENABLED_JSON_NAME, false);
        bFalloffEnabled = ReadToggle(root, val, FALLOFF_ENABLED_JSON_NAME, false);
        bRGBFalloffEnabled = ReadToggle(root, val, FALLOFF_COLOR_JSON_NAME, false);
        bGrayscaleToPaletteAlpha = ReadToggle(root, val, GRAYSCALE_TO_PALETTE_ALPHA_JSON_NAME, false);
        bSoftEnabled = ReadToggle(root, val, SOFT_ENABLED_JSON_NAME, false);
        if (Json_Value_isMember_jsoncpp_2(root, BASE_COLOR_JSON_NAME))
            ReadMaterialProperty(root, val, BASE_COLOR_JSON_NAME, "#ffffff");
        else
            ReadMaterialProperty(root, val, BASE_COLOR_JSON_NAME_ALT, "#ffffff");
        ParseColor(Json_Value_asCString(&val), &EmittanceColor);
        fEmittanceColorScale = ReadFloat(root, val, BASE_COLOR_SCALE_JSON_NAME, 1.0);
        FalloffData_r = cosf(ReadFloat(root, val, FALLOFF_START_ANGLE_JSON_NAME, 0.0) * degreesToRadians);
        FalloffData_g = cosf(ReadFloat(root, val, FALLOFF_STOP_ANGLE_JSON_NAME, 0.0) * degreesToRadians);
        FalloffData_b = ReadFloat(root, val, FALLOFF_START_OPACITY_JSON_NAME, 0.0);
        FalloffData_a = ReadFloat(root, val, FALLOFF_STOP_OPACITY_JSON_NAME, 0.0);
        fLightingInfluence = ReadFloat(root, val, LIGHTING_INFLUENCE_JSON_NAME, 0.0);
        ucEnvmapMinLOD = static_cast<uint8_t>(ReadInteger(root, val, ENVMAP_MIN_LOD_JSON_NAME, 0));
        fSoftDepth = ReadFloat(root, val, SOFT_DEPTH_JSON_NAME, 0.0);
    } else if (aeShaderType == BSShaderManager::BSSM_SHADER_LIGHTING) {
        LoadJSONTexture(DIFFUSE_TEXTURE_JSON_NAME, LightingTexture::Diffuse, root, spTextureSet);
        LoadJSONTexture(NORMAL_TEXTURE_JSON_NAME, LightingTexture::Normal, root, spTextureSet);
        LoadJSONTexture(SMOOTHSPEC_TEXTURE_JSON_NAME, LightingTexture::SmoothSpecular, root, spTextureSet);
        LoadJSONTexture(GRAYSCALE_TEXTURE_JSON_NAME, LightingTexture::Grayscale, root, spTextureSet);
        LoadJSONTexture(ENVIRONMENT_MAP_TEXTURE_JSON_NAME, LightingTexture::Environment, root, spTextureSet);
        LoadJSONTexture(GLOW_TEXTURE_JSON_NAME, LightingTexture::Glow, root, spTextureSet);
        LoadJSONTexture(INNER_LAYER_TEXTURE_JSON_NAME, LightingTexture::InnerLayer, root, spTextureSet);
        LoadJSONTexture(WRINKLES_TEXTURE_JSON_NAME, LightingTexture::Wrinkles, root, spTextureSet);
        LoadJSONTexture(DISPLACEMENT_TEXTURE_JSON_NAME, LightingTexture::Displacement, root, spTextureSet);

        bEnableEditorAlphaRef = ReadToggle(root, val, ENABLE_EDITOR_ALPHA_REF_JSON_NAME, false);
        bRimLighting = ReadToggle(root, val, RIM_LIGHTING_JSON_NAME, false);
        fRimPower = ReadFloat(root, val, RIM_POWER_JSON_NAME, 2.0);
        fBackLightPower = ReadFloat(root, val, BACK_LIGHT_POWER_JSON_NAME, 0.0);
        bSubSurfaceLighting = ReadToggle(root, val, SUBSURFACE_LIGHTING_JSON_NAME, false);
        fSubSurfaceRolloff = ReadFloat(root, val, SUBSURFACE_LIGHTING_ROLLOFF_JSON_NAME, 0.30000001192092896);
        bSpecularEnabled = ReadToggle(root, val, SPECULAR_ENABLED_JSON_NAME, true);
        ParseColor(ReadText(root, val, SPECULAR_COLOR_JSON_NAME, "#ffffff"), &SpecularColor);
        fSpecularMult = ReadFloat(root, val, SPECULAR_MULT_JSON_NAME, 80.0);
        fSmoothness = ReadFloat(root, val, SMOOTHNESS_JSON_NAME, 1.0);
        fFresnelPower_ShaderDataEntry = ReadFloat(root, val, FRESNEL_POWER_JSON_NAME, 5.0);
        fWetnessControl_SpecScale_ShaderDataEntry = ReadFloat(root, val, WETNESS_CONTROL_SPEC_SCALE_JSON_NAME, -1.0);
        fWetnessControl_SpecPowerScale_ShaderDataEntry = ReadFloat(root, val, WETNESS_CONTROL_SPEC_POWER_SCALE_JSON_NAME, -1.0);
        fWetnessControl_SpecMin_ShaderDataEntry = ReadFloat(root, val, WETNESS_CONTROL_SPEC_MIN_JSON_NAME, -1.0);
        fWetnessControl_EnvMapScale_ShaderDataEntry = ReadFloat(root, val, WETNESS_CONTROL_ENV_MAP_SCALE_JSON_NAME, -1.0);
        fWetnessControl_FresnelPower_ShaderDataEntry = ReadFloat(root, val, WETNESS_CONTROL_FRESNEL_POWER_JSON_NAME, -1.0);
        fWetnessControl_Metalness_ShaderDataEntry = ReadFloat(root, val, WETNESS_CONTROL_METALNESS_JSON_NAME, -1.0);
        BSFixedString rootPath;
        BSFixedString* loadedPath = BSFixedString_ctor_char(&rootPath, ReadText(root, val, ROOT_MATERIAL_PATH_JSON_NAME, ""));
        BSFixedString_operator_assign_2(&rootMaterialPath, loadedPath);
        BSFixedString_dtor(&rootPath);
        if (BSFixedString_QLength(&rootMaterialPath) == 0)
            BSFixedString_operator_shl(&rootMaterialPath, BSShaderDataUtils_DefaultRootMaterialName);
        bAnisoLighting = ReadToggle(root, val, ANISO_LIGHTING_JSON_NAME, false);
        bEmitEnabled = ReadToggle(root, val, EMIT_ENABLED_JSON_NAME, false);
        if (bEmitEnabled)
            ParseColor(ReadText(root, val, EMIT_COLOR_JSON_NAME, "#ffffff"), &EmittanceColor);
        else
            EmittanceColor = NiColor_BLACK;
        fEmittanceMult = ReadFloat(root, val, EMITTANCE_MULT_JSON_NAME, 1.0);
        bModelSpaceNormals = ReadToggle(root, val, MODEL_SPACE_NORMALS_JSON_NAME, false);
        bExternalEmittance = ReadToggle(root, val, EXTERNAL_EMITTANCE_JSON_NAME, false);
        bBackLighting = ReadToggle(root, val, BACK_LIGHTING_JSON_NAME, false);
        bReceiveShadows = ReadToggle(root, val, RECEIVE_SHADOWS_JSON_NAME, false);
        bHideSecret = ReadToggle(root, val, HIDE_SECRET_JSON_NAME, false);
        bCastShadows = ReadToggle(root, val, CAST_SHADOWS_JSON_NAME, false);
        bDissolveFade = ReadToggle(root, val, DISSOLVE_FADE_JSON_NAME, false);
        bAssumeShadowmask = ReadToggle(root, val, ASSUME_SHADOWMASK_JSON_NAME, false);
        ReadMaterialProperty(root, val, GLOWMAP_JSON_NAME, false);
        const char* glowTexture = spTextureSet->GetPath(LightingTexture::Glow);
        bGlowmap = glowTexture && *glowTexture ? Json_Value_asBool(&val) : false;
        ReadMaterialProperty(root, val, PARALLAX_TYPE_JSON_NAME, "None");
        ReadMaterialProperty(root, val, PARALLAX_OCCLUSION_HEIGHT_SCALE_JSON_NAME, 1.0);
        ReadMaterialProperty(root, val, PARALLAX_OCCLUSION_MAX_PASSES_JSON_NAME, 4.0);
        ReadMaterialProperty(root, val, PARALLAX_INNER_LAYER_USCALE_JSON_NAME, 1.0);
        ReadMaterialProperty(root, val, PARALLAX_INNER_LAYER_VSCALE_JSON_NAME, 1.0);
        ReadMaterialProperty(root, val, PARALLAX_REFRACTION_SCALE_JSON_NAME, 1.0);
        ReadMaterialProperty(root, val, PARALLAX_LAYER_THICKNESS_JSON_NAME, 0.0);
        bEnvironmentMappingWindow = ReadToggle(root, val, ENVIRONMENT_MAPPING_WINDOW_JSON_NAME, false);
        bEnvironmentMappingEye = ReadToggle(root, val, ENVIRONMENT_MAPPING_EYE_JSON_NAME, false);
        ReadMaterialProperty(root, val, ENVIRONMENT_MAPPING_LIGHT_FADE_JSON_NAME, true);
        bHair = ReadToggle(root, val, HAIR_JSON_NAME, false);
        ParseColor(ReadText(root, val, HAIR_TINT_COLOR_JSON_NAME, "#808080"), &HairTintColor);
        bTree = ReadToggle(root, val, TREE_JSON_NAME, false);
        bFacegen = ReadToggle(root, val, FACEGEN_JSON_NAME, false);
        SkinTint = ReadToggle(root, val, SKINTINT_JSON_NAME, false);
        Tessellate = ReadToggle(root, val, TESSELLATE_JSON_NAME, false);
        fDisplacementTextureBias = ReadFloat(root, val, DISPLACEMENT_BIAS_JSON_NAME, -0.5);
        fDisplacementTextureScale = ReadFloat(root, val, DISPLACEMENT_SCALE_JSON_NAME, 10.0);
        fTessellationPNScale = ReadFloat(root, val, TESSELLATION_PNSCALE_JSON_NAME, 1.0);
        fTessellationBaseFactor = ReadFloat(root, val, TESSELLATION_BASEFACTOR_JSON_NAME, 1.0);
        fTessellationFadeDistance = ReadFloat(root, val, TESSELLATION_FADEDISTANCE_JSON_NAME, 0.0);
        bTessellationNeedsDominantUVs = ReadToggle(root, val, TESSELLATION_DOMINANTUV_JSON_NAME, false);
        bTessellationNeedsCrackFreeNormals = ReadToggle(root, val, TESSELLATION_NORMALS_JSON_NAME, false);
        if (Json_Value_isMember_jsoncpp_2(root, GRAYSCALE_TO_PALETTE_SCALE_JSON_NAME))
            fLookupScale = ReadFloat(root, val, GRAYSCALE_TO_PALETTE_SCALE_JSON_NAME, fLookupScale);
        else
            fLookupScale = HairTintColor.r;
    }

    Json_Value_dtor(&val);
    Json_Value_dtor(&dummy);
    return true;
}
}   // namespace ns_BSShaderData_LoadFromJSON

// @f4 0x1427c43c0  bsshader/BSShaderData.cpp:2439
namespace ns_BSShaderData_SetupAlphaProperty {
struct BSShaderData
{
    uint8_t m_auUnk000[0x78];
    uint8_t bAlphaBlend;     // 0x78
    uint8_t m_auUnk079[0x03];
    uint16_t m_uiBits14;  // 0x7c
    uint16_t m_auUnk07E;  // 0x7e
    uint16_t m_uiBits58;  // 0x80
    uint16_t m_auUnk082;  // 0x82
    uint8_t bAlphaTest;     // 0x84
    uint8_t m_auUnk085[0x07];
    uint8_t m_uiByte2A;   // 0x8c
    uint8_t bEnableEditorAlphaRef;    // 0x8d
};

struct NiAlphaProperty
{
    uint8_t m_auUnk000[0x28];
    uint16_t m_uFlags;   // 0x28
    uint8_t m_uiByte2A;   // 0x2a
};

void BSShaderData_SetupAlphaProperty(const BSShaderData* pSource, NiAlphaProperty* apProperty)
{
    if (apProperty == NULL)
        return;
    apProperty->m_uFlags = (apProperty->m_uFlags & 0xFFE1) | (pSource->m_uiBits14 << 1);
    apProperty->m_uFlags = (apProperty->m_uFlags & 0xFE1F) | (pSource->m_uiBits58 << 5);
    if (pSource->bAlphaBlend)
        apProperty->m_uFlags |= 1;
    else
        apProperty->m_uFlags &= 0xFFFE;
    if (pSource->bAlphaTest)
        apProperty->m_uFlags |= 0x200;
    else
        apProperty->m_uFlags &= 0xFDFF;
    apProperty->m_uiByte2A = pSource->m_uiByte2A;
    if (pSource->bEnableEditorAlphaRef)
        apProperty->m_uFlags |= 0x8000;
    else
        apProperty->m_uFlags &= 0x7FFF;
}
}   // namespace ns_BSShaderData_SetupAlphaProperty

// @f4 0x1427c4470  bsshader/BSShaderData.cpp:2609
// src: PC_PDB_2019 BSShaderData::ApplyMaterials (bsshaderdata.cpp:2609)
namespace ns_BSShaderData_ApplyMaterials {
class NiAVObject;
// src: Wraps TraverseScenegraphGeometries with a fresh visitor and returns its result.
// The visitor is a private stand-in: it holds no state (its work is inlined in the walk).

struct WalkVisitor
{
};

int TraverseScenegraphGeometries(void* object, const WalkVisitor& visitor);   // the recursive walk

int BSShaderData_ApplyMaterials(NiAVObject* apRoot)
{
    return TraverseScenegraphGeometries(apRoot, WalkVisitor());
}
}   // namespace ns_BSShaderData_ApplyMaterials

// @f4 0x1427c4490  bsshader/BSShaderData.cpp:2454
// src: PC_PDB_2019 BSShaderData::LoadAndApplyMaterialData (bsshaderdata.cpp:2454)
namespace ns_BSShaderData_LoadAndApplyMaterialData {
// src: Looks up the shader property name and applies the resulting BSShaderData to the geometry.
extern "C" int BSFixedString_QLength(void* self);
extern "C" int BSShaderData_ctor(void* self);
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSMaterialDB_Demand(void* self, void* a, uint32_t b);
extern "C" void BSShaderData_ApplyMaterialData(void* self, void* a, uint32_t b);
extern "C" void BSShaderData_dtor(void* self);

struct BSGeometry {
    uint8_t unk00[0x138];
    void* unk138;
};

struct Vtbl {
    uint8_t unk00[0x1b0];
    int (*fn1b0)(void*);
};

extern "C" void BSShaderData_LoadAndApplyMaterialData(BSGeometry* apTarget)
{
    if (apTarget == nullptr) {
        return;
    }
    void* rbx = apTarget->unk138;
    if (rbx == nullptr) {
        return;
    }
    if (BSFixedString_QLength(reinterpret_cast<uint8_t*>(rbx) + 0x10) == 0) {
        return;
    }
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(rbx);
    int v = vtbl->fn1b0(rbx);
    if (v != 8) {
        Vtbl* vtbl2 = *reinterpret_cast<Vtbl**>(rbx);
        if (vtbl2->fn1b0(rbx) != 0) {
            return;
        }
    }
    uint8_t shaderData[0x1e0];
    BSShaderData_ctor(shaderData);
    void* p = BSFixedString_QString(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    if (BSMaterialDB_Demand(p, shaderData, 0) == 0) {
        BSShaderData_ApplyMaterialData(shaderData, apTarget, 0);
    }
    BSShaderData_dtor(shaderData);
}
}   // namespace ns_BSShaderData_LoadAndApplyMaterialData

// @f4 0x1427c4550  bsshader/BSShaderData.cpp:2480
void * AllocateDefaultAlignedBytes(unsigned __int64);

uint64_t NiAlphaProperty_ctor(uint8_t *);

// src: PC_PDB_2019 0x1427c4550
void BSShaderData::ApplyMaterialData(BSGeometry * apTarget, bool abSwap)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apTarget;
    uint8_t *v1;
    int64_t *v2;
    uint32_t v3;
    int v4;
    uint8_t *v5;
    uint8_t *v6;
    uint8_t *this_00;
    uint8_t *this_01;

    if (((a1 != (uint8_t *)0x0) && (v1 = *(uint8_t **)(a1 + 0x138), v1 != (uint8_t *)0x0)) && (v3 = ((BSFixedString *)((uint8_t *)(v1 + 0x10)))->QLength(), v3 != 0)) {
        v4 = (*(int (**)(uint8_t *))(*(int64_t *)v1 + 0x1b0))(v1);
        this_00 = (uint8_t *)0x0;
        if (v4 == 8) {
            this_00 = v1;
        }
        v4 = (*(int (**)(uint8_t *))(*(int64_t *)v1 + 0x1b0))(v1);
        this_01 = (uint8_t *)0x0;
        if (v4 == 0) {
            this_01 = v1;
        }
        if ((this_00 != (uint8_t *)0x0) || (this_01 != (uint8_t *)0x0)) {
            ((BSShaderData *)(self))->SetupShaderFlags((BSShaderProperty *)(v1), (NiAVObject *)(a1), true, abSwap);
            if (this_00 != (uint8_t *)0x0) {
                ((BSShaderData *)(self))->SetupDataLightingShader((BSLightingShaderProperty *)(this_00));
                ((BSShaderData *)(self))->SetupTexturesLightingShader((BSLightingShaderProperty *)(this_00));
                ((BSLightingShaderProperty *)(this_00))->LoadTextureSet(0);
                v5 = (uint8_t *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)a1 + 0x40))(a1);
                ((BSLightingShaderProperty *)(this_00))->MakeValidForRendering((BSGeometry *)(v5));
                v2 = *(int64_t **)(this_00 + 0x58);
                if ((v2 != (int64_t *)0x0) && (v4 = (*(int (**)(int64_t *))(*v2 + 0x28))(v2), v4 == 1)) {
                    if (self[0xa3] != (uint8_t)0x0) {
                        *(uint8_t *)((int64_t)v2 + 0xd4) = 1;
                    }
                    if (self[0x54] != (uint8_t)0x0) {
                        *(uint8_t *)((int64_t)v2 + 0xd5) = 1;
                    }
                }
            }
            else {
                ((BSShaderData *)(self))->SetupDataEffectMaterial((BSEffectShaderProperty *)(this_01));
                ((BSShaderData *)(self))->SetupEffectShaderProperty((BSEffectShaderProperty *)(this_01));
                ((BSEffectShaderProperty *)(this_01))->LoadTextures(true);
                ((BSShaderProperty *)(this_01))->SetFlag(0x1d, (*(uint64_t *)(this_01 + 0x30) & 0x4000000000000000) > 0);
            }
            v6 = *(uint8_t **)(a1 + 0x130);
            if ((((self[0x78] != (uint8_t)0x0) && (abSwap)) && (this_00 != (uint8_t *)0x0)) && (self[0x91] == (uint8_t)0x0)) {
                self[0x78] = (uint8_t)0x0;
            }
            if ((self[0x84] == (uint8_t)0x0) && (self[0x78] == (uint8_t)0x0)) {
                if ((v6 != (uint8_t *)0x0) && (((uint8_t)v6[0x28] & 1) == 0)) {
                    (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)a1 + 0x150))(a1,0);
                }
            }
            else {
                if (v6 == (uint8_t *)0x0) {
                    v6 = ((uint8_t *)(AllocateDefaultAlignedBytes(0x30)));
                    if (v6 != (uint8_t *)0x0) {
                        v6 = (uint8_t *)NiAlphaProperty_ctor(v6);
                    }
                    else {
                        v6 = (uint8_t *)0x0;
                    }
                    (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)a1 + 0x150))(a1,v6);
                }
                ((BSShaderData *)(self))->SetupAlphaProperty((NiAlphaProperty *)(v6));
            }
            (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)v1 + 0x150))(v1,a1);
        }
    }
    return;
}

// @f4 0x1427c4800  bsshader/BSShaderData.cpp:57
namespace ns_BSShaderData_CopyTemplateData {
// src: PC_PDB_2019 0x1427c4800

struct NiRefObject {
    virtual void Destroy();
    virtual void Release();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            Release();
    }

    long m_uiRefCount;
};


struct BSShaderData {
    uint32_t uiRefCount;
    uint32_t eLightingShader;
    bool bSpecularEnabled;
    float SpecularColor_r;
    float SpecularColor_g;
    float SpecularColor_b;
    float fSpecularMult;
    float EmittanceColor_r;
    float EmittanceColor_g;
    float EmittanceColor_b;
    float fEmittanceColorScale;
    float fLightingInfluence;
    uint8_t ucEnvmapMinLOD;
    float fSmoothness;
    float fFresnelPower_ShaderDataEntry;
    float fWetnessControl_SpecScale_ShaderDataEntry;
    float fWetnessControl_SpecPowerScale_ShaderDataEntry;
    float fWetnessControl_SpecMin_ShaderDataEntry;
    float fWetnessControl_EnvMapScale_ShaderDataEntry;
    float fWetnessControl_FresnelPower_ShaderDataEntry;
    float fWetnessControl_Metalness_ShaderDataEntry;
    bool bWetnessControl_ScreenSpaceReflections;
    BSFixedString rootMaterialPath;
    float fAlpha;
    float fEmittanceMult;
    float fLookupScale;
    bool bEmitEnabled;
    BSFixedString materialName;
    bool bAlphaBlend;
    uint32_t eAlphaSrcBlendMode;
    uint32_t eAlphaDestBlendMode;
    bool bAlphaTest;
    uint32_t eAlphaTestFunction;
    uint8_t ucAlphaTestRef;
    bool bEnableEditorAlphaRef;
    bool bVertexColors;
    bool bVertexAlpha;
    bool bModelSpaceNormals;
    bool bDecal;
    bool bExternalEmittance;
    bool bHideSecret;
    bool bNoFade;
    bool bDismemberment;
    bool bFacegen;
    bool SkinTint;
    bool bHair;
    bool bTwoSided;
    bool bTree;
    bool bBloodEnabled;
    bool bUniqueAlphaProperty;
    bool bEffectLightingEnabled;
    bool bCastShadows;
    bool bReceiveShadows;
    bool bDissolveFade;
    bool bGlowmap;
    bool bAssumeShadowmask;
    bool bScreenSpaceReflections;
    bool bNonOccluder;
    bool bSkewSpecularAlpha;
    bool Tessellate;
    bool bBackLighting;
    bool bSubSurfaceLighting;
    bool bRimLighting;
    float fSubSurfaceRolloff;
    float fRimPower;
    float fBackLightPower;
    bool bAnisoLighting;
    bool bZBufferWrite;
    bool bZBufferTest;
    bool bRefraction;
    float fRefractionPower;
    bool bRefractionFalloff;
    uint8_t stateBeforeCachedShader[0x7f];
    BSNiAlphaPropertyTestRefController* pAlphaRefTestController;
    bool bParallax;
    bool bParallaxOcclusion;
    bool bMultiLayerParallax;
    float fParallaxOcclusionHeightScale;
    float fParallaxOcclusionMaxPasses;
    float fParallaxLayerThickness;
    float fParallaxRefractionScale;
    float fParallaxInnerLayerUScale;
    float fParallaxInnerLayerVScale;
    float fDisplacementTextureBias;
    float fDisplacementTextureScale;
    float fTessellationPNScale;
    float fTessellationFadeDistance;
    float fTessellationBaseFactor;
    bool bTessellationNeedsDominantUVs;
    bool bTessellationNeedsCrackFreeNormals;
    bool bEnvironmentMapping;
    bool bEnvironmentMappingEye;
    bool bEnvironmentMappingWindow;
    float fEnvironmentMappingMaskScale;
    float iSkyTYpe;
    bool bReflectionsEnabled;
    bool bSilhouetteReflectionsEnabled;
    bool bRefractionsEnabled;
    bool bDepthEnabled;
    bool bVertexUVEnabled;
    bool bVertexAlphaDepthEnabled;
    bool bFoggingEnabled;
    bool bFalloffEnabled;
    bool bRGBFalloffEnabled;
    float FalloffData_r;
    float FalloffData_g;
    float FalloffData_b;
    float FalloffData_a;
    bool bSoftEnabled;
    float fSoftDepth;
    NiPoint2 UVoffset;
    NiPoint2 UVScale;
    bool bGrayscaleToPaletteColor;
    bool bGrayscaleToPaletteAlpha;
    float HairTintColor_r;
    float HairTintColor_g;
    float HairTintColor_b;
    NiPointer<NiRefObject> textureSet;
    uint32_t eClampMode;

    void BSShaderData_CopyTemplateData(const BSShaderData& arRhs);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool aligned);
NiRefObject* BSShaderTextureSet_ctor(void* storage);
void BSShaderTextureSet_CopyTextureFileNames(NiRefObject* target, const NiRefObject* source);
void BSFixedString_operator_assign(BSFixedString* target, const BSFixedString* source);

void BSShaderData::BSShaderData_CopyTemplateData(const BSShaderData& arRhs)
{
    BSShaderData* target = this;
    target->eLightingShader = arRhs.eLightingShader;
    target->bSpecularEnabled = arRhs.bSpecularEnabled;
    target->SpecularColor_r = arRhs.SpecularColor_r;
    target->SpecularColor_g = arRhs.SpecularColor_g;
    target->SpecularColor_b = arRhs.SpecularColor_b;
    target->fSpecularMult = arRhs.fSpecularMult;
    target->EmittanceColor_r = arRhs.EmittanceColor_r;
    target->EmittanceColor_g = arRhs.EmittanceColor_g;
    target->EmittanceColor_b = arRhs.EmittanceColor_b;
    target->fEmittanceColorScale = arRhs.fEmittanceColorScale;
    target->fLightingInfluence = arRhs.fLightingInfluence;
    target->ucEnvmapMinLOD = arRhs.ucEnvmapMinLOD;
    target->fSmoothness = arRhs.fSmoothness;
    target->fAlpha = arRhs.fAlpha;
    target->fEmittanceMult = arRhs.fEmittanceMult;
    target->fLookupScale = arRhs.fLookupScale;
    target->bEmitEnabled = arRhs.bEmitEnabled;
    BSFixedString_operator_assign(&target->materialName, &arRhs.materialName);
    target->bAlphaBlend = arRhs.bAlphaBlend;
    target->eAlphaSrcBlendMode = arRhs.eAlphaSrcBlendMode;
    target->eAlphaDestBlendMode = arRhs.eAlphaDestBlendMode;
    target->bAlphaTest = arRhs.bAlphaTest;
    target->eAlphaTestFunction = arRhs.eAlphaTestFunction;
    target->ucAlphaTestRef = arRhs.ucAlphaTestRef;
    target->bEnableEditorAlphaRef = arRhs.bEnableEditorAlphaRef;
    target->bVertexColors = arRhs.bVertexColors;
    target->bVertexAlpha = arRhs.bVertexAlpha;
    target->bModelSpaceNormals = arRhs.bModelSpaceNormals;
    target->bDecal = arRhs.bDecal;
    target->bExternalEmittance = arRhs.bExternalEmittance;
    target->bHideSecret = arRhs.bHideSecret;
    target->bNoFade = arRhs.bNoFade;
    target->bDismemberment = arRhs.bDismemberment;
    target->bFacegen = arRhs.bFacegen;
    target->SkinTint = arRhs.SkinTint;
    target->bHair = arRhs.bHair;
    target->bTwoSided = arRhs.bTwoSided;
    target->bTree = arRhs.bTree;
    target->bBloodEnabled = arRhs.bBloodEnabled;
    target->bUniqueAlphaProperty = arRhs.bUniqueAlphaProperty;
    target->bEffectLightingEnabled = arRhs.bEffectLightingEnabled;
    target->bCastShadows = arRhs.bCastShadows;
    target->bReceiveShadows = arRhs.bReceiveShadows;
    target->bDissolveFade = arRhs.bDissolveFade;
    target->bGlowmap = arRhs.bGlowmap;
    target->bAssumeShadowmask = arRhs.bAssumeShadowmask;
    target->bScreenSpaceReflections = arRhs.bScreenSpaceReflections;
    target->bNonOccluder = arRhs.bNonOccluder;
    target->bSkewSpecularAlpha = arRhs.bSkewSpecularAlpha;
    target->Tessellate = arRhs.Tessellate;
    target->bBackLighting = arRhs.bBackLighting;
    target->bSubSurfaceLighting = arRhs.bSubSurfaceLighting;
    target->bRimLighting = arRhs.bRimLighting;
    target->fSubSurfaceRolloff = arRhs.fSubSurfaceRolloff;
    target->fRimPower = arRhs.fRimPower;
    target->fBackLightPower = arRhs.fBackLightPower;
    target->bAnisoLighting = arRhs.bAnisoLighting;
    target->bZBufferWrite = arRhs.bZBufferWrite;
    target->bZBufferTest = arRhs.bZBufferTest;
    target->bRefraction = arRhs.bRefraction;
    target->fRefractionPower = arRhs.fRefractionPower;
    target->bRefractionFalloff = arRhs.bRefractionFalloff;
    target->pAlphaRefTestController = 0;
    target->bParallax = arRhs.bParallax;
    target->bParallaxOcclusion = arRhs.bParallaxOcclusion;
    target->bMultiLayerParallax = arRhs.bMultiLayerParallax;
    target->fParallaxOcclusionHeightScale = arRhs.fParallaxOcclusionHeightScale;
    target->fParallaxOcclusionMaxPasses = arRhs.fParallaxOcclusionMaxPasses;
    target->fParallaxLayerThickness = arRhs.fParallaxLayerThickness;
    target->fParallaxRefractionScale = arRhs.fParallaxRefractionScale;
    target->fParallaxInnerLayerUScale = arRhs.fParallaxInnerLayerUScale;
    target->fParallaxInnerLayerVScale = arRhs.fParallaxInnerLayerVScale;
    target->bEnvironmentMapping = arRhs.bEnvironmentMapping;
    target->bEnvironmentMappingEye = arRhs.bEnvironmentMappingEye;
    target->bEnvironmentMappingWindow = arRhs.bEnvironmentMappingWindow;
    target->fEnvironmentMappingMaskScale = arRhs.fEnvironmentMappingMaskScale;
    target->iSkyTYpe = arRhs.iSkyTYpe;
    target->bReflectionsEnabled = arRhs.bReflectionsEnabled;
    target->bSilhouetteReflectionsEnabled = arRhs.bSilhouetteReflectionsEnabled;
    target->bRefractionsEnabled = arRhs.bRefractionsEnabled;
    target->bDepthEnabled = arRhs.bDepthEnabled;
    target->bVertexUVEnabled = arRhs.bVertexUVEnabled;
    target->bVertexAlphaDepthEnabled = arRhs.bVertexAlphaDepthEnabled;
    target->bFoggingEnabled = arRhs.bFoggingEnabled;
    target->bFalloffEnabled = arRhs.bFalloffEnabled;
    target->bRGBFalloffEnabled = arRhs.bRGBFalloffEnabled;
    target->FalloffData_r = arRhs.FalloffData_r;
    target->FalloffData_g = arRhs.FalloffData_g;
    target->FalloffData_b = arRhs.FalloffData_b;
    target->FalloffData_a = arRhs.FalloffData_a;
    target->bSoftEnabled = arRhs.bSoftEnabled;
    target->fSoftDepth = arRhs.fSoftDepth;
    target->UVoffset = arRhs.UVoffset;
    target->UVScale = arRhs.UVScale;
    target->bGrayscaleToPaletteColor = arRhs.bGrayscaleToPaletteColor;
    target->bGrayscaleToPaletteAlpha = arRhs.bGrayscaleToPaletteAlpha;
    target->HairTintColor_r = arRhs.HairTintColor_r;
    target->HairTintColor_g = arRhs.HairTintColor_g;
    target->HairTintColor_b = arRhs.HairTintColor_b;
    target->eClampMode = arRhs.eClampMode;
    target->fFresnelPower_ShaderDataEntry = arRhs.fFresnelPower_ShaderDataEntry;
    target->fWetnessControl_SpecScale_ShaderDataEntry = arRhs.fWetnessControl_SpecScale_ShaderDataEntry;
    target->fWetnessControl_SpecPowerScale_ShaderDataEntry = arRhs.fWetnessControl_SpecPowerScale_ShaderDataEntry;
    target->fWetnessControl_SpecMin_ShaderDataEntry = arRhs.fWetnessControl_SpecMin_ShaderDataEntry;
    target->fWetnessControl_EnvMapScale_ShaderDataEntry = arRhs.fWetnessControl_EnvMapScale_ShaderDataEntry;
    target->fWetnessControl_FresnelPower_ShaderDataEntry = arRhs.fWetnessControl_FresnelPower_ShaderDataEntry;
    target->fWetnessControl_Metalness_ShaderDataEntry = arRhs.fWetnessControl_Metalness_ShaderDataEntry;
    target->bWetnessControl_ScreenSpaceReflections = arRhs.bWetnessControl_ScreenSpaceReflections;
    BSFixedString_operator_assign(&target->rootMaterialPath, &arRhs.rootMaterialPath);

    if (arRhs.textureSet) {
        if (!target->textureSet) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
            target->textureSet = memory ? BSShaderTextureSet_ctor(memory) : 0;
        }
        BSShaderTextureSet_CopyTextureFileNames(target->textureSet, arRhs.textureSet);
    }
}
}   // namespace ns_BSShaderData_CopyTemplateData

// @f4 0x1427c4da0  bsshader/BSShaderData.cpp:777
namespace ns_ParseColorHelper {
extern float real_3b808081;

float ParseColorHelper(const uint8_t* apColorDef)
{
    uint8_t high = apColorDef[1];
    if ((uint8_t)(high - 'A') <= 5)
        high = (uint8_t)(high + 0xC9);
    else if ((uint8_t)(high - 'a') <= 5)
        high = (uint8_t)(high + 0xA9);
    else
        high = (uint8_t)(high + 0xD0);

    uint8_t low = apColorDef[0];
    if ((uint8_t)(low - 'A') <= 5)
        low = (uint8_t)(low + 0xC9);
    else if ((uint8_t)(low - 'a') <= 5)
        low = (uint8_t)(low + 0xA9);
    else
        low = (uint8_t)(low + 0xD0);

    int value = ((int8_t)low << 4) + (int8_t)high;
    return (float)value * real_3b808081;
}
}   // namespace ns_ParseColorHelper

// @f4 0x1427c4e00  bsshader/BSShaderData.cpp:788
namespace ns_ParseColor {
extern NiColor NiColor_WHITE; // white
extern NiColor NiColor_BLACK; // black

float ParseColorHelper(const char* text); // reads one two-digit hex channel as 0..1

// Parses a colour written as "fff", "000" or six hex digits, with an optional leading '#'.
void ParseColor(const char* apColorDef, NiColor* arColor)
{
    if (*apColorDef == '#')
    {
        ++apColorDef;
    }
    if (!_stricmp(apColorDef, "fff"))
    {
        *arColor = NiColor_WHITE;
    }
    else if (!_stricmp(apColorDef, "000"))
    {
        *arColor = NiColor_BLACK;
    }
    else
    {
        arColor->r = ParseColorHelper(apColorDef);
        arColor->g = ParseColorHelper(apColorDef + 2);
        arColor->b = ParseColorHelper(apColorDef + 4);
    }
}
}   // namespace ns_ParseColor

// @f4 0x1427c4fc0  bsshader/BSShaderData.cpp:1017
namespace ns_BSShader_Util_BSShader_MetaData {
struct Value {
    uint64_t value_;
    uint32_t typeAndFlags;
    void* comments_;
    int64_t start_;
    int64_t limit_;
};

extern const char* TEXTURES_GROUP_JSON_VALUE;
extern const char* TILE_U_JSON_NAME;
extern const char* TILE_V_JSON_NAME;
extern const char* U_OFFSET_JSON_NAME;
extern const char* V_OFFSET_JSON_NAME;
extern const char* U_SCALE_JSON_NAME;
extern const char* V_SCALE_JSON_NAME;
extern const char* ALPHA_GROUP_JSON_VALUE;
extern const char* ALPHA_JSON_NAME;
extern const char* const ALPHA_MODE_BLEND_NAMES[];
extern const char* ALPHA_BLEND_MODE_JSON_NAME;
extern const char* ALPHA_TEST_REF_JSON_NAME;
extern const char* ALPHA_TEST_JSON_NAME;
extern const char* MISC_GROUP_JSON_VALUE;
extern const char* ZBUFFER_WRITE_JSON_NAME;
extern const char* ZBUFFER_TEST_JSON_NAME;
extern const char* SCREENSPACEREFLECTION_JSON_NAME;
extern const char* DECAL_JSON_NAME;
extern const char* TWO_SIDED_JSON_NAME;
extern const char* DECAL_NO_FADE_JSON_NAME;
extern const char* NONOCCLUDER_JSON_NAME;
extern const char* REFRACTION_GROUP_JSON_VALUE;
extern const char* REFRACTION_JSON_NAME;
extern const char* REFRACTION_FALLOFF_JSON_NAME;
extern const char* REFRACTION_POWER_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_GROUP_JSON_VALUE;
extern const char* ENVIRONMENT_MAPPING_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_MASK_SCALE_JSON_NAME;
extern const char* ENVIRONMENT_MAP_TEXTURE_JSON_NAME;
extern const char* GRAYSCALE_GROUP_JSON_VALUE;
extern const char* GRAYSCALE_TO_PALETTE_COLOR_JSON_NAME;

void BSShader_Util_BSShader_MetaData(Value* schema);
Value* Json_Value_ctor_ValueType(Value* value, int32_t type);
Value* Json_Value_ctor_jsoncpp(Value* destination, const Value* value);
Value* Json_Value_operator_index_char_jsoncpp(Value* value, const char* key);
Value* Json_Value_operator_assign(Value* destination, Value* value);
void Json_Value_clear(Value* value);
void Json_Value_dtor(Value* value);

Value* BGSJSONUtil_CreateFilenameType(Value* property, const char* extension);
Value* BGSJSONUtil_CreateBoolType(Value* property);
Value* BGSJSONUtil_CreateFloatType(Value* property);
Value* BGSJSONUtil_CreateColorType(Value* property);
Value* BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData_2(Value* property, int32_t minimum, int32_t maximum, int32_t step);
Value* BGSJSONUtil_CreateRangedType_JSONMetaData_2(Value* property, float minimum, float maximum, int32_t precision);
Value* BGSJSONUtil_AddSpinnerData(Value* property, float minimum, float maximum, float step, int32_t precision);
Value* BGSJSONUtil_CreateEnumeratedType(Value* property, const char* const* choices, uint32_t count);
Value* BGSJSONUtil_AttachHelpData(Value* property, const char* label, const char* description);
Value* BGSJSONUtil_AddGroup(Value* property, const char* section);

inline void PublishProperty(Value* schema, Value& property, Value& copy,
                            const char* const& key, const Value* configuredProperty)
{
    Value* value = Json_Value_ctor_jsoncpp(&copy, configuredProperty);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(schema, key), value);
    Json_Value_clear(&property);
}

void BSShader_Util_BSShader_MetaData(Value* arRoot)
{
    Value wip;
    Value copy;
    Json_Value_ctor_ValueType(&wip, Json::nullValue);

    PublishProperty(arRoot, wip, copy, TILE_U_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Tile U", "Whether to tile the U coordinate"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, TILE_V_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Tile V", "Whether to tile the V coordinate"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, U_OFFSET_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&wip),
            "U offset", "U offset"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, V_OFFSET_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&wip),
            "V offset", "V offset"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, U_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&wip),
            "U scale", "U scale"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, V_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&wip),
            "V scale", "V scale"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ALPHA_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&wip),
            "Alpha Value", "Alpha value"), ALPHA_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ALPHA_BLEND_MODE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateEnumeratedType(&wip, ALPHA_MODE_BLEND_NAMES, 4),
            "Blend Mode", "Alpha blend mode"), ALPHA_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ALPHA_TEST_REF_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData_2(&wip, 0, 255, 3),
            "Alpha Test Ref", "Alpha test reference value"), ALPHA_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ALPHA_TEST_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Alpha Testing", "Whether to test alpha"), ALPHA_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ZBUFFER_WRITE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Z Write", "Whether Z Write is enabled"), MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ZBUFFER_TEST_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Z Test", "Whether Z Test is enabled"), MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, SCREENSPACEREFLECTION_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Screen Space Reflections", "Whether Screen Space Reflections are used"), MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, DECAL_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Decal", "Whether this is a decal"), MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, TWO_SIDED_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Two Sided", "Whether this is a two sided material"), MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, DECAL_NO_FADE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Decal No Fade", "Decal no fade"), MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, NONOCCLUDER_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Non-occluder", "Whether this material is a nonoccluder"), MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, REFRACTION_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Refraction", "Whether refraction is enabled"), REFRACTION_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, REFRACTION_FALLOFF_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Refraction Falloff", "Whether refraction falloff is enabled"), REFRACTION_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, REFRACTION_POWER_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.001f, 3),
            "Power", "Refraction power"), REFRACTION_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ENVIRONMENT_MAPPING_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Environment Mapping", "Whether environment mapping is enabled"), ENVIRONMENT_MAPPING_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ENVIRONMENT_MAPPING_MASK_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 10.0f, 3), 0.0f, 10.0f, 0.0099999998f, 2),
            "Mask Scale", "Environment mapping mask scale"), ENVIRONMENT_MAPPING_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ENVIRONMENT_MAP_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&wip, "dds"),
            "Envmap", "Path to the environment map texture"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, GRAYSCALE_TO_PALETTE_COLOR_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Color", "Grayscale to palette color"), GRAYSCALE_GROUP_JSON_VALUE));

    Json_Value_dtor(&wip);
}
}   // namespace ns_BSShader_Util_BSShader_MetaData

// @f4 0x1427c5990  bsshader/BSShaderData.cpp:1104
namespace ns_BSShader_Util_BSEffectShader_MetaData {
struct Value {
    uint64_t value_;
    uint32_t typeAndFlags;
    void* comments_;
    int64_t start_;
    int64_t limit_;
};

extern const char* BLOOD_GROUP_JSON_VALUE;
extern const char* BLOOD_ENABLED_JSON_NAME;
extern const char* TEXTURES_GROUP_JSON_VALUE;
extern const char* BASE_TEXTURE_JSON_NAME;
extern const char* GRAYSCALE_TEXTURE_JSON_NAME;
extern const char* ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME;
extern const char* NORMAL_TEXTURE_JSON_NAME;
extern const char* LIGHTING_GROUP_JSON_VALUE;
extern const char* EFFECT_LIGHTING_ENABLED_JSON_NAME;
extern const char* LIGHTING_INFLUENCE_JSON_NAME;
extern const char* FALLOFF_GROUP_JSON_VALUE;
extern const char* FALLOFF_ENABLED_JSON_NAME;
extern const char* FALLOFF_COLOR_JSON_NAME;
extern const char* FALLOFF_START_ANGLE_JSON_NAME;
extern const char* FALLOFF_START_OPACITY_JSON_NAME;
extern const char* FALLOFF_STOP_ANGLE_JSON_NAME;
extern const char* FALLOFF_STOP_OPACITY_JSON_NAME;
extern const char* GRAYSCALE_GROUP_JSON_VALUE;
extern const char* GRAYSCALE_TO_PALETTE_ALPHA_JSON_NAME;
extern const char* SOFT_GROUP_JSON_VALUE;
extern const char* SOFT_ENABLED_JSON_NAME;
extern const char* SOFT_DEPTH_JSON_NAME;
extern const char* BASE_GROUP_JSON_VALUE;
extern const char* BASE_COLOR_JSON_NAME;
extern const char* BASE_COLOR_SCALE_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_GROUP_JSON_VALUE;
extern const char* ENVMAP_MIN_LOD_JSON_NAME;

void BSShader_Util_BSShader_MetaData(Value* schema);
Value* Json_Value_ctor_ValueType(Value* value, int32_t type);
Value* Json_Value_ctor_jsoncpp(Value* destination, const Value* value);
Value* Json_Value_operator_index_char_jsoncpp(Value* value, const char* key);
Value* Json_Value_operator_assign(Value* destination, Value* value);
void Json_Value_clear(Value* value);
void Json_Value_dtor(Value* value);

Value* BGSJSONUtil_CreateFilenameType(Value* property, const char* extension);
Value* BGSJSONUtil_CreateBoolType(Value* property);
Value* BGSJSONUtil_CreateFloatType(Value* property);
Value* BGSJSONUtil_CreateColorType(Value* property);
Value* BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData_2(Value* property, int32_t minimum, int32_t maximum, int32_t step);
Value* BGSJSONUtil_CreateRangedType_JSONMetaData_2(Value* property, float minimum, float maximum, int32_t precision);
Value* BGSJSONUtil_AddSpinnerData(Value* property, float minimum, float maximum, float step, int32_t precision);
Value* BGSJSONUtil_CreateEnumeratedType(Value* property, const char* const* choices, uint32_t count);
Value* BGSJSONUtil_AttachHelpData(Value* property, const char* label, const char* description);
Value* BGSJSONUtil_AddGroup(Value* property, const char* section);

inline void PublishProperty(Value* schema, Value& property, Value& copy,
                            const char* const& key, const Value* configuredProperty)
{
    Value* value = Json_Value_ctor_jsoncpp(&copy, configuredProperty);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(schema, key), value);
    Json_Value_clear(&property);
}

void BSShader_Util_BSEffectShader_MetaData(Value* arRoot)
{
    BSShader_Util_BSShader_MetaData(arRoot);
    Value wip;
    Value copy;
    Json_Value_ctor_ValueType(&wip, Json::nullValue);

    PublishProperty(arRoot, wip, copy, BLOOD_ENABLED_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Enable", "Whether blood is enabled"), BLOOD_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, BASE_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&wip, "dds"),
            "Base Texture", "Path to the base texture"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, GRAYSCALE_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&wip, "dds"),
            "Palette", "Path to the palette texture"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&wip, "dds"),
            "Envmap Mask", "Path to the environment map mask texture"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, NORMAL_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&wip, "dds"),
            "Normal", "Path to the normal texture"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, EFFECT_LIGHTING_ENABLED_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Enable", "Whether effect lighting is enabled"), LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, LIGHTING_INFLUENCE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 2),
            "Influence", "Material lighting influence"), LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, FALLOFF_ENABLED_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Alpha", "Whether falloff settings drive alpha"), FALLOFF_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, FALLOFF_COLOR_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Color", "Whether falloff settings drive color"), FALLOFF_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, FALLOFF_START_ANGLE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1.0f, 3), 0.0f, 360.0f, 0.1f, 2),
            "Start Angle", "Falloff start angle"), FALLOFF_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, FALLOFF_START_OPACITY_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 2),
            "Start Opacity", "Falloff start opacity"), FALLOFF_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, FALLOFF_STOP_ANGLE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1.0f, 3), 0.0f, 360.0f, 0.1f, 2),
            "Stop Angle", "Falloff stop angle"), FALLOFF_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, FALLOFF_STOP_OPACITY_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 2),
            "Stop Opacity", "Falloff stop opacity"), FALLOFF_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, GRAYSCALE_TO_PALETTE_ALPHA_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Alpha", "Grayscale to palette alpha"), GRAYSCALE_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, SOFT_ENABLED_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
            "Soft", "Whether softness is enabled"), SOFT_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, SOFT_DEPTH_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 9999.0f, 3), 0.0f, 9999.0f, 1.0f, 1),
            "Depth", "Material softness depth"), SOFT_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, BASE_COLOR_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateColorType(&wip),
            "Base Color", "Base color for material"), BASE_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, BASE_COLOR_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 360.0f, 3), 0.0f, 360.0f, 0.01f, 2),
            "Color Scale", "Base color scale for material"), BASE_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ENVMAP_MIN_LOD_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 16.0f, 3), 0.0f, 16.0f, 1.0f, 1),
            "Min LOD", "Min LOD"), ENVIRONMENT_MAPPING_GROUP_JSON_VALUE));

    Json_Value_dtor(&wip);
}
}   // namespace ns_BSShader_Util_BSEffectShader_MetaData

// @f4 0x1427c62b0  bsshader/BSShaderData.cpp:1209
namespace ns_BSShader_Util_BSLightingShader_MetaData {
struct Value {
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments_;
    int64_t startOffset;
    int64_t endOffset;
};

extern const char* TEXTURES_GROUP_JSON_VALUE;
extern const char* DIFFUSE_TEXTURE_JSON_NAME;
extern const char* NORMAL_TEXTURE_JSON_NAME;
extern const char* GRAYSCALE_TEXTURE_JSON_NAME;
extern const char* SMOOTHSPEC_TEXTURE_JSON_NAME;
extern const char* GLOW_TEXTURE_JSON_NAME;
extern const char* INNER_LAYER_TEXTURE_JSON_NAME;
extern const char* WRINKLES_TEXTURE_JSON_NAME;
extern const char* ALPHA_GROUP_JSON_VALUE;
extern const char* ENABLE_EDITOR_ALPHA_REF_JSON_NAME;
extern const char* RIM_LIGHTING_GROUP_JSON_VALUE;
extern const char* RIM_LIGHTING_JSON_NAME;
extern const char* RIM_POWER_JSON_NAME;
extern const char* BACK_LIGHTING_GROUP_JSON_VALUE;
extern const char* BACK_LIGHTING_JSON_NAME;
extern const char* BACK_LIGHT_POWER_JSON_NAME;
extern const char* SUBSURFACE_LIGHTING_GROUP_JSON_VALUE;
extern const char* SUBSURFACE_LIGHTING_JSON_NAME;
extern const char* SUBSURFACE_LIGHTING_ROLLOFF_JSON_NAME;
extern const char* SPECULAR_GROUP_JSON_VALUE;
extern const char* SPECULAR_ENABLED_JSON_NAME;
extern const char* SPECULAR_COLOR_JSON_NAME;
extern const char* SPECULAR_MULT_JSON_NAME;
extern const char* SMOOTHNESS_JSON_NAME;
extern const char* FRESNEL_POWER_JSON_NAME;
extern const char* WETNESS_CONTROL_SPEC_SCALE_JSON_NAME;
extern const char* WETNESS_CONTROL_SPEC_POWER_SCALE_JSON_NAME;
extern const char* WETNESS_CONTROL_SPEC_MIN_JSON_NAME;
extern const char* WETNESS_CONTROL_ENV_MAP_SCALE_JSON_NAME;
extern const char* WETNESS_CONTROL_FRESNEL_POWER_JSON_NAME;
extern const char* WETNESS_CONTROL_METALNESS_JSON_NAME;
extern const char* ROOT_MATERIAL_PATH_JSON_NAME;
extern const char* ANISO_LIGHTING_JSON_NAME;
extern const char* EMITTANCE_GROUP_JSON_VALUE;
extern const char* EMIT_ENABLED_JSON_NAME;
extern const char* EMIT_COLOR_JSON_NAME;
extern const char* EMITTANCE_MULT_JSON_NAME;
extern const char* MISC_GROUP_JSON_VALUE;
extern const char* MODEL_SPACE_NORMALS_JSON_NAME;
extern const char* EXTERNAL_EMITTANCE_JSON_NAME;
extern const char* HIDE_SECRET_JSON_NAME;
extern const char* CAST_SHADOWS_JSON_NAME;
extern const char* DISSOLVE_FADE_JSON_NAME;
extern const char* GLOWMAP_GROUP_JSON_VALUE;
extern const char* GLOWMAP_JSON_NAME;
extern const char* PARALLAX_GROUP_JSON_VALUE;
extern const char* PARALLAX_TYPE_JSON_NAME;
extern const char* PARALLAX_OCCLUSION_HEIGHT_SCALE_JSON_NAME;
extern const char* PARALLAX_OCCLUSION_MAX_PASSES_JSON_NAME;
extern const char* PARALLAX_INNER_LAYER_USCALE_JSON_NAME;
extern const char* PARALLAX_INNER_LAYER_VSCALE_JSON_NAME;
extern const char* PARALLAX_REFRACTION_SCALE_JSON_NAME;
extern const char* PARALLAX_LAYER_THICKNESS_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_GROUP_JSON_VALUE;
extern const char* ENVIRONMENT_MAPPING_WINDOW_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_EYE_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_LIGHT_FADE_JSON_NAME;
extern const char* HAIR_GROUP_JSON_VALUE;
extern const char* HAIR_JSON_NAME;
extern const char* HAIR_TINT_COLOR_JSON_NAME;
extern const char* TREE_JSON_NAME;
extern const char* FACEGEN_JSON_NAME;
extern const char* SKINTINT_JSON_NAME;
extern const char* TESSELLATE_JSON_NAME;
extern const char* GRAYSCALE_GROUP_JSON_VALUE;
extern const char* GRAYSCALE_TO_PALETTE_SCALE_JSON_NAME;
extern const char* TESSELLATION_PNSCALE_JSON_NAME;
extern const char* TESSELLATION_FADEDISTANCE_JSON_NAME;
extern const char* DISPLACEMENT_BIAS_JSON_NAME;
extern const char* DISPLACEMENT_SCALE_JSON_NAME;
extern const char* TESSELLATION_DOMINANTUV_JSON_NAME;
extern const char* TESSELLATION_NORMALS_JSON_NAME;
extern const char* const PARALLAX_TYPE_NAMES[];

void BSShader_Util_BSShader_MetaData(Value* schema);
Value* Json_Value_ctor_ValueType(Value* value, int32_t type);
Value* Json_Value_ctor_jsoncpp(Value* destination, const Value* value);
Value* Json_Value_operator_index_char_jsoncpp(Value* value, const char* key);
Value* Json_Value_operator_assign(Value* destination, Value* value);
void Json_Value_clear(Value* value);
void Json_Value_dtor(Value* value);

Value* BGSJSONUtil_CreateFilenameType(Value* property, const char* extension);
Value* BGSJSONUtil_CreateBoolType(Value* property);
Value* BGSJSONUtil_CreateFloatType(Value* property);
Value* BGSJSONUtil_CreateColorType(Value* property);
Value* BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData_2(Value* property, int32_t minimum, int32_t maximum, int32_t step);
Value* BGSJSONUtil_CreateRangedType_JSONMetaData_2(Value* property, float minimum, float maximum, int32_t precision);
Value* BGSJSONUtil_AddSpinnerData(Value* property, float minimum, float maximum, float step, int32_t precision);
Value* BGSJSONUtil_CreateEnumeratedType(Value* property, const char* const* choices, uint32_t count);
Value* BGSJSONUtil_AttachHelpData(Value* property, const char* label, const char* description);
Value* BGSJSONUtil_AddGroup(Value* property, const char* section);

inline void PublishProperty(Value* schema, Value& property, Value& copy,
                            const char* const& key, const Value* configuredProperty)
{
    Value* value = Json_Value_ctor_jsoncpp(&copy, configuredProperty);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(schema, key), value);
    Json_Value_clear(&property);
}

void BSShader_Util_BSLightingShader_MetaData(Value* arRoot)
{
    BSShader_Util_BSShader_MetaData(arRoot);
    Value wip;
    Value copy;
    Json_Value_ctor_ValueType(&wip, Json::nullValue);

    PublishProperty(arRoot, wip, copy, DIFFUSE_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&wip, "dds"),
                "Diffuse", "Path to the diffuse texture"),
            TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, NORMAL_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&wip, "dds"),
                "Normal", "Path to the normal texture"),
            TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, GRAYSCALE_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&wip, "dds"),
                "Palette", "Path to the palette texture"),
            TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, SMOOTHSPEC_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&wip, "dds"),
                "Smoothness/Specular mask", "Path to the smoothness mask/specular mask texture"),
            TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, GLOW_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&wip, "dds"),
                "Glow", "Path to the glow or other specialty texture"),
            TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, INNER_LAYER_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&wip, "dds"),
                "InnerLayer", "Path to the inner layer texture"),
            TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, WRINKLES_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&wip, "dds"),
                "Wrinkles", "Path to the wrinkles texture"),
            TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ENABLE_EDITOR_ALPHA_REF_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Editor Alpha Test Ref", "Whether to enable editor alpha test ref"),
            ALPHA_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, RIM_LIGHTING_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Rim Lighting", "Whether or not rim lighting is enabled"),
            RIM_LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, RIM_POWER_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateFloatType(&wip), 0.1f, 1e+01f, 0.1f, 1),
                "Power", "Rim lighting power"),
            RIM_LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, BACK_LIGHTING_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Back lighting", "Back lighting"),
            BACK_LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, BACK_LIGHT_POWER_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateFloatType(&wip), 0.0f, 1e+03f, 0.01f, 2),
                "Power", "Back lighting power"),
            BACK_LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, SUBSURFACE_LIGHTING_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Subsurface Lighting", "Whether or not subsurface lighting is enabled"),
            SUBSURFACE_LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, SUBSURFACE_LIGHTING_ROLLOFF_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateFloatType(&wip), 0.0f, 1e+01f, 0.1f, 1),
                "Rolloff", "Subsurface lighting rolloff"),
            SUBSURFACE_LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, SPECULAR_ENABLED_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Specular", "Whether Specular is enabled"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, SPECULAR_COLOR_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateColorType(&wip),
                "Specular color", "Specular color"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, SPECULAR_MULT_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 255.0f, 3), 0.0f, 1e+01f, 0.01f, 2),
                "Specular Scale", "Specular Scale"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, SMOOTHNESS_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Smoothness", "Smoothness scale"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, FRESNEL_POWER_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Fresnel Power", "Base Fresnel Power"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, WETNESS_CONTROL_SPEC_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Spec Scale", "World Wetness Control Parms"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, WETNESS_CONTROL_SPEC_POWER_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Spec Power Scale", "World Wetness Control Parms"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, WETNESS_CONTROL_SPEC_MIN_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Spec Min Scale", "World Wetness Control Parms"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, WETNESS_CONTROL_ENV_MAP_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Env Map Scale", "World Wetness Control Parms"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, WETNESS_CONTROL_FRESNEL_POWER_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Fresnel Power", "World Wetness Control Parms"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, WETNESS_CONTROL_METALNESS_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Metalness", "World Wetness Control Parms"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ROOT_MATERIAL_PATH_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&wip, "bgsm"),
                "RootMaterialPath", "Path to the root bgsm file"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ANISO_LIGHTING_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Anisotropic lighting", "Whether anisotropic lighting is enabled"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, EMIT_ENABLED_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Emit", "Whether emittance is enabled"),
            EMITTANCE_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, EMIT_COLOR_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateColorType(&wip),
                "Color", "Emittance is color"),
            EMITTANCE_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, EMITTANCE_MULT_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1e+01f, 3), 0.0f, 1e+01f, 0.1f, 1),
                "Scale", "Emittance scale"),
            EMITTANCE_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, MODEL_SPACE_NORMALS_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Model Space Normals", "Whether model space normals are enabled"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, EXTERNAL_EMITTANCE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "External emittance", "External emittance"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, HIDE_SECRET_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Hide Secret", "Hide secret... yeah, no clue"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, CAST_SHADOWS_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Cast Shadows", "Whether this casts shadows"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, DISSOLVE_FADE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Dissolve Fade", "Dissolve Fade"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, GLOWMAP_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Apply Glowmap to Emit", "Apply glowmap to emittance"),
            GLOWMAP_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, PARALLAX_TYPE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateEnumeratedType(&wip, PARALLAX_TYPE_NAMES, 4),
                "Type", "Type of parallax"),
            PARALLAX_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, PARALLAX_OCCLUSION_HEIGHT_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1e+01f, 3), 0.0f, 1e+01f, 0.1f, 1),
                "Height Scale", "Parallax occlusion height scale"),
            PARALLAX_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, PARALLAX_OCCLUSION_MAX_PASSES_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData_2(&wip, 1, 320, 3), 1.0f, 3.2e+02f, 1.0f, 0),
                "Num Steps", "Parallax occlusion max pases"),
            PARALLAX_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, PARALLAX_INNER_LAYER_USCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, -1e+02f, 1e+02f, 3), -1e+02f, 1e+02f, 0.1f, 1),
                "Inner Layer U Scale", "Parallax inner layer U scale"),
            PARALLAX_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, PARALLAX_INNER_LAYER_VSCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, -1e+02f, 1e+02f, 3), -1e+02f, 1e+02f, 0.1f, 1),
                "Inner Layer V Scale", "Parallax inner layer V scale"),
            PARALLAX_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, PARALLAX_REFRACTION_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Refraction Scale", "Parallax inner refraction scale"),
            PARALLAX_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, PARALLAX_LAYER_THICKNESS_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 5.0f, 5e+02f, 3), 5.0f, 5e+02f, 0.1f, 1),
                "Layer Thickness", "Parallax layer thickness"),
            PARALLAX_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ENVIRONMENT_MAPPING_WINDOW_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Window", "Window environment mapping"),
            ENVIRONMENT_MAPPING_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ENVIRONMENT_MAPPING_EYE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Eye", "Eye environment mapping"),
            ENVIRONMENT_MAPPING_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, ENVIRONMENT_MAPPING_LIGHT_FADE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Light Fade", "Environment mapping light fade"),
            ENVIRONMENT_MAPPING_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, HAIR_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Hair", "Whether or not hair is enabled"),
            HAIR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, HAIR_TINT_COLOR_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateColorType(&wip),
                "Hair Tint", "Hair tint color"),
            HAIR_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, TREE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Enable Tree", "Whether or not tree is enabled"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, FACEGEN_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Enable Facegen", "Whether or not facegen is enabled"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, SKINTINT_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Skin Tint", "Whether or not this is a skin tint material"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, TESSELLATE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Tessellate", "Whether or not this object should be tessellated"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, GRAYSCALE_TO_PALETTE_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 3.6e+02f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Scale", "Grayscale to palette scale"),
            GRAYSCALE_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, TESSELLATION_PNSCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 1),
                "PN Triangles Scale", "0 ==  flat tessellation, 1 == full PN Triangles."),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, TESSELLATION_FADEDISTANCE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.01f, 1e+06f, 3), 0.01f, 1e+06f, 1.0f, 1),
                "Distance(m) at which Tessellation starts to fade in", "## is distance in meters"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, DISPLACEMENT_BIAS_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, -1.0f, 1.0f, 3), -1.0f, 1.0f, 0.01f, 1),
                "Displacement Texture  Bias", "Value to add to the displacement before scale."),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, DISPLACEMENT_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&wip, 0.0f, 2e+01f, 3), 0.0f, 1.0f, 0.01f, 1),
                "Displacement Texture Scale", "Value to multiply the biased displacement by before offsetting tessellated verts"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, TESSELLATION_DOMINANTUV_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Needs Dominant UV", "Whether or not this mesh needs dominant data generated for displacement"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(arRoot, wip, copy, TESSELLATION_NORMALS_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&wip),
                "Needs Crackfree Normals", "Whether or not this mesh needs crackfree normals data generated"),
            MISC_GROUP_JSON_VALUE));

    Json_Value_dtor(&wip);
}
}   // namespace ns_BSShader_Util_BSLightingShader_MetaData

// @f4 0x1427c7da0  bsshader/BSShaderData.cpp:1469
namespace ns_BSShader_Util_SetJSONTextureName {
struct StringToken {
    StringToken* InitFromString(const char* str);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct BSShaderTextureSet {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void GetTextureFilenameFS();
    virtual const char* getName(int index);
};

extern "C" {
    extern char str_empty;
}

void* Json_Value_operator_index_char_jsoncpp(void* manager, void* key);
void Json_Value_operator_assign(void* holder, StringToken* token);
StringToken* Json_Value_ctor_bool(StringToken* token, bool flag);

void BSShader_Util_SetJSONTextureName(void* arRoot, void* apMemberName, void* apHasTextureFlagName, BSShaderTextureSet* arSet, int aeType)
{
    StringToken token;
    const char* name = arSet->getName(aeType);
    StringToken* first = token.InitFromString(name ? name : &str_empty);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, apMemberName), first);
    int empty = (name == 0) || (*name == 0);
    StringToken* second = Json_Value_ctor_bool(&token, !(uint8_t)empty);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, apHasTextureFlagName), second);
}
}   // namespace ns_BSShader_Util_SetJSONTextureName

// @f4 0x1427c7e70  bsshader/BSShaderData.cpp:1492
namespace ns_BSShader_Util_BSShader_CollectValues {
struct Value {
    uint64_t value_;
    uint32_t kind;
    void* comments_;
    intptr_t start;
    intptr_t limit;
};

struct BSShaderData {
    uint8_t stateBeforeWetnessControlScreenSpaceReflections[0x54];
    bool bWetnessControl_ScreenSpaceReflections;
    uint8_t stateBeforeAlpha[0xb];
    float fAlpha;
    uint8_t stateBeforeBlending[0x14];
    bool bAlphaBlend;
    uint8_t stateBeforeSourceBlend[0x3];
    uint32_t eAlphaSrcBlendMode;
    uint32_t eAlphaDestBlendMode;
    bool bAlphaTest;
    uint8_t stateBeforeAlphaTestRef[0x7];
    uint8_t ucAlphaTestRef;
    uint8_t stateBeforeDecal[0x4];
    bool bDecal;
    uint8_t stateBeforeDecalNoFade[0x2];
    bool bNoFade;
    uint8_t stateBeforeTwoSided[0x4];
    bool bTwoSided;
    uint8_t stateBeforeScreenSpaceReflections[0x9];
    bool bScreenSpaceReflections;
    bool bNonOccluder;
    bool bSkewSpecularAlpha;
    uint8_t stateBeforeZBufferWrite[0x13];
    bool bZBufferWrite;
    bool bZBufferTest;
    bool bRefraction;
    float fRefractionPower;
    bool bRefractionFalloff;
    uint8_t stateBeforeEnvironmentMapping[0xb9];
    bool bEnvironmentMapping;
    uint8_t stateBeforeEnvironmentMappingMaskScale[0x5];
    float fEnvironmentMappingMaskScale;
    uint8_t stateBeforeUOffset[0x28];
    float UVoffset_x;
    float UVoffset_y;
    float UVScale_x;
    float UVScale_y;
    bool bGrayscaleToPaletteColor;
    uint8_t stateBeforeTilingMode[0x1b];
    uint32_t eClampMode;
};

extern const char* TILE_U_JSON_NAME;
extern const char* TILE_V_JSON_NAME;
extern const char* U_OFFSET_JSON_NAME;
extern const char* V_OFFSET_JSON_NAME;
extern const char* U_SCALE_JSON_NAME;
extern const char* V_SCALE_JSON_NAME;
extern const char* ALPHA_JSON_NAME;
extern const char* ALPHA_BLEND_MODE_JSON_NAME;
extern const char* ALPHA_TEST_REF_JSON_NAME;
extern const char* ALPHA_TEST_JSON_NAME;
extern const char* ZBUFFER_WRITE_JSON_NAME;
extern const char* ZBUFFER_TEST_JSON_NAME;
extern const char* SCREENSPACEREFLECTION_JSON_NAME;
extern const char* WETNESS_CONTROL_SCREENSPACEREFLECTION_JSON_NAME;
extern const char* DECAL_JSON_NAME;
extern const char* TWO_SIDED_JSON_NAME;
extern const char* DECAL_NO_FADE_JSON_NAME;
extern const char* REFRACTION_JSON_NAME;
extern const char* REFRACTION_FALLOFF_JSON_NAME;
extern const char* REFRACTION_POWER_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_MASK_SCALE_JSON_NAME;
extern const char* GRAYSCALE_TO_PALETTE_COLOR_JSON_NAME;
extern const char* NONOCCLUDER_JSON_NAME;
extern const char* SKEW_SPECULAR_ALPHA_JSON_NAME;
extern const char* BLEND_MODE_NONE;
extern const char* BLEND_MODE_STANDARD;
extern const char* BLEND_MODE_ADDITIVE;
extern const char* BLEND_MODE_MULTIPLICATIVE;

Value* Json_Value_ctor_char_jsoncpp_2(Value* value, const char* text);
Value* Json_Value_ctor_double(Value* value, double number);
Value* Json_Value_ctor_bool(Value* value, bool flag);
Value* Json_Value_ctor_int(Value* value, unsigned number);
Value* Json_Value_operator_index_char_jsoncpp(Value* object, const char* key);
Value* Json_Value_operator_assign(Value* value, const Value* other);

void BSShader_Util_BSShader_CollectValues(Value* arRoot, const BSShaderData& arData)
{
    Value value;
    bool tileU = false;
    bool tileV = false;
    switch (arData.eClampMode) {
        case BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T: tileV = true; break;
        case BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T: tileU = true; break;
        case BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T: tileU = tileV = true; break;
    }
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, TILE_U_JSON_NAME), Json_Value_ctor_bool(&value, tileU));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, TILE_V_JSON_NAME), Json_Value_ctor_bool(&value, tileV));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, U_OFFSET_JSON_NAME), Json_Value_ctor_double(&value, arData.UVoffset_x));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, V_OFFSET_JSON_NAME), Json_Value_ctor_double(&value, arData.UVoffset_y));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, U_SCALE_JSON_NAME), Json_Value_ctor_double(&value, arData.UVScale_x));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, V_SCALE_JSON_NAME), Json_Value_ctor_double(&value, arData.UVScale_y));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ALPHA_JSON_NAME), Json_Value_ctor_double(&value, arData.fAlpha));
    const char* blendMode = BLEND_MODE_NONE;
    if (arData.bAlphaBlend) {
        if (arData.eAlphaSrcBlendMode == NiAlphaProperty::ALPHA_SRCALPHA) {
            if (arData.eAlphaDestBlendMode == NiAlphaProperty::ALPHA_INVSRCALPHA)
                blendMode = BLEND_MODE_STANDARD;
            else if (arData.eAlphaDestBlendMode == NiAlphaProperty::ALPHA_ONE)
                blendMode = BLEND_MODE_ADDITIVE;
        } else if (arData.eAlphaSrcBlendMode == NiAlphaProperty::ALPHA_DESTCOLOR && arData.eAlphaDestBlendMode == NiAlphaProperty::ALPHA_ZERO) {
            blendMode = BLEND_MODE_MULTIPLICATIVE;
        }
    }
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ALPHA_BLEND_MODE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, blendMode));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ALPHA_TEST_REF_JSON_NAME), Json_Value_ctor_int(&value, arData.ucAlphaTestRef));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ALPHA_TEST_JSON_NAME), Json_Value_ctor_bool(&value, arData.bAlphaTest));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ZBUFFER_WRITE_JSON_NAME), Json_Value_ctor_bool(&value, arData.bZBufferWrite));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ZBUFFER_TEST_JSON_NAME), Json_Value_ctor_bool(&value, arData.bZBufferTest));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, SCREENSPACEREFLECTION_JSON_NAME), Json_Value_ctor_bool(&value, arData.bScreenSpaceReflections));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, WETNESS_CONTROL_SCREENSPACEREFLECTION_JSON_NAME), Json_Value_ctor_bool(&value, arData.bWetnessControl_ScreenSpaceReflections));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, DECAL_JSON_NAME), Json_Value_ctor_bool(&value, arData.bDecal));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, TWO_SIDED_JSON_NAME), Json_Value_ctor_bool(&value, arData.bTwoSided));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, DECAL_NO_FADE_JSON_NAME), Json_Value_ctor_bool(&value, arData.bNoFade));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, NONOCCLUDER_JSON_NAME), Json_Value_ctor_bool(&value, arData.bNonOccluder));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, SKEW_SPECULAR_ALPHA_JSON_NAME), Json_Value_ctor_bool(&value, arData.bSkewSpecularAlpha));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, REFRACTION_JSON_NAME), Json_Value_ctor_bool(&value, arData.bRefraction));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, REFRACTION_FALLOFF_JSON_NAME), Json_Value_ctor_bool(&value, arData.bRefractionFalloff));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, REFRACTION_POWER_JSON_NAME), Json_Value_ctor_double(&value, arData.fRefractionPower));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ENVIRONMENT_MAPPING_JSON_NAME), Json_Value_ctor_bool(&value, arData.bEnvironmentMapping));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ENVIRONMENT_MAPPING_MASK_SCALE_JSON_NAME), Json_Value_ctor_double(&value, arData.fEnvironmentMappingMaskScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, GRAYSCALE_TO_PALETTE_COLOR_JSON_NAME), Json_Value_ctor_bool(&value, arData.bGrayscaleToPaletteColor));
}
}   // namespace ns_BSShader_Util_BSShader_CollectValues

// @f4 0x1427c8390  bsshader/BSShaderData.cpp:1560
namespace ns_BSShader_Util_BSEffectShader_CollectValues {
extern float RAD_TO_DEG_BSShaderData;

struct Value
{
    uint64_t value_;
    uint32_t kind;
    void* comments_;
    intptr_t start;
    intptr_t limit;
};

struct MaterialTextureSet;

struct BSShaderData {
    uint8_t materialStateBeforeBaseColorRed[0x1c];
    float EmittanceColor_r;
    float EmittanceColor_g;
    float EmittanceColor_b;
    float fEmittanceColorScale;
    float fLightingInfluence;
    uint8_t ucEnvmapMinLOD;
    uint8_t materialStateBeforeBBloodEnabled[0x6a];
    bool bBloodEnabled;
    uint8_t materialStateBeforeBEffectLightingEnabled[0x1];
    bool bEffectLightingEnabled;
    uint8_t materialStateBeforeBFalloffEnabled[0xf1];
    bool bFalloffEnabled;
    bool bRGBFalloffEnabled;
    uint8_t materialStateBeforeFFalloffStartAngle[0x3];
    float FalloffData_r;
    float FalloffData_g;
    float FalloffData_b;
    float FalloffData_a;
    bool bSoftEnabled;
    uint8_t materialStateBeforeFSoftDepth[0x3];
    float fSoftDepth;
    uint8_t materialStateBeforeBGrayscaleToPaletteAlpha[0x11];
    bool bGrayscaleToPaletteAlpha;
    uint8_t materialStateBeforeTextureSet[0x12];
    MaterialTextureSet* spTextureSet;
};

extern const char* NORMAL_TEXTURE_JSON_NAME;
extern const char* ENVIRONMENT_MAP_TEXTURE_JSON_NAME;
extern const char* ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME;
extern const char* HAS_NORMAL_TEXTURE_JSON_NAME;
extern const char* HAS_ENVIRONMENT_MAP_TEXTURE_JSON_NAME;
extern const char* HAS_ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME;
extern const char* BASE_TEXTURE_JSON_NAME;
extern const char* GRAYSCALE_TEXTURE_JSON_NAME;
extern const char* HAS_BASE_TEXTURE_JSON_NAME;
extern const char* BLOOD_ENABLED_JSON_NAME;
extern const char* EFFECT_LIGHTING_ENABLED_JSON_NAME;
extern const char* FALLOFF_ENABLED_JSON_NAME;
extern const char* FALLOFF_COLOR_JSON_NAME;
extern const char* HAS_GRAYSCALE_TEXTURE_JSON_NAME;
extern const char* GRAYSCALE_TO_PALETTE_ALPHA_JSON_NAME;
extern const char* SOFT_ENABLED_JSON_NAME;
extern const char* BASE_COLOR_JSON_NAME;
extern const char* BASE_COLOR_SCALE_JSON_NAME;
extern const char* FALLOFF_START_ANGLE_JSON_NAME;
extern const char* FALLOFF_START_OPACITY_JSON_NAME;
extern const char* FALLOFF_STOP_ANGLE_JSON_NAME;
extern const char* FALLOFF_STOP_OPACITY_JSON_NAME;
extern const char* LIGHTING_INFLUENCE_JSON_NAME;
extern const char* ENVMAP_MIN_LOD_JSON_NAME;
extern const char* SOFT_DEPTH_JSON_NAME;


void BSShader_Util_BSShader_CollectValues(Value* root, const BSShaderData* material);
void BSShader_Util_SetJSONTextureName(Value* root, const char* textureKey, const char* enableKey, MaterialTextureSet* textures, int32_t slot);
Value* Json_Value_ctor_char_jsoncpp_2(Value* value, const char* text);
Value* Json_Value_ctor_double(Value* value, double number);
Value* Json_Value_ctor_bool(Value* value, bool flag);
Value* Json_Value_operator_index_char_jsoncpp(Value* object, const char* key);
Value* Json_Value_operator_assign(Value* value, const Value* other);

Value* Json_Value_ctor_int(Value* value, unsigned number);

// Writes a color as "#rrggbb".
static inline void FormatColor(char* text, float red, float green, float blue)
{
    text[0] = '#';
    text[7] = 0;
    const uint32_t redByte = static_cast<uint32_t>(red * 255.0f);
    text[1] = "0123456789abcdef"[(redByte >> 4) & 0xf];
    text[2] = "0123456789abcdef"[redByte & 0xf];
    const uint32_t greenByte = static_cast<uint32_t>(green * 255.0f);
    text[3] = "0123456789abcdef"[(greenByte >> 4) & 0xf];
    text[4] = "0123456789abcdef"[greenByte & 0xf];
    const uint32_t blueByte = static_cast<uint32_t>(blue * 255.0f);
    text[5] = "0123456789abcdef"[(blueByte >> 4) & 0xf];
    text[6] = "0123456789abcdef"[blueByte & 0xf];
}


void BSShader_Util_BSEffectShader_CollectValues(Value* arRoot, const BSShaderData& material) {
    Value value;
    char color[8];
    if (MaterialTextureSet* textures = material.spTextureSet) {
        BSShader_Util_SetJSONTextureName(arRoot, BASE_TEXTURE_JSON_NAME, HAS_BASE_TEXTURE_JSON_NAME, textures, BSShaderProperty::TEXTYPE_DIFFUSE);
        BSShader_Util_SetJSONTextureName(arRoot, GRAYSCALE_TEXTURE_JSON_NAME, HAS_GRAYSCALE_TEXTURE_JSON_NAME, textures, BSShaderProperty::TEXTYPE_NORMAL);
        BSShader_Util_SetJSONTextureName(arRoot, ENVIRONMENT_MAP_TEXTURE_JSON_NAME, HAS_ENVIRONMENT_MAP_TEXTURE_JSON_NAME, textures, BSShaderProperty::TEXTYPE_GLOW);
        BSShader_Util_SetJSONTextureName(arRoot, NORMAL_TEXTURE_JSON_NAME, HAS_NORMAL_TEXTURE_JSON_NAME, textures, BSShaderProperty::TEXTYPE_HEIGHT);
        BSShader_Util_SetJSONTextureName(arRoot, ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME, HAS_ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME, textures, BSShaderProperty::TEXTYPE_ENV);
    } else {
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, BASE_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, GRAYSCALE_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ENVIRONMENT_MAP_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, NORMAL_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
    }
    BSShader_Util_BSShader_CollectValues(arRoot, &material);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, BLOOD_ENABLED_JSON_NAME), Json_Value_ctor_bool(&value, material.bBloodEnabled));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, EFFECT_LIGHTING_ENABLED_JSON_NAME), Json_Value_ctor_bool(&value, material.bEffectLightingEnabled));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, FALLOFF_ENABLED_JSON_NAME), Json_Value_ctor_bool(&value, material.bFalloffEnabled));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, FALLOFF_COLOR_JSON_NAME), Json_Value_ctor_bool(&value, material.bRGBFalloffEnabled));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, GRAYSCALE_TO_PALETTE_ALPHA_JSON_NAME), Json_Value_ctor_bool(&value, material.bGrayscaleToPaletteAlpha));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, SOFT_ENABLED_JSON_NAME), Json_Value_ctor_bool(&value, material.bSoftEnabled));
    FormatColor(color, material.EmittanceColor_r, material.EmittanceColor_g, material.EmittanceColor_b);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, BASE_COLOR_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, color));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, BASE_COLOR_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material.fEmittanceColorScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, FALLOFF_START_ANGLE_JSON_NAME), Json_Value_ctor_double(&value, acosf(material.FalloffData_r) * RAD_TO_DEG_BSShaderData));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, FALLOFF_STOP_ANGLE_JSON_NAME), Json_Value_ctor_double(&value, acosf(material.FalloffData_g) * RAD_TO_DEG_BSShaderData));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, FALLOFF_START_OPACITY_JSON_NAME), Json_Value_ctor_double(&value, material.FalloffData_b));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, FALLOFF_STOP_OPACITY_JSON_NAME), Json_Value_ctor_double(&value, material.FalloffData_a));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, LIGHTING_INFLUENCE_JSON_NAME), Json_Value_ctor_double(&value, material.fLightingInfluence));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ENVMAP_MIN_LOD_JSON_NAME), Json_Value_ctor_int(&value, material.ucEnvmapMinLOD));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, SOFT_DEPTH_JSON_NAME), Json_Value_ctor_double(&value, material.fSoftDepth));
}
}   // namespace ns_BSShader_Util_BSEffectShader_CollectValues

// @f4 0x1427c88e0  bsshader/BSShaderData.cpp:1598
namespace ns_BSShader_Util_BSLightingShader_CollectValues {
struct Value
{
    uint64_t data;
    uint32_t kind;
    void* comments;
    intptr_t start;
    intptr_t limit;
};

struct BSShaderTextureSet;
typedef const char* (*TexturePath)(BSShaderTextureSet* textures, uint32_t slot);

struct BSShaderTextureSet
{
    const TexturePath* vtable;
};

// Lighting shader material settings, as saved to a material (BGSM) file.
struct BSShaderData
{
    uint8_t unmapped0[0x8];
    bool bSpecularEnabled;
    uint8_t unmapped9[0x3];
    float SpecularColor_r;
    float SpecularColor_g;
    float SpecularColor_b;
    float fSpecularMult;
    float EmittanceColor_r;
    float EmittanceColor_g;
    float EmittanceColor_b;
    uint8_t unmapped28[0xc];
    float fSmoothness;
    float fFresnelPower_ShaderDataEntry;
    float fWetnessControl_SpecScale_ShaderDataEntry;
    float fWetnessControl_SpecPowerScale_ShaderDataEntry;
    float fWetnessControl_SpecMin_ShaderDataEntry;
    float fWetnessControl_EnvMapScale_ShaderDataEntry;
    float fWetnessControl_FresnelPower_ShaderDataEntry;
    float fWetnessControl_Metalness_ShaderDataEntry;
    uint8_t unmapped54[0x4];
    BSFixedString rootMaterialPath;
    uint8_t unmapped60[0x4];
    float fEmittanceMult;
    float fLookupScale;
    bool bEmitEnabled;
    uint8_t unmapped6d[0x20];
    bool bEnableEditorAlphaRef;
    uint8_t unmapped8e[0x2];
    bool bModelSpaceNormals;
    uint8_t unmapped91[0x1];
    bool bExternalEmittance;
    bool bHideSecret;
    uint8_t unmapped94[0x2];
    bool bFacegen;
    bool SkinTint;
    bool bHair;
    uint8_t unmapped99[0x1];
    bool bTree;
    uint8_t unmapped9b[0x3];
    bool bCastShadows;
    bool bReceiveShadows;
    bool bDissolveFade;
    uint8_t unmappeda1[0x1];
    bool bAssumeShadowmask;
    uint8_t unmappeda3[0x3];
    bool Tessellate;
    bool bBackLighting;
    bool bSubSurfaceLighting;
    bool bRimLighting;
    uint8_t unmappedaa[0x2];
    float fSubSurfaceRolloff;
    float fRimPower;
    float fBackLightPower;
    bool bAnisoLighting;
    uint8_t unmappedb9[0x93];
    float fParallaxOcclusionHeightScale;
    float fParallaxOcclusionMaxPasses;
    float fParallaxLayerThickness;
    float fParallaxRefractionScale;
    float fParallaxInnerLayerUScale;
    float fParallaxInnerLayerVScale;
    uint8_t unmapped164[0x17];
    bool bEnvironmentMappingEye;
    bool bEnvironmentMappingWindow;
    uint8_t unmapped17d[0x43];
    float HairTintColor_r;
    float HairTintColor_g;
    float HairTintColor_b;
    uint8_t unmapped1cc[0x4];
    BSShaderTextureSet* spTextureSet;
};

extern const char* DIFFUSE_TEXTURE_JSON_NAME;
extern const char* NORMAL_TEXTURE_JSON_NAME;
extern const char* SMOOTHSPEC_TEXTURE_JSON_NAME;
extern const char* ENVIRONMENT_MAP_TEXTURE_JSON_NAME;
extern const char* GLOW_TEXTURE_JSON_NAME;
extern const char* INNER_LAYER_TEXTURE_JSON_NAME;
extern const char* WRINKLES_TEXTURE_JSON_NAME;
extern const char* HAS_DIFFUSE_TEXTURE_JSON_NAME;
extern const char* HAS_NORMAL_TEXTURE_JSON_NAME;
extern const char* HAS_SMOOTHSPEC_TEXTURE_JSON_NAME;
extern const char* HAS_ENVIRONMENT_MAP_TEXTURE_JSON_NAME;
extern const char* HAS_GLOW_TEXTURE_JSON_NAME;
extern const char* HAS_INNER_LAYER_TEXTURE_JSON_NAME;
extern const char* HAS_WRINKLES_TEXTURE_JSON_NAME;
extern const char* ENABLE_EDITOR_ALPHA_REF_JSON_NAME;
extern const char* RIM_LIGHTING_JSON_NAME;
extern const char* RIM_POWER_JSON_NAME;
extern const char* BACK_LIGHT_POWER_JSON_NAME;
extern const char* SUBSURFACE_LIGHTING_JSON_NAME;
extern const char* SUBSURFACE_LIGHTING_ROLLOFF_JSON_NAME;
extern const char* SPECULAR_ENABLED_JSON_NAME;
extern const char* SPECULAR_COLOR_JSON_NAME;
extern const char* SPECULAR_MULT_JSON_NAME;
extern const char* SMOOTHNESS_JSON_NAME;
extern const char* FRESNEL_POWER_JSON_NAME;
extern const char* WETNESS_CONTROL_SPEC_SCALE_JSON_NAME;
extern const char* WETNESS_CONTROL_SPEC_POWER_SCALE_JSON_NAME;
extern const char* WETNESS_CONTROL_SPEC_MIN_JSON_NAME;
extern const char* WETNESS_CONTROL_ENV_MAP_SCALE_JSON_NAME;
extern const char* WETNESS_CONTROL_FRESNEL_POWER_JSON_NAME;
extern const char* WETNESS_CONTROL_METALNESS_JSON_NAME;
extern const char* ANISO_LIGHTING_JSON_NAME;
extern const char* EMIT_ENABLED_JSON_NAME;
extern const char* EMIT_COLOR_JSON_NAME;
extern const char* EMITTANCE_MULT_JSON_NAME;
extern const char* MODEL_SPACE_NORMALS_JSON_NAME;
extern const char* EXTERNAL_EMITTANCE_JSON_NAME;
extern const char* BACK_LIGHTING_JSON_NAME;
extern const char* RECEIVE_SHADOWS_JSON_NAME;
extern const char* HIDE_SECRET_JSON_NAME;
extern const char* CAST_SHADOWS_JSON_NAME;
extern const char* DISSOLVE_FADE_JSON_NAME;
extern const char* ASSUME_SHADOWMASK_JSON_NAME;
extern const char* GLOWMAP_JSON_NAME;
extern const char* PARALLAX_OCCLUSION_HEIGHT_SCALE_JSON_NAME;
extern const char* PARALLAX_OCCLUSION_MAX_PASSES_JSON_NAME;
extern const char* PARALLAX_INNER_LAYER_USCALE_JSON_NAME;
extern const char* PARALLAX_INNER_LAYER_VSCALE_JSON_NAME;
extern const char* PARALLAX_REFRACTION_SCALE_JSON_NAME;
extern const char* PARALLAX_LAYER_THICKNESS_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_WINDOW_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_EYE_JSON_NAME;
extern const char* HAIR_JSON_NAME;
extern const char* HAIR_TINT_COLOR_JSON_NAME;
extern const char* TREE_JSON_NAME;
extern const char* FACEGEN_JSON_NAME;
extern const char* SKINTINT_JSON_NAME;
extern const char* TESSELLATE_JSON_NAME;
extern const char* GRAYSCALE_TEXTURE_JSON_NAME;
extern const char* HAS_GRAYSCALE_TEXTURE_JSON_NAME;
extern const char* DISPLACEMENT_TEXTURE_JSON_NAME;
extern const char* HAS_DISPLACEMENT_TEXTURE_JSON_NAME;
extern const char* ROOT_MATERIAL_PATH_JSON_NAME;
extern const char* GRAYSCALE_TO_PALETTE_SCALE_JSON_NAME;

void BSShader_Util_BSShader_CollectValues(Value* root);
void BSShader_Util_SetJSONTextureName(Value* root, const char* textureKey, const char* enableKey, BSShaderTextureSet* textures, int32_t slot);
Value* Json_Value_ctor_char_jsoncpp_2(Value* value, const char* text);
Value* Json_Value_ctor_double(Value* value, double number);
Value* Json_Value_ctor_bool(Value* value, bool flag);
Value* Json_Value_operator_index_char_jsoncpp(Value* object, const char* key);
Value* Json_Value_operator_assign(Value* value, const Value* other);
const char* BSFixedString_QString(const BSFixedString* text);

// Writes a color as "#rrggbb".
static inline void FormatColor(char* text, float red, float green, float blue)
{
    text[0] = '#';
    text[7] = 0;
    const uint32_t redByte = static_cast<uint32_t>(red * 255.0f);
    text[1] = "0123456789abcdef"[(redByte >> 4) & 0xf];
    text[2] = "0123456789abcdef"[redByte & 0xf];
    const uint32_t greenByte = static_cast<uint32_t>(green * 255.0f);
    text[3] = "0123456789abcdef"[(greenByte >> 4) & 0xf];
    text[4] = "0123456789abcdef"[greenByte & 0xf];
    const uint32_t blueByte = static_cast<uint32_t>(blue * 255.0f);
    text[5] = "0123456789abcdef"[(blueByte >> 4) & 0xf];
    text[6] = "0123456789abcdef"[blueByte & 0xf];
}

// Saves the material settings into a JSON object, one key per setting; the key names are the extern strings.
void BSShader_Util_BSLightingShader_CollectValues(Value* arRoot, const BSShaderData& material)
{
    BSShader_Util_BSShader_CollectValues(arRoot);
    Value value;
    char color[8];
    if (BSShaderTextureSet* textures = material.spTextureSet)
    {
        BSShader_Util_SetJSONTextureName(arRoot, DIFFUSE_TEXTURE_JSON_NAME, HAS_DIFFUSE_TEXTURE_JSON_NAME, textures, BSShaderProperty::TEXTYPE_DIFFUSE);
        BSShader_Util_SetJSONTextureName(arRoot, NORMAL_TEXTURE_JSON_NAME, HAS_NORMAL_TEXTURE_JSON_NAME, textures, BSShaderProperty::TEXTYPE_NORMAL);
        BSShader_Util_SetJSONTextureName(arRoot, SMOOTHSPEC_TEXTURE_JSON_NAME, HAS_SMOOTHSPEC_TEXTURE_JSON_NAME, textures, BSShaderProperty::TEXTYPE_SMOOTHSPEC);
        BSShader_Util_SetJSONTextureName(arRoot, GRAYSCALE_TEXTURE_JSON_NAME, HAS_GRAYSCALE_TEXTURE_JSON_NAME, textures, BSShaderProperty::TEXTYPE_HEIGHT);
        BSShader_Util_SetJSONTextureName(arRoot, ENVIRONMENT_MAP_TEXTURE_JSON_NAME, HAS_ENVIRONMENT_MAP_TEXTURE_JSON_NAME, textures, BSShaderProperty::TEXTYPE_ENV);
        BSShader_Util_SetJSONTextureName(arRoot, GLOW_TEXTURE_JSON_NAME, HAS_GLOW_TEXTURE_JSON_NAME, textures, BSShaderProperty::TEXTYPE_GLOW);
        BSShader_Util_SetJSONTextureName(arRoot, INNER_LAYER_TEXTURE_JSON_NAME, HAS_INNER_LAYER_TEXTURE_JSON_NAME, textures, BSShaderProperty::TEXTYPE_MULTILAYER);
        BSShader_Util_SetJSONTextureName(arRoot, WRINKLES_TEXTURE_JSON_NAME, HAS_WRINKLES_TEXTURE_JSON_NAME, textures, BSShaderProperty::TEXTYPE_WRINKLES);
        BSShader_Util_SetJSONTextureName(arRoot, DISPLACEMENT_TEXTURE_JSON_NAME, HAS_DISPLACEMENT_TEXTURE_JSON_NAME, textures, BSShaderProperty::TEXTYPE_DISPLACEMENT);
    }
    else
    {
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, DIFFUSE_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, NORMAL_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, SMOOTHSPEC_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, GRAYSCALE_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ENVIRONMENT_MAP_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, GLOW_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, INNER_LAYER_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, WRINKLES_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, DISPLACEMENT_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
    }

    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ENABLE_EDITOR_ALPHA_REF_JSON_NAME), Json_Value_ctor_bool(&value, material.bEnableEditorAlphaRef));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, RIM_LIGHTING_JSON_NAME), Json_Value_ctor_bool(&value, material.bRimLighting));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, RIM_POWER_JSON_NAME), Json_Value_ctor_double(&value, material.fRimPower));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, BACK_LIGHT_POWER_JSON_NAME), Json_Value_ctor_double(&value, material.fBackLightPower));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, SUBSURFACE_LIGHTING_JSON_NAME), Json_Value_ctor_bool(&value, material.bSubSurfaceLighting));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, SUBSURFACE_LIGHTING_ROLLOFF_JSON_NAME), Json_Value_ctor_double(&value, material.fSubSurfaceRolloff));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, SPECULAR_ENABLED_JSON_NAME), Json_Value_ctor_bool(&value, material.bSpecularEnabled));
    FormatColor(color, material.SpecularColor_r, material.SpecularColor_g, material.SpecularColor_b);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, SPECULAR_COLOR_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, color));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, SPECULAR_MULT_JSON_NAME), Json_Value_ctor_double(&value, material.fSpecularMult));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, SMOOTHNESS_JSON_NAME), Json_Value_ctor_double(&value, material.fSmoothness));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, FRESNEL_POWER_JSON_NAME), Json_Value_ctor_double(&value, material.fFresnelPower_ShaderDataEntry));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, WETNESS_CONTROL_SPEC_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material.fWetnessControl_SpecScale_ShaderDataEntry));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, WETNESS_CONTROL_SPEC_POWER_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material.fWetnessControl_SpecPowerScale_ShaderDataEntry));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, WETNESS_CONTROL_SPEC_MIN_JSON_NAME), Json_Value_ctor_double(&value, material.fWetnessControl_SpecMin_ShaderDataEntry));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, WETNESS_CONTROL_ENV_MAP_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material.fWetnessControl_EnvMapScale_ShaderDataEntry));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, WETNESS_CONTROL_FRESNEL_POWER_JSON_NAME), Json_Value_ctor_double(&value, material.fWetnessControl_FresnelPower_ShaderDataEntry));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, WETNESS_CONTROL_METALNESS_JSON_NAME), Json_Value_ctor_double(&value, material.fWetnessControl_Metalness_ShaderDataEntry));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ROOT_MATERIAL_PATH_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, BSFixedString_QString(&material.rootMaterialPath)));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ANISO_LIGHTING_JSON_NAME), Json_Value_ctor_bool(&value, material.bAnisoLighting));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, EMIT_ENABLED_JSON_NAME), Json_Value_ctor_bool(&value, material.bEmitEnabled));
    FormatColor(color, material.EmittanceColor_r, material.EmittanceColor_g, material.EmittanceColor_b);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, EMIT_COLOR_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, color));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, EMITTANCE_MULT_JSON_NAME), Json_Value_ctor_double(&value, material.fEmittanceMult));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, MODEL_SPACE_NORMALS_JSON_NAME), Json_Value_ctor_bool(&value, material.bModelSpaceNormals));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, EXTERNAL_EMITTANCE_JSON_NAME), Json_Value_ctor_bool(&value, material.bExternalEmittance));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, BACK_LIGHTING_JSON_NAME), Json_Value_ctor_bool(&value, material.bBackLighting));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, RECEIVE_SHADOWS_JSON_NAME), Json_Value_ctor_bool(&value, material.bReceiveShadows));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, HIDE_SECRET_JSON_NAME), Json_Value_ctor_bool(&value, material.bHideSecret));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, CAST_SHADOWS_JSON_NAME), Json_Value_ctor_bool(&value, material.bCastShadows));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, DISSOLVE_FADE_JSON_NAME), Json_Value_ctor_bool(&value, material.bDissolveFade));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ASSUME_SHADOWMASK_JSON_NAME), Json_Value_ctor_bool(&value, material.bAssumeShadowmask));
    // Texture slot 2 holds the glow map.
    BSShaderTextureSet* textures = material.spTextureSet;
    const char* glowPath = textures ? textures->vtable[41](textures, 2) : 0;
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, GLOWMAP_JSON_NAME), Json_Value_ctor_bool(&value, glowPath && *glowPath));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, PARALLAX_OCCLUSION_HEIGHT_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material.fParallaxOcclusionHeightScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, PARALLAX_OCCLUSION_MAX_PASSES_JSON_NAME), Json_Value_ctor_double(&value, material.fParallaxOcclusionMaxPasses));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, PARALLAX_INNER_LAYER_USCALE_JSON_NAME), Json_Value_ctor_double(&value, material.fParallaxInnerLayerUScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, PARALLAX_INNER_LAYER_VSCALE_JSON_NAME), Json_Value_ctor_double(&value, material.fParallaxInnerLayerVScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, PARALLAX_REFRACTION_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material.fParallaxRefractionScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, PARALLAX_LAYER_THICKNESS_JSON_NAME), Json_Value_ctor_double(&value, material.fParallaxLayerThickness));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ENVIRONMENT_MAPPING_WINDOW_JSON_NAME), Json_Value_ctor_bool(&value, material.bEnvironmentMappingWindow));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, ENVIRONMENT_MAPPING_EYE_JSON_NAME), Json_Value_ctor_bool(&value, material.bEnvironmentMappingEye));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, HAIR_JSON_NAME), Json_Value_ctor_bool(&value, material.bHair));
    FormatColor(color, material.HairTintColor_r, material.HairTintColor_g, material.HairTintColor_b);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, HAIR_TINT_COLOR_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, color));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, GRAYSCALE_TO_PALETTE_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material.fLookupScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, TREE_JSON_NAME), Json_Value_ctor_bool(&value, material.bTree));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, FACEGEN_JSON_NAME), Json_Value_ctor_bool(&value, material.bFacegen));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, SKINTINT_JSON_NAME), Json_Value_ctor_bool(&value, material.SkinTint));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRoot, TESSELLATE_JSON_NAME), Json_Value_ctor_bool(&value, material.Tessellate));
}
}   // namespace ns_BSShader_Util_BSLightingShader_CollectValues

// @f4 0x1427c9620  bsshader/BSShaderData.cpp:1726
namespace ns_LoadJSONTexture {
namespace Json {
class Value {
public:
    bool isMember(const char* key) const;
    const Value& operator[](const char* key) const;
    const char* asCString() const;
};
}

class BSShaderProperty {
public:
    enum TextureTypeEnum {
        kTextureType_Diffuse = 0
    };
};

class BSShaderTextureSet {
public:
    virtual void V0() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void GetTextureFilenameFS() = 0;
    virtual void GetTextureFilename() = 0;
    virtual void V42() = 0;
    virtual void V43() = 0;
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum aeType, const char* apFilename) = 0;
};

// src: PC_PDB_2019 0x1427c9620
void LoadJSONTexture(
    const char* apFieldName,
    BSShaderProperty::TextureTypeEnum aeType,
    const Json::Value& arRoot,
    BSShaderTextureSet* aspTextureSet) {
    if (arRoot.isMember(apFieldName)) {
        const char* pPath = arRoot[apFieldName].asCString();
        if (pPath && *pPath != '\0') {
            if (*pPath == '\\' || *pPath == '/') {
                ++pPath;
            }
            char tempPath[260];
            char* pDst = tempPath;
            while (*pPath != '\0') {
                if (*pPath == '\\' && pPath[1] == '\\') {
                    *pDst++ = '\\';
                    pPath += 2;
                } else {
                    *pDst++ = *pPath++;
                }
            }
            *pDst = '\0';
            aspTextureSet->SetTextureFilename(aeType, tempPath);
        } else {
            aspTextureSet->SetTextureFilename(aeType, "");
        }
    }
}
}   // namespace ns_LoadJSONTexture

// @f4 0x1427c9700  bsshader/BSShaderData.cpp:2327
namespace ns_BSShaderData_lambda_5c5aac7f_operator_call {
// Heap string: text pointer and lengths.
struct PathString
{
    char* text;
    uint16_t length;
    uint16_t capacity;

    void BSFixedString_ctor();                             // empty string
    uint32_t BSFixedString_QLength() const;                   // length
    const char* BSFixedString_QString() const;                // text
    void BSFixedString_operator_shl(const char* other);            // assign text
    void BSFixedString_operator_assign(const PathString& other);      // assign string
};

struct PathUtility
{
    PathString BSShaderData_lambda_5c5aac7f_operator_call(const PathString& path);
};

// Returns the path without a leading slash or backslash.
PathString PathUtility::BSShaderData_lambda_5c5aac7f_operator_call(const PathString& arTexName)
{
    PathString result;
    result.BSFixedString_ctor();
    if (arTexName.BSFixedString_QLength() && (arTexName.BSFixedString_QString()[0] == '\\' || arTexName.BSFixedString_QString()[0] == '/'))
        result.BSFixedString_operator_shl(arTexName.BSFixedString_QString() + 1);
    else
        result.BSFixedString_operator_assign(arTexName);
    return result;
}
}   // namespace ns_BSShaderData_lambda_5c5aac7f_operator_call

// @f4 0x1427c9780  bsshader/BSShaderData.cpp:2338
namespace ns_BSShaderData_lambda_5c5aac7f_helper_func_cdecl {
void BSShaderData_lambda_5c5aac7f_operator_call(int, void*, void*);

void* BSShaderData_lambda_5c5aac7f_helper_func_cdecl(void* apArg1, void* arTexName)
{
    BSShaderData_lambda_5c5aac7f_operator_call(0, apArg1, arTexName);
    return apArg1;
}
}   // namespace ns_BSShaderData_lambda_5c5aac7f_helper_func_cdecl

// @f4 0x1427c97c0  bsshader/BSShaderData.cpp:2610
// src: PC_PDB_2019 <lambda_7c49c534e887e60561c30b4c17d33e30>::operator() (bsshaderdata.cpp:2610)
namespace ns_BSShaderData_lambda_7c49c534_operator_call {
void BSShaderData_LoadAndApplyMaterialData(void*, void*);

int BSShaderData_lambda_7c49c534_operator_call(void* apArg1, void* apGeom)
{
    BSShaderData_LoadAndApplyMaterialData(apGeom, apGeom);
    return BSVisit::Continue;
}
}   // namespace ns_BSShaderData_lambda_7c49c534_operator_call

// @f4 0x1427c97e0  bsshader/BSShaderData.cpp:2613
// src: PC_PDB_2019 <lambda_7c49c534e887e60561c30b4c17d33e30>::<helper_func_cdecl> (bsshaderdata.cpp:2610)
namespace ns_BSShaderData_lambda_7c49c534_helper_func_cdecl {
void BSShaderData_LoadAndApplyMaterialData();

int BSShaderData_lambda_7c49c534_helper_func_cdecl()
{
    BSShaderData_LoadAndApplyMaterialData();
    return BSVisit::Continue;
}
}   // namespace ns_BSShaderData_lambda_7c49c534_helper_func_cdecl

// @f4 0x1427c9820  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShaderData_lambda_dd84045e_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSShaderData_lambda_dd84045e_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSShaderData_lambda_dd84045e_operator_call

// @f4 0x1427c98a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShaderData_lambda_46d5e3f6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool BSShaderData_lambda_46d5e3f6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSShaderData_lambda_46d5e3f6_operator_call

// @f4 0x1427c9930  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShaderData_lambda_c5905188_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x1427c9950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderData_lambda_c5905188_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShaderData_lambda_c5905188_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSShaderData_lambda_c5905188_helper_func_cdecl

// @f4 0x1427c99a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderData_lambda_45173be8_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool BSShaderData_lambda_45173be8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BSShaderData_lambda_45173be8_operator_call

// @f4 0x1427c99c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderData_lambda_45173be8_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BSShaderData_lambda_45173be8_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BSShaderData_lambda_45173be8_helper_func_cdecl

// @f4 0x1427c99f0  bssystem/BSBasicStreamer.h:157
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiColor {
struct MaterialReader {
  const uint8_t *begin;
  const uint8_t *end;
  const uint8_t *cursor;
};

struct MaterialColor {
  float red, green, blue;
};

// src: the lighting material reader uses this routine to deserialize its
// specular RGB color.
MaterialReader &ReadMaterialColor(MaterialReader &reader,
                                  MaterialColor &arValue) {
  uint8_t *destination = reinterpret_cast<uint8_t *>(&arValue);
  for (uint32_t i = 0; i < sizeof(arValue); ++i) {
    *destination++ = *reader.cursor;
    ++reader.cursor;
  }
  return reader;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiColor

// @f4 0x1427c9a70  bssystem/BSBasicStreamer.h:157
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiAlphaProperty {
struct BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiAlphaProperty_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

extern "C" void* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiAlphaProperty(BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiAlphaProperty_Struct* self, uint8_t* arValue)
{
    arValue[0] = *self->cursor;
    ++self->cursor;
    arValue[1] = *self->cursor;
    ++self->cursor;
    arValue[2] = *self->cursor;
    ++self->cursor;
    arValue[3] = *self->cursor;
    ++self->cursor;
    return self;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiAlphaProperty

// @f4 0x1427c9ac0  bssystem/BSBasicStreamer.h:157
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_BSGraphics {
// Stand-in for the byte-stream reader object. The read cursor lives at offset 0x10.
struct ByteStreamReader {
    uint64_t reserved00;
    uint64_t reserved08;
    uint8_t* cursor;
};

// Read four consecutive bytes from the stream into dst, advancing the cursor.
// src: reasoned name - byte-wise 4-byte read from a stream cursor
ByteStreamReader* ReadStreamBytes4(ByteStreamReader* self, uint8_t* arValue)
{
    arValue[0] = *self->cursor;
    ++self->cursor;
    arValue[1] = *self->cursor;
    ++self->cursor;
    arValue[2] = *self->cursor;
    ++self->cursor;
    arValue[3] = *self->cursor;
    ++self->cursor;
    return self;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_BSGraphics

// @f4 0x1427c9b10  bssystem/BSBasicStreamer.h:141
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char {
// Reasoned: a byte writer (write position at 0x10); appends one byte and returns itself.
struct BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char_Writer
{
    BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char_Writer& BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char(char c);

    uint8_t unk00[0x10];
    char*   cursor; // 0x10
};

BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char_Writer& BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char_Writer::BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char(char aValue)
{
    *cursor = aValue;
    ++cursor;
    return *this;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char

// @f4 0x1427c9b20  bssystem/BSBasicStreamer.h:141
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiColor {
struct BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3_Struct* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiColor(BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3_Struct* self, const uint8_t* aValue)
{
    const uint8_t* p = aValue + 2;
    uint64_t count = 2;
    do
    {
        self->unk10[0] = p[-2];
        ++self->unk10;
        self->unk10[0] = p[-1];
        ++self->unk10;
        self->unk10[0] = p[0];
        ++self->unk10;
        self->unk10[0] = p[1];
        ++self->unk10;
        self->unk10[0] = p[2];
        ++self->unk10;
        self->unk10[0] = p[3];
        ++self->unk10;
        p += 6;
        --count;
    } while (count != 0);
    return self;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiColor

// @f4 0x1427c9ba0  bssystem/BSBasicStreamer.h:141
namespace ns_BSStreamer_BaseT_operator_cast_enum_NiAlphaProperty_AlphaFunction {
struct ByteWriter
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

ByteWriter* BSStreamer_BaseT_operator_cast_enum_NiAlphaProperty_AlphaFunction(ByteWriter* writer, uint32_t aValue)
{
    uint8_t* bytes = (uint8_t*)&aValue;
    *writer->cursor++ = bytes[0];
    *writer->cursor++ = bytes[1];
    *writer->cursor++ = bytes[2];
    *writer->cursor++ = bytes[3];
    return writer;
}
}   // namespace ns_BSStreamer_BaseT_operator_cast_enum_NiAlphaProperty_AlphaFunction

// @f4 0x1427c9be0  bssystem/BSBasicStreamer.h:141
namespace ns_BSStreamer_BaseT_operator_cast_enum_BSGraphics_TextureAddressMode {
struct ByteWriter
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

ByteWriter* BSStreamer_BaseT_operator_cast_enum_BSGraphics_TextureAddressMode(ByteWriter* writer, uint32_t aValue)
{
    uint8_t* bytes = (uint8_t*)&aValue;
    *writer->cursor++ = bytes[0];
    *writer->cursor++ = bytes[1];
    *writer->cursor++ = bytes[2];
    *writer->cursor++ = bytes[3];
    return writer;
}
}   // namespace ns_BSStreamer_BaseT_operator_cast_enum_BSGraphics_TextureAddressMode

// @f4 0x1427c9c20  bsmain/bsnodevisitation.h:165
// src: PC_PDB_2019 BSVisit::TraverseScenegraphGeometries<<lambda_7c49c534e887e60561c30b4c17d33e30> > (bsshaderdata.cpp)
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_7c49c534 {
// src: Applies the named material at geometry leaves and visits each child of a node.
struct Node;
struct Leaf;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

int BSShaderData_LoadAndApplyMaterialData(Leaf* leaf);

int TraverseScenegraphGeometries(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->IsGeometry()) {
            BSShaderData_LoadAndApplyMaterialData(leaf);
        } else if (Node* node = apAVObject->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_7c49c534

// @f4 0x1427c9ce0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSEffectShaderPropertyColorController {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_BSEffectShaderPropertyColorController(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSEffectShaderPropertyColorController

// @f4 0x1427c9d00  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSEffectShaderPropertyFloatController {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSEffectShaderPropertyFloatController: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSEffectShaderPropertyFloatController(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSEffectShaderPropertyFloatController

// @f4 0x1427c9d20  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSLightingShaderPropertyColorController {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSLightingShaderPropertyColorController: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSLightingShaderPropertyColorController(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSLightingShaderPropertyColorController

// @f4 0x1427c9d40  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSLightingShaderPropertyFloatController {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSLightingShaderPropertyFloatController: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSLightingShaderPropertyFloatController(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSLightingShaderPropertyFloatController

// @f4 0x1427c9d60  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSLightingShaderPropertyUShortController {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSLightingShaderPropertyUShortController: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSLightingShaderPropertyUShortController(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSLightingShaderPropertyUShortController

// @f4 0x1427c9d80
// Base constructor of the object.
void BSLightingShaderMaterialBase_ctor(ConstructedObject* object);

extern const char BSLightingShaderMaterial_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSLightingShaderMaterial_ctor(ConstructedObject* object)
{
    BSLightingShaderMaterialBase_ctor(object);
    object->vtable = &BSLightingShaderMaterial_vftable;
    return object;
}

// @f4 0x1427c9dd0  bssystem/BSBasicStreamer.h:195
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_BSFixedString {
struct StringPoolEntry;
struct MaterialPath {
  StringPoolEntry *entry;
};
MaterialPath *BSFixedString_ctor_char(MaterialPath *, const char *);
void BSFixedString_dtor(MaterialPath *);
MaterialPath *BSFixedString_operator_assign_2(MaterialPath *destination, MaterialPath *source);
struct MaterialReader {
  const uint8_t *begin;
  const uint8_t *end;
  const uint8_t *cursor;
};

// src: used to read the root material path from a length-prefixed material
// stream.
MaterialReader &ReadMaterialPath(MaterialReader &reader, MaterialPath &arValue) {
  uint32_t length;
  uint8_t *bytes = reinterpret_cast<uint8_t *>(&length);
  for (size_t i = 0; i < sizeof(length); ++i) {
    *bytes++ = *reader.cursor;
    ++reader.cursor;
  }
  if (length) {
    {
      MaterialPath temporary;
      MaterialPath *decoded = BSFixedString_ctor_char(
          &temporary, reinterpret_cast<const char *>(reader.cursor));
      BSFixedString_operator_assign_2(&arValue, decoded);
      BSFixedString_dtor(&temporary);
    }
    reader.cursor += length;
  }
  return reader;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_BSFixedString

// @f4 0x1427c9e60  bssystem/BSBasicStreamer.h:176
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString {
// src: PC_PDB_2019 0x1427c9e60
// Writes a fixed string to the stream as a 32-bit length (including the terminator)
// followed by the characters and their terminating zero.

namespace BSStreamer
{
    class ScrapAllocator
    {
    };

    template <class Allocator>
    class BaseT
    {
    public:
        BaseT& operator<<(const BSFixedString& arString);

        void WriteBytes(const void* apSource, unsigned int auiCount)
        {
            const char* source = static_cast<const char*>(apSource);
            for (unsigned int i = 0; i < auiCount; ++i)
            {
                *pCursor = source[i];
                ++pCursor;
            }
        }

        char* pStart;
        char* pEnd;
        char* pCursor;
    };

    template <>
    BaseT<ScrapAllocator>& BaseT<ScrapAllocator>::operator<<(const BSFixedString& arString)
    {
        unsigned int uilen = arString.QLength() + 1;
        const char* text = arString.QString();
        WriteBytes(&uilen, sizeof(uilen));
        WriteBytes(text, uilen);
        return *this;
    }
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString

// @f4 0x1427c9f70
namespace ns_BSLightingShaderMaterial_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialBase_dtor(void*, int);

void* BSLightingShaderMaterial_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSLightingShaderMaterial_scalar_deleting_dtor

// @f4 0x1427c9ff0  bsshader/shaders/BSLightingShaderMaterial.h:67
namespace ns_BSLightingShaderMaterialBase_IsLightingShaderMaterialEnvmap {
class BSLightingShaderMaterial;

int BSLightingShaderMaterialBase_IsLightingShaderMaterialEnvmap(const BSLightingShaderMaterial*)
{
    return 0;
}
}   // namespace ns_BSLightingShaderMaterialBase_IsLightingShaderMaterialEnvmap

// @f4 0x1427ca000  bsshader/shaders/BSLightingShaderProperty.h:554
namespace ns_BSLightingShaderProperty_SetBackLightPower {
// BSLightingShaderProperty_SetBackLightPower: sets the float at +0xB4 of the object held at +0x58.
// src: reasoned (name unknown)
struct BSShaderMaterial {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint32_t unkB0;  // B0
    float    value;  // B4
};

struct BSLightingShaderProperty {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t unk28;  // 28
    uint64_t ulFlags;  // 30
    uint64_t kRenderPassList;  // 38
    uint64_t kDebugRenderPassList;  // 40
    uint64_t pFadeNode;  // 48
    uint64_t pEffectData;  // 50
    BSShaderMaterial* inner;  // 58

    void BSLightingShaderProperty_SetBackLightPower(float a_value);
};

void BSLightingShaderProperty::BSLightingShaderProperty_SetBackLightPower(float afPower)
{
    inner->value = afPower;
}
}   // namespace ns_BSLightingShaderProperty_SetBackLightPower

// @f4 0x1427ca010  bsshader/shaders/BSEffectShaderProperty.h:201
namespace ns_BSEffectShaderProperty_SetBaseColor_NiColorA {
uint32_t BSEffectShaderProperty_SetBaseColor_NiColorA(BSEffectShaderProperty* self, uint64_t aBaseColor)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(aBaseColor);
    const uint64_t value2 = reinterpret_cast<uint64_t>(self->pMaterial);
    *reinterpret_cast<uint32_t*>(value2 + 0x48) = value1;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(aBaseColor + 0x4);
    *reinterpret_cast<uint32_t*>(value2 + 0x4c) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(aBaseColor + 0x8);
    *reinterpret_cast<uint32_t*>(value2 + 0x50) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(aBaseColor + 0xc);
    *reinterpret_cast<uint32_t*>(value2 + 0x54) = value8;
    return value8;
}
}   // namespace ns_BSEffectShaderProperty_SetBaseColor_NiColorA

// @f4 0x1427ca030  bsshader/shaders/BSEffectShaderProperty.h:221
namespace ns_BSEffectShaderProperty_SetBaseColorScale {
// BSEffectShaderProperty_SetBaseColorScale: sets the float at +0x84 of the object held at +0x58.
// src: reasoned (name unknown)
struct BSShaderMaterial {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint32_t unk80;  // 80
    float    value;  // 84
};

struct BSEffectShaderProperty {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t unk28;  // 28
    uint64_t ulFlags;  // 30
    uint64_t kRenderPassList;  // 38
    uint64_t kDebugRenderPassList;  // 40
    uint64_t pFadeNode;  // 48
    uint64_t pEffectData;  // 50
    BSShaderMaterial* inner;  // 58

    void BSEffectShaderProperty_SetBaseColorScale(float a_value);
};

void BSEffectShaderProperty::BSEffectShaderProperty_SetBaseColorScale(float afScale)
{
    inner->value = afScale;
}
}   // namespace ns_BSEffectShaderProperty_SetBaseColorScale

// @f4 0x1427ca040  bsshader/shaders/BSEffectShaderProperty.h:120
namespace ns_BSEffectShaderProperty_SetBaseTextureFilename {
struct BSShaderMaterial {
    char m_arr[0x89];
};
struct BSEffectShaderProperty {
    char m_pad_0[0x58];
    BSShaderMaterial* pMaterial;
    void SetBaseTextureFilename();
};

extern "C" void BSFixedString_operator_assign(void*);
void BSEffectShaderProperty::SetBaseTextureFilename() { BSFixedString_operator_assign(&pMaterial->m_arr[0x88]); }
}   // namespace ns_BSEffectShaderProperty_SetBaseTextureFilename

// @f4 0x1427ca050  bsshader/shaders/BSLightingShaderProperty.h:357
namespace ns_BSLightingShaderProperty_SetClampNI {
// src: REASONED writes the provided value through the stored pointer.
void SetNestedDwordAt58Offset70(uint32_t* const* fields, uint32_t aeClampMode) {
    fields[11][28] = aeClampMode;
}
}   // namespace ns_BSLightingShaderProperty_SetClampNI

// @f4 0x1427ca060  gamebryo/corelibs/nimain/NiAlphaProperty.inl:115
namespace ns_NiAlphaProperty_SetEnableEditorAlphaRef {
// NiAlphaProperty_SetEnableEditorAlphaRef: sets or clears flag 0x8000 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct NiAlphaProperty {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint16_t m_uFlags;  // 28

    void NiAlphaProperty_SetEnableEditorAlphaRef(bool a_set);
};

void NiAlphaProperty::NiAlphaProperty_SetEnableEditorAlphaRef(bool abEditorAlphaRef)
{
    if (abEditorAlphaRef) {
        m_uFlags |= 0x8000;
    } else {
        m_uFlags &= ~0x8000;
    }
}
}   // namespace ns_NiAlphaProperty_SetEnableEditorAlphaRef

// @f4 0x1427ca080  bsshader/shaders/BSEffectShaderProperty.h:191
namespace ns_BSEffectShaderProperty_SetEnvMapScale {
// BSEffectShaderProperty_SetEnvMapScale: sets the float at +0xB0 of the object held at +0x58.
// src: reasoned (name unknown)
struct BSShaderMaterial {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    float    value;  // B0
};

struct BSEffectShaderProperty {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t unk28;  // 28
    uint64_t ulFlags;  // 30
    uint64_t kRenderPassList;  // 38
    uint64_t kDebugRenderPassList;  // 40
    uint64_t pFadeNode;  // 48
    uint64_t pEffectData;  // 50
    BSShaderMaterial* inner;  // 58

    void BSEffectShaderProperty_SetEnvMapScale(float a_value);
};

void BSEffectShaderProperty::BSEffectShaderProperty_SetEnvMapScale(float afScale)
{
    inner->value = afScale;
}
}   // namespace ns_BSEffectShaderProperty_SetEnvMapScale

// @f4 0x1427ca090  bsshader/shaders/BSEffectShaderProperty.h:100
namespace ns_BSEffectShaderProperty_SetEnvmapMaskTextureFilename {
struct BSShaderMaterial {
    char m_arr[0xa1];
};
struct BSEffectShaderProperty {
    char m_pad_0[0x58];
    BSShaderMaterial* pMaterial;
    void SetEnvmapMaskTextureFilename();
};

extern "C" void BSFixedString_operator_assign(void*);
void BSEffectShaderProperty::SetEnvmapMaskTextureFilename() { BSFixedString_operator_assign(&pMaterial->m_arr[0xa0]); }
}   // namespace ns_BSEffectShaderProperty_SetEnvmapMaskTextureFilename

// @f4 0x1427ca0a0  bsshader/shaders/BSEffectShaderProperty.h:256
namespace ns_BSEffectShaderProperty_SetEnvmapMinLOD {
// src: REASONED writes the provided value through the stored pointer.
void SetNestedByteAt58OffsetB6(uint8_t* const* fields, uint8_t auiEnvmapMinLOD) {
    fields[11][182] = auiEnvmapMinLOD;
}
}   // namespace ns_BSEffectShaderProperty_SetEnvmapMinLOD

// @f4 0x1427ca0b0  bsshader/shaders/BSEffectShaderProperty.h:95
namespace ns_BSEffectShaderProperty_SetEnvmapTextureFilename {
struct BSShaderMaterial {
    char m_arr[0x99];
};
struct BSEffectShaderProperty {
    char m_pad_0[0x58];
    BSShaderMaterial* pMaterial;
    void SetEnvmapTextureFilename();
};

extern "C" void BSFixedString_operator_assign(void*);
void BSEffectShaderProperty::SetEnvmapTextureFilename() { BSFixedString_operator_assign(&pMaterial->m_arr[0x98]); }
}   // namespace ns_BSEffectShaderProperty_SetEnvmapTextureFilename

// @f4 0x1427ca0c0  bsshader/shaders/BSEffectShaderProperty.h:159
uint32_t BSEffectShaderProperty_SetFalloffData(uint64_t self, uint64_t aFalloffData)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(aFalloffData);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    *reinterpret_cast<uint32_t*>(value2 + 0x38) = value1;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(aFalloffData + 0x4);
    *reinterpret_cast<uint32_t*>(value2 + 0x3c) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(aFalloffData + 0x8);
    *reinterpret_cast<uint32_t*>(value2 + 0x40) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(aFalloffData + 0xc);
    *reinterpret_cast<uint32_t*>(value2 + 0x44) = value8;
    return value8;
}

// @f4 0x1427ca0e0  bsshader/shaders/BSLightingShaderProperty.h:437
namespace ns_BSLightingShaderProperty_SetFresnelPower {
// BSLightingShaderProperty_SetFresnelPower: sets the float at +0x90 of the object held at +0x58.
// src: reasoned (name unknown)
struct BSShaderMaterial {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    float    value;  // 90
};

struct BSLightingShaderProperty {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t unk28;  // 28
    uint64_t ulFlags;  // 30
    uint64_t kRenderPassList;  // 38
    uint64_t kDebugRenderPassList;  // 40
    uint64_t pFadeNode;  // 48
    uint64_t pEffectData;  // 50
    BSShaderMaterial* inner;  // 58

    void BSLightingShaderProperty_SetFresnelPower(float a_value);
};

void BSLightingShaderProperty::BSLightingShaderProperty_SetFresnelPower(float afFresnelPower)
{
    inner->value = afFresnelPower;
}
}   // namespace ns_BSLightingShaderProperty_SetFresnelPower

// @f4 0x1427ca0f0  bsshader/shaders/BSEffectShaderProperty.h:137
namespace ns_BSEffectShaderProperty_SetGrayscaleTextureFilename {
struct BSShaderMaterial {
    char m_arr[0x91];
};
struct BSEffectShaderProperty {
    char m_pad_0[0x58];
    BSShaderMaterial* pMaterial;
    void SetGrayscaleTextureFilename();
};

extern "C" void BSFixedString_operator_assign(void*);
void BSEffectShaderProperty::SetGrayscaleTextureFilename() { BSFixedString_operator_assign(&pMaterial->m_arr[0x90]); }
}   // namespace ns_BSEffectShaderProperty_SetGrayscaleTextureFilename

// @f4 0x1427ca100  bsshader/shaders/BSEffectShaderProperty.h:251
namespace ns_BSEffectShaderProperty_SetLightingInfluence {
struct BSEffectShaderProperty;
struct Type1_58;

struct BSEffectShaderProperty
{
	char pad00[0x58];
	Type1_58* pMaterial;
    void SetLightingInfluence(float afArg1);
};

struct Type1_58
{
	char pad00[0xb5];
	unsigned char ub5;
};

void BSEffectShaderProperty::SetLightingInfluence(float afLightingInf)
{
	Type1_58* p582 = pMaterial;
	pMaterial->ub5 = (unsigned char)((__int64)(afLightingInf * 255.0f));
}
}   // namespace ns_BSEffectShaderProperty_SetLightingInfluence

// @f4 0x1427ca120  gamebryo/corelibs/nimain/NiAVObject.h:260

// Sets or clears bit 48 of the flags at +0x108.
void NiAVObject::SetNoOcclusion(bool set)
{
    if (set) {
        m_uFlags |= 0x1000000000000ull;
    } else {
        m_uFlags &= ~0x1000000000000ull;
    }
}

// @f4 0x1427ca150  bsshader/shaders/BSEffectShaderProperty.h:105
namespace ns_BSEffectShaderProperty_SetNormalTextureFilename {
void BSFixedString_operator_assign(void *adjusted);

void BSEffectShaderProperty_SetNormalTextureFilename(void *object) {
  char *nested = static_cast<char *>(
      *reinterpret_cast<void **>(static_cast<char *>(object) + 0x58));
  BSFixedString_operator_assign(nested + 0xa8);
}
}   // namespace ns_BSEffectShaderProperty_SetNormalTextureFilename

// @f4 0x1427ca1a0  bsshader/shaders/BSLightingShaderProperty.h:548
namespace ns_BSLightingShaderProperty_SetRimLightPower {
// BSLightingShaderProperty_SetRimLightPower: sets the float at +0xB0 of the object held at +0x58.
// src: reasoned (name unknown)
struct BSShaderMaterial {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    float    value;  // B0
};

struct BSLightingShaderProperty {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t unk28;  // 28
    uint64_t ulFlags;  // 30
    uint64_t kRenderPassList;  // 38
    uint64_t kDebugRenderPassList;  // 40
    uint64_t pFadeNode;  // 48
    uint64_t pEffectData;  // 50
    BSShaderMaterial* inner;  // 58

    void BSLightingShaderProperty_SetRimLightPower(float a_value);
};

void BSLightingShaderProperty::BSLightingShaderProperty_SetRimLightPower(float afPower)
{
    inner->value = afPower;
}
}   // namespace ns_BSLightingShaderProperty_SetRimLightPower

// @f4 0x1427ca1b0  bsshader/shaders/BSLightingShaderProperty.h:529
namespace ns_BSLightingShaderProperty_SetRootName {
struct BSLightingShaderProperty;

struct BSLightingShaderProperty
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
    void SetRootName();
};

void BSFixedString_operator_assign(void*);

void BSLightingShaderProperty::SetRootName()
{
    BSFixedString_operator_assign(&mc0);
}
}   // namespace ns_BSLightingShaderProperty_SetRootName

// @f4 0x1427ca1c0  bsshader/shaders/BSLightingShaderProperty.h:430
namespace ns_BSLightingShaderProperty_SetSmoothness {
// BSLightingShaderProperty_SetSmoothness: sets the float at +0x88 of the object held at +0x58.
// src: reasoned (name unknown)
struct BSShaderMaterial {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    float    value;  // 88
};

struct BSLightingShaderProperty {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t unk28;  // 28
    uint64_t ulFlags;  // 30
    uint64_t kRenderPassList;  // 38
    uint64_t kDebugRenderPassList;  // 40
    uint64_t pFadeNode;  // 48
    uint64_t pEffectData;  // 50
    BSShaderMaterial* inner;  // 58

    void BSLightingShaderProperty_SetSmoothness(float a_value);
};

void BSLightingShaderProperty::BSLightingShaderProperty_SetSmoothness(float afSmoothness)
{
    inner->value = afSmoothness;
}
}   // namespace ns_BSLightingShaderProperty_SetSmoothness

// @f4 0x1427ca1d0  bsshader/shaders/BSEffectShaderProperty.h:245
namespace ns_BSEffectShaderProperty_SetSoftFalloffDepth {
// BSEffectShaderProperty_SetSoftFalloffDepth: sets the float at +0x80 of the object held at +0x58.
// src: reasoned (name unknown)
struct BSShaderMaterial {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    float    value;  // 80
};

struct BSEffectShaderProperty {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t unk28;  // 28
    uint64_t ulFlags;  // 30
    uint64_t kRenderPassList;  // 38
    uint64_t kDebugRenderPassList;  // 40
    uint64_t pFadeNode;  // 48
    uint64_t pEffectData;  // 50
    BSShaderMaterial* inner;  // 58

    void BSEffectShaderProperty_SetSoftFalloffDepth(float a_value);
};

void BSEffectShaderProperty::BSEffectShaderProperty_SetSoftFalloffDepth(float afDepth)
{
    inner->value = afDepth;
}
}   // namespace ns_BSEffectShaderProperty_SetSoftFalloffDepth

// @f4 0x1427ca1e0  bsshader/shaders/BSLightingShaderProperty.h:508
namespace ns_BSLightingShaderProperty_SetSpecularColor {
struct NiColor
{
    uint32_t r;
    uint32_t g;
    uint32_t b;
};


struct TargetStruct
{
    uint8_t unk00[0x38];
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" void BSLightingShaderProperty_SetSpecularColor(BSLightingShaderProperty* dest, const NiColor& akColor)
{
    TargetStruct* target = *(TargetStruct* *)&(dest)->pMaterial;

    target->unk38 = akColor.r;
    target->unk3c = akColor.g;
    target->unk40 = akColor.b;
}
}   // namespace ns_BSLightingShaderProperty_SetSpecularColor

// @f4 0x1427ca200  bsshader/shaders/BSLightingShaderProperty.h:514
namespace ns_BSLightingShaderProperty_SetSpecularColorScale {
struct Settings {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint32_t unk88;
    float value;
};

struct BSLightingShaderProperty {
    void BSLightingShaderProperty_SetSpecularColorScale(float value);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList;
    uint64_t kDebugRenderPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    Settings* settings;
};

// Stores the value in the owner's settings at 0x8C.
void BSLightingShaderProperty::BSLightingShaderProperty_SetSpecularColorScale(float afScale)
{
    settings->value = afScale;
}
}   // namespace ns_BSLightingShaderProperty_SetSpecularColorScale

// @f4 0x1427ca210  bsshader/shaders/BSLightingShaderProperty.h:542
namespace ns_BSLightingShaderProperty_SetSubSurfaceLightRolloff {
// BSLightingShaderProperty_SetSubSurfaceLightRolloff: sets the float at +0xAC of the object held at +0x58.
// src: reasoned (name unknown)
struct BSShaderMaterial {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint32_t unkA8;  // A8
    float    value;  // AC
};

struct BSLightingShaderProperty {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t unk28;  // 28
    uint64_t ulFlags;  // 30
    uint64_t kRenderPassList;  // 38
    uint64_t kDebugRenderPassList;  // 40
    uint64_t pFadeNode;  // 48
    uint64_t pEffectData;  // 50
    BSShaderMaterial* inner;  // 58

    void BSLightingShaderProperty_SetSubSurfaceLightRolloff(float a_value);
};

void BSLightingShaderProperty::BSLightingShaderProperty_SetSubSurfaceLightRolloff(float afRolloff)
{
    inner->value = afRolloff;
}
}   // namespace ns_BSLightingShaderProperty_SetSubSurfaceLightRolloff

// @f4 0x1427ca220  bsshader/shaders/BSGrassShaderProperty.h:70
struct BSGrassShaderProperty;

struct BSGrassShaderProperty
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
    void SetTextureFile();
};

void BSFixedString_operator_assign(void*);

void BSGrassShaderProperty::SetTextureFile()
{
    BSFixedString_operator_assign(&me8);
}

// @f4 0x1427ca230  bsshader/shaders/BSLightingShaderProperty.h:330
namespace ns_BSLightingShaderProperty_SetTextureSet {
class BSTextureSet {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Data {
    char pad00[0x78];
    BSTextureSet* object;  // 78
};
struct BSLightingShaderProperty {
    char pad00[0x58];
    Data* pMaterial;  // 58
    void SetTextureSet(BSTextureSet* object);
};

// Sets the reference-counted object at +0x78 of the data.
void BSLightingShaderProperty::SetTextureSet(BSTextureSet* apTextureSet)
{
    Data* data = pMaterial;
    BSTextureSet* old = data->object;
    if (old != apTextureSet) {
        if (apTextureSet) {
            _InterlockedIncrement(&apTextureSet->refCount);
        }
        data->object = apTextureSet;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_BSLightingShaderProperty_SetTextureSet

// @f4 0x1427ca260  gamebryo/corelibs/nimain/NiAlphaProperty.h:102
namespace ns_NiAlphaProperty_SetUnique {
// An object with 16-bit flags at +0x28.
class NiTimeController;
class NiExtraDataContainer;
struct NiAlphaProperty
{
	void* unk00;             // 00
	void* unk08;             // 08
	void* m_kName;             // 10
	NiTimeController* m_spControllers;             // 18
	NiExtraDataContainer* pExtra;             // 20
	unsigned short m_uFlags;  // 28

	void NiAlphaProperty_SetUnique();
};

// Sets flag 0x4000.
void NiAlphaProperty::NiAlphaProperty_SetUnique()
{
	m_uFlags |= 0x4000;
}
}   // namespace ns_NiAlphaProperty_SetUnique

// @f4 0x1427ca2d0  bsshader/shaders/BSLightingShaderProperty.h:496
namespace ns_BSLightingShaderProperty_SetWetnessControl_ScreenSpaceReflection {
struct Target
{
    char pad[0xd5];
    uint8_t flag;            // 0xd5
};

struct BSLightingShaderProperty
{
    char pad[0x58];
    Target* target;   // 0x58

    void BSLightingShaderProperty_SetWetnessControl_ScreenSpaceReflection(bool value);
};

void BSLightingShaderProperty::BSLightingShaderProperty_SetWetnessControl_ScreenSpaceReflection(bool abWetnessControl_ScreenSpaceReflection)
{
    if (abWetnessControl_ScreenSpaceReflection == 1)
        target->flag = abWetnessControl_ScreenSpaceReflection;
}
}   // namespace ns_BSLightingShaderProperty_SetWetnessControl_ScreenSpaceReflection

// @f4 0x142b49bf0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSShaderData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSShaderData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSShaderData);
}

// @f4 0x142b49c00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData

// @f4 0x142b49c10  bsshader/BSShaderData.cpp:997
namespace ns_init_ALPHA_MODE_BLEND_NAMES {
extern void* BLEND_MODE_NONE;
extern void* BLEND_MODE_STANDARD;
extern void* BLEND_MODE_ADDITIVE;
extern void* BLEND_MODE_MULTIPLICATIVE;
extern void* ALPHA_MODE_BLEND_NAMES;
extern void* ALPHA_MODE_BLEND_NAMES_1;
extern void* ALPHA_MODE_BLEND_NAMES_2;
extern void* ALPHA_MODE_BLEND_NAMES_3;

void* init_ALPHA_MODE_BLEND_NAMES()
{
    ALPHA_MODE_BLEND_NAMES = BLEND_MODE_NONE;
    ALPHA_MODE_BLEND_NAMES_1 = BLEND_MODE_STANDARD;
    ALPHA_MODE_BLEND_NAMES_2 = BLEND_MODE_ADDITIVE;
    ALPHA_MODE_BLEND_NAMES_3 = BLEND_MODE_MULTIPLICATIVE;
    return BLEND_MODE_MULTIPLICATIVE;
}
}   // namespace ns_init_ALPHA_MODE_BLEND_NAMES

// @f4 0x142c07fe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSShaderData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSShaderData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSShaderData

// @f4 0x142c07ff0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData
