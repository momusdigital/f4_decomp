// _GUID: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct _GUID
{
public:
    unsigned long Data1;   // 0x0
    unsigned short Data2;   // 0x4
    unsigned short Data3;   // 0x6
    unsigned char Data4[8];   // 0x8
};   // 0x10
