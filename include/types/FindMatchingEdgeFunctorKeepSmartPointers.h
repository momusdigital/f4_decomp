// FindMatchingEdgeFunctorKeepSmartPointers: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class FindMatchingEdgeFunctorKeepSmartPointers
{
public:
    __declspec(align(8)) uint8_t rKeepMeshes[0x8];   // BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> > &, 0x0
};   // 0x8
