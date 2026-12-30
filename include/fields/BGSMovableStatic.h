#pragma once
// The members of BGSMovableStatic by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSMovableStatic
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
    void *pSwapForm;   // 0x98
    float fColorRemappingIndex;   // 0xa0
    char pada4[0xc];
    void *pProperties;   // 0xb0
    char padb8[0x8];
    void *pForcedType;   // 0xc0
    void *spEmbeddedNavmesh_pPtr;   // 0xc8
    void *data_pMaterialObj;   // 0xd0
    float data_fMaterialThresholdAngle;   // 0xd8
    float data_fLeafAmplitude;   // 0xdc
    float data_fLeafFrequency;   // 0xe0
    char pade4[0xc];
    void *pData;   // 0xf0
    char padf8[0x10];
    void *pKeywordsA;   // 0x108
    unsigned int uiNumKeywords;   // 0x110
    char pad114[0x4];
    void *pSoundLoop;   // 0x118
    unsigned char data_cFlags;   // 0x120
    char pad121[0x7];
};
}
