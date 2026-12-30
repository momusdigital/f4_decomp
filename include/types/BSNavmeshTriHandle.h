// BSNavmeshTriHandle: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSNavmeshInfo;

struct BSNavmeshTriHandle
{
public:
    void Print(char *, unsigned int) const;

    BSNavmeshInfo *pNavMeshInfo;   // 0x0
    unsigned short usTriangle;   // 0x8
};   // 0x10
