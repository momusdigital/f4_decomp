// BSNavmeshArrayLock: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BSNavmeshArrayLock
{
public:
    __declspec(align(8)) uint8_t Navmeshes[0x110];   // BSTSmallArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,32>, 0x0
};   // 0x110
