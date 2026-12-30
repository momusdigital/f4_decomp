// SCRIPT_LINE: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct SCRIPT_LINE
{
public:
    unsigned int uiLineNumber;   // 0x0
    char pLine[512];   // 0x4
    unsigned int uiSize;   // 0x204
    unsigned int uiOffset;   // 0x208
    char pOutput[512];   // 0x20c
    unsigned int uiOutputSize;   // 0x40c
    int sExpression;   // 0x410
    unsigned int uiRefObjectIndex;   // 0x414
    int eScriptError;   // 0x418
};   // 0x41c
