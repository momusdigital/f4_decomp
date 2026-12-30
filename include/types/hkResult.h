// hkResult: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkResult
{
public:
    unsigned int isSuccess() const;

    int m_enum;   // 0x0
};   // 0x4
