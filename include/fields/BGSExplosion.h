#pragma once
// The members of BGSExplosion by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSExplosion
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
    char pada5[0xb];
    void *pFormEnchanting;   // 0xb0
    unsigned short eCastingType;   // 0xb8
    unsigned short iAmountofEnchantment;   // 0xba
    char padbc[0x14];
    void *pFormImageSpaceModifying;   // 0xd0
    void *Data_pLight;   // 0xd8
    void *Data_pSound1;   // 0xe0
    void *Data_pSound2;   // 0xe8
    void *Data_pImpactDataSet;   // 0xf0
    void *Data_pImpactPlacedObject;   // 0xf8
    void *Data_pSpawnProjectile;   // 0x100
    float Data_ProjectileVector_x;   // 0x108
    float Data_ProjectileVector_y;   // 0x10c
    float Data_ProjectileVector_z;   // 0x110
    float Data_fProjectileSpread;   // 0x114
    unsigned int Data_uiProjectileCount;   // 0x118
    float Data_fForce;   // 0x11c
    float Data_fDamage;   // 0x120
    float Data_fInnerRadius;   // 0x124
    float Data_fOuterRadius;   // 0x128
    float Data_fImageSpaceRadius;   // 0x12c
    float Data_fVerticalOffsetMult;   // 0x130
    unsigned int Data_uiFlags;   // 0x134
    int Data_eSoundLevel;   // 0x138
    float Data_fPlacedObjectFadeDelay;   // 0x13c
    int Data_eStaggerMagnitude;   // 0x140
    char pad144[0x4];
};
}
