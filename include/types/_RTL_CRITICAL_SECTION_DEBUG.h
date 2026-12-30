// _RTL_CRITICAL_SECTION_DEBUG: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/_LIST_ENTRY.h"

struct _RTL_CRITICAL_SECTION;

struct _RTL_CRITICAL_SECTION_DEBUG
{
public:
    unsigned short Type;   // 0x0
    unsigned short CreatorBackTraceIndex;   // 0x2
    _RTL_CRITICAL_SECTION *CriticalSection;   // 0x8
    _LIST_ENTRY ProcessLocksList;   // 0x10
    unsigned long EntryCount;   // 0x20
    unsigned long ContentionCount;   // 0x24
    unsigned long Flags;   // 0x28
    unsigned short CreatorBackTraceIndexHigh;   // 0x2c
    unsigned short SpareWORD;   // 0x2e
};   // 0x30
