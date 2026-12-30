// PACKAGE_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct PACKAGE_DATA
{
public:
    unsigned int iPackFlags;   // 0x0
    char cPackType;   // 0x4
    char cInterruptOverrideType;   // 0x5
    unsigned char ucMaxSpeed;   // 0x6
    unsigned short iFOBehaviorFlags;   // 0x8
    unsigned short iPackageSpecificFlags;   // 0xa
};   // 0xc
