// ACTOR_BASE_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ACTOR_BASE_DATA
{
public:
    int iActorBaseFlags;   // 0x0
    short sXPValueOffset;   // 0x4
    unsigned short sLevel;   // 0x6
    unsigned short usCalcLevelMin;   // 0x8
    unsigned short usCalcLevelMax;   // 0xa
    unsigned short usBaseDisposition;   // 0xc
    unsigned short sTemplateUseFlags;   // 0xe
    short sBleedoutOverride;   // 0x10
};   // 0x14
