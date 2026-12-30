// XAPO_REGISTRATION_PROPERTIES: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/_GUID.h"

struct XAPO_REGISTRATION_PROPERTIES
{
public:
    _GUID clsid;   // 0x0
    wchar_t FriendlyName[256];   // 0x10
    wchar_t CopyrightInfo[256];   // 0x210
    unsigned int MajorVersion;   // 0x410
    unsigned int MinorVersion;   // 0x414
    unsigned int Flags;   // 0x418
    unsigned int MinInputBufferCount;   // 0x41c
    unsigned int MaxInputBufferCount;   // 0x420
    unsigned int MinOutputBufferCount;   // 0x424
    unsigned int MaxOutputBufferCount;   // 0x428
};   // 0x42c
