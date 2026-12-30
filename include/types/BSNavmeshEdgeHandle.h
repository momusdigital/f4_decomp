// BSNavmeshEdgeHandle: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSNavmeshTriHandle.h"

struct BSNavmeshEdgeHandle : public BSNavmeshTriHandle
{
public:
    void Print(char *, unsigned int) const;

    int iEdgeIndex;   // 0x10
};   // 0x18
