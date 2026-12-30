// GROUP_REACTION: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESForm;

struct GROUP_REACTION
{
public:
    TESForm *pForm;   // 0x0
    int iReaction;   // 0x8
    int iFightReaction;   // 0xc
};   // 0x10
