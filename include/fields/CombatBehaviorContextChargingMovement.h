#pragma once
// The members of CombatBehaviorContextChargingMovement by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatBehaviorContextChargingMovement
{
    void *spAimController_m_pObject;   // 0x00
    void *spTargetLocation_m_pObject;   // 0x08
    char pad10[0x8];
    void *spChargeTargetLocation_m_pObject;   // 0x18
    unsigned int hMoveTarget_iBits;   // 0x20
    char pad24[0x4];
    void *spPriorityTarget_m_pObject;   // 0x28
    float AllowFlipDynamicObject_fTimeStamp;   // 0x30
    float AllowRecheckNearDynamicObject_fTimeStamp;   // 0x34
    float AllowAOEAttack_fTimeStamp;   // 0x38
    float AllowSideswipe_fTimeStamp;   // 0x3c
    float AllowChargeRoar_fTimeStamp;   // 0x40
    float AllowDisengage_fTimeStamp;   // 0x44
    unsigned int hDynamicObjectThatTargetIsNear_iBits;   // 0x48
    float fTimeInCloseProximityToTarget;   // 0x4c
    float fTimeNearTargetWithoutHitting;   // 0x50
    bool bKeepTryingToFlipThrow;   // 0x54
    char pad55[0x3];
    void *ProblematicFlipThrowTargets_Targets_pBuffer;   // 0x58
    unsigned int ProblematicFlipThrowTargets_Targets_iAllocSize;   // 0x60
    char pad64[0x4];
    unsigned int ProblematicFlipThrowTargets_Targets_iSize;   // 0x68
    char pad6c[0x4];
};
}
