#pragma once
// The members of bhkNPCollisionObject by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct bhkNPCollisionObject
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *m_pkSceneObject;   // 0x10
    unsigned short m_uFlags_Flags;   // 0x18
    char pad1a[0x6];
    void *spSystem_m_pObject;   // 0x20
    unsigned int uiSystemBodyIdx;   // 0x28
    char pad2c[0x4];
};
}
