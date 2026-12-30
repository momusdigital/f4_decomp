#pragma once
// The members of NiColorInterpolator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiColorInterpolator
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    float m_fLastTime;   // 0x10
    char pad14[0x4];
    float m_kColorValue_r;   // 0x18
    float m_kColorValue_g;   // 0x1c
    float m_kColorValue_b;   // 0x20
    float m_kColorValue_a;   // 0x24
    void *m_spColorData_m_pObject;   // 0x28
    unsigned int m_uiLastIdx;   // 0x30
    char pad34[0x4];
};
}
