#pragma once
// The members of ExtraCulledBone by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ExtraCulledBone
{
    char pad00[0x8];
    void *pNext;   // 0x08
    unsigned short usFlags;   // 0x10
    unsigned char cEtype;   // 0x12
    char pad13[0x5];
    void *CulledBoneA_pBuffer;   // 0x18
    unsigned int CulledBoneA_iAllocSize;   // 0x20
    char pad24[0x4];
    unsigned int CulledBoneA_iSize;   // 0x28
    char pad2c[0x4];
};
}
