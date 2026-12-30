#pragma once
// The members of BSParentVelocityModifier by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSParentVelocityModifier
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
    float fLastTimeDelta;   // 0x30
    float fTimeLast;   // 0x34
    float fDamping;   // 0x38
    float pntLast_x;   // 0x3c
    float pntLast_y;   // 0x40
    float pntLast_z;   // 0x44
    float velLast_x;   // 0x48
    float velLast_y;   // 0x4c
    float velLast_z;   // 0x50
    char pad54[0x4];
};
}
