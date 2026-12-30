#pragma once
// The members of IngredientItem by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct IngredientItem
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
    char pad78[0x10];
    void *pKeywordsA;   // 0x88
    unsigned int uiNumKeywords;   // 0x90
    char pad94[0x4];
    void *listOfEffects_pBuffer;   // 0x98
    unsigned int listOfEffects_iAllocSize;   // 0xa0
    char pada4[0x4];
    unsigned int listOfEffects_iSize;   // 0xa8
    char padac[0x4];
    int iHostileCount;   // 0xb0
    char padb4[0x4];
    void *pAVEffectSetting;   // 0xb8
    unsigned int uiPreloadCount;   // 0xc0
    char padc4[0x4];
    void *spPreloadedItem_pPtr;   // 0xc8
    char padd0[0x8];
    void *cModel_pData;   // 0xd8
    void *pTexturesA;   // 0xe0
    void *pMaterialsA;   // 0xe8
    void *pAddonsA;   // 0xf0
    unsigned char uiNumTextures;   // 0xf8
    unsigned char uiNumTexturesSRGB;   // 0xf9
    unsigned char uiNumAddons;   // 0xfa
    unsigned char NumMaterials;   // 0xfb
    unsigned char cFlags;   // 0xfc
    char padfd[0x3];
    void *pSwapForm;   // 0x100
    float fColorRemappingIndex;   // 0x108
    char pad10c[0xc];
    void *TextureName_pData;   // 0x118
    char pad120[0x8];
    float fWeight;   // 0x128
    char pad12c[0xc];
    void *pEquipSlot;   // 0x138
    char pad140[0x8];
    void *pData;   // 0x148
    char pad150[0x8];
    void *pPickupSound;   // 0x158
    void *pPutdownSound;   // 0x160
    char pad168[0x8];
    int iValue;   // 0x170
    char pad174[0x4];
    int data_iCostOverride;   // 0x178
    unsigned int data_iFlags;   // 0x17c
    unsigned short gamedata_usKnownEffectFlags;   // 0x180
    unsigned short gamedata_usPlayerUses;   // 0x182
    char pad184[0x4];
};
}
