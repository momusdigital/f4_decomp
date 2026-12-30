// BSPathSmootherRayCastParams: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BSPathSmootherRayCastParams
{
public:
    float fPreferredCostMultiplier;   // 0x0
    __declspec(align(8)) uint8_t spActorLockData[0x8];   // BSTSmartPointer<BSPathingLockData,BSTSmartPointerIntrusiveRefCount>, 0x8
    unsigned char ucTraversalFlags;   // 0x10
    bool IgnoreLocks;   // 0x11
};   // 0x18
