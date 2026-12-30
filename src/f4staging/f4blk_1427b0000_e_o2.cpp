// src/f4staging/f4blk_1427b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1427be080
namespace f4m_1427be080 {
struct LightingOptions {
  unsigned char settingsBeforeSpecular[0x8];
  bool specular;
  unsigned char settingsBeforeVertexColors[0x85];
  bool vertexColors;
  unsigned char settingsBeforeModelSpaceNormals[0x1];
  bool modelSpaceNormals;
  bool decal;
  bool externalEmittance;
  bool localMapClear;
  bool noFade;
  bool dismemberment;
  bool face;
  bool faceGenTint;
  bool hairTint;
  bool twoSided;
  bool treeAnimation;
  bool weaponBlood;
  unsigned char settingsBeforeEffectLighting[0x1];
  bool effectLighting;
  bool castShadows;
  unsigned char settingsBeforeScreenDoorAlphaFade[0x1];
  bool screenDoorAlphaFade;
  bool glowMap;
  unsigned char settingsBeforeWireframe[0x2];
  bool wireframe;
  bool skewSpecularAlpha;
  bool tessellate;
  unsigned char settingsBeforeAnisotropicLighting[0x11];
  bool anisotropicLighting;
  bool depthWrite;
  bool depthTest;
  bool refraction;
  unsigned char settingsBeforeRefractionFalloff[0x4];
  bool refractionFalloff;
  unsigned char settingsBeforeMultilayerParallax[0x89];
  bool multilayerParallax;
  unsigned char settingsBeforeEnvironmentMap[0x2f];
  bool environmentMap;
  unsigned char settingsBeforeFalloff[0x14];
  bool falloff;
  bool rgbFalloff;
  unsigned char settingsBeforeSoftEffect[0x13];
  bool softEffect;
  unsigned char settingsBeforePaletteColor[0x17];
  bool paletteColor;
  bool paletteAlpha;
};
struct NiTriShape;
struct BSTriShape;
struct ShapeDispatch {
  void (*baseMethods[10])();
  BSTriShape *(*asTriShape)(void *);
  void (*geometryMethods[5])();
  NiTriShape *(*asNiTriShape)(void *);
};
struct SceneShape {
  ShapeDispatch *dispatch;
  unsigned char sceneObject[0x100];
  unsigned __int64 flags;
};
struct NiTriShapeData {
  unsigned char geometry[0x40];
  void *colors;
};
struct NiTriShape : SceneShape {
  unsigned char geometryState[0x20];
  NiTriShapeData *data;
  void *skin;
};
struct BSTriShape : SceneShape {
  unsigned char geometryState[0x30];
  void *skin;
  void *rendererData;
  unsigned __int64 vertexDesc;
  unsigned ColorOffset() const {
    return static_cast<unsigned>((vertexDesc >> 22) & 60);
  }
};
struct BSShaderProperty;
extern void FUN_1427bc3e0(BSShaderProperty *, unsigned int, bool);

void FUN_1427be080(LightingOptions &options, BSShaderProperty *property,
                   SceneShape *shape, bool updateColors, bool preserveDecal) {
  bool skinned = false;
  if (shape) {
    if (shape->dispatch->asNiTriShape(shape)) {
      NiTriShape *geometry = static_cast<NiTriShape *>(shape);
      skinned = geometry->skin != 0;
      if (updateColors)
        options.vertexColors = geometry->data->colors != 0;
    } else if (shape->dispatch->asTriShape(shape)) {
      BSTriShape *geometry = static_cast<BSTriShape *>(shape);
      skinned = geometry->skin != 0;
      if (updateColors)
        options.vertexColors = geometry->ColorOffset() != 0;
    }
    if (options.wireframe)
      shape->flags |= 1ULL << 48;
    else
      shape->flags &= ~(1ULL << 48);
  }
  FUN_1427bc3e0(property, 1, skinned);
  if (updateColors)
    FUN_1427bc3e0(property, 37, options.vertexColors);
  FUN_1427bc3e0(property, 7,
                options.environmentMap && !options.multilayerParallax);
  FUN_1427bc3e0(property, 10, options.face);
  FUN_1427bc3e0(property, 21, options.faceGenTint);
  FUN_1427bc3e0(property, 12, options.modelSpaceNormals);
  FUN_1427bc3e0(property, 15, options.refraction);
  FUN_1427bc3e0(property, 16, options.refractionFalloff);
  FUN_1427bc3e0(property, 18, options.hairTint);
  if (!preserveDecal) {
    FUN_1427bc3e0(property, 26, options.decal);
    FUN_1427bc3e0(property, 27, options.decal);
  }
  FUN_1427bc3e0(property, 31, options.depthTest);
  FUN_1427bc3e0(property, 32, options.depthWrite);
  FUN_1427bc3e0(property, 20, options.localMapClear);
  FUN_1427bc3e0(property, 35, options.noFade);
  FUN_1427bc3e0(property, 47, options.dismemberment);
  FUN_1427bc3e0(property, 62, options.effectLighting);
  FUN_1427bc3e0(property, 6, options.falloff);
  FUN_1427bc3e0(property, 8, options.rgbFalloff);
  FUN_1427bc3e0(property, 56, options.multilayerParallax);
  FUN_1427bc3e0(property, 61, options.treeAnimation);
  FUN_1427bc3e0(property, 49, options.weaponBlood);
  FUN_1427bc3e0(property, 30, options.softEffect);
  FUN_1427bc3e0(property, 4, options.paletteColor);
  FUN_1427bc3e0(property, 5, options.paletteAlpha);
  FUN_1427bc3e0(property, 53, options.anisotropicLighting);
  FUN_1427bc3e0(property, 9, options.castShadows);
  FUN_1427bc3e0(property, 19, options.screenDoorAlphaFade);
  FUN_1427bc3e0(property, 38, options.glowMap);
  FUN_1427bc3e0(property, 36, options.twoSided);
  FUN_1427bc3e0(property, 0, options.specular);
  FUN_1427bc3e0(property, 29, options.externalEmittance);
  FUN_1427bc3e0(property, 25, options.tessellate);
  FUN_1427bc3e0(property, 54, options.skewSpecularAlpha);
}
}   // namespace f4m_1427be080

// @f4 0x1427be450
namespace f4m_1427be450 {
struct FlagSource_1427be450 {
    uint8_t unk000[0x188];
    uint8_t flag188;   
    uint8_t unk189;
    uint8_t flag18a;   
    uint8_t flag18b;   
    uint8_t flag18c;   
    uint8_t flag18d;   
};

struct FlagTarget_1427be450 {
    uint8_t unk00[0x70];
    uint32_t flags;    
};

void FUN_1427be450(FlagSource_1427be450* source, FlagTarget_1427be450* target)
{
    if (source->flag188)
        target->flags |= 0x40;
    else
        target->flags &= ~0x40u;

    if (source->flag18a)
        target->flags |= 0x80;
    else
        target->flags &= ~0x80u;

    if (source->flag18b)
        target->flags |= 4;
    else
        target->flags &= ~4u;

    if (source->flag18c)
        target->flags |= 0x100;
    else
        target->flags &= ~0x100u;

    if (source->flag18d)
        target->flags |= 0x200;
    else
        target->flags &= ~0x200u;
}
}   // namespace f4m_1427be450

// @f4 0x1427be690
namespace f4m_1427be690 {
// src: PC_PDB_2019 void BSShaderData::SetupTexturesLightingShader(BSLightingShaderProperty*) (bsshaderdata.cpp:478)
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1427be690_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

uint32_t SetupTexturesLightingShader(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1d0);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(arg2 + 0x58);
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
                reinterpret_cast<DispatchInterface1427be690_3f*>(value241)->Invoke(arg2, value171);
            }
        }
    }
    const uint64_t value661 = *reinterpret_cast<const uint64_t*>(arg2 + 0x58);
    const uint32_t value701 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1d8);
    *reinterpret_cast<uint32_t*>(value661 + 0x70) = value701;
    return value701;
}
}   // namespace f4m_1427be690

// @f4 0x1427bef50
namespace f4m_1427bef50 {
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual const char* GetName(uint32_t flags);
};

struct Owner {
    uint8_t base[0x1d0];
    Source* source;
};

class BSFixedString {
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

void FUN_141b41ed0(BSFixedString* destination, const BSFixedString& source) throw();

struct Destination {
    uint8_t base[0xe8];
    BSFixedString name;
};

// Copies the diffuse texture's name from the source into the destination.
// BSShaderData::SetupTexturesTallGrassShader  // src: PDB 1.10.155
void FUN_1427bef50(Owner* owner, Destination* destination)
{
    if (owner->source) {
        FUN_141b41ed0(&destination->name, BSFixedString(owner->source->GetName(0)));
    }
}
}   // namespace f4m_1427bef50

// @f4 0x1427befb0
namespace f4m_1427befb0 {
extern "C" void* FUN_141b41d40(void* self, const char* str);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b41ed0(void* self, void* str);

struct Cls_1427befb0 {
    uint8_t unk00[0x1d0];
    void* unk1d0;
};

extern "C" void FUN_1427befb0(Cls_1427befb0* self, uint8_t* obj)
{
    void* ptr = self->unk1d0;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        const char* name = reinterpret_cast<const char* (*)(void*, int)>(vtbl[0x148 / 8])(ptr, 0);
        uint8_t buf[8];
        void* ret = FUN_141b41d40(buf, name);
        FUN_141b41ed0(obj + 0x98, ret);
        FUN_141b41e60(buf);
    }
}
}   // namespace f4m_1427befb0
