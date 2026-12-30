#pragma once
// The members of CombatBehaviorParallel by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatBehaviorParallel
{
    void *ChildThreadArray_pBuffer;   // 0x00
    unsigned int ChildThreadArray_iAllocSize;   // 0x08
    char pad0c[0x4];
    unsigned int ChildThreadArray_iSize;   // 0x10
    char pad14[0x4];
    int Flags_Flags;   // 0x18
    char pad1c[0x4];
};
}
