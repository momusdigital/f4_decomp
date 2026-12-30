// XAUDIO2_SEND_DESCRIPTOR: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct IXAudio2Voice;

#pragma pack(push, 4)
struct XAUDIO2_SEND_DESCRIPTOR
{
public:
    unsigned int Flags;   // 0x0
    IXAudio2Voice *pOutputVoice;   // 0x4
};   // 0xc
#pragma pack(pop)
