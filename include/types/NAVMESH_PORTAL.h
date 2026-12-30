// NAVMESH_PORTAL: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NavMesh;

struct NAVMESH_PORTAL
{
public:
    union
    {
        unsigned int NavMeshID;   // 0x0
        NavMesh *pNavMesh;   // 0x0
    };
    unsigned short iTriIndex;   // 0x8
};   // 0x10
