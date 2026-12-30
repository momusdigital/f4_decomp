#pragma once
// The members of MovementTweenerAgentFixedDelta by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct MovementTweenerAgentFixedDelta
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0x4];
    void *pMovementState;   // 0x10
    char pad18[0x18];
    float State_fCurrentTime;   // 0x30
    unsigned int MyID;   // 0x34
    float NormalizedTranslation_x;   // 0x38
    float NormalizedTranslation_y;   // 0x3c
    float NormalizedTranslation_z;   // 0x40
    float StartVelocity_x;   // 0x44
    float StartVelocity_y;   // 0x48
    float StartVelocity_z;   // 0x4c
    float EndVelocity_x;   // 0x50
    float EndVelocity_y;   // 0x54
    float EndVelocity_z;   // 0x58
    float NormalizedRotation_x;   // 0x5c
    float NormalizedRotation_y;   // 0x60
    float NormalizedRotation_z;   // 0x64
    float StartRotSpeed_x;   // 0x68
    float StartRotSpeed_y;   // 0x6c
    float StartRotSpeed_z;   // 0x70
    float EndRotSpeed_x;   // 0x74
    float EndRotSpeed_y;   // 0x78
    float EndRotSpeed_z;   // 0x7c
    float fStartTime;   // 0x80
    float fEndTime;   // 0x84
    float fStartRotateTime;   // 0x88
    float fEndRotateTime;   // 0x8c
    float fClipTime;   // 0x90
    char pad94[0x4];
    void *pRegisterInterface;   // 0x98
};
}
