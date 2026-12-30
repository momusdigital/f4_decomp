// hkbDockingControlData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQsTransformf.h"

struct hkbDockingControlData
{
public:
    float m_dockingBlend;   // 0x0
    float m_previousDockingBlend;   // 0x4
    float m_timeOffset;   // 0x8
    float m_dockingBone;   // 0xc
    hkQsTransformf m_modelSpaceTarget;   // 0x10
};   // 0x40
