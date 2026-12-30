#pragma once
// The members of CombatProjectileAimController by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatProjectileAimController
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *pCombatController;   // 0x10
    float AimLocation_x;   // 0x18
    float AimLocation_y;   // 0x1c
    float AimLocation_z;   // 0x20
    unsigned int hTarget_iBits;   // 0x24
    int ePriority;   // 0x28
    int eCurrentPriority;   // 0x2c
    unsigned int uiOwnerID;   // 0x30
    int Flags_Flags;   // 0x34
    float UpdateTimer_fStartTime;   // 0x38
    float UpdateTimer_fTargetTime;   // 0x3c
    void *pProjectile;   // 0x40
    float fProjectileSpeed;   // 0x48
    float fProjectileRadius;   // 0x4c
    float fProjectileDelay;   // 0x50
    float AnticipatedLocation_x;   // 0x54
    float AnticipatedLocation_y;   // 0x58
    float AnticipatedLocation_z;   // 0x5c
    float AnticipatedRotation_x;   // 0x60
    float AnticipatedRotation_y;   // 0x64
    float AnticipatedRotation_z;   // 0x68
    float AnticipatedAimAngles_x;   // 0x6c
    float AnticipatedAimAngles_y;   // 0x70
    float AnticipatedFireLocation_x;   // 0x74
    float AnticipatedFireLocation_y;   // 0x78
    float AnticipatedFireLocation_z;   // 0x7c
    float TargetLocation_x;   // 0x80
    float TargetLocation_y;   // 0x84
    float TargetLocation_z;   // 0x88
    float TargetLocationOffset_x;   // 0x8c
    float TargetLocationOffset_y;   // 0x90
    float TargetLocationOffset_z;   // 0x94
    float AimOffset_x;   // 0x98
    float AimOffset_y;   // 0x9c
    float AimOffset_z;   // 0xa0
    float fImpactTime;   // 0xa4
    float fFireTime;   // 0xa8
    float Range_fMinRange;   // 0xac
    float Range_fMaxRange;   // 0xb0
    float fAimVariance;   // 0xb4
    void *spFireNode_m_pObject;   // 0xb8
    float fBlockedTimeStamp_fTimeStamp;   // 0xc0
    char padc4[0x4];
    void *FireNodeName_pData;   // 0xc8
};
}
