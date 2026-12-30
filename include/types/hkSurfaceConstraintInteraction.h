// hkSurfaceConstraintInteraction: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkSurfaceConstraintInteraction
{
public:
    // src: PC_PDB_2019
    enum hkStatus
    {
        HK_STATUS_OK,
        HK_STATUS_3D_FAILURE,
        HK_STATUS_2D_FAILURE,
    };

    unsigned char m_touched;   // 0x0
    unsigned char m_stopped;   // 0x1
    float m_surfaceTime;   // 0x4
    float m_penaltyDistance;   // 0x8
    int m_status;   // 0xc
};   // 0x10
