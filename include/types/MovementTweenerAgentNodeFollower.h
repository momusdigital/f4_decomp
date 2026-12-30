// MovementTweenerAgentNodeFollower: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/ITweenerNodeFollowerSetup.h"
#include "types/MovementTweenerAgent.h"

class BSFixedString;
class IMovementControllerRegisterInterface;
struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerAgentOutputData;

class MovementTweenerAgentNodeFollower : public MovementTweenerAgent, public ITweenerNodeFollowerSetup
{
public:
    virtual ~MovementTweenerAgentNodeFollower();
    static const BSFixedString &QClassAgentType();
    virtual void Update(const MovementHandlerOutputDataSmallDelta &, MovementTweenerAgentOutputData &);
    virtual void SetFollowNode(NiPointer<NiAVObject> &);

    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x28
    unsigned int MyID;   // 0x30
    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x34
    NiPointer<NiAVObject> spNodeToFollow;   // 0x38
    BSReadWriteLock Lock;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char QClassAgentSaveType();
};   // 0x48
