// BSFastNavmeshTriLocation: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/BSFastNavmeshTriHandle.h"

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
public:
    NiPoint3 Location;   // 0x10
};   // 0x20
