// BSPathSmootherPOVLink: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/AngleSinCos.h"
#include "types/BSFastNavmeshEdgeLocation.h"

struct BSPathSmootherPOVLink
{
public:
    AngleSinCos ExitAngle;   // 0x0
    AngleSinCos EntryAngle;   // 0x8
    BSFastNavmeshEdgeLocation ExitLocation;   // 0x10
    BSFastNavmeshEdgeLocation EntryLocation;   // 0x38
};   // 0x60
