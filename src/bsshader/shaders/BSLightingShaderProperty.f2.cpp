// Functions of bsshader/shaders/BSLightingShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "shared/ArrayEqualFunctor.h"

// @f4 0x1427ccb70  bsshader/shaders/BSLightingShaderProperty.cpp:795
namespace ns_BSLightingShaderProperty_MakeValidForRendering {
struct Texture;
struct TextureMethods {
  void *destructor;
  void (*deleteThis)(Texture *);
};
struct Texture {
  TextureMethods *methods;
  long references;
};

struct TextureRef {
  Texture *value;

  void operator=(const TextureRef &other) {
    Texture *previous = value;
    Texture *replacement = other.value;
    if (previous != replacement) {
      if (replacement)
        _InterlockedIncrement(&replacement->references);
      value = replacement;
      if (previous) {
        long remaining = _InterlockedDecrement(&previous->references);
        if (remaining == 0)
          previous->methods->deleteThis(previous);
      }
    }
  }
};

extern TextureRef BSGraphics_gState_pDefaultTextureBlack_m_pObject, BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
struct Color {
  float r, g, b;
  Color operator*(float scale) const {
    Color result = *this;
    result.r *= scale;
    result.g *= scale;
    result.b *= scale;
    return result;
  }
  bool operator==(const Color &rhs) const {
    return r == rhs.r && g == rhs.g && b == rhs.b;
  }
};
extern Color NiColor_BLACK;
struct LightingMaterial {
  char parameters[0x38];
  Color specular;
  float gloss;
  TextureRef normal;
  char textureData[0x20];
  unsigned normalMode;
  char materialData[0x14];
  float emissiveScale, intensity;
  char lightingData[0x30];
  TextureRef environment;
};
struct SceneObject;
struct SceneMethods {
  void *baseMethods[6];
  void *(*asFadeNode)(SceneObject *);
  void *objectMethods[38];
  void (*setCulled)(SceneObject *, bool);
};
struct SceneObject {
  SceneMethods *methods;
  char objectData[0x20];
  SceneObject *parent;
  char transform[0xd8];
  uint64_t flags;
  bool isFadeBoundary() const { return ((flags >> 14) & 1) != 0; }
};

struct BSGeometry : SceneObject {
  char geometryData[0x30];
  void *spSkinInstance;
  void *pRendererData;
  uint64_t uiVertexDesc;
  unsigned attributeOffset(unsigned index) const {
    return static_cast<unsigned>((uiVertexDesc >> (4 * index + 2)) & 0x3c);
  }
};

struct BSLightingShaderProperty {
  char propertyData[0x30];
  uint64_t flags;
  char renderData[0x20];
  LightingMaterial *material;
    void MakeValidForRendering(BSGeometry *geometry);
};
extern void BSShaderProperty_SetFlag(BSLightingShaderProperty *, unsigned, bool);

extern uint64_t BSGeometry_GetVertexDesc(BSGeometry *);
struct TextureManager;
extern TextureManager BSGraphics_gRenderer;
extern bool BSGraphics_Renderer_IsTextureCubeMap(TextureManager *, Texture *);

void BSLightingShaderProperty::MakeValidForRendering(BSGeometry *apGeometry) {
  BSShaderProperty_SetFlag(this, 37, apGeometry->attributeOffset(5) != 0);
  for (SceneObject *node = apGeometry; node->parent; node = node->parent) {
    if (node->isFadeBoundary() && node->methods->asFadeNode(node))
      break;
  }
  if (!(BSGeometry_GetVertexDesc(apGeometry) & 0x80200000000000ull))
    apGeometry->methods->setCulled(apGeometry, true);
  if (!(BSGeometry_GetVertexDesc(apGeometry) & 0x401000000000000ull) &&
      !((flags & (1ull << 12)) > 0))
    apGeometry->methods->setCulled(apGeometry, true);
  LightingMaterial *material = this->material;
  if ((flags & (1ull << 20)) > 0) {
    material->normal = BSGraphics_gState_pDefaultTextureBlack_m_pObject;
    material->normalMode = 3;
  }
  if ((flags & 1) > 0 && this->material->emissiveScale < 0.f)
    material->emissiveScale = 1.f;
  if ((flags & (1ull << 61)) > 0 &&
      !((flags & (1ull << 37)) > 0))
    BSShaderProperty_SetFlag(this, 61, false);
  if ((flags & (1ull << 17)) > 0 && !apGeometry->spSkinInstance)
    BSShaderProperty_SetFlag(this, 17, false);
  if ((flags & 1) > 0 &&
      this->material->specular * this->material->intensity ==
          NiColor_BLACK)
    BSShaderProperty_SetFlag(this, 0, false);
  if ((flags & (1ull << 38)) > 0 && (flags & 128) > 0)
    BSShaderProperty_SetFlag(this, 38, false);
  if ((flags & 128) > 0) {
    LightingMaterial *active = this->material;
    if (!BSGraphics_Renderer_IsTextureCubeMap(&BSGraphics_gRenderer, active->environment.value))
      active->environment = BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
  }
  BSShaderProperty_SetFlag(this, 40, false);
}
}   // namespace ns_BSLightingShaderProperty_MakeValidForRendering

// @f4 0x1427cce90  bsshader/shaders/BSLightingShaderProperty.cpp:1097
namespace ns_BSLightingShaderProperty_CanMerge {
class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

extern NiRTTI BSLightingShaderProperty_ms_RTTI;   // BSLightingShaderProperty::ms_RTTI

class NiColor
{
public:
    float r;
    float g;
    float b;
    bool operator==(const NiColor& c) const { return r == c.r && g == c.g && b == c.b; }
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;   // 10
};

class BSShaderProperty : public NiObject
{
public:
    virtual bool CanMerge(const BSShaderProperty* apProp) const;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    float fAlpha;                  // 28
    int iLastRenderPassState;      // 2c
    uint64_t ulFlags;              // 30
    uint64_t kRenderPassList;      // 38
    uint64_t kDebugRenderPassList; // 40
    uint64_t pFadeNode;            // 48
    uint64_t pEffectData;          // 50
    uint64_t pMaterial;            // 58
    unsigned int uiLastAccumTime;  // 60
    float fLODFade;                // 64
    uint64_t ClearRenderPassesLock;// 68
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    virtual bool CanMerge(const BSShaderProperty* apProp) const;
    float kProjectedUVParams[4];     // 70
    float kProjectedUVColor[4];      // 80
    uint64_t kDepthMapRenderPassListA; // 90
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t pDepthRenderPass;       // a8
    uint64_t kForwardPassList;       // b0
    NiColor* pEmitColor;             // b8
    uint64_t rootName;               // c0
    float fEmitColorScale;           // c8
};

inline bool NiIsExactKindOf(const NiRTTI* pRTTI, const NiObject* pObject)
{
    bool bResult;
    if (!pObject)
        bResult = false;
    else
        bResult = pObject->GetRTTI() == pRTTI;
    return bResult;
}

// src: PC_PDB_2019 0x1427cce90
bool BSLightingShaderProperty::CanMerge(const BSShaderProperty* apProp) const
{
    if (!BSShaderProperty::CanMerge(apProp))
        return false;
    const BSLightingShaderProperty* pOther = NiIsExactKindOf(&BSLightingShaderProperty_ms_RTTI, apProp) ? (const BSLightingShaderProperty*)apProp : 0;
    return pOther ? (((!pEmitColor && !pOther->pEmitColor) || (pEmitColor && pOther->pEmitColor && *pEmitColor == *pOther->pEmitColor)) && fEmitColorScale == pOther->fEmitColorScale) : false;
}
}   // namespace ns_BSLightingShaderProperty_CanMerge

// @f4 0x1427ccf60  bsshader/shaders/BSLightingShaderProperty.cpp:2575
namespace ns_BSLightingShaderProperty_SetLandscapeTextureSet {
struct NiTexture {
    virtual ~NiTexture();
    virtual void DeleteThis();
    volatile long refCount;

    unsigned DecRefCount() {
        unsigned refs = static_cast<unsigned>(_InterlockedDecrement(&refCount));
        if (!refs)
            DeleteThis();
        return refs;
    }
};
struct TextureRef {
    NiTexture* texture;
    void clear() {
        NiTexture* old = texture;
        if (old) {
            texture = 0;
            old->DecRefCount();
        }
    }
};
extern TextureRef BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
struct BSLightingShaderMaterialLandscape {
    unsigned char materialData[0x48];
    TextureRef baseTextures[5];
    unsigned char baseSettings[0x94-0x70];
    float wetness[6];
    unsigned char lightingAndFlags[0xc4-0xac];
    float layerWetness[6][3];
    unsigned layerCount;
    enum { diffuseStart = 0, normalStart = 3, maskStart = 6 };
    TextureRef layerTextures[9];
};
struct LandscapeProperty {
    unsigned char propertyState[0x58];
    BSLightingShaderMaterialLandscape* material;
};
struct LandscapeTextureSet;
struct LandscapeTextureMethods {
    void* precedingMethods[43];
    void (*load)(LandscapeTextureSet*, unsigned, TextureRef&, bool);
};
struct LandscapeTextureSet {
    LandscapeTextureMethods* methods;
};
struct LandscapeSettings {
    unsigned char textureSettings[0x3c];
    float wetness[6];
};
// src: reasoned from the landscape texture slots, wetness settings and layer count.
void ApplyLandscapeTextureLayer(LandscapeProperty& property, unsigned aiIndex, LandscapeTextureSet* apTexSet, const LandscapeSettings& shaderData) {
    if (aiIndex > 3)
        return;
    BSLightingShaderMaterialLandscape& material = *property.material;
    TextureRef *diffuse, *normal, *mask;
    float *specularScale, *specularPower, *specularVariance, *environmentScale, *fresnelPower, *metalness;
    if (aiIndex == 0) {
        diffuse = &material.baseTextures[0];
        normal = &material.baseTextures[1];
        mask = &material.baseTextures[3];
        specularScale = &material.wetness[0];
        specularPower = &material.wetness[1];
        specularVariance = &material.wetness[2];
        environmentScale = &material.wetness[3];
        fresnelPower = &material.wetness[4];
        metalness = &material.wetness[5];
    } else {
        size_t index = aiIndex - 1;
        diffuse = &material.layerTextures[index];
        normal = &material.layerTextures[material.normalStart + index];
        mask = &material.layerTextures[material.maskStart + index];
        specularScale = &material.layerWetness[0][index];
        specularPower = &material.layerWetness[1][index];
        specularVariance = &material.layerWetness[2][index];
        environmentScale = &material.layerWetness[3][index];
        fresnelPower = &material.layerWetness[4][index];
        metalness = &material.layerWetness[5][index];
    }
    if (apTexSet) {
        apTexSet->methods->load(apTexSet, 0, *diffuse, true);
        apTexSet->methods->load(apTexSet, 1, *normal, false);
        apTexSet->methods->load(apTexSet, 7, *mask, false);
        if (shaderData.wetness[0] != -1.0f)
            *specularScale = shaderData.wetness[0];
        if (shaderData.wetness[1] != -1.0f)
            *specularPower = shaderData.wetness[1];
        if (shaderData.wetness[2] != -1.0f)
            *specularVariance = shaderData.wetness[2];
        if (shaderData.wetness[3] != -1.0f)
            *environmentScale = shaderData.wetness[3];
        if (shaderData.wetness[4] != -1.0f)
            *fresnelPower = shaderData.wetness[4];
        if (shaderData.wetness[5] != -1.0f)
            *metalness = shaderData.wetness[5];
    } else {
        diffuse->clear();
        normal->clear();
    }
    if (diffuse->texture && !normal->texture) {
        NiTexture* fallback = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject.texture;
        if (fallback) {
            _InterlockedIncrement(&fallback->refCount);
            normal->texture = fallback;
        }
    }
    if (diffuse->texture) {
        if (aiIndex > material.layerCount)
            material.layerCount = aiIndex;
    } else {
        material.layerCount = 0;
        while (material.layerTextures[material.layerCount].texture && material.layerCount < 3)
            ++material.layerCount;
    }
}
}   // namespace ns_BSLightingShaderProperty_SetLandscapeTextureSet

// @f4 0x1427cfd50  bscore/bstarrayalg.h:197
namespace ns_Find_NiColor {
class NiColor {
public:
    float r, g, b;
    bool operator==(const NiColor& other) const {
        return r == other.r && g == other.g && b == other.b;
    }
};


template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

template<class T, class Functor, class Allocator, class U>
unsigned Find(const BSTArray<T, Allocator>&, const U&, unsigned, const Functor&);

template<>
// src: PC_PDB_2019 0x1427cfd50
unsigned Find<NiColor, ArrayEqualFunctor<NiColor, NiColor>, BSTArrayHeapAllocator, NiColor>(
    const BSTArray<NiColor, BSTArrayHeapAllocator>& arArray, const NiColor& arValue,
    unsigned aiStartIndex, const ArrayEqualFunctor<NiColor, NiColor>& arFunctor)
{
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace ns_Find_NiColor
