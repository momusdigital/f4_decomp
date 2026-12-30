// Functions of bsshader/shaders/BSLightingShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <string.h>
#include <stddef.h>
#include "BSTArray.h"
#include "shared/InstancePool.h"
#include "shared/NiBinaryStream.h"
#include "shared/NiColor.h"
#include "shared/OwnedRef.h"
#include "shared/PoolState.h"
#include "shared/VirtualObject.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/NiColorA.h"
#include "shared/RefObject.h"
#include "shared/RefCounted.h"
#include "fields/BSLightingShaderMaterialFace.h"
#include "fields/BSLightingShaderMaterialMultiLayerParallax.h"
#include "types/NiStream.h"
#include "types/BSLightingShaderMaterialParallaxOcc.h"
#include "types/BSLightingShaderMaterialEnvmap.h"
#include "types/BSLightingShaderMaterialSkinTint.h"
#include "types/BSLightingShaderMaterial.h"
#include "enums/BSCRC32.h"

// @f4 0x142825a00  bsshader/shaders/BSLightingShaderMaterial.cpp:151
namespace ns_BSLightingShaderMaterialBase_ctor {

struct LightingMaterial
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    RefObject* unk48;
    RefObject* unk50;
    RefObject* unk58;
    RefObject* unk60;
    uint64_t unk68;
    uint32_t unk70;
    uint32_t unk74;
    uint64_t unk78;
    uint64_t unk80;
    uint32_t unk88;
    uint32_t unk8c;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
    uint32_t unkb0;
    uint32_t unkb4;
    uint64_t unkb8;
};

extern "C" uint32_t NiColor_WHITE;
extern "C" uint32_t NiColor_WHITE_g;
extern "C" uint32_t NiColor_WHITE_b;
extern "C" RefObject* BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
extern "C" RefObject* BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern "C" RefObject* BSGraphics_gState_pDefaultTextureBlack_m_pObject;
extern "C" char BSLightingShaderMaterialBase_vftable;

// src: PC_PDB_2019 0x142825a00
class BSLightingShaderMaterialBase;
extern "C" void BSShaderMaterial_ctor(void* material);
struct LightingMaterialCtor : LightingMaterial {};

class BSLightingShaderMaterialBase
{
public:
    BSLightingShaderMaterialBase();
};

BSLightingShaderMaterialBase::BSLightingShaderMaterialBase()
{
    LightingMaterial* material = (LightingMaterial*)this;
    BSShaderMaterial_ctor(material);
    material->vtable = &BSLightingShaderMaterialBase_vftable;
    material->unk38 = NiColor_WHITE;
    material->unk3c = NiColor_WHITE_g;
    material->unk40 = NiColor_WHITE_b;

    {
        material->unk48 = BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
        RefObject* value = BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
        if (value)
            _InterlockedIncrement(&value->refCount);
        material->unk48 = value;
    }

    {
        material->unk50 = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
        RefObject* value = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
        if (value)
            _InterlockedIncrement(&value->refCount);
        material->unk50 = value;
    }

    {
        material->unk58 = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
        RefObject* value = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
        if (value)
            _InterlockedIncrement(&value->refCount);
        material->unk58 = value;
    }

    {
        material->unk60 = BSGraphics_gState_pDefaultTextureBlack_m_pObject;
        RefObject* value = BSGraphics_gState_pDefaultTextureBlack_m_pObject;
        if (value)
            _InterlockedIncrement(&value->refCount);
        material->unk60 = value;
    }

    uint32_t* clampMode = &material->unk70;
    material->unk68 = 0;
    *clampMode = 3;
    material->unk78 = 0;
    material->unk88 = 0;
    material->unkac = 0;
    material->unkb0 = 0;
    material->unkb4 = 0;

    LightingMaterial* result = material;
    material->unk80 = 0x3f800000;
    material->unk8c = 0x3f800000;
    material->unk90 = 0x40a00000;
    material->unk94 = 0xbf800000;
    material->unk98 = 0xbf800000;
    material->unk9c = 0xbf800000;
    material->unka0 = 0xbf800000;
    material->unka4 = 0xbf800000;
    material->unka8 = 0xbf800000;
    material->unkb8 = 0x3f800000;
}
}   // namespace ns_BSLightingShaderMaterialBase_ctor

// @f4 0x142825b50  bsshader/shaders/BSLightingShaderMaterial.cpp:158
namespace ns_BSLightingShaderMaterialBase_dtor {
struct BSLightingShaderMaterialBase;
struct NiTexture;
struct NiRefObject;
struct Object4;
struct Object5;
struct BSTextureSet;
struct Object7;

struct BSLightingShaderMaterialBase
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    NiTexture* spDiffuseTexture; // +0x48
    NiRefObject* spNormalTexture; // +0x50
    Object4* spRimSoftLightingTexture; // +0x58
    Object5* spSmoothnessSpecMaskTexture; // +0x60
    Object7* spLookupTexture; // +0x68
    uint8_t pad70[0x8];
    BSTextureSet* spTextureSet; // +0x78
};

struct NiTexture
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct BSTextureSet
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object7
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char BSLightingShaderMaterialBase_vftable[];
void BSShaderMaterial_dtor(void*);

void BSLightingShaderMaterialBase_dtor(BSLightingShaderMaterialBase* apArg1)
{
    apArg1->m0 = BSLightingShaderMaterialBase_vftable;
    if (apArg1->spDiffuseTexture != 0)
    {
        NiTexture* value = apArg1->spDiffuseTexture;
        apArg1->spDiffuseTexture = 0;
        long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apArg1->spNormalTexture != 0)
    {
        NiRefObject* value3 = apArg1->spNormalTexture;
        apArg1->spNormalTexture = 0;
        if (_InterlockedDecrement((long*)&value3->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
    if (apArg1->spRimSoftLightingTexture != 0)
    {
        Object4* value5 = apArg1->spRimSoftLightingTexture;
        apArg1->spRimSoftLightingTexture = 0;
        if (_InterlockedDecrement((long*)&value5->m_uiRefCount) == 0)
        {
            value5->DeleteThis();
        }
    }
    if (apArg1->spSmoothnessSpecMaskTexture != 0)
    {
        Object5* value7 = apArg1->spSmoothnessSpecMaskTexture;
        apArg1->spSmoothnessSpecMaskTexture = 0;
        if (_InterlockedDecrement((long*)&value7->m_uiRefCount) == 0)
        {
            value7->DeleteThis();
        }
    }
    if (apArg1->spTextureSet != 0)
    {
        BSTextureSet* value9 = apArg1->spTextureSet;
        if (_InterlockedDecrement((long*)&apArg1->spTextureSet->m_uiRefCount) == 0)
        {
            value9->DeleteThis();
        }
    }
    if (apArg1->spLookupTexture != 0)
    {
        Object7* value11 = apArg1->spLookupTexture;
        if (_InterlockedDecrement((long*)&apArg1->spLookupTexture->m_uiRefCount) == 0)
        {
            value11->DeleteThis();
        }
    }
    if (apArg1->spSmoothnessSpecMaskTexture != 0)
    {
        Object5* value13 = apArg1->spSmoothnessSpecMaskTexture;
        if (_InterlockedDecrement((long*)&apArg1->spSmoothnessSpecMaskTexture->m_uiRefCount) == 0)
        {
            value13->DeleteThis();
        }
    }
    if (apArg1->spRimSoftLightingTexture != 0)
    {
        Object4* value15 = apArg1->spRimSoftLightingTexture;
        if (_InterlockedDecrement((long*)&apArg1->spRimSoftLightingTexture->m_uiRefCount) == 0)
        {
            value15->DeleteThis();
        }
    }
    if (apArg1->spNormalTexture != 0)
    {
        NiRefObject* value17 = apArg1->spNormalTexture;
        if (_InterlockedDecrement((long*)&apArg1->spNormalTexture->m_uiRefCount) == 0)
        {
            value17->DeleteThis();
        }
    }
    if (apArg1->spDiffuseTexture != 0)
    {
        NiTexture* value19 = apArg1->spDiffuseTexture;
        if (_InterlockedDecrement((long*)&apArg1->spDiffuseTexture->m_uiRefCount) == 0)
        {
            value19->DeleteThis();
        }
    }
    BSShaderMaterial_dtor(apArg1);
}
}   // namespace ns_BSLightingShaderMaterialBase_dtor

// @f4 0x142825c70  bsshader/shaders/BSLightingShaderMaterial.cpp:185
namespace ns_BSLightingShaderMaterialBase_CopyMembers {
// Copies a lighting material's members from another: the shader material's members, the five textures, the texture
// clamp mode and the texture set, then the material values, the wetness control values, the specular colour and the
// lighting values.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// src: RTTI (NiTexture, BSTextureSet)
class NiTexture : public NiRefObject
{
};

class BSTextureSet : public NiRefObject
{
};

// src: RTTI (BSShaderMaterial)
class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();

    void CopyMembers(const BSShaderMaterial* source);   // BSShaderMaterial::CopyMembers (src: PDB 1.10.155)

    uint8_t unknown008[0x30];
};

// src: RTTI (BSLightingShaderMaterialBase); the members as F4SE 0.6.23 NiMaterials.h names them.
class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    void CopyMembers(const BSShaderMaterial* source);

    NiColor kSpecularColor;                        // 38
    uint8_t unknown044[0x4];
    NiPointer<NiTexture> spDiffuseTexture;         // 48
    NiPointer<NiTexture> spNormalTexture;          // 50
    NiPointer<NiTexture> spRimSoftLightingTexture; // 58
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;  // 60
    NiPointer<NiTexture> spLookupTexture;          // 68
    uint32_t eTextureClampMode;                    // 70
    uint8_t unknown074[0x4];
    NiPointer<BSTextureSet> spTextureSet;          // 78
    float fMaterialAlpha;                          // 80
    float fRefractionPower;                        // 84
    float fSmoothness;                             // 88
    float fSpecularColorScale;                     // 8C
    float fFresnelPower;                           // 90
    float fWetnessControl_SpecScale;               // 94
    float fWetnessControl_SpecPowerScale;          // 98
    float fWetnessControl_SpecMin;                 // 9C
    float fWetnessControl_EnvMapScale;             // A0
    float fWetnessControl_FresnelPower;            // A4
    float fWetnessControl_Metalness;               // A8
    float fSubsurfaceLightRolloff;                 // AC
    float fRimLightPower;                          // B0
    float fBackLightPower;                         // B4
    float fLookupScale;                            // B8
    uint8_t unknown0BC[0x4];
};

// src: PDB 1.10.155 (function name)
void BSLightingShaderMaterialBase::CopyMembers(const BSShaderMaterial* apSource)
{
    BSShaderMaterial::CopyMembers(apSource);
    const BSLightingShaderMaterialBase* other = static_cast<const BSLightingShaderMaterialBase*>(apSource);
    spDiffuseTexture = other->spDiffuseTexture;
    spNormalTexture = other->spNormalTexture;
    spRimSoftLightingTexture = other->spRimSoftLightingTexture;
    spSmoothnessSpecMaskTexture = other->spSmoothnessSpecMaskTexture;
    spLookupTexture = other->spLookupTexture;
    eTextureClampMode = other->eTextureClampMode;
    spTextureSet = other->spTextureSet;
    fMaterialAlpha = other->fMaterialAlpha;
    fSmoothness = other->fSmoothness;
    fFresnelPower = other->fFresnelPower;
    fWetnessControl_SpecScale = other->fWetnessControl_SpecScale;
    fWetnessControl_SpecPowerScale = other->fWetnessControl_SpecPowerScale;
    fWetnessControl_SpecMin = other->fWetnessControl_SpecMin;
    fWetnessControl_EnvMapScale = other->fWetnessControl_EnvMapScale;
    fWetnessControl_FresnelPower = other->fWetnessControl_FresnelPower;
    fWetnessControl_Metalness = other->fWetnessControl_Metalness;
    kSpecularColor = other->kSpecularColor;
    fSpecularColorScale = other->fSpecularColorScale;
    fRefractionPower = other->fRefractionPower;
    fSubsurfaceLightRolloff = other->fSubsurfaceLightRolloff;
    fRimLightPower = other->fRimLightPower;
    fBackLightPower = other->fBackLightPower;
    fLookupScale = other->fLookupScale;
}
}   // namespace ns_BSLightingShaderMaterialBase_CopyMembers

// @f4 0x142825e70  bsshader/shaders/BSLightingShaderMaterial.cpp:360
namespace ns_BSLightingShaderMaterialBase_ComputeCRC32 {
struct BSTextureSet;
struct TextureSetMethods {
    void* precedingMethods[41];
    const char* (*getPath)(const BSTextureSet*, uint32_t);
};
struct BSTextureSet { TextureSetMethods* methods; };
struct NiColor { float red, green, blue; };
struct BSLightingShaderMaterial {
    unsigned char materialBase[0x38];
    NiColor specular;
    void* loadedTextures[5];
    uint32_t textureFlags;
    BSTextureSet* textureSet;
    float alpha;
    float refractionPower;
    float smoothness;
    float specularMultiplier;
    float fresnelPower;
    float wetSpecularScale;
    float wetSpecularPower;
    float wetSpecularMinimum;
    float wetEnvironmentScale;
    float wetFresnelPower;
    float wetMetalness;
    float subsurfaceScale;
    float rimPower;
    float backLightPower;
    float grayscaleScale;
};
uint32_t BSShaderMaterial_ComputeCRC32(const BSLightingShaderMaterial*, uint32_t, bool);
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t*, const char*, uint32_t, uint32_t);
void BSCRC32_GenerateCRC(uint32_t*, const void*, uint32_t, uint32_t);

inline uint32_t Quantize(float value) {
    int32_t integral = static_cast<int32_t>(value);
    return static_cast<uint32_t>(static_cast<float>(integral + (value - integral >= 0.5f)));
}

inline void HashPath(uint32_t& hash, const BSTextureSet* textures, uint32_t slot) {
    const char* name = textures->methods->getPath(textures, slot);
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, name, BSCRC32::FORCE_CASE_UPPER, hash);
}

uint32_t BSLightingShaderMaterialBase_ComputeCRC32(const BSLightingShaderMaterial* material, uint32_t auiUnique, bool ignoreGrayscale) {
    uint32_t hash = BSShaderMaterial_ComputeCRC32(material, auiUnique, ignoreGrayscale);
    if (material->textureSet) {
        HashPath(hash, material->textureSet, 0);
        HashPath(hash, material->textureSet, 1);
        HashPath(hash, material->textureSet, 2);
        HashPath(hash, material->textureSet, 7);
        HashPath(hash, material->textureSet, 3);
    }
    uint32_t db[19];
    db[0] = material->textureFlags;
    db[1] = Quantize(material->alpha * 100.0f);
    db[2] = Quantize(material->smoothness);
    db[3] = Quantize(material->fresnelPower);
    db[4] = Quantize(material->wetSpecularScale * 100.0f);
    db[5] = Quantize(material->wetSpecularPower);
    db[6] = Quantize(material->wetSpecularMinimum * 100.0f);
    db[7] = Quantize(material->wetEnvironmentScale);
    db[8] = Quantize(material->wetFresnelPower * 100.0f);
    db[9] = Quantize(material->wetMetalness * 100.0f);
    db[10] = Quantize(material->specular.red * 100.0f);
    db[11] = Quantize(material->specular.green * 100.0f);
    db[12] = Quantize(material->specular.blue * 100.0f);
    db[13] = Quantize(material->specularMultiplier * 100.0f);
    db[14] = Quantize(material->refractionPower * 100.0f);
    db[15] = Quantize(material->subsurfaceScale * 100.0f);
    db[16] = Quantize(material->rimPower);
    db[17] = Quantize(material->backLightPower);
    if (ignoreGrayscale)
        db[18] = 0;
    else
        db[18] = Quantize(material->grayscaleScale * 100.0f);
    uint32_t result;
    BSCRC32_GenerateCRC(&result, db, sizeof(db), hash);
    return result;
}
}   // namespace ns_BSLightingShaderMaterialBase_ComputeCRC32

// @f4 0x142826340  bsshader/shaders/BSLightingShaderMaterial.cpp:175
namespace ns_BSLightingShaderMaterialBase_GetDefault {
extern void* BSLightingShaderMaterialBase_pLightingDefault;

void* BSLightingShaderMaterialBase_GetDefault()
{
    return BSLightingShaderMaterialBase_pLightingDefault;
}
}   // namespace ns_BSLightingShaderMaterialBase_GetDefault

// @f4 0x1428266e0  bsshader/shaders/BSLightingShaderMaterial.cpp:827
namespace ns_BSLightingShaderMaterialBase_ClearTextures {
// One reference-counted object: vtable at +0x00 (slot 1 is DeleteThis), refcount at +0x08.
class NiRefObject {
public:
    virtual ~NiRefObject() {}
    virtual void DeleteThis() {}

    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount() {
        long refCount = _InterlockedDecrement(&m_uiRefCount);
        if (refCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;  // +0x08
};

// Owns one reference to a RefObject; assigning null releases the old object.
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* rhs) {
        if (m_pObject != rhs) {
            if (rhs) rhs->IncRefCount();
            T* old = m_pObject;
            m_pObject = rhs;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BSLightingShaderMaterial {
public:
    char m_unk00[0x48];
    BSTSmartPointer<NiRefObject> m_diffuseTexture;      // +0x48
    BSTSmartPointer<NiRefObject> m_normalTexture;       // +0x50
    BSTSmartPointer<NiRefObject> m_specularTexture;     // +0x58
    BSTSmartPointer<NiRefObject> m_environmentTexture;  // +0x60
};

// src: RTTI (BSLightingShaderMaterial, virtual function slot 10)
void BSLightingShaderMaterialBase_ClearTextures(BSLightingShaderMaterial* self) {
    self->m_diffuseTexture = 0;
    self->m_normalTexture = 0;
    self->m_specularTexture = 0;
    self->m_environmentTexture = 0;
}
}   // namespace ns_BSLightingShaderMaterialBase_ClearTextures

// @f4 0x142826770  bsshader/shaders/BSLightingShaderMaterial.cpp:846
namespace ns_BSLightingShaderMaterialBase_GetTextures {
struct MaterialTexture;

struct BSLightingShaderMaterial {
    char unknown[0x48];
    MaterialTexture* textures[4];

    uint32_t BSLightingShaderMaterialBase_GetTextures(MaterialTexture** output) const;
};

uint32_t BSLightingShaderMaterial::BSLightingShaderMaterialBase_GetTextures(MaterialTexture** apTextures) const
{
    uint32_t count = 0;
    for (unsigned i = 0; i < 4; ++i) {
        if (textures[i]) {
            apTextures[count++] = textures[i];
        }
    }
    return count;
}
}   // namespace ns_BSLightingShaderMaterialBase_GetTextures

// @f4 0x1428267d0  bsshader/shaders/BSLightingShaderMaterial.cpp:876
namespace ns_BSLightingShaderMaterialBase_SaveBinary {
struct NiBinaryStream {
    struct Methods {
        void* unknown[6];
        size_t (*write)(NiBinaryStream*, const void*, size_t);
    };

    const Methods* methods;
    size_t m_uiAbsoluteCurrentPos;

    template<class T>
    void Write(const T& value) {
        m_uiAbsoluteCurrentPos += methods->write(this, &value, sizeof(value));
    }
};

struct NiStream {
    uint8_t unknown00[0x3a0];
    NiBinaryStream* output;
};

void NiColor_SaveBinary(const float components[3], NiStream& stream);

struct BSLightingShaderMaterial {
    uint8_t unknown00[0x38];
    float specularColor[3];
    uint8_t unknown44[0x2c];
    uint32_t textureClampMode;
    uint8_t unknown74[0xc];
    float materialAlpha;
    float refractionPower;
    float smoothness;
    float specularColorScale;
    float fresnelPower;
    float wetSpecularScale;
    float wetSpecularPowerScale;
    float wetSpecularMinimum;
    float wetEnvironmentMapScale;
    float wetFresnelPower;
    float wetMetalness;
    float subSurfaceLightRolloff;
    float rimLightPower;
    float backLightPower;
    float lookupScale;

    void SaveBinary(NiStream& stream);
};

// src: BSLightingShaderMaterial RTTI for the owner, CommonLibF4 BSShaderMaterial.h for the method and material field order.
void BSLightingShaderMaterial::SaveBinary(NiStream& kStream) {
    kStream.output->Write(textureClampMode);
    kStream.output->Write(materialAlpha);
    kStream.output->Write(refractionPower);
    kStream.output->Write(smoothness);
    NiColor_SaveBinary(specularColor, kStream);
    kStream.output->Write(specularColorScale);
    kStream.output->Write(subSurfaceLightRolloff);
    float frim_unused = FLT_MAX;
    kStream.output->Write(frim_unused);
    kStream.output->Write(backLightPower);
    kStream.output->Write(lookupScale);
    kStream.output->Write(fresnelPower);
    kStream.output->Write(wetSpecularScale);
    kStream.output->Write(wetSpecularPowerScale);
    kStream.output->Write(wetSpecularMinimum);
    kStream.output->Write(wetEnvironmentMapScale);
    kStream.output->Write(wetFresnelPower);
    kStream.output->Write(wetMetalness);
}
}   // namespace ns_BSLightingShaderMaterialBase_SaveBinary

// @f4 0x142826c90  bsshader/shaders/BSLightingShaderMaterial.cpp:342
int BSLightingShaderMaterialBase_GetFeature()
{
    return 0;
}

// @f4 0x142826ca0  bsshader/shaders/BSLightingShaderMaterial.cpp:350
int BSLightingShaderMaterialBase_GetType(void* self) { return 2; }

// @f4 0x142827270  bsshader/shaders/BSLightingShaderMaterial.cpp:750
namespace ns_BSLightingShaderMaterialBase_OnPrefetchTextures {
class BSLightingShaderMaterialBase;
class BSTextureSet;
extern char BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures[];
void* BSTextureSet_AttemptPrefetch(void* a, void* b, void* table, uint32_t count, uint32_t flags);

// Calls BSTextureSet_AttemptPrefetch for the third argument with the 5-entry table at 0x1430967d8.
void* BSLightingShaderMaterialBase_OnPrefetchTextures(void* unused1, void* apOutHandles, void* apTextureSet)
{
    return BSTextureSet_AttemptPrefetch(apTextureSet, apOutHandles, BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures, 5, 0);
}
}   // namespace ns_BSLightingShaderMaterialBase_OnPrefetchTextures

// @f4 0x1428272a0  bsshader/shaders/BSLightingShaderMaterial.cpp:700
namespace ns_BSLightingShaderMaterialBase_OnLoadTextureSet {
void BSLightingShaderMaterialBase_LoadBaseTextures();

void BSLightingShaderMaterialBase_OnLoadTextureSet(void)
{
    BSLightingShaderMaterialBase_LoadBaseTextures();
    return;
}
}   // namespace ns_BSLightingShaderMaterialBase_OnLoadTextureSet

// @f4 0x1428272b0  bsshader/shaders/BSLightingShaderMaterial.cpp:707
namespace ns_BSLightingShaderMaterialBase_OnLoadTextureSet_BSResource {
void BSLightingShaderMaterialBase_LoadBaseTextures_BSResource();

void BSLightingShaderMaterialBase_OnLoadTextureSet_BSResource(void)
{
    BSLightingShaderMaterialBase_LoadBaseTextures_BSResource();
    return;
}
}   // namespace ns_BSLightingShaderMaterialBase_OnLoadTextureSet_BSResource

// @f4 0x1428272c0  bsshader/shaders/BSLightingShaderMaterial.cpp:288
namespace ns_BSLightingShaderMaterialBase_DoReceiveValuesFromRootMaterial {
class BSLightingShaderMaterial;

void BSLightingShaderMaterialBase_DoReceiveValuesFromRootMaterial(BSLightingShaderMaterial*)
{
}
}   // namespace ns_BSLightingShaderMaterialBase_DoReceiveValuesFromRootMaterial

// @f4 0x1428272d0  bsshader/shaders/BSLightingShaderMaterial.cpp:283
void BSLightingShaderMaterialBase_IsBaseCopy();

void BSLightingShaderMaterialBase_DoIsCopy(void)
{
    BSLightingShaderMaterialBase_IsBaseCopy();
    return;
}

// @f4 0x142827390  bsshader/shaders/BSLightingShaderMaterial.cpp:966
int BSLightingShaderMaterial_GetFeature()
{
    return 0;
}

// @f4 0x1428273a0  bsshader/shaders/BSLightingShaderMaterial.cpp:975
namespace ns_BSLightingShaderMaterial_CreateDefault {
class BSLightingShaderMaterialBase;
void BSLightingShaderMaterialBase_ctor(BSLightingShaderMaterialBase* material) throw();
void BSLightingShaderMaterialBase_dtor(BSLightingShaderMaterialBase* material) throw();

// The common part of the lighting shader materials.  src: modding community (base class name)
// Its own constructor and destructor are out of line in the game; here they are the two calls.
class __declspec(novtable) BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialBase() throw() { BSLightingShaderMaterialBase_ctor(this); }
    ~BSLightingShaderMaterialBase() throw() { BSLightingShaderMaterialBase_dtor(this); }

    virtual void Unknown0();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spDiffuseTexture_m_pObject;
    uint64_t spNormalTexture_m_pObject;
    uint64_t spRimSoftLightingTexture_m_pObject;
    uint64_t spSmoothnessSpecMaskTexture_m_pObject;
    uint64_t spLookupTexture_m_pObject;
    uint64_t unk70;
    uint64_t spTextureSet_m_pObject;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
};

// The default lighting shader material.  src: RTTI
class BSLightingShaderMaterial : public BSLightingShaderMaterialBase {
public:
    virtual void Unknown0();
};

struct MaterialDatabase {
    BSLightingShaderMaterialBase* BSMaterialManager_RegisterMaterial(BSLightingShaderMaterialBase* prototype, bool unknown1,
                                                bool unknown2) throw();
};

extern MaterialDatabase* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
extern BSLightingShaderMaterialBase* BSLightingShaderMaterialBase_pLightingDefault;

// Creates the shared default lighting material on first use, from a freshly built prototype.
void BSLightingShaderMaterial_CreateDefault()
{
    if (!BSLightingShaderMaterialBase_pLightingDefault) {
        BSLightingShaderMaterial def;
        BSLightingShaderMaterialBase_pLightingDefault = BSTSingletonSDMBase_pinstanceS_BSMaterialManager->BSMaterialManager_RegisterMaterial(&def, false, false);
    }
}
}   // namespace ns_BSLightingShaderMaterial_CreateDefault

// @f4 0x142827400  bsshader/shaders/BSLightingShaderMaterial.cpp:988

struct Registry;
struct Registration;

extern Registry* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
extern Registration* BSLightingShaderMaterialBase_pLightingDefault;

void BSMaterialManager_UnregisterMaterial(Registry* registry, Registration* registration);

void BSLightingShaderMaterial::DestroyDefault()
{
    BSMaterialManager_UnregisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, BSLightingShaderMaterialBase_pLightingDefault);
    BSLightingShaderMaterialBase_pLightingDefault = 0;
}


// @f4 0x142827430  bsshader/shaders/BSLightingShaderMaterial.cpp:1017
namespace ns_BSLightingShaderMaterialEnvmap_ctor {

struct BSLightingShaderMaterialEnvmap {
    void* vtable;
    char unk08[0xb8];
    RefCounted* spEnvTexture;
    RefCounted* spEnvMaskTexture;
    float fEnvmapScale;
    uint8_t bUseScreenSpaceReflections;
    uint8_t bWetnessControl_UseScreenSpaceReflections;
};

extern char BSLightingShaderMaterialEnvmap_vftable;
extern RefCounted* BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
extern RefCounted* BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;

void BSLightingShaderMaterialBase_ctor(void* self);

BSLightingShaderMaterialEnvmap* BSLightingShaderMaterialEnvmap_ctor(BSLightingShaderMaterialEnvmap* self)
{
    BSLightingShaderMaterialBase_ctor(self);
    self->vtable = &BSLightingShaderMaterialEnvmap_vftable;

    self->spEnvTexture = BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
    RefCounted* first = BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
    if (first)
        _InterlockedIncrement(&first->refCount);
    self->spEnvTexture = first;

    self->spEnvMaskTexture = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
    RefCounted* second = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
    if (second)
        _InterlockedIncrement(&second->refCount);
    self->spEnvMaskTexture = second;

    self->fEnvmapScale = 1.0f;
    self->bUseScreenSpaceReflections = 0x0; self->bWetnessControl_UseScreenSpaceReflections = 0x0;
    return self;
}
}   // namespace ns_BSLightingShaderMaterialEnvmap_ctor

// @f4 0x1428274c0  bsshader/shaders/BSLightingShaderMaterial.cpp:1151
namespace ns_BSLightingShaderMaterialEnvmap_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialEnvmap@@6B@ at BSLightingShaderMaterialEnvmap_vftable, the vtable this teardown installs).
extern void* BSLightingShaderMaterialEnvmap_vftable;

// A BSLightingShaderMaterialEnvmap: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then two
// counted texture pointers at +0xc0 and +0xc8.
struct BSLightingShaderMaterialEnvmap : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8

	void BSLightingShaderMaterialEnvmap_dtor();
	void BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointers at +0xc0 and +0xc8 to null, runs
// the two pointers' destructors last to first, then the base part's teardown.
void BSLightingShaderMaterialEnvmap::BSLightingShaderMaterialEnvmap_dtor()
{
	m_unk00 = &BSLightingShaderMaterialEnvmap_vftable;
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectC8.Release();
	m_objectC0.Release();
	BSLightingShaderMaterialBase_dtor();
}
}   // namespace ns_BSLightingShaderMaterialEnvmap_dtor

// @f4 0x142827570  bsshader/shaders/BSLightingShaderMaterial.cpp:1025
namespace ns_BSLightingShaderMaterialEnvmap_Create {
// Create: BSLightingShaderMaterialEnvmap, virtual function slot 1 (Create): allocates a
// new envmap material from the small-block pool and constructs it.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, unsigned long long a_size, unsigned int a_alignment, bool a_aligned);

class BSLightingShaderMaterialEnvmap
{
public:
    virtual void Unk_00();
    virtual BSLightingShaderMaterialEnvmap* Create();

    BSLightingShaderMaterialEnvmap* BSLightingShaderMaterialEnvmap_ctor();
};

BSLightingShaderMaterialEnvmap* BSLightingShaderMaterialEnvmap::Create()
{
    if (MemoryManager_Instance_uiinitFence.state != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd8, 0, false);
    if (memory) {
        return static_cast<BSLightingShaderMaterialEnvmap*>(memory)->BSLightingShaderMaterialEnvmap_ctor();
    }
    return 0;
}
}   // namespace ns_BSLightingShaderMaterialEnvmap_Create

// @f4 0x1428275d0  bsshader/shaders/BSLightingShaderMaterial.cpp:1035
namespace ns_BSLightingShaderMaterialEnvmap_CopyMembers {
// Copies an envmap material's members from another: its base material's members, then the two envmap textures,
// the envmap scale and the two screen-space reflection flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// src: RTTI (NiTexture)
class NiTexture : public NiRefObject
{
};

class BSShaderMaterial;

class BSLightingShaderMaterialBase
{
public:
    void CopyMembers(BSShaderMaterial* source);   // BSLightingShaderMaterialBase::CopyMembers

    unsigned char unknown000[0xC0];
};

// src: RTTI (BSLightingShaderMaterialEnvmap); the members as F4SE 0.6.23 NiMaterials.h names them.
class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase
{
public:
    void CopyMembers(BSShaderMaterial* source);

    NiPointer<NiTexture> spEnvTexture;                     // C0
    NiPointer<NiTexture> spEnvMaskTexture;                 // C8
    float fEnvmapScale;                                    // D0
    bool bUseScreenSpaceReflections;                       // D4
    bool bWetnessControl_UseScreenSpaceReflections;        // D5
};

void BSLightingShaderMaterialEnvmap::CopyMembers(BSShaderMaterial* apSource)
{
    BSLightingShaderMaterialBase::CopyMembers(apSource);
    BSLightingShaderMaterialEnvmap* other = reinterpret_cast<BSLightingShaderMaterialEnvmap*>(apSource);
    spEnvTexture = other->spEnvTexture;
    spEnvMaskTexture = other->spEnvMaskTexture;
    fEnvmapScale = other->fEnvmapScale;
    bUseScreenSpaceReflections = other->bUseScreenSpaceReflections;
    bWetnessControl_UseScreenSpaceReflections = other->bWetnessControl_UseScreenSpaceReflections;
}
}   // namespace ns_BSLightingShaderMaterialEnvmap_CopyMembers

// @f4 0x142827690  bsshader/shaders/BSLightingShaderMaterial.cpp:1101
namespace ns_BSLightingShaderMaterialEnvmap_ComputeCRC32 {
// src: reasoned (a texture: its name from slot 41)
class BSTextureSet
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual const char* GetName(uint32_t kind); // slot 41
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* crc, const char* text, uint32_t flags, uint32_t seed); // CRC-32 of a string
void BSCRC32_GenerateCRC_2(uint32_t* crc, uint32_t value, uint32_t seed);                  // CRC-32 of a dword

// src: RTTI
class BSLightingShaderMaterialEnvmap
{
public:
    uint32_t ComputeCRC32(void* unused0, void* unused1);
    uint32_t BSLightingShaderMaterialBase_ComputeCRC32(); // the base material's CRC

    uint8_t            unk00[0x78];
    BSTextureSet* envTexture; // 0x78
    uint8_t            unk80[0x50];
    uint32_t           envMapScale; // 0xD0, the float's bits
};

// Virtual slot 3: the material's CRC (base, environment texture name, environment map scale).
uint32_t BSLightingShaderMaterialEnvmap::ComputeCRC32(void* auiUnique, void* aCombining)
{
    uint32_t CRC = BSLightingShaderMaterialBase_ComputeCRC32();
    if (envTexture)
        BSCRC32_GenerateCRC_char_ForceCaseMode(&CRC, envTexture->GetName(4), 2, CRC);
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, envMapScale, CRC);
    return result;
}
}   // namespace ns_BSLightingShaderMaterialEnvmap_ComputeCRC32

// @f4 0x142827700  bsshader/shaders/BSLightingShaderMaterial.cpp:1161
namespace ns_BSLightingShaderMaterialEnvmap_ClearTextures {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// A derived part with two counted pointers at +0xc0 and +0xc8; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct BSLightingShaderMaterialEnvmap : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialEnvmap_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets each counted pointer at +0xc0 and +0xc8 to null,
// releasing what it held (store before release).
void BSLightingShaderMaterialEnvmap::BSLightingShaderMaterialEnvmap_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	m_objectC0 = 0;
	m_objectC8 = 0;
}
}   // namespace ns_BSLightingShaderMaterialEnvmap_ClearTextures

// @f4 0x142827770  bsshader/shaders/BSLightingShaderMaterial.cpp:1175
namespace ns_BSLightingShaderMaterialEnvmap_GetTextures {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class NiTexture;
class BSTextureSet;
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    NiTexture* spLookupTexture_m_pObject;
    void* unk70;
    BSTextureSet* spTextureSet_m_pObject;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialEnvmap@@)
class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* envmapTexture;  // C0
    NiSourceTexture* envmapMaskTexture;  // C8
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the environment map and its mask, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialEnvmap* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->envmapTexture) {
        textures[count++] = material->envmapTexture;
    }
    if (material->envmapMaskTexture) {
        textures[count++] = material->envmapMaskTexture;
    }
    return count;
}
}   // namespace ns_BSLightingShaderMaterialEnvmap_GetTextures

// @f4 0x142827800  bsshader/shaders/BSLightingShaderMaterial.cpp:1193
int BSLightingShaderMaterialEnvmap_GetFeature(void* self) { return 1; }

// @f4 0x142827810  bsshader/shaders/BSLightingShaderMaterial.cpp:1203
namespace ns_BSLightingShaderMaterialEnvmap_SaveBinary {
struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Write(const void* data, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream {
    uint8_t unk000[0x3a0];
    NiBinaryStream* m_pkOstr;
};


void BSLightingShaderMaterialBase_SaveBinary(BSLightingShaderMaterialEnvmap* object, NiStream* context);

// Saves the base part, then the value and the two flags.
void BSLightingShaderMaterialEnvmap_SaveBinary(BSLightingShaderMaterialEnvmap* object, NiStream& kStream)
{
    BSLightingShaderMaterialBase_SaveBinary(object, &kStream);

    NiBinaryStream* stream = kStream.m_pkOstr;
    stream->m_uiAbsoluteCurrentPos += stream->Write(&object->fEnvmapScale, 4);
    stream = kStream.m_pkOstr;
    stream->m_uiAbsoluteCurrentPos += stream->Write(&object->bUseScreenSpaceReflections, 1);
    stream = kStream.m_pkOstr;
    stream->m_uiAbsoluteCurrentPos += stream->Write(&object->bWetnessControl_UseScreenSpaceReflections, 1);
}
}   // namespace ns_BSLightingShaderMaterialEnvmap_SaveBinary

// @f4 0x1428278b0  bsshader/shaders/BSLightingShaderMaterial.cpp:1219
namespace ns_BSLightingShaderMaterialEnvmap_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Seek(); virtual void GetPosition(); virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);   // slot 5

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: the file version at +8, its input stream at +0x398)
struct NiStream {
    uint8_t unk000[8];
    uint32_t m_BSStreamHeader_uiVersion;              // 08
    uint8_t unk00C[0x38c];
    NiBinaryStream* m_pkIstr;     // 398
};

// src: modding community (NiStreamLoadBinary, inlined)
template <class T>
inline void EnvmapLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}


void BSLightingShaderMaterialBase_LoadBinary(BSLightingShaderMaterialEnvmap* material, NiStream& stream);   // the base material's load

// src: RTTI (slot 13 of BSLightingShaderMaterialEnvmap's vtable); the function's name is not known. Loads the base
// material and the envmap scale, then (from stream version 0x7D) the two flags at +0xD4 and +0xD5.
void BSLightingShaderMaterialEnvmap_LoadBinary(BSLightingShaderMaterialEnvmap* material, NiStream& kStream)
{
    BSLightingShaderMaterialBase_LoadBinary(material, kStream);
    EnvmapLoadBinary(kStream, material->fEnvmapScale);
    if (kStream.m_BSStreamHeader_uiVersion >= 0x7d) {
        EnvmapLoadBinary(kStream, material->bUseScreenSpaceReflections);
        EnvmapLoadBinary(kStream, material->bWetnessControl_UseScreenSpaceReflections);
    }
}
}   // namespace ns_BSLightingShaderMaterialEnvmap_LoadBinary

// @f4 0x142827950  bsshader/shaders/BSLightingShaderMaterial.cpp:1114
namespace ns_BSLightingShaderMaterialEnvmap_OnPrefetchTextures {
class BSLightingShaderMaterialEnvmap;
class BSTextureSet;
extern unsigned char BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures[];
extern unsigned char ctextures_BSLightingShaderMaterial[];

void BSTextureSet_AttemptPrefetch(void* object, void* target, unsigned char* name, uint32_t index, uint32_t flags);

void BSLightingShaderMaterialEnvmap_OnPrefetchTextures(void* object, void* apOutHandles, void* apTextureSet)
{
    BSTextureSet_AttemptPrefetch(apTextureSet, apOutHandles, BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures, 5, 0);
    BSTextureSet_AttemptPrefetch(apTextureSet, apOutHandles, ctextures_BSLightingShaderMaterial, 1, 0);
}
}   // namespace ns_BSLightingShaderMaterialEnvmap_OnPrefetchTextures

// @f4 0x1428279b0  bsshader/shaders/BSLightingShaderMaterial.cpp:1126
namespace ns_BSLightingShaderMaterialEnvmap_OnLoadTextureSet {
// src: PC_PDB_2019 0x1428279b0

class BSTextureSet;

class NiTexture {
public:
    void** m_vtable;
    volatile long m_refCount;
};

template <class T> class NiPointer {
public:
    T* p;
    NiPointer() throw() : p(0) {}
    NiPointer& operator=(T* v) throw()
    {
        T* old = p;
        if (old != v) {
            if (v) _InterlockedIncrement(&v->m_refCount);
            p = v;
            if (old) {
                long remaining = _InterlockedDecrement(&old->m_refCount);
                if (remaining == 0)
                    ((void (*)(T*))old->m_vtable[1])(old);
            }
        }
        return *this;
    }
    NiPointer& operator=(int v) throw() { return operator=((T*)v); }
    operator T*() const throw() { return p; }
};

class BSLightingShaderMaterialBase {
protected:
    virtual void OnLoadTextureSet(BSTextureSet const* apTextureSet);
    void LoadBaseTextures(BSTextureSet const* apTextureSet);
};

extern "C" {
    extern NiTexture* BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
    extern NiTexture* BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
    extern NiTexture* BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
}

class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase {
    char pad0[0xb8];
    NiPointer<NiTexture> spEnvTexture;
    NiPointer<NiTexture> spEnvMaskTexture;
public:
    void OnLoadTextureSet(BSTextureSet const* apTextureSet);
};

void BSLightingShaderMaterialEnvmap::OnLoadTextureSet(BSTextureSet const* apTextureSet)
{
    BSLightingShaderMaterialBase::LoadBaseTextures(apTextureSet);
    void** vt = *(void***)apTextureSet;
    ((void (*)(BSTextureSet const*, unsigned int, NiPointer<NiTexture>*, bool))vt[43])(
        apTextureSet, 4, &spEnvTexture, true);

    if (spEnvMaskTexture == BSGraphics_gState_pDefaultTextureNormalMap_m_pObject)
        spEnvMaskTexture = 0;
    if (spEnvTexture == BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject)
        spEnvTexture = BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
}
}   // namespace ns_BSLightingShaderMaterialEnvmap_OnLoadTextureSet

// @f4 0x142827a70  bsshader/shaders/BSLightingShaderMaterial.cpp:1139
namespace ns_BSLightingShaderMaterialEnvmap_OnLoadTextureSet_BSResource {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class NiTexture : public NiRefObject {};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* p)
    {
        if (m_pObject != p)
        {
            T* old = m_pObject;
            if (p)
                _InterlockedIncrement(&p->refCount);
            m_pObject = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
    T* m_pObject;
};

namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
    template <class T> class EntryDB;
    template <class T, class DB> struct EntryDBTraits { struct CArgs; };
    template <class T, class A> class Entry;
    template <class E, class DB> class RHandleType { public: E* pEntry; };
}

typedef BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSTextureDB::DBTraits> > TextureHandle;

class BSTextureSet {
public:
    virtual void sv0();
    virtual void sv1();
    virtual void sv2();
    virtual void sv3();
    virtual void sv4();
    virtual void sv5();
    virtual void sv6();
    virtual void sv7();
    virtual void sv8();
    virtual void sv9();
    virtual void sv10();
    virtual void sv11();
    virtual void sv12();
    virtual void sv13();
    virtual void sv14();
    virtual void sv15();
    virtual void sv16();
    virtual void sv17();
    virtual void sv18();
    virtual void sv19();
    virtual void sv20();
    virtual void sv21();
    virtual void sv22();
    virtual void sv23();
    virtual void sv24();
    virtual void sv25();
    virtual void sv26();
    virtual void sv27();
    virtual void sv28();
    virtual void sv29();
    virtual void sv30();
    virtual void sv31();
    virtual void sv32();
    virtual void sv33();
    virtual void sv34();
    virtual void sv35();
    virtual void sv36();
    virtual void sv37();
    virtual void sv38();
    virtual void sv39();
    virtual void sv40();
    virtual void sv41();
    virtual void LoadTexture(TextureHandle* handle, unsigned int index, NiPointer<NiTexture>* out, bool flag) const;
};

class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();
    virtual void mv0();
    virtual void mv1();
    virtual void mv2();
    virtual void mv3();
    virtual void mv4();
    virtual void mv5();
    virtual void mv6();
    virtual void mv7();
    virtual void mv8();
    virtual void mv9();
    virtual void mv10();
    virtual void mv11();
    virtual void mv12();
    virtual void mv13();
    virtual void mv14();
    virtual void OnLoadTextureSet(const BSTextureSet* apTextureSet, TextureHandle* apInHandles);
protected:
    void LoadBaseTextures(const BSTextureSet* apTextureSet, TextureHandle* apInHandles);
    char pad08[0xc0 - 0x8];
};

class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase {
public:
    virtual void OnLoadTextureSet(const BSTextureSet* apTextureSet, TextureHandle* apInHandles);
    NiPointer<NiTexture> spEnvTexture;      // 0xc0
    NiPointer<NiTexture> spEnvMaskTexture;  // 0xc8
};

extern NiTexture* BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern NiTexture* BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
extern NiTexture* BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;

// src: PC_PDB_2019 0x142827a70
void BSLightingShaderMaterialEnvmap::OnLoadTextureSet(const BSTextureSet* apTextureSet, TextureHandle* apInHandles)
{
    LoadBaseTextures(apTextureSet, apInHandles);
    apTextureSet->LoadTexture(&apInHandles[4], 4, &spEnvTexture, true);
    if (spEnvMaskTexture.m_pObject == BSGraphics_gState_pDefaultTextureNormalMap_m_pObject)
        spEnvMaskTexture = 0;
    if (spEnvTexture.m_pObject == BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject)
        spEnvTexture = BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
}
}   // namespace ns_BSLightingShaderMaterialEnvmap_OnLoadTextureSet_BSResource

// @f4 0x142827b40  bsshader/shaders/BSLightingShaderMaterial.cpp:1054
namespace ns_BSLightingShaderMaterialEnvmap_DoReceiveValuesFromRootMaterial {
struct BSShaderData {
    char pad00[0x54];
    bool value;  // 54
};
struct BSLightingShaderMaterialEnvmap {
    char pad00[0xd5];
    bool value;  // D5
};

// Takes the source's flag (+0x54) unless the object's flag (+0xd5) is already set.
void BSLightingShaderMaterialEnvmap_DoReceiveValuesFromRootMaterial(BSLightingShaderMaterialEnvmap* object, const BSShaderData& arRootData)
{
    if (!object->value) {
        object->value = arRootData.value;
    }
}
}   // namespace ns_BSLightingShaderMaterialEnvmap_DoReceiveValuesFromRootMaterial

// @f4 0x142827b60  bsshader/shaders/BSLightingShaderMaterial.cpp:1347
namespace ns_BSLightingShaderMaterialEye_ctor {
extern "C" void BSLightingShaderMaterialBase_ctor(void* self);

// The eye material's vtable.  src: symbol
extern "C" void* BSLightingShaderMaterialEye_vftable[];

// A reference-counted object with the count at +0x08.  src: reasoned name
struct NiTexture
{
    uint8_t m_auGap00[8];
    volatile long m_uRefCount;  // 0x08
};

extern "C" NiTexture* BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
extern "C" NiTexture* BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;

extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

// The material being constructed.  src: reasoned name
struct BSLightingShaderMaterialEye
{
    void* m_pVtable;        // 0x000
    uint8_t m_auGap008[0xb8];
    NiTexture* spEnvTexture;  // 0x0c0
    NiTexture* spEnvMaskTexture;  // 0x0c8
    float m_fFieldD0;       // 0x0d0
    float m_fFieldD4;       // 0x0d4
    float m_fFieldD8;       // 0x0d8
    float m_fFieldDC;       // 0x0dc
    float m_fFieldE0;       // 0x0e0
    float m_fFieldE4;       // 0x0e4
    float fEnvmapScale;       // 0x0e8
};

// src: reasoned name — constructs the eye material.
BSLightingShaderMaterialEye* BSLightingShaderMaterialEye_ctor(BSLightingShaderMaterialEye* self)
{
    BSLightingShaderMaterialBase_ctor(self);
    self->m_pVtable = BSLightingShaderMaterialEye_vftable;

    NiTexture* first = BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
    self->spEnvTexture = first;
    first = BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
    if (first)
        _InterlockedIncrement(&first->m_uRefCount);
    self->spEnvTexture = first;

    NiTexture* second = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
    self->spEnvMaskTexture = second;
    second = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
    if (second)
        _InterlockedIncrement(&second->m_uRefCount);
    self->spEnvMaskTexture = second;

    self->fEnvmapScale = 1.0f;
    self->m_fFieldD0 = NiPoint3_ZERO;
    self->m_fFieldD4 = NiPoint3_ZERO_y;
    self->m_fFieldD8 = NiPoint3_ZERO_z;
    self->m_fFieldDC = NiPoint3_ZERO;
    self->m_fFieldE0 = NiPoint3_ZERO_y;
    self->m_fFieldE4 = NiPoint3_ZERO_z;

    return self;
}
}   // namespace ns_BSLightingShaderMaterialEye_ctor

// @f4 0x142827c40  bsshader/shaders/BSLightingShaderMaterial.cpp:1356
namespace ns_BSLightingShaderMaterialEye_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialEye@@6B@ at BSLightingShaderMaterialEye_vftable, the vtable this teardown installs).
extern void* BSLightingShaderMaterialEye_vftable;

// A BSLightingShaderMaterialEye: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then two
// counted texture pointers at +0xc0 and +0xc8.
struct BSLightingShaderMaterialEye : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8

	void BSLightingShaderMaterialEye_dtor();
	void BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointers at +0xc0 and +0xc8 to null, runs
// the two pointers' destructors last to first, then the base part's teardown.
void BSLightingShaderMaterialEye::BSLightingShaderMaterialEye_dtor()
{
	m_unk00 = &BSLightingShaderMaterialEye_vftable;
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectC8.Release();
	m_objectC0.Release();
	BSLightingShaderMaterialBase_dtor();
}
}   // namespace ns_BSLightingShaderMaterialEye_dtor

// @f4 0x142827cf0  bsshader/shaders/BSLightingShaderMaterial.cpp:1366
namespace ns_BSLightingShaderMaterialEye_Create {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialEye_ctor(void*);

void BSLightingShaderMaterialEye_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 240, 0, 0);
    if (result != 0) {
        BSLightingShaderMaterialEye_ctor(result);
    }
}
}   // namespace ns_BSLightingShaderMaterialEye_Create

// @f4 0x142827d50  bsshader/shaders/BSLightingShaderMaterial.cpp:1376
namespace ns_BSLightingShaderMaterialEye_CopyMembers {
struct NiTexture
{
    virtual void unk00();
    virtual void DeleteThis();
    long refCount; // +8
};

class BSShaderMaterial
{
public:
    char pad[0xc0];
    NiTexture* spEnvTexture;      // +0xc0
    NiTexture* spEnvMaskTexture;  // +0xc8
    NiPoint3 kEyeCenter[2];       // +0xd0
    float fEnvmapScale;           // +0xe8
};

struct BSLightingShaderMaterialBase
{
    void CopyMembers(const BSShaderMaterial* apSource);
};

struct BSLightingShaderMaterialEye
{
    char pad[0xb8];               // includes the vtable pointer and the base fields
    NiTexture* spEnvTexture;      // +0xc0
    NiTexture* spEnvMaskTexture;  // +0xc8
    NiPoint3 kEyeCenter[2];       // +0xd0
    float fEnvmapScale;           // +0xe8
    virtual void CopyMembers(const BSShaderMaterial* apSource);
};

static inline void AssignTexture(NiTexture** slot, NiTexture* const* source)
{
    NiTexture* previous = *slot;
    NiTexture* incoming = *source;
    if (previous != incoming)
    {
        if (incoming != nullptr)
            _InterlockedIncrement(&incoming->refCount);
        *slot = incoming;
        if (previous != nullptr)
        {
            unsigned int newRefCount = _InterlockedDecrement(&previous->refCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }
}

void BSLightingShaderMaterialEye::CopyMembers(const BSShaderMaterial* apSource) // src: PC_PDB_2019 0x142827d50
{
    reinterpret_cast<BSLightingShaderMaterialBase*>(this)->CopyMembers(apSource);
    AssignTexture(&this->spEnvTexture, &apSource->spEnvTexture);
    AssignTexture(&this->spEnvMaskTexture, &apSource->spEnvMaskTexture);
    this->fEnvmapScale = apSource->fEnvmapScale;
    this->kEyeCenter[0] = apSource->kEyeCenter[0];
    this->kEyeCenter[1] = apSource->kEyeCenter[1];
}
}   // namespace ns_BSLightingShaderMaterialEye_CopyMembers

// @f4 0x142827e40  bsshader/shaders/BSLightingShaderMaterial.cpp:1421
namespace ns_BSLightingShaderMaterialEye_ComputeCRC32 {
// An eye material's CRC: the base material's, then the name of the texture set's environment texture (upper case),
// then the envmap scale and both eye centres.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enumerator names)
enum TextureTypeEnum
{
    TEXTYPE_ENV = 4
};

enum ForceCaseMode
{
    FORCE_CASE_NONE = 0,
    FORCE_CASE_LOWER = 1,
    FORCE_CASE_UPPER = 2
};

// BSCRC32::GenerateCRC, the string and the data forms (src: PDB 1.10.155)
uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t& crc, const char* string, ForceCaseMode forceCase, uint32_t initialValue);
void BSCRC32_GenerateCRC(uint32_t& crc, const void* data, uint32_t byteCount, uint32_t initialValue);

// src: RTTI (BSTextureSet); slots 01-28 named by their offset, GetTextureFilename (29) from the PDB 1.10.155
class BSTextureSet
{
public:
    virtual ~BSTextureSet();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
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
    virtual const char* GetTextureFilename(TextureTypeEnum type) const = 0;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h); only the read is needed here.
template <class T>
class NiPointer
{
public:
    T* get() const
    {
        return _ptr;
    }

    T* _ptr;
};

// The point's own copy members, member-wise (src: PDB 1.10.155).
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: RTTI (BSLightingShaderMaterialBase); spTextureSet as F4SE 0.6.23 NiMaterials.h names it
class BSLightingShaderMaterialBase
{
public:
    // BSLightingShaderMaterialBase::ComputeCRC32 (src: PDB 1.10.155)
    uint32_t BSLightingShaderMaterialBase_ComputeCRC32(uint32_t unique, bool combining) const;

    uint8_t unknown000[0x78];
    NiPointer<BSTextureSet> spTextureSet;  // 78
    uint8_t IsNiTriShape[0x40];
};

// src: RTTI (BSLightingShaderMaterialEye); the members as F4SE 0.6.23 NiMaterials.h names them, at the offsets this
// build uses (0x20 lower than F4SE's comments)
class BSLightingShaderMaterialEye : public BSLightingShaderMaterialBase
{
public:
    uint32_t ComputeCRC32(uint32_t unique, bool combining) const;

    uint8_t IsBhkLimitedHingeConstraint[0x10];
    NiPoint3 kEyeCenter[2];  // D0
    float fEnvmapScale;      // E8
};

// src: PDB 1.10.155 (function name)
uint32_t BSLightingShaderMaterialEye::ComputeCRC32(uint32_t auiUnique, bool aCombining) const
{
    uint32_t CRC = BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_ComputeCRC32(auiUnique, aCombining);
    if (spTextureSet.get()) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(CRC, spTextureSet.get()->GetTextureFilename(TEXTYPE_ENV), FORCE_CASE_UPPER, CRC);
    }

    struct Databuffer
    {
        float fEnvmapScale;
        NiPoint3 kEyeCenter[2];
    };

    Databuffer db;
    db.fEnvmapScale = fEnvmapScale;
    db.kEyeCenter[0] = kEyeCenter[0];
    db.kEyeCenter[1] = kEyeCenter[1];

    uint32_t result;
    BSCRC32_GenerateCRC(result, &db, sizeof(db), CRC);
    return result;
}
}   // namespace ns_BSLightingShaderMaterialEye_ComputeCRC32

// @f4 0x142827f10  bsshader/shaders/BSLightingShaderMaterial.cpp:1477
namespace ns_BSLightingShaderMaterialEye_ClearTextures {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// A derived part with two counted pointers at +0xc0 and +0xc8; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct BSLightingShaderMaterialEye : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialEye_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets each counted pointer at +0xc0 and +0xc8 to null,
// releasing what it held (store before release).
void BSLightingShaderMaterialEye::BSLightingShaderMaterialEye_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	m_objectC0 = 0;
	m_objectC8 = 0;
}
}   // namespace ns_BSLightingShaderMaterialEye_ClearTextures

// @f4 0x142827f80  bsshader/shaders/BSLightingShaderMaterial.cpp:1491
namespace ns_BSLightingShaderMaterialEye_GetTextures {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class NiTexture;
class BSTextureSet;
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    NiTexture* spLookupTexture_m_pObject;
    void* unk70;
    BSTextureSet* spTextureSet_m_pObject;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialEye@@)
class BSLightingShaderMaterialEye : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* envmapTexture;  // C0
    NiSourceTexture* envmapMaskTexture;  // C8
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the eye environment map and its mask, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialEye* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->envmapTexture) {
        textures[count++] = material->envmapTexture;
    }
    if (material->envmapMaskTexture) {
        textures[count++] = material->envmapMaskTexture;
    }
    return count;
}
}   // namespace ns_BSLightingShaderMaterialEye_GetTextures

// @f4 0x142828010  bsshader/shaders/BSLightingShaderMaterial.cpp:1509
int BSLightingShaderMaterialEye_GetFeature(void* self) { return 16; }

// @f4 0x142828020  bsshader/shaders/BSLightingShaderMaterial.cpp:1519
namespace ns_BSLightingShaderMaterialEye_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}


// src: RTTI (.?AVBSLightingShaderMaterialEye@@, a BSLightingShaderMaterialBase); fields from these functions, names
// from the modding community
class NiTexture;
class BSTextureSet;
struct BSLightingShaderMaterialEye {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    NiTexture* spDiffuseTexture;
    NiTexture* spNormalTexture;
    NiTexture* spRimSoftLightingTexture;
    NiTexture* spSmoothnessSpecMaskTexture;
    NiTexture* spLookupTexture;
    void* unk070;
    BSTextureSet* spTextureSet;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    NiTexture* spEnvTexture;
    NiTexture* spEnvMaskTexture;
    NiPoint3 leftEyeReflectionCenter;   // D0
    NiPoint3 rightEyeReflectionCenter;  // DC
    float fEnvmapScale;                        // E8
};

void BSLightingShaderMaterialBase_SaveBinary(BSLightingShaderMaterialEye* material, NiStream& stream);  // the base material's SaveBinary
void NiPoint3_SaveBinary(const NiPoint3* point, NiStream& stream);  // NiPoint3::SaveBinary

// src: modding community (BSShaderMaterial::SaveBinary, slot 12, overridden by BSLightingShaderMaterialEye) and RTTI.
// Streams the base material, the environment-map scale and the two eye reflection centers.
void SaveBinary(BSLightingShaderMaterialEye* material, NiStream& kStream)
{
    BSLightingShaderMaterialBase_SaveBinary(material, kStream);
    PairSaveBinary(kStream, material->fEnvmapScale);
    NiPoint3_SaveBinary(&material->leftEyeReflectionCenter, kStream);
    NiPoint3_SaveBinary(&material->rightEyeReflectionCenter, kStream);
}
}   // namespace ns_BSLightingShaderMaterialEye_SaveBinary

// @f4 0x142828090  bsshader/shaders/BSLightingShaderMaterial.cpp:1532
namespace ns_BSLightingShaderMaterialEye_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}


// src: RTTI (.?AVBSLightingShaderMaterialEye@@, a BSLightingShaderMaterialBase); fields from these functions, names
// from the modding community
class NiTexture;
class BSTextureSet;
struct BSLightingShaderMaterialEye {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    NiTexture* spDiffuseTexture;
    NiTexture* spNormalTexture;
    NiTexture* spRimSoftLightingTexture;
    NiTexture* spSmoothnessSpecMaskTexture;
    NiTexture* spLookupTexture;
    void* unk070;
    BSTextureSet* spTextureSet;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    NiTexture* spEnvTexture;
    NiTexture* spEnvMaskTexture;
    NiPoint3 leftEyeReflectionCenter;   // D0
    NiPoint3 rightEyeReflectionCenter;  // DC
    float fEnvmapScale;                        // E8
};

void BSLightingShaderMaterialBase_LoadBinary(BSLightingShaderMaterialEye* material, NiStream& stream);  // the base material's LoadBinary
void NiPoint3_LoadBinary(NiPoint3* point, NiStream& stream);  // NiPoint3::LoadBinary

// src: modding community (BSShaderMaterial::LoadBinary, slot 13, overridden by BSLightingShaderMaterialEye) and RTTI.
// Streams the base material, the environment-map scale and the two eye reflection centers.
void LoadBinary(BSLightingShaderMaterialEye* material, NiStream& kStream)
{
    BSLightingShaderMaterialBase_LoadBinary(material, kStream);
    PairLoadBinary(kStream, material->fEnvmapScale);
    NiPoint3_LoadBinary(&material->leftEyeReflectionCenter, kStream);
    NiPoint3_LoadBinary(&material->rightEyeReflectionCenter, kStream);
}
}   // namespace ns_BSLightingShaderMaterialEye_LoadBinary

// @f4 0x142828100  bsshader/shaders/BSLightingShaderMaterial.cpp:1443
namespace ns_BSLightingShaderMaterialEye_OnPrefetchTextures {
class BSLightingShaderMaterialEye;
class BSTextureSet;
extern const char BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures[];
extern const char ctextures_BSLightingShaderMaterial_2[];

void BSTextureSet_AttemptPrefetch(void* a, void* b, const char* key, int value, int index);

void BSLightingShaderMaterialEye_OnPrefetchTextures(void* self, void* apOutHandles, void* apTextureSet)
{
    BSTextureSet_AttemptPrefetch(apTextureSet, apOutHandles, BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures, 5, 0);
    BSTextureSet_AttemptPrefetch(apTextureSet, apOutHandles, ctextures_BSLightingShaderMaterial_2, 1, 0);
}
}   // namespace ns_BSLightingShaderMaterialEye_OnPrefetchTextures

// @f4 0x142828160  bsshader/shaders/BSLightingShaderMaterial.cpp:1457
namespace ns_BSLightingShaderMaterialEye_OnLoadTextureSet {


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class BSTextureSet
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual void GetTextureFilename();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
};

// A BSLightingShaderMaterialGlowmap as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures does the base textures), then the texture pointer at +0xc0.
struct BSLightingShaderMaterialEye : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures(BSTextureSet* a_target);
	void BSLightingShaderMaterialEye_OnLoadTextureSet(BSTextureSet* a_target);
};

// Hands the material's textures to the target: the base part's first, then the texture at +0xc0 as slot 4.
void BSLightingShaderMaterialEye::BSLightingShaderMaterialEye_OnLoadTextureSet(BSTextureSet* apTextureSet)
{
	BSLightingShaderMaterialBase_LoadBaseTextures(apTextureSet);
	apTextureSet->Unk2B(4, &m_objectC0, true);
}
}   // namespace ns_BSLightingShaderMaterialEye_OnLoadTextureSet

// @f4 0x1428281b0  bsshader/shaders/BSLightingShaderMaterial.cpp:1468
namespace ns_BSLightingShaderMaterialEye_OnLoadTextureSet_BSResource {


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class BSTextureSet
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual void GetTextureFilename();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// The texture names the material's textures are loaded from (one entry a slot; the type of an entry is not known).
struct MaterialTextureNames
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
};

// A BSLightingShaderMaterialGlowmap as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures_BSResource loads the base textures), then the texture pointer at +0xc0.
struct BSLightingShaderMaterialEye : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures_BSResource(BSTextureSet* a_target, MaterialTextureNames* a_names);
	void BSLightingShaderMaterialEye_OnLoadTextureSet_BSResource(BSTextureSet* a_target, MaterialTextureNames* a_names);
};

// Loads the material's textures through the target: the base part's first, then the texture at +0xc0 from the
// name of slot 4.
void BSLightingShaderMaterialEye::BSLightingShaderMaterialEye_OnLoadTextureSet_BSResource(BSTextureSet* apTextureSet, MaterialTextureNames* apInHandles)
{
	BSLightingShaderMaterialBase_LoadBaseTextures_BSResource(apTextureSet, apInHandles);
	apTextureSet->Unk2A(&apInHandles->m_unk20, 4, &m_objectC0, true);
}
}   // namespace ns_BSLightingShaderMaterialEye_OnLoadTextureSet_BSResource

// @f4 0x142828210  bsshader/shaders/BSLightingShaderMaterial.cpp:1662
namespace ns_BSLightingShaderMaterialGlowmap_ctor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// src: RTTI (??_7BSLightingShaderMaterialGlowmap@@6B@ at BSLightingShaderMaterialGlowmap_vftable, the vtable this constructor installs).
extern void* BSLightingShaderMaterialGlowmap_vftable;

// The default texture (a counted object held in a global).
extern NiRefObject* BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;

// A BSLightingShaderMaterialGlowmap: the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0.
struct BSLightingShaderMaterialGlowmap : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();
	BSLightingShaderMaterialGlowmap* BSLightingShaderMaterialGlowmap_ctor();
};

// The constructor written out: builds the base part, installs the class's vtable, then points the texture at +0xc0
// at the default texture, raising its count.
BSLightingShaderMaterialGlowmap* BSLightingShaderMaterialGlowmap::BSLightingShaderMaterialGlowmap_ctor()
{
	BSLightingShaderMaterialBase_ctor();
	m_unk00 = &BSLightingShaderMaterialGlowmap_vftable;
	m_objectC0.m_object = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
	NiRefObject* object = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
	if (object) {
		_InterlockedIncrement(&object->m_refCount);
	}
	m_objectC0.m_object = object;
	return this;
}
}   // namespace ns_BSLightingShaderMaterialGlowmap_ctor

// @f4 0x142828260  bsshader/shaders/BSLightingShaderMaterial.cpp:1669
namespace ns_BSLightingShaderMaterialGlowmap_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialGlowmap@@6B@ at BSLightingShaderMaterialGlowmap_vftable, the vtable this teardown installs).
extern void* BSLightingShaderMaterialGlowmap_vftable;

// A BSLightingShaderMaterialGlowmap: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then one counted texture
// pointer at +0xc0.
struct BSLightingShaderMaterialGlowmap : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0

	void* BSLightingShaderMaterialGlowmap_dtor();
	void* BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0xc0 to null, runs its destructor,
// then the base part's teardown (its result returned).
void* BSLightingShaderMaterialGlowmap::BSLightingShaderMaterialGlowmap_dtor()
{
	m_unk00 = &BSLightingShaderMaterialGlowmap_vftable;
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		old->DecRefCount();
	}
	m_objectC0.Release();
	return BSLightingShaderMaterialBase_dtor();
}
}   // namespace ns_BSLightingShaderMaterialGlowmap_dtor

// @f4 0x142828360  bsshader/shaders/BSLightingShaderMaterial.cpp:1688
namespace ns_BSLightingShaderMaterialGlowmap_CopyMembers {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// The derived part adds one counted pointer at +0xc0.
struct CountedCopyC0D : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialGlowmap_CopyMembers(const CountedCopyC0D& a_other);
};

// Copies the base part through BSLightingShaderMaterialBase_CopyMembers, then assigns the counted pointer at +0xc0 (skipped when equal; the new
// object's count is raised, it is stored, the old one released).
void CountedCopyC0D::BSLightingShaderMaterialGlowmap_CopyMembers(const CountedCopyC0D& apSource)
{
	BSLightingShaderMaterialBase_CopyMembers(apSource);
	NiRefObject* old = m_objectC0.m_object;
	NiRefObject* object = apSource.m_objectC0.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace ns_BSLightingShaderMaterialGlowmap_CopyMembers

// @f4 0x1428283c0  bsshader/shaders/BSLightingShaderMaterial.cpp:1724
namespace ns_BSLightingShaderMaterialGlowmap_ComputeCRC32 {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The texture set a material holds at +0x78 (a counted object): the virtual at slot 0x29 (+0x148) returns the name
// of a texture slot. The other virtuals are declared by placeholder names.
class BSTextureSet : public NiRefObject
{
public:
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual const char* GetTextureFilename(int a_slot);
};

// Folds a string into a running hash value.
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* a_hash, const char* a_string, int a_mode, unsigned int a_seed);

// A BSLightingShaderMaterialGlowmap as this method sees it: the base material part (its own hash
// BSLightingShaderMaterialBase_ComputeCRC32), the texture set at +0x78 in it.
struct BSLightingShaderMaterialGlowmap : CountedCopyBase
{
	unsigned int BSLightingShaderMaterialBase_ComputeCRC32();
	unsigned int BSLightingShaderMaterialGlowmap_ComputeCRC32();
};

// The material's hash: the base part's, then folded with the name of the texture set's slot 2 when there is a
// texture set.
unsigned int BSLightingShaderMaterialGlowmap::BSLightingShaderMaterialGlowmap_ComputeCRC32()
{
	unsigned int CRC = BSLightingShaderMaterialBase_ComputeCRC32();
	if (m_object78.m_object) {
		BSCRC32_GenerateCRC_char_ForceCaseMode(&CRC, static_cast<BSTextureSet*>(m_object78.m_object)->GetTextureFilename(2), 2, CRC);
	}
	return CRC;
}
}   // namespace ns_BSLightingShaderMaterialGlowmap_ComputeCRC32

// @f4 0x142828420  bsshader/shaders/BSLightingShaderMaterial.cpp:1755
namespace ns_BSLightingShaderMaterialGlowmap_ClearTextures {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// A derived part with one counted pointer at +0xc0; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct BSLightingShaderMaterialGlowmap : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialGlowmap_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets the counted pointer at +0xc0 to null, releasing what it
// held (store before release; the count's decrement and the deletion at zero written out).
void BSLightingShaderMaterialGlowmap::BSLightingShaderMaterialGlowmap_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		if (_InterlockedDecrement(&old->m_refCount) == 0) {
			old->DeleteThis();
		}
	}
}
}   // namespace ns_BSLightingShaderMaterialGlowmap_ClearTextures

// @f4 0x142828470  bsshader/shaders/BSLightingShaderMaterial.cpp:1768
namespace ns_BSLightingShaderMaterialGlowmap_GetTextures {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class NiTexture;
class BSTextureSet;
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    NiTexture* spLookupTexture_m_pObject;
    void* unk70;
    BSTextureSet* spTextureSet_m_pObject;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialGlowmap@@)
class BSLightingShaderMaterialGlowmap : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* glowTexture;  // C0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the glow map, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialGlowmap* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->glowTexture) {
        textures[count++] = material->glowTexture;
    }
    return count;
}
}   // namespace ns_BSLightingShaderMaterialGlowmap_GetTextures

// @f4 0x1428284e0  bsshader/shaders/BSLightingShaderMaterial.cpp:1784
int BSLightingShaderMaterialGlowmap_GetFeature(void* self) { return 2; }

// @f4 0x1428284f0  bsshader/shaders/BSLightingShaderMaterial.cpp:1737
namespace ns_BSLightingShaderMaterialGlowmap_OnLoadTextureSet {


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class BSTextureSet
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual void GetTextureFilename();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// A BSLightingShaderMaterialParallax as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures does the base textures), then the texture pointer at +0xc0.
struct BSLightingShaderMaterialGlowmap : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures(BSTextureSet* a_target);
	void BSLightingShaderMaterialGlowmap_OnLoadTextureSet(BSTextureSet* a_target);
};

// Hands the material's textures to the target: the base part's first, then the texture at +0xc0 as slot 2.
void BSLightingShaderMaterialGlowmap::BSLightingShaderMaterialGlowmap_OnLoadTextureSet(BSTextureSet* apTextureSet)
{
	BSLightingShaderMaterialBase_LoadBaseTextures(apTextureSet);
	apTextureSet->Unk2B(2, &m_objectC0, 0);
}
}   // namespace ns_BSLightingShaderMaterialGlowmap_OnLoadTextureSet

// @f4 0x142828530  bsshader/shaders/BSLightingShaderMaterial.cpp:1746
namespace ns_BSLightingShaderMaterialGlowmap_OnLoadTextureSet_BSResource {


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class BSTextureSet
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual void GetTextureFilename();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// The texture names the material's textures are loaded from (one entry a slot; the type of an entry is not known).
struct MaterialTextureNames
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
};

// A BSLightingShaderMaterialParallax as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures_BSResource loads the base textures), then the texture pointer at +0xc0.
struct BSLightingShaderMaterialGlowmap : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures_BSResource(BSTextureSet* a_target, MaterialTextureNames* a_names);
	void BSLightingShaderMaterialGlowmap_OnLoadTextureSet_BSResource(BSTextureSet* a_target, MaterialTextureNames* a_names);
};

// Loads the material's textures through the target: the base part's first, then the texture at +0xc0 from the
// name of slot 2.
void BSLightingShaderMaterialGlowmap::BSLightingShaderMaterialGlowmap_OnLoadTextureSet_BSResource(BSTextureSet* apTextureSet, MaterialTextureNames* apInHandles)
{
	BSLightingShaderMaterialBase_LoadBaseTextures_BSResource(apTextureSet, apInHandles);
	apTextureSet->Unk2A(&apInHandles->m_unk10, 2, &m_objectC0, false);
}
}   // namespace ns_BSLightingShaderMaterialGlowmap_OnLoadTextureSet_BSResource

// @f4 0x142828590  bsshader/shaders/BSLightingShaderMaterial.cpp:1860
namespace ns_BSLightingShaderMaterialParallax_ctor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// src: RTTI (??_7BSLightingShaderMaterialParallax@@6B@ at BSLightingShaderMaterialParallax_vftable, the vtable this constructor installs).
extern void* BSLightingShaderMaterialParallax_vftable;

// The default texture (a counted object held in a global).
extern NiRefObject* BSGraphics_gState_pDefaultHeightMap_m_pObject;

// A BSLightingShaderMaterialParallax: the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0.
struct BSLightingShaderMaterialParallax : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();
	BSLightingShaderMaterialParallax* BSLightingShaderMaterialParallax_ctor();
};

// The constructor written out: builds the base part, installs the class's vtable, then points the texture at +0xc0
// at the default texture, raising its count.
BSLightingShaderMaterialParallax* BSLightingShaderMaterialParallax::BSLightingShaderMaterialParallax_ctor()
{
	BSLightingShaderMaterialBase_ctor();
	m_unk00 = &BSLightingShaderMaterialParallax_vftable;
	m_objectC0.m_object = BSGraphics_gState_pDefaultHeightMap_m_pObject;
	NiRefObject* object = BSGraphics_gState_pDefaultHeightMap_m_pObject;
	if (object) {
		_InterlockedIncrement(&object->m_refCount);
	}
	m_objectC0.m_object = object;
	return this;
}
}   // namespace ns_BSLightingShaderMaterialParallax_ctor

// @f4 0x1428285e0  bsshader/shaders/BSLightingShaderMaterial.cpp:1867
namespace ns_BSLightingShaderMaterialParallax_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialParallax@@6B@ at BSLightingShaderMaterialParallax_vftable, the vtable this teardown installs).
extern void* BSLightingShaderMaterialParallax_vftable;

// A BSLightingShaderMaterialParallax: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then one counted texture
// pointer at +0xc0.
struct BSLightingShaderMaterialParallax : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0

	void* BSLightingShaderMaterialParallax_dtor();
	void* BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0xc0 to null, runs its destructor,
// then the base part's teardown (its result returned).
void* BSLightingShaderMaterialParallax::BSLightingShaderMaterialParallax_dtor()
{
	m_unk00 = &BSLightingShaderMaterialParallax_vftable;
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		old->DecRefCount();
	}
	m_objectC0.Release();
	return BSLightingShaderMaterialBase_dtor();
}
}   // namespace ns_BSLightingShaderMaterialParallax_dtor

// @f4 0x1428286e0  bsshader/shaders/BSLightingShaderMaterial.cpp:1886
namespace ns_BSLightingShaderMaterialParallax_CopyMembers {
// Copies a parallax material's members from another: its base material's members, then the height texture.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// src: RTTI (NiTexture)
class NiTexture : public NiRefObject
{
};

class BSShaderMaterial;

class BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialBase_CopyMembers(BSShaderMaterial* source);   // BSLightingShaderMaterialBase::CopyMembers

    unsigned char unknown000[0xC0];
};

// src: RTTI (BSLightingShaderMaterialParallax); spHeightTexture after F4SE NiMaterials.h.
class BSLightingShaderMaterialParallax : public BSLightingShaderMaterialBase
{
public:
    void CopyMembers(BSShaderMaterial* source);

    NiPointer<NiTexture> spHeightTexture;
};

void BSLightingShaderMaterialParallax::CopyMembers(BSShaderMaterial* apSource)
{
    BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_CopyMembers(apSource);
    spHeightTexture = reinterpret_cast<BSLightingShaderMaterialParallax*>(apSource)->spHeightTexture;
}
}   // namespace ns_BSLightingShaderMaterialParallax_CopyMembers

// @f4 0x142828740  bsshader/shaders/BSLightingShaderMaterial.cpp:1922
namespace ns_BSLightingShaderMaterialParallax_ComputeCRC32 {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The texture set a material holds at +0x78 (a counted object): the virtual at slot 0x29 (+0x148) returns the name
// of a texture slot. The other virtuals are declared by placeholder names.
class BSTextureSet : public NiRefObject
{
public:
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual const char* GetTextureFilename(int a_slot);
};

// Folds a string into a running hash value.
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* a_hash, const char* a_string, int a_mode, unsigned int a_seed);

// A BSLightingShaderMaterialParallax as this method sees it: the base material part (its own hash
// BSLightingShaderMaterialBase_ComputeCRC32), the texture set at +0x78 in it.
struct BSLightingShaderMaterialParallax : CountedCopyBase
{
	unsigned int BSLightingShaderMaterialBase_ComputeCRC32();
	unsigned int BSLightingShaderMaterialParallax_ComputeCRC32();
};

// The material's hash: the base part's, then folded with the name of the texture set's slot 3 when there is a
// texture set.
unsigned int BSLightingShaderMaterialParallax::BSLightingShaderMaterialParallax_ComputeCRC32()
{
	unsigned int CRC = BSLightingShaderMaterialBase_ComputeCRC32();
	if (m_object78.m_object) {
		BSCRC32_GenerateCRC_char_ForceCaseMode(&CRC, static_cast<BSTextureSet*>(m_object78.m_object)->GetTextureFilename(3), 2, CRC);
	}
	return CRC;
}
}   // namespace ns_BSLightingShaderMaterialParallax_ComputeCRC32

// @f4 0x1428287a0  bsshader/shaders/BSLightingShaderMaterial.cpp:1963
namespace ns_BSLightingShaderMaterialParallax_ClearTextures {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// A derived part with one counted pointer at +0xc0; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct BSLightingShaderMaterialParallax : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialParallax_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets the counted pointer at +0xc0 to null, releasing what it
// held (store before release; the count's decrement and the deletion at zero written out).
void BSLightingShaderMaterialParallax::BSLightingShaderMaterialParallax_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		if (_InterlockedDecrement(&old->m_refCount) == 0) {
			old->DeleteThis();
		}
	}
}
}   // namespace ns_BSLightingShaderMaterialParallax_ClearTextures

// @f4 0x1428287f0  bsshader/shaders/BSLightingShaderMaterial.cpp:1976
namespace ns_BSLightingShaderMaterialParallax_GetTextures {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class NiTexture;
class BSTextureSet;
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    NiTexture* spLookupTexture_m_pObject;
    void* unk70;
    BSTextureSet* spTextureSet_m_pObject;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialParallax@@)
class BSLightingShaderMaterialParallax : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* heightTexture;  // C0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the height map, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialParallax* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->heightTexture) {
        textures[count++] = material->heightTexture;
    }
    return count;
}
}   // namespace ns_BSLightingShaderMaterialParallax_GetTextures

// @f4 0x142828860  bsshader/shaders/BSLightingShaderMaterial.cpp:2010
int BSLightingShaderMaterialParallax_GetFeature(void* self) { return 3; }

// @f4 0x142828870  bsshader/shaders/BSLightingShaderMaterial.cpp:1932
namespace ns_BSLightingShaderMaterialParallax_OnPrefetchTextures {
class BSTextureSet;
// Two constant tables of texture slots (read-only data): five entries shared by the material classes, then this
// class's own one.
extern const int BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures[];
extern const int ctextures_BSLightingShaderMaterial_3[];

// Registers a table of slots of the material with the given object.
void BSTextureSet_AttemptPrefetch(void* a_target, void* a_source, const int* a_slots, int a_count, int a_flags);

// A BSLightingShaderMaterialParallaxOcc as this method sees it: nothing of its own is read.
struct BSLightingShaderMaterialParallax
{
	void BSLightingShaderMaterialParallax_OnPrefetchTextures(void* a_source, void* a_target);
};

// Registers the material's texture slots: the five shared ones, then the class's own one.
void BSLightingShaderMaterialParallax::BSLightingShaderMaterialParallax_OnPrefetchTextures(void* apOutHandles, void* apTextureSet)
{
	BSTextureSet_AttemptPrefetch(apTextureSet, apOutHandles, BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures, 5, 0);
	BSTextureSet_AttemptPrefetch(apTextureSet, apOutHandles, ctextures_BSLightingShaderMaterial_3, 1, 0);
}
}   // namespace ns_BSLightingShaderMaterialParallax_OnPrefetchTextures

// @f4 0x1428288d0  bsshader/shaders/BSLightingShaderMaterial.cpp:1944
namespace ns_BSLightingShaderMaterialParallax_OnLoadTextureSet {


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class BSTextureSet
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual void GetTextureFilename();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// A BSLightingShaderMaterialParallaxOcc as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures does the base textures), then the texture pointer at +0xc0.
struct BSLightingShaderMaterialParallax : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures(BSTextureSet* a_target);
	void BSLightingShaderMaterialParallax_OnLoadTextureSet(BSTextureSet* a_target);
};

// Hands the material's textures to the target: the base part's first, then the texture at +0xc0 as slot 3.
void BSLightingShaderMaterialParallax::BSLightingShaderMaterialParallax_OnLoadTextureSet(BSTextureSet* apTextureSet)
{
	BSLightingShaderMaterialBase_LoadBaseTextures(apTextureSet);
	apTextureSet->Unk2B(3, &m_objectC0, 0);
}
}   // namespace ns_BSLightingShaderMaterialParallax_OnLoadTextureSet

// @f4 0x142828910  bsshader/shaders/BSLightingShaderMaterial.cpp:1953
namespace ns_BSLightingShaderMaterialParallax_OnLoadTextureSet_BSResource {


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class BSTextureSet
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual void GetTextureFilename();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// The texture names the material's textures are loaded from (one entry a slot; the type of an entry is not known).
struct MaterialTextureNames
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
};

// A BSLightingShaderMaterialParallaxOcc as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures_BSResource loads the base textures), then the texture pointer at +0xc0.
struct BSLightingShaderMaterialParallax : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures_BSResource(BSTextureSet* a_target, MaterialTextureNames* a_names);
	void BSLightingShaderMaterialParallax_OnLoadTextureSet_BSResource(BSTextureSet* a_target, MaterialTextureNames* a_names);
};

// Loads the material's textures through the target: the base part's first, then the texture at +0xc0 from the
// name of slot 3.
void BSLightingShaderMaterialParallax::BSLightingShaderMaterialParallax_OnLoadTextureSet_BSResource(BSTextureSet* apTextureSet, MaterialTextureNames* apInHandles)
{
	BSLightingShaderMaterialBase_LoadBaseTextures_BSResource(apTextureSet, apInHandles);
	apTextureSet->Unk2A(&apInHandles->m_unk18, 3, &m_objectC0, false);
}
}   // namespace ns_BSLightingShaderMaterialParallax_OnLoadTextureSet_BSResource

// @f4 0x142828970  bsshader/shaders/BSLightingShaderMaterial.cpp:2089
namespace ns_BSLightingShaderMaterialParallaxOcc_ctor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// src: RTTI (??_7BSLightingShaderMaterialParallaxOcc@@6B@ at BSLightingShaderMaterialParallaxOcc_vftable, the vtable this constructor installs).
extern void* BSLightingShaderMaterialParallaxOcc_vftable;

// The default texture (a counted object held in a global).
extern NiRefObject* BSGraphics_gState_pDefaultHeightMap_m_pObject;

// A BSLightingShaderMaterialParallaxOcc: the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0 and two floats at +0xc8 and +0xcc.
struct BSLightingShaderMaterialParallaxOcc : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0
	float fParallaxOccMaxPasses;  // c8
	float fParallaxOccScale;  // cc

	void BSLightingShaderMaterialBase_ctor();
	BSLightingShaderMaterialParallaxOcc* BSLightingShaderMaterialParallaxOcc_ctor();
};

// The constructor written out: builds the base part, installs the class's vtable, then points the texture at +0xc0
// at the default texture, raising its count, and zeroes the two floats.
BSLightingShaderMaterialParallaxOcc* BSLightingShaderMaterialParallaxOcc::BSLightingShaderMaterialParallaxOcc_ctor()
{
	BSLightingShaderMaterialBase_ctor();
	m_unk00 = &BSLightingShaderMaterialParallaxOcc_vftable;
	m_objectC0.m_object = BSGraphics_gState_pDefaultHeightMap_m_pObject;
	NiRefObject* object = BSGraphics_gState_pDefaultHeightMap_m_pObject;
	if (object) {
		_InterlockedIncrement(&object->m_refCount);
	}
	m_objectC0.m_object = object;
	fParallaxOccMaxPasses = 0.0f;
	fParallaxOccScale = 0.0f;
	return this;
}
}   // namespace ns_BSLightingShaderMaterialParallaxOcc_ctor

// @f4 0x1428289d0  bsshader/shaders/BSLightingShaderMaterial.cpp:2096
namespace ns_BSLightingShaderMaterialParallaxOcc_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialParallaxOcc@@6B@ at BSLightingShaderMaterialParallaxOcc_vftable, the vtable this teardown installs).
extern void* BSLightingShaderMaterialParallaxOcc_vftable;

// A BSLightingShaderMaterialParallaxOcc: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then one counted texture
// pointer at +0xc0.
struct BSLightingShaderMaterialParallaxOcc : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0

	void* BSLightingShaderMaterialParallaxOcc_dtor();
	void* BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0xc0 to null, runs its destructor,
// then the base part's teardown (its result returned).
void* BSLightingShaderMaterialParallaxOcc::BSLightingShaderMaterialParallaxOcc_dtor()
{
	m_unk00 = &BSLightingShaderMaterialParallaxOcc_vftable;
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		old->DecRefCount();
	}
	m_objectC0.Release();
	return BSLightingShaderMaterialBase_dtor();
}
}   // namespace ns_BSLightingShaderMaterialParallaxOcc_dtor

// @f4 0x142828a40  bsshader/shaders/BSLightingShaderMaterial.cpp:2105
namespace ns_BSLightingShaderMaterialParallaxOcc_Create {
extern uint8_t BSLightingShaderMaterialParallaxOcc_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint64_t BSGraphics_gState_pDefaultHeightMap_m_pObject;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void BSLightingShaderMaterialBase_ctor(uint64_t);

uint64_t * BSLightingShaderMaterialParallaxOcc_Create(void)

{
  int64_t value1;
  uint64_t *destination2;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination2 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0xd0),(uint64_t)(0),(uint64_t)(0));
  if (destination2 != (uint64_t *)0x0) {
    BSLightingShaderMaterialBase_ctor((uint64_t)(destination2));
    *destination2 = (uint64_t)BSLightingShaderMaterialParallaxOcc_vftable;
    destination2[0x18] = BSGraphics_gState_pDefaultHeightMap_m_pObject;
    value1 = BSGraphics_gState_pDefaultHeightMap_m_pObject;
    if (BSGraphics_gState_pDefaultHeightMap_m_pObject != 0) {
            _InterlockedIncrement((long *)((int *)(BSGraphics_gState_pDefaultHeightMap_m_pObject + 8)));
    }
    destination2[0x18] = value1;
    destination2[0x19] = 0;
    return destination2;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSLightingShaderMaterialParallaxOcc_Create

// @f4 0x142828ae0  bsshader/shaders/BSLightingShaderMaterial.cpp:2115
namespace ns_BSLightingShaderMaterialParallaxOcc_CopyMembers {
// Copies the members of another parallax occlusion lighting material: the base material's, then its height texture,
// maximum pass count and scale.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// src: RTTI (NiTexture)
class NiTexture : public NiRefObject
{
};

class BSShaderMaterial;

class BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialBase_CopyMembers(BSShaderMaterial* source);   // BSLightingShaderMaterialBase::CopyMembers

    unsigned char unknown000[0xC0];
};

// src: RTTI (BSLightingShaderMaterialParallaxOcc); fields after F4SE NiMaterials.h.
class BSLightingShaderMaterialParallaxOcc : public BSLightingShaderMaterialBase
{
public:
    void CopyMembers(BSShaderMaterial* source);

    NiPointer<NiTexture> spHeightTexture;
    float fParallaxOccMaxPasses;
    float fParallaxOccScale;
};

void BSLightingShaderMaterialParallaxOcc::CopyMembers(BSShaderMaterial* apSource)
{
    BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_CopyMembers(apSource);
    BSLightingShaderMaterialParallaxOcc* other = reinterpret_cast<BSLightingShaderMaterialParallaxOcc*>(apSource);
    spHeightTexture = other->spHeightTexture;
    fParallaxOccMaxPasses = other->fParallaxOccMaxPasses;
    fParallaxOccScale = other->fParallaxOccScale;
}
}   // namespace ns_BSLightingShaderMaterialParallaxOcc_CopyMembers

// @f4 0x142828b60  bsshader/shaders/BSLightingShaderMaterial.cpp:2157
namespace ns_BSLightingShaderMaterialParallaxOcc_ComputeCRC32 {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The texture set a material holds at +0x78 (a counted object): the virtual at slot 0x29 (+0x148) returns the name
// of a texture slot. The other virtuals are declared by placeholder names.
class BSTextureSet : public NiRefObject
{
public:
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual const char* GetTextureFilename(int a_slot);
};

// Folds a string into a running hash value.
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* a_hash, const char* a_string, int a_mode, unsigned int a_seed);

// Two floats handed to the hash by value.
struct MaterialFloatPair
{
	float m_first;   // 00
	float m_second;  // 04

	MaterialFloatPair(float a_first, float a_second) : m_first(a_first), m_second(a_second) {}
};

// Folds a pair of floats into a hash value, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, MaterialFloatPair a_pair, unsigned int a_seed);

inline unsigned int CombinePairHash(MaterialFloatPair a_pair, unsigned int a_seed)
{
	unsigned int result;
	BSCRC32_GenerateCRC_uint64(&result, a_pair, a_seed);
	return result;
}

// A BSLightingShaderMaterialParallaxOcc as this method sees it: the base material part (its own hash
// BSLightingShaderMaterialBase_ComputeCRC32), the texture set at +0x78 in it, then the two parallax floats at +0xc8 and +0xcc.
struct BSLightingShaderMaterialParallaxOcc : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0
	float fParallaxOccMaxPasses;  // c8
	float fParallaxOccScale;  // cc

	unsigned int BSLightingShaderMaterialBase_ComputeCRC32();
	unsigned int BSLightingShaderMaterialParallaxOcc_ComputeCRC32(void* a_unused1, void* a_unused2);
};

// The material's hash: the base part's, folded with the name of the texture set's slot 3 when there is a texture
// set, then with the two floats.
unsigned int BSLightingShaderMaterialParallaxOcc::BSLightingShaderMaterialParallaxOcc_ComputeCRC32(void* auiUnique, void* aCombining)
{
	unsigned int CRC = BSLightingShaderMaterialBase_ComputeCRC32();
	if (m_object78.m_object) {
		BSCRC32_GenerateCRC_char_ForceCaseMode(&CRC, static_cast<BSTextureSet*>(m_object78.m_object)->GetTextureFilename(3), 2, CRC);
	}
	return CombinePairHash(MaterialFloatPair(fParallaxOccMaxPasses, fParallaxOccScale), CRC);
}
}   // namespace ns_BSLightingShaderMaterialParallaxOcc_ComputeCRC32

// @f4 0x142828bf0  bsshader/shaders/BSLightingShaderMaterial.cpp:2209
namespace ns_BSLightingShaderMaterialParallaxOcc_ClearTextures {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// A derived part with one counted pointer at +0xc0; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct BSLightingShaderMaterialParallaxOcc : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialParallaxOcc_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets the counted pointer at +0xc0 to null, releasing what it
// held (store before release; the count's decrement and the deletion at zero written out).
void BSLightingShaderMaterialParallaxOcc::BSLightingShaderMaterialParallaxOcc_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		if (_InterlockedDecrement(&old->m_refCount) == 0) {
			old->DeleteThis();
		}
	}
}
}   // namespace ns_BSLightingShaderMaterialParallaxOcc_ClearTextures

// @f4 0x142828c40  bsshader/shaders/BSLightingShaderMaterial.cpp:1994
namespace ns_BSLightingShaderMaterialParallaxOcc_GetTextures {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class NiTexture;
class BSTextureSet;
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    NiTexture* spLookupTexture_m_pObject;
    void* unk70;
    BSTextureSet* spTextureSet_m_pObject;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialParallaxOcc@@)
class BSLightingShaderMaterialParallaxOcc : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* heightTexture;  // C0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the parallax-occlusion height map, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialParallaxOcc* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->heightTexture) {
        textures[count++] = material->heightTexture;
    }
    return count;
}
}   // namespace ns_BSLightingShaderMaterialParallaxOcc_GetTextures

// @f4 0x142828cb0  bsshader/shaders/BSLightingShaderMaterial.cpp:2220
int BSLightingShaderMaterialParallaxOcc_GetFeature(void* self) { return 7; }

// @f4 0x142828cc0  bsshader/shaders/BSLightingShaderMaterial.cpp:2230
namespace ns_BSLightingShaderMaterialParallaxOcc_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSLightingShaderMaterialParallaxOcc@@); the fields this function streams
class NiTexture;
class BSTextureSet;

void BSLightingShaderMaterialBase_SaveBinary(BSLightingShaderMaterialParallaxOcc* object, NiStream& stream);  // the base material's SaveBinary

// src: modding community (BSShaderMaterial::SaveBinary, slot 12, overridden by BSLightingShaderMaterialParallaxOcc) and RTTI. Streams the base part, then
// 2 fields in the order the format keeps them.
void SaveBinary(BSLightingShaderMaterialParallaxOcc* object, NiStream& kStream)
{
    BSLightingShaderMaterialBase_SaveBinary(object, kStream);
    PairSaveBinary(kStream, object->fParallaxOccMaxPasses);
    PairSaveBinary(kStream, object->fParallaxOccScale);
}
}   // namespace ns_BSLightingShaderMaterialParallaxOcc_SaveBinary

// @f4 0x142828d40  bsshader/shaders/BSLightingShaderMaterial.cpp:2242
namespace ns_BSLightingShaderMaterialParallaxOcc_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSLightingShaderMaterialParallaxOcc@@); the fields this function streams
class NiTexture;
class BSTextureSet;

void BSLightingShaderMaterialBase_LoadBinary(BSLightingShaderMaterialParallaxOcc* object, NiStream& stream);  // the base material's LoadBinary

// src: modding community (BSShaderMaterial::LoadBinary, slot 13, overridden by BSLightingShaderMaterialParallaxOcc) and RTTI. Streams the base part, then
// 2 fields in the order the format keeps them.
void LoadBinary(BSLightingShaderMaterialParallaxOcc* object, NiStream& kStream)
{
    BSLightingShaderMaterialBase_LoadBinary(object, kStream);
    PairLoadBinary(kStream, object->fParallaxOccMaxPasses);
    PairLoadBinary(kStream, object->fParallaxOccScale);
}
}   // namespace ns_BSLightingShaderMaterialParallaxOcc_LoadBinary

// @f4 0x142828dc0  bsshader/shaders/BSLightingShaderMaterial.cpp:2178
namespace ns_BSLightingShaderMaterialParallaxOcc_OnPrefetchTextures {
class BSTextureSet;
// Two constant tables of texture slots (read-only data): five entries shared by the material classes, then this
// class's own one.
extern const int BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures[];
extern const int ctextures_BSLightingShaderMaterial_4[];

// Registers a table of slots of the material with the given object.
void BSTextureSet_AttemptPrefetch(void* a_target, void* a_source, const int* a_slots, int a_count, int a_flags);

// A BSLightingShaderMaterialDismemberment as this method sees it: nothing of its own is read.
struct BSLightingShaderMaterialParallaxOcc
{
	void BSLightingShaderMaterialParallaxOcc_OnPrefetchTextures(void* a_source, void* a_target);
};

// Registers the material's texture slots: the five shared ones, then the class's own one.
void BSLightingShaderMaterialParallaxOcc::BSLightingShaderMaterialParallaxOcc_OnPrefetchTextures(void* apOutHandles, void* apTextureSet)
{
	BSTextureSet_AttemptPrefetch(apTextureSet, apOutHandles, BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures, 5, 0);
	BSTextureSet_AttemptPrefetch(apTextureSet, apOutHandles, ctextures_BSLightingShaderMaterial_4, 1, 0);
}
}   // namespace ns_BSLightingShaderMaterialParallaxOcc_OnPrefetchTextures

// @f4 0x142828e20  bsshader/shaders/BSLightingShaderMaterial.cpp:2190
namespace ns_BSLightingShaderMaterialParallaxOcc_OnLoadTextureSet {


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class BSTextureSet
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual void GetTextureFilename();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// A BSLightingShaderMaterialDismemberment as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures does the base textures), then the texture pointer at +0xc0.
struct BSLightingShaderMaterialParallaxOcc : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures(BSTextureSet* a_target);
	void BSLightingShaderMaterialParallaxOcc_OnLoadTextureSet(BSTextureSet* a_target);
};

// Hands the material's textures to the target: the base part's first, then the texture at +0xc0 as slot 3.
void BSLightingShaderMaterialParallaxOcc::BSLightingShaderMaterialParallaxOcc_OnLoadTextureSet(BSTextureSet* apTextureSet)
{
	BSLightingShaderMaterialBase_LoadBaseTextures(apTextureSet);
	apTextureSet->Unk2B(3, &m_objectC0, 0);
}
}   // namespace ns_BSLightingShaderMaterialParallaxOcc_OnLoadTextureSet

// @f4 0x142828e60  bsshader/shaders/BSLightingShaderMaterial.cpp:2199
namespace ns_BSLightingShaderMaterialParallaxOcc_OnLoadTextureSet_BSResource {


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class BSTextureSet
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual void GetTextureFilename();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// The texture names the material's textures are loaded from (one entry a slot; the type of an entry is not known).
struct MaterialTextureNames
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
};

// A BSLightingShaderMaterialDismemberment as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures_BSResource loads the base textures), then the texture pointer at +0xc0.
struct BSLightingShaderMaterialParallaxOcc : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures_BSResource(BSTextureSet* a_target, MaterialTextureNames* a_names);
	void BSLightingShaderMaterialParallaxOcc_OnLoadTextureSet_BSResource(BSTextureSet* a_target, MaterialTextureNames* a_names);
};

// Loads the material's textures through the target: the base part's first, then the texture at +0xc0 from the
// name of slot 3.
void BSLightingShaderMaterialParallaxOcc::BSLightingShaderMaterialParallaxOcc_OnLoadTextureSet_BSResource(BSTextureSet* apTextureSet, MaterialTextureNames* apInHandles)
{
	BSLightingShaderMaterialBase_LoadBaseTextures_BSResource(apTextureSet, apInHandles);
	apTextureSet->Unk2A(&apInHandles->m_unk18, 3, &m_objectC0, false);
}
}   // namespace ns_BSLightingShaderMaterialParallaxOcc_OnLoadTextureSet_BSResource

// @f4 0x142828ec0  bsshader/shaders/BSLightingShaderMaterial.cpp:2361
namespace ns_BSLightingShaderMaterialDismemberment_ctor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// src: RTTI (??_7BSLightingShaderMaterialDismemberment@@6B@ at BSLightingShaderMaterialDismemberment_vftable, the vtable this constructor installs).
extern void* BSLightingShaderMaterialDismemberment_vftable;

// The default texture (a counted object held in a global).
extern NiRefObject* BSGraphics_gState_pDefaultHeightMap_m_pObject;

// A BSLightingShaderMaterialDismemberment: the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0.
struct BSLightingShaderMaterialDismemberment : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();
	BSLightingShaderMaterialDismemberment* BSLightingShaderMaterialDismemberment_ctor();
};

// The constructor written out: builds the base part, installs the class's vtable, then points the texture at +0xc0
// at the default texture, raising its count.
BSLightingShaderMaterialDismemberment* BSLightingShaderMaterialDismemberment::BSLightingShaderMaterialDismemberment_ctor()
{
	BSLightingShaderMaterialBase_ctor();
	m_unk00 = &BSLightingShaderMaterialDismemberment_vftable;
	m_objectC0.m_object = BSGraphics_gState_pDefaultHeightMap_m_pObject;
	NiRefObject* object = BSGraphics_gState_pDefaultHeightMap_m_pObject;
	if (object) {
		_InterlockedIncrement(&object->m_refCount);
	}
	m_objectC0.m_object = object;
	return this;
}
}   // namespace ns_BSLightingShaderMaterialDismemberment_ctor

// @f4 0x142828f10  bsshader/shaders/BSLightingShaderMaterial.cpp:2368
namespace ns_BSLightingShaderMaterialDismemberment_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialDismemberment@@6B@ at BSLightingShaderMaterialDismemberment_vftable, the vtable this teardown installs).
extern void* BSLightingShaderMaterialDismemberment_vftable;

// A BSLightingShaderMaterialDismemberment: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then one counted texture
// pointer at +0xc0.
struct BSLightingShaderMaterialDismemberment : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0

	void* BSLightingShaderMaterialDismemberment_dtor();
	void* BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0xc0 to null, runs its destructor,
// then the base part's teardown (its result returned).
void* BSLightingShaderMaterialDismemberment::BSLightingShaderMaterialDismemberment_dtor()
{
	m_unk00 = &BSLightingShaderMaterialDismemberment_vftable;
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		old->DecRefCount();
	}
	m_objectC0.Release();
	return BSLightingShaderMaterialBase_dtor();
}
}   // namespace ns_BSLightingShaderMaterialDismemberment_dtor

// @f4 0x142829010  bsshader/shaders/BSLightingShaderMaterial.cpp:2387
namespace ns_BSLightingShaderMaterialDismemberment_CopyMembers {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// The derived part adds one counted pointer at +0xc0.
struct CountedCopyC0 : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialDismemberment_CopyMembers(const CountedCopyC0& a_other);
};

// Copies the base part through BSLightingShaderMaterialBase_CopyMembers, then assigns the counted pointer at +0xc0 (skipped when equal; the new
// object's count is raised, it is stored, the old one released).
void CountedCopyC0::BSLightingShaderMaterialDismemberment_CopyMembers(const CountedCopyC0& apSource)
{
	BSLightingShaderMaterialBase_CopyMembers(apSource);
	NiRefObject* old = m_objectC0.m_object;
	NiRefObject* object = apSource.m_objectC0.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace ns_BSLightingShaderMaterialDismemberment_CopyMembers

// @f4 0x142829070  bsshader/shaders/BSLightingShaderMaterial.cpp:2424
namespace ns_BSLightingShaderMaterialDismemberment_ComputeCRC32 {
// BSLightingShaderMaterialDismemberment::ComputeCRC32  // src: PDB 1.10.155

// src: PDB 1.10.155
struct BSTextureSetVTable
{
    void* slots[42];
};

// src: PDB 1.10.155
struct BSTextureSet
{
    BSTextureSetVTable* vtable;
};

// src: PDB 1.10.155
struct BSLightingShaderMaterialDismemberment
{
    char pad[0x78];
    BSTextureSet* spTextureSet;  // 0x78
};

unsigned int BSLightingShaderMaterialBase_ComputeCRC32(BSLightingShaderMaterialDismemberment* self, unsigned int auiUnique, bool aCombining);
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* filename, int caseMode, unsigned int initial);

unsigned int BSLightingShaderMaterialDismemberment_ComputeCRC32(BSLightingShaderMaterialDismemberment* self, unsigned int auiUnique, bool aCombining)
{
    unsigned int result = BSLightingShaderMaterialBase_ComputeCRC32(self, auiUnique, aCombining);
    BSTextureSet* textureSet = self->spTextureSet;
    unsigned int crc = result;
    if (textureSet != nullptr)
    {
        typedef const char* (*GetTextureFilenameFn)(BSTextureSet*, int);
        const char* filename = ((GetTextureFilenameFn)textureSet->vtable->slots[41])(textureSet, 3);
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, filename, BSCRC32::FORCE_CASE_UPPER, crc);
        return crc;
    }
    return result;
}
}   // namespace ns_BSLightingShaderMaterialDismemberment_ComputeCRC32

// @f4 0x1428290d0  bsshader/shaders/BSLightingShaderMaterial.cpp:2472
namespace ns_BSLightingShaderMaterialDismemberment_ClearTextures {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// A derived part with one counted pointer at +0xc0; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct BSLightingShaderMaterialDismemberment : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialDismemberment_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets the counted pointer at +0xc0 to null, releasing what it
// held (store before release; the count's decrement and the deletion at zero written out).
void BSLightingShaderMaterialDismemberment::BSLightingShaderMaterialDismemberment_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		if (_InterlockedDecrement(&old->m_refCount) == 0) {
			old->DeleteThis();
		}
	}
}
}   // namespace ns_BSLightingShaderMaterialDismemberment_ClearTextures

// @f4 0x142829120  bsshader/shaders/BSLightingShaderMaterial.cpp:2345
namespace ns_BSLightingShaderMaterialDismemberment_GetTextures {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class NiTexture;
class BSTextureSet;
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    NiTexture* spLookupTexture_m_pObject;
    void* unk70;
    BSTextureSet* spTextureSet_m_pObject;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialDismemberment@@)
class BSLightingShaderMaterialDismemberment : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* dismemberTexture;  // C0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then its extra texture (reasoned name), each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialDismemberment* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->dismemberTexture) {
        textures[count++] = material->dismemberTexture;
    }
    return count;
}
}   // namespace ns_BSLightingShaderMaterialDismemberment_GetTextures

// @f4 0x142829190  bsshader/shaders/BSLightingShaderMaterial.cpp:2483
int BSLightingShaderMaterialDismemberment_GetFeature(void* self) { return 20; }

// @f4 0x1428291a0  bsshader/shaders/BSLightingShaderMaterial.cpp:2493
namespace ns_BSLightingShaderMaterialDismemberment_SaveBinary {
void BSLightingShaderMaterialBase_SaveBinary();

void BSLightingShaderMaterialDismemberment_SaveBinary(void)
{
    BSLightingShaderMaterialBase_SaveBinary();
    return;
}
}   // namespace ns_BSLightingShaderMaterialDismemberment_SaveBinary

// @f4 0x1428291b0  bsshader/shaders/BSLightingShaderMaterial.cpp:2503
namespace ns_BSLightingShaderMaterialDismemberment_LoadBinary {
void BSLightingShaderMaterialBase_LoadBinary();

void BSLightingShaderMaterialDismemberment_LoadBinary(void)
{
    BSLightingShaderMaterialBase_LoadBinary();
    return;
}
}   // namespace ns_BSLightingShaderMaterialDismemberment_LoadBinary

// @f4 0x1428291c0  bsshader/shaders/BSLightingShaderMaterial.cpp:2434
namespace ns_BSLightingShaderMaterialDismemberment_OnPrefetchTextures {
class BSTextureSet;
// Two constant tables of texture slots (read-only data): five entries shared by the material classes, then this
// class's own one.
extern const int BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures[];
extern const int ctextures_BSLightingShaderMaterial_5[];

// Registers a table of slots of the material with the given object.
void BSTextureSet_AttemptPrefetch(void* a_target, void* a_source, const int* a_slots, int a_count, int a_flags);

// A BSLightingShaderMaterialFace as this method sees it: nothing of its own is read.
struct BSLightingShaderMaterialDismemberment
{
	void BSLightingShaderMaterialDismemberment_OnPrefetchTextures(void* a_source, void* a_target);
};

// Registers the material's texture slots: the five shared ones, then the class's own one.
void BSLightingShaderMaterialDismemberment::BSLightingShaderMaterialDismemberment_OnPrefetchTextures(void* apOutHandles, void* apTextureSet)
{
	BSTextureSet_AttemptPrefetch(apTextureSet, apOutHandles, BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures, 5, 0);
	BSTextureSet_AttemptPrefetch(apTextureSet, apOutHandles, ctextures_BSLightingShaderMaterial_5, 1, 0);
}
}   // namespace ns_BSLightingShaderMaterialDismemberment_OnPrefetchTextures

// @f4 0x142829220  bsshader/shaders/BSLightingShaderMaterial.cpp:2446
namespace ns_BSLightingShaderMaterialDismemberment_OnLoadTextureSet {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class BSTextureSet
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual void GetTextureFilename();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// A texture as the material sees it: a counted object with a word of flags at +0x18.
class MaterialTexture : public NiRefObject
{
public:
	void* m_unk10;  // 10
	unsigned int m_flags18;  // 18
};

// A BSLightingShaderMaterialFace as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures does the base textures), then the texture pointer at +0xc0.
struct BSLightingShaderMaterialDismemberment : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures(BSTextureSet* a_target);
	void BSLightingShaderMaterialDismemberment_OnLoadTextureSet(BSTextureSet* a_target);
};

// Hands the material's textures to the target: the base part's first, then the texture at +0xc0 as slot 3; then flag 0x40 of that texture is cleared.
void BSLightingShaderMaterialDismemberment::BSLightingShaderMaterialDismemberment_OnLoadTextureSet(BSTextureSet* apTextureSet)
{
	BSLightingShaderMaterialBase_LoadBaseTextures(apTextureSet);
	apTextureSet->Unk2B(3, &m_objectC0, 0);
	if (m_objectC0.m_object) {
		static_cast<MaterialTexture*>(m_objectC0.m_object)->m_flags18 &= ~0x40;
	}
}
}   // namespace ns_BSLightingShaderMaterialDismemberment_OnLoadTextureSet

// @f4 0x142829270  bsshader/shaders/BSLightingShaderMaterial.cpp:2459
namespace ns_BSLightingShaderMaterialDismemberment_OnLoadTextureSet_BSResource {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class BSTextureSet
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual void GetTextureFilename();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// A texture as the material sees it: a counted object with a word of flags at +0x18.
class MaterialTexture : public NiRefObject
{
public:
	void* m_unk10;  // 10
	unsigned int m_flags18;  // 18
};

// The texture names the material's textures are loaded from (one entry a slot; the type of an entry is not known).
struct MaterialTextureNames
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
};

// A BSLightingShaderMaterialFace as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures_BSResource loads the base textures), then the texture pointer at +0xc0.
struct BSLightingShaderMaterialDismemberment : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures_BSResource(BSTextureSet* a_target, MaterialTextureNames* a_names);
	void BSLightingShaderMaterialDismemberment_OnLoadTextureSet_BSResource(BSTextureSet* a_target, MaterialTextureNames* a_names);
};

// Loads the material's textures through the target: the base part's first, then the texture at +0xc0 from the
// name of slot 3; then flag 0x40 of that texture is cleared.
void BSLightingShaderMaterialDismemberment::BSLightingShaderMaterialDismemberment_OnLoadTextureSet_BSResource(BSTextureSet* apTextureSet, MaterialTextureNames* apInHandles)
{
	BSLightingShaderMaterialBase_LoadBaseTextures_BSResource(apTextureSet, apInHandles);
	apTextureSet->Unk2A(&apInHandles->m_unk18, 3, &m_objectC0, false);
	if (m_objectC0.m_object) {
		static_cast<MaterialTexture*>(m_objectC0.m_object)->m_flags18 &= ~0x40;
	}
}
}   // namespace ns_BSLightingShaderMaterialDismemberment_OnLoadTextureSet_BSResource

// @f4 0x1428292e0  bsshader/shaders/BSLightingShaderMaterial.cpp:2584
namespace ns_BSLightingShaderMaterialFace_ctor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// src: RTTI (??_7BSLightingShaderMaterialFace@@6B@ at BSLightingShaderMaterialFace_vftable, the vtable this constructor installs).
extern void* BSLightingShaderMaterialFace_vftable;

// The default texture (a counted object held in a global).
extern NiRefObject* BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;

// A BSLightingShaderMaterialFace: the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0.
struct BSLightingShaderMaterialFace : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();
	BSLightingShaderMaterialFace* BSLightingShaderMaterialFace_ctor();
};

// The constructor written out: builds the base part, installs the class's vtable, then points the texture at +0xc0
// at the default texture, raising its count.
BSLightingShaderMaterialFace* BSLightingShaderMaterialFace::BSLightingShaderMaterialFace_ctor()
{
	BSLightingShaderMaterialBase_ctor();
	m_unk00 = &BSLightingShaderMaterialFace_vftable;
	m_objectC0.m_object = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
	NiRefObject* object = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
	if (object) {
		_InterlockedIncrement(&object->m_refCount);
	}
	m_objectC0.m_object = object;
	return this;
}
}   // namespace ns_BSLightingShaderMaterialFace_ctor

// @f4 0x142829330  bsshader/shaders/BSLightingShaderMaterial.cpp:2591
namespace ns_BSLightingShaderMaterialFace_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialFace@@6B@ at BSLightingShaderMaterialFace_vftable, the vtable this teardown installs).
extern void* BSLightingShaderMaterialFace_vftable;

// A BSLightingShaderMaterialFace: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then one counted texture
// pointer at +0xc0.
struct BSLightingShaderMaterialFace : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0

	void* BSLightingShaderMaterialFace_dtor();
	void* BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0xc0 to null, runs its destructor,
// then the base part's teardown (its result returned).
void* BSLightingShaderMaterialFace::BSLightingShaderMaterialFace_dtor()
{
	m_unk00 = &BSLightingShaderMaterialFace_vftable;
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		old->DecRefCount();
	}
	m_objectC0.Release();
	return BSLightingShaderMaterialBase_dtor();
}
}   // namespace ns_BSLightingShaderMaterialFace_dtor

// @f4 0x142829430  bsshader/shaders/BSLightingShaderMaterial.cpp:2610
namespace ns_BSLightingShaderMaterialFace_CopyMembers {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// The derived part adds one counted pointer at +0xc0.
struct CountedCopyC0B : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialFace_CopyMembers(const CountedCopyC0B& a_other);
};

// Copies the base part through BSLightingShaderMaterialBase_CopyMembers, then assigns the counted pointer at +0xc0 (skipped when equal; the new
// object's count is raised, it is stored, the old one released).
void CountedCopyC0B::BSLightingShaderMaterialFace_CopyMembers(const CountedCopyC0B& apSource)
{
	BSLightingShaderMaterialBase_CopyMembers(apSource);
	NiRefObject* old = m_objectC0.m_object;
	NiRefObject* object = apSource.m_objectC0.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace ns_BSLightingShaderMaterialFace_CopyMembers

// @f4 0x142829490  bsshader/shaders/BSLightingShaderMaterial.cpp:2636
namespace ns_BSLightingShaderMaterialFace_ComputeCRC32 {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The texture set a material holds at +0x78 (a counted object): the virtual at slot 0x29 (+0x148) returns the name
// of a texture slot. The other virtuals are declared by placeholder names.
class BSTextureSet : public NiRefObject
{
public:
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual const char* GetTextureFilename(int a_slot);
};

// Folds a string into a running hash value.
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* a_hash, const char* a_string, int a_mode, unsigned int a_seed);

// A BSLightingShaderMaterialFace as this method sees it: the base material part (its own hash
// BSLightingShaderMaterialBase_ComputeCRC32), the texture set at +0x78 in it.
struct BSLightingShaderMaterialFace : CountedCopyBase
{
	unsigned int BSLightingShaderMaterialBase_ComputeCRC32();
	unsigned int BSLightingShaderMaterialFace_ComputeCRC32();
};

// The material's hash: the base part's, then folded with the name of the texture set's slot 5 when there is a
// texture set.
unsigned int BSLightingShaderMaterialFace::BSLightingShaderMaterialFace_ComputeCRC32()
{
	unsigned int CRC = BSLightingShaderMaterialBase_ComputeCRC32();
	if (m_object78.m_object) {
		BSCRC32_GenerateCRC_char_ForceCaseMode(&CRC, static_cast<BSTextureSet*>(m_object78.m_object)->GetTextureFilename(5), 2, CRC);
	}
	return CRC;
}
}   // namespace ns_BSLightingShaderMaterialFace_ComputeCRC32

// @f4 0x1428294f0  bsshader/shaders/BSLightingShaderMaterial.cpp:2717
namespace ns_BSLightingShaderMaterialFace_ClearTextures {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// A derived part with one counted pointer at +0xc0; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct BSLightingShaderMaterialFace : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialFace_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets the counted pointer at +0xc0 to null, releasing what it
// held (store before release; the count's decrement and the deletion at zero written out).
void BSLightingShaderMaterialFace::BSLightingShaderMaterialFace_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		if (_InterlockedDecrement(&old->m_refCount) == 0) {
			old->DeleteThis();
		}
	}
}
}   // namespace ns_BSLightingShaderMaterialFace_ClearTextures

// @f4 0x142829540  bsshader/shaders/BSLightingShaderMaterial.cpp:2730
namespace ns_BSLightingShaderMaterialFace_GetTextures {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class NiTexture;
class BSTextureSet;
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    NiTexture* spLookupTexture_m_pObject;
    void* unk70;
    BSTextureSet* spTextureSet_m_pObject;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialFace@@)
class BSLightingShaderMaterialFace : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* faceTexture;  // C0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then its extra face texture (reasoned name), each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialFace* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->faceTexture) {
        textures[count++] = material->faceTexture;
    }
    return count;
}
}   // namespace ns_BSLightingShaderMaterialFace_GetTextures

// @f4 0x1428295b0  bsshader/shaders/BSLightingShaderMaterial.cpp:2746
int BSLightingShaderMaterialFace_GetFeature(void* self) { return 4; }

// @f4 0x1428295c0  bsshader/shaders/BSLightingShaderMaterial.cpp:2648
extern char ctextures_BSLightingShaderMaterial_6[];
void* BSTextureSet_AttemptPrefetch(void* a, void* b, void* table, uint32_t count, uint32_t flags);

// Calls BSTextureSet_AttemptPrefetch for the third argument with the 6-entry table at 0x143096828.
void* BSLightingShaderMaterialFace_OnPrefetchTextures(void* unused1, void* b, void* a)
{
    return BSTextureSet_AttemptPrefetch(a, b, ctextures_BSLightingShaderMaterial_6, 6, 0);
}

// @f4 0x1428295f0  bsshader/shaders/BSLightingShaderMaterial.cpp:2668
namespace ns_BSLightingShaderMaterialFace_OnLoadTextureSet {
// src: PC_PDB_2019 0x1428295f0 (declaration types; members are read and written at byte offsets)

extern uint64_t BSGraphics_gState_pDefaultTextureWhite_m_pObject;
extern uint64_t BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;

void BSLightingShaderMaterialFace_OnLoadTextureSet(uint8_t* self, uint8_t* apTextureSet)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t interlockedDecrement;
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(apTextureSet) + 0x158))(apTextureSet, 0, (self + 0x48), (uint8_t)0x1);
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(apTextureSet) + 0x158))(apTextureSet, (0 + 1), (self + 0x50), 0);
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(apTextureSet) + 0x158))(apTextureSet, (0 + 2), (self + 0x58), 0);
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(apTextureSet) + 0x158))(apTextureSet, (0 + 7), (self + 0x60), 0);
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(apTextureSet) + 0x158))(apTextureSet, 3, (self + 0x68), (uint8_t)0x1);
    t0 = *(uint64_t *)&((fields::BSLightingShaderMaterialFace *)self)->spSmoothnessSpecMaskTexture_m_pObject;
    if ((t0 == BSGraphics_gState_pDefaultTextureNormalMap_m_pObject)) {
        t1 = BSGraphics_gState_pDefaultTextureWhite_m_pObject;
        if ((t0 != t1)) {
            if ((t1 != (uint64_t)0)) {
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
                v0 = t1;
            } else {
                v0 = (uint64_t)0;
            }
            *(uint64_t *)&((fields::BSLightingShaderMaterialFace *)self)->spSmoothnessSpecMaskTexture_m_pObject = v0;
            if ((t0 != (uint64_t)0)) {
                interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
                if ((interlockedDecrement == 0)) {
                    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
                }
            }
        }
    }
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(apTextureSet) + 0x158))(apTextureSet, (0 + 5), (self + 0xc0), 0);
}
}   // namespace ns_BSLightingShaderMaterialFace_OnLoadTextureSet

// @f4 0x1428296e0  bsshader/shaders/BSLightingShaderMaterial.cpp:2692
namespace ns_BSLightingShaderMaterialFace_OnLoadTextureSet_BSResource {
struct BSTextureSet;
struct BSLightingShaderMaterialFace;
struct Object3;
struct NiTexture;
struct Object5;

struct BSTextureSet
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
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
    virtual void GetTextureFilename();
    virtual void vf42(void*, int, void*, unsigned char);
    virtual void vf43(int, void*, unsigned char);
};

struct BSLightingShaderMaterialFace
{
    uint8_t pad0[0x48];
    unsigned char m48;
    uint8_t pad49[0x7];
    unsigned char m50;
    uint8_t pad51[0x7];
    unsigned char m58;
    uint8_t pad59[0x7];
    NiTexture* spSmoothnessSpecMaskTexture;
    unsigned char m68;
    uint8_t pad69[0x57];
    unsigned char mc0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct NiTexture
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object5
{
    uint8_t pad0[0x28];
    unsigned char m28;
};

extern NiTexture* BSGraphics_gState_pDefaultTextureWhite_m_pObject;
extern NiTexture* BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;

void BSLightingShaderMaterialFace_OnLoadTextureSet_BSResource(BSLightingShaderMaterialFace* apArg1, BSTextureSet* apTextureSet, Object5* apInHandles)
{
    apTextureSet->vf43(0, &apArg1->m48, 1);
    apTextureSet->vf43(1, &apArg1->m50, 0);
    apTextureSet->vf43(2, &apArg1->m58, 0);
    apTextureSet->vf43(7, &apArg1->spSmoothnessSpecMaskTexture, 0);
    apTextureSet->vf43(3, &apArg1->m68, 1);

    NiTexture* oldTexture = apArg1->spSmoothnessSpecMaskTexture;
    if (oldTexture == BSGraphics_gState_pDefaultTextureNormalMap_m_pObject)
    {
        NiTexture* newTexture = BSGraphics_gState_pDefaultTextureWhite_m_pObject;
        if (oldTexture != newTexture)
        {
            if (newTexture != 0)
            {
                _InterlockedIncrement((long*)&newTexture->m_uiRefCount);
            }
            apArg1->spSmoothnessSpecMaskTexture = newTexture;
            if (oldTexture != 0)
            {
                long count0 = _InterlockedDecrement((long*)&oldTexture->m_uiRefCount);
                if (count0 == 0)
                {
                    oldTexture->DeleteThis();
                }
            }
        }
    }

    apTextureSet->vf42(&apInHandles->m28, 5, &apArg1->mc0, 0);
}
}   // namespace ns_BSLightingShaderMaterialFace_OnLoadTextureSet_BSResource

// @f4 0x1428297f0  bsshader/shaders/BSLightingShaderMaterial.cpp:2822
namespace ns_BSLightingShaderMaterialSkinTint_ctor {
struct BSLightingShaderMaterialSkinTint
{
	void** pVtable;
	char pad08[0xb8];
	unsigned __int64 uc0;
	unsigned __int64 uc8;
};
extern void* BSLightingShaderMaterialSkinTint_vftable[];
void BSLightingShaderMaterialBase_ctor(BSLightingShaderMaterialSkinTint* apThis);

BSLightingShaderMaterialSkinTint* BSLightingShaderMaterialSkinTint_ctor(BSLightingShaderMaterialSkinTint* apThis)
{
	BSLightingShaderMaterialBase_ctor(apThis);
	apThis->pVtable = BSLightingShaderMaterialSkinTint_vftable;
	apThis->uc0 = 0;
	apThis->uc8 = 0;
	return apThis;
}
}   // namespace ns_BSLightingShaderMaterialSkinTint_ctor

// @f4 0x142829830  bsshader/shaders/BSLightingShaderMaterial.cpp:2829
namespace ns_BSLightingShaderMaterialSkinTint_dtor {
struct BSLightingShaderMaterialSkinTint {
    void* m_value;
};

extern "C" char BSLightingShaderMaterialSkinTint_vftable;
extern "C" void BSLightingShaderMaterialBase_dtor(BSLightingShaderMaterialSkinTint*);
void BSLightingShaderMaterialSkinTint_dtor(BSLightingShaderMaterialSkinTint* self) { self->m_value = &BSLightingShaderMaterialSkinTint_vftable; BSLightingShaderMaterialBase_dtor(self); }
}   // namespace ns_BSLightingShaderMaterialSkinTint_dtor

// @f4 0x142829850  bsshader/shaders/BSLightingShaderMaterial.cpp:2837
namespace ns_BSLightingShaderMaterialSkinTint_Create {
// The shared memory manager and its initialisation state.  src: shared header note
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;

extern "C" uint8_t BSLightingShaderMaterialSkinTint_vftable[];  // src: RTTI - BSLightingShaderMaterialSkinTint vtable
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void BSLightingShaderMaterialBase_ctor(void* material);

// One lighting shader material: its vtable and the two payload pointers the
// factory clears.  src: RTTI (??_7BSLightingShaderMaterialSkinTint@@6B@)
struct BSLightingShaderMaterialSkinTint
{
    void* m_pVtable;          // 0x00
    uint8_t m_auGap08[0xb8];  // 0x08
    void* m_pPayloadC0;       // 0xc0
    void* m_pPayloadC8;       // 0xc8
};

// Allocates and constructs a skin-tint lighting material, or returns NULL.
// src: RTTI (??_7BSLightingShaderMaterialSkinTint@@6B@)
BSLightingShaderMaterialSkinTint* BSLightingShaderMaterialSkinTint_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSLightingShaderMaterialSkinTint* material =
        (BSLightingShaderMaterialSkinTint*)((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(0xd0, 0, false);

    if (material != NULL)
    {
        BSLightingShaderMaterialBase_ctor(material);
        material->m_pVtable = BSLightingShaderMaterialSkinTint_vftable;
        material->m_pPayloadC0 = NULL;
        material->m_pPayloadC8 = NULL;
        return material;
    }

    return NULL;
}
}   // namespace ns_BSLightingShaderMaterialSkinTint_Create

// @f4 0x1428298d0  bsshader/shaders/BSLightingShaderMaterial.cpp:2847
namespace ns_BSLightingShaderMaterialSkinTint_CopyMembers {

struct BSLightingShaderMaterialSkinTint {
    char unknown[0xc0];
    NiColorA tintColor;

    void CopyMembers(const BSLightingShaderMaterialSkinTint& source);
};

void BSLightingShaderMaterialBase_CopyMembers(BSLightingShaderMaterialSkinTint* destination,
                   const BSLightingShaderMaterialSkinTint& source);

void BSLightingShaderMaterialSkinTint::CopyMembers(const BSLightingShaderMaterialSkinTint& apSource)
{
    BSLightingShaderMaterialBase_CopyMembers(this, apSource);
    tintColor = apSource.tintColor;
}
}   // namespace ns_BSLightingShaderMaterialSkinTint_CopyMembers

// @f4 0x142829930  bsshader/shaders/BSLightingShaderMaterial.cpp:2878
namespace ns_BSLightingShaderMaterialSkinTint_ComputeCRC32 {
struct BSLightingShaderMaterialSkinTint {
    char pad00[0xc0];
    char key[0x10];  // C0
};
uint32_t BSLightingShaderMaterialBase_ComputeCRC32(void* object);
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);

// Checksum of the 16-byte key at +0xc0, seeded with BSLightingShaderMaterialBase_ComputeCRC32's value.
uint32_t BSLightingShaderMaterialSkinTint_ComputeCRC32(BSLightingShaderMaterialSkinTint* object)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, object->key, 0x10, BSLightingShaderMaterialBase_ComputeCRC32(object));
    return result;
}
}   // namespace ns_BSLightingShaderMaterialSkinTint_ComputeCRC32

// @f4 0x142829970  bsshader/shaders/BSLightingShaderMaterial.cpp:2887
int BSLightingShaderMaterialSkinTint_GetFeature(void* self) { return 5; }

// @f4 0x142829980  bsshader/shaders/BSLightingShaderMaterial.cpp:2897
namespace ns_BSLightingShaderMaterialSkinTint_SaveBinary {


void BSLightingShaderMaterialBase_SaveBinary(BSLightingShaderMaterialSkinTint* material, NiStream* stream);
void NiColorA_SaveBinary(const NiColorA* tint, NiStream* stream);

void BSLightingShaderMaterialSkinTint_SaveBinary(BSLightingShaderMaterialSkinTint* material, NiStream& kStream) {
    BSLightingShaderMaterialBase_SaveBinary(material, &kStream);
    NiColorA_SaveBinary(&material->kTintColor, &kStream);
}
}   // namespace ns_BSLightingShaderMaterialSkinTint_SaveBinary

// @f4 0x1428299c0  bsshader/shaders/BSLightingShaderMaterial.cpp:2908
namespace ns_BSLightingShaderMaterialSkinTint_LoadBinary {


struct BSLightingShaderMaterialSkinTint {
    char base[0xc0];
    NiColorA kTintColor;
};

extern void BSLightingShaderMaterialBase_LoadBinary(BSLightingShaderMaterialSkinTint*, NiStream*);
extern void NiColorA_LoadBinary(NiColorA*, NiStream*);

void BSLightingShaderMaterialSkinTint_LoadBinary(BSLightingShaderMaterialSkinTint* material, NiStream& kStream)
{
    BSLightingShaderMaterialBase_LoadBinary(material, &kStream);
    NiColorA_LoadBinary(&material->kTintColor, &kStream);
}
}   // namespace ns_BSLightingShaderMaterialSkinTint_LoadBinary

// @f4 0x142829a00  bsshader/shaders/BSLightingShaderMaterial.cpp:2999
namespace ns_BSLightingShaderMaterialHairTint_ctor {
struct BSLightingShaderMaterialHairTint
{
    const void* dispatch;
    uint8_t baseMaterial[0xb8];
    float kTintColor_r;
    float kTintColor_g;
    float kTintColor_b;
};

extern const void* BSLightingShaderMaterialHairTint_vftable[];
extern const float NiColor_WHITE;
extern const float NiColor_WHITE_g;
extern const float NiColor_WHITE_b;
void BSLightingShaderMaterialBase_ctor(BSLightingShaderMaterialHairTint* material);

BSLightingShaderMaterialHairTint* BSLightingShaderMaterialHairTint_ctor(BSLightingShaderMaterialHairTint* material)
{
    BSLightingShaderMaterialBase_ctor(material);
    material->dispatch = BSLightingShaderMaterialHairTint_vftable;
    memcpy(&material->kTintColor_r, &NiColor_WHITE, sizeof(float));
    memcpy(&material->kTintColor_g, &NiColor_WHITE_g, sizeof(float));
    memcpy(&material->kTintColor_b, &NiColor_WHITE_b, sizeof(float));
    return material;
}
}   // namespace ns_BSLightingShaderMaterialHairTint_ctor

// @f4 0x142829a50  bsshader/shaders/BSLightingShaderMaterial.cpp:3007
namespace ns_BSLightingShaderMaterialHairTint_Create {
extern uint8_t BSLightingShaderMaterialHairTint_vftable[];
extern uint32_t NiColor_WHITE;
extern uint32_t NiColor_WHITE_g;
extern uint32_t NiColor_WHITE_b;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void BSLightingShaderMaterialBase_ctor(uint64_t);

uint64_t * BSLightingShaderMaterialHairTint_Create(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0xd0),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    BSLightingShaderMaterialBase_ctor((uint64_t)(destination1));
    *destination1 = (uint64_t)BSLightingShaderMaterialHairTint_vftable;
    *(uint32_t *)(destination1 + 0x18) = NiColor_WHITE;
    *(uint32_t *)((int64_t)destination1 + 0xc4) = NiColor_WHITE_g;
    *(uint32_t *)(destination1 + 0x19) = NiColor_WHITE_b;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSLightingShaderMaterialHairTint_Create

// @f4 0x142829ae0  bsshader/shaders/BSLightingShaderMaterial.cpp:3017
namespace ns_BSLightingShaderMaterialHairTint_CopyMembers {
// Copies the members of another hair tint lighting material: the base material's, then its tint color.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.
class BSShaderMaterial;


// src: RTTI (BSLightingShaderMaterialBase)
class BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialBase_CopyMembers(BSShaderMaterial* source);   // BSLightingShaderMaterialBase::CopyMembers

    unsigned char unknown000[0xC0];
};

// src: RTTI (BSLightingShaderMaterialHairTint); the tint color as F4SE NiMaterials.h names it (three components, as
// the code copies and saves it).
class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase
{
public:
    void CopyMembers(BSShaderMaterial* source);

    NiColor kTintColor;
};

void BSLightingShaderMaterialHairTint::CopyMembers(BSShaderMaterial* apSource)
{
    BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_CopyMembers(apSource);
    kTintColor = reinterpret_cast<BSLightingShaderMaterialHairTint*>(apSource)->kTintColor;
}
}   // namespace ns_BSLightingShaderMaterialHairTint_CopyMembers

// @f4 0x142829b30  bsshader/shaders/BSLightingShaderMaterial.cpp:3051
namespace ns_BSLightingShaderMaterialHairTint_ComputeCRC32 {
// The material's checksum: a CRC of its tint color, seeded with the base material's checksum for the flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


void BSCRC32_GenerateCRC(uint32_t* out, const void* data, uint32_t size, uint32_t previous);   // CalculateCRC32_SIZE (src: F4SE 0.6.23 GameUtilities.h)

// src: RTTI (BSLightingShaderMaterialBase)
class BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialBase();
    uint32_t BSLightingShaderMaterialBase_ComputeCRC32(uint32_t flags);   // the base material's ComputeCRC32

    unsigned char unknown008[0xB8];
};

// src: RTTI (BSLightingShaderMaterialHairTint); kTintColor after F4SE 0.6.23 NiMaterials.h (declared there as NiColorA;
// the checksum covers its three color values)
class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase
{
public:
    uint32_t ComputeCRC32(uint32_t flags);   // ComputeCRC32

    NiColor kTintColor;   // 0C0
};

uint32_t BSLightingShaderMaterialHairTint::ComputeCRC32(uint32_t auiUnique)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, &kTintColor, sizeof(kTintColor), BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_ComputeCRC32(auiUnique));
    return result;
}
}   // namespace ns_BSLightingShaderMaterialHairTint_ComputeCRC32

// @f4 0x142829b70  bsshader/shaders/BSLightingShaderMaterial.cpp:3060
int BSLightingShaderMaterialHairTint_GetFeature(void* self) { return 6; }

// @f4 0x142829b80  bsshader/shaders/BSLightingShaderMaterial.cpp:3070
namespace ns_BSLightingShaderMaterialHairTint_SaveBinary {
// Saves a hair tint lighting material: the base material's data, then its tint color.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.
struct NiStream;

// Layout after CommonLibF4 NiColor.h.
class NiColor
{
public:
    void SaveBinary(NiStream* stream);   // writes the color

    float r;
    float g;
    float b;
};

class BSLightingShaderMaterial
{
public:
    void SaveBinary(NiStream* stream);   // name from the shared symbol map
};

// src: RTTI (BSLightingShaderMaterialBase)
class BSLightingShaderMaterialBase : public BSLightingShaderMaterial
{
public:
    unsigned char unknown000[0xC0];
};

// src: RTTI (BSLightingShaderMaterialHairTint); the tint color as F4SE NiMaterials.h names it (saved as three
// components, so a color without alpha).
class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase
{
public:
    void SaveBinary(NiStream* stream);

    NiColor kTintColor;
};

void BSLightingShaderMaterialHairTint::SaveBinary(NiStream* kStream)
{
    BSLightingShaderMaterial::SaveBinary(kStream);
    kTintColor.SaveBinary(kStream);
}
}   // namespace ns_BSLightingShaderMaterialHairTint_SaveBinary

// @f4 0x142829bc0  bsshader/shaders/BSLightingShaderMaterial.cpp:3081
namespace ns_BSLightingShaderMaterialHairTint_LoadBinary {
// Loads a hair tint lighting material: the base material's data, then its tint color; files older than version
// 0x7A kept the lookup scale in the tint's first component.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the stream's header after CommonLibF4 NiStream.h.
struct BSStreamHeader
{
    uint32_t version;
};

struct NiStream
{
    unsigned char unknown000[0x8];
    BSStreamHeader header;
};

// Layout after CommonLibF4 NiColor.h.
class NiColor
{
public:
    void LoadBinary(NiStream* stream);   // reads the color

    float r;
    float g;
    float b;
};

// src: RTTI (BSLightingShaderMaterialBase); fLookupScale as F4SE NiMaterials.h names it.
class BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialBase_LoadBinary(NiStream* stream);   // BSLightingShaderMaterialBase::LoadBinary

    unsigned char unknown000[0xB8];
    float fLookupScale;
    unsigned char unknown0BC[0x4];
};

// src: RTTI (BSLightingShaderMaterialHairTint); the tint color as F4SE NiMaterials.h names it (saved as three
// components, so a color without alpha).
class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase
{
public:
    void LoadBinary(NiStream* stream);

    NiColor kTintColor;
};

void BSLightingShaderMaterialHairTint::LoadBinary(NiStream* kStream)
{
    BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_LoadBinary(kStream);
    kTintColor.LoadBinary(kStream);
    if (kStream->header.version < 0x7A)
        fLookupScale = kTintColor.r;
}
}   // namespace ns_BSLightingShaderMaterialHairTint_LoadBinary

// @f4 0x142829c20  bsshader/shaders/BSLightingShaderMaterial.cpp:3178
namespace ns_BSLightingShaderMaterialLandscape_ctor {
struct NiTexture : NiRefObject {};

struct TextureRef {
    NiTexture* texture;
    TextureRef& operator=(const TextureRef& rhs) {
        NiTexture* old = texture;
        NiTexture* next = rhs.texture;
        if (old != next) {
            if (next) next->IncRefCount();
            texture = next;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    TextureRef() : texture(0) {}
    TextureRef(const TextureRef& other) : texture(other.texture) {
        NiTexture* next = other.texture;
        if (next) next->IncRefCount();
        texture = next;
    }
};
extern TextureRef BSGraphics_gState_pDefaultTextureNormalMap_m_pObject, BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
extern float BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecScale, BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecPowerScale, BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecMin, BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_EnvMapScale, BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_FresnelPower, BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_Metalness;
extern NiColorA NiColorA_WHITE;

struct __declspec(novtable) BSShaderMaterial {
    virtual ~BSShaderMaterial() {}
    virtual BSShaderMaterial* Create();
    unsigned references;
    float uvTransforms[8];
    unsigned hash, id;
};
class BSTextureSet;
struct __declspec(novtable) BSLightingShaderMaterialBase : BSShaderMaterial {
    BSLightingShaderMaterialBase();
    float specularColor[3];
    NiTexture* baseTextures[5];
    unsigned clampMode;
    BSTextureSet* textureSet;
    float alpha, refraction, smoothness, specularScale, fresnel;
    float wetness[6];
    float lighting[4];
    unsigned textureLock;
};
struct BSLightingShaderMaterialLandscape : BSLightingShaderMaterialBase {
    virtual BSShaderMaterial* Create();
    virtual ~BSLightingShaderMaterialLandscape();
    BSLightingShaderMaterialLandscape();
    unsigned char layerFlags[3];
    float layerWetness[6][3];
    unsigned layerCount;
    TextureRef diffuse[3], normal[3], masks[3], detail, noise, blend;
    NiColorA terrainColor;
    void* terrainData;
    unsigned terrainFlags;
};
extern void BSLightingShaderMaterialBase_ctor(BSLightingShaderMaterialBase*);
inline BSLightingShaderMaterialBase::BSLightingShaderMaterialBase() { BSLightingShaderMaterialBase_ctor(this); }

// src: RTTI BSLightingShaderMaterialLandscape
BSLightingShaderMaterialLandscape::BSLightingShaderMaterialLandscape()
    : layerCount(0), detail(BSGraphics_gState_pDefaultTextureNormalMap_m_pObject), noise(BSGraphics_gState_pDefaultTextureNormalMap_m_pObject) {
    terrainColor = NiColorA_WHITE;
    terrainData = 0;
    terrainFlags = 0;
    memset(layerFlags, 0, sizeof(layerFlags));
    for (int i = 0; i < 3; ++i) {
        diffuse[i] = BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
        normal[i] = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
        layerWetness[0][i] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecScale;
        layerWetness[1][i] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecPowerScale;
        layerWetness[2][i] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecMin;
        layerWetness[3][i] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_EnvMapScale;
        layerWetness[4][i] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_FresnelPower;
        layerWetness[5][i] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_Metalness;
    }
    smoothness = 1.f;
    fresnel = 5.f;
    wetness[0] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecScale;
    wetness[1] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecPowerScale;
    wetness[2] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecMin;
    wetness[3] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_EnvMapScale;
    wetness[4] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_FresnelPower;
    float metalness = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_Metalness;
    specularScale = 1.f;
    wetness[5] = metalness;
}
}   // namespace ns_BSLightingShaderMaterialLandscape_ctor

// @f4 0x142829ea0  bsshader/shaders/BSLightingShaderMaterial.cpp:3216
namespace ns_BSLightingShaderMaterialLandscape_dtor {
extern "C" void BSLightingShaderMaterialBase_dtor(void* self);

struct NiTexture
{
    virtual void unk00();
    virtual void Release();
    long m_uiRefCount;
};

struct BSLightingShaderMaterialLandscape
{
    virtual ~BSLightingShaderMaterialLandscape();
    unsigned char pad08[0x108];
    NiTexture* diffuse[3];
    NiTexture* normal[3];
    NiTexture* smoothSpec[3];
    NiTexture* lodBlend;
    NiTexture* noise;
    NiTexture* detailNormal;
    unsigned char pad170[0x20];
};

static inline void ClearRef(NiTexture*& slot)
{
    NiTexture* object = slot;
    if (object)
    {
        slot = 0;
        long r = _InterlockedDecrement(&object->m_uiRefCount);
        if (!r)
            object->Release();
    }
}

static inline void ReleaseRef(NiTexture* object)
{
    if (object)
    {
        long r = _InterlockedDecrement(&object->m_uiRefCount);
        if (!r)
            object->Release();
    }
}

// src: PC_PDB_2019 0x142829ea0
BSLightingShaderMaterialLandscape::~BSLightingShaderMaterialLandscape()
{
    NiTexture** p = normal;
    for (size_t index = 3; index != 0; --index)
    {
        ClearRef(p[-3]);
        ClearRef(p[0]);
        ++p;
    }

    ClearRef(lodBlend);
    ClearRef(noise);

    ReleaseRef(detailNormal);
    ReleaseRef(noise);
    ReleaseRef(lodBlend);

    NiTexture** q = &lodBlend;
    int count = 2;
    do {
        --q;
        ReleaseRef(q[0]);
    } while (--count >= 0);

    NiTexture** r = smoothSpec;
    count = 2;
    do {
        --r;
        ReleaseRef(r[0]);
    } while (--count >= 0);

    NiTexture** s = normal;
    count = 2;
    do {
        --s;
        ReleaseRef(s[0]);
    } while (--count >= 0);

    BSLightingShaderMaterialBase_dtor(this);
}
}   // namespace ns_BSLightingShaderMaterialLandscape_dtor

// @f4 0x14282a020  bsshader/shaders/BSLightingShaderMaterial.cpp:3231
namespace ns_BSLightingShaderMaterialLandscape_Create {
struct BSShaderMaterial {
    char data[0x190];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*);
extern BSShaderMaterial* BSLightingShaderMaterialLandscape_ctor(void*);

BSShaderMaterial* BSLightingShaderMaterialLandscape_Create(const BSShaderMaterial*)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(BSShaderMaterial), 0, false);
    if (memory)
        return BSLightingShaderMaterialLandscape_ctor(memory);
    return NULL;
}
}   // namespace ns_BSLightingShaderMaterialLandscape_Create

// @f4 0x14282a080  bsshader/shaders/BSLightingShaderMaterial.cpp:3241
namespace ns_BSLightingShaderMaterialLandscape_CopyMembers {

class NiTexture : public NiRefObject {
};


class BSShaderMaterial {
public:
    virtual void CopyMembers(const BSShaderMaterial *apSource);
    char pad[0xc0 - 8];
};

class BSLightingShaderMaterialBase : public BSShaderMaterial {
};

extern void BSLightingShaderMaterialBase_CopyMembers(BSLightingShaderMaterialBase *self, const BSShaderMaterial *apSource);

class BSLightingShaderMaterialLandscape : public BSLightingShaderMaterialBase {
public:
    bool bLandscape_WetnessControl_UseScreenSpaceReflections[3];
    float fLandscape_WetnessControl_SpecScale[3];
    float fLandscape_WetnessControl_SpecPowerScale[3];
    float fLandscape_WetnessControl_SpecMin[3];
    float fLandscape_WetnessControl_EnvMapScale[3];
    float fLandscape_WetnessControl_FresnelPower[3];
    float fLandscape_WetnessControl_Metalness[3];
    unsigned int uiNumLandscapeTextures;
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3];
    NiPointer<NiTexture> spLandscapeNormalTexture[3];
    NiPointer<NiTexture> spLandscapeSmoothSpecTexture[3];
    NiPointer<NiTexture> spLandscapeLODBlendTexture;
    NiPointer<NiTexture> spLandscapeNoiseTexture;
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;
    NiColorA kLandBlendParams;
    float fTerrainTexOffsetX;
    float fTerrainTexOffsetY;
    float fTerrainTexFade;

    virtual void CopyMembers(const BSShaderMaterial *apSource);
};

// src: PC_PDB_2019 0x14282a080
void BSLightingShaderMaterialLandscape::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase_CopyMembers(this, apSource);
    const BSLightingShaderMaterialLandscape *pSource = static_cast<const BSLightingShaderMaterialLandscape *>(apSource);
    for (unsigned int i = 0; i < 3; ++i) {
        spLandscapeDiffuseTexture[i] = pSource->spLandscapeDiffuseTexture[i];
        spLandscapeNormalTexture[i] = pSource->spLandscapeNormalTexture[i];
        spLandscapeSmoothSpecTexture[i] = pSource->spLandscapeSmoothSpecTexture[i];
    }
    spLandscapeLODBlendTexture = pSource->spLandscapeLODBlendTexture;
    spLandscapeNoiseTexture = pSource->spLandscapeNoiseTexture;
    kLandBlendParams = pSource->kLandBlendParams;
    fTerrainTexOffsetX = pSource->fTerrainTexOffsetX;
    fTerrainTexOffsetY = pSource->fTerrainTexOffsetY;
    fTerrainTexFade = pSource->fTerrainTexFade;
    uiNumLandscapeTextures = pSource->uiNumLandscapeTextures;
}
}   // namespace ns_BSLightingShaderMaterialLandscape_CopyMembers

// @f4 0x14282a240  bsshader/shaders/BSLightingShaderMaterial.cpp:3268
namespace ns_BSLightingShaderMaterialLandscape_ClearTextures {
struct BSLightingShaderMaterialLandscape;
struct Object2;
struct NiRefObject;
struct Object4;
struct Object5;
struct NiTexture;
struct Object7;

struct BSLightingShaderMaterialLandscape
{
    uint8_t pad0[0x128];
    unsigned char m128; // +0x128
    uint8_t pad129[0x2f];
    NiTexture* spLandscapeLODBlendTexture; // +0x158
    Object7* spLandscapeNoiseTexture; // +0x160
};

struct Object2
{
    NiRefObject* m0; // +0x0
    uint8_t pad8[0x10];
    Object4* m18; // +0x18
    uint8_t pad20[0x10];
    Object5* m30; // +0x30
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct NiTexture
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object7
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


void BSLightingShaderMaterialBase_ClearTextures(void*);

void BSLightingShaderMaterialLandscape_ClearTextures(BSLightingShaderMaterialLandscape* apArg1)
{
    BSLightingShaderMaterialBase_ClearTextures(apArg1);
    Object2* cur = (Object2*)&apArg1->m128;
    __int64 cur2 = 3;
    do
    {
        if ((((Object2*)((uint8_t*)cur - 0x18))->m0) != 0)
        {
            NiRefObject* value3 = ((Object2*)((uint8_t*)cur - 0x18))->m0;
            ((Object2*)((uint8_t*)cur - 0x18))->m0 = 0;
            long count0 = _InterlockedDecrement((long*)&value3->m_uiRefCount);
            if (count0 == 0)
            {
                value3->DeleteThis();
            }
        }
        if ((((Object2*)((uint8_t*)cur - 0x18))->m18) != 0)
        {
            Object4* value4 = ((Object2*)((uint8_t*)cur - 0x18))->m18;
            ((Object2*)((uint8_t*)cur - 0x18))->m18 = 0;
            if (_InterlockedDecrement((long*)&value4->m_uiRefCount) == 0)
            {
                value4->DeleteThis();
            }
        }
        if ((((Object2*)((uint8_t*)cur - 0x18))->m30) != 0)
        {
            Object5* value5 = ((Object2*)((uint8_t*)cur - 0x18))->m30;
            ((Object2*)((uint8_t*)cur - 0x18))->m30 = 0;
            if (_InterlockedDecrement((long*)&value5->m_uiRefCount) == 0)
            {
                value5->DeleteThis();
            }
        }
        cur = (Object2*)((uint8_t*)cur + 0x8);
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
    if (apArg1->spLandscapeLODBlendTexture != 0)
    {
        NiTexture* value6 = apArg1->spLandscapeLODBlendTexture;
        apArg1->spLandscapeLODBlendTexture = 0;
        if (_InterlockedDecrement((long*)&value6->m_uiRefCount) == 0)
        {
            value6->DeleteThis();
        }
    }
    if (apArg1->spLandscapeNoiseTexture != 0)
    {
        Object7* value7 = apArg1->spLandscapeNoiseTexture;
        apArg1->spLandscapeNoiseTexture = 0;
        if (_InterlockedDecrement((long*)&value7->m_uiRefCount) == 0)
        {
            value7->DeleteThis();
        }
    }
}
}   // namespace ns_BSLightingShaderMaterialLandscape_ClearTextures

// @f4 0x14282a320  bsshader/shaders/BSLightingShaderMaterial.cpp:3288
namespace ns_BSLightingShaderMaterialLandscape_GetTextures {
// Lists a landscape material's textures into the array and returns how many it wrote: the base material's four,
// then per landscape layer its diffuse and normal texture (and the smooth/spec texture where the normal texture is
// set), then the LOD blend, noise and detail normal textures; empty slots are skipped.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiTexture)
class NiTexture;

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h); only the read is needed here.
template <class T>
class NiPointer
{
public:
    T* get() const { return _ptr; }

    T* _ptr;
};

// src: RTTI (BSLightingShaderMaterialLandscape); the members as F4SE 0.6.23 NiMaterials.h names them, at the offsets
// this build uses (the landscape members sit 0x20 lower than F4SE's comments).
class BSLightingShaderMaterialLandscape
{
public:
    uint32_t GetTextures(NiTexture** textures) const;

    uint8_t unknown000[0x48];
    NiPointer<NiTexture> spDiffuseTexture;                    // 48
    NiPointer<NiTexture> spNormalTexture;                     // 50
    NiPointer<NiTexture> spRimSoftLightingTexture;            // 58
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;         // 60
    uint8_t unknown068[0xA4];
    uint32_t uiNumLandscapeTextures;                          // 10C
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3];        // 110
    NiPointer<NiTexture> spLandscapeNormalTexture[3];         // 128
    NiPointer<NiTexture> spLandscapeSmoothSpecTexture[3];     // 140
    NiPointer<NiTexture> spLandscapeLODBlendTexture;          // 158
    NiPointer<NiTexture> spLandscapeNoiseTexture;             // 160
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;      // 168
};

uint32_t BSLightingShaderMaterialLandscape::GetTextures(NiTexture** apTextures) const
{
    uint32_t count = 0;
    if (spDiffuseTexture.get()) {
        apTextures[count++] = spDiffuseTexture.get();
    }
    if (spNormalTexture.get()) {
        apTextures[count++] = spNormalTexture.get();
    }
    if (spRimSoftLightingTexture.get()) {
        apTextures[count++] = spRimSoftLightingTexture.get();
    }
    if (spSmoothnessSpecMaskTexture.get()) {
        apTextures[count++] = spSmoothnessSpecMaskTexture.get();
    }
    for (uint32_t i = 0; i < uiNumLandscapeTextures; ++i) {
        if (spLandscapeDiffuseTexture[i].get()) {
            apTextures[count++] = spLandscapeDiffuseTexture[i].get();
        }
        if (spLandscapeNormalTexture[i].get()) {
            apTextures[count++] = spLandscapeNormalTexture[i].get();
        }
        if (spLandscapeNormalTexture[i].get()) {
            apTextures[count++] = spLandscapeSmoothSpecTexture[i].get();
        }
    }
    if (spLandscapeLODBlendTexture.get()) {
        apTextures[count++] = spLandscapeLODBlendTexture.get();
    }
    if (spLandscapeNoiseTexture.get()) {
        apTextures[count++] = spLandscapeNoiseTexture.get();
    }
    if (spLandscapeDetailNormalTexture.get()) {
        apTextures[count++] = spLandscapeDetailNormalTexture.get();
    }
    return count;
}
}   // namespace ns_BSLightingShaderMaterialLandscape_GetTextures

// @f4 0x14282a420  bsshader/shaders/BSLightingShaderMaterial.cpp:3318
int BSLightingShaderMaterialLandscape_GetFeature(void* self) { return 19; }

// @f4 0x14282a430  bsshader/shaders/BSLightingShaderMaterial.cpp:3328
namespace ns_BSLightingShaderMaterialLandscape_InitINISettings {
extern float BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecScale;
extern float BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecPowerScale;
extern float BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecMin;
extern float BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_EnvMapScale;
extern float BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_FresnelPower;
extern float BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_Metalness;
extern uint8_t bDefaultLandscape_WetnessControl_UseScreenSpaceReflections_uValue_str;
extern float fDefaultLandscape_WetnessControl_SpecScale_uValue_str;
extern float fDefaultLandscape_WetnessControl_SpecPowerScale_uValue_str;
extern float fDefaultLandscape_WetnessControl_SpecMin_uValue_str;
extern float fDefaultLandscape_WetnessControl_EnvMapScale_uValue_str;
extern float fDefaultLandscape_WetnessControl_FresnelPower_uValue_str;
extern float fDefaultLandscape_WetnessControl_Metalness_uValue_str;
extern uint8_t BSLightingShaderMaterialLandscape_bCachedDefaultLandscape_WetnessControl_UseScreenSpaceReflections;

uint32_t BSLightingShaderMaterialLandscape_InitINISettings()
{
    BSLightingShaderMaterialLandscape_bCachedDefaultLandscape_WetnessControl_UseScreenSpaceReflections = bDefaultLandscape_WetnessControl_UseScreenSpaceReflections_uValue_str;
    BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecScale = fDefaultLandscape_WetnessControl_SpecScale_uValue_str;
    BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecPowerScale = fDefaultLandscape_WetnessControl_SpecPowerScale_uValue_str;
    BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecMin = fDefaultLandscape_WetnessControl_SpecMin_uValue_str;
    BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_EnvMapScale = fDefaultLandscape_WetnessControl_EnvMapScale_uValue_str;
    BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_FresnelPower = fDefaultLandscape_WetnessControl_FresnelPower_uValue_str;
    BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_Metalness = fDefaultLandscape_WetnessControl_Metalness_uValue_str;
    return bDefaultLandscape_WetnessControl_UseScreenSpaceReflections_uValue_str;
}
}   // namespace ns_BSLightingShaderMaterialLandscape_InitINISettings

// @f4 0x14282a4b0  bsshader/shaders/BSLightingShaderMaterial.cpp:3466
namespace ns_BSLightingShaderMaterialLODLandscape_ctor {

class NiTexture : public NiRefObject
{
};


extern NiPointer<NiTexture> BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;     // default texture
extern NiPointer<NiTexture> BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;     // default (normal) texture

// Stand-in for BSLightingShaderMaterialBase; its constructor is BSLightingShaderMaterialBase_ctor.
class BSLightingShaderMaterialBase_ctor_
{
public:
    BSLightingShaderMaterialBase_ctor_();
    virtual ~BSLightingShaderMaterialBase_ctor_();

    char pad008[0xC0 - 0x8];
};

// src: RTTI (class name)
class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase_ctor_
{
public:
    BSLightingShaderMaterialLODLandscape();
    virtual ~BSLightingShaderMaterialLODLandscape();

    NiPointer<NiTexture> spParentDiffuseTexture;    // 0xC0
    NiPointer<NiTexture> spParentNormalTexture;     // 0xC8
    NiPointer<NiTexture> spLandscapeNoiseTexture;   // 0xD0
    uint64_t valueD8;                               // 0xD8
    uint64_t valueE0;                               // 0xE0
    uint32_t valueE8;                               // 0xE8
};

BSLightingShaderMaterialLODLandscape::BSLightingShaderMaterialLODLandscape()
    : spParentDiffuseTexture(BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject),
      spParentNormalTexture(BSGraphics_gState_pDefaultTextureNormalMap_m_pObject),
      spLandscapeNoiseTexture(BSGraphics_gState_pDefaultTextureNormalMap_m_pObject),
      valueD8(0),
      valueE0(0),
      valueE8(0)
{
}
}   // namespace ns_BSLightingShaderMaterialLODLandscape_ctor

// @f4 0x14282a560  bsshader/shaders/BSLightingShaderMaterial.cpp:3473
namespace ns_BSLightingShaderMaterialLODLandscape_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialLODLandscape@@6B@ at BSLightingShaderMaterialLODLandscape_vftable, the vtable this teardown installs).
extern void* BSLightingShaderMaterialLODLandscape_vftable;

// A BSLightingShaderMaterialLODLandscape: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then four counted
// texture pointers at +0xc0 to +0xd8.
struct BSLightingShaderMaterialLODLandscape : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8
	NiPointerAssign<NiRefObject> m_objectD0;  // d0
	NiPointer<NiRefObject> m_objectD8;  // d8

	void BSLightingShaderMaterialLODLandscape_dtor();
	void BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointers at +0xc0, +0xc8, +0xd0 to null, runs
// the four pointers' destructors last to first, then the base part's teardown.
void BSLightingShaderMaterialLODLandscape::BSLightingShaderMaterialLODLandscape_dtor()
{
	m_unk00 = &BSLightingShaderMaterialLODLandscape_vftable;
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectD0 = 0;
	m_objectD8.Release();
	m_objectD0.Release();
	m_objectC8.Release();
	m_objectC0.Release();
	BSLightingShaderMaterialBase_dtor();
}
}   // namespace ns_BSLightingShaderMaterialLODLandscape_dtor

// @f4 0x14282a660  bsshader/shaders/BSLightingShaderMaterial.cpp:3484
namespace ns_BSLightingShaderMaterialLODLandscape_Create {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned int alignment, bool aligned);

// src: RTTI (the vtable this method sits in, slot 1)
class BSLightingShaderMaterialLODLandscape
{
public:
    BSLightingShaderMaterialLODLandscape* BSLightingShaderMaterialLODLandscape_ctor();
    virtual ~BSLightingShaderMaterialLODLandscape();
    virtual BSLightingShaderMaterialLODLandscape* Create();
};

// Creates a new, default material of this type from the engine heap.
BSLightingShaderMaterialLODLandscape* BSLightingShaderMaterialLODLandscape::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xf0, 0, false);
    if (memory)
        return ((BSLightingShaderMaterialLODLandscape*)memory)->BSLightingShaderMaterialLODLandscape_ctor();
    return 0;
}
}   // namespace ns_BSLightingShaderMaterialLODLandscape_Create

// @f4 0x14282a6c0  bsshader/shaders/BSLightingShaderMaterial.cpp:3494
namespace ns_BSLightingShaderMaterialLODLandscape_CopyMembers {

class NiTexture : public NiRefObject {};


class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create();
    virtual void CopyMembers(const BSShaderMaterial* other);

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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
};

// The base of the lighting materials; its part of the copy is BSLightingShaderMaterialBase_CopyMembers.
class BSLightingShaderMaterialBase : public BSShaderMaterial {
public:
    void BSLightingShaderMaterialBase_CopyMembers(const BSShaderMaterial* other);
};

// The material of distant landscape.  src: RTTI; member names from the modding community
class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase {
public:
    virtual void CopyMembers(const BSShaderMaterial* other);

    NiPointer<NiTexture> parentDiffuseTexture;
    NiPointer<NiTexture> parentNormalTexture;
    NiPointer<NiTexture> landscapeNoiseTexture;
    NiPointer<NiTexture> landscapeDetailTexture;
    float terrainTexOffsetX;
    float terrainTexOffsetY;
    float terrainTexFade;
};

// Copies the other material into this one: the base's part, then the landscape textures and the texture placement.
void BSLightingShaderMaterialLODLandscape::CopyMembers(const BSShaderMaterial* apSource)
{
    BSLightingShaderMaterialBase_CopyMembers(apSource);

    const BSLightingShaderMaterialLODLandscape* source = static_cast<const BSLightingShaderMaterialLODLandscape*>(apSource);
    parentDiffuseTexture = source->parentDiffuseTexture;
    parentNormalTexture = source->parentNormalTexture;
    landscapeNoiseTexture = source->landscapeNoiseTexture;
    terrainTexOffsetX = source->terrainTexOffsetX;
    terrainTexOffsetY = source->terrainTexOffsetY;
    terrainTexFade = source->terrainTexFade;
}
}   // namespace ns_BSLightingShaderMaterialLODLandscape_CopyMembers

// @f4 0x14282a7b0  bsshader/shaders/BSLightingShaderMaterial.cpp:3512
namespace ns_BSLightingShaderMaterialLODLandscape_ClearTextures {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// A derived part with three counted pointers at +0xc0, +0xc8 and +0xd0; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct BSLightingShaderMaterialLODLandscape : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8
	NiPointerAssign<NiRefObject> m_objectD0;  // d0

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialLODLandscape_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets each counted pointer at +0xc0, +0xc8, +0xd0 to null,
// releasing what it held (store before release).
void BSLightingShaderMaterialLODLandscape::BSLightingShaderMaterialLODLandscape_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectD0 = 0;
}
}   // namespace ns_BSLightingShaderMaterialLODLandscape_ClearTextures

// @f4 0x14282a840  bsshader/shaders/BSLightingShaderMaterial.cpp:3527
namespace ns_BSLightingShaderMaterialLODLandscape_GetTextures {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class NiTexture;
class BSTextureSet;
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    NiTexture* spLookupTexture_m_pObject;
    void* unk70;
    BSTextureSet* spTextureSet_m_pObject;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialLODLandscape@@)
class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* parentDiffuseTexture;  // C0
    NiSourceTexture* parentNormalTexture;  // C8
    NiSourceTexture* landscapeNoiseTexture;  // D0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the landscape noise map and the parent diffuse and normal maps, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialLODLandscape* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->landscapeNoiseTexture) {
        textures[count++] = material->landscapeNoiseTexture;
    }
    if (material->parentDiffuseTexture) {
        textures[count++] = material->parentDiffuseTexture;
    }
    if (material->parentNormalTexture) {
        textures[count++] = material->parentNormalTexture;
    }
    return count;
}
}   // namespace ns_BSLightingShaderMaterialLODLandscape_GetTextures

// @f4 0x14282a8e0  bsshader/shaders/BSLightingShaderMaterial.cpp:3547
int BSLightingShaderMaterialLODLandscape_GetFeature(void* self) { return 18; }

// @f4 0x14282a8f0  bsshader/shaders/BSLightingShaderMaterial.cpp:3644
namespace ns_BSLightingShaderMaterialSnow_ctor {
struct BSLightingShaderMaterialSnow
{
    const void* dispatch;
    uint8_t baseMaterial[0xb8];
    uint32_t snowParameters[4];
};

extern const void* BSLightingShaderMaterialSnow_vftable[];
extern uint32_t NiColorA_WHITE;
extern uint32_t NiColorA_WHITE_g;
extern uint32_t NiColorA_WHITE_b;
extern uint32_t NiColorA_WHITE_a;
void BSLightingShaderMaterialBase_ctor(BSLightingShaderMaterialSnow* material);

BSLightingShaderMaterialSnow* BSLightingShaderMaterialSnow_ctor(BSLightingShaderMaterialSnow* material)
{
    BSLightingShaderMaterialBase_ctor(material);
    material->dispatch = BSLightingShaderMaterialSnow_vftable;
    material->snowParameters[0] = NiColorA_WHITE;
    material->snowParameters[1] = NiColorA_WHITE_g;
    material->snowParameters[2] = NiColorA_WHITE_b;
    material->snowParameters[3] = NiColorA_WHITE_a;
    return material;
}
}   // namespace ns_BSLightingShaderMaterialSnow_ctor

// @f4 0x14282a950  bsshader/shaders/BSLightingShaderMaterial.cpp:3652
namespace ns_BSLightingShaderMaterialSnow_Create {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}


extern NiColorA NiColorA_WHITE; // the default snow spark colour

class BSLightingShaderMaterialSnow;
void BSLightingShaderMaterialBase_ctor(BSLightingShaderMaterialSnow* material) throw(); // base class constructor

// src: RTTI
class BSLightingShaderMaterialSnow
{
public:
    // The base class constructor has no name to call it by yet, so this constructor installs the vtable and the colour.
    BSLightingShaderMaterialSnow() : sparkleColor(NiColorA_WHITE) {}
    virtual void unk00();
    virtual BSLightingShaderMaterialSnow* Create(); // slot 1

    uint8_t  unk08[0xB8];
    NiColorA sparkleColor; // 0xC0
};

// Virtual slot 1: creates a new snow material.
BSLightingShaderMaterialSnow* BSLightingShaderMaterialSnow::Create()
{
    BSLightingShaderMaterialSnow* material =
        static_cast<BSLightingShaderMaterialSnow*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(BSLightingShaderMaterialSnow), 0, false));
    if (material)
    {
        BSLightingShaderMaterialBase_ctor(material);
        material->BSLightingShaderMaterialSnow::BSLightingShaderMaterialSnow();
        return material;
    }
    return NULL;
}
}   // namespace ns_BSLightingShaderMaterialSnow_Create

// @f4 0x14282a9f0  bsshader/shaders/BSLightingShaderMaterial.cpp:3662
namespace ns_BSLightingShaderMaterialSnow_CopyMembers {
// CopyMembers: BSLightingShaderMaterialSnow, virtual function slot 2 (copy from another
// material): copies the base material data, then the snow sparkle parameters.

class BSLightingShaderMaterialSnow
{
public:
    virtual void Unk_00();
    virtual void Create();
    virtual void CopyMembers(const BSLightingShaderMaterialSnow* a_other);

    void BSLightingShaderMaterialBase_CopyMembers(const BSLightingShaderMaterialSnow* a_other);

    unsigned char pad08[0xc0 - 0x8];
    unsigned int sparkleParams[4];
};

void BSLightingShaderMaterialSnow::CopyMembers(const BSLightingShaderMaterialSnow* apSource)
{
    BSLightingShaderMaterialBase_CopyMembers(apSource);
    sparkleParams[0] = apSource->sparkleParams[0];
    sparkleParams[1] = apSource->sparkleParams[1];
    sparkleParams[2] = apSource->sparkleParams[2];
    sparkleParams[3] = apSource->sparkleParams[3];
}
}   // namespace ns_BSLightingShaderMaterialSnow_CopyMembers

// @f4 0x14282aa50  bsshader/shaders/BSLightingShaderMaterial.cpp:3696
namespace ns_BSLightingShaderMaterialSnow_ComputeCRC32 {
struct BSLightingShaderMaterialSnow {
    char pad00[0xc0];
    char key[0x10];  // C0
};
uint32_t BSLightingShaderMaterialBase_ComputeCRC32(void* object);
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);

// Checksum of the 16-byte key at +0xc0, seeded with BSLightingShaderMaterialBase_ComputeCRC32's value.
uint32_t BSLightingShaderMaterialSnow_ComputeCRC32(BSLightingShaderMaterialSnow* object)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, object->key, 0x10, BSLightingShaderMaterialBase_ComputeCRC32(object));
    return result;
}
}   // namespace ns_BSLightingShaderMaterialSnow_ComputeCRC32

// @f4 0x14282aa90  bsshader/shaders/BSLightingShaderMaterial.cpp:3704
int BSLightingShaderMaterialSnow_GetFeature(void* self) { return 14; }

// @f4 0x14282aaa0  bsshader/shaders/BSLightingShaderMaterial.cpp:3714
namespace ns_BSLightingShaderMaterialSnow_SaveBinary {
class NiStream;


// src: RTTI and SaveBinary symbol
class BSLightingShaderMaterial {
public:
    void SaveBinary(NiStream* stream);
    char base[0xc0];
};

struct BSLightingShaderMaterialSnow : BSLightingShaderMaterial {
    NiColorA kSparkleParams;
};

extern void NiColorA_SaveBinary(const NiColorA* color, NiStream* stream);

void BSLightingShaderMaterialSnow_SaveBinary(BSLightingShaderMaterialSnow* material, NiStream& kStream)
{
    material->SaveBinary(&kStream);
    NiColorA_SaveBinary(&material->kSparkleParams, &kStream);
}
}   // namespace ns_BSLightingShaderMaterialSnow_SaveBinary

// @f4 0x14282aae0  bsshader/shaders/BSLightingShaderMaterial.cpp:3725
struct SnowMaterialStream;


struct BSLightingShaderMaterialSnow {
    char unknown[0xc0];
    NiColorA color;

    void LoadBinary(SnowMaterialStream* stream);
};

void BSLightingShaderMaterialBase_LoadBinary(BSLightingShaderMaterialSnow* material, SnowMaterialStream* stream);
void NiColorA_LoadBinary(NiColorA* color, SnowMaterialStream* stream);

void BSLightingShaderMaterialSnow::LoadBinary(SnowMaterialStream* stream)
{
    BSLightingShaderMaterialBase_LoadBinary(this, stream);
    NiColorA_LoadBinary(&color, stream);
}

// @f4 0x14282ab20  bsshader/shaders/BSLightingShaderMaterial.cpp:3822
namespace ns_BSLightingShaderMaterialMultiLayerParallax_ctor {
extern uint8_t BSLightingShaderMaterialMultiLayerParallax_vftable[];
extern uint64_t BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
extern uint64_t BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
void BSLightingShaderMaterialBase_ctor();

uint64_t * BSLightingShaderMaterialMultiLayerParallax_ctor(uint64_t *self)

{
  int64_t value1;

  BSLightingShaderMaterialBase_ctor();
  *self = (uint64_t)BSLightingShaderMaterialMultiLayerParallax_vftable;
  self[0x18] = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
  value1 = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
  if (BSGraphics_gState_pDefaultTextureNormalMap_m_pObject != 0) {
        _InterlockedIncrement((long *)((int *)(BSGraphics_gState_pDefaultTextureNormalMap_m_pObject + 8)));
  }
  self[0x18] = value1;
  self[0x19] = BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
  value1 = BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
  if (BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject != 0) {
        _InterlockedIncrement((long *)((int *)(BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject + 8)));
  }
  self[0x19] = value1;
  self[0x1a] = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
  value1 = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
  if (BSGraphics_gState_pDefaultTextureNormalMap_m_pObject != 0) {
        _InterlockedIncrement((long *)((int *)(BSGraphics_gState_pDefaultTextureNormalMap_m_pObject + 8)));
  }
  self[0x1a] = value1;
  *(uint32_t *)(self + 0x1b) = 0;
  *(uint32_t *)&((fields::BSLightingShaderMaterialMultiLayerParallax *)self)->fParallaxRefractionScale = 0x3f800000;
  *(uint32_t *)(self + 0x1c) = 0x3f800000;
  *(uint32_t *)&((fields::BSLightingShaderMaterialMultiLayerParallax *)self)->fParallaxInnerLayerVScale = 0x3f800000;
  *(uint32_t *)(self + 0x1d) = 0x3f800000;
  return self;
}
}   // namespace ns_BSLightingShaderMaterialMultiLayerParallax_ctor

// @f4 0x14282abf0  bsshader/shaders/BSLightingShaderMaterial.cpp:3829
namespace ns_BSLightingShaderMaterialMultiLayerParallax_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialMultiLayerParallax@@6B@ at BSLightingShaderMaterialMultiLayerParallax_vftable, the vtable this teardown installs).
extern void* BSLightingShaderMaterialMultiLayerParallax_vftable;

// A BSLightingShaderMaterialMultiLayerParallax: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then three
// counted texture pointers at +0xc0 to +0xd0.
struct BSLightingShaderMaterialMultiLayerParallax : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8
	NiPointerAssign<NiRefObject> m_objectD0;  // d0

	void BSLightingShaderMaterialMultiLayerParallax_dtor();
	void BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointers at +0xc0, +0xc8, +0xd0 to null, runs
// the three pointers' destructors last to first, then the base part's teardown.
void BSLightingShaderMaterialMultiLayerParallax::BSLightingShaderMaterialMultiLayerParallax_dtor()
{
	m_unk00 = &BSLightingShaderMaterialMultiLayerParallax_vftable;
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectD0 = 0;
	m_objectD0.Release();
	m_objectC8.Release();
	m_objectC0.Release();
	BSLightingShaderMaterialBase_dtor();
}
}   // namespace ns_BSLightingShaderMaterialMultiLayerParallax_dtor

// @f4 0x14282acd0  bsshader/shaders/BSLightingShaderMaterial.cpp:3840
namespace ns_BSLightingShaderMaterialMultiLayerParallax_Create {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialMultiLayerParallax_ctor(void*);

void BSLightingShaderMaterialMultiLayerParallax_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 240, 0, 0);
    if (result != 0) {
        BSLightingShaderMaterialMultiLayerParallax_ctor(result);
    }
}
}   // namespace ns_BSLightingShaderMaterialMultiLayerParallax_Create

// @f4 0x14282ad30  bsshader/shaders/BSLightingShaderMaterial.cpp:3850
namespace ns_BSLightingShaderMaterialMultiLayerParallax_CopyMembers {
struct BSShaderMaterial;
struct BSLightingShaderMaterialMultiLayerParallax;

void BSLightingShaderMaterialBase_CopyMembers(BSLightingShaderMaterialMultiLayerParallax* apThis);

struct NiTexture
{
    virtual void Unknown() = 0;
    virtual void Release() = 0;
    long m_uiRefCount;
};

struct BSShaderMaterial
{
    uint8_t pad0[0xc0];
    NiTexture* spTexture0;
    NiTexture* spTexture1;
    NiTexture* spTexture2;
    uint32_t valueD8;
    uint32_t valueDC;
    uint32_t valueE0;
    uint32_t valueE4;
    uint32_t valueE8;
};

struct BSLightingShaderMaterialMultiLayerParallax
{
    virtual void CopyMembers(const BSShaderMaterial* apSource);

    uint8_t pad8[0xb8];
    NiTexture* spTexture0;
    NiTexture* spTexture1;
    NiTexture* spTexture2;
    uint32_t valueD8;
    uint32_t valueDC;
    uint32_t valueE0;
    uint32_t valueE4;
    uint32_t valueE8;
};

static inline void AssignSmartPointer(NiTexture*& apDest, NiTexture* const& arSource)
{
    NiTexture* oldPtr = apDest;
    NiTexture* newPtr = arSource;

    if (oldPtr != newPtr)
    {
        if (newPtr != 0)
            _InterlockedIncrement(&newPtr->m_uiRefCount);

        apDest = newPtr;

        if (oldPtr != 0)
        {
            long count0 = _InterlockedDecrement(&oldPtr->m_uiRefCount);
            if (count0 == 0)
                oldPtr->Release();
        }
    }
}

void BSLightingShaderMaterialMultiLayerParallax::CopyMembers(const BSShaderMaterial* apSource)
{
    BSLightingShaderMaterialBase_CopyMembers(this);

    AssignSmartPointer(spTexture0, apSource->spTexture0);
    AssignSmartPointer(spTexture1, apSource->spTexture1);
    AssignSmartPointer(spTexture2, apSource->spTexture2);

    valueD8 = apSource->valueD8;
    valueDC = apSource->valueDC;
    valueE0 = apSource->valueE0;
    valueE4 = apSource->valueE4;
    valueE8 = apSource->valueE8;
}
}   // namespace ns_BSLightingShaderMaterialMultiLayerParallax_CopyMembers

// @f4 0x14282ae40  bsshader/shaders/BSLightingShaderMaterial.cpp:3901
namespace ns_BSLightingShaderMaterialMultiLayerParallax_ComputeCRC32 {
// A multi-layer parallax material's CRC: the base material's, then the names of the texture set's height and
// environment textures (upper case), then the parallax values and the envmap scale.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enumerator names)
enum TextureTypeEnum
{
    TEXTYPE_HEIGHT = 3,
    TEXTYPE_ENV = 4
};

enum ForceCaseMode
{
    FORCE_CASE_NONE = 0,
    FORCE_CASE_LOWER = 1,
    FORCE_CASE_UPPER = 2
};

// BSCRC32::GenerateCRC, the string and the data forms (src: PDB 1.10.155)
uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t& crc, const char* string, ForceCaseMode forceCase, uint32_t initialValue);
void BSCRC32_GenerateCRC(uint32_t& crc, const void* data, uint32_t byteCount, uint32_t initialValue);

// src: RTTI (BSTextureSet); slots 01-28 named by their offset, GetTextureFilename (29) from the PDB 1.10.155
class BSTextureSet
{
public:
    virtual ~BSTextureSet();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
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
    virtual const char* GetTextureFilename(TextureTypeEnum type) const = 0;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h); only the read is needed here.
template <class T>
class NiPointer
{
public:
    T* get() const
    {
        return _ptr;
    }

    T* _ptr;
};

// src: RTTI (BSLightingShaderMaterialBase); spTextureSet as F4SE 0.6.23 NiMaterials.h names it
class BSLightingShaderMaterialBase
{
public:
    // BSLightingShaderMaterialBase::ComputeCRC32 (src: PDB 1.10.155)
    uint32_t BSLightingShaderMaterialBase_ComputeCRC32(uint32_t unique, bool combining) const;

    uint8_t unknown000[0x78];
    NiPointer<BSTextureSet> spTextureSet;  // 78
    uint8_t IsNiTriShape[0x40];
};

// src: RTTI (BSLightingShaderMaterialMultiLayerParallax); the members as F4SE 0.6.23 NiMaterials.h names them
class BSLightingShaderMaterialMultiLayerParallax : public BSLightingShaderMaterialBase
{
public:
    uint32_t ComputeCRC32(uint32_t unique, bool combining) const;

    uint8_t IsBhkLimitedHingeConstraint[0x18];
    float fParallaxLayerThickness;    // D8
    float fParallaxRefractionScale;   // DC
    float fParallaxInnerLayerUScale;  // E0
    float fParallaxInnerLayerVScale;  // E4
    float fEnvmapScale;               // E8
};

// src: PDB 1.10.155 (function name)
uint32_t BSLightingShaderMaterialMultiLayerParallax::ComputeCRC32(uint32_t auiUnique, bool aCombining) const
{
    uint32_t CRC = BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_ComputeCRC32(auiUnique, aCombining);
    if (spTextureSet.get()) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(CRC, spTextureSet.get()->GetTextureFilename(TEXTYPE_HEIGHT), FORCE_CASE_UPPER, CRC);
        BSCRC32_GenerateCRC_char_ForceCaseMode(CRC, spTextureSet.get()->GetTextureFilename(TEXTYPE_ENV), FORCE_CASE_UPPER, CRC);
    }

    struct Databuffer
    {
        float fParallaxLayerThickness;
        float fParallaxRefractionScale;
        float fParallaxInnerLayerUScale;
        float fParallaxInnerLayerVScale;
        float fEnvmapScale;
    };

    Databuffer db;
    db.fParallaxLayerThickness = fParallaxLayerThickness;
    db.fParallaxRefractionScale = fParallaxRefractionScale;
    db.fParallaxInnerLayerUScale = fParallaxInnerLayerUScale;
    db.fParallaxInnerLayerVScale = fParallaxInnerLayerVScale;
    db.fEnvmapScale = fEnvmapScale;

    uint32_t result;
    BSCRC32_GenerateCRC(result, &db, sizeof(db), CRC);
    return result;
}
}   // namespace ns_BSLightingShaderMaterialMultiLayerParallax_ComputeCRC32

// @f4 0x14282af20  bsshader/shaders/BSLightingShaderMaterial.cpp:3962
namespace ns_BSLightingShaderMaterialMultiLayerParallax_ClearTextures {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// A derived part with three counted pointers at +0xc0, +0xc8 and +0xd0; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct BSLightingShaderMaterialMultiLayerParallax : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8
	NiPointerAssign<NiRefObject> m_objectD0;  // d0

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialMultiLayerParallax_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets each counted pointer at +0xc0, +0xc8, +0xd0 to null,
// releasing what it held (store before release).
void BSLightingShaderMaterialMultiLayerParallax::BSLightingShaderMaterialMultiLayerParallax_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectD0 = 0;
}
}   // namespace ns_BSLightingShaderMaterialMultiLayerParallax_ClearTextures

// @f4 0x14282afb0  bsshader/shaders/BSLightingShaderMaterial.cpp:3977
namespace ns_BSLightingShaderMaterialMultiLayerParallax_GetTextures {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class NiTexture;
class BSTextureSet;
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    NiTexture* spLookupTexture_m_pObject;
    void* unk70;
    BSTextureSet* spTextureSet_m_pObject;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialMultiLayerParallax@@)
class BSLightingShaderMaterialMultiLayerParallax : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* layer1Texture;  // C0
    NiSourceTexture* layer1NormalTexture;  // C8
    NiSourceTexture* layer2Texture;  // D0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then its three extra layer textures (reasoned names), each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialMultiLayerParallax* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->layer1Texture) {
        textures[count++] = material->layer1Texture;
    }
    if (material->layer1NormalTexture) {
        textures[count++] = material->layer1NormalTexture;
    }
    if (material->layer2Texture) {
        textures[count++] = material->layer2Texture;
    }
    return count;
}
}   // namespace ns_BSLightingShaderMaterialMultiLayerParallax_GetTextures

// @f4 0x14282b050  bsshader/shaders/BSLightingShaderMaterial.cpp:3997
int BSLightingShaderMaterialMultiLayerParallax_GetFeature(void* self) { return 11; }

// @f4 0x14282b060  bsshader/shaders/BSLightingShaderMaterial.cpp:4007
namespace ns_BSLightingShaderMaterialMultiLayerParallax_SaveBinary {

struct NiStream;

// Returns the binary stream a NiStream writes to.
inline NiBinaryStream* GetOutput(NiStream* stream) {
    return *reinterpret_cast<NiBinaryStream**>(reinterpret_cast<char*>(stream) + 0x3A0);
}

// The lighting material.  src: RTTI
class BSLightingShaderMaterial {
public:
    void SaveBinary(NiStream* stream);
};

// The multi-layer parallax lighting material.  src: RTTI
class BSLightingShaderMaterialMultiLayerParallax : public BSLightingShaderMaterial {
public:
    void SaveBinary(NiStream* stream);
    const float* Parallax() const { return reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0xD8); }
};

// Saves the base material, then the five parallax values.  src: modding community (NiObject::SaveBinary)
void BSLightingShaderMaterialMultiLayerParallax::SaveBinary(NiStream* kStream) {
    BSLightingShaderMaterial::SaveBinary(kStream);
    GetOutput(kStream)->Write(Parallax() + 0, 4);
    GetOutput(kStream)->Write(Parallax() + 1, 4);
    GetOutput(kStream)->Write(Parallax() + 2, 4);
    GetOutput(kStream)->Write(Parallax() + 3, 4);
    GetOutput(kStream)->Write(Parallax() + 4, 4);
}
}   // namespace ns_BSLightingShaderMaterialMultiLayerParallax_SaveBinary

// @f4 0x14282b140  bsshader/shaders/BSLightingShaderMaterial.cpp:4022
namespace ns_BSLightingShaderMaterialMultiLayerParallax_LoadBinary {
uint64_t BSLightingShaderMaterialBase_LoadBinary();
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_55 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_76 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_97 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_be {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};

uint64_t BSLightingShaderMaterialMultiLayerParallax_LoadBinary(uint64_t self, NiStream* kStream)
{
    BSLightingShaderMaterialBase_LoadBinary();
    const uint64_t value2 = reinterpret_cast<uint64_t>(kStream->m_pkIstr);
    const uint64_t callResult2 = reinterpret_cast<NiBinaryStream*>(value2)->DoRead(self + 0xd8, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = reinterpret_cast<uint64_t>(kStream->m_pkIstr);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_55*>(value6)->DoRead(self + 0xdc, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = reinterpret_cast<uint64_t>(kStream->m_pkIstr);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_76*>(value10)->DoRead(self + 0xe0, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = reinterpret_cast<uint64_t>(kStream->m_pkIstr);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_97*>(value14)->DoRead(self + 0xe4, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint32_t value18 = kStream->m_BSStreamHeader.uiVersion;
    if (!(value18 <= 0x4a)) {
        const uint64_t value19 = reinterpret_cast<uint64_t>(kStream->m_pkIstr);
        const uint64_t value20 = *reinterpret_cast<const uint64_t*>(value19);
        const uint64_t callResult6 = reinterpret_cast<DispatchInterface_be*>(value19)->DoRead(self + 0xe8, 4);
        *reinterpret_cast<uint64_t*>(value19 + 0x8) = (*reinterpret_cast<const uint64_t*>(value19 + 0x8) + callResult6);
        return callResult6;
    }
    *reinterpret_cast<uint32_t*>(self + 0xe8) = 0;
    return callResult5;
}
}   // namespace ns_BSLightingShaderMaterialMultiLayerParallax_LoadBinary

// @f4 0x14282b240  bsshader/shaders/BSLightingShaderMaterial.cpp:3929
namespace ns_BSLightingShaderMaterialMultiLayerParallax_OnPrefetchTextures {
class BSTextureSet;
extern uint8_t BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures[]; // the layer texture slots
extern uint8_t ctextures_BSLightingShaderMaterial_7[]; // the parallax texture slots

void BSTextureSet_AttemptPrefetch(void* textures, void* source, void* slots, uint32_t count, uint32_t flags);

// src: RTTI
class BSLightingShaderMaterialMultiLayerParallax
{
public:
    void OnPrefetchTextures(void* source, void* textures);
};

// Virtual slot 14: fills the five layer slots and the two parallax slots from the source.
void BSLightingShaderMaterialMultiLayerParallax::OnPrefetchTextures(void* apOutHandles, void* apTextureSet)
{
    BSTextureSet_AttemptPrefetch(apTextureSet, apOutHandles, BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures, 5, 0);
    BSTextureSet_AttemptPrefetch(apTextureSet, apOutHandles, ctextures_BSLightingShaderMaterial_7, 2, 0);
}
}   // namespace ns_BSLightingShaderMaterialMultiLayerParallax_OnPrefetchTextures

// @f4 0x14282b2a0  bsshader/shaders/BSLightingShaderMaterial.cpp:3942
namespace ns_BSLightingShaderMaterialMultiLayerParallax_OnLoadTextureSet {
struct NiTexture;
struct BSTextureSet;
struct BSLightingShaderMaterialMultiLayerParallax;

void BSLightingShaderMaterialBase_LoadBaseTextures(BSLightingShaderMaterialMultiLayerParallax* material, BSTextureSet* textureSet);

// Counted texture pointer (NiPointer<NiTexture>).
struct TexturePointer
{
    NiTexture* texture;
};

// Set of texture paths a material loads from.
struct BSTextureSet
{
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual void Slot4();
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
    virtual void GetTextureFilename();
    virtual void Slot42();
    virtual void LoadTexture(uint32_t index, TexturePointer& texture, bool srgb);  // slot 43
};

// Multi-layer parallax lighting material.
struct BSLightingShaderMaterialMultiLayerParallax
{
    uint8_t pad00[0xc0];
    TexturePointer layerTexture;     // 0xc0 (texture set slot 6)
    TexturePointer envMaskTexture;   // 0xc8 (texture set slot 4)

    void OnLoadTextureSet(BSTextureSet* textureSet);
};

// Loads the base textures, then the layer (slot 6) and environment mask (slot 4) textures.
void BSLightingShaderMaterialMultiLayerParallax::OnLoadTextureSet(BSTextureSet* apTextureSet)
{
    BSLightingShaderMaterialBase_LoadBaseTextures(this, apTextureSet);
    apTextureSet->LoadTexture(6, layerTexture, true);
    apTextureSet->LoadTexture(4, envMaskTexture, true);
}
}   // namespace ns_BSLightingShaderMaterialMultiLayerParallax_OnLoadTextureSet

// @f4 0x14282b300  bsshader/shaders/BSLightingShaderMaterial.cpp:3952
namespace ns_BSLightingShaderMaterialMultiLayerParallax_OnLoadTextureSet_BSResource {
// src: reasoned layout from this function: the texture set (texture paths at +0x20 and +0x30)
struct MultiLayerTextureSet {
    uint8_t unk00[0x20];
    uint8_t texture4[0x10];  // 20
    uint8_t texture6[0x10];  // 30
};

class NiTexture;

// src: reasoned layout: the loader the material gets its textures from (slot 42 loads one)
class BSTextureSet {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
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
    virtual void GetTextureFilename();
    virtual void LoadTexture(const void* path, int index, NiTexture** texture, bool unk);  // slot 42
};

// src: RTTI (.?AVBSLightingShaderMaterialMultiLayerParallax@@, a BSLightingShaderMaterialBase); fields from this function
struct BSLightingShaderMaterialMultiLayerParallax {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    NiTexture* spDiffuseTexture;
    NiTexture* spNormalTexture;
    NiTexture* spRimSoftLightingTexture;
    NiTexture* spSmoothnessSpecMaskTexture;
    NiTexture* spLookupTexture;
    void* unk070;
    BSTextureSet* spTextureSet;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    NiTexture* spLayerTexture;              // C0 (texture set slot 6)
    NiTexture* spEnvTexture;              // C8 (texture set slot 4)
};

void BSLightingShaderMaterialBase_LoadBaseTextures_BSResource(BSLightingShaderMaterialMultiLayerParallax* material, BSTextureSet* loader, MultiLayerTextureSet* textures);  // the base material's version

// src: RTTI (slot 15 of BSLightingShaderMaterialMultiLayerParallax's vtable); the function's name is not known. Loads
// the base material's textures, then the two extra ones (set slots 6 and 4).
void BSLightingShaderMaterialMultiLayerParallax_OnLoadTextureSet_BSResource(BSLightingShaderMaterialMultiLayerParallax* material, BSTextureSet* apTextureSet, MultiLayerTextureSet* apInHandles)
{
    BSLightingShaderMaterialBase_LoadBaseTextures_BSResource(material, apTextureSet, apInHandles);
    apTextureSet->LoadTexture(apInHandles->texture6, 6, &material->spLayerTexture, true);
    apTextureSet->LoadTexture(apInHandles->texture4, 4, &material->spEnvTexture, true);
}
}   // namespace ns_BSLightingShaderMaterialMultiLayerParallax_OnLoadTextureSet_BSResource

// @f4 0x14282b390  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSLightingShaderMaterial_lambda_a0c30ccb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSLightingShaderMaterial_lambda_a0c30ccb_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSLightingShaderMaterial_lambda_a0c30ccb_operator_call

// @f4 0x14282b410  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSLightingShaderMaterial_lambda_f5654859_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool BSLightingShaderMaterial_lambda_f5654859_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSLightingShaderMaterial_lambda_f5654859_operator_call

// @f4 0x14282b4a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLightingShaderMaterial_lambda_fc2d4788_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BSLightingShaderMaterial_lambda_fc2d4788_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSLightingShaderMaterial_lambda_fc2d4788_operator_call

// @f4 0x14282b4c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLightingShaderMaterial_lambda_fc2d4788_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSLightingShaderMaterial_lambda_fc2d4788_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSLightingShaderMaterial_lambda_fc2d4788_helper_func_cdecl

// @f4 0x14282b510  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BSLightingShaderMaterial_lambda_f5c70060_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, item);
    return true;
}

// @f4 0x14282b530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLightingShaderMaterial_lambda_f5c70060_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BSLightingShaderMaterial_lambda_f5c70060_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BSLightingShaderMaterial_lambda_f5c70060_helper_func_cdecl

// @f4 0x14282b560  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BSLightingShaderMaterialBase_ComputeCRC32_2_Databuffer {
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x4C-byte object, continuing from seed.
uint32_t BSCRC32_CRC_BSLightingShaderMaterialBase_ComputeCRC32_2_Databuffer(const void* aData, uint32_t aInitialValue)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, aData, 0x4C, aInitialValue);
    return result;
}
}   // namespace ns_BSCRC32_CRC_BSLightingShaderMaterialBase_ComputeCRC32_2_Databuffer

// @f4 0x14282b590  bscore/BSCRC32.h:71
namespace ns_BSCRC32_CRC_BSLightingShaderMaterialBase {
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x4C-byte object, continuing from seed.
uint32_t BSCRC32_CRC_BSLightingShaderMaterialBase(const void* aData, uint32_t aInitialValue, void* unused)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC(&uiCRC, aData, 0x4C, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSLightingShaderMaterialBase

// @f4 0x14282b5c0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BSLightingShaderMaterialEye_ComputeCRC32_2_Databuffer {
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x1C-byte object, continuing from seed.
uint32_t BSCRC32_CRC_BSLightingShaderMaterialEye_ComputeCRC32_2_Databuffer(const void* aData, uint32_t aInitialValue)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, aData, 0x1C, aInitialValue);
    return result;
}
}   // namespace ns_BSCRC32_CRC_BSLightingShaderMaterialEye_ComputeCRC32_2_Databuffer

// @f4 0x14282b5f0  bscore/BSCRC32.h:71
namespace ns_BSCRC32_CRC_BSLightingShaderMaterialEye {
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x1C-byte object, continuing from seed.
uint32_t BSCRC32_CRC_BSLightingShaderMaterialEye(const void* aData, uint32_t aInitialValue, void* unused)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC(&uiCRC, aData, 0x1C, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSLightingShaderMaterialEye

// @f4 0x14282b620  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BSLightingShaderMaterialMultiLayerParallax_bool {
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x14-byte object, continuing from seed.
uint32_t BSCRC32_CRC_BSLightingShaderMaterialMultiLayerParallax_bool(const void* aData, uint32_t aInitialValue)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, aData, 0x14, aInitialValue);
    return result;
}
}   // namespace ns_BSCRC32_CRC_BSLightingShaderMaterialMultiLayerParallax_bool

// @f4 0x14282b650  bscore/BSCRC32.h:71
namespace ns_BSCRC32_CRC_BSLightingShaderMaterialMultiLayerParallax_20 {
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x14-byte object, continuing from seed.
uint32_t BSCRC32_CRC_BSLightingShaderMaterialMultiLayerParallax_20(const void* aData, uint32_t aInitialValue, void* unused)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC(&uiCRC, aData, 0x14, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSLightingShaderMaterialMultiLayerParallax_20

// @f4 0x14282b680  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSLightingShaderMaterialParallaxOcc_bool: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSLightingShaderMaterialParallaxOcc_bool(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x14282b6a0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSLightingShaderMaterialParallaxOcc_8 {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSLightingShaderMaterialParallaxOcc_8(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSLightingShaderMaterialParallaxOcc_8

// @f4 0x14282b6c0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_NiColor {
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0xC-byte object, continuing from seed.
uint32_t BSCRC32_CRC_NiColor(const void* aData, uint32_t aInitialValue)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, aData, 0xC, aInitialValue);
    return result;
}
}   // namespace ns_BSCRC32_CRC_NiColor

// @f4 0x14282b6f0  bscore/BSCRC32.h:71
namespace ns_BSCRC32_CRC_NiColor_BSIntToType_12 {
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0xC-byte object, continuing from seed.
uint32_t BSCRC32_CRC_NiColor_BSIntToType_12(const void* aData, uint32_t aInitialValue, void* unused)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC(&uiCRC, aData, 0xC, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_NiColor_BSIntToType_12

// @f4 0x14282b720  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_NiColorA {
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x10-byte object, continuing from seed.
uint32_t BSCRC32_CRC_NiColorA(const void* aData, uint32_t aInitialValue)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, aData, 0x10, aInitialValue);
    return result;
}
}   // namespace ns_BSCRC32_CRC_NiColorA

// @f4 0x14282b750  bscore/BSCRC32.h:71
namespace ns_BSCRC32_CRC_NiColorA_BSIntToType_16 {
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x10-byte object, continuing from seed.
uint32_t BSCRC32_CRC_NiColorA_BSIntToType_16(const void* aData, uint32_t aInitialValue, void* unused)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC(&uiCRC, aData, 0x10, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_NiColorA_BSIntToType_16

// @f4 0x14282b780  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_BSGraphics_TextureAddressMode {
struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(uint64_t value, uint64_t count);
    uint64_t m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_BSGraphics_TextureAddressMode(NiBinaryStream* is, uint64_t apValue, uint32_t auiNumEls)
{
    is->m_uiAbsoluteCurrentPos += is->DoRead(apValue, (uint64_t)auiNumEls << 2);
}
}   // namespace ns_NiBinaryStreamLoad_BSGraphics_TextureAddressMode

// @f4 0x14282b7a0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
// The same machine code as NiBinaryStreamSave<uint>(NiBinaryStream&,uint*,uint) (0x140541140); the declarations below are named after that copy's types.


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
void NiBinaryStreamSave_BSGraphics_TextureAddressMode(NiBinaryStream& stream, uint32_t* values, uint32_t count)
{
    uint32_t elementSize = sizeof(uint32_t);
    stream.Write(values, count * elementSize);
}

// @f4 0x14282b7d0  gamebryo/corelibs/nimain/NiStream.inl:22
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadBinary_BSGraphics_TextureAddressMode(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}

// @f4 0x14282b800  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_BSGraphics_TextureAddressMode {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveBinary_BSGraphics_TextureAddressMode(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_BSGraphics_TextureAddressMode

// @f4 0x14282b870  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSTextureSet_operator_assign_BSLightingShaderMaterial(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x14282b8c0
namespace ns_BSLightingShaderMaterialBase_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialBase_dtor(void*, int);

void* BSLightingShaderMaterialBase_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSLightingShaderMaterialBase_scalar_deleting_dtor

// @f4 0x14282b920
namespace ns_BSLightingShaderMaterialDismemberment_scalar_deleting_dtor {
struct TriggerEnterEventSink;

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern "C" {
extern const void* const BSLightingShaderMaterialDismemberment_vftable[];
}

struct NiTexture
{
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct BSLightingShaderMaterialDismemberment
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spDiffuseTexture;
    uint64_t spNormalTexture;
    uint64_t spRimSoftLightingTexture;
    uint64_t spSmoothnessSpecMaskTexture;
    uint64_t spLookupTexture;
    uint64_t unk70;
    uint64_t spTextureSet;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    NiTexture* spDisplacementTexture;
};

void BSLightingShaderMaterialBase_dtor(BSLightingShaderMaterialDismemberment* object);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);

void* BSLightingShaderMaterialDismemberment_scalar_deleting_dtor(BSLightingShaderMaterialDismemberment* object, uint32_t flags)
{
    object->vtable = BSLightingShaderMaterialDismemberment_vftable;

    NiTexture* handle = object->spDisplacementTexture;
    if (handle) {
        object->spDisplacementTexture = 0;
        long count0 = _InterlockedDecrement(&handle->m_uiRefCount);
        if (count0 == 0)
            handle->DeleteThis();
    }

    handle = object->spDisplacementTexture;
    if (handle) {
        if (_InterlockedDecrement(&handle->m_uiRefCount) == 0)
            handle->DeleteThis();
    }

    BSLightingShaderMaterialBase_dtor(object);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (TriggerEnterEventSink*)object, 0);
    }

    return object;
}
}   // namespace ns_BSLightingShaderMaterialDismemberment_scalar_deleting_dtor

// @f4 0x14282b9d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialEnvmap_dtor(void*, int);

void* BSLightingShaderMaterialEnvmap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialEnvmap_dtor(apArg1, apArg2);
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

// @f4 0x14282ba30
namespace ns_BSLightingShaderMaterialEye_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialEye_dtor(void*, int);

void* BSLightingShaderMaterialEye_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialEye_dtor(apArg1, apArg2);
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
}   // namespace ns_BSLightingShaderMaterialEye_scalar_deleting_dtor

// @f4 0x14282ba90
namespace ns_BSLightingShaderMaterialFace_scalar_deleting_dtor {
struct ShaderMaterial;
struct TriggerEnterEventSink;

extern const void* const BSLightingShaderMaterialFace_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct NiTexture
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct BSLightingShaderMaterialFace
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spDiffuseTexture;
    uint64_t spNormalTexture;
    uint64_t spRimSoftLightingTexture;
    uint64_t spSmoothnessSpecMaskTexture;
    uint64_t spLookupTexture;
    uint64_t unk70;
    uint64_t spTextureSet;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    NiTexture* spWrinklesTexture;
};
void BSLightingShaderMaterialBase_dtor(ShaderMaterial*);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);

void* BSLightingShaderMaterialFace_scalar_deleting_dtor(BSLightingShaderMaterialFace* object, uint32_t flags)
{
    object->vtable = BSLightingShaderMaterialFace_vftable;

    NiTexture* handle = object->spWrinklesTexture;
    if (handle) {
        object->spWrinklesTexture = 0;
        long count0 = _InterlockedDecrement(&handle->m_uiRefCount);
        if (count0 == 0)
            handle->DeleteThis();
    }

    handle = object->spWrinklesTexture;
    if (handle) {
        if (_InterlockedDecrement(&handle->m_uiRefCount) == 0)
            handle->DeleteThis();
    }

    BSLightingShaderMaterialBase_dtor((ShaderMaterial*)object);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (TriggerEnterEventSink*)object, 0);
    }

    return object;
}
}   // namespace ns_BSLightingShaderMaterialFace_scalar_deleting_dtor

// @f4 0x14282bb40
namespace ns_BSLightingShaderMaterialGlowmap_scalar_deleting_dtor {
struct ShaderMaterial;
struct TriggerEnterEventSink;

extern const void* const BSLightingShaderMaterialGlowmap_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct NiTexture
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct BSLightingShaderMaterialGlowmap
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spDiffuseTexture;
    uint64_t spNormalTexture;
    uint64_t spRimSoftLightingTexture;
    uint64_t spSmoothnessSpecMaskTexture;
    uint64_t spLookupTexture;
    uint64_t unk70;
    uint64_t spTextureSet;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    NiTexture* spGlowTexture;
};
void BSLightingShaderMaterialBase_dtor(ShaderMaterial*);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);

void* BSLightingShaderMaterialGlowmap_scalar_deleting_dtor(BSLightingShaderMaterialGlowmap* object, uint32_t flags)
{
    object->vtable = BSLightingShaderMaterialGlowmap_vftable;

    NiTexture* first = object->spGlowTexture;
    if (first)
    {
        object->spGlowTexture = 0;
        long count0 = _InterlockedDecrement(&first->m_uiRefCount);
        if (count0 == 0)
            first->DeleteThis();
    }

    NiTexture* second = object->spGlowTexture;
    if (second)
    {
        if (_InterlockedDecrement(&second->m_uiRefCount) == 0)
            second->DeleteThis();
    }

    BSLightingShaderMaterialBase_dtor((ShaderMaterial*)object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (TriggerEnterEventSink*)object, 0);
    }
    return object;
}
}   // namespace ns_BSLightingShaderMaterialGlowmap_scalar_deleting_dtor

// @f4 0x14282bbf0
namespace ns_BSLightingShaderMaterialHairTint_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialBase_dtor(void*, int);

void* BSLightingShaderMaterialHairTint_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSLightingShaderMaterialHairTint_scalar_deleting_dtor

// @f4 0x14282bc50
namespace ns_BSLightingShaderMaterialLODLandscape_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialLODLandscape_dtor(void*, int);

void* BSLightingShaderMaterialLODLandscape_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialLODLandscape_dtor(apArg1, apArg2);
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
}   // namespace ns_BSLightingShaderMaterialLODLandscape_scalar_deleting_dtor

// @f4 0x14282bcb0
namespace ns_BSLightingShaderMaterialLandscape_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialLandscape_dtor(void*, int);

void* BSLightingShaderMaterialLandscape_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialLandscape_dtor(apArg1, apArg2);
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
}   // namespace ns_BSLightingShaderMaterialLandscape_scalar_deleting_dtor

// @f4 0x14282bd10
namespace ns_BSLightingShaderMaterialMultiLayerParallax_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialMultiLayerParallax_dtor(void*, int);

void* BSLightingShaderMaterialMultiLayerParallax_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialMultiLayerParallax_dtor(apArg1, apArg2);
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
}   // namespace ns_BSLightingShaderMaterialMultiLayerParallax_scalar_deleting_dtor

// @f4 0x14282bd70
namespace ns_BSLightingShaderMaterialParallax_scalar_deleting_dtor {
struct ShaderMaterial;
struct TriggerEnterEventSink;

extern const void* const BSLightingShaderMaterialParallax_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct NiTexture
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct BSLightingShaderMaterialParallax
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spDiffuseTexture;
    uint64_t spNormalTexture;
    uint64_t spRimSoftLightingTexture;
    uint64_t spSmoothnessSpecMaskTexture;
    uint64_t spLookupTexture;
    uint64_t unk70;
    uint64_t spTextureSet;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    NiTexture* spHeightTexture;
};
void BSLightingShaderMaterialBase_dtor(ShaderMaterial*);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);

void* BSLightingShaderMaterialParallax_scalar_deleting_dtor(BSLightingShaderMaterialParallax* object, uint32_t flags)
{
    object->vtable = BSLightingShaderMaterialParallax_vftable;

    NiTexture* handle = object->spHeightTexture;
    if (handle != 0) {
        object->spHeightTexture = 0;
        long count0 = _InterlockedDecrement(&handle->m_uiRefCount);
        if (count0 == 0)
            handle->DeleteThis();
    }

    handle = object->spHeightTexture;
    if (handle != 0) {
        if (_InterlockedDecrement(&handle->m_uiRefCount) == 0)
            handle->DeleteThis();
    }

    BSLightingShaderMaterialBase_dtor((ShaderMaterial*)object);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (TriggerEnterEventSink*)object, 0);
    }

    return object;
}
}   // namespace ns_BSLightingShaderMaterialParallax_scalar_deleting_dtor

// @f4 0x14282be20
namespace ns_BSLightingShaderMaterialParallaxOcc_scalar_deleting_dtor {
struct ShaderMaterial;
struct TriggerEnterEventSink;

extern "C" const void* const BSLightingShaderMaterialParallaxOcc_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct NiTexture
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct BSLightingShaderMaterialParallaxOcc
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spDiffuseTexture;
    uint64_t spNormalTexture;
    uint64_t spRimSoftLightingTexture;
    uint64_t spSmoothnessSpecMaskTexture;
    uint64_t spLookupTexture;
    uint64_t unk70;
    uint64_t spTextureSet;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    NiTexture* spHeightTexture;
};
void BSLightingShaderMaterialBase_dtor(ShaderMaterial*);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);

void* BSLightingShaderMaterialParallaxOcc_scalar_deleting_dtor(BSLightingShaderMaterialParallaxOcc* object, uint32_t flags)
{
    object->vtable = BSLightingShaderMaterialParallaxOcc_vftable;

    NiTexture* previous = object->spHeightTexture;
    if (previous) {
        object->spHeightTexture = 0;
        long count0 = _InterlockedDecrement(&previous->m_uiRefCount);
        if (count0 == 0)
            previous->DeleteThis();
    }

    NiTexture* current = object->spHeightTexture;
    if (current) {
        if (_InterlockedDecrement(&current->m_uiRefCount) == 0)
            current->DeleteThis();
    }

    BSLightingShaderMaterialBase_dtor((ShaderMaterial*)object);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (TriggerEnterEventSink*)object, 0);
    }

    return object;
}
}   // namespace ns_BSLightingShaderMaterialParallaxOcc_scalar_deleting_dtor

// @f4 0x14282bed0
namespace ns_BSLightingShaderMaterialSkinTint_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSLightingShaderMaterialBase_dtor(void* object);

// src: RTTI (BSLightingShaderMaterialSkinTint, vtable slot 0 is its scalar deleting destructor)
class BSLightingShaderMaterialSkinTint
{
public:
	virtual ~BSLightingShaderMaterialSkinTint() { BSLightingShaderMaterialBase_dtor(this); }

	void* BSLightingShaderMaterialSkinTint_scalar_deleting_dtor(unsigned int flags);
};

void* BSLightingShaderMaterialSkinTint::BSLightingShaderMaterialSkinTint_scalar_deleting_dtor(unsigned int flags)
{
	this->BSLightingShaderMaterialSkinTint::~BSLightingShaderMaterialSkinTint();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSLightingShaderMaterialSkinTint_scalar_deleting_dtor

// @f4 0x14282bf30
namespace ns_BSLightingShaderMaterialSnow_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialBase_dtor(void*, int);

void* BSLightingShaderMaterialSnow_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSLightingShaderMaterialSnow_scalar_deleting_dtor

// @f4 0x14282bfe0  bsshader/shaders/BSLightingShaderMaterial.h:282
void* BSLightingShaderMaterialEnvmap_IsLightingShaderMaterialEnvmap(void* self) {
    return self;
}

// @f4 0x14282bff0  bsshader/shaders/BSLightingShaderMaterial.cpp:664
namespace ns_BSLightingShaderMaterialBase_LoadBaseTextures {
typedef uint64_t (*MemberCallback_24)(uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback_3b)(uint64_t, uint32_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback_52)(uint64_t, uint32_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback_69)(uint64_t, uint32_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback_81)(uint64_t, uint32_t, uint64_t, uint8_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern uint64_t BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern uint64_t BSGraphics_gState_pDefaultTextureWhite_m_pObject;

void BSLightingShaderMaterialBase_LoadBaseTextures(uint64_t self, uint64_t apTextureSet)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(apTextureSet);
    (*reinterpret_cast<const MemberCallback_24*>(value151 + 0x158))(apTextureSet, 0, self + 0x48, 1);
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(apTextureSet);
    (*reinterpret_cast<const MemberCallback_3b*>(value421 + 0x158))(apTextureSet, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1), self + 0x50, 0);
    const uint64_t value651 = *reinterpret_cast<const uint64_t*>(apTextureSet);
    (*reinterpret_cast<const MemberCallback_52*>(value651 + 0x158))(apTextureSet, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x2), self + 0x58, 0);
    const uint64_t value881 = *reinterpret_cast<const uint64_t*>(apTextureSet);
    (*reinterpret_cast<const MemberCallback_69*>(value881 + 0x158))(apTextureSet, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x7), self + 0x60, 0);
    const uint64_t value1111 = *reinterpret_cast<const uint64_t*>(apTextureSet);
    (*reinterpret_cast<const MemberCallback_81*>(value1111 + 0x158))(apTextureSet, 3, self + 0x68, 1);
    const uint64_t value1351 = *reinterpret_cast<const uint64_t*>(self + 0x60);
    const uint64_t value1391 = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
    if (!(value1351 != value1391)) {
        const uint64_t value1481 = BSGraphics_gState_pDefaultTextureWhite_m_pObject;
        if (!(value1351 == value1481)) {
            if (!(value1481 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value1481)->value);
            }
            *reinterpret_cast<uint64_t*>(self + 0x60) = value1481;
            if (!(value1351 == 0)) {
                const uint32_t atomicValue1781 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1351)->value));
                if (!(atomicValue1781 != 0)) {
                    const uint64_t value1841 = *reinterpret_cast<const uint64_t*>(value1351);
                    reinterpret_cast<NiRefObject*>(value1351)->DeleteThis();
                }
            }
        }
    }
}
}   // namespace ns_BSLightingShaderMaterialBase_LoadBaseTextures

// @f4 0x14282c0c0  bsshader/shaders/BSLightingShaderMaterial.cpp:682
namespace ns_BSLightingShaderMaterialBase_LoadBaseTextures_BSResource {
typedef uint64_t (*MemberCallback_33)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback_52)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback_71)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback_90)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback_af)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern uint64_t BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern uint64_t BSGraphics_gState_pDefaultTextureWhite_m_pObject;

void BSLightingShaderMaterialBase_LoadBaseTextures_BSResource(uint64_t self, uint64_t apTextureSet, uint64_t apInHandles)
{
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(apTextureSet);
    (*reinterpret_cast<const MemberCallback_33*>(value211 + 0x150))(apTextureSet, apInHandles, 0, self + 0x48, 1);
    const uint64_t value571 = *reinterpret_cast<const uint64_t*>(apTextureSet);
    (*reinterpret_cast<const MemberCallback_52*>(value571 + 0x150))(apTextureSet, apInHandles + 0x8, 1, self + 0x50, 0);
    const uint64_t value881 = *reinterpret_cast<const uint64_t*>(apTextureSet);
    (*reinterpret_cast<const MemberCallback_71*>(value881 + 0x150))(apTextureSet, apInHandles + 0x10, 2, self + 0x58, 0);
    const uint64_t value1191 = *reinterpret_cast<const uint64_t*>(apTextureSet);
    (*reinterpret_cast<const MemberCallback_90*>(value1191 + 0x150))(apTextureSet, apInHandles + 0x38, 7, self + 0x60, 0);
    const uint64_t value1501 = *reinterpret_cast<const uint64_t*>(apTextureSet);
    (*reinterpret_cast<const MemberCallback_af*>(value1501 + 0x150))(apTextureSet, apInHandles + 0x18, 3, self + 0x68, 1);
    const uint64_t value1811 = *reinterpret_cast<const uint64_t*>(self + 0x60);
    const uint64_t value1851 = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
    if (!(value1811 != value1851)) {
        const uint64_t value1941 = BSGraphics_gState_pDefaultTextureWhite_m_pObject;
        if (!(value1811 == value1941)) {
            if (!(value1941 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value1941)->value);
            }
            *reinterpret_cast<uint64_t*>(self + 0x60) = value1941;
            if (!(value1811 == 0)) {
                const uint32_t atomicValue2241 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1811)->value));
                if (!(atomicValue2241 != 0)) {
                    const uint64_t value2301 = *reinterpret_cast<const uint64_t*>(value1811);
                    reinterpret_cast<NiRefObject*>(value1811)->DeleteThis();
                }
            }
        }
    }
}
}   // namespace ns_BSLightingShaderMaterialBase_LoadBaseTextures_BSResource

// @f4 0x14282c1d0  bsshader/shaders/BSLightingShaderMaterial.cpp:729
extern char BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures[];
void* BSTextureSet_AttemptPrefetch(void* a, void* b, void* table, uint32_t count, uint32_t flags);

// Calls BSTextureSet_AttemptPrefetch for the third argument with the 5-entry table at 0x1430967d8.
void* BSLightingShaderMaterialBase_PrefetchBaseTextures(void* unused1, void* b, void* a)
{
    return BSTextureSet_AttemptPrefetch(a, b, BSLightingShaderMaterialBase_PrefetchBaseTextures_cbaseTextures, 5, 0);
}

// @f4 0x142b4b880  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSLightingShaderMaterial {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSLightingShaderMaterial();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSLightingShaderMaterial()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSLightingShaderMaterial);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSLightingShaderMaterial

// @f4 0x142b4b890  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLightingShaderMaterial {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLightingShaderMaterial();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLightingShaderMaterial()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLightingShaderMaterial);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLightingShaderMaterial

// @f4 0x142c091b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSLightingShaderMaterial {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSLightingShaderMaterial()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSLightingShaderMaterial

// @f4 0x142c091c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLightingShaderMaterial {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLightingShaderMaterial()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLightingShaderMaterial
