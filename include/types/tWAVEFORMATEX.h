// tWAVEFORMATEX: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

#pragma pack(push, 1)
struct tWAVEFORMATEX
{
public:
    unsigned short wFormatTag;   // 0x0
    unsigned short nChannels;   // 0x2
    unsigned long nSamplesPerSec;   // 0x4
    unsigned long nAvgBytesPerSec;   // 0x8
    unsigned short nBlockAlign;   // 0xc
    unsigned short wBitsPerSample;   // 0xe
    unsigned short cbSize;   // 0x10
};   // 0x12
#pragma pack(pop)
