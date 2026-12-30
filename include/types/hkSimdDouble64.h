// hkSimdDouble64: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/__m128d.h"

class hkSimdDouble64
{
public:
    double getReal() const;

    __m128d m_real;   // 0x0
};   // 0x10
