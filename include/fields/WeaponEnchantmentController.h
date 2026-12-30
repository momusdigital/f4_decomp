#pragma once
// The members of WeaponEnchantmentController by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct WeaponEnchantmentController
{
    char pad00[0x8];
    void *pCaster;   // 0x08
    void *pTarget;   // 0x10
    void *pShader;   // 0x18
    void *pArt;   // 0x20
    void *pAttachRoot;   // 0x28
    void *pLastWeapon;   // 0x30
    bool bFirstPerson;   // 0x38
    char pad39[0x7];
};
}
