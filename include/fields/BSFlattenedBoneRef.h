#pragma once
// The members of BSFlattenedBoneRef by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSFlattenedBoneRef
{
    void *spBaseObj_m_pObject;   // 0x00
    int iBone;   // 0x08
    char pad0c[0x4];
};
}
