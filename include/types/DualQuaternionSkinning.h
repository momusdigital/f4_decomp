// DualQuaternionSkinning: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hclSkinningParameters;

class DualQuaternionSkinning
{
public:
    static void prefetchBones(const hclSkinningParameters &);
    static const void *getBones(const hclSkinningParameters &);
};   // 0x1
