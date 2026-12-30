// hkbCharacterControllerModifierControlData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkbCharacterControllerModifierControlData
{
public:
    float m_verticalGain;   // 0x0
    float m_horizontalCatchUpGain;   // 0x4
    float m_maxVerticalSeparation;   // 0x8
    float m_maxHorizontalSeparation;   // 0xc
};   // 0x10
