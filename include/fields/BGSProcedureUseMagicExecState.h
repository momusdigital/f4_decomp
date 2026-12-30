#pragma once
// The members of BGSProcedureUseMagicExecState by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSProcedureUseMagicExecState
{
    char pad00[0x10];
    int eMovementState;   // 0x10
    int eCastingState;   // 0x14
    int eCastFailureInfo;   // 0x18
    char pad1c[0x4];
    void *pLocation;   // 0x20
    void *pTargetLocation;   // 0x28
    void *pTravelExecState;   // 0x30
    void *pMagic;   // 0x38
    unsigned int uiSpellType;   // 0x40
    unsigned int hCaster_iBits;   // 0x44
    unsigned int hTarget_iBits;   // 0x48
    int eCastingSource;   // 0x4c
    short sSpellsToCast;   // 0x50
    char pad52[0x2];
    float fTimer;   // 0x54
    float fMaxRange;   // 0x58
    char pad5c[0x4];
};
}
