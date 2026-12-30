// Functions of bsshader/shaders/BSEffectShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "fields/BSEffectShaderMaterial.h"
#include "types/BSEffectShaderMaterial.h"
#include "enums/BSCRC32.h"

// @f4 0x142884610  bsshader/shaders/BSEffectShaderMaterial.cpp:60
namespace ns_BSEffectShaderMaterial_ctor {
extern "C" {
extern unsigned char BSEffectShaderMaterial_vftable[];
extern uint32_t NiColorA_WHITE;
extern uint32_t NiColorA_WHITE_g;
extern uint32_t NiColorA_WHITE_b;
extern uint32_t NiColorA_WHITE_a;
void BSShaderMaterial_ctor(void*);
void* BSFixedString_ctor(void*);
}

class NiTexture
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

private:
    void* m_vtable;
    volatile long m_uiRefCount;
};

extern "C" {
extern NiTexture* BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
extern NiTexture* BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern NiTexture* BSGraphics_gState_pDefaultTextureWhite_m_pObject;
}

static inline void AssignTexture(NiTexture*& field, NiTexture* const& value)
{
    field = value;
    NiTexture* texture = value;
    if (texture)
        texture->IncRefCount();
    field = texture;
}

struct NiColorA
{
    uint32_t r;
    uint32_t g;
    uint32_t b;
    uint32_t a;
};

struct BSEffectShaderMaterial
{
    void* vtable;
    uint8_t pad08[0x30];
    NiColorA kFalloffData;
    NiColorA kBaseColor;
    NiTexture* spBaseTexture;
    NiTexture* spGrayscaleTexture;
    NiTexture* spEnvMap;
    NiTexture* spEnvMapMask;
    NiTexture* spNormalMap;
    float fSoftFalloffDepth;
    float fBaseColorScale;
    BSFixedString strTextureFilename;
    BSFixedString strGrayscaleTextureFilename;
    BSFixedString strEnvmapFilename;
    BSFixedString strEnvmapMaskFilename;
    BSFixedString strNormalFilename;
    float fEnvmapScale;
    uint8_t ucTextureClampMode;
    uint8_t ucLightingInfluence;
    uint8_t ucEnvmapMinLOD;
    uint8_t padB7;
};

static_assert(sizeof(BSEffectShaderMaterial) == 184, "layout");

extern "C" BSEffectShaderMaterial* BSEffectShaderMaterial_ctor(BSEffectShaderMaterial* apArg1)
{
    BSShaderMaterial_ctor(apArg1);
    apArg1->vtable = BSEffectShaderMaterial_vftable;
    *(uint64_t*)&apArg1->kFalloffData = 0;
    *((uint64_t*)&apArg1->kFalloffData + 1) = 0;
    apArg1->kBaseColor.r = NiColorA_WHITE;
    apArg1->kBaseColor.g = NiColorA_WHITE_g;
    apArg1->kBaseColor.b = NiColorA_WHITE_b;
    apArg1->kBaseColor.a = NiColorA_WHITE_a;
    AssignTexture(apArg1->spBaseTexture, BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject);
    AssignTexture(apArg1->spGrayscaleTexture, BSGraphics_gState_pDefaultTextureNormalMap_m_pObject);
    AssignTexture(apArg1->spEnvMap, BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject);
    AssignTexture(apArg1->spEnvMapMask, BSGraphics_gState_pDefaultTextureWhite_m_pObject);
    AssignTexture(apArg1->spNormalMap, BSGraphics_gState_pDefaultTextureNormalMap_m_pObject);
    apArg1->fSoftFalloffDepth = 100.0f;
    apArg1->fBaseColorScale = 1.0f;
    BSFixedString_ctor(&apArg1->strTextureFilename);
    BSFixedString_ctor(&apArg1->strGrayscaleTextureFilename);
    BSFixedString_ctor(&apArg1->strEnvmapFilename);
    BSFixedString_ctor(&apArg1->strEnvmapMaskFilename);
    BSFixedString_ctor(&apArg1->strNormalFilename);
    apArg1->fEnvmapScale = 1.0f;
    apArg1->ucTextureClampMode = (uint8_t)3;
    apArg1->ucLightingInfluence = (uint8_t)0xff;
    apArg1->ucEnvmapMinLOD = (uint8_t)0;
    return apArg1;
}
}   // namespace ns_BSEffectShaderMaterial_ctor

// @f4 0x142884770  bsshader/shaders/BSEffectShaderMaterial.cpp:67
namespace ns_BSEffectShaderMaterial_dtor {
struct BSEffectShaderMaterial;
struct NiTexture;
struct NiRefObject;
struct Object4;
struct Object5;
struct Object6;

struct BSEffectShaderMaterial
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    NiTexture* spBaseTexture; // +0x58
    NiRefObject* spGrayscaleTexture; // +0x60
    Object4* spEnvMap; // +0x68
    Object6* spEnvMapMask; // +0x70
    Object5* spNormalMap; // +0x78
    uint8_t pad80[0x8];
    unsigned char m88; // +0x88
    uint8_t pad89[0x7];
    unsigned char m90; // +0x90
    uint8_t pad91[0x7];
    unsigned char m98; // +0x98
    uint8_t pad99[0x7];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    unsigned char ma8; // +0xa8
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

struct Object6
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char BSEffectShaderMaterial_vftable[];
void* BSFixedString_dtor(void*);
void BSShaderMaterial_dtor(void*);

void BSEffectShaderMaterial_dtor(BSEffectShaderMaterial* apArg1)
{
    apArg1->m0 = BSEffectShaderMaterial_vftable;
    if (apArg1->spBaseTexture != 0)
    {
        NiTexture* value = apArg1->spBaseTexture;
        apArg1->spBaseTexture = 0;
        long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apArg1->spGrayscaleTexture != 0)
    {
        NiRefObject* value3 = apArg1->spGrayscaleTexture;
        apArg1->spGrayscaleTexture = 0;
        if (_InterlockedDecrement((long*)&value3->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
    if (apArg1->spEnvMap != 0)
    {
        Object4* value5 = apArg1->spEnvMap;
        apArg1->spEnvMap = 0;
        if (_InterlockedDecrement((long*)&value5->m_uiRefCount) == 0)
        {
            value5->DeleteThis();
        }
    }
    if (apArg1->spNormalMap != 0)
    {
        Object5* value7 = apArg1->spNormalMap;
        apArg1->spNormalMap = 0;
        if (_InterlockedDecrement((long*)&value7->m_uiRefCount) == 0)
        {
            value7->DeleteThis();
        }
    }
    BSFixedString_dtor(&apArg1->ma8);
    BSFixedString_dtor(&apArg1->ma0);
    BSFixedString_dtor(&apArg1->m98);
    BSFixedString_dtor(&apArg1->m90);
    BSFixedString_dtor(&apArg1->m88);
    if (apArg1->spNormalMap != 0)
    {
        Object5* value14 = apArg1->spNormalMap;
        if (_InterlockedDecrement((long*)&apArg1->spNormalMap->m_uiRefCount) == 0)
        {
            value14->DeleteThis();
        }
    }
    if (apArg1->spEnvMapMask != 0)
    {
        Object6* value16 = apArg1->spEnvMapMask;
        if (_InterlockedDecrement((long*)&apArg1->spEnvMapMask->m_uiRefCount) == 0)
        {
            value16->DeleteThis();
        }
    }
    if (apArg1->spEnvMap != 0)
    {
        Object4* value18 = apArg1->spEnvMap;
        if (_InterlockedDecrement((long*)&apArg1->spEnvMap->m_uiRefCount) == 0)
        {
            value18->DeleteThis();
        }
    }
    if (apArg1->spGrayscaleTexture != 0)
    {
        NiRefObject* value20 = apArg1->spGrayscaleTexture;
        if (_InterlockedDecrement((long*)&apArg1->spGrayscaleTexture->m_uiRefCount) == 0)
        {
            value20->DeleteThis();
        }
    }
    if (apArg1->spBaseTexture != 0)
    {
        NiTexture* value22 = apArg1->spBaseTexture;
        if (_InterlockedDecrement((long*)&apArg1->spBaseTexture->m_uiRefCount) == 0)
        {
            value22->DeleteThis();
        }
    }
    BSShaderMaterial_dtor(apArg1);
}
}   // namespace ns_BSEffectShaderMaterial_dtor

// @f4 0x1428848c0  bsshader/shaders/BSEffectShaderMaterial.cpp:79
namespace ns_BSEffectShaderMaterial_Create {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSEffectShaderMaterial_ctor(void*);

void BSEffectShaderMaterial_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 184, 0, 0);
    if (result != 0) {
        BSEffectShaderMaterial_ctor(result);
    }
}
}   // namespace ns_BSEffectShaderMaterial_Create

// @f4 0x142884920  bsshader/shaders/BSEffectShaderMaterial.cpp:98
// src: PC_PDB_2019 0x142884920 (declaration types; members are read and written at byte offsets)

uint8_t* BSFixedString_operator_assign(uint8_t*, uint8_t*);
void BSShaderMaterial_CopyMembers(uint8_t*, uint8_t*);

void BSEffectShaderMaterial_CopyMembers(uint8_t* self, uint8_t* apSource)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t t0;
    uint64_t t1;
    int32_t interlockedDecrement;
    uint64_t t3;
    uint64_t t4;
    int32_t interlockedDecrement2;
    uint64_t t6;
    uint64_t t7;
    int32_t interlockedDecrement3;
    uint64_t t9;
    uint64_t t10;
    int32_t interlockedDecrement4;
    uint64_t t12;
    uint64_t t13;
    int32_t interlockedDecrement5;
    BSShaderMaterial_CopyMembers(self, apSource);
    t0 = *(uint64_t *)&((fields::BSEffectShaderMaterial *)self)->spBaseTexture_m_pObject;
    t1 = *(uint64_t*)(apSource + 0x58);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t *)&((fields::BSEffectShaderMaterial *)self)->spBaseTexture_m_pObject = v0;
        if ((t0 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t *)&((fields::BSEffectShaderMaterial *)self)->spGrayscaleTexture_m_pObject;
    t4 = *(uint64_t*)(apSource + 0x60);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t *)&((fields::BSEffectShaderMaterial *)self)->spGrayscaleTexture_m_pObject = v1;
        if ((t3 != (uint64_t)0)) {
            interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            if ((interlockedDecrement2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
            }
        }
    }
    t6 = *(uint64_t *)&((fields::BSEffectShaderMaterial *)self)->spEnvMap_m_pObject;
    t7 = *(uint64_t*)(apSource + 0x68);
    if ((t6 != t7)) {
        if ((t7 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
            v2 = t7;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint64_t *)&((fields::BSEffectShaderMaterial *)self)->spEnvMap_m_pObject = v2;
        if ((t6 != (uint64_t)0)) {
            interlockedDecrement3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t6 + 0x8));
            if ((interlockedDecrement3 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t6) + 0x8))();
            }
        }
    }
    t9 = *(uint64_t *)&((fields::BSEffectShaderMaterial *)self)->spEnvMapMask_m_pObject;
    t10 = *(uint64_t*)(apSource + 0x70);
    if ((t9 != t10)) {
        if ((t10 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t10 + 0x8));
            v3 = t10;
        } else {
            v3 = (uint64_t)0;
        }
        *(uint64_t *)&((fields::BSEffectShaderMaterial *)self)->spEnvMapMask_m_pObject = v3;
        if ((t9 != (uint64_t)0)) {
            interlockedDecrement4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t9 + 0x8));
            if ((interlockedDecrement4 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t9) + 0x8))();
            }
        }
    }
    t12 = *(uint64_t *)&((fields::BSEffectShaderMaterial *)self)->spNormalMap_m_pObject;
    t13 = *(uint64_t*)(apSource + 0x78);
    if ((t12 != t13)) {
        if ((t13 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t13 + 0x8));
            v4 = t13;
        } else {
            v4 = (uint64_t)0;
        }
        *(uint64_t *)&((fields::BSEffectShaderMaterial *)self)->spNormalMap_m_pObject = v4;
        if ((t12 != (uint64_t)0)) {
            interlockedDecrement5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t12 + 0x8));
            if ((interlockedDecrement5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t12) + 0x8))();
            }
        }
    }
    *(uint32_t *)&((fields::BSEffectShaderMaterial *)self)->kFalloffData_r = *(uint32_t*)(apSource + 0x38);
    *(uint32_t *)&((fields::BSEffectShaderMaterial *)self)->kFalloffData_g = *(uint32_t*)(apSource + 0x3c);
    *(uint32_t *)&((fields::BSEffectShaderMaterial *)self)->kFalloffData_b = *(uint32_t*)(apSource + 0x40);
    *(uint32_t *)&((fields::BSEffectShaderMaterial *)self)->kFalloffData_a = *(uint32_t*)(apSource + 0x44);
    *(uint32_t *)&((fields::BSEffectShaderMaterial *)self)->fSoftFalloffDepth = *(uint32_t*)(apSource + 0x80);
    *(uint32_t *)&((fields::BSEffectShaderMaterial *)self)->kBaseColor_r = *(uint32_t*)(apSource + 0x48);
    *(uint32_t *)&((fields::BSEffectShaderMaterial *)self)->kBaseColor_g = *(uint32_t*)(apSource + 0x4c);
    *(uint32_t *)&((fields::BSEffectShaderMaterial *)self)->kBaseColor_b = *(uint32_t*)(apSource + 0x50);
    *(uint32_t *)&((fields::BSEffectShaderMaterial *)self)->kBaseColor_a = *(uint32_t*)(apSource + 0x54);
    *(uint32_t *)&((fields::BSEffectShaderMaterial *)self)->fBaseColorScale = *(uint32_t*)(apSource + 0x84);
    BSFixedString_operator_assign((self + 0x88), (apSource + 0x88));
    BSFixedString_operator_assign((self + 0x90), (apSource + 0x90));
    BSFixedString_operator_assign((self + 0x98), (apSource + 0x98));
    BSFixedString_operator_assign((self + 0xa8), (apSource + 0xa8));
    BSFixedString_operator_assign((self + 0xa0), (apSource + 0xa0));
    ((fields::BSEffectShaderMaterial *)self)->ucTextureClampMode = (uint8_t)*(uint8_t*)(apSource + 0xb4);
    ((fields::BSEffectShaderMaterial *)self)->ucLightingInfluence = (uint8_t)*(uint8_t*)(apSource + 0xb5);
    ((fields::BSEffectShaderMaterial *)self)->ucEnvmapMinLOD = (uint8_t)*(uint8_t*)(apSource + 0xb6);
    *(uint32_t *)&((fields::BSEffectShaderMaterial *)self)->fEnvmapScale = *(uint32_t*)(apSource + 0xb0);
}

// @f4 0x142884b10  bsshader/shaders/BSEffectShaderMaterial.cpp:162
namespace ns_BSEffectShaderMaterial_ComputeCRC32 {
struct BSEffectShaderMaterial;

struct BSEffectShaderMaterial
{
    uint8_t pad0[0x38];
    float kFalloffData_r;
    float kFalloffData_g;
    float kFalloffData_b;
    float kFalloffData_a;
    float kBaseColor_r;
    float kBaseColor_g;
    float kBaseColor_b;
    float kBaseColor_a;
    uint8_t pad58[0x28];
    float fSoftFalloffDepth;
    float fBaseColorScale;
    unsigned char m88;
    uint8_t pad89[0x7];
    unsigned char m90;
    uint8_t pad91[0x7];
    unsigned char m98;
    uint8_t pad99[0x7];
    unsigned char ma0;
    uint8_t pada1[0x7];
    unsigned char ma8;
    uint8_t pada9[0x7];
    float fEnvmapScale;
    unsigned char ucTextureClampMode;
    unsigned char ucLightingInfluence;
    unsigned char ucEnvmapMinLOD;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    unsigned char m2c;
    unsigned char m2d;
    unsigned char m2e;
    unsigned char m2f;
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void BSCRC32_GenerateCRC(void*, void*, int, int);
const char* BSFixedString_QString(void*);
uint32_t BSShaderMaterial_ComputeCRC32(void*);

uint32_t BSEffectShaderMaterial_ComputeCRC32(BSEffectShaderMaterial* apArg1, uint32_t auiUnique, bool aCombining)
{
    uint32_t crc;
    StackObj20 db;
    crc = BSShaderMaterial_ComputeCRC32(apArg1);
    const char* text = BSFixedString_QString(&apArg1->m88);
    BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, text, BSCRC32::FORCE_CASE_UPPER, crc);
    text = BSFixedString_QString(&apArg1->m90);
    BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, text, BSCRC32::FORCE_CASE_UPPER, crc);
    text = BSFixedString_QString(&apArg1->m98);
    BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, text, BSCRC32::FORCE_CASE_UPPER, crc);
    text = BSFixedString_QString(&apArg1->ma8);
    BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, text, BSCRC32::FORCE_CASE_UPPER, crc);
    text = BSFixedString_QString(&apArg1->ma0);
    BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, text, BSCRC32::FORCE_CASE_UPPER, crc);
    uint8_t b4 = apArg1->ucTextureClampMode;
    float f3c = apArg1->kFalloffData_g;
    db.m0 = apArg1->kFalloffData_r;
    float f40 = apArg1->kFalloffData_b;
    db.m4 = f3c;
    db.m2c = b4;
    uint8_t b5 = apArg1->ucLightingInfluence;
    float f44 = apArg1->kFalloffData_a;
    db.m8 = f40;
    float f80 = apArg1->fSoftFalloffDepth;
    db.m2d = b5;
    uint8_t b6 = apArg1->ucEnvmapMinLOD;
    db.m10 = f80;
    float f48 = apArg1->kBaseColor_r;
    db.mc = f44;
    db.m2f = 0;
    db.m2e = b6;
    float f4c = apArg1->kBaseColor_g;
    db.m14 = f48;
    float f50 = apArg1->kBaseColor_b;
    db.m18 = f4c;
    float f54 = apArg1->kBaseColor_a;
    db.m1c = f50;
    float f84 = apArg1->fBaseColorScale;
    db.m20 = f54;
    float fb0 = apArg1->fEnvmapScale;
    db.m24 = f84;
    db.m28 = fb0;
    uint32_t result;
    BSCRC32_GenerateCRC(&result, &db, 0x30, crc);
    return result;
}
}   // namespace ns_BSEffectShaderMaterial_ComputeCRC32

// @f4 0x142884ca0  bsshader/shaders/BSEffectShaderMaterial.cpp:88
namespace ns_BSEffectShaderMaterial_GetDefault {
extern void* BSEffectShaderMaterial_pEffectDefault;

void* BSEffectShaderMaterial_GetDefault()
{
    return BSEffectShaderMaterial_pEffectDefault;
}
}   // namespace ns_BSEffectShaderMaterial_GetDefault

// @f4 0x142884cb0  bsshader/shaders/BSEffectShaderMaterial.cpp:128
class BSEffectShaderMaterial;

unsigned int BSEffectShaderMaterial_GetType(const BSEffectShaderMaterial*)
{
    return 1u;
}

// @f4 0x142884fd0  bsshader/shaders/BSEffectShaderMaterial.cpp:27
namespace ns_BSEffectShaderMaterial_CreateDefault {
extern void* BSEffectShaderMaterial_pEffectDefault;
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
struct BSShaderMaterial {
    char data[0xb8];
};
void BSEffectShaderMaterial_ctor(BSShaderMaterial* description);
void BSEffectShaderMaterial_dtor(BSShaderMaterial* description);
void* BSMaterialManager_RegisterMaterial(void* factory, BSShaderMaterial* description, void* a, void* b);

// Creates the object at 0x146732ca0 once, from a description built by BSEffectShaderMaterial_ctor.
void BSEffectShaderMaterial_CreateDefault()
{
    if (!BSEffectShaderMaterial_pEffectDefault) {
        BSShaderMaterial def;
        BSEffectShaderMaterial_ctor(&def);
        BSEffectShaderMaterial_pEffectDefault = BSMaterialManager_RegisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, &def, 0, 0);
        BSEffectShaderMaterial_dtor(&def);
    }
}
}   // namespace ns_BSEffectShaderMaterial_CreateDefault

// @f4 0x142885030  bsshader/shaders/BSEffectShaderMaterial.cpp:40

extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
extern void* BSEffectShaderMaterial_pEffectDefault;
void BSMaterialManager_UnregisterMaterial(void*, void*);

void BSEffectShaderMaterial::DestroyDefault()
{
    BSMaterialManager_UnregisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, BSEffectShaderMaterial_pEffectDefault);
    BSEffectShaderMaterial_pEffectDefault = 0;
}


// @f4 0x142885200  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSEffectShaderMaterial_lambda_96a68235_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x142885210  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSEffectShaderMaterial_lambda_96a68235_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSEffectShaderMaterial_lambda_96a68235_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSEffectShaderMaterial_lambda_96a68235_operator_call

// @f4 0x1428852a0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSEffectShaderMaterial_lambda_d86eeb18_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x1428852c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSEffectShaderMaterial_lambda_d86eeb18_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSEffectShaderMaterial_lambda_d86eeb18_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSEffectShaderMaterial_lambda_d86eeb18_helper_func_cdecl

// @f4 0x1428852f0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BSEffectShaderMaterial_ComputeCRC32_2_Databuffer {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-48 handle for the object and value.
uint32_t BSCRC32_CRC_BSEffectShaderMaterial_ComputeCRC32_2_Databuffer(Object* aData, uint32_t aInitialValue)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, aData, 48, aInitialValue);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_BSEffectShaderMaterial_ComputeCRC32_2_Databuffer

// @f4 0x142885320  bscore/BSCRC32.h:71
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x30-byte object, continuing from seed.
uint32_t BSCRC32_CRC_BSEffectShaderMaterial(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, object, 0x30, seed);
    return result;
}

// @f4 0x142885350
namespace ns_BSEffectShaderMaterial_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSEffectShaderMaterial_dtor(void*, int);

void* BSEffectShaderMaterial_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSEffectShaderMaterial_dtor(apArg1, apArg2);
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
}   // namespace ns_BSEffectShaderMaterial_scalar_deleting_dtor

// @f4 0x142b4e230  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShaderMaterial();

void init_BSResource_StreamerTraits_MaxKeyValue_BSEffectShaderMaterial()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShaderMaterial);
}

// @f4 0x142c0ae00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShaderMaterial {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShaderMaterial()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShaderMaterial
