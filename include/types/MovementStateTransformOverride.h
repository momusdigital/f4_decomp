// MovementStateTransformOverride: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementState.h"

struct IMovementState;

struct MovementStateTransformOverride : public IMovementState
{
public:
    virtual ~MovementStateTransformOverride();
    virtual const IMovementState &GetBaseMovementState() const;
};   // 0x8
