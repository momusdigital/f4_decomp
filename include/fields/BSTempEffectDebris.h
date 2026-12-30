#pragma once
// The members of BSTempEffectDebris by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSTempEffectDebris
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    float fLifetime;   // 0x10
    char pad14[0x4];
    void *pCell;   // 0x18
    float fAge;   // 0x20
    bool bInitialized;   // 0x24
    char pad25[0x3];
    unsigned int uiEffectID;   // 0x28
    char pad2c[0x4];
    void *sp3D_m_pObject;   // 0x30
    void *pFilename;   // 0x38
    bool bUseDebrisCounter;   // 0x40
    bool bForceDelete;   // 0x41
    bool b1stPerson;   // 0x42
    char pad43[0x5];
};
}
