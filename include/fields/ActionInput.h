#pragma once
// The members of ActionInput by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ActionInput
{
    char pad00[0x8];
    void *spRef_m_pObject;   // 0x08
    void *spTargetRef_m_pObject;   // 0x10
    void *pAction;   // 0x18
    int ePriority;   // 0x20
    unsigned int ActionData_uiData;   // 0x24
};
}
