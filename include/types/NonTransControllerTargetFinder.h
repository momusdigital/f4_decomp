// NonTransControllerTargetFinder: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiAVObject;

class NonTransControllerTargetFinder
{
public:
    __declspec(align(8)) uint8_t pSkeleton[0x8];   // hkRefPtr<hkaSkeleton const >, 0x0
    NiAVObject *pRoot;   // 0x8
    unsigned int uiFloatSlots;   // 0x10
};   // 0x18
