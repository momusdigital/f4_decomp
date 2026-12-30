// CheckForHostileCasterFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class CheckForHostileCasterFunctor
{
public:
    bool QHostileCaster() const;

    float fDistanceSquared;   // 0x0
    bool bCheckCharge;   // 0x4
    bool bHostileCaster;   // 0x5
};   // 0x8
