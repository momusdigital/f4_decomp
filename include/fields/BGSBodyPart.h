#pragma once
// The members of BGSBodyPart by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSBodyPart
{
    void *NodeName_pData;   // 0x00
    void *TargetName_pData;   // 0x08
    void *HitReactionVariablePrefix_pData;   // 0x10
    void *RuntimeHitReactionData_ChainStart_pData;   // 0x18
    void *RuntimeHitReactionData_ChainEnd_pData;   // 0x20
    void *RuntimeHitReactionData_VariableX_pData;   // 0x28
    void *RuntimeHitReactionData_VariableY_pData;   // 0x30
    void *RuntimeHitReactionData_VariableZ_pData;   // 0x38
    void *PartName_StringData_pData;   // 0x40
    void *GoreObjectName_pData;   // 0x48
    char pad50[0x8];
    void *ExplosionSpecialDebris_cModel_pData;   // 0x58
    void *ExplosionSpecialDebris_pTexturesA;   // 0x60
    void *ExplosionSpecialDebris_pMaterialsA;   // 0x68
    void *ExplosionSpecialDebris_pAddonsA;   // 0x70
    unsigned char ExplosionSpecialDebris_uiNumTextures;   // 0x78
    unsigned char ExplosionSpecialDebris_uiNumTexturesSRGB;   // 0x79
    unsigned char ExplosionSpecialDebris_uiNumAddons;   // 0x7a
    unsigned char ExplosionSpecialDebris_NumMaterials;   // 0x7b
    unsigned char ExplosionSpecialDebris_cFlags;   // 0x7c
    char pad7d[0x3];
    float Data_fDamageMult;   // 0x80
    char pad84[0x4];
    void *Data_pExplosionGenericDebris;   // 0x88
    void *Data_pExplosion;   // 0x90
    float Data_fExplosionGenericDebrisScale;   // 0x98
    char pad9c[0x4];
    void *Data_pDismemberGenericDebris;   // 0xa0
    void *Data_pDismemberExplosion;   // 0xa8
    float Data_fDismemberGenericDebrisScale;   // 0xb0
    char padb4[0x4];
    void *Data_pOnCrippleGenericDebris;   // 0xb8
    void *Data_pOnCrippleExplosion;   // 0xc0
    float Data_fOnCrippleGenericDebrisScale;   // 0xc8
    float Data_kGoreTranslate_x;   // 0xcc
    float Data_kGoreTranslate_y;   // 0xd0
    float Data_kGoreTranslate_z;   // 0xd4
    float Data_kGoreRotate_x;   // 0xd8
    float Data_kGoreRotate_y;   // 0xdc
    float Data_kGoreRotate_z;   // 0xe0
    char pade4[0x4];
    void *Data_pDismemberImpactDataSet;   // 0xe8
    void *Data_pExplosionImpactDataSet;   // 0xf0
    void *Data_pOnCrippleImpactDataSet;   // 0xf8
    void *Data_pActorValue;   // 0x100
    void *Data_pArtObject;   // 0x108
    float Data_fExplosionSpecialDebrisScale;   // 0x110
    unsigned char Data_cFlags;   // 0x114
    unsigned char Data_cType;   // 0x115
    unsigned char Data_cHealthPercent;   // 0x116
    unsigned char Data_cToHitChance;   // 0x117
    unsigned char Data_cExplosionChance;   // 0x118
    unsigned char Data_ucNonLethalDismembermentChance;   // 0x119
    unsigned char Data_cDismemberGenericDebrisCount;   // 0x11a
    unsigned char Data_cOnCrippleGenericDebrisCount;   // 0x11b
    unsigned char Data_cExplosionGenericDebrisCount;   // 0x11c
    unsigned char Data_cDismemberDecalCount;   // 0x11d
    unsigned char Data_cOnCrippleDecalCount;   // 0x11e
    unsigned char Data_cExplosionDecalCount;   // 0x11f
    unsigned char Data_cGeometrySegmentIndex;   // 0x120
    char pad121[0x7];
    void *pDismemberBlood;   // 0x128
    void *pBloodImpactMaterial;   // 0x130
    void *pOnCrippleBloodImpactMaterial;   // 0x138
    void *pMeatCapTextureSet;   // 0x140
    void *pMeatCollarTextureSet;   // 0x148
};
}
