#pragma once
// The members of CombatCoveredPath by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatCoveredPath
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    unsigned int hActor_iBits;   // 0x10
    int eState;   // 0x14
    int eLastState;   // 0x18
    int eSpeed;   // 0x1c
    float RetryTimer_fStartTime;   // 0x20
    float RetryTimer_fTargetTime;   // 0x24
    float WaitTimer_fStartTime;   // 0x28
    float WaitTimer_fTargetTime;   // 0x2c
    void *spPathController_m_pObject;   // 0x30
    int Flags_Flags;   // 0x38
    char pad3c[0x4];
    int eInternalState;   // 0x40
    char pad44[0x4];
    void *spCoveredPath_m_pObject;   // 0x48
    void *spCoverLocation_m_pObject;   // 0x50
    void *spCoverSearchResult_m_pObject;   // 0x58
    void *spAimController_m_pObject;   // 0x60
    void *spSuppressiveFireBehavior_m_pObject;   // 0x68
    float CoverTimer_fStartTime;   // 0x70
    float CoverTimer_fTargetTime;   // 0x74
};
}
