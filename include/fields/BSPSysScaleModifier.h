#pragma once
// The members of BSPSysScaleModifier by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSPSysScaleModifier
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
    void *spTableCurve_m_pObject;   // 0x30
};
}
