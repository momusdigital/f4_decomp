// hknpVehicleBrake: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpVehicleBrake : public hkReferencedObject
{
public:
    virtual ~hknpVehicleBrake();
    virtual void calcBreakingInfo();
};   // 0x10
