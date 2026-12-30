// hknpVehicleTransmission: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpVehicleTransmission : public hkReferencedObject
{
public:
    virtual ~hknpVehicleTransmission();
    virtual void calcTransmission();
};   // 0x10
