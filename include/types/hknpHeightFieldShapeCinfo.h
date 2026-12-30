// hknpHeightFieldShapeCinfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hknpHeightFieldShapeCinfo
{
public:
    int m_dispatchType;   // 0x0
    hkVector4f m_scale;   // 0x10
    int m_xRes;   // 0x20
    int m_zRes;   // 0x24
    int m_minMaxTreeCoarseness;   // 0x28
    float m_minHeight;   // 0x2c
    float m_maxHeight;   // 0x30
};   // 0x40
