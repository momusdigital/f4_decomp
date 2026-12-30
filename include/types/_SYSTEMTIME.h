// _SYSTEMTIME: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct _SYSTEMTIME
{
public:
    unsigned short wYear;   // 0x0
    unsigned short wMonth;   // 0x2
    unsigned short wDayOfWeek;   // 0x4
    unsigned short wDay;   // 0x6
    unsigned short wHour;   // 0x8
    unsigned short wMinute;   // 0xa
    unsigned short wSecond;   // 0xc
    unsigned short wMilliseconds;   // 0xe
};   // 0x10
