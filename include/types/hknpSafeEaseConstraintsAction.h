// hknpSafeEaseConstraintsAction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpEaseConstraintsAction.h"

class hknpBSWorld;

class hknpSafeEaseConstraintsAction : public hknpEaseConstraintsAction
{
public:
    virtual ~hknpSafeEaseConstraintsAction();

    hknpBSWorld *pWorld;   // 0x50
};   // 0x58
