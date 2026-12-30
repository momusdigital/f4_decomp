// MovementPathManagerAgentAvoidBox: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "types/MovementAvoidBoxQuery.h"
#include "types/MovementAvoidBoxResultSignal.h"
#include "types/MovementPathManagerAgent.h"

class IMovementControllerRegisterInterface;
struct MovementPathManagerUpdateData;

class BSFixedString;
class MovementPathManagerAgentAvoidBox : public MovementPathManagerAgent
{
public:
    virtual ~MovementPathManagerAgentAvoidBox();
    virtual void Activate();
    virtual void ClearPath();
    int Update(const MovementPathManagerUpdateData &);
    bool DoMinimalDoorUpdate();

    unsigned int MyID;   // 0x20
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x28
    int eState;   // 0x30
    float fNormalizedDeceleration;   // 0x34
    MovementAvoidBoxQuery AvoidBoxQuery;   // 0x38
    MovementAvoidBoxResultSignal AvoidBoxResult;   // 0x78
    BSReadWriteLock Lock;   // 0x90
    __declspec(align(8)) uint8_t spLastDoor[0x8];   // BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>, 0x98
    __declspec(align(8)) uint8_t spLockData[0x8];   // BSTSmartPointer<BSPathingLockData,BSTSmartPointerIntrusiveRefCount>, 0xa0
    __declspec(align(8)) uint8_t spPathingSolution[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0xa8
    bool bCanOpenDoors;   // 0xb0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassAgentType();
    static unsigned char QClassAgentSaveType();
};   // 0xb8
