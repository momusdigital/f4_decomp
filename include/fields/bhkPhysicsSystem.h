#pragma once
// The members of bhkPhysicsSystem by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct bhkPhysicsSystem
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *spSystemData_m_pntr;   // 0x10
    void *spSystemInstance_m_pntr;   // 0x18
    bool ActivateOnAdd;   // 0x20
    char pad21[0x7];
};
}
