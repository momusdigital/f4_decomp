#pragma once
// The members of BSTreadTransfInterpolator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSTreadTransfInterpolator
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    float m_fLastTime;   // 0x10
    char pad14[0x4];
    void *Links;   // 0x18
    unsigned int uiNumLinks;   // 0x20
    float fCurrLerp;   // 0x24
    float fDiffLerp;   // 0x28
    unsigned int uiLastLerpIdx;   // 0x2c
    void *spLerpData_m_pObject;   // 0x30
};
}
