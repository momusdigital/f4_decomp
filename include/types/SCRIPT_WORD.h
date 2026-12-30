// SCRIPT_WORD: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESForm;

struct SCRIPT_WORD
{
public:
    char pText[512];   // 0x0
    unsigned int uiRefObjectIndex;   // 0x200
    char cVariableType;   // 0x204
    int eFunctionCode;   // 0x208
    unsigned int uiVariableID;   // 0x20c
    TESForm *pForm;   // 0x210
};   // 0x218
