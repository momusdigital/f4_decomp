// hkbCharacterControllerControlData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

struct hkbCharacterControllerControlData
{
public:
    hkVector4f m_initialVelocity;   // 0x0
    float m_verticalGain;   // 0x10
    float m_horizontalCatchUpGain;   // 0x14
    float m_maxVerticalSeparation;   // 0x18
    float m_maxHorizontalSeparation;   // 0x1c
    float m_motionMode;   // 0x20
    float m_setInitialVelocity;   // 0x24
    float m_initialVelocityCoordinates;   // 0x28
    float m_forceDownwardMomentum;   // 0x2c
    float m_applyGravity;   // 0x30
};   // 0x40
