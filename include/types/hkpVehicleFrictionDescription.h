// hkpVehicleFrictionDescription: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkpVehicleFrictionDescription : public hkReferencedObject
{
public:
    virtual ~hkpVehicleFrictionDescription();

    float m_wheelDistance;   // 0x10
    float m_chassisMassInv;   // 0x14
    __declspec(align(8)) uint8_t m_axleDescr[0xc8];   // hkpVehicleFrictionDescription::AxisDescription[200], 0x18
};   // 0xe0
