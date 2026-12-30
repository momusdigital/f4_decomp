// FACTION_VENDOR_DATA_VALUES: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct FACTION_VENDOR_DATA_VALUES
{
public:
    unsigned short iStartHour;   // 0x0
    unsigned short iEndHour;   // 0x2
    unsigned int iLocationRadius;   // 0x4
    bool bBuysStolen;   // 0x8
    bool bNotBuySell;   // 0x9
    bool bBuysNonStolen;   // 0xa
};   // 0xc
