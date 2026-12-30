// hknpVehicleDriverInput: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpVehicleDriverInput : public hkReferencedObject
{
public:
    virtual ~hknpVehicleDriverInput();
    virtual void calcDriverInput();
};   // 0x10
