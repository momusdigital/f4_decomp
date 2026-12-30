// TrianglePathSplitLocationAndAction: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFastNavmeshTriLocation.h"

struct TrianglePathSplitLocationAndAction
{
public:
    BSFastNavmeshTriLocation Location;   // 0x0
    __declspec(align(8)) uint8_t spAction[0x8];   // BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>, 0x20
};   // 0x28
