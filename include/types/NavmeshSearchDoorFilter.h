// NavmeshSearchDoorFilter: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct NavmeshSearchTraversalData;

struct NavmeshSearchDoorFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData &, float &) const;

    __declspec(align(8)) uint8_t spActorLockData[0x8];   // BSTSmartPointer<BSPathingLockData,BSTSmartPointerIntrusiveRefCount>, 0x0
    bool bCanOpenDoors;   // 0x8
    bool IgnoreLocks;   // 0x9
};   // 0x10
