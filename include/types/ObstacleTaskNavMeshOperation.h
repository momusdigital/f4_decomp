// ObstacleTaskNavMeshOperation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"

class BSNavmeshObstacleData;
class IDebugText;

class ObstacleTaskNavMeshOperation
{
public:
    void PrintDebugText(int, IDebugText *);

    NiPointer<BSNavmeshObstacleData> spObstacle;   // 0x0
    int eType;   // 0x8
    int eResult;   // 0xc
    __declspec(align(8)) uint8_t spNavMesh[0x8];   // BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>, 0x10
};   // 0x18
