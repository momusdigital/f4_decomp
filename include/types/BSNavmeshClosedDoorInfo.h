// BSNavmeshClosedDoorInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BSNavmeshClosedDoorInfo
{
public:
    __declspec(align(8)) uint8_t spDoor[0x8];   // BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>, 0x0
    unsigned short iTriangleIndex;   // 0x8
};   // 0x10
