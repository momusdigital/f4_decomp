#pragma once
// The members of NiPSysAirFieldModifier by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiPSysAirFieldModifier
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
    float m_kLastFieldPosition_x;   // 0x50
    float m_kLastFieldPosition_y;   // 0x54
    float m_kLastFieldPosition_z;   // 0x58
    float m_fLastUpdateTime;   // 0x5c
    float m_kDirection_x;   // 0x60
    float m_kDirection_y;   // 0x64
    float m_kDirection_z;   // 0x68
    float m_kUnitDirection_x;   // 0x6c
    float m_kUnitDirection_y;   // 0x70
    float m_kUnitDirection_z;   // 0x74
    float m_fAirFriction;   // 0x78
    float m_fInheritVelocity;   // 0x7c
    bool m_bInheritRotation;   // 0x80
    bool m_bComponentOnly;   // 0x81
    bool m_bEnableSpread;   // 0x82
    char pad83[0x1];
    float m_fSpread;   // 0x84
};
}
