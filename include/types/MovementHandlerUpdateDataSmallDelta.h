// MovementHandlerUpdateDataSmallDelta: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

struct MovementHandlerUpdateDataSmallDelta
{
public:
    __declspec(align(8)) uint8_t MovingSphereObstacles[0x40];   // BSTObjectArena<VelocityObstacle::ObstacleMovingSphere,BSTObjectArenaScrapAlloc,32>, 0x0
    __declspec(align(8)) uint8_t PolygonObstacles[0x40];   // BSTObjectArena<VelocityObstacle::ObstaclePolygon,BSTObjectArenaScrapAlloc,32>, 0x40
    __declspec(align(8)) uint8_t Translation[0x20];   // MovementVector, 0x80
    NiPoint3 Angle;   // 0xa0
    bool bValidGoalData;   // 0xac
    float fPredictedGoalPathingDistance;   // 0xb0
    float fPredictedGoalSpeedAtGoal;   // 0xb4
    bool bPredictedGoalSoftGoalRadius;   // 0xb8
    bool bValidActionData;   // 0xb9
    float fDistanceUntilAction;   // 0xbc
    float fRequestedSpeedAtAction;   // 0xc0
    float fTimeDelta;   // 0xc4
    float fMaxAcceleration;   // 0xc8
    float fMaxDeceleration;   // 0xcc
    NiPoint3 MaxRotationSpeed;   // 0xd0
    float fAngleAcceleration;   // 0xdc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetDataForActionOrGoal(float &, float &) const;
};   // 0xe0
