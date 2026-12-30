// MovementHandlerAgentAnimationDriven: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementHandlerAgent.h"

class BSPathingStreamRead;
class IMovementControllerRegisterInterface;
struct MovementHandlerAgentUpdateDataSmallDelta;

class BSFixedString;
class MovementHandlerAgentAnimationDriven : public MovementHandlerAgent
{
public:
    virtual ~MovementHandlerAgentAnimationDriven();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);
    virtual void LoadGame(BSPathingStreamRead &);

    __declspec(align(8)) uint8_t State[0x34];   // MovementHandlerAgentAnimationDriven::StateData, 0x20
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x58
    __declspec(align(4)) uint8_t hRefr[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x60

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassAgentType();
    static unsigned char QClassAgentSaveType();
};   // 0x68
