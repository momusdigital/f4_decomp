#pragma once
// The members of TESObjectMISC by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESObjectMISC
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
    void *strFullName_StringData_pData;   // 0x70
    char pad78[0x8];
    void *cModel_pData;   // 0x80
    void *pTexturesA;   // 0x88
    void *pMaterialsA;   // 0x90
    void *pAddonsA;   // 0x98
    unsigned char uiNumTextures;   // 0xa0
    unsigned char uiNumTexturesSRGB;   // 0xa1
    unsigned char uiNumAddons;   // 0xa2
    unsigned char NumMaterials;   // 0xa3
    unsigned char cFlags;   // 0xa4
    char pada5[0x3];
    void *pSwapForm;   // 0xa8
    float fColorRemappingIndex;   // 0xb0
    char padb4[0xc];
    void *TextureName_pData;   // 0xc0
    char padc8[0x8];
    int iValue;   // 0xd0
    char padd4[0xc];
    float fWeight;   // 0xe0
    char pade4[0xc];
    void *pData;   // 0xf0
    char padf8[0x10];
    void *Icon_TextureName_pData;   // 0x108
    char pad110[0x8];
    void *pPickupSound;   // 0x118
    void *pPutdownSound;   // 0x120
    char pad128[0x10];
    void *pKeywordsA;   // 0x138
    unsigned int uiNumKeywords;   // 0x140
    char pad144[0xc];
    void *pFeaturedItemMessage;   // 0x150
    void *pComponentDataA;   // 0x158
    void *pDisplayIndexA;   // 0x160
};
}
