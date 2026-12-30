#pragma once
// The members of BSLightingShaderMaterialMultiLayerParallax by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSLightingShaderMaterialMultiLayerParallax
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0x20];
    unsigned int uiHashKey;   // 0x2c
    unsigned int uiUniqueCode;   // 0x30
    char pad34[0x4];
    float kSpecularColor_r;   // 0x38
    float kSpecularColor_g;   // 0x3c
    float kSpecularColor_b;   // 0x40
    char pad44[0x4];
    void *spDiffuseTexture_m_pObject;   // 0x48
    void *spNormalTexture_m_pObject;   // 0x50
    void *spRimSoftLightingTexture_m_pObject;   // 0x58
    void *spSmoothnessSpecMaskTexture_m_pObject;   // 0x60
    void *spLookupTexture_m_pObject;   // 0x68
    int eTextureClampMode;   // 0x70
    char pad74[0x4];
    void *spTextureSet_m_pObject;   // 0x78
    float fMaterialAlpha;   // 0x80
    float fRefractionPower;   // 0x84
    float fSmoothness;   // 0x88
    float fSpecularColorScale;   // 0x8c
    float fFresnelPower;   // 0x90
    float fWetnessControl_SpecScale;   // 0x94
    float fWetnessControl_SpecPowerScale;   // 0x98
    float fWetnessControl_SpecMin;   // 0x9c
    float fWetnessControl_EnvMapScale;   // 0xa0
    float fWetnessControl_FresnelPower;   // 0xa4
    float fWetnessControl_Metalness;   // 0xa8
    float fSubSurfaceLightRolloff;   // 0xac
    float fRimLightPower;   // 0xb0
    float fBackLightPower;   // 0xb4
    float fLookupScale;   // 0xb8
    unsigned int LoadTextureSetLock_uiLock;   // 0xbc
    void *spLayerTexture_m_pObject;   // 0xc0
    void *spEnvTexture_m_pObject;   // 0xc8
    void *spEnvMaskTexture_m_pObject;   // 0xd0
    float fParallaxLayerThickness;   // 0xd8
    float fParallaxRefractionScale;   // 0xdc
    float fParallaxInnerLayerUScale;   // 0xe0
    float fParallaxInnerLayerVScale;   // 0xe4
    float fEnvmapScale;   // 0xe8
    char padec[0x4];
};
}
