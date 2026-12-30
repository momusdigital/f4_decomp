// hkbFootIkControlData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbFootIkGains.h"

class hkClass;
struct hkbFootIkControlData
{
public:
    hkbFootIkGains m_gains;   // 0x0
    float m_enabled[8];   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x50
