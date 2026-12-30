// hkbShapeSetup: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"

struct hkbShapeSetup
{
public:
    float m_capsuleHeight;   // 0x0
    float m_capsuleRadius;   // 0x4
    hkStringPtr m_fileName;   // 0x8
    uint8_t m_type[0x1];   // hkEnum<enum hkbShapeSetup::Type,signed char>, 0x10
};   // 0x18
