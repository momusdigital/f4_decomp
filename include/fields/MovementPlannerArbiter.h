#pragma once
// The members of MovementPlannerArbiter by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct MovementPlannerArbiter
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0x4];
    void *pMovementState;   // 0x10
    char pad18[0x8];
    float State_fTimeSinceLastUnblockedTranslation;   // 0x20
    bool State_bArbitrateResults;   // 0x24
    char pad25[0x3];
    unsigned int MyID;   // 0x28
    char pad2c[0x4];
    void *pAgentsA_pBuffer;   // 0x30
    unsigned int pAgentsA_iAllocSize;   // 0x38
    char pad3c[0x4];
    unsigned int pAgentsA_iSize;   // 0x40
    char pad44[0x4];
    void *spTranslationArbitrationScheme_pPtr;   // 0x48
    void *spAngleArbitrationScheme_pPtr;   // 0x50
    void *spParametersArbitrationScheme_pPtr;   // 0x58
    void *pRegisterInterface;   // 0x60
    void *pDataTracker;   // 0x68
};
}
