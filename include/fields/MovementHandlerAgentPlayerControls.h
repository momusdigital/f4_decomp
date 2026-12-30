#pragma once
// The members of MovementHandlerAgentPlayerControls by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct MovementHandlerAgentPlayerControls
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0x4];
    void *pMovementState;   // 0x10
    char pad18[0x20];
    int LastSelectedEnum_FromState_eFromSpeed;   // 0x38
    int LastSelectedEnum_FromState_eFromDirection;   // 0x3c
    int LastSelectedEnum_ToState_eToSpeed;   // 0x40
    int LastSelectedEnum_ToState_eToDirection;   // 0x44
    float LastSelectedIdleToDirection;   // 0x48
    float CurrentFrameToDirection;   // 0x4c
    float NewIdleSelectionDelay;   // 0x50
    float DisableLargeDeltaTimer;   // 0x54
    void *pRegisterInterface;   // 0x58
    unsigned int Lock_uiWriterThread;   // 0x60
    unsigned int Lock_uiLock;   // 0x64
    int eInputType;   // 0x68
    float DelayRunToWalkTime;   // 0x6c
    bool DampenOutput;   // 0x70
    char pad71[0x3];
    float DampenAccelerationMultiplier;   // 0x74
    float StartMovementDelayTime;   // 0x78
    float DampenTimeReducedTime;   // 0x7c
    float LastFrozenTime;   // 0x80
    float TimeUntilRun;   // 0x84
    float TimeSinceRun;   // 0x88
    bool WaitingForAnimation;   // 0x8c
    bool LargeDeltaAnimFailed;   // 0x8d
    char pad8e[0x2];
};
}
