// src/f4staging/f4blk_1427c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1427c43c0
namespace f4m_1427c43c0 {
struct StateSource
{
    uint8_t m_auUnk000[0x78];
    uint8_t m_bFlag0;     // 0x78
    uint8_t m_auUnk079[0x03];
    uint16_t m_uiBits14;  // 0x7c
    uint16_t m_auUnk07E;  // 0x7e
    uint16_t m_uiBits58;  // 0x80
    uint16_t m_auUnk082;  // 0x82
    uint8_t m_bFlag9;     // 0x84
    uint8_t m_auUnk085[0x07];
    uint8_t m_uiByte2A;   // 0x8c
    uint8_t m_bFlag15;    // 0x8d
};

struct StateTarget
{
    uint8_t m_auUnk000[0x28];
    uint16_t m_uiFlags;   // 0x28
    uint8_t m_uiByte2A;   // 0x2a
};

void FUN_1427c43c0(StateSource* pSource, StateTarget* pTarget)
{
    if (pTarget == NULL)
        return;
    pTarget->m_uiFlags = (pTarget->m_uiFlags & 0xFFE1) | (pSource->m_uiBits14 << 1);
    pTarget->m_uiFlags = (pTarget->m_uiFlags & 0xFE1F) | (pSource->m_uiBits58 << 5);
    if (pSource->m_bFlag0)
        pTarget->m_uiFlags |= 1;
    else
        pTarget->m_uiFlags &= 0xFFFE;
    if (pSource->m_bFlag9)
        pTarget->m_uiFlags |= 0x200;
    else
        pTarget->m_uiFlags &= 0xFDFF;
    pTarget->m_uiByte2A = pSource->m_uiByte2A;
    if (pSource->m_bFlag15)
        pTarget->m_uiFlags |= 0x8000;
    else
        pTarget->m_uiFlags &= 0x7FFF;
}
}   // namespace f4m_1427c43c0

// @f4 0x1427c4470
namespace f4m_1427c4470 {
// src: PC_PDB_2019 static void BSShaderData::ApplyMaterials(NiAVObject*) (bsshaderdata.cpp:2609)
// Loads and applies the material of every geometry under a scene object. The visitor stands in for the original
// lambda: it holds no state (its work is inlined in the walk).

struct WalkVisitor
{
};

namespace BSVisit {
int TraverseScenegraphGeometries(void* object, const WalkVisitor& visitor);
}

struct BSShaderData
{
    static int ApplyMaterials(void* object);
};

int BSShaderData::ApplyMaterials(void* object)
{
    return BSVisit::TraverseScenegraphGeometries(object, WalkVisitor());
}
}   // namespace f4m_1427c4470

// @f4 0x1427c4490
namespace f4m_1427c4490 {
// src: PC_PDB_2019 static void BSShaderData::LoadAndApplyMaterialData(BSGeometry*) (bsshaderdata.cpp:2454)
// Loads the material named by the geometry's shader property and applies it to the geometry.
extern "C" int FUN_141b42170(void* self);
extern "C" int FUN_1427bd630(void* self);
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int FUN_141c9d170(void* self, void* a, uint32_t b);
extern "C" void FUN_1427c4550(void* self, void* a, uint32_t b);
extern "C" void FUN_1403901f0(void* self);

struct Cls_1427c4490 {
    uint8_t unk00[0x138];
    void* unk138;
};

struct Vtbl_1427c4490 {
    uint8_t unk00[0x1b0];
    int (*fn1b0)(void*);
};

struct BSShaderData {
    static void LoadAndApplyMaterialData(Cls_1427c4490* self);
};

void BSShaderData::LoadAndApplyMaterialData(Cls_1427c4490* self)
{
    if (self == nullptr) {
        return;
    }
    void* rbx = self->unk138;
    if (rbx == nullptr) {
        return;
    }
    if (FUN_141b42170(reinterpret_cast<uint8_t*>(rbx) + 0x10) == 0) {
        return;
    }
    Vtbl_1427c4490* vtbl = *reinterpret_cast<Vtbl_1427c4490**>(rbx);
    int v = vtbl->fn1b0(rbx);
    if (v != 8) {
        Vtbl_1427c4490* vtbl2 = *reinterpret_cast<Vtbl_1427c4490**>(rbx);
        if (vtbl2->fn1b0(rbx) != 0) {
            return;
        }
    }
    uint8_t buf[0x1e0];
    FUN_1427bd630(buf);
    void* p = FUN_141b41fe0(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    if (FUN_141c9d170(p, buf, 0) == 0) {
        FUN_1427c4550(buf, self, 0);
    }
    FUN_1403901f0(buf);
}
}   // namespace f4m_1427c4490

// @f4 0x1427c4550
namespace f4m_1427c4550 {
class BSEffectShaderProperty;
class BSGeometry;
class BSLightingShaderProperty;
class BSShaderData;
class BSShaderProperty;
class NiAVObject;
class NiAlphaProperty;
void * AllocateDefaultAlignedBytes(unsigned __int64);
class BSEffectShaderProperty {
public:
    void LoadTextures(bool);
};
class BSLightingShaderProperty {
public:
    void MakeValidForRendering(BSGeometry *);
    void LoadTextureSet(unsigned int);
};
class BSShaderData {
public:
    void SetupShaderFlags(BSShaderProperty *, NiAVObject *, bool, bool);
    void SetupDataEffectMaterial(BSEffectShaderProperty *);
    void SetupTexturesLightingShader(BSLightingShaderProperty *);
    void SetupDataLightingShader(BSLightingShaderProperty *);
    void SetupEffectShaderProperty(BSEffectShaderProperty *);
    void SetupAlphaProperty(NiAlphaProperty *) const;
    void ApplyMaterialData(BSGeometry * apTarget, bool abSwap);
};
class BSShaderProperty {
public:
    void SetFlag(unsigned int, bool);
};

uint64_t FUN_1401d11c0(uint8_t *);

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
            this_00 = (uint8_t *)v1;
        }
        v4 = (*(int (**)(uint8_t *))(*(int64_t *)v1 + 0x1b0))(v1);
        this_01 = (uint8_t *)0x0;
        if (v4 == 0) {
            this_01 = (uint8_t *)v1;
        }
        if ((this_00 != (uint8_t *)0x0) || (this_01 != (uint8_t *)0x0)) {
            ((BSShaderData *)(self))->SetupShaderFlags((BSShaderProperty *)(v1), (NiAVObject *)((uint8_t *)a1), true, abSwap);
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
                ((BSShaderProperty *)((uint8_t *)this_01))->SetFlag(0x1d, (*(uint64_t *)(this_01 + 0x30) & 0x4000000000000000) > 0);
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
                        v6 = (uint8_t *)FUN_1401d11c0(v6);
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
}   // namespace f4m_1427c4550

// @f4 0x1427c4800
namespace f4m_1427c4800 {
// src: PC_PDB_2019 0x1427c4800

struct TexCoord { float u; float v; };
struct MaterialTextureSet {
    virtual void Destroy();
    virtual void Release();

    void IncRefCount() { _InterlockedIncrement(&referenceCount); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&referenceCount);
        if (newRefCount == 0)
            Release();
    }

    long referenceCount;
};

// Reference-counted pointer to a texture set.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = pointer;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            pointer = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pointer; }

    T* pointer;
};

struct Material {
    uint32_t format;
    uint32_t version;
    bool specularEnabled;
    float specularRed;
    float specularGreen;
    float specularBlue;
    float specularMult;
    float emittanceRed;
    float emittanceGreen;
    float emittanceBlue;
    float fBaseColorScale;
    float fLightingInfluence;
    uint8_t iEnvmapMinLOD;
    float smoothness;
    float fresnelPower;
    float wetnessControlSpecScale;
    float wetnessControlSpecPowerScale;
    float wetnessControlSpecMin;
    float wetnessControlEnvMapScale;
    float wetnessControlFresnelPower;
    float wetnessControlMetalness;
    bool wetnessControlScreenSpaceReflections;
    BSFixedString rootMaterialPath;
    float alpha;
    float emittanceMult;
    float grayscaleToPaletteScale;
    bool emitEnabled;
    BSFixedString materialName;
    bool blending;
    uint32_t sourceBlend;
    uint32_t destinationBlend;
    bool alphaTest;
    uint32_t alphaTestFunction;
    uint8_t alphaTestRef;
    bool enableEditorAlphaRef;
    bool shaderOption08E;
    bool shaderOption08F;
    bool modelSpaceNormals;
    bool decal;
    bool externalEmittance;
    bool hideSecret;
    bool decalNoFade;
    bool shaderOption095;
    bool facegen;
    bool skinTint;
    bool hair;
    bool twoSided;
    bool tree;
    bool bBloodEnabled;
    bool shaderOption09C;
    bool bEffectLightingEnabled;
    bool castShadows;
    bool receiveShadows;
    bool dissolveFade;
    bool glowMap;
    bool assumeShadowmask;
    bool screenSpaceReflections;
    bool nonOccluder;
    bool skewSpecularAlpha;
    bool tessellate;
    bool backLighting;
    bool subsurfaceLighting;
    bool rimLighting;
    float subsurfaceLightingRolloff;
    float rimPower;
    float backLightPower;
    bool anisoLighting;
    bool zBufferWrite;
    bool zBufferTest;
    bool refraction;
    float refractionPower;
    bool refractionFalloff;
    uint8_t stateBeforeCachedShader[0x7f];
    void* cachedShader;
    bool shaderOption148;
    bool shaderOption149;
    bool shaderOption14A;
    float parallaxOcclusionHeightScale;
    float parallaxOcclusionMaxPasses;
    float parallaxLayerThickness;
    float parallaxRefractionScale;
    float parallaxInnerLayerUScale;
    float parallaxInnerLayerVScale;
    float displacementTextureBias;
    float displacementTextureScale;
    float tessellationPNScale;
    float tessellationFadeDistance;
    float tessellationBaseFactor;
    bool tessellationNeedsDominantUVs;
    bool tessellationNeedsCrackFreeNormals;
    bool environmentMapping;
    bool environmentMappingEye;
    bool environmentMappingWindow;
    float environmentMappingMaskScale;
    float shaderParameter184;
    bool shaderOption188;
    bool shaderOption189;
    bool shaderOption18A;
    bool shaderOption18B;
    bool shaderOption18C;
    bool shaderOption18D;
    bool shaderOption18E;
    bool bFalloffEnabled;
    bool bFalloffColorEnabled;
    float fFalloffStartAngle;
    float fFalloffStopAngle;
    float fFalloffStartOpacity;
    float fFalloffStopOpacity;
    bool bSoftEnabled;
    float fSoftDepth;
    TexCoord uvOffset;
    TexCoord uvScale;
    bool grayscaleToPaletteColor;
    bool bGrayscaleToPaletteAlpha;
    float hairTintRed;
    float hairTintGreen;
    float hairTintBlue;
    NiPointer<MaterialTextureSet> textureSet;
    uint32_t tilingMode;

    void FUN_1427c4800(const Material* arRhs);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool aligned);
MaterialTextureSet* FUN_1404c43e0(void* storage);
void FUN_1427bd450(MaterialTextureSet* target, const MaterialTextureSet* source);
void FUN_141b41ed0(BSFixedString* target, const BSFixedString* source);

void Material::FUN_1427c4800(const Material* arRhs)
{
    Material* target = this;
    target->version = arRhs->version;
    target->specularEnabled = arRhs->specularEnabled;
    target->specularRed = arRhs->specularRed;
    target->specularGreen = arRhs->specularGreen;
    target->specularBlue = arRhs->specularBlue;
    target->specularMult = arRhs->specularMult;
    target->emittanceRed = arRhs->emittanceRed;
    target->emittanceGreen = arRhs->emittanceGreen;
    target->emittanceBlue = arRhs->emittanceBlue;
    target->fBaseColorScale = arRhs->fBaseColorScale;
    target->fLightingInfluence = arRhs->fLightingInfluence;
    target->iEnvmapMinLOD = arRhs->iEnvmapMinLOD;
    target->smoothness = arRhs->smoothness;
    target->alpha = arRhs->alpha;
    target->emittanceMult = arRhs->emittanceMult;
    target->grayscaleToPaletteScale = arRhs->grayscaleToPaletteScale;
    target->emitEnabled = arRhs->emitEnabled;
    FUN_141b41ed0(&target->materialName, &arRhs->materialName);
    target->blending = arRhs->blending;
    target->sourceBlend = arRhs->sourceBlend;
    target->destinationBlend = arRhs->destinationBlend;
    target->alphaTest = arRhs->alphaTest;
    target->alphaTestFunction = arRhs->alphaTestFunction;
    target->alphaTestRef = arRhs->alphaTestRef;
    target->enableEditorAlphaRef = arRhs->enableEditorAlphaRef;
    target->shaderOption08E = arRhs->shaderOption08E;
    target->shaderOption08F = arRhs->shaderOption08F;
    target->modelSpaceNormals = arRhs->modelSpaceNormals;
    target->decal = arRhs->decal;
    target->externalEmittance = arRhs->externalEmittance;
    target->hideSecret = arRhs->hideSecret;
    target->decalNoFade = arRhs->decalNoFade;
    target->shaderOption095 = arRhs->shaderOption095;
    target->facegen = arRhs->facegen;
    target->skinTint = arRhs->skinTint;
    target->hair = arRhs->hair;
    target->twoSided = arRhs->twoSided;
    target->tree = arRhs->tree;
    target->bBloodEnabled = arRhs->bBloodEnabled;
    target->shaderOption09C = arRhs->shaderOption09C;
    target->bEffectLightingEnabled = arRhs->bEffectLightingEnabled;
    target->castShadows = arRhs->castShadows;
    target->receiveShadows = arRhs->receiveShadows;
    target->dissolveFade = arRhs->dissolveFade;
    target->glowMap = arRhs->glowMap;
    target->assumeShadowmask = arRhs->assumeShadowmask;
    target->screenSpaceReflections = arRhs->screenSpaceReflections;
    target->nonOccluder = arRhs->nonOccluder;
    target->skewSpecularAlpha = arRhs->skewSpecularAlpha;
    target->tessellate = arRhs->tessellate;
    target->backLighting = arRhs->backLighting;
    target->subsurfaceLighting = arRhs->subsurfaceLighting;
    target->rimLighting = arRhs->rimLighting;
    target->subsurfaceLightingRolloff = arRhs->subsurfaceLightingRolloff;
    target->rimPower = arRhs->rimPower;
    target->backLightPower = arRhs->backLightPower;
    target->anisoLighting = arRhs->anisoLighting;
    target->zBufferWrite = arRhs->zBufferWrite;
    target->zBufferTest = arRhs->zBufferTest;
    target->refraction = arRhs->refraction;
    target->refractionPower = arRhs->refractionPower;
    target->refractionFalloff = arRhs->refractionFalloff;
    target->cachedShader = 0;
    target->shaderOption148 = arRhs->shaderOption148;
    target->shaderOption149 = arRhs->shaderOption149;
    target->shaderOption14A = arRhs->shaderOption14A;
    target->parallaxOcclusionHeightScale = arRhs->parallaxOcclusionHeightScale;
    target->parallaxOcclusionMaxPasses = arRhs->parallaxOcclusionMaxPasses;
    target->parallaxLayerThickness = arRhs->parallaxLayerThickness;
    target->parallaxRefractionScale = arRhs->parallaxRefractionScale;
    target->parallaxInnerLayerUScale = arRhs->parallaxInnerLayerUScale;
    target->parallaxInnerLayerVScale = arRhs->parallaxInnerLayerVScale;
    target->environmentMapping = arRhs->environmentMapping;
    target->environmentMappingEye = arRhs->environmentMappingEye;
    target->environmentMappingWindow = arRhs->environmentMappingWindow;
    target->environmentMappingMaskScale = arRhs->environmentMappingMaskScale;
    target->shaderParameter184 = arRhs->shaderParameter184;
    target->shaderOption188 = arRhs->shaderOption188;
    target->shaderOption189 = arRhs->shaderOption189;
    target->shaderOption18A = arRhs->shaderOption18A;
    target->shaderOption18B = arRhs->shaderOption18B;
    target->shaderOption18C = arRhs->shaderOption18C;
    target->shaderOption18D = arRhs->shaderOption18D;
    target->shaderOption18E = arRhs->shaderOption18E;
    target->bFalloffEnabled = arRhs->bFalloffEnabled;
    target->bFalloffColorEnabled = arRhs->bFalloffColorEnabled;
    target->fFalloffStartAngle = arRhs->fFalloffStartAngle;
    target->fFalloffStopAngle = arRhs->fFalloffStopAngle;
    target->fFalloffStartOpacity = arRhs->fFalloffStartOpacity;
    target->fFalloffStopOpacity = arRhs->fFalloffStopOpacity;
    target->bSoftEnabled = arRhs->bSoftEnabled;
    target->fSoftDepth = arRhs->fSoftDepth;
    target->uvOffset = arRhs->uvOffset;
    target->uvScale = arRhs->uvScale;
    target->grayscaleToPaletteColor = arRhs->grayscaleToPaletteColor;
    target->bGrayscaleToPaletteAlpha = arRhs->bGrayscaleToPaletteAlpha;
    target->hairTintRed = arRhs->hairTintRed;
    target->hairTintGreen = arRhs->hairTintGreen;
    target->hairTintBlue = arRhs->hairTintBlue;
    target->tilingMode = arRhs->tilingMode;
    target->fresnelPower = arRhs->fresnelPower;
    target->wetnessControlSpecScale = arRhs->wetnessControlSpecScale;
    target->wetnessControlSpecPowerScale = arRhs->wetnessControlSpecPowerScale;
    target->wetnessControlSpecMin = arRhs->wetnessControlSpecMin;
    target->wetnessControlEnvMapScale = arRhs->wetnessControlEnvMapScale;
    target->wetnessControlFresnelPower = arRhs->wetnessControlFresnelPower;
    target->wetnessControlMetalness = arRhs->wetnessControlMetalness;
    target->wetnessControlScreenSpaceReflections = arRhs->wetnessControlScreenSpaceReflections;
    FUN_141b41ed0(&target->rootMaterialPath, &arRhs->rootMaterialPath);

    if (arRhs->textureSet) {
        if (!target->textureSet) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false);
            target->textureSet = memory ? FUN_1404c43e0(memory) : 0;
        }
        FUN_1427bd450(target->textureSet, arRhs->textureSet);
    }
}
}   // namespace f4m_1427c4800

// @f4 0x1427c4da0
namespace f4m_1427c4da0 {
extern float DAT_142c5b73c;

float FUN_1427c4da0(const uint8_t* text)
{
    uint8_t high = text[1];
    if ((uint8_t)(high - 'A') <= 5)
        high = (uint8_t)(high + 0xC9);
    else if ((uint8_t)(high - 'a') <= 5)
        high = (uint8_t)(high + 0xA9);
    else
        high = (uint8_t)(high + 0xD0);

    uint8_t low = text[0];
    if ((uint8_t)(low - 'A') <= 5)
        low = (uint8_t)(low + 0xC9);
    else if ((uint8_t)(low - 'a') <= 5)
        low = (uint8_t)(low + 0xA9);
    else
        low = (uint8_t)(low + 0xD0);

    int value = ((int8_t)low << 4) + (int8_t)high;
    return (float)value * DAT_142c5b73c;
}
}   // namespace f4m_1427c4da0

// @f4 0x1427c4e00
namespace f4m_1427c4e00 {
// src: RTTI
class NiColor
{
public:
    float r;
    float g;
    float b;
};

extern NiColor DAT_143848c20; // white
extern NiColor DAT_145c0a048; // black

float FUN_1427c4da0(const char* text); // reads one two-digit hex channel as 0..1

// Parses a colour written as "fff", "000" or six hex digits, with an optional leading '#'.
void FUN_1427c4e00(const char* text, NiColor* color)
{
    if (*text == '#')
    {
        ++text;
    }
    if (!_stricmp(text, "fff"))
    {
        *color = DAT_143848c20;
    }
    else if (!_stricmp(text, "000"))
    {
        *color = DAT_145c0a048;
    }
    else
    {
        color->r = FUN_1427c4da0(text);
        color->g = FUN_1427c4da0(text + 2);
        color->b = FUN_1427c4da0(text + 4);
    }
}
}   // namespace f4m_1427c4e00

// @f4 0x1427c4fc0
namespace f4m_1427c4fc0 {
struct JsonValue {
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

extern const char* DAT_1438c4a88;
extern const char* DAT_1438c4758;
extern const char* DAT_1438c4760;
extern const char* DAT_1438c4768;
extern const char* DAT_1438c4770;
extern const char* DAT_1438c4778;
extern const char* DAT_1438c4780;
extern const char* DAT_1438c4a90;
extern const char* DAT_1438c4788;
extern const char* const DAT_1467218d0[];
extern const char* DAT_1438c4790;
extern const char* DAT_1438c4798;
extern const char* DAT_1438c47a0;
extern const char* DAT_1438c4ab0;
extern const char* DAT_1438c47d8;
extern const char* DAT_1438c47e0;
extern const char* DAT_1438c47e8;
extern const char* DAT_1438c4878;
extern const char* DAT_1438c4880;
extern const char* DAT_1438c4898;
extern const char* DAT_1438c4a78;
extern const char* DAT_1438c4ac8;
extern const char* DAT_1438c48d0;
extern const char* DAT_1438c48d8;
extern const char* DAT_1438c48e0;
extern const char* DAT_1438c4ad8;
extern const char* DAT_1438c4920;
extern const char* DAT_1438c4928;
extern const char* DAT_1438c46f0;
extern const char* DAT_1438c4b20;
extern const char* DAT_1438c4a10;

void FUN_1427c4fc0(JsonValue* schema);
JsonValue* FUN_141489d80(JsonValue* value, int32_t type);
JsonValue* FUN_141489a10(JsonValue* destination, const JsonValue* value);
JsonValue* FUN_14148b6d0(JsonValue* value, const char* key);
JsonValue* FUN_14148aae0(JsonValue* destination, JsonValue* value);
void FUN_141491770(JsonValue* value);
void FUN_14148a8b0(JsonValue* value);

JsonValue* FUN_14296f350(JsonValue* property, const char* extension);
JsonValue* FUN_14296f170(JsonValue* property);
JsonValue* FUN_14296f1c0(JsonValue* property);
JsonValue* FUN_14296f300(JsonValue* property);
JsonValue* FUN_14296f030(JsonValue* property, int32_t minimum, int32_t maximum, int32_t step);
JsonValue* FUN_14296ed90(JsonValue* property, float minimum, float maximum, int32_t precision);
JsonValue* FUN_14296fa70(JsonValue* property, float minimum, float maximum, float step, int32_t precision);
JsonValue* FUN_14296fcf0(JsonValue* property, const char* const* choices, uint32_t count);
JsonValue* FUN_14296f0e0(JsonValue* property, const char* label, const char* description);
JsonValue* FUN_14296f580(JsonValue* property, const char* section);

inline void PublishProperty(JsonValue* schema, JsonValue& property, JsonValue& copy,
                            const char* const& key, const JsonValue* configuredProperty)
{
    JsonValue* value = FUN_141489a10(&copy, configuredProperty);
    FUN_14148aae0(FUN_14148b6d0(schema, key), value);
    FUN_141491770(&property);
}

void FUN_1427c4fc0(JsonValue* schema)
{
    JsonValue property;
    JsonValue copy;
    FUN_141489d80(&property, 0);

    PublishProperty(schema, property, copy, DAT_1438c4758,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Tile U", "Whether to tile the U coordinate"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4760,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Tile V", "Whether to tile the V coordinate"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4768,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f1c0(&property),
            "U offset", "U offset"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4770,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f1c0(&property),
            "V offset", "V offset"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4778,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f1c0(&property),
            "U scale", "U scale"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4780,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f1c0(&property),
            "V scale", "V scale"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4788,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f1c0(&property),
            "Alpha Value", "Alpha value"), DAT_1438c4a90));

    PublishProperty(schema, property, copy, DAT_1438c4790,
        FUN_14296f580(FUN_14296f0e0(FUN_14296fcf0(&property, DAT_1467218d0, 4),
            "Blend Mode", "Alpha blend mode"), DAT_1438c4a90));

    PublishProperty(schema, property, copy, DAT_1438c4798,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f030(&property, 0, 255, 3),
            "Alpha Test Ref", "Alpha test reference value"), DAT_1438c4a90));

    PublishProperty(schema, property, copy, DAT_1438c47a0,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Alpha Testing", "Whether to test alpha"), DAT_1438c4a90));

    PublishProperty(schema, property, copy, DAT_1438c47d8,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Z Write", "Whether Z Write is enabled"), DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c47e0,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Z Test", "Whether Z Test is enabled"), DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c47e8,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Screen Space Reflections", "Whether Screen Space Reflections are used"), DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4878,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Decal", "Whether this is a decal"), DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4880,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Two Sided", "Whether this is a two sided material"), DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4898,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Decal No Fade", "Decal no fade"), DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4a78,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Non-occluder", "Whether this material is a nonoccluder"), DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c48d0,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Refraction", "Whether refraction is enabled"), DAT_1438c4ac8));

    PublishProperty(schema, property, copy, DAT_1438c48d8,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Refraction Falloff", "Whether refraction falloff is enabled"), DAT_1438c4ac8));

    PublishProperty(schema, property, copy, DAT_1438c48e0,
        FUN_14296f580(FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.001f, 3),
            "Power", "Refraction power"), DAT_1438c4ac8));

    PublishProperty(schema, property, copy, DAT_1438c4920,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Environment Mapping", "Whether environment mapping is enabled"), DAT_1438c4ad8));

    PublishProperty(schema, property, copy, DAT_1438c4928,
        FUN_14296f580(FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 10.0f, 3), 0.0f, 10.0f, 0.0099999998f, 2),
            "Mask Scale", "Environment mapping mask scale"), DAT_1438c4ad8));

    PublishProperty(schema, property, copy, DAT_1438c46f0,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f350(&property, "dds"),
            "Envmap", "Path to the environment map texture"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4a10,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Color", "Grayscale to palette color"), DAT_1438c4b20));

    FUN_14148a8b0(&property);
}
}   // namespace f4m_1427c4fc0
