// BSFastNavmeshEdgeLocation: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/BSFastNavmeshEdgeHandle.h"

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle
{
public:
    NiPoint3 Location;   // 0x18
};   // 0x28
