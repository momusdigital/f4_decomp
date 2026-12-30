#pragma once
// The members of VATS by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct VATS
{
    char pad00[0x28];
    void *CommandsA_pBuffer;   // 0x28
    unsigned int CommandsA_iAllocSize;   // 0x30
    char pad34[0x4];
    unsigned int CommandsA_iSize;   // 0x38
    char pad3c[0x4];
    int eMode;   // 0x40
    char pad44[0x4];
    void *rCameraContext;   // 0x48
    float fCastingAfterKillDelay;   // 0x50
    char pad54[0x4];
    void *spFirstProjectile_m_pObject;   // 0x58
    void *spLastProjectile_m_pObject;   // 0x60
    float fFakeShotCounter;   // 0x68
    char pad6c[0x4];
    void *pMeleeAttack;   // 0x70
    void *spVATSLight_m_pObject;   // 0x78
    int iKillCount;   // 0x80
    float fMagicTimeSlowdown;   // 0x84
    float fPlayerMagicTimeSlowdown;   // 0x88
    char pad8c[0x4];
    void *spVATSTarget_m_pObject;   // 0x90
    void *spVATSAttacker_m_pObject;   // 0x98
    void *spStranger_m_pObject;   // 0xa0
    void *spPredictionProjectile_m_pObject;   // 0xa8
    void *spReloadCommand_pPtr;   // 0xb0
    void *spSightedCommand_pPtr;   // 0xb8
    float fVATSPlaybackTimer;   // 0xc0
    float fVATSCommandTimer;   // 0xc4
    bool bProjectileNearTarget;   // 0xc8
    bool bApplyCritical;   // 0xc9
    bool bFirstAttackExecuted;   // 0xca
    bool bFirstAttackFired;   // 0xcb
    bool bReadyForShutdown;   // 0xcc
    bool bWantsStranger;   // 0xcd
    char padce[0x2];
    unsigned int kSpinLock_OwningThread;   // 0xd0
    unsigned int kSpinLock_uiLockCount;   // 0xd4
};
}
