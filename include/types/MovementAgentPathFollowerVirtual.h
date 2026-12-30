// MovementAgentPathFollowerVirtual: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementPlannerAgent.h"
#include "shared/IMovementQueryPathFollowing.h"
#include "shared/IMovementSetPathFollowing.h"
#include "types/MovementAgent.h"

class IMovementControllerRegisterInterface;
struct MovementPlannerUpdateDataLargeDelta;

class BSFixedString;
class MovementAgentPathFollowerVirtual : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementQueryPathFollowing, public IMovementSetPathFollowing
{
public:
    virtual ~MovementAgentPathFollowerVirtual();
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &);
    virtual void ClearPath();
    virtual int StopMoving(int);
    int ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta &);

    BSReadWriteLock Lock;   // 0x38
    int eState;   // 0x40
    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x48
    __declspec(align(8)) uint8_t spPath[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x50
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassAgentType();
    static unsigned char QClassAgentSaveType();
};   // 0x60
