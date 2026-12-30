// NavMeshArray: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NavMeshArray
{
public:
    void ClearAllMeshes();
    unsigned int GetNavMeshIndex(unsigned int);

    __declspec(align(8)) uint8_t NavMeshes[0x18];   // BSTArray<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>, 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetNonDeletedNavMeshCount() const;
    void RemoveNavMeshByID(unsigned int);
    void RemoveNavMeshByIndex(unsigned int);
    void RemoveNavMeshByIndexInternal(unsigned int);
};   // 0x18
