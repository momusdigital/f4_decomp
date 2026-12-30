// stbi__zbuf: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/stbi__zhuffman.h"

struct stbi__zbuf
{
public:
    unsigned char *zbuffer;   // 0x0
    unsigned char *zbuffer_end;   // 0x8
    int num_bits;   // 0x10
    unsigned int code_buffer;   // 0x14
    char *zout;   // 0x18
    char *zout_start;   // 0x20
    char *zout_end;   // 0x28
    int z_expandable;   // 0x30
    stbi__zhuffman z_length;   // 0x34
    stbi__zhuffman z_distance;   // 0x818
};   // 0x1000
