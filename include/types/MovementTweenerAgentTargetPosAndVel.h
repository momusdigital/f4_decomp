// MovementTweenerAgentTargetPosAndVel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/IMovementQueryTweenerState.h"
#include "shared/IMovementSetCorrectionData.h"
#include "types/MovementTweenerAgent.h"

class BSFixedString;
class BSPathingStreamRead;
class IMovementControllerRegisterInterface;
struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerAgentOutputData;
class NiPoint3A;

class NiPoint3;
class MovementTweenerAgentTargetPosAndVel : public MovementTweenerAgent, public IMovementSetCorrectionData, public IMovementQueryTweenerState
{
public:
    virtual ~MovementTweenerAgentTargetPosAndVel();
    virtual void Init(BSPathingStreamRead &);
    virtual void UnregisterWithController();
    static const BSFixedString &QClassAgentType();
    virtual void Update(const MovementHandlerOutputDataSmallDelta &, MovementTweenerAgentOutputData &);
    virtual void LoadGame(BSPathingStreamRead &);
    void GetCorrectionLocations(NiPoint3A &, NiPoint3A &);

    __declspec(align(8)) uint8_t State[0x1c];   // MovementTweenerAgentTargetPosAndVel::StateData, 0x30
    NiPoint3 GoalLocation;   // 0x4c
    NiPoint3 EndVelocity;   // 0x58
    NiPoint3 GoalRotation;   // 0x64
    NiPoint3 EndRotSpeed;   // 0x70
    unsigned int MyID;   // 0x7c
    float fStartTime;   // 0x80
    float fEndTime;   // 0x84
    float fStartTimeRotate;   // 0x88
    float fEndTimeRotate;   // 0x8c
    float fClipTime;   // 0x90
    bool UpdateToFaceTarget;   // 0x94
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x98

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char QClassAgentSaveType();
    void SetCorrection(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float, float, float, float, float);
};   // 0xa0
