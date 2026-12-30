// QueuedChildren: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class QueuedChildren
{
public:
    unsigned int iNumChildrenFinished;   // 0x0
    __declspec(align(8)) uint8_t pChildrenA[0x38];   // BSTSmallArray<NiPointer<QueuedFile>,5>, 0x8
};   // 0x40
