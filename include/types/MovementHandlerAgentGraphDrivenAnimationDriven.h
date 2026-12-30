// MovementHandlerAgentGraphDrivenAnimationDriven: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementHandlerAgent.h"

class BSFixedString;
class BSPathingStreamRead;
class IMovementControllerRegisterInterface;
struct MovementHandlerAgentUpdateDataSmallDelta;

class MovementHandlerAgentGraphDrivenAnimationDriven : public MovementHandlerAgent
{
public:
    virtual ~MovementHandlerAgentGraphDrivenAnimationDriven();
    static const BSFixedString &QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);
    virtual void LoadGame(BSPathingStreamRead &);

    __declspec(align(4)) uint8_t State[0x4];   // MovementHandlerAgentGraphDrivenAnimationDriven::StateData, 0x20
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x28
    __declspec(align(4)) uint8_t hRefr[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char QClassAgentSaveType();
};   // 0x38
