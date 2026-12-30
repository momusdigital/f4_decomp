// IMovementSetGoal: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class IMovementSetGoal : public IMovementInterface
{
public:
    virtual ~IMovementSetGoal();
    virtual void SetGoal();
    virtual void SetRequestRestrictions();
    virtual void SetPath();
    virtual void ClearGoal();
    virtual void ForceRepath();
    virtual void ForcePathFailure();
};   // 0x8
