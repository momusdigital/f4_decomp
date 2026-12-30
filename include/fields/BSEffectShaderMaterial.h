#pragma once
// The members of BSEffectShaderMaterial by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSEffectShaderMaterial
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0x20];
    unsigned int uiHashKey;   // 0x2c
    unsigned int uiUniqueCode;   // 0x30
    char pad34[0x4];
    float kFalloffData_r;   // 0x38
    float kFalloffData_g;   // 0x3c
    float kFalloffData_b;   // 0x40
    float kFalloffData_a;   // 0x44
    float kBaseColor_r;   // 0x48
    float kBaseColor_g;   // 0x4c
    float kBaseColor_b;   // 0x50
    float kBaseColor_a;   // 0x54
    void *spBaseTexture_m_pObject;   // 0x58
    void *spGrayscaleTexture_m_pObject;   // 0x60
    void *spEnvMap_m_pObject;   // 0x68
    void *spEnvMapMask_m_pObject;   // 0x70
    void *spNormalMap_m_pObject;   // 0x78
    float fSoftFalloffDepth;   // 0x80
    float fBaseColorScale;   // 0x84
    void *strTextureFilename_pData;   // 0x88
    void *strGrayscaleTextureFilename_pData;   // 0x90
    void *strEnvmapFilename_pData;   // 0x98
    void *strEnvmapMaskFilename_pData;   // 0xa0
    void *strNormalFilename_pData;   // 0xa8
    float fEnvmapScale;   // 0xb0
    unsigned char ucTextureClampMode;   // 0xb4
    unsigned char ucLightingInfluence;   // 0xb5
    unsigned char ucEnvmapMinLOD;   // 0xb6
    char padb7[0x1];
};
}
