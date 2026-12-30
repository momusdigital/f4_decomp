#pragma once
// The members of NiPSysEmitter by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiPSysEmitter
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
    float fEmissionRemainder;   // 0x30
    float m_fSpeed;   // 0x34
    float m_fSpeedVar;   // 0x38
    float m_fDeclination;   // 0x3c
    float m_fDeclinationVar;   // 0x40
    float m_fPlanarAngle;   // 0x44
    float m_fPlanarAngleVar;   // 0x48
    float m_kInitialColor_r;   // 0x4c
    float m_kInitialColor_g;   // 0x50
    float m_kInitialColor_b;   // 0x54
    float m_kInitialColor_a;   // 0x58
    float m_fInitialRadius;   // 0x5c
    float m_fRadiusVar;   // 0x60
    float m_fLifeSpan;   // 0x64
    float m_fLifeSpanVar;   // 0x68
    float m_fScale;   // 0x6c
};
}
