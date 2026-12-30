#pragma once
// The members of CombatMovementRequestFollowActor by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatMovementRequestFollowActor
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    int Flags_Flags;   // 0x10
    char pad14[0x4];
    void *spPath_m_pObject;   // 0x18
    unsigned int hActor_iBits;   // 0x20
    unsigned int hTarget_iBits;   // 0x24
    float fDistance;   // 0x28
    char pad2c[0x4];
};
}
