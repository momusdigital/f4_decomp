// NavmeshBoundsBuildObstacleOperation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"

class NavmeshBoundsBuildObstacleOperation : public BSIntrusiveRefCounted
{
public:
    // src: PC_PDB_2019
    enum BUILD_OBSTACLE_RESULT
    {
        BOR_INVALID = -1,
        BOR_SUCCESS,
        BOR_FAILED,
    };

    __declspec(align(8)) uint8_t Polygons[0x2b0];   // BSTSmallArray<VelocityObstacle::ObstaclePolygon,4>, 0x8
    int eResult;   // 0x2b8
    BSPathingLocation Location;   // 0x2c0
    float fDistance;   // 0x2f0
    float fOffset;   // 0x2f4
};   // 0x2f8
