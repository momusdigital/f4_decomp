#pragma once
// The members of BSPistonController by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSPistonController
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *m_pkSceneObject;   // 0x10
    void *pUpperMountTarget;   // 0x18
    void *pUpperMountPoint;   // 0x20
    float fShaftLength;   // 0x28
    float fPistonLength;   // 0x2c
    bool bEnabled;   // 0x30
    char pad31[0x7];
};
}
