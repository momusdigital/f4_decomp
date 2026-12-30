// stbi__zhuffman: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct stbi__zhuffman
{
public:
    unsigned short fast[512];   // 0x0
    unsigned short firstcode[16];   // 0x400
    int maxcode[17];   // 0x420
    unsigned short firstsymbol[16];   // 0x464
    unsigned char size[288];   // 0x484
    unsigned short value[288];   // 0x5a4
};   // 0x7e4
