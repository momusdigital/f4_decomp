#pragma once
// The members of CombatBehaviorTreeNode by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatBehaviorTreeNode
{
    char pad00[0x8];
    void *Name_pData;   // 0x08
    void *pParent;   // 0x10
    void *pChildArray;   // 0x18
    unsigned int uiChildCount;   // 0x20
    char pad24[0x4];
};
}
