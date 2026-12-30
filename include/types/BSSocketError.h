// BSSocketError: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSocketError
{
public:
    static BSSocketError FromPlatformCode(int);

    int PlatformCode;   // 0x0
};   // 0x4
