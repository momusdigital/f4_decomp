// MovementTweenerAgentFixedDelta: class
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

class MovementTweenerAgentFixedDelta : public MovementTweenerAgent, public IMovementSetCorrectionData, public IMovementQueryTweenerState
{
public:
    virtual ~MovementTweenerAgentFixedDelta();
    static const BSFixedString &QClassAgentType();
    virtual void Update(const MovementHandlerOutputDataSmallDelta &, MovementTweenerAgentOutputData &);
    virtual void LoadGame(BSPathingStreamRead &);

    __declspec(align(4)) uint8_t State[0x4];   // MovementTweenerAgentFixedDelta::StateData, 0x30
    unsigned int MyID;   // 0x34
    NiPoint3 NormalizedTranslation;   // 0x38
    NiPoint3 StartVelocity;   // 0x44
    NiPoint3 EndVelocity;   // 0x50
    NiPoint3 NormalizedRotation;   // 0x5c
    NiPoint3 StartRotSpeed;   // 0x68
    NiPoint3 EndRotSpeed;   // 0x74
    float fStartTime;   // 0x80
    float fEndTime;   // 0x84
    float fStartRotateTime;   // 0x88
    float fEndRotateTime;   // 0x8c
    float fClipTime;   // 0x90
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x98

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char QClassAgentSaveType();
};   // 0xa0
