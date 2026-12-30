// IMovementSetStaticAvoider: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class IMovementSetStaticAvoider : public IMovementInterface
{
public:
    virtual ~IMovementSetStaticAvoider();
    virtual void ResetErrorTracker();
    virtual void SetTriggerPathFailure(bool);
};   // 0x8
