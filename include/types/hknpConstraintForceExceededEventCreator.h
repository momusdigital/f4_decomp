// hknpConstraintForceExceededEventCreator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

class hknpConstraintForceExceededEventCreator : public hknpModifier
{
public:
    virtual ~hknpConstraintForceExceededEventCreator();
    virtual int getEnabledFunctions();
};   // 0x8
