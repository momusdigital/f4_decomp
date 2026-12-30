// AnimVariableCacheInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class hkbVariableValue;

struct AnimVariableCacheInfo
{
public:
    BSFixedString VariableName;   // 0x0
    hkbVariableValue *pVariable;   // 0x8
};   // 0x10
