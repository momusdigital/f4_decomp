// inflate_state: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/code.h"

struct code;
struct gz_header_s;

struct inflate_state
{
public:
    int mode;   // 0x0
    int last;   // 0x4
    int wrap;   // 0x8
    int havedict;   // 0xc
    int flags;   // 0x10
    unsigned int dmax;   // 0x14
    unsigned long check;   // 0x18
    unsigned long total;   // 0x1c
    gz_header_s *head;   // 0x20
    unsigned int wbits;   // 0x28
    unsigned int wsize;   // 0x2c
    unsigned int whave;   // 0x30
    unsigned int wnext;   // 0x34
    unsigned char *window;   // 0x38
    unsigned long hold;   // 0x40
    unsigned int bits;   // 0x44
    unsigned int length;   // 0x48
    unsigned int offset;   // 0x4c
    unsigned int extra;   // 0x50
    const code *lencode;   // 0x58
    const code *distcode;   // 0x60
    unsigned int lenbits;   // 0x68
    unsigned int distbits;   // 0x6c
    unsigned int ncode;   // 0x70
    unsigned int nlen;   // 0x74
    unsigned int ndist;   // 0x78
    unsigned int have;   // 0x7c
    code *next;   // 0x80
    unsigned short lens[320];   // 0x88
    unsigned short work[288];   // 0x308
    code codes[1444];   // 0x548
    int sane;   // 0x1bd8
    int back;   // 0x1bdc
    unsigned int was;   // 0x1be0
};   // 0x1be8
