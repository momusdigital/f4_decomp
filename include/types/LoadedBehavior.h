// LoadedBehavior: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct LoadedBehavior
{
public:
    __declspec(align(8)) uint8_t spLoadedBehavior[0x8];   // BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>, 0x0
};   // 0x8
