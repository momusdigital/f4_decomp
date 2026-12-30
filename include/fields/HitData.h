#pragma once
// The members of HitData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct HitData
{
    float ImpactData_kLocation_x;   // 0x00
    float ImpactData_kLocation_y;   // 0x04
    float ImpactData_kLocation_z;   // 0x08
    char pad0c[0x4];
    float ImpactData_kNormal_x;   // 0x10
    float ImpactData_kNormal_y;   // 0x14
    float ImpactData_kNormal_z;   // 0x18
    char pad1c[0x4];
    float ImpactData_kVelocity_x;   // 0x20
    float ImpactData_kVelocity_y;   // 0x24
    float ImpactData_kVelocity_z;   // 0x28
    char pad2c[0x4];
    void *ImpactData_spColObj_m_pObject;   // 0x30
    char pad38[0x8];
    unsigned int hAggressor_iBits;   // 0x40
    unsigned int hTarget_iBits;   // 0x44
    unsigned int hSourceRef_iBits;   // 0x48
    char pad4c[0x4];
    void *spAttackData_m_pObject;   // 0x50
    void *Weapon_pObject;   // 0x58
    void *Weapon_spInstanceData_pPtr;   // 0x60
    void *pCriticalEffect;   // 0x68
    void *pHitEffect;   // 0x70
    void *spVATSCommand_pPtr;   // 0x78
    void *pAmmo;   // 0x80
    void *pDamageTypesA;   // 0x88
    float fHealthDamage;   // 0x90
    float fTotalDamage;   // 0x94
    float fPhysicalDamage;   // 0x98
    float fTargetedLimbDamage;   // 0x9c
    float fPercentBlocked;   // 0xa0
    float fResistedPhysicalDamage;   // 0xa4
    float fResistedTypedDamage;   // 0xa8
    int eStagger;   // 0xac
    float fSneakAttackBonus;   // 0xb0
    float fBonusHealthDamageMult;   // 0xb4
    float fPushBack;   // 0xb8
    float fReflectedDamage;   // 0xbc
    float fCriticalDamageMult;   // 0xc0
    unsigned int uiFlags;   // 0xc4
    unsigned int EquipIndex_uiIndex;   // 0xc8
    unsigned int uiMaterial;   // 0xcc
    int eDamageLimb;   // 0xd0
    char padd4[0xc];
};
}
