// src/f4staging/f4blk_1427b0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427be6f0
namespace f4m_1427be6f0 {
// src: PC_PDB_2019 void BSShaderData::SetupDataLightingShader(BSLightingShaderProperty*) (bsshaderdata.cpp:627)
// Applies a material description to a lighting shader property: builds the matching
// lighting material type on the stack, hands it to the property, then copies the
// shared material settings (alpha, colours, texture offsets and scales).

struct NiPoint2
{
    float x;
    float y;
};

struct NiColor
{
    float r;
    float g;
    float b;
};

void FUN_142825b50(void* material);

struct BSLightingShaderMaterialRoot_FUN_142825b50
{
    virtual ~BSLightingShaderMaterialRoot_FUN_142825b50() throw();
};

struct BSLightingShaderMaterialBase_FUN_142825a00 : BSLightingShaderMaterialRoot_FUN_142825b50
{
    BSLightingShaderMaterialBase_FUN_142825a00() throw();
};

struct BSLightingShaderMaterial : BSLightingShaderMaterialBase_FUN_142825a00
{
    BSLightingShaderMaterial() {}
    uint8_t data[0xb8];
};

struct BSLightingShaderMaterialTint_FUN_142829a00 : BSLightingShaderMaterialRoot_FUN_142825b50
{
    BSLightingShaderMaterialTint_FUN_142829a00() throw();
    uint8_t pad008[0xb8];
    NiColor tint;            // c0
    uint8_t pad0cc[0x04];
};

struct MaterialStorage
{
    void* vtable;
    uint8_t pad008[0xb8];
    NiColor color;           // c0
    float colorAlpha;        // cc
    float scale;             // d0
    uint8_t pad0d4[0x04];
    float layer[4];          // d8
    float parameter;         // e8
    uint8_t pad0ec[0x04];
};

struct LightingMaterialData
{
    uint8_t pad00[0x0c];
    NiPoint2 texCoordOffset[2];   // 0c
    NiPoint2 texCoordScale[2];    // 1c
    uint8_t pad2c[0x0c];
    NiColor specularColor;        // 38
    uint8_t pad44[0x40];
    float alpha;                  // 84
    uint32_t value88;             // 88
    uint32_t value8c;             // 8c
    uint32_t value90;             // 90
    float optional[6];            // 94
    float fade;                   // ac
    uint32_t valueb0;             // b0
    uint32_t valueb4;             // b4
    uint32_t valueb8;             // b8
    uint8_t padbc[0x19];
    uint8_t flagd5;               // d5
};

struct MaterialListener
{
    void** vtable;
};

struct ListenerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    MaterialListener* Get(uint32_t index) { return static_cast<MaterialListener**>(data)[index]; }
};

struct BSLightingShaderPropertyM
{
    void** vtable;
    uint8_t pad08[0x24];
    uint32_t lastKey;                 // 2c
    uint64_t flags;                   // 30
    uint8_t pad38[0x20];
    LightingMaterialData* material;   // 58
    uint8_t pad60[0x58];
    NiColor* emitColor;               // b8
    uint8_t namec0[0x08];             // c0
    uint32_t valuec8;                 // c8

    void SetFloat50(float value)
    {
        typedef void (*Method)(BSLightingShaderPropertyM*, float);
        reinterpret_cast<Method*>(vtable)[50](this, value);
    }
};

static inline void NotifyListener(MaterialListener* listener, BSLightingShaderPropertyM* property)
{
    typedef void (*Method)(MaterialListener*, BSLightingShaderPropertyM*);
    reinterpret_cast<Method*>(listener->vtable)[43](listener, property);
}

struct MaterialDescription
{
    uint8_t pad000[0x0c];
    NiColor specularColor;      // 0c
    uint32_t value18;           // 18
    NiColor emitColor;          // 1c
    uint8_t pad28[0x0c];
    uint32_t value34;           // 34
    uint32_t value38;           // 38
    float optional[6];          // 3c
    uint8_t flag54;             // 54
    uint8_t pad55[0x03];
    uint8_t name[0x08];         // 58
    float value60;              // 60
    uint32_t value64;           // 64
    uint32_t value68;           // 68
    uint8_t pad6c[0x3c];
    uint8_t hasFade;            // a8
    uint8_t pada9[0x03];
    float fade;                 // ac
    uint32_t valueb0;           // b0
    uint32_t valueb4;           // b4
    uint8_t padb8[0x04];
    float alpha;                // bc
    uint8_t padc0[0x08];
    ListenerArray listenersA;   // c8
    ListenerArray listenersB;   // e0
    ListenerArray listenersC;   // f8
    uint8_t pad110[0x44];
    float layer[4];             // 154
    uint8_t pad164[0x1c];
    float parameter;            // 180
    uint8_t pad184[0x28];
    NiPoint2 texCoordOffset;    // 1ac
    NiPoint2 texCoordScale;     // 1b4
    uint8_t pad1bc[0x04];
    NiColor tintColor;          // 1c0

    void SetupDataLightingShader(BSLightingShaderPropertyM* property);
};

extern float DAT_145c0a048;
extern float DAT_145c0a04c;
extern float DAT_145c0a050;
extern float DAT_145c08fd8;
extern float DAT_145c08fdc;

void FUN_141b41ed0(void* destination, const void* source);
void FUN_1427bc560(BSLightingShaderPropertyM* property, void* material, bool copy) throw();
void FUN_142827b60(MaterialStorage* material);
void FUN_142827c40(MaterialStorage* material);
void FUN_142827430(MaterialStorage* material);
void FUN_1428274c0(MaterialStorage* material);
void FUN_142828210(MaterialStorage* material);
void FUN_142828260(MaterialStorage* material);
void FUN_1428292e0(MaterialStorage* material);
void FUN_142829330(MaterialStorage* material);
void FUN_1428297f0(MaterialStorage* material);
void FUN_142829830(MaterialStorage* material);
void FUN_14282ab20(MaterialStorage* material);
void FUN_14282abf0(MaterialStorage* material);

void MaterialDescription::SetupDataLightingShader(BSLightingShaderPropertyM* property)
{
    FUN_141b41ed0(property->namec0, name);
    float fadeValue = 0.0f;
    uint64_t f = property->flags;
    if ((f & 0x20000) > 0)
    {
        MaterialStorage material;
        FUN_142827b60(&material);
        material.parameter = parameter;
        FUN_1427bc560(property, &material, true);
        FUN_142827c40(&material);
    }
    else if ((f & 0x80) > 0)
    {
        MaterialStorage material;
        FUN_142827430(&material);
        material.scale = parameter;
        FUN_1427bc560(property, &material, true);
        FUN_1428274c0(&material);
    }
    else if ((f & 0x4000000000) > 0)
    {
        MaterialStorage material;
        FUN_142828210(&material);
        FUN_1427bc560(property, &material, true);
        FUN_142828260(&material);
    }
    else if ((f & 0x400) > 0)
    {
        MaterialStorage material;
        FUN_1428292e0(&material);
        FUN_1427bc560(property, &material, true);
        FUN_142829330(&material);
    }
    else if ((f & 0x200000) > 0)
    {
        MaterialStorage material;
        FUN_1428297f0(&material);
        material.colorAlpha = 0.0f;
        material.color.r = DAT_145c0a048;
        material.color.g = DAT_145c0a04c;
        material.color.b = DAT_145c0a050;
        FUN_1427bc560(property, &material, true);
        FUN_142829830(&material);
    }
    else if ((f & 0x40000) > 0)
    {
        BSLightingShaderMaterialTint_FUN_142829a00 material;
        material.tint = tintColor;
        FUN_1427bc560(property, &material, true);
    }
    else if ((f & 0x100000000000000) > 0)
    {
        MaterialStorage material;
        FUN_14282ab20(&material);
        material.layer[0] = layer[0];
        material.layer[1] = layer[1];
        material.layer[2] = layer[2];
        material.layer[3] = layer[3];
        material.parameter = parameter;
        FUN_1427bc560(property, &material, true);
        FUN_14282abf0(&material);
    }
    else
    {
        BSLightingShaderMaterial material;
        FUN_1427bc560(property, &material, true);
    }

    float a = alpha;
    if (!(a >= 0.0f))
        a = 0.0f;
    else if (!(a < 1.0f))
        a = 1.0f;
    property->material->alpha = a;

    for (uint32_t i = 0; i < listenersA.size; ++i)
        NotifyListener(listenersA.Get(i), property);
    for (uint32_t i = 0; i < listenersB.size; ++i)
        NotifyListener(listenersB.Get(i), property);
    for (uint32_t i = 0; i < listenersC.size; ++i)
        NotifyListener(listenersC.Get(i), property);

    if (hasFade)
        fadeValue = fade;
    property->material->fade = fadeValue;
    property->material->valueb0 = valueb0;
    property->material->valueb4 = valueb4;
    *property->emitColor = emitColor;
    property->valuec8 = value64;
    property->material->value88 = value34;
    property->material->value90 = value38;
    if (optional[0] != -1.0f)
        property->material->optional[0] = optional[0];
    if (optional[1] != -1.0f)
        property->material->optional[1] = optional[1];
    if (optional[2] != -1.0f)
        property->material->optional[2] = optional[2];
    if (optional[3] != -1.0f)
        property->material->optional[3] = optional[3];
    if (optional[4] != -1.0f)
        property->material->optional[4] = optional[4];
    if (optional[5] != -1.0f)
        property->material->optional[5] = optional[5];
    if (flag54 == 1)
        property->material->flagd5 = 1;
    property->material->specularColor = specularColor;
    property->material->value8c = value18;
    property->SetFloat50(value60);

    LightingMaterialData* m = property->material;
    if (DAT_145c08fd8 == m->texCoordOffset[0].x && DAT_145c08fdc == m->texCoordOffset[0].y
        && DAT_145c08fd8 == m->texCoordOffset[1].x && DAT_145c08fdc == m->texCoordOffset[1].y
        && !(DAT_145c08fd8 == texCoordOffset.x && DAT_145c08fdc == texCoordOffset.y))
        property->lastKey = 0x7fffffff;
    property->material->texCoordOffset[0] = texCoordOffset;
    property->material->texCoordOffset[1] = texCoordOffset;
    property->material->texCoordScale[0] = texCoordScale;
    property->material->texCoordScale[1] = texCoordScale;
    property->material->valueb8 = value68;
}
}   // namespace f4m_1427be6f0

// @f4 0x1427bec20
namespace f4m_1427bec20 {
struct MaterialString {
  const void *entry;
};
extern MaterialString *FUN_141b41d40(MaterialString *, const char *);
extern void FUN_141b41ed0(MaterialString *, const MaterialString *);
extern void FUN_141b41e60(MaterialString *);
struct UVPoint {
  float u, v;
  bool operator==(const UVPoint &p) const { return u == p.u && v == p.v; }
  bool operator!=(const UVPoint &p) const { return !(*this == p); }
};
struct ShaderColor {
  float r, g, b, a;
  ShaderColor() {}
  ShaderColor(float red, float green, float blue, float alpha)
      : r(red), g(green), b(blue), a(alpha) {}
};
struct EffectMaterial {
  char shaderHeader[12];
  UVPoint offset[2], scale[2];
  char materialFlags[12];
  ShaderColor falloff, baseColor;
  char textureControls[0x28];
  float lightingInfluence, colorScale;
  MaterialString diffuse, grayscale, environment, environmentMask, normal;
  float environmentScale;
  unsigned char clampMode, alphaReference, alphaMode;
};
struct EffectProperty {
  char propertyHeader[0x2c];
  unsigned int lastRenderPass;
  char controllers[0x28];
  EffectMaterial *material;
};
struct EffectTextureSet;
struct EffectTextureSetMethods {
  void (*propertyMethods[41])();
  const char *(*texturePath)(EffectTextureSet *, unsigned);
};
struct EffectTextureSet {
  EffectTextureSetMethods *methods;
};
struct EffectModifier;
struct EffectModifierMethods {
  void (*propertyMethods[43])();
  void (*apply)(EffectModifier *, EffectProperty *);
};
struct EffectModifier {
  EffectModifierMethods *methods;
};
struct EffectModifiers : BSTArrayHeapAllocator, BSTArrayBase {
  EffectModifier *operator[](unsigned int i) const {
    return static_cast<EffectModifier **>(data)[i];
  }
};
extern UVPoint DAT_145c08fd8;
struct EffectMaterialSettings {
  char header[0x1c];
  float red, green, blue, colorScale, alphaReference;
  unsigned char alphaMode;
  char blendSettings[0x2f];
  float alpha;
  char reflectionControls[0x57];
  bool overrideEnvironmentScale;
  float overrideScale;
  char effectSettings[0x50];
  EffectModifiers materialModifiers, propertyModifiers;
  char shaderSettings[0x40];
  float environmentScale;
  char falloffControls[0x10];
  ShaderColor falloff;
  float falloffPower, lightingInfluence;
  UVPoint offset, scale;
  char textureControls[0x14];
  EffectTextureSet *textures;
  unsigned char clampMode;
};
void FUN_1427bec20(EffectMaterialSettings *settings, EffectProperty *property) {
  if (settings->textures) {
    {
      MaterialString path;
      const MaterialString *text = FUN_141b41d40(
          &path,
          settings->textures->methods->texturePath(settings->textures, 0));
      FUN_141b41ed0(&property->material->diffuse, text);
      FUN_141b41e60(&path);
    }
    {
      MaterialString path;
      const MaterialString *text = FUN_141b41d40(
          &path,
          settings->textures->methods->texturePath(settings->textures, 1));
      FUN_141b41ed0(&property->material->grayscale, text);
      FUN_141b41e60(&path);
    }
    {
      MaterialString path;
      const MaterialString *text = FUN_141b41d40(
          &path,
          settings->textures->methods->texturePath(settings->textures, 2));
      FUN_141b41ed0(&property->material->environment, text);
      FUN_141b41e60(&path);
    }
    {
      MaterialString path;
      const MaterialString *text = FUN_141b41d40(
          &path,
          settings->textures->methods->texturePath(settings->textures, 3));
      FUN_141b41ed0(&property->material->normal, text);
      FUN_141b41e60(&path);
    }
    {
      MaterialString path;
      const MaterialString *text = FUN_141b41d40(
          &path,
          settings->textures->methods->texturePath(settings->textures, 4));
      FUN_141b41ed0(&property->material->environmentMask, text);
      FUN_141b41e60(&path);
    }
    property->material->clampMode = settings->clampMode;
  }
  property->material->falloff = settings->falloff;
  property->material->baseColor = ShaderColor(settings->red, settings->green,
                                              settings->blue, settings->alpha);
  property->material->colorScale = settings->colorScale;
  property->material->alphaReference =
      static_cast<unsigned char>(settings->alphaReference * 255.0f);
  property->material->alphaMode = settings->alphaMode;
  property->material->lightingInfluence = settings->lightingInfluence;
  property->material->environmentScale = settings->overrideEnvironmentScale
                                             ? settings->overrideScale
                                             : settings->environmentScale;
  for (unsigned int i = 0; i < settings->materialModifiers.size; ++i) {
    EffectModifier *modifier = settings->materialModifiers[i];
    modifier->methods->apply(modifier, property);
  }
  for (unsigned int i = 0; i < settings->propertyModifiers.size; ++i) {
    EffectModifier *modifier = settings->propertyModifiers[i];
    modifier->methods->apply(modifier, property);
  }
  EffectMaterial *material = property->material;
  const UVPoint &offset = settings->offset;
  if (material->offset[0] == DAT_145c08fd8 &&
      material->offset[1] == DAT_145c08fd8 && offset != DAT_145c08fd8)
    property->lastRenderPass = 0x7fffffff;
  property->material->offset[0] = offset;
  property->material->offset[1] = offset;
  property->material->scale[0] = settings->scale;
  property->material->scale[1] = settings->scale;
}
}   // namespace f4m_1427bec20
