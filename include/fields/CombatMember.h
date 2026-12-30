#pragma once
// The members of CombatMember by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatMember
{
    unsigned int hActor_iBits;   // 0x00
    float fWeightedDPS;   // 0x04
    float fCombatStrength;   // 0x08
    int Flags_Flags;   // 0x0c
    void *spCluster_m_pObject;   // 0x10
};
}
