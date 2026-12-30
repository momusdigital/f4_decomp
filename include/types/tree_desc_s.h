// tree_desc_s: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ct_data_s;
struct static_tree_desc_s;

struct tree_desc_s
{
public:
    ct_data_s *dyn_tree;   // 0x0
    int max_code;   // 0x8
    static_tree_desc_s *stat_desc;   // 0x10
};   // 0x18
