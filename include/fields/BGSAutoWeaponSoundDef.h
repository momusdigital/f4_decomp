#pragma once
// The members of BGSAutoWeaponSoundDef by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSAutoWeaponSoundDef
{
    char pad00[0x8];
    void *pCategory;   // 0x08
    unsigned int uiAlternateID;   // 0x10
    char pad14[0x4];
    void *pBaseDescriptor;   // 0x18
    void *RateDataA_pBuffer;   // 0x20
    unsigned int RateDataA_iAllocSize;   // 0x28
    char pad2c[0x4];
    unsigned int RateDataA_iSize;   // 0x30
    char pad34[0x4];
};
}
