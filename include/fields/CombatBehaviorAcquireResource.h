#pragma once
// The members of CombatBehaviorAcquireResource by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatBehaviorAcquireResource
{
    void *spResource_m_pObject;   // 0x00
    unsigned int uiPriority;   // 0x08
    int Flags_Flags;   // 0x0c
    void *pChildThread;   // 0x10
};
}
