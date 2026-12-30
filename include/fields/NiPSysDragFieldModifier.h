#pragma once
// The members of NiPSysDragFieldModifier by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiPSysDragFieldModifier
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
    void *m_pkFieldObj;   // 0x30
    float m_fMagnitude;   // 0x38
    float m_fAttenuation;   // 0x3c
    bool m_bUseMaxDistance;   // 0x40
    char pad41[0x3];
    float m_fMaxDistance;   // 0x44
    float m_fMaxDistanceSqr;   // 0x48
    char pad4c[0x4];
    bool m_bUseDirection;   // 0x50
    char pad51[0x3];
    float m_kDirection_x;   // 0x54
    float m_kDirection_y;   // 0x58
    float m_kDirection_z;   // 0x5c
};
}
