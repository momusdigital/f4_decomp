#pragma once
// The members of CombatAcquireObject by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatAcquireObject
{
    unsigned int hRef_iBits;   // 0x00
    char pad04[0x4];
    void *Object_pObject;   // 0x08
    void *Object_spInstanceData_pPtr;   // 0x10
    float fRadius;   // 0x18
    float Location_x;   // 0x1c
    float Location_y;   // 0x20
    float Location_z;   // 0x24
    float fAngle;   // 0x28
    char pad2c[0x4];
};
}
