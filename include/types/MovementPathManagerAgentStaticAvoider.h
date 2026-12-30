// MovementPathManagerAgentStaticAvoider: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IMovementQueryStaticAvoider.h"
#include "types/IMovementSetStaticAvoider.h"
#include "types/MovementErrorTracker.h"
#include "types/MovementPathManagerAgent.h"

class IMovementControllerRegisterInterface;
struct MovementPathManagerAgentReturnData;
struct MovementPathManagerUpdateData;

class BSFixedString;
class MovementPathManagerAgentStaticAvoider : public MovementPathManagerAgent, public IMovementQueryStaticAvoider, public IMovementSetStaticAvoider
{
public:
    // src: PC_PDB_2019
    enum STATE
    {
        IDLE,
        IGNORING,
    };

    virtual ~MovementPathManagerAgentStaticAvoider();
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &);
    virtual void ClearPath();

    unsigned int MyID;   // 0x30
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x38
    MovementErrorTracker ErrorTracker;   // 0x40
    __declspec(align(8)) uint8_t AvoidNodes[0x38];   // BSTSmallArray<BSPathingAvoidNode,1>, 0x78
    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0xb0
    float fErrorDistanceThreshold;   // 0xb8
    float fErrorTimeThreshold;   // 0xbc
    int eState;   // 0xc0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassAgentType();
    static unsigned char QClassAgentSaveType();
};   // 0xc8
