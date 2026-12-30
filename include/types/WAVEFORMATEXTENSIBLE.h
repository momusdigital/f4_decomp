// WAVEFORMATEXTENSIBLE: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/_GUID.h"
#include "types/tWAVEFORMATEX.h"

struct WAVEFORMATEXTENSIBLE
{
public:
    tWAVEFORMATEX Format;   // 0x0
    uint8_t Samples[0x2];   // WAVEFORMATEXTENSIBLE::<unnamed-type-Samples>, 0x12
    unsigned long dwChannelMask;   // 0x14
    _GUID SubFormat;   // 0x18
};   // 0x28
