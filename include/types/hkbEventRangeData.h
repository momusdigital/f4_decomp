// hkbEventRangeData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"

struct hkbEventRangeData
{
public:
    float m_upperBound;   // 0x0
    hkbEventProperty m_event;   // 0x8
    uint8_t m_eventMode[0x1];   // hkEnum<enum hkbEventRangeData::EventRangeMode,signed char>, 0x18
};   // 0x20
