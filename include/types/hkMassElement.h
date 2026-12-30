// hkMassElement: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkMassProperties.h"
#include "types/hkTransformf.h"

struct hkMassElement
{
public:
    hkMassProperties m_properties;   // 0x0
    hkTransformf m_transform;   // 0x50
};   // 0x90
