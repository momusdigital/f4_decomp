// z_stream_s: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct internal_state;

struct z_stream_s
{
public:
    unsigned char *next_in;   // 0x0
    unsigned int avail_in;   // 0x8
    unsigned long total_in;   // 0xc
    unsigned char *next_out;   // 0x10
    unsigned int avail_out;   // 0x18
    unsigned long total_out;   // 0x1c
    char *msg;   // 0x20
    internal_state *state;   // 0x28
    void *zalloc;   // function *, 0x30
    void *zfree;   // function *, 0x38
    void *opaque;   // 0x40
    int data_type;   // 0x48
    unsigned long adler;   // 0x4c
    unsigned long reserved;   // 0x50
};   // 0x58
