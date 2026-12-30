// _RTL_CRITICAL_SECTION: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct _RTL_CRITICAL_SECTION_DEBUG;

struct _RTL_CRITICAL_SECTION
{
public:
    _RTL_CRITICAL_SECTION_DEBUG *DebugInfo;   // 0x0
    long LockCount;   // 0x8
    long RecursionCount;   // 0xc
    void *OwningThread;   // 0x10
    void *LockSemaphore;   // 0x18
    unsigned __int64 SpinCount;   // 0x20
};   // 0x28
