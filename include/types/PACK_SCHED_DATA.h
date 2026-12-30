// PACK_SCHED_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct PACK_SCHED_DATA
{
public:
    char eMonth;   // 0x0
    char eDayOfWeek;   // 0x1
    char cDate;   // 0x2
    char cHour;   // 0x3
    char cMin;   // 0x4
    int iDuration;   // 0x8
};   // 0xc
