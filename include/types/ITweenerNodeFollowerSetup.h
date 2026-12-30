// ITweenerNodeFollowerSetup: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"
#include "NiAVObject.h"
#include "NiPointer.h"

class ITweenerNodeFollowerSetup : public IMovementInterface
{
public:
    virtual ~ITweenerNodeFollowerSetup();
    virtual void SetFollowNode(NiPointer<NiAVObject> &);
};   // 0x8
