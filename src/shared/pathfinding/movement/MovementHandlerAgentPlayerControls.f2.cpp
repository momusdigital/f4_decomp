// Functions of shared/pathfinding/movement/MovementHandlerAgentPlayerControls in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "IMovementState.h"
#include "BSReadWriteLock.h"
#include <math.h>
#include "types/PathingRequestFlyOrbit.h"

// @f4 0x140284790  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:495
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct __declspec(align(16)) MovementData
{
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
};

struct PlayerControlsMovementData : public MovementData
{
    __declspec(align(16)) NiPoint3A TargetAngle_WS;
};

struct MovementSpeedData
{
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float fWalk;
    float fRun;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    float unk60;
    float unk64;
    float unk68;
    float unk6C;
    float unk70;
    float unk74;
    float unk78;
    float unk7C;
};

struct IdleSelectionMovementData
{
    IdleSelectionMovementData();

    int eType;
    __declspec(align(16)) NiPoint3 MovementVector;
    __declspec(align(16)) NiPoint3A Rotation;
    __declspec(align(16)) NiPoint3A unk30;
    __declspec(align(16)) NiPoint3A TargetAngle;
    __declspec(align(16)) NiPoint3 LastFrameMovementVector;
    float unk5C;
    float DesiredMovement_RotationSpeed_x;
    float DesiredMovement_RotationSpeed_y;
    float DesiredMovement_RotationSpeed_z;
    float unk6C;
    MovementSpeedData Speeds;
};

namespace MovementLargeDelta
{
    struct IdleState
    {
        IdleState() : eState(0), eDirection(0) {}
        // Q14: member-wise copy, direction first, keeps the stores of the selected enums in the original order
        IdleState& operator=(const IdleState& arOther) { eDirection = arOther.eDirection; eState = arOther.eState; return *this; }
        bool operator!=(const IdleState& arOther) const { return eState != arOther.eState || eDirection != arOther.eDirection; }

        int eState;
        int eDirection;
    };

    struct IdleSelectionData
    {
        bool QHasChange() const { return From != To; }

        IdleState From;
        IdleState To;
    };

    void GenerateIdleSelectionEnums(const IdleSelectionMovementData& arData, IdleSelectionData& arEnums);
}

class IMovementSelectIdle
{
public:
    virtual void Slot0();
    virtual void SelectIdle();
    virtual void RetrieveIdleData();
    virtual void PlayIdle();
    virtual void StopIdle(float afBlendTime);
    virtual void FlushIdle();
    virtual bool QIdleBlocked();
};

struct MovementStateSpeeds
{
    virtual void Slot0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void GetSpeeds(MovementSpeedData& arSpeeds);
};

struct IMovementControllerRegisterInterface
{
    virtual void Slot0();
    virtual void RegisterInterface();
    virtual void Slot2();
    virtual IMovementSelectIdle* QueryInterface(const void* apName);
};

namespace MovementUtils
{
    void ComputeDirectionFromEulerAngles(const NiPoint3& arAngles, NiPoint3& arDirection);
}

namespace MovementSelectIdleUtils
{
    bool PickAndPlayLargeDeltaWithoutPathIdle(const IMovementState& arState, IMovementSelectIdle& arSelector, const IdleSelectionMovementData& arData);
}

extern bool bDoPlayerControlsPickIdleSC_uValue_str;
extern char IMovementSelectIdle_TypeString;

class MovementHandlerAgentPlayerControls
{
public:
    void* unk00;
    void* unk08;
    IMovementState* pState;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    MovementLargeDelta::IdleSelectionData LastSelectedEnum;
    float LastSelectedIdleToDirection;
    float CurrentFrameToDirection;
    float NewIdleSelectionDelay;
    float DisableLargeDeltaTimer;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    int eInputType;
    float DelayRunToWalkTime;
    bool DampenOutput;
    float DampenAccelerationMultiplier;
    float StartMovementDelayTime;
    float DampenTimeReducedTime;
    float LastFrozenTime;
    float TimeUntilRun;
    float TimeSinceRun;
    bool WaitingForAnimation;
    bool LargeDeltaAnimFailed;

private:
    bool PlayLargeDelta(bool abPlayingIdleC, PlayerControlsMovementData const& arPreviousFrameMovementData, PlayerControlsMovementData const& arInputData, float afInputTargetAngleC, bool abMovementChangeC);
};

// Q14: local holder for the input angles and speed, turned into a movement vector
struct DirectionSpeed
{
    __declspec(align(16)) NiPoint3 Angles;
    float fPad;
    float fSpeed;

    void GetVector(NiPoint3& arVector) const
    {
        if (fSpeed > 0.0f)
        {
            MovementUtils::ComputeDirectionFromEulerAngles(Angles, arVector);
            arVector *= fSpeed;
        }
        else
        {
            arVector = NiPoint3::ZERO;
        }
    }
};

// src: PC_PDB_2019 0x140284790
bool MovementHandlerAgentPlayerControls::PlayLargeDelta(bool abPlayingIdleC, PlayerControlsMovementData const& arPreviousFrameMovementData, PlayerControlsMovementData const& arInputData, float afInputTargetAngleC, bool abMovementChangeC)
{
    bool bResult = false;
    DampenOutput = true;
    if (bDoPlayerControlsPickIdleSC_uValue_str && pRegisterInterface)
    {
        IMovementSelectIdle* pSelectIdle = pRegisterInterface->QueryInterface(&IMovementSelectIdle_TypeString);
        if (pSelectIdle && !pSelectIdle->QIdleBlocked())
        {
            if (abMovementChangeC)
            {
                IdleSelectionMovementData idleSelectionData;
                reinterpret_cast<MovementStateSpeeds*>(pState)->GetSpeeds(idleSelectionData.Speeds);

                {
                    DirectionSpeed movementVector;
                    movementVector.fSpeed = arPreviousFrameMovementData.fMovementSpeed;
                    movementVector.Angles = arPreviousFrameMovementData.MovementRotation;
                    movementVector.GetVector(idleSelectionData.MovementVector);
                }
                idleSelectionData.Rotation = arPreviousFrameMovementData.RotationSpeed;
                idleSelectionData.eType = 2;

                DirectionSpeed lastFrameMovementVector;
                lastFrameMovementVector.fSpeed = arInputData.fMovementSpeed;
                lastFrameMovementVector.Angles = arInputData.MovementRotation;
                lastFrameMovementVector.GetVector(idleSelectionData.LastFrameMovementVector);
                // Q14: aligned temporary so the target angle is copied as one aligned quad
                __declspec(align(16)) NiPoint3A targetAngle(NiPoint3(0.0f, 0.0f, afInputTargetAngleC));
                idleSelectionData.TargetAngle = targetAngle;

                float fAngleDelta = arInputData.TargetAngle_WS.z - LastSelectedIdleToDirection;

                MovementLargeDelta::IdleSelectionData calculatedEnum;
                MovementLargeDelta::GenerateIdleSelectionEnums(idleSelectionData, calculatedEnum);

                if (calculatedEnum.To.eDirection == 5 && calculatedEnum.From.eState == 2)
                {
                    calculatedEnum.To.eState = 2;
                    lastFrameMovementVector.fSpeed = arPreviousFrameMovementData.fMovementSpeed;
                    lastFrameMovementVector.GetVector(idleSelectionData.LastFrameMovementVector);
                }
                if (calculatedEnum.From.eDirection == PathingRequestFlyOrbit::DIR_CCW && calculatedEnum.To.eDirection == 5)
                    DisableLargeDeltaTimer = 1.0f;

                if (fAngleDelta > 3.1415927f)
                    fAngleDelta = fmodf(fAngleDelta - -3.1415927f, 6.2831855f) - 3.1415927f;
                else if (fAngleDelta < -3.1415927f)
                    fAngleDelta = fmodf(fAngleDelta - -3.1415927f, 6.2831855f) + 3.1415927f;

                if (0.0f > DisableLargeDeltaTimer &&
                    (0.0f > NewIdleSelectionDelay || !abPlayingIdleC) &&
                    calculatedEnum.QHasChange() &&
                    (!abPlayingIdleC || calculatedEnum.To.eState != LastSelectedEnum.To.eState || fabsf(fAngleDelta) > 0.7f))
                {
                    bResult = MovementSelectIdleUtils::PickAndPlayLargeDeltaWithoutPathIdle(*pState, *pSelectIdle, idleSelectionData);
                    if (bResult)
                    {
                        if (calculatedEnum.To.eDirection == 5 && calculatedEnum.From.eState == 2)
                            NewIdleSelectionDelay = 0.6f;
                        else
                            NewIdleSelectionDelay = 0.35f;
                        LastSelectedEnum = calculatedEnum;
                        LastSelectedIdleToDirection = arInputData.TargetAngle_WS.z;
                    }
                }
            }
            else if (abPlayingIdleC)
            {
                bool bStop = false;
                float fBlendTime = 0.2f;
                if (5.0f > arInputData.fMovementSpeed)
                {
                    bStop = true;
                    if (LastSelectedEnum.From.eState == 2 && LastSelectedEnum.To.eDirection == 5)
                    {
                        // Q14: blend time set after the delay test keeps the stop flag as a conditional move
                        if (NewIdleSelectionDelay > 0.0f)
                            bStop = false;
                        fBlendTime = 0.4f;
                    }
                }
                else if (LastSelectedEnum.To.eState == 1 && LastSelectedEnum.From.eState == 0)
                {
                    IdleSelectionMovementData idleSelectionData;
                    reinterpret_cast<MovementStateSpeeds*>(pState)->GetSpeeds(idleSelectionData.Speeds);
                    bStop = (idleSelectionData.Speeds.fWalk + idleSelectionData.Speeds.fRun) * 0.5f < arInputData.fMovementSpeed;
                }
                if (bStop)
                {
                    pSelectIdle->StopIdle(fBlendTime);
                    DampenOutput = false;
                    DampenTimeReducedTime = 0.1f;
                    NewIdleSelectionDelay = 0.0f;
                }
            }
        }
    }

    WaitingForAnimation = WaitingForAnimation || bResult;
    return bResult;
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
