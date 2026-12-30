// hknpVehicleSteering: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpVehicleSteering : public hkReferencedObject
{
public:
    virtual ~hknpVehicleSteering();
    virtual void calcSteering();
};   // 0x10
