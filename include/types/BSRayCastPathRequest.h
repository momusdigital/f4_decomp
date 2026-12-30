// BSRayCastPathRequest: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

struct BSNavmeshEdgeLocation;

struct BSRayCastPathRequest
{
public:
    int eType;   // 0x0
    __declspec(align(8)) uint8_t spInitialPathRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x8
    BSPathingLocation StartLocation;   // 0x10
    BSPathingLocation GoalLocation;   // 0x40
    BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator> Edges;   // 0x70
};   // 0x88
