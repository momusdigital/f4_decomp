// _FILETIME: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct _FILETIME
{
public:
    unsigned long dwLowDateTime;   // 0x0
    unsigned long dwHighDateTime;   // 0x4
};   // 0x8
