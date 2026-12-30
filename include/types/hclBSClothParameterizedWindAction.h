// hclBSClothParameterizedWindAction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclSimpleWindAction.h"

class hclBSClothParameterizedWindAction : public hclSimpleWindAction
{
public:
    virtual ~hclBSClothParameterizedWindAction();
    void _updateAirVelocity();

    void *aUpdateFunction;   // function *, 0x50
    bool bActive;   // 0x58
};   // 0x60
