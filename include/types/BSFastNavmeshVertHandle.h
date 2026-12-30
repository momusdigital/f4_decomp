// BSFastNavmeshVertHandle: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSNavmesh;

struct BSFastNavmeshVertHandle
{
public:
    BSNavmesh *pNavMesh;   // 0x0
    unsigned short usVertex;   // 0x8
};   // 0x10
