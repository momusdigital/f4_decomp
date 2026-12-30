#pragma once
// The members of CombatBehaviorFindCover by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatBehaviorFindCover
{
    void *spPath_m_pObject;   // 0x00
    void *spCoverSearch_m_pObject;   // 0x08
    void *spCoverSearchResult_m_pObject;   // 0x10
    void *spCoverLocation_m_pObject;   // 0x18
    void *spSuppressiveFireBehavior_m_pObject;   // 0x20
    float CheckCoverLocationTimer_fStartTime;   // 0x28
    float CheckCoverLocationTimer_fTargetTime;   // 0x2c
    float fSearchRadius;   // 0x30
    char pad34[0x4];
};
}
