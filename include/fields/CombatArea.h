#pragma once
// The members of CombatArea by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatArea
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *pCombatController;   // 0x10
    void *pOwner;   // 0x18
    float UpdateTimer_fStartTime;   // 0x20
    float UpdateTimer_fTargetTime;   // 0x24
    int ePriority;   // 0x28
    bool bEnabled;   // 0x2c
    bool bActive;   // 0x2d
    char pad2e[0x2];
};
}
