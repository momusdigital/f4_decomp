#pragma once
// The members of TESGrass by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESGrass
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
    void *cModel_pData;   // 0x70
    void *pTexturesA;   // 0x78
    void *pMaterialsA;   // 0x80
    void *pAddonsA;   // 0x88
    unsigned char uiNumTextures;   // 0x90
    unsigned char uiNumTexturesSRGB;   // 0x91
    unsigned char uiNumAddons;   // 0x92
    unsigned char NumMaterials;   // 0x93
    unsigned char cFlags;   // 0x94
    char pad95[0x3];
    unsigned char Data_cDensity;   // 0x98
    unsigned char Data_cMinSlopeDegrees;   // 0x99
    unsigned char Data_cMaxSlopeDegrees;   // 0x9a
    char pad9b[0x1];
    unsigned short Data_sDistanceFromWaterLevel;   // 0x9c
    char pad9e[0x2];
    int Data_eUnderwater;   // 0xa0
    float Data_fPositionRange;   // 0xa4
    float Data_fHeightRange;   // 0xa8
    float Data_fColorRange;   // 0xac
    float Data_fWavePeriod;   // 0xb0
    char Data_cFlags;   // 0xb4
    char padb5[0x3];
};
}
