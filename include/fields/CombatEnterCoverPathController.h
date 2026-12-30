#pragma once
// The members of CombatEnterCoverPathController by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatEnterCoverPathController
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *spNextController_m_pObject;   // 0x10
    void *spCoverLocation_m_pObject;   // 0x18
    void *spDisableAimController_m_pObject;   // 0x20
    void *spTweener_m_pObject;   // 0x28
    float fEnterCoverDistance;   // 0x30
    float fEnterCoverTweenTime;   // 0x34
    float fCoverSprintDistanceMin;   // 0x38
    float fCoverSprintDistanceMax;   // 0x3c
};
}
