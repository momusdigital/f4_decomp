// _EXCEPTION_RECORD: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct _EXCEPTION_RECORD
{
public:
    unsigned long ExceptionCode;   // 0x0
    unsigned long ExceptionFlags;   // 0x4
    _EXCEPTION_RECORD *ExceptionRecord;   // 0x8
    void *ExceptionAddress;   // 0x10
    unsigned long NumberParameters;   // 0x18
    unsigned __int64 ExceptionInformation[15];   // 0x20
};   // 0x98
