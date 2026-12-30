// Functions of bsshader/shaders/BSWaterShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <d3d11.h>
#include <DirectXMath.h>
#include "NiPoint3A.h"
#include <xmmintrin.h>
#include "shared/NiColorA.h"
#include "NiPointer.h"
#include "types/NiPlane.h"
#include "types/BSShaderMaterial.h"

// @f4 0x142889dc0  bsshader/shaders/BSWaterShaderMaterial.cpp:65
namespace ns_BSWaterShaderMaterial_ctor {
// BSWaterShaderMaterial constructor (real name from the 1.10.155 program database).
// src: PDB 1.10.155

extern "C" {
extern const unsigned char BSWaterShaderMaterial_vftable[];
void BSShaderMaterial_ctor(void* self);
void NiPlane_ctor(void* plane);
}

struct VftableWriter
{
    const unsigned char** slot;
    explicit VftableWriter(const unsigned char** s) : slot(s) { *slot = BSWaterShaderMaterial_vftable; }
};



struct NiPointer
{
    void* m_pObject;
};

struct BSWaterShaderMaterial
{
    const unsigned char* vftable;   // 0x00
    unsigned char pad0[0x30];       // 0x08 .. 0x37
    NiPointer spStaticReflectionMap; // 0x38
    NiPointer spNormalMap01;         // 0x40
    NiPointer spNormalMap02;         // 0x48
    NiPointer spNormalMap03;         // 0x50
    NiColorA kShallowColor;          // 0x58
    NiColorA kDeepColor;             // 0x68
    NiColorA kReflectionColor;       // 0x78
    NiColorA kUnderwaterFogColor;    // 0x88
    NiColorA kLightSiltColor;        // 0x98
    NiColorA kDarkSiltColor;         // 0xa8
    NiColorA kVarAmounts;            // 0xb8
    NiColorA kWaterParams;           // 0xc8
    NiColorA kWaterParams2;          // 0xd8
    NiColorA kWaterParams3;          // 0xe8
    NiColorA kWaterParams4;          // 0xf8
    NiColorA kNormalsScroll1;        // 0x108
    NiColorA kNormalsScroll2;        // 0x118
    NiColorA kNormalsScale;          // 0x128
    NiColorA kNormalsAmplitude;      // 0x138
    NiPlane kReflectPlane;           // 0x148
    int uwTexOffsetX;                // 0x158
    int uwTexOffsetY;                // 0x15c
    bool bUpdateConstants;           // 0x160
    bool bUseDefaultReflectionTexture; // 0x161
    bool bUseSSR;                    // 0x162
};

BSWaterShaderMaterial* BSWaterShaderMaterial_ctor(BSWaterShaderMaterial* self)
{
    BSShaderMaterial_ctor(self);
    NiPlane* plane = &self->kReflectPlane;
    VftableWriter writer(&self->vftable);
    (void)writer;

    self->kShallowColor.r = 0.0f; self->kShallowColor.g = 0.0f; self->kShallowColor.b = 0.0f; self->kShallowColor.a = 0.0f;
    self->kDeepColor.r = 0.0f; self->kDeepColor.g = 0.0f; self->kDeepColor.b = 0.0f; self->kDeepColor.a = 0.0f;
    self->kReflectionColor.r = 0.0f; self->kReflectionColor.g = 0.0f; self->kReflectionColor.b = 0.0f; self->kReflectionColor.a = 0.0f;
    self->kUnderwaterFogColor.r = 0.0f; self->kUnderwaterFogColor.g = 0.0f; self->kUnderwaterFogColor.b = 0.0f; self->kUnderwaterFogColor.a = 0.0f;
    self->kLightSiltColor.r = 0.0f; self->kLightSiltColor.g = 0.0f; self->kLightSiltColor.b = 0.0f; self->kLightSiltColor.a = 0.0f;
    self->kDarkSiltColor.r = 0.0f; self->kDarkSiltColor.g = 0.0f; self->kDarkSiltColor.b = 0.0f; self->kDarkSiltColor.a = 0.0f;
    self->kVarAmounts.r = 0.0f; self->kVarAmounts.g = 0.0f; self->kVarAmounts.b = 0.0f; self->kVarAmounts.a = 0.0f;
    self->kWaterParams.r = 0.0f; self->kWaterParams.g = 0.0f; self->kWaterParams.b = 0.0f; self->kWaterParams.a = 0.0f;
    self->kWaterParams2.r = 0.0f; self->kWaterParams2.g = 0.0f; self->kWaterParams2.b = 0.0f; self->kWaterParams2.a = 0.0f;
    self->kWaterParams3.r = 0.0f; self->kWaterParams3.g = 0.0f; self->kWaterParams3.b = 0.0f; self->kWaterParams3.a = 0.0f;
    self->kWaterParams4.r = 0.0f; self->kWaterParams4.g = 0.0f; self->kWaterParams4.b = 0.0f; self->kWaterParams4.a = 0.0f;
    self->kNormalsScroll1.r = 0.0f; self->kNormalsScroll1.g = 0.0f; self->kNormalsScroll1.b = 0.0f; self->kNormalsScroll1.a = 0.0f;
    self->kNormalsScroll2.r = 0.0f; self->kNormalsScroll2.g = 0.0f; self->kNormalsScroll2.b = 0.0f; self->kNormalsScroll2.a = 0.0f;
    self->spStaticReflectionMap.m_pObject = nullptr;
    self->spNormalMap01.m_pObject = nullptr;
    self->kNormalsScale.r = 0.0f; self->kNormalsScale.g = 0.0f; self->kNormalsScale.b = 0.0f; self->kNormalsScale.a = 0.0f;
    self->spNormalMap02.m_pObject = nullptr;
    self->kNormalsAmplitude.r = 0.0f; self->kNormalsAmplitude.g = 0.0f; self->kNormalsAmplitude.b = 0.0f; self->kNormalsAmplitude.a = 0.0f;
    self->spNormalMap03.m_pObject = nullptr;

    NiPlane_ctor(plane);

    self->uwTexOffsetX = 0;
    self->uwTexOffsetY = 0;
    self->bUseDefaultReflectionTexture = false;
    self->bUseSSR = true;
    return self;
}
}   // namespace ns_BSWaterShaderMaterial_ctor

// @f4 0x142889ff0  bsshader/shaders/BSWaterShaderMaterial.cpp:109
namespace ns_BSWaterShaderMaterial_CopyMembers {
struct NiTexture {
    virtual ~NiTexture();
    virtual void DeleteThis();
    long references;

    void IncRefCount() { _InterlockedIncrement(&references); }
    void DecRefCount()
    {
        unsigned newRefCount = _InterlockedDecrement(&references);
        if (newRefCount == 0)
            DeleteThis();
    }
};
struct TexturePointer {
    NiTexture* texture;
    TexturePointer& operator=(const TexturePointer& other) {
        NiTexture* previous = texture;
        NiTexture* replacement = other.texture;
        if (previous != replacement) {
            if (replacement)
                replacement->IncRefCount();
            texture = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
};
struct WaterColor {
    float r, g, b, a;
    WaterColor& operator=(const WaterColor& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }
};
extern void BSShaderMaterial_CopyMembers(BSShaderMaterial*, const BSShaderMaterial*);
struct BSWaterShaderMaterial : BSShaderMaterial {
    TexturePointer textures[4];
    WaterColor shallow, deep, reflection, alternateShallow, refraction, specular;
    WaterColor surface, waveParameters[4], textureParameters[3], depthParameters, extraParameters;
    float parameters[2];
    unsigned char options[3];

    void CopyMembers(const BSShaderMaterial* other);
};

// src: RTTI BSWaterShaderMaterial and BSShaderMaterial virtual slot 2
void BSWaterShaderMaterial::CopyMembers(const BSShaderMaterial* apSource) {
    BSShaderMaterial_CopyMembers(this, apSource);
    const BSWaterShaderMaterial* water = static_cast<const BSWaterShaderMaterial*>(apSource);
    shallow = water->shallow;
    deep = water->deep;
    reflection = water->reflection;
    alternateShallow = water->alternateShallow;
    refraction = water->refraction;
    specular = water->specular;
    surface = water->surface;
    waveParameters[0] = water->waveParameters[0];
    waveParameters[1] = water->waveParameters[1];
    waveParameters[2] = water->waveParameters[2];
    waveParameters[3] = water->waveParameters[3];
    textureParameters[0] = water->textureParameters[0];
    textureParameters[1] = water->textureParameters[1];
    textureParameters[2] = water->textureParameters[2];
    depthParameters = water->depthParameters;
    extraParameters = water->extraParameters;
    parameters[0] = water->parameters[0];
    parameters[1] = water->parameters[1];
    options[0] = water->options[0];
    options[1] = water->options[1];
    textures[0] = water->textures[0];
    textures[1] = water->textures[1];
    textures[2] = water->textures[2];
    textures[3] = water->textures[3];
    options[2] = water->options[2];
}
}   // namespace ns_BSWaterShaderMaterial_CopyMembers

// @f4 0x14288a3d0  bsshader/shaders/BSWaterShaderMaterial.cpp:172
namespace ns_BSWaterShaderMaterial_ComputeCRC32 {
// Gamebryo math types.
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& kOther)
    {
        x = kOther.x;
        y = kOther.y;
        z = kOther.z;
        return *this;
    }

    float x, y, z;
};

class NiColorA {
public:
    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f) : r(fR), g(fG), b(fB), a(fA) {}

    float r, g, b, a;
};

class NiPlane {
public:
    NiPlane();

    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiTexture;


namespace BSCRC32 {
    void GenerateCRC(unsigned int& uiCRC, const void* __restrict pData, unsigned int uiSize, unsigned int uiSeed);
}

class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;

    char pad08[0x38 - 0x08];
};

class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;

    NiPointer<NiTexture> spStaticReflectionMap;  // 38
    NiPointer<NiTexture> spNormalMap01;          // 40
    NiPointer<NiTexture> spNormalMap02;          // 48
    NiPointer<NiTexture> spNormalMap03;          // 50
    NiColorA kShallowColor;                      // 58
    NiColorA kDeepColor;                         // 68
    NiColorA kReflectionColor;                   // 78
    NiColorA kUnderwaterFogColor;                // 88
    NiColorA kLightSiltColor;                    // 98
    NiColorA kDarkSiltColor;                     // A8
    NiColorA kVarAmounts;                        // B8
    NiColorA kWaterParams;                       // C8
    NiColorA kWaterParams2;                      // D8
    NiColorA kWaterParams3;                      // E8
    NiColorA kWaterParams4;                      // F8
    NiColorA kNormalsScroll1;                    // 108
    NiColorA kNormalsScroll2;                    // 118
    NiColorA kNormalsScale;                      // 128
    NiColorA kNormalsAmplitude;                  // 138
    NiPlane kReflectPlane;                       // 148
    int uwTexOffsetX;                            // 158
    int uwTexOffsetY;                            // 15C
    bool bUpdateConstants;                       // 160
    bool bUseDefaultReflectionTexture;           // 161
    bool bUseSSR;                                // 162
};

// src: PC_PDB_2019 0x14288a3d0
unsigned int BSWaterShaderMaterial::ComputeCRC32(unsigned int auiUnique, bool aCombining) const
{
    // The values that make two water materials different, packed for hashing.
    struct CRCData {
        NiColorA kShallowColor;
        NiColorA kDeepColor;
        NiColorA kVarAmounts;
        NiColorA kWaterParams;
        NiColorA kWaterParams2;
        NiColorA kWaterParams3;
        NiColorA kWaterParams4;
        NiColorA kNormalsScroll1;
        NiColorA kNormalsScroll2;
        NiColorA kNormalsScale;
        NiColorA kNormalsAmplitude;
        NiPlane kReflectPlane;
        int uwTexOffsetX;
        int uwTexOffsetY;
        bool bUseSSR;
    } db;

    unsigned int uiBaseCRC = BSShaderMaterial::ComputeCRC32(auiUnique, aCombining);
    db.kShallowColor = kShallowColor;
    db.kDeepColor = kDeepColor;
    db.kVarAmounts = kVarAmounts;
    db.kWaterParams = kWaterParams;
    db.kWaterParams2 = kWaterParams2;
    db.kWaterParams3 = kWaterParams3;
    db.kWaterParams4 = kWaterParams4;
    db.kNormalsScroll1 = kNormalsScroll1;
    db.kNormalsScroll2 = kNormalsScroll2;
    db.kNormalsScale = kNormalsScale;
    db.kNormalsAmplitude = kNormalsAmplitude;
    db.kReflectPlane = kReflectPlane;
    db.uwTexOffsetX = uwTexOffsetX;
    db.uwTexOffsetY = uwTexOffsetY;
    db.bUseSSR = bUseSSR;

    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, &db, sizeof(db), uiBaseCRC);
    return uiCRC;
}
}   // namespace ns_BSWaterShaderMaterial_ComputeCRC32

// @f4 0x14288a540  bsshader/shaders/BSWaterShaderMaterial.cpp:84
namespace ns_BSWaterShaderMaterial_Create {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSWaterShaderMaterial {
    char unknown[0x168];

public:
    BSWaterShaderMaterial() throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    BSWaterShaderMaterial* BSWaterShaderMaterial_Create();
};

BSWaterShaderMaterial* BSWaterShaderMaterial::BSWaterShaderMaterial_Create()
{
    return new BSWaterShaderMaterial;
}
}   // namespace ns_BSWaterShaderMaterial_Create

// @f4 0x14288a5a0  bsshader/shaders/BSWaterShaderMaterial.cpp:93
extern void* BSWaterShaderMaterial_pWaterDefault;

void* BSWaterShaderMaterial_GetDefault()
{
    return BSWaterShaderMaterial_pWaterDefault;
}

// @f4 0x14288a5b0  bsshader/shaders/BSWaterShaderMaterial.cpp:99
class BSWaterShaderMaterial;

unsigned int BSWaterShaderMaterial_GetType(const BSWaterShaderMaterial*)
{
    return 3u;
}

// @f4 0x14288a5c0  bsshader/shaders/BSWaterShaderMaterial.cpp:27
namespace ns_BSWaterShaderMaterial_CreateDefault {
extern void* BSWaterShaderMaterial_pWaterDefault;
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
struct BSWaterShaderMaterial {
    char data[0x168];
};
void BSWaterShaderMaterial_ctor(BSWaterShaderMaterial* description);
void BSWaterShaderMaterial_dtor(BSWaterShaderMaterial* description);
void* BSMaterialManager_RegisterMaterial(void* factory, BSShaderMaterial* description, void* a, void* b);

// Creates the object at 0x146732cd8 once, from a description built by BSWaterShaderMaterial_ctor.
void BSWaterShaderMaterial_CreateDefault()
{
    if (!BSWaterShaderMaterial_pWaterDefault) {
        BSWaterShaderMaterial def;
        BSWaterShaderMaterial_ctor(&def);
        BSWaterShaderMaterial_pWaterDefault = BSMaterialManager_RegisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, reinterpret_cast<BSShaderMaterial*>(&def), 0, 0);
        BSWaterShaderMaterial_dtor(&def);
    }
}
}   // namespace ns_BSWaterShaderMaterial_CreateDefault

// @f4 0x14288a620  bsshader/shaders/BSWaterShaderMaterial.cpp:40
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
extern void* BSWaterShaderMaterial_pWaterDefault;
void BSMaterialManager_UnregisterMaterial(void*, void*);

void BSWaterShaderMaterial_DestroyDefault()
{
    BSMaterialManager_UnregisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, BSWaterShaderMaterial_pWaterDefault);
    BSWaterShaderMaterial_pWaterDefault = 0;
}

// @f4 0x14288aa50  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BSWaterShaderMaterial_ComputeCRC32_2_Databuffer {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-204 handle for the object and value.
uint32_t BSCRC32_CRC_BSWaterShaderMaterial_ComputeCRC32_2_Databuffer(Object* aData, uint32_t aInitialValue)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, aData, 204, aInitialValue);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_BSWaterShaderMaterial_ComputeCRC32_2_Databuffer

// @f4 0x14288aa80  bscore/BSCRC32.h:71
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0xCC-byte object, continuing from seed.
uint32_t BSCRC32_CRC_BSWaterShaderMaterial(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, object, 0xCC, seed);
    return result;
}

// @f4 0x14288aab0
namespace ns_BSWaterShaderMaterial_ComputeCRC32_Databuffer_ctor {
struct Databuffer;


struct Databuffer
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	NiPlane kReflectPlane;
};

void NiPlane_ctor(void*);

Databuffer* BSWaterShaderMaterial_ComputeCRC32_Databuffer_ctor(Databuffer* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u98 = 0;
	apThis->ua0 = 0;
	apThis->ua8 = 0;
	NiPlane_ctor(&apThis->kReflectPlane);
	return apThis;
}
}   // namespace ns_BSWaterShaderMaterial_ComputeCRC32_Databuffer_ctor

// @f4 0x14288ab40
namespace ns_BSWaterShaderMaterial_scalar_deleting_dtor {
struct MemoryManager;

extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

class BSWaterShaderMaterial {
public:
    BSWaterShaderMaterial* BSWaterShaderMaterial_scalar_deleting_dtor(uint32_t destructionFlags);
};

void BSWaterShaderMaterial_dtor(BSWaterShaderMaterial* material);

BSWaterShaderMaterial* BSWaterShaderMaterial::BSWaterShaderMaterial_scalar_deleting_dtor(uint32_t destructionFlags)
{
    BSWaterShaderMaterial_dtor(this);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSWaterShaderMaterial_scalar_deleting_dtor
