#pragma once
// The members of NiPSysGravityModifier by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiPSysGravityModifier
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *m_kName_pData;   // 0x10
    unsigned int m_uiOrder;   // 0x18
    char pad1c[0x4];
    void *m_pkTarget;   // 0x20
    bool m_bActive;   // 0x28
    char pad29[0x7];
    void *m_pkGravityObj;   // 0x30
    float m_kGravityAxis_x;   // 0x38
    float m_kGravityAxis_y;   // 0x3c
    float m_kGravityAxis_z;   // 0x40
    float m_fDecay;   // 0x44
    float m_fStrength;   // 0x48
    int m_eType;   // 0x4c
    float m_fTurbulence;   // 0x50
    float m_fScale;   // 0x54
    bool m_bWorldAligned;   // 0x58
    char pad59[0x7];
};
}
