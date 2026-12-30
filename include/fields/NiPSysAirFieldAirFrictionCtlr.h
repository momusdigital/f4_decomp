#pragma once
// The members of NiPSysAirFieldAirFrictionCtlr by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiPSysAirFieldAirFrictionCtlr
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    unsigned short m_uFlags_Flags;   // 0x10
    char pad12[0x2];
    float m_fFrequency;   // 0x14
    float m_fPhase;   // 0x18
    float m_fLoKeyTime;   // 0x1c
    float m_fHiKeyTime;   // 0x20
    float m_fStartTime;   // 0x24
    float m_fLastTime;   // 0x28
    float m_fWeightedLastTime;   // 0x2c
    float m_fScaledTime;   // 0x30
    char pad34[0x4];
    void *m_pkTarget;   // 0x38
    void *m_spNext_m_pObject;   // 0x40
    void *m_spInterpolator_m_pObject;   // 0x48
    void *m_kModifierName_pData;   // 0x50
    void *m_pkModifier;   // 0x58
};
}
