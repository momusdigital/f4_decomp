#pragma once
// The members of NiBSplineInterpolator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiBSplineInterpolator
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    float m_fLastTime;   // 0x10
    char pad14[0x4];
    float m_fStartTime;   // 0x18
    float m_fEndTime;   // 0x1c
    void *m_spData_m_pObject;   // 0x20
    void *m_spBasisData_m_pObject;   // 0x28
};
}
