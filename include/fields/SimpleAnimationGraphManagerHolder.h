#pragma once
// The members of SimpleAnimationGraphManagerHolder by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct SimpleAnimationGraphManagerHolder
{
    char pad00[0x8];
    void *spAnimationGraphManager_pPtr;   // 0x08
    void *spLoadingTask_m_pObject;   // 0x10
};
}
