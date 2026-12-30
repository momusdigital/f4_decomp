// _WIN32_FIND_DATAA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/_FILETIME.h"

struct _WIN32_FIND_DATAA
{
public:
    unsigned long dwFileAttributes;   // 0x0
    _FILETIME ftCreationTime;   // 0x4
    _FILETIME ftLastAccessTime;   // 0xc
    _FILETIME ftLastWriteTime;   // 0x14
    unsigned long nFileSizeHigh;   // 0x1c
    unsigned long nFileSizeLow;   // 0x20
    unsigned long dwReserved0;   // 0x24
    unsigned long dwReserved1;   // 0x28
    char cFileName[260];   // 0x2c
    char cAlternateFileName[14];   // 0x130
};   // 0x140
