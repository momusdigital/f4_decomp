// SCRIPT_FUNCTION: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct SCRIPT_PARAMETER;

struct SCRIPT_FUNCTION
{
public:
    const char *pFunctionName;   // 0x0
    const char *pShortName;   // 0x8
    int eOutput;   // 0x10
    const char *pHelpString;   // 0x18
    bool bReferenceFunction;   // 0x20
    unsigned short sParamCount;   // 0x22
    SCRIPT_PARAMETER *pParameters;   // 0x28
    void *pExecuteFunction;   // function *, 0x30
    void *pCompileFunction;   // function *, 0x38
    void *pConditionFunction;   // function *, 0x40
    bool bEditorFilter;   // 0x48
    bool bInvalidatesCellList;   // 0x49
};   // 0x50
