#pragma once
// The members of BGSTextureSet by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSTextureSet
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0x5];
    short BoundData_BoundMin_x;   // 0x20
    short BoundData_BoundMin_y;   // 0x22
    short BoundData_BoundMin_z;   // 0x24
    short BoundData_BoundMax_x;   // 0x26
    short BoundData_BoundMax_y;   // 0x28
    short BoundData_BoundMax_z;   // 0x2a
    char pad2c[0xc];
    void *ObjectTemplate_ItemA_pBuffer;   // 0x38
    unsigned int ObjectTemplate_ItemA_iAllocSize;   // 0x40
    char pad44[0x4];
    unsigned int ObjectTemplate_ItemA_iSize;   // 0x48
    char pad4c[0xc];
    void *PreviewTransform_pTransform;   // 0x58
    char pad60[0x10];
    unsigned int m_uiRefCount;   // 0x70
    char pad74[0x4];
    void *cMaterialName_pData;   // 0x78
    char pad80[0x80];
    void *pDecalData;   // 0x100
    unsigned short iFlags;   // 0x108
    char pad10a[0x66];
    unsigned int MaterialData_uiRefCount;   // 0x170
    int MaterialData_eLightingShader;   // 0x174
    bool MaterialData_bSpecularEnabled;   // 0x178
    char pad179[0x3];
    float MaterialData_SpecularColor_r;   // 0x17c
    float MaterialData_SpecularColor_g;   // 0x180
    float MaterialData_SpecularColor_b;   // 0x184
    float MaterialData_fSpecularMult;   // 0x188
    float MaterialData_EmittanceColor_r;   // 0x18c
    float MaterialData_EmittanceColor_g;   // 0x190
    float MaterialData_EmittanceColor_b;   // 0x194
    float MaterialData_fEmittanceColorScale;   // 0x198
    float MaterialData_fLightingInfluence;   // 0x19c
    unsigned char MaterialData_ucEnvmapMinLOD;   // 0x1a0
    char pad1a1[0x3];
    float MaterialData_fSmoothness;   // 0x1a4
    float MaterialData_fFresnelPower_ShaderDataEntry;   // 0x1a8
    float MaterialData_fWetnessControl_SpecScale_ShaderDataEntry;   // 0x1ac
    float MaterialData_fWetnessControl_SpecPowerScale_ShaderDataEntry;   // 0x1b0
    float MaterialData_fWetnessControl_SpecMin_ShaderDataEntry;   // 0x1b4
    float MaterialData_fWetnessControl_EnvMapScale_ShaderDataEntry;   // 0x1b8
    float MaterialData_fWetnessControl_FresnelPower_ShaderDataEntry;   // 0x1bc
    float MaterialData_fWetnessControl_Metalness_ShaderDataEntry;   // 0x1c0
    bool MaterialData_bWetnessControl_ScreenSpaceReflections;   // 0x1c4
    char pad1c5[0x3];
    void *MaterialData_rootMaterialPath_pData;   // 0x1c8
    float MaterialData_fAlpha;   // 0x1d0
    float MaterialData_fEmittanceMult;   // 0x1d4
    float MaterialData_fLookupScale;   // 0x1d8
    bool MaterialData_bEmitEnabled;   // 0x1dc
    char pad1dd[0x3];
    void *MaterialData_materialPath_pData;   // 0x1e0
    bool MaterialData_bAlphaBlend;   // 0x1e8
    char pad1e9[0x3];
    int MaterialData_eAlphaSrcBlendMode;   // 0x1ec
    int MaterialData_eAlphaDestBlendMode;   // 0x1f0
    bool MaterialData_bAlphaTest;   // 0x1f4
    char pad1f5[0x3];
    int MaterialData_eAlphaTestFunction;   // 0x1f8
    unsigned char MaterialData_ucAlphaTestRef;   // 0x1fc
    bool MaterialData_bEnableEditorAlphaRef;   // 0x1fd
    bool MaterialData_bVertexColors;   // 0x1fe
    bool MaterialData_bVertexAlpha;   // 0x1ff
    bool MaterialData_bModelSpaceNormals;   // 0x200
    bool MaterialData_bDecal;   // 0x201
    bool MaterialData_bExternalEmittance;   // 0x202
    bool MaterialData_bHideSecret;   // 0x203
    bool MaterialData_bNoFade;   // 0x204
    bool MaterialData_bDismemberment;   // 0x205
    bool MaterialData_bFacegen;   // 0x206
    bool MaterialData_SkinTint;   // 0x207
    bool MaterialData_bHair;   // 0x208
    bool MaterialData_bTwoSided;   // 0x209
    bool MaterialData_bTree;   // 0x20a
    bool MaterialData_bBloodEnabled;   // 0x20b
    bool MaterialData_bUniqueAlphaProperty;   // 0x20c
    bool MaterialData_bEffectLightingEnabled;   // 0x20d
    bool MaterialData_bCastShadows;   // 0x20e
    bool MaterialData_bReceiveShadows;   // 0x20f
    bool MaterialData_bDissolveFade;   // 0x210
    bool MaterialData_bGlowmap;   // 0x211
    bool MaterialData_bAssumeShadowmask;   // 0x212
    bool MaterialData_bScreenSpaceReflections;   // 0x213
    bool MaterialData_bNonOccluder;   // 0x214
    bool MaterialData_bSkewSpecularAlpha;   // 0x215
    bool MaterialData_Tessellate;   // 0x216
    bool MaterialData_bBackLighting;   // 0x217
    bool MaterialData_bSubSurfaceLighting;   // 0x218
    bool MaterialData_bRimLighting;   // 0x219
    char pad21a[0x2];
    float MaterialData_fSubSurfaceRolloff;   // 0x21c
    float MaterialData_fRimPower;   // 0x220
    float MaterialData_fBackLightPower;   // 0x224
    bool MaterialData_bAnisoLighting;   // 0x228
    bool MaterialData_bZBufferWrite;   // 0x229
    bool MaterialData_bZBufferTest;   // 0x22a
    bool MaterialData_bRefraction;   // 0x22b
    float MaterialData_fRefractionPower;   // 0x22c
    bool MaterialData_bRefractionFalloff;   // 0x230
    char pad231[0x7];
    void *MaterialData_pLightingFloatControllerA_pBuffer;   // 0x238
    unsigned int MaterialData_pLightingFloatControllerA_iAllocSize;   // 0x240
    char pad244[0x4];
    unsigned int MaterialData_pLightingFloatControllerA_iSize;   // 0x248
    char pad24c[0x4];
    void *MaterialData_pLightingUShortControllerA_pBuffer;   // 0x250
    unsigned int MaterialData_pLightingUShortControllerA_iAllocSize;   // 0x258
    char pad25c[0x4];
    unsigned int MaterialData_pLightingUShortControllerA_iSize;   // 0x260
    char pad264[0x4];
    void *MaterialData_pLightingColorControllerA_pBuffer;   // 0x268
    unsigned int MaterialData_pLightingColorControllerA_iAllocSize;   // 0x270
    char pad274[0x4];
    unsigned int MaterialData_pLightingColorControllerA_iSize;   // 0x278
    char pad27c[0x4];
    void *MaterialData_pEffectFloatControllerA_pBuffer;   // 0x280
    unsigned int MaterialData_pEffectFloatControllerA_iAllocSize;   // 0x288
    char pad28c[0x4];
    unsigned int MaterialData_pEffectFloatControllerA_iSize;   // 0x290
    char pad294[0x4];
    void *MaterialData_pEffectColorControllerA_pBuffer;   // 0x298
    unsigned int MaterialData_pEffectColorControllerA_iAllocSize;   // 0x2a0
    char pad2a4[0x4];
    unsigned int MaterialData_pEffectColorControllerA_iSize;   // 0x2a8
    char pad2ac[0x4];
    void *MaterialData_pAlphaRefTestController;   // 0x2b0
    bool MaterialData_bParallax;   // 0x2b8
    bool MaterialData_bParallaxOcclusion;   // 0x2b9
    bool MaterialData_bMultiLayerParallax;   // 0x2ba
    char pad2bb[0x1];
    float MaterialData_fParallaxOcclusionHeightScale;   // 0x2bc
    float MaterialData_fParallaxOcclusionMaxPasses;   // 0x2c0
    float MaterialData_fParallaxLayerThickness;   // 0x2c4
    float MaterialData_fParallaxRefractionScale;   // 0x2c8
    float MaterialData_fParallaxInnerLayerUScale;   // 0x2cc
    float MaterialData_fParallaxInnerLayerVScale;   // 0x2d0
    float MaterialData_fDisplacementTextureBias;   // 0x2d4
    float MaterialData_fDisplacementTextureScale;   // 0x2d8
    float MaterialData_fTessellationPNScale;   // 0x2dc
    float MaterialData_fTessellationFadeDistance;   // 0x2e0
    float MaterialData_fTessellationBaseFactor;   // 0x2e4
    bool MaterialData_bTessellationNeedsDominantUVs;   // 0x2e8
    bool MaterialData_bTessellationNeedsCrackFreeNormals;   // 0x2e9
    bool MaterialData_bEnvironmentMapping;   // 0x2ea
    bool MaterialData_bEnvironmentMappingEye;   // 0x2eb
    bool MaterialData_bEnvironmentMappingWindow;   // 0x2ec
    char pad2ed[0x3];
    float MaterialData_fEnvironmentMappingMaskScale;   // 0x2f0
    int MaterialData_iSkyTYpe;   // 0x2f4
    bool MaterialData_bReflectionsEnabled;   // 0x2f8
    bool MaterialData_bSilhouetteReflectionsEnabled;   // 0x2f9
    bool MaterialData_bRefractionsEnabled;   // 0x2fa
    bool MaterialData_bDepthEnabled;   // 0x2fb
    bool MaterialData_bVertexUVEnabled;   // 0x2fc
    bool MaterialData_bVertexAlphaDepthEnabled;   // 0x2fd
    bool MaterialData_bFoggingEnabled;   // 0x2fe
    bool MaterialData_bFalloffEnabled;   // 0x2ff
    bool MaterialData_bRGBFalloffEnabled;   // 0x300
    char pad301[0x3];
    float MaterialData_FalloffData_r;   // 0x304
    float MaterialData_FalloffData_g;   // 0x308
    float MaterialData_FalloffData_b;   // 0x30c
    float MaterialData_FalloffData_a;   // 0x310
    bool MaterialData_bSoftEnabled;   // 0x314
    char pad315[0x3];
    float MaterialData_fSoftDepth;   // 0x318
    float MaterialData_UVoffset_x;   // 0x31c
    float MaterialData_UVoffset_y;   // 0x320
    float MaterialData_UVScale_x;   // 0x324
    float MaterialData_UVScale_y;   // 0x328
    bool MaterialData_bGrayscaleToPaletteColor;   // 0x32c
    bool MaterialData_bGrayscaleToPaletteAlpha;   // 0x32d
    char pad32e[0x2];
    float MaterialData_HairTintColor_r;   // 0x330
    float MaterialData_HairTintColor_g;   // 0x334
    float MaterialData_HairTintColor_b;   // 0x338
    char pad33c[0x4];
    void *MaterialData_spTextureSet_m_pObject;   // 0x340
    int MaterialData_eClampMode;   // 0x348
    char pad34c[0x4];
};
}
