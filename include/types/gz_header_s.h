// gz_header_s: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct gz_header_s
{
public:
    int text;   // 0x0
    unsigned long time;   // 0x4
    int xflags;   // 0x8
    int os;   // 0xc
    unsigned char *extra;   // 0x10
    unsigned int extra_len;   // 0x18
    unsigned int extra_max;   // 0x1c
    unsigned char *name;   // 0x20
    unsigned int name_max;   // 0x28
    unsigned char *comment;   // 0x30
    unsigned int comm_max;   // 0x38
    int hcrc;   // 0x3c
    int done;   // 0x40
};   // 0x48
