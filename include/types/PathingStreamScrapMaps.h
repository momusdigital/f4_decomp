// PathingStreamScrapMaps: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct PathingStreamScrapMaps
{
public:
    __declspec(align(8)) uint8_t PathingRequestMap[0x20];   // BSTPathingSmartPointerMap<BSPathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingR, 0x0
    __declspec(align(8)) uint8_t PathingSolutionMap[0x20];   // BSTPathingSmartPointerMap<BSPathingSolution,BSTSmartPointerPathingFactoryManager<BSPathing, 0x20
    __declspec(align(8)) uint8_t PlayIdleResultMap[0x20];   // BSTPathingSmartPointerMap<IMovementPlayIdleResult,IMovementPlayIdleResultDummyFactory,BSSc, 0x40
};   // 0x60
