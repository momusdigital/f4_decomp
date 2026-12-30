// SCRIPT_HEADER: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct SCRIPT_HEADER
{
public:
    unsigned int variableCount;   // 0x0
    unsigned int refObjectCount;   // 0x4
    unsigned int dataSize;   // 0x8
    unsigned int m_uiLastID;   // 0xc
    bool bIsQuestScript;   // 0x10
    bool bIsMagicEffectScript;   // 0x11
    bool bIsCompiled;   // 0x12
};   // 0x14
