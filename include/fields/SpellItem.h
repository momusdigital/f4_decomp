#pragma once
// The members of SpellItem by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct SpellItem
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
    void *pEquipSlot;   // 0xd8
    char pade0[0x8];
    void *pMenuDispObject;   // 0xe8
    char padf0[0x8];
    unsigned int uiFileOffset;   // 0xf8
    unsigned int uiChunkOffset;   // 0xfc
    unsigned int DescriptionText_uiID;   // 0x100
    char pad104[0x4];
    int data_iCostOverride;   // 0x108
    unsigned int data_iFlags;   // 0x10c
    int data_eSpellType;   // 0x110
    float data_fChargeTime;   // 0x114
    int data_eCastingType;   // 0x118
    int data_eDelivery;   // 0x11c
    float data_fCastDuration;   // 0x120
    float data_fRange;   // 0x124
    void *data_pCastingPerk;   // 0x128
};
}
