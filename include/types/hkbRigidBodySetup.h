// hkbRigidBodySetup: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbShapeSetup.h"

struct hkbRigidBodySetup
{
public:
    unsigned int m_collisionFilterInfo;   // 0x0
    uint8_t m_type[0x1];   // hkEnum<enum hkbRigidBodySetup::Type,signed char>, 0x4
    hkbShapeSetup m_shapeSetup;   // 0x8
};   // 0x20
