#pragma once
// The members of hknpModifierManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpModifierManager
{
    char pad00[0x550];
    void *m_neighborWeldingModifier;   // 0x550
    void *m_motionWeldingModifier;   // 0x558
    void *m_triangleWeldingModifier;   // 0x560
    char pad568[0x80];
    void *m_collisionFilter_m_pntr;   // 0x5e8
    int m_globalBodyFlags_m_storage;   // 0x5f0
    char pad5f4[0x24];
};
}
