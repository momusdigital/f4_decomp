// MovementHandlerAgentPlayerControls: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "shared/IMovementTweenerAgent.h"
#include "types/IMovementQueryDesiredDeltas.h"
#include "types/IMovementSetPlayerControls.h"
#include "types/MovementHandlerAgent.h"

class BSFixedString;
class BSPathingStreamRead;
class IMovementControllerRegisterInterface;
struct MovementHandlerAgentUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerAgentOutputData;
struct PlayerControlsMovementData;

class MovementHandlerAgentPlayerControls : public MovementHandlerAgent, public IMovementSetPlayerControls, public IMovementQueryDesiredDeltas, public IMovementTweenerAgent
{
public:
    virtual ~MovementHandlerAgentPlayerControls();
    virtual void Init(BSPathingStreamRead &);
    static const BSFixedString &QClassAgentType();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);
    bool PlayLargeDelta(const bool, const PlayerControlsMovementData &, const PlayerControlsMovementData &, const float, const bool);
    bool CheckIdleState();
    virtual void Update(const MovementHandlerOutputDataSmallDelta &, MovementTweenerAgentOutputData &);

    __declspec(align(8)) uint8_t LastSelectedEnum[0x10];   // MovementLargeDelta::IdleSelectionData, 0x38
    float LastSelectedIdleToDirection;   // 0x48
    float CurrentFrameToDirection;   // 0x4c
    float NewIdleSelectionDelay;   // 0x50
    float DisableLargeDeltaTimer;   // 0x54
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x58
    BSReadWriteLock Lock;   // 0x60
    int eInputType;   // 0x68
    float DelayRunToWalkTime;   // 0x6c
    bool DampenOutput;   // 0x70
    float DampenAccelerationMultiplier;   // 0x74
    float StartMovementDelayTime;   // 0x78
    float DampenTimeReducedTime;   // 0x7c
    float LastFrozenTime;   // 0x80
    float TimeUntilRun;   // 0x84
    float TimeSinceRun;   // 0x88
    bool WaitingForAnimation;   // 0x8c
    bool LargeDeltaAnimFailed;   // 0x8d

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char QClassAgentSaveType();
    void SetInputType(int);
};   // 0x90
