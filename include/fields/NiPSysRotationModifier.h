#pragma once
// The members of NiPSysRotationModifier by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiPSysRotationModifier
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
    float m_fInitialRotSpeed;   // 0x30
    float m_fInitialRotSpeedVar;   // 0x34
    float m_fInitialRotAngle;   // 0x38
    float m_fInitialRotAngleVar;   // 0x3c
    float m_kInitialAxis_x;   // 0x40
    float m_kInitialAxis_y;   // 0x44
    float m_kInitialAxis_z;   // 0x48
    bool m_bRandomInitialAxis;   // 0x4c
    bool m_bRandomRotSpeedSign;   // 0x4d
    char pad4e[0x2];
};
}
