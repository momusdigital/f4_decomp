// LoadedGraphData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct LoadedGraphData
{
public:
    __declspec(align(8)) uint8_t mClipGenerators[0x30];   // BSTHashMap<BSFixedString,ClipGeneratorData const *,BSTDefaultScatterTable>, 0x0
};   // 0x30
