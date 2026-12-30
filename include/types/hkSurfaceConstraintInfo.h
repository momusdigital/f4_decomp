// hkSurfaceConstraintInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

struct hkSurfaceConstraintInfo
{
public:
    hkVector4f m_plane;   // 0x0
    hkVector4f m_velocity;   // 0x10
    float m_staticFriction;   // 0x20
    float m_extraUpStaticFriction;   // 0x24
    float m_extraDownStaticFriction;   // 0x28
    float m_dynamicFriction;   // 0x2c
    int m_priority;   // 0x30
};   // 0x40
