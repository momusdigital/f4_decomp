// internal_state: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ct_data_s.h"
#include "types/tree_desc_s.h"

struct gz_header_s;
struct z_stream_s;

struct internal_state
{
public:
    z_stream_s *strm;   // 0x0
    int status;   // 0x8
    unsigned char *pending_buf;   // 0x10
    unsigned long pending_buf_size;   // 0x18
    unsigned char *pending_out;   // 0x20
    unsigned int pending;   // 0x28
    int wrap;   // 0x2c
    gz_header_s *gzhead;   // 0x30
    unsigned int gzindex;   // 0x38
    unsigned char method;   // 0x3c
    int last_flush;   // 0x40
    unsigned int w_size;   // 0x44
    unsigned int w_bits;   // 0x48
    unsigned int w_mask;   // 0x4c
    unsigned char *window;   // 0x50
    unsigned long window_size;   // 0x58
    unsigned short *prev;   // 0x60
    unsigned short *head;   // 0x68
    unsigned int ins_h;   // 0x70
    unsigned int hash_size;   // 0x74
    unsigned int hash_bits;   // 0x78
    unsigned int hash_mask;   // 0x7c
    unsigned int hash_shift;   // 0x80
    long block_start;   // 0x84
    unsigned int match_length;   // 0x88
    unsigned int prev_match;   // 0x8c
    int match_available;   // 0x90
    unsigned int strstart;   // 0x94
    unsigned int match_start;   // 0x98
    unsigned int lookahead;   // 0x9c
    unsigned int prev_length;   // 0xa0
    unsigned int max_chain_length;   // 0xa4
    unsigned int max_lazy_match;   // 0xa8
    int level;   // 0xac
    int strategy;   // 0xb0
    unsigned int good_match;   // 0xb4
    int nice_match;   // 0xb8
    ct_data_s dyn_ltree[573];   // 0xbc
    ct_data_s dyn_dtree[61];   // 0x9b0
    ct_data_s bl_tree[39];   // 0xaa4
    tree_desc_s l_desc;   // 0xb40
    tree_desc_s d_desc;   // 0xb58
    tree_desc_s bl_desc;   // 0xb70
    unsigned short bl_count[16];   // 0xb88
    int heap[573];   // 0xba8
    int heap_len;   // 0x149c
    int heap_max;   // 0x14a0
    unsigned char depth[573];   // 0x14a4
    unsigned char *l_buf;   // 0x16e8
    unsigned int lit_bufsize;   // 0x16f0
    unsigned int last_lit;   // 0x16f4
    unsigned short *d_buf;   // 0x16f8
    unsigned long opt_len;   // 0x1700
    unsigned long static_len;   // 0x1704
    unsigned int matches;   // 0x1708
    unsigned int insert;   // 0x170c
    unsigned short bi_buf;   // 0x1710
    int bi_valid;   // 0x1714
    unsigned long high_water;   // 0x1718
};   // 0x1720
