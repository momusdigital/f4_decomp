// MovementNavmeshBoundsManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTSingletonSDM.h"

class MovementNavmeshBoundsManager : public BSTSingletonSDM<MovementNavmeshBoundsManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    void RemoveAllPendingOperations();

    BSSpinLock Lock;   // 0x4
    __declspec(align(8)) uint8_t spBuildObstacleQueriesA[0x18];   // BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCo, 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Update();
};   // 0x28
