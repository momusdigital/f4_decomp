// EditorNavMeshBoundsTriangle: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct EditorNavMeshBoundsVertex;

struct EditorNavMeshBoundsTriangle
{
public:
    EditorNavMeshBoundsVertex *Vertices[3];   // 0x0
};   // 0x18
