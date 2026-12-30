// CrimeGoldStruct: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct CrimeGoldStruct
{
public:
    unsigned int iViolent;   // 0x0
    unsigned int iNonViolent;   // 0x4
    unsigned int iTotalNonViolentAccumulated;   // 0x8
    unsigned int iTotalViolentAccumulated;   // 0xc
};   // 0x10
