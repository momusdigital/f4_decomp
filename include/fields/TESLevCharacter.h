#pragma once
// The members of TESLevCharacter by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESLevCharacter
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
    void *pChanceGlobal;   // 0x70
    void *pKeywordChanceA;   // 0x78
    void *pLeveledListA;   // 0x80
    void *pScriptAddedListA;   // 0x88
    unsigned char ucScriptListCount;   // 0x90
    unsigned char ucBaseListCount;   // 0x91
    unsigned char cChanceNone;   // 0x92
    unsigned char cLLFlags;   // 0x93
    unsigned char cMaxUseAllCount;   // 0x94
    char pad95[0xb];
    void *cModel_pData;   // 0xa0
    void *pTexturesA;   // 0xa8
    void *pMaterialsA;   // 0xb0
    void *pAddonsA;   // 0xb8
    unsigned char uiNumTextures;   // 0xc0
    unsigned char uiNumTexturesSRGB;   // 0xc1
    unsigned char uiNumAddons;   // 0xc2
    unsigned char NumMaterials;   // 0xc3
    unsigned char cFlags;   // 0xc4
    char padc5[0x3];
    void *pSwapForm;   // 0xc8
    float fColorRemappingIndex;   // 0xd0
    char padd4[0x4];
};
}
