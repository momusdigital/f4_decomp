#pragma once
// The members of BGSProcedureTreeBranch by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSProcedureTreeBranch
{
    char pad00[0x8];
    void *Condition_pHead;   // 0x08
    void *ChildrenA_pBuffer;   // 0x10
    unsigned int ChildrenA_iAllocSize;   // 0x18
    char pad1c[0x4];
    unsigned int ChildrenA_iSize;   // 0x20
    char pad24[0x4];
    unsigned int uiFlags;   // 0x28
    char pad2c[0x4];
};
}
