// hknpVehicleVelocityDamper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpVehicleInstance;

class hknpVehicleVelocityDamper : public hkReferencedObject
{
public:
    virtual ~hknpVehicleVelocityDamper();
    virtual void applyVelocityDamping(const float, hknpVehicleInstance &);
};   // 0x10
