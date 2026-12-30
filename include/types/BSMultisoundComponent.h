// BSMultisoundComponent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"

struct BSMultisoundComponent
{
public:
    __declspec(align(8)) uint8_t Res[0x58];   // BSISoundDescriptor::Resolution, 0x0
    BSSoundHandle Hndl;   // 0x58
    bool bInitialized;   // 0x60
};   // 0x68
