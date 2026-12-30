// ConsoleCommand: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/Script.h"

struct ConsoleCommand
{
public:
    Script Command;   // 0x0
    Script ForEachCommand;   // 0x80
};   // 0x100
