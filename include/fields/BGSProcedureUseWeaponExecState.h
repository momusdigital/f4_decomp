#pragma once
// The members of BGSProcedureUseWeaponExecState by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSProcedureUseWeaponExecState
{
    char pad00[0x10];
    void *pLocation;   // 0x10
    void *pTargetLocation;   // 0x18
    void *pTravelExecState;   // 0x20
    void *pWeaponObject;   // 0x28
    unsigned int uiWeaponType;   // 0x30
    unsigned int hAttacker_iBits;   // 0x34
    unsigned int hAttackTarget_iBits;   // 0x38
    unsigned int eUseWeaponStatus;   // 0x3c
    float fUseItemTimer;   // 0x40
    short sShotsToFire;   // 0x44
    short sShotsFired;   // 0x46
    short sVolleysFired;   // 0x48
    unsigned char ucPowerAttacks;   // 0x4a
    unsigned char ucNormalAttacks;   // 0x4b
    char pad4c[0x4];
};
}
