// _LIST_ENTRY: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct _LIST_ENTRY
{
public:
    _LIST_ENTRY *Flink;   // 0x0
    _LIST_ENTRY *Blink;   // 0x8
};   // 0x10
