#pragma once
// The members of BSMagicShaderParticles by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSMagicShaderParticles
{
    void *spProtoSystem_pEntry;   // 0x00
    void *spParticlesRoot_m_pObject;   // 0x08
    bool bHasData;   // 0x10
    bool bAttached;   // 0x11
    bool bStopped;   // 0x12
    bool bUseSizeAdjustments;   // 0x13
    char pad14[0x4];
    void *pFilter;   // 0x18
};
}
