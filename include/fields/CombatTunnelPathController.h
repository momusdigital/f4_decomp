#pragma once
// The members of CombatTunnelPathController by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatTunnelPathController
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *spNextController_m_pObject;   // 0x10
    unsigned int hActor_iBits;   // 0x18
    char pad1c[0x4];
    void *spPath_pPtr;   // 0x20
    void *spTargetSelector_m_pObject;   // 0x28
    float TunnelTimer_fStartTime;   // 0x30
    float TunnelTimer_fTargetTime;   // 0x34
    float UpdateTimer_fStartTime;   // 0x38
    float UpdateTimer_fTargetTime;   // 0x3c
    int Flags_Flags;   // 0x40
    char pad44[0x4];
};
}
