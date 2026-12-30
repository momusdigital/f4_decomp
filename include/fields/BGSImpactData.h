#pragma once
// The members of BGSImpactData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSImpactData
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0xd];
    void *cModel_pData;   // 0x28
    void *pTexturesA;   // 0x30
    void *pMaterialsA;   // 0x38
    void *pAddonsA;   // 0x40
    unsigned char uiNumTextures;   // 0x48
    unsigned char uiNumTexturesSRGB;   // 0x49
    unsigned char uiNumAddons;   // 0x4a
    unsigned char NumMaterials;   // 0x4b
    unsigned char cFlags;   // 0x4c
    char pad4d[0x3];
    float Data_fEffectDuration;   // 0x50
    int Data_eOrient;   // 0x54
    float Data_fAngleThreshold;   // 0x58
    float Data_fPlacementRadius;   // 0x5c
    int Data_eSoundLevel;   // 0x60
    unsigned char Data_cFlags;   // 0x64
    unsigned char Data_cResultOverride;   // 0x65
    char pad66[0x2];
    void *pDecalTextureSet;   // 0x68
    void *pDecalTextureSet2;   // 0x70
    void *pSound1;   // 0x78
    void *pSound2;   // 0x80
    void *pExplosion;   // 0x88
    void *pHazard;   // 0x90
    float DData_Data_fDecalMinWidth;   // 0x98
    float DData_Data_fDecalMaxWidth;   // 0x9c
    float DData_Data_fDecalMinHeight;   // 0xa0
    float DData_Data_fDecalMaxHeight;   // 0xa4
    float DData_Data_fDepth;   // 0xa8
    float DData_Data_fShininess;   // 0xac
    float DData_Data_fParallaxScale;   // 0xb0
    unsigned char DData_Data_cParallaxPasses;   // 0xb4
    unsigned char DData_Data_cFlags;   // 0xb5
    char padb6[0x2];
    unsigned int DData_Data_iColor;   // 0xb8
    float MaxFootstepParticleDist;   // 0xbc
};
}
