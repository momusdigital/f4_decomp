#pragma once
// The members of TESHitEvent by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESHitEvent
{
    float HitData_ImpactData_kLocation_x;   // 0x00
    float HitData_ImpactData_kLocation_y;   // 0x04
    float HitData_ImpactData_kLocation_z;   // 0x08
    char pad0c[0x4];
    float HitData_ImpactData_kNormal_x;   // 0x10
    float HitData_ImpactData_kNormal_y;   // 0x14
    float HitData_ImpactData_kNormal_z;   // 0x18
    char pad1c[0x4];
    float HitData_ImpactData_kVelocity_x;   // 0x20
    float HitData_ImpactData_kVelocity_y;   // 0x24
    float HitData_ImpactData_kVelocity_z;   // 0x28
    char pad2c[0x4];
    void *HitData_ImpactData_spColObj_m_pObject;   // 0x30
    char pad38[0x8];
    unsigned int HitData_hAggressor_iBits;   // 0x40
    unsigned int HitData_hTarget_iBits;   // 0x44
    unsigned int HitData_hSourceRef_iBits;   // 0x48
    char pad4c[0x4];
    void *HitData_spAttackData_m_pObject;   // 0x50
    void *HitData_Weapon_pObject;   // 0x58
    void *HitData_Weapon_spInstanceData_pPtr;   // 0x60
    void *HitData_pCriticalEffect;   // 0x68
    void *HitData_pHitEffect;   // 0x70
    void *HitData_spVATSCommand_pPtr;   // 0x78
    void *HitData_pAmmo;   // 0x80
    void *HitData_pDamageTypesA;   // 0x88
    float HitData_fHealthDamage;   // 0x90
    float HitData_fTotalDamage;   // 0x94
    float HitData_fPhysicalDamage;   // 0x98
    float HitData_fTargetedLimbDamage;   // 0x9c
    float HitData_fPercentBlocked;   // 0xa0
    float HitData_fResistedPhysicalDamage;   // 0xa4
    float HitData_fResistedTypedDamage;   // 0xa8
    int HitData_eStagger;   // 0xac
    float HitData_fSneakAttackBonus;   // 0xb0
    float HitData_fBonusHealthDamageMult;   // 0xb4
    float HitData_fPushBack;   // 0xb8
    float HitData_fReflectedDamage;   // 0xbc
    float HitData_fCriticalDamageMult;   // 0xc0
    unsigned int HitData_uiFlags;   // 0xc4
    unsigned int HitData_EquipIndex_uiIndex;   // 0xc8
    unsigned int HitData_uiMaterial;   // 0xcc
    int HitData_eDamageLimb;   // 0xd0
    char padd4[0xc];
    void *spTarget_m_pObject;   // 0xe0
    void *spCause_m_pObject;   // 0xe8
    void *Material_pData;   // 0xf0
    unsigned int uiSourceFormID;   // 0xf8
    unsigned int uiProjectileFormID;   // 0xfc
    bool bUsesHitData;   // 0x100
    char pad101[0xf];
};
}
